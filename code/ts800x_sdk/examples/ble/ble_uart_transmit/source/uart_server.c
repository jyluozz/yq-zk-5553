/******************************************************************************
 * @file:   uart_server.c
 * @author: Techstorm Semi Application Team
 * @brief:  uart_server source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "uart_server.h"
#include "user_simple_profile.h"
#include "log.h"
#include "ts800x_ll_timer.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"
#include "ts800x_sleep.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define DFT_SLP_CONN_MIN_INTVL      100     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_MAX_INTVL      200     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_LATENCY        0      // 1
#define DFT_SLP_CONN_TIMEOUT        400    // 600 * 10ms

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

enum
{
    UART_IDLE,
    UART_BUSY,
    UART_FULL,
}uart_sta;
/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef struct
{
    uint32_t connHandle;
    bool notifyEnable;
} SLAVE_ts;

typedef struct
{
    uint8_t sta;
    uint8_t len;
    uint8_t buff[256];
} uart_ts;

static uint8_t uart_byte_rcv;
static uart_ts uart_rcv;
static uart_ts uart_send;
static uint8_t ble_notify_len;
static uint8_t ble_notify_buff[256];

static uint8_t timer_tick = 0;
static bool timer_task = false;
/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static SLAVE_ts _SlaveCtrl = {0};

/* Advertising data info */
static uint8_t _SRTypeData_SRFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _SRTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static struct bt_data _AdvData[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID))
};
/* Scan response data info */
static BLE_AD_ts _ScanResData[] ={};

TS_HAL_UART_HANDLE_ts UART_Config;
TS_LL_TIMER_CTRL_INIT_ts TIMER5_Config;
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
void uart0_init(void)
{
    UART_Config.Instance = UART0;
    UART_Config.Init.BaudRate = 115200;
    UART_Config.Init.WordLength = UART_BYTESIZE8;
    UART_Config.Init.StopBits = UART_STOPBITS1;
    UART_Config.Init.Parity = UART_NOPARITY;
    ts800x_HAL_Uart_Init(&UART_Config);

    ts800x_LL_Gpio_Init(TS_GPIO_PIN20, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH1);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN20, TS_GPIO20_UART0_RX);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN21, TS_GPIO21_UART0_TX);
    /* Enable interrupt */
    NVIC_EnableIRQ(UART0_IRQn);

    uart_send.sta = UART_IDLE;
    uart_rcv.sta = UART_IDLE;
//    char *hw = "uart0 init ok";
//    ts800x_HAL_Uart_Transmit(&UART_Config, hw, strlen(hw), 100);
    ts800x_HAL_Uart_IT_Receive(&UART_Config, &uart_byte_rcv, 1);
    LOG_I("uart0 init ok. 115200,n,1.");
}

void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    uint8_t byte = uart_byte_rcv;
    ts800x_HAL_Uart_IT_Receive(&UART_Config, &uart_byte_rcv, 1);
    uint32_t cpu_stat = system_Enter_Critical();
    if(uart_rcv.sta == UART_IDLE)
    {
        uart_rcv.len = 0;
        uart_rcv.buff[uart_rcv.len++] = byte;
        uart_rcv.sta = UART_BUSY;
    }
    else
    {
        uart_rcv.buff[uart_rcv.len++] = byte;
    }
    system_Exit_Critical(cpu_stat);
}

void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    uart_send.sta = UART_IDLE;
}

//TIMER5 计时1ms示例 (1/24M*128*2000=10ms)
void time5_init(void)
{
    ts800x_LL_Timer_Struct_Init(&TIMER5_Config);
    TIMER5_Config.timer_mode = TS_TIMER_MODE_USER_DEFINED;  //用户自己自由定义count数值，free_mode模式下，计数器数值为最大值65535
    TIMER5_Config.timer_clk = TS_TIMER_CLK_SEL_XTAL24M;     //时钟选择
    TIMER5_Config.timer_clk_divide = TS_TIMER_CLK_DIVIDE_128; //时钟分频，默认为二分频
    TIMER5_Config.timer_loadcount = 2000;                  //定义count数值,当前设定下以12M时钟计数器自减
    TIMER5_Config.timer_pwm_en = TS_TIMER_PWM_DISABLE;      //pwm使能位
    ts800x_LL_Timer_Init(TIMER5,&TIMER5_Config);
    ts800x_LL_Timer_State_Set(TIMER5,DISABLE);

    /* Enable interrupt */
    // NVIC_SetPriority(TIMER5_IRQn, IRQ_CRITICAL_PRIORITY);
    NVIC_EnableIRQ(TIMER5_IRQn);
    ts800x_LL_Timer_State_Set(TIMER5,ENABLE);
    ts800x_LL_Timer_IT_State_Set(TIMER5,ENABLE);
    LOG_I("timer5 init ok. Freq:100Hz.");

}
//10.6ms
void ts800x_LL_Timer_CaptureCompareCB(void)
{
    if(++timer_tick > 5) //50ms
    {
        timer_tick = 0;
        timer_task = true;
    }
}

void task_timer(void)
{
    if(timer_task == true)
    {
        uint32_t cpu_stat = system_Enter_Critical();
        timer_task = false;
        system_Exit_Critical(cpu_stat);

        if(uart_rcv.sta != UART_IDLE)
        {
            if(ble_notify_len != uart_rcv.len)
                ble_notify_len = uart_rcv.len;
            else
            {
                if (_SlaveCtrl.notifyEnable)
                {
                    LOG_I("ble transmit len:%d",ble_notify_len);
                    uint32_t cpu_stat = system_Enter_Critical();
                    memcpy(ble_notify_buff,uart_rcv.buff,ble_notify_len);
                    uart_rcv.sta = UART_IDLE;
                    system_Exit_Critical(cpu_stat);
                    userSimpleProfile_Notify(_SlaveCtrl.connHandle, ble_notify_buff, ble_notify_len);
                }
            }
        }
    }
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userSlave_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
{
    switch (dev_evt_type) {
        case DEVEVT_FAIL: {
            LOG_E("Ble init NG (err %d)\n", result);
            break;
        }
        case DEVEVT_INIT: {
            LOG_I("Ble initializing!");
            /* mac addr must be set before ble ready */

            tsBleSlave_Set_AdvData((BLE_AD_ts *)_AdvData,  ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0);
            userSimpleProfile_AddSvcItems();
            userSimpleProfile_RegistCBs(_USER_SLAVE_SvcRecv_FromMaster, _USER_SLAVE_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), get mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            TS800X_SLEEP_FLAG_SET();
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.notifyEnable = false;
            tsBleSlave_Set_AdvEnable(true);
            break;
        }
        case DEVEVT_ADV: {
            LOG_I("Ble adv turn %s!!", (result ? "on" : "off"));
            break;
        }
        default:
            break;
    }
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userSlave_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            LOG_I("connect!");
            break;
        }
        case GAPEVT_DISCONNECTED: {
            LOG_I("disconnect!");
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.notifyEnable = false;
            TS800X_SLEEP_FLAG_SET();
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
            break;
        }
        default:
            break;
    }
}

/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
{
    *data = (uint8_t *)DEVICE_NAME;
    *len = DEVICE_NAME_LEN;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    LOG_I("ble recv data len: %d", len);
    if(uart_send.sta == UART_IDLE)
    {
        uart_send.len = len;
        memcpy(uart_send.buff,data,len);
        ts800x_HAL_Uart_IT_Transmit(&UART_Config, uart_send.buff, uart_send.len);
        uart_send.sta = UART_BUSY;
    }
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable)
{
    _SlaveCtrl.notifyEnable = notify_enable;
    LOG_I("master %s notify, changed[%d]", (notify_enable ? "enable" : "disable"), notify_enable);
}

/*******************************************************************************
 End of File
 ******************************************************************************/
