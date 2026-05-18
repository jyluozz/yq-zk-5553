/******************************************************************************
 * @file:   user_slave.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_slave source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_slave.h"
#include "user_simple_profile.h"
#include "log.h"
#include "user_led.h"
#include "ts800x_sleep.h"
#include "ts800x_ll_adc.h"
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
#define DFT_SLP_CONN_MIN_INTVL      700     // 64*1.25ms = 80ms
#define DFT_SLP_CONN_MAX_INTVL      800     // 80*1.25ms = 100ms
#define DFT_SLP_CONN_LATENCY        0      // 10ms
#define DFT_SLP_CONN_TIMEOUT        500    // 10ms*500=5s

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef struct
{
    uint32_t connHandle;
    bool notifyEnable;
} SLAVE_ts;

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static uint32_t  intvl_dec;

static SLAVE_ts _SlaveCtrl = {0};
#if 1
/* Advertising data info */
static uint8_t _ADTypeData_ADFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _ADTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static BLE_AD_ts _AdvData[] =
{
    {
        .type = (BT_DATA_FLAGS),
        .data_len = sizeof(_ADTypeData_ADFlags),
        .data = (const uint8_t *)(_ADTypeData_ADFlags)
    },
    {
        .type = (BT_DATA_UUID16_ALL),
        .data_len = sizeof(_ADTypeData_SvcUuid),
        .data = (const uint8_t *)(_ADTypeData_SvcUuid)
    },
    {
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    },
};

/* Scan response data info */
static BLE_AD_ts _ScanResData[] = { };

#else
const struct bt_data _AdvData[] = {
        BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
        BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
        BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID))
};

/* Set Scan Response data */
const struct bt_data _ScanResData[] = { };
#endif

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVER_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVER_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);

/******************************************************************************
 Local Function Definition
 ******************************************************************************/
uint8_t adc_init_flag = 0;
void adc_init(void)
{
    //当与BLE或2.4G一起工作时，初始化时不能调用GPADC_LDOInit
    //当作为独立的ADC程序工作时，初始化时必须调用GPADC_LDOInit
    // ts800x_LL_Adc_LDOInit();

    ADC_StartCalibration();

   TS_LL_ADC_CTRL_INIT_ts ADC_init;

   ADC_init.AdcDriveType = ADC_DIVIDER_PASS;  //输入分压器控制
   ADC_init.PGA_EN = DISABLE;
   ADC_init.GPA_Gain = 0;                     /*!< Select ADC PGA gain:0~15 * 3dbm*/
   ADC_init.Vin_Sel = ADC_CH_GPIO7;                //输入管脚GPIO6
   ADC_init.Avg_Value = 7;                    /*!< Select ADC average size:0~15, avg =  Avg_value 2*/
   ADC_init.Sample_Mode = ADC_MODE_SINGLE;                   /*!< Select ADC MODE, please refer to the type TS_LL_ADC_MODE_TYPE_te*/
   ADC_init.Trig_Mode = ADC_TRIG_SOFT;
   ADC_init.PWM_Timer = 0;                    /*!<if Trig_Mode = ADC_TRIG_PWM，compulsory*/
   ADC_init.Clk_Delay = 0;                    /*!< Select ADC a:0~15,unit:clk number*/
   ADC_init.Clk_Div = ADC_CLOCK_DIV8;           //推荐使用，在和ble一起工作时，不建议修改
   ts800x_LL_Adc_Init(&ADC_init);
   ts800x_LL_Adc_Cmd(ENABLE); // enable
   adc_init_flag = 1;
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

            TS800X_SLEEP_FLAG_SET();
            intvl_dec = 0;
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            // TODO user can set adv param, or start adv/scan
            // set adv
            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, ARRAY_SIZE(_ScanResData));
            // add profile
            userSimpleProfile_AddSvcItems();
            // add ble event callback function
            userSimpleProfile_RegistCBs(_USER_SLAVER_SvcRecv_FromMaster, _USER_SLAVER_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), get mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            // set adc interval
            tsBleSlave_Set_AdvInterval(0x60, 0x80); //60~80ms,step:0.625us
            // start adv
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
            BLE_CONN_LED_ON();
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            intvl_dec = 0;
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_DISCONN_LED_OFF();
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.notifyEnable = false;
            TS800X_SLEEP_FLAG_SET();
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
            break;
        }
        case GAPEVT_CONN_PARAM_REQ: {
            BLE_GAP_CONN_PARAM_REQ_ts param_req = *(BLE_GAP_CONN_PARAM_REQ_ts *)gap_evt_info;
            LOG_I("conn param req: param->{itvmin[%d], itvmax[%d], latency[%d], timeout[%d]}",
                    param_req.connParam->intervalMin, param_req.connParam->intervalMax, param_req.connParam->latency, param_req.connParam->timeout);
            break;
        }
        case GAPEVT_CONN_PARAM_UPDATED: {
            BLE_GAP_CONN_PARAM_UPDATED_ts param_updated = *(BLE_GAP_CONN_PARAM_UPDATED_ts *)gap_evt_info;
            LOG_I("param updated: {itv[%d], latency[%d], timeout[%d]",
                    param_updated.interval, param_updated.latency, param_updated.timeout);
            break;
        }
        case GAPEVT_PHY_UPDATED: {
            BLE_GAP_PHY_UPDATED_ts phy_updated = *(BLE_GAP_PHY_UPDATED_ts *)gap_evt_info;
            LOG_I("phy update rx[%d], tx[%d]", phy_updated.rxPhy, phy_updated.txPhy);
            break;
        }
        case GAPEVT_MTU_UPDATE: {
            BLE_GAP_MTU_UPDATED_ts mtu_updated = *(BLE_GAP_MTU_UPDATED_ts *)gap_evt_info;
            LOG_I("mtu changed len[%d]", mtu_updated.mtuLen);
            break;
        }
        default:
            LOG_I("default report gat type[%d]", gap_evt_type);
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
uint32_t counter = 0;
uint32_t adc_value = 0;
uint8_t adc_vbat_up_cnt = 0;
void userSlave_Update_ConnInterval(void)
{
    // wake-up by gpio
//    if (AON_CTRL->WAKEUP_RECORD != 0)
//    {
//        TS800X_SLEEP_FLAG_CLR();
//    }
    counter ++;
    if ((counter & 0x7FFF) == 0)
    {
        SYS_WORKING_LED_BLINK();    // SOC working

        uint32_t sta = system_Enter_Critical();
        if (ts800x_LL_Adc_Set_Busy(1))
        {
            if (!adc_init_flag)
            {
                adc_init();
            }
            adc_vbat_up_cnt++;
            if (32 == adc_vbat_up_cnt) //定时做一次电压电压校准
            {
                // 获取电源电压用做校准, 电压短时间变化不大，则不用在做ADC时进行测试校准，校准周期可以更长。
                // 电池供电时，防止长时间运行电池电压下降，周期性调用这个函数更新电池电压用做校准，可以提高ADC采样精度
                ts800x_LL_Adc_BatUpdate();
                adc_vbat_up_cnt = 0;
            }

            adc_value = ts800x_LL_Adc_Get_Voltage_Poll();
            ts800x_LL_Adc_Set_Busy(0);
            LOG_I("gpadc_value:%d mV", adc_value);
        }
        system_Exit_Critical(sta);
    }

#ifdef TS_EN_DEEP_SLEEP
    if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE) && (0 == TS800X_SLEEP_FLAG_GET()) && ((counter & 0xFFFF) == 0))
    {
        BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
        if(!tsBle_Get_ConnParam(_SlaveCtrl.connHandle,&conn_get_param))
        {
            if (conn_get_param.interval < 100)
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = DFT_SLP_CONN_MIN_INTVL-intvl_dec,
                    .intervalMax = DFT_SLP_CONN_MAX_INTVL-intvl_dec,
                    .latency = 0,
                    .timeout = DFT_SLP_CONN_TIMEOUT
                };

                tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);

                if (intvl_dec < DFT_SLP_CONN_MIN_INTVL)
                {
                   intvl_dec += 10;
                }
            }
            else
            {
                TS800X_SLEEP_FLAG_SET();
            }
        }
    }
#endif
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
static void _USER_SLAVER_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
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
static void _USER_SLAVER_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    int ret = -1;
    if (_SlaveCtrl.notifyEnable) {
        ret = userSimpleProfile_Notify(conn_handle, data, len);
        LOG_HEX(data, len);
    }

    LOG_I("notify recv data ret: %d", ret);
    LOG_HEX(data, len);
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
