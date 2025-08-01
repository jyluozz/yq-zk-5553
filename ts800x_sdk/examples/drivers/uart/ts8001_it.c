/**
  ******************************************************************************
  * @file    ts8001_it.c
  * @author  MCU AE Team
  * @Version V1.0.0
  * @Date    2024-08-19
  * @brief   Interrupt Service Routines.
  ******************************************************************************

  */

/* Includes ------------------------------------------------------------------*/

#include <ts800x_hal_uart.h>

extern TS_HAL_UART_HANDLE_ts UART_Config;

/******************************************************************************/
/*           Cortex-M0+ Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */


void NMI_Handler(void)
{
    while (1);

}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
    while (1);
}


/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{

}


/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{

}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
    ts800x_HAL_SysTick_Handler();
}

void UART0_Handler(void)
{
    ts800x_HAL_UartX_IRQHandler(&UART_Config);
}



/************************ (C) COPYRIGHT Techstorm Semiconductor Inc. ***********/
/*************************************END OF FILE*******************************/
