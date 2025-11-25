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

#include "ts800x_ll_gpio.h"
#include "user_slave.h"
#include "user_simple_profile.h"
#ifdef USER_SLEEP_BLE_OFF
#include "ts800x_vtimer.h"
#endif
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
void SystemInit(void);
/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#ifdef USER_SLEEP_BLE_OFF
VTIMER_HandleType  app_timer;     
#endif

/******************************************************************************
 Local Type Definition
 ******************************************************************************/

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static inline void apps_Initialize(void);
static inline void apps_Process(void);
#ifdef TS_EN_DEEP_SLEEP
static inline void apps_SleepWakeup(void);
#endif

uint8_t no_ble_wakeup;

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
 * Overview: If the user needs to implement timer wake-up when BLE is not functioning
 * Note:
 ******************************************************************************/
#ifdef USER_SLEEP_BLE_OFF
static void tmr_wakeup_cb()
{
    //todo:vtmr wakeup todo something

}
static void start_vtmr_before_sleep(uint32_t ms)
{
    app_timer.callback = tmr_wakeup_cb;

    ts800x_vTimer_StartTimerUs(&app_timer, ms);
}
static void stop_vtmr_after_wakeup(void)
{
    ts800x_vTimer_StopTimer(&app_timer);
    app_timer.callback = NULL;
}
#endif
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
void delay_us(uint32_t);
int main(void)
{
    SystemInit();
    delay_us(2 * 1000 * 1000);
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
    LOG_I("%s Startup, Build at %s-%s!!!", BLE_DEVICE_NAME, __DATE__, __TIME__);
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.");
    /* initialize ble stack and register ble event callback */
    tsBle_Init(userSlave_DevEvt_Process, userSlave_GapEvt_Process, NULL);
    /* initialize other app peripherals */
    ts800x_LL_Gpio_Init(TS_GPIO_PIN2, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH3);
	no_ble_wakeup = 1;
		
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

        /* TODO other apps process except ble process as flow */
        /* Note: The running time of all tasks cannot exceed the BLE event interval */
        userSlave_Change_SleepInterval();

        #ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif

        #ifdef TS_EN_DEEP_SLEEP
        #ifdef USER_SLEEP_BLE_OFF
        if(no_ble_wakeup)
        {
                start_vtmr_before_sleep(USER_DEF_SLEEP_ELPS);
        }
        #endif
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
        LOG_I("soft wakeup!");
        //is wake-up by gpio
        uint32_t gpio_wakeup_source = ts800x_Sleep_Clear_Wakeup_Record();
        if(gpio_wakeup_source)
        {
            #ifdef APP_CFG_DBG_LOG
            TS_LOG_INIT();
            #endif
            LOG_I("wakeup gpio source:%x", gpio_wakeup_source);
            //TS800X_SLEEP_FLAG_CLR();
        }
    }
    #ifdef USER_SLEEP_BLE_OFF
    if(no_ble_wakeup)
    {
        stop_vtmr_after_wakeup();
        no_ble_wakeup ++;
        if(no_ble_wakeup > 5)
        {
            no_ble_wakeup = 0;
            tsBleSlave_Set_AdvEnable(true);
        }
    }
    #endif
}
#endif
/*******************************************************************************
 End of File
 ******************************************************************************/
