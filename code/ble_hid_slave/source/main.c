/******************************************************************************
 * @file:   main.c
 * @author: Techstorm Semi Application Team
 * @brief:  main source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"

#ifdef TS_HAS_SCH
#include "ts_rtos.h"
#endif

#ifdef TS_EN_DEEP_SLEEP
#include "ts800x_sleep.h"
#else
#include "sys_timeout.h"
#endif
#include "task_fun.h"
#include "user_slave.h"
#include "user_profile_hidkb.h"
#include "sleep_ctrl.h"
#include "ts800x_flash.h"
#include "led_ctrl.h"
#include "key_ctrl.h"
#include "adc_ctrl.h"
#include "vtimer_ctrl.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
extern void delay_ms(uint32_t ms);
void SystemInit(void);
/******************************************************************************
 Local Macro Definition
 ******************************************************************************/

/******************************************************************************
 Local Type Definition
 ******************************************************************************/

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
uint8_t ucWkup4sFlag=0;
uint32_t ul_DeepSleep_Cnt = 0;
uint8_t uc_DeepSleep_1200 = 0;
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static inline void apps_Initialize(void);
static inline void apps_Process(void);
#ifdef TS_EN_DEEP_SLEEP
static inline void apps_SleepWakeup(void);
#endif
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: Initialize the required apps, and manage the apps process
 * Note:
 ******************************************************************************/
int main(void)
{
    SystemInit();
    apps_Initialize();
    apps_Process();
    while(1);
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: Initialize the required apps, include ble/driver/other
 * Note:
 ******************************************************************************/
static inline void apps_Initialize(void)
{

    /* initialize ble stack and register ble event callback */
    tsBle_Init(userSlave_DevEvt_Process, userSlave_GapEvt_Process, NULL);
    LOG_I("%s Startup, Build at %s-%s!!!", BLE_DEVICE_NAME, __DATE__, __TIME__);
    /* initialize other app peripherals */
    task_Init();
    sleepCTRL_SleepInit();                  //休眠相关变量初始化
    keyCtrl_Enable(KEY_PWR);                //电源键使能
    taskFUN_ChangeLedType(LED_SPEED_WKUP);  //使能休眠（状态灯开启，亮3秒后进入休眠）
    // taskFUN_PowerOff();
    // taskFUN_PowerOn();
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: manage the all apps task process
 * Note:
 ******************************************************************************/
static inline void apps_Process(void)
{
    while (true) {
        /* ble stack process loop */
        tsBle_Loop();

        task_main();//主程序轮询

#ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif
        if(uc_VtimerFlag)
        {
            start_vtmr_before_sleep(USER_DEF_SLEEP_ELPS);
            ucWkup4sFlag = 1;
        }
#ifdef TS_EN_DEEP_SLEEP
        TS800X_SLEEP_CHECK();
        apps_SleepWakeup();
#endif
    }
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: do something when wake up
 * Note:
 ******************************************************************************/
#ifdef TS_EN_DEEP_SLEEP
static inline void apps_SleepWakeup(void)
{

    if (ts800x_Sleep_WakeupSource())
    {
        uint32_t gpio_wakeup_source = ts800x_Sleep_Clear_Wakeup_Record();
        if(gpio_wakeup_source)
        {
            if (true == uc_poweroff_flag)
                uc_poweron_flag = true;
            else
                uc_sys_con_sleep_flag = false;
            if(0 == uc_DeepSleep_1200)
                taskFUN_ChangeLedType(LED_SPEED_WKUP);
            else
                uc_DeepSleep_1200 = 0;
            ul_DeepSleep_Cnt = 0;
            uc_VtimerFlag = 0;
            stop_vtmr_after_wakeup();
            keyCtrl_Enable(KEY_PWR);
            TS800X_SLEEP_FLAG_CLR();
            task_Init(); 
        }
    }
    if ((1 == ucWkup4sFlag) && ((false == uc_poweroff_flag)||0 == uc_DeepSleep_1200))
    {
        ucWkup4sFlag = 0;
        ul_DeepSleep_Cnt++;
        /** 3min无操作，自动关机 **/
        if (ul_DeepSleep_Cnt == 1800){
            TS800X_SLEEP_FLAG_CLR();
            task_Init();
            if (userSever_GetConHandle() != 0){
                tsBle_TerminateConnection(userSever_GetConHandle(), 0x13);
            }
            taskFUN_ChangeLedType(LED_SPEED_TURNOFF);
        }
        else if (12000 <= ul_DeepSleep_Cnt)
        {
            ul_DeepSleep_Cnt = 0;
            uc_VtimerFlag = 0;
            stop_vtmr_after_wakeup();
            uc_DeepSleep_1200 = 1;
        }

        if (userSever_GetConHandle() != 0){
            adcCtrl_init();
            keyCtrl_HSScan();
            if (true == key_t.sts){
                ul_DeepSleep_Cnt = 0;
                TS800X_SLEEP_FLAG_CLR();
                task_Init();
            }
        }
    }

}
#endif
/*******************************************************************************
 End of File
 ******************************************************************************/