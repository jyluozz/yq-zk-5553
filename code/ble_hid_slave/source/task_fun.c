/******************************************************************************
 * @file:   user_sample_profile.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_sample_profile source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "log.h"
#include "user_slave.h"
#include "cfg_def_ble.h"
#include "task_fun.h"
#include "ts800x_ll_timer.h"
#include "key_ctrl.h"
#include "sleep_ctrl.h"
#include "led_ctrl.h"
#include "adc_ctrl.h"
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
#define SYSTEM_STANDBY_TIME_CNT 60000 // 10分钟 = 60000 * 10ms
/******************************************************************************
 Local Type Definition
 ******************************************************************************/

static uint8_t uctaskLoop_10ms = false;;
static uint32_t s_ulTxconn_handle = BLE_INVALID_CONN_HANDLE;
volatile uint32_t g_uscCnTimeoutCnt = 0;

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
uint8_t omw_set_gpadc_busy(uint8_t busy);
static void _TASK_FUN_Time5_Init(void);
static void _TASK_FUN_WaitConLed(void);
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
static void taskFUN_SystemStandbyProcess(void);


/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
static void _TASK_FUN_Time5_Init(void)
{
    TS_LL_TIMER_CTRL_INIT_ts TIMER5_Config;

    ts800x_LL_Timer_Struct_Init(&TIMER5_Config);
    TIMER5_Config.timer_mode = TS_TIMER_MODE_USER_DEFINED;    // 用户自己自由定义count数值，free_mode模式下，计数器数值为最大值65535
    TIMER5_Config.timer_clk = TS_TIMER_CLK_SEL_XTAL24M;       // 时钟选择
    TIMER5_Config.timer_clk_divide = TS_TIMER_CLK_DIVIDE_128; // 时钟分频，默认为二分频
    TIMER5_Config.timer_loadcount = 1875;                     // 定义count数值,当前设定下以12M时钟计数器自减
    TIMER5_Config.timer_pwm_en = TS_TIMER_PWM_DISABLE;        // pwm使能位
    ts800x_LL_Timer_Init(TIMER5, &TIMER5_Config);
    ts800x_LL_Timer_State_Set(TIMER5, DISABLE);

    /* Enable interrupt */
    NVIC_SetPriority(TIMER5_IRQn, IRQ_MED_PRIORITY);
    NVIC_EnableIRQ(TIMER5_IRQn);
    ts800x_LL_Timer_State_Set(TIMER5, ENABLE);
    ts800x_LL_Timer_IT_State_Set(TIMER5, ENABLE);
}



/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void task_Init(void)
{
    taskFUN_Led_Init();
    adcCtrl_init();
    _TASK_FUN_Time5_Init();
    taskFUN_KeyGpio_Init();
    taskFUN_KeyQueueInit();
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void ts800x_LL_Timer_CaptureCompareCB(void)
{
    uctaskLoop_10ms = true;
}

static void taskFUN_SystemStandbyProcess(void)
{
    // 超时待机
    g_uscCnTimeoutCnt++;
    if (SYSTEM_STANDBY_TIME_CNT <= g_uscCnTimeoutCnt)
    {
        g_uscCnTimeoutCnt = 0;
        if (0 != userSever_GetConHandle())
        {
            tsBle_TerminateConnection(userSever_GetConHandle(), BT_ERR_REMOTE_USER_TERM_CONN);
        }
        taskFUN_ChangeLedType(LED_SPEED_STANDBY);
    }
}


/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void task_main(void)
{
    static uint16_t adv_led_cnt = 0;

    if (true == uctaskLoop_10ms) // 10ms执行一次
    {
        uctaskLoop_10ms = false;

        taskFUN_SystemStandbyProcess();
        /* 按键扫描和处理 */
        if (true != key_t.sts)
            keyCtrl_KeyScan(&key_t);
        if(true == key_t.sts)
        {
            keyCtrl_TypeProc(key_t);
            key_t.sts = false;
        }
        // 摇杆扫描
        if (userSever_GetConHandle() != 0)
        {
            keyCtrl_HSScan();
        }

        if(false == uc_poweroff_flag)
        {
            /** 电池电压采集 **/
            if (LED_LOW_POWWER_STS != taskFUN_GetLedType())
            {
                adcCtrl_GetVoltage();
            }

            /** notify数据处理 **/
            if (ANDROID == uc_CurConPhoneType)
                userSlave_SendAndroid_HidReportProc_10ms(); // 安卓手机
            else
            {
                userSlave_SendIphone_HidReportProc_10ms(); // 苹果手机
            }

            /** 蓝牙连接后，8秒改变连接间隔。8秒进入休眠 **/
            if (true == uc_sys_con_sleep_flag)
            {
                userSlave_Change_SleepInterval();
            }
        }
        sleepCTRL_WkupSleep(); // 开机确认流程
        taskFUN_WaitConLed();  // 开关机和广播的LED灯状态控制
        keyCtrl_PowerCtrl(); // 电源键控制开关机
    }
}

/*******************************************************************************
 End of File
 ******************************************************************************/
