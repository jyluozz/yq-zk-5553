#include "ts8001_it.h"
#include "ts800x_hal_systick.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"

/*!
    \brief      this function handles NMI exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void NMI_Handler(void)
{
    /* if NMI exception occurs, go to infinite loop */
}

/*!
    \brief      this function handles HardFault exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void HardFault_Handler(void)
{
    /* if Hard Fault exception occurs, go to infinite loop */
    while (1) {
    }
}

/*!
    \brief      this function handles SVC exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void SVC_Handler(void)
{
    /* if SVC exception occurs, go to infinite loop */
}

/*!
    \brief      this function handles PendSV exception
    \param[in]  none
    \param[out] none
    \retval     none
*/
void PendSV_Handler(void)
{
    /* if PendSV exception occurs, go to infinite loop */
}

//static uint32_t g_total_ticks = 0;

void SysTick_Handler(void)
{
    //g_total_ticks++;
    ts800x_HAL_SysTick_Handler();
}

extern TS_HAL_UART_HANDLE_ts CMD_UART_Config;
/**
  * @brief This function handles uart0.
  */
void UART0_Handler(void)
{
    ts800x_HAL_UartX_IRQHandler(&CMD_UART_Config);
}

void GPIO_Handler(void)
{
    extern bool MTU_UpdateReq;
    extern bool PHY_UpdateReq;

    if (ts800x_LL_Gpio_IT_Flag_Chk(TS_GPIO_PIN2)) {
        ts800x_LL_Gpio_IT_Flag_Clr(TS_GPIO_PIN2);
        PHY_UpdateReq = true;
    }
    else if (ts800x_LL_Gpio_IT_Flag_Chk(TS_GPIO_PIN4)) {
        ts800x_LL_Gpio_IT_Flag_Chk(TS_GPIO_PIN4);
        ts800x_LL_Gpio_IT_Flag_Clr(TS_GPIO_PIN4);
        MTU_UpdateReq = true;
    }
}