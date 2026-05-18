/******************************************************************************
 * @file:   sleep_ctrl.h
 * @author: 
 * @brief:  sleep_ctrl head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef LED_CTRL_H
#define LED_CTRL_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts800x_ll_gpio.h"

#ifdef __cplusplus
extern "C"
{
#endif

/******************************************************************************
Provide External Macro Definition
******************************************************************************/
/* LED GPIO Init and control */
#define P_LED_KEY_OUT TS_GPIO_PIN6
#define GPIO_LED_INIT(P_LED) ts800x_LL_Gpio_Init(P_LED, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH2)
#define GPIO_LED_DEINIT(P_LED) ts800x_LL_Gpio_Init(P_LED, TS_GPIO_MODE_OUTPUT_OD, TS_GPIO_DRIVE_STRENTH2)
#define GPIO_LED_SET(P_LED)  ts800x_LL_Gpio_Output_Set(P_LED)
#define GPIO_LED_CLR(P_LED)  ts800x_LL_Gpio_Output_Clr(P_LED)
#define GPIO_LED_TOGGLE(P_LED)  ts800x_LL_Gpio_Output_Toggle(P_LED)
/******************************************************************************
 Provide External Type Definition
******************************************************************************/
typedef enum
{
    LED_SPEED_NONE=0,
    LED_SPEED_LOW,
    LED_SPEED_WKUP,
    LED_SPEED_TURNOFF,
    LED_SPEED_STANDBY,
    LED_SPEED_CON,
    LED_SPEED_EV,
    LED_LOW_POWWER_STS,
}LED_SPEEO_e;

/******************************************************************************
 Provide External Const Definition
******************************************************************************/

/******************************************************************************
 Provide External Variable Definition
******************************************************************************/
/**
 * @brief
 */
extern uint8_t uc_LedSpeed;
extern uint8_t adv_led_flag;
/******************************************************************************
 Provide External Function Definition
******************************************************************************/

#ifdef __cplusplus
}
#endif
void taskFUN_Led_Init(void);
void taskFUN_Led_Deinit(void);
void taskFUN_WaitConLed(void);
void taskFUN_ChangeLedType(uint8_t led_type);
uint8_t taskFUN_GetLedType(void);
/*******************************************************************************
 End of File
 ******************************************************************************/

#endif /* USER_LED_H */
