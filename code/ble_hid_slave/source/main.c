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
#include "sleep_ctrl.h"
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
volatile uint8_t ucWkup4sFlag=0;
uint32_t ul_DeepSleep_Cnt = 0;
uint8_t uc_KeySleepFlag = 0;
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
    taskFUN_ChangeLedType(LED_SPEED_WKUP);  //使能休眠（状态灯开启，亮3秒后进入休眠）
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

#ifdef TS_EN_DEEP_SLEEP
        if (true == uc_poweroff_flag)
            ts800x_Sleep_Check(SLEEPMODE_NOTIMER, TS_GPIO_WAKEUP_Power_MASK, TS_GPIO_nWAKEUP_Power_MASK);
        else
            ts800x_Sleep_Check(SLEEPMODE_NOTIMER, TS_GPIO_WAKEUP_MASK, TS_GPIO_nWAKEUP_MASK);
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
    static uint16_t s_usAdvLedCnt_cnt = 0;
    if (ts800x_Sleep_WakeupSource()){
        uint32_t gpio_wakeup_source = ts800x_Sleep_Clear_Wakeup_Record();
        if(gpio_wakeup_source){//GPIO唤醒
            TS800X_SLEEP_FLAG_CLR();
            if(true == g_ucStandby_flag){
                g_ucStandby_flag = false;
                taskFUN_ChangeLedType(LED_SPEED_LOW);
                taskFUN_PowerOn();
            }
            task_Init();
        }
    }
}
#endif
/*******************************************************************************
 End of File
 ******************************************************************************/