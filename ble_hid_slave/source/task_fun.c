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
/******************************************************************************
 Local Type Definition
 ******************************************************************************/

static uint8_t uctaskLoop_10ms = false;;
static uint32_t s_ulTxconn_handle = BLE_INVALID_CONN_HANDLE;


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
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void task_main(void)
{

    if (true == uctaskLoop_10ms) // 10ms执行一次
    {
        uctaskLoop_10ms = false;

        // keyCtrl_HSScan();
        /* 按键扫描和处理 */
        if (true != key_t.sts)
            keyCtrl_KeyScan(&key_t);
        if(true == key_t.sts)
        {
            keyCtrl_TypeProc(key_t);
            key_t.sts = false;
        }
        sleepCTRL_WkupSleep(); // 开机确认流程
        taskFUN_WaitConLed();  // 开关机和广播的LED灯状态控制
        
        if(false == uc_poweroff_flag)
        {
            // /** 唤醒时执行一次电池电压采集 **/
            // if (LED_LOW_POWWER_STS != taskFUN_GetLedType())
            // {
            //     adcCtrl_GetVoltage();
            // }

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

            /** 开启广播10秒后，变更广播间隔为300ms ，60秒后，变更广播间隔为50ms**/
            if ((userSever_GetConHandle() == 0) && (LED_SPEED_LOW == taskFUN_GetLedType()))
            {
                adv_intervasl_type++;
                if (1000 == adv_intervasl_type)
                {
                    userSever_AdvIntervalChange(480);
                }
                else if (7000 <= adv_intervasl_type)
                {
                    adv_intervasl_type = 0;
                    userSever_AdvIntervalChange(64);
                }
            }
        }

    }
}

/*******************************************************************************
 End of File
 ******************************************************************************/
