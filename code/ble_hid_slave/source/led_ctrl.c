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
#include "led_ctrl.h"
#include "sleep_ctrl.h"
#include "ts800x_sleep.h"
#include "roles\ts_ble_slave.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
uint8_t uc_LedSpeed = 0;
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
static uint16_t wait_con_cnt = 0;
static uint16_t wait_sleep_cnt = 0;
static uint16_t wait_sleep_time = 0;
static uint8_t low_power_time_cnt = 0;
uint8_t adv_led_flag = 0;
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/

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
void taskFUN_Led_Init(void)
{
    GPIO_LED_INIT(P_LED_KEY_OUT);
    GPIO_LED_CLR(P_LED_KEY_OUT);
}

/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_Led_Deinit(void)
{
    GPIO_LED_DEINIT(P_LED_KEY_OUT);
    GPIO_LED_CLR(P_LED_KEY_OUT);
}
/******************************************************************************
 * Function:
 * PreCondition:10ms进入一次
 * Input:
 * Output:
 * Return:
 ******************************************************************************/
void taskFUN_WaitConLed(void)
{
    switch(uc_LedSpeed)
    {
        case LED_SPEED_LOW://广播状态，LED灯闪烁
        {
            wait_con_cnt++;
            if (wait_con_cnt >= 100)
            {
                wait_con_cnt = 0;
                GPIO_LED_TOGGLE(P_LED_KEY_OUT);
            }
        }
        break;
        case LED_SPEED_CON://关机，led灯常亮3s
        {
            wait_con_cnt++;
            GPIO_LED_SET(P_LED_KEY_OUT);
            if (50 <= wait_con_cnt)
            {
                wait_con_cnt = 0;
                GPIO_LED_CLR(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_SPEED_NONE);
            }
        }
        break;
        case LED_SPEED_TURNOFF://关机，led灯常亮3s
        {
            wait_sleep_cnt++;
            GPIO_LED_SET(P_LED_KEY_OUT);
            if (50 <= wait_sleep_cnt)
            {
                wait_sleep_cnt = 0;
                if (userSever_GetConHandle() != 0)
                {
                    tsBle_TerminateConnection(userSever_GetConHandle(), 0x13);
                    taskFUN_ChangeLedType(LED_SPEED_TURNOFF);
                }
                else
                {
                    GPIO_LED_CLR(P_LED_KEY_OUT);
                    taskFUN_ChangeLedType(LED_SPEED_NONE);
                    taskFUN_PowerOff();
                }
            }
        }
        break;
        case LED_SPEED_WKUP://开机，led灯常亮500ms
        {
            GPIO_LED_SET(P_LED_KEY_OUT);
            wait_sleep_cnt++;
            if (50 <= wait_sleep_cnt)
            {
                wait_sleep_cnt = 0;
                GPIO_LED_CLR(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_SPEED_LOW);
                taskFUN_PowerOn();
            }
        }
        break;
        case LED_SPEED_STANDBY://待机，led灯常亮3s
        {
            GPIO_LED_SET(P_LED_KEY_OUT);
            wait_sleep_cnt++;
            if (50 <= wait_sleep_cnt)
            {
                wait_sleep_cnt = 0;
                GPIO_LED_CLR(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_SPEED_NONE);
                sleepCTRL_Standby();
            }
        }
        break;
        case LED_SPEED_EV://EV竖屏状态灯
        {
            wait_sleep_cnt++;
            if (20 <= wait_sleep_cnt && 40 > wait_sleep_cnt)
                GPIO_LED_SET(P_LED_KEY_OUT);
            else if (60 <= wait_sleep_cnt && 80 > wait_sleep_cnt)
                GPIO_LED_CLR(P_LED_KEY_OUT);
            else if (100 <= wait_sleep_cnt && 120 > wait_sleep_cnt)
                GPIO_LED_SET(P_LED_KEY_OUT);
            else if (140 <= wait_sleep_cnt && 160 > wait_sleep_cnt){
                wait_sleep_cnt = 0;
                GPIO_LED_CLR(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_SPEED_NONE);
            }
        }
        break;
        case LED_LOW_POWWER_STS://电压低于3.3v
        {
            wait_sleep_cnt++;
            if (50 == wait_sleep_cnt)
            {
                GPIO_LED_CLR(P_LED_KEY_OUT);
                low_power_time_cnt++;
                if(10 < low_power_time_cnt)
                {
                    low_power_time_cnt = 0;
                    GPIO_LED_CLR(P_LED_KEY_OUT);
                    taskFUN_ChangeLedType(LED_SPEED_NONE);
                    sleepCTRL_Standby();
                }
            }
            else if(100 <= wait_sleep_cnt)
            {
                wait_sleep_cnt = 0;
                GPIO_LED_SET(P_LED_KEY_OUT);
            }
        }
        break;
        default:
            break;
    }
}

void taskFUN_ChangeLedType(uint8_t led_type)
{
    wait_con_cnt = 0;
    wait_sleep_cnt = 0;
    wait_sleep_time = 0;
    low_power_time_cnt = 0;
    uc_LedSpeed = led_type;
}

uint8_t taskFUN_GetLedType(void)
{
    return uc_LedSpeed;
}
/*******************************************************************************
 End of File
 ******************************************************************************/
