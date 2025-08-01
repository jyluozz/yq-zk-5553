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

#include <ts800x_hal_systick.h>

#ifdef TS_EN_DEEP_SLEEP
#include "ts800x_sleep.h"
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
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");
    /* initialize other app peripherals */
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:static
 * Output:
 * Return:
 * Side Effects:
 * Overview: manage the all apps task process
 * Note:
 ******************************************************************************/
static inline void apps_Process(void)
{
    while (true) {
        /* TODO other apps process */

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

}
#endif
/*******************************************************************************
 End of File
 ******************************************************************************/
