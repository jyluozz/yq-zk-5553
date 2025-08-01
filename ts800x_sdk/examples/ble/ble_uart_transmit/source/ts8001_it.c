#include "ts8001_it.h"
#include "ts800x.h"
#include "ts800x_ll_timer.h"
#include "ts800x_hal_uart.h"


extern TS_HAL_UART_HANDLE_ts UART_Config;
//extern TS_LL_TIMER_CTRL_INIT_ts TIMER5_Config;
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

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
    ts800x_HAL_SysTick_Handler();
}
/**
  * @brief This function handles timerx.
  */
void UART0_Handler(void)
{
    ts800x_HAL_UartX_IRQHandler(&UART_Config);
}

/**
  * @brief This function handles timerx.
  */
void TIMER5_Handler(void)
{
    if (ts800x_LL_Timer_Get_IT_State(TIMER5) == SET)
    {
        ts800x_LL_Timer_IT_Clear(TIMER5);
        ts800x_LL_Timer_CaptureCompareCB();
    }
}