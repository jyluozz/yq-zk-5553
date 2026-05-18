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
#include "sleep_ctrl.h"
#include "ts800x_sleep.h"
#include "roles\ts_ble_slave.h"
#include "led_ctrl.h"
#include "key_ctrl.h"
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

uint8_t uc_poweron_flag;
uint8_t uc_poweroff_flag;
uint8_t g_ucStandby_flag;
uint8_t g_ucPowerSts = 0; /* 0=unknown, 1=on, 2=off */
uint8_t uc_sys_con_sleep_flag;
uint16_t adv_intervasl_type = 0;
/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Function Definition
 ******************************************************************************/

void sleepCTRL_SleepInit(void)
{
    uc_poweron_flag = false;
    uc_poweroff_flag = false;
    g_ucStandby_flag = false;
    uc_sys_con_sleep_flag = false;
}
/******************************************************************************
 * Function:void sleepCTRL_WkupSleep(void)
 * PreCondition:只有uc_poweroff_flag状态变更为false，才算开机完成，否则超过10s将再次关机
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void sleepCTRL_WkupSleep(void)
{
    static uint16_t wkup_cnt=0;
    if(true == uc_poweron_flag)
    {
        if(true == uc_poweroff_flag)
        {
            wkup_cnt++;
            if(wkup_cnt >= 1000)
            {
                wkup_cnt = 0;
                uc_poweron_flag = false;
                TS800X_SLEEP_FLAG_SET();
            }
        }
        else
        {
            wkup_cnt = 0;
            uc_poweron_flag = false;
        }
    }
}

/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_PowerOff(void)
{
    LOG_I("turn off");
    g_ucPowerSts = 0;
    uc_poweroff_flag = true;
    uc_poweron_flag = false;
    tsBleSlave_Set_AdvEnable(false);
    taskFUN_Led_Deinit();
    TS800X_SLEEP_FLAG_SET();  
}

/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_PowerOn(void)
{
    LOG_I("trun on");
    g_ucPowerSts = 0;
    uc_poweroff_flag = false;
    adv_intervasl_type = 0;
    uc_sys_con_sleep_flag = false;
    userSever_AdvIntervalChange(96);
    // TS800X_SLEEP_FLAG_SET(); 
}

void sleepCTRL_Standby(void)
{
    g_ucStandby_flag = true;
    uc_poweroff_flag = false;
    tsBleSlave_Set_AdvEnable(false);
    taskFUN_Led_Deinit();
    TS800X_SLEEP_FLAG_SET();  
}


/*******************************************************************************
 End of File
 ******************************************************************************/
