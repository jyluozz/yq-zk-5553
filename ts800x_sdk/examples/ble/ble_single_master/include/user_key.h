/******************************************************************************
 * @file:   user_key.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_key head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_KEY_H
#define	USER_KEY_H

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
static inline void userKey_Init(uint8_t pin_num, bool enable_irq, uint8_t irq_edge)
{
    ts800x_LL_Gpio_Init(pin_num, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH0);
    if (enable_irq) {
        ts800x_LL_Gpio_Set_IT(pin_num, irq_edge, ENABLE);
    }
}
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
static inline void userKey_EnableIRQ(uint8_t irq_priority)
{
    NVIC_SetPriority(GPIO_IRQn, IRQ_MED_PRIORITY);
    NVIC_EnableIRQ(GPIO_IRQn);
}

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_KEY_H */
