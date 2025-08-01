/******************************************************************************
 * @file:   user_led.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_led head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_LED_H
#define	USER_LED_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts800x_ll_gpio.h"

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief
 */
#define SYS_WORKING_LED_INIT()	ts800x_LL_Gpio_Init(TS_GPIO_PIN9, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH2)
#define SYS_WORKING_LED_BLINK() ts800x_LL_Gpio_Output_Toggle(TS_GPIO_PIN9)
#define BLE_CONN_LED_INIT()     ts800x_LL_Gpio_Init(TS_GPIO_PIN8, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH2)
#define BLE_CONN_LED_ON()       ts800x_LL_Gpio_Output_Set(TS_GPIO_PIN8)
#define BLE_DISCONN_LED_OFF()   ts800x_LL_Gpio_Output_Clr(TS_GPIO_PIN8)
/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Const Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Variable Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
static inline void sysWorking_LedBlink(uint16_t blink_freq)
{
    static uint16_t _counter = 0;
    if (0 == (++_counter & blink_freq)) {
        SYS_WORKING_LED_BLINK();
    }
}

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_LED_H */
