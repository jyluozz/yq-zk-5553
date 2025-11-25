/******************************************************************************
 * File: sample.c
 * Author: Techstorm Semi Application Team
 * Overview: sample source file
 *
 * Date: Created on 2021-11-11, 16:00
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts8001_it.h"
#include "ts_ble_controller.h"
#include "ts_ble_host.h"

#include "ts800x_ll_gpio.h"
#ifdef TS_HAS_SCH
#include "ts_rtos.h"
#endif

#ifdef TS_EN_DEEP_SLEEP
#include "ts800x_sleep.h"
#else
#include "sys_timeout.h"
#endif
#include "TaskComm.h"
#include "log.h"
#include "uart_server.h"
#include "user_simple_profile.h"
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
void task_timer(void);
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

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static inline void apps_Initialize(void);
static inline void apps_Process(void);
#ifdef TS_EN_DEEP_SLEEP
static inline void apps_SleepWakeup(void);
#endif
extern uint32_t	sleep_wakeup_flag;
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
    while(1) ;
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
 void apps_Initialize(void)
{
	LOG_I("TS8001 uart cmd demo!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.");

    /* initialize ble stack */
    tsBle_Init(uartServer_DevEvt_Process, uartServer_GapEvt_Process, NULL);
    /* initialize other app peripherals */
    taskComm_TimeInit();
    uartServer_UartInit();
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview: and manage the apps process
 * Note:
 ******************************************************************************/
 void apps_Process(void)
{
    while (true)
    {
        tsBle_Loop();
        // TODO processing other apps as flow
        // Note: The running time of all tasks cannot exceed the BLE event interval
        task_timer();

        // add apps end
        #ifdef TS_EN_WDG
        FEED_WTD(TS_FEED_WDG_TIME);
        #endif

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
    if (TS800X_SLEEP_WKUP_SRC_GET())
    {
        //is wake-up by gpio
        sleep_wakeup_flag = 0xAA5555AA;
        LOG_I("wakeup:%x",TS800X_SLEEP_WKUP_SRC_GET());
        TS800X_SLEEP_FLAG_CLR();
// #ifdef APP_CFG_DBG_LOG
//         TS_LOG_INIT();
// #endif
    }
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/
