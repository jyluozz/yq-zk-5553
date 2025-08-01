/**
  ******************************************************************************
  * @file    ts8001_it
  * @author  MCU AE Team
  * @Version V1.0.0
  * @Date    2024-08-19
  * @brief   Interrupt Service Routines.
  ******************************************************************************

  */

/* Includes ------------------------------------------------------------------*/
#include <ts800x_hal_spis.h>

extern TS_HAL_SPIS_HANDLE_ts SpisHandle;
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

void SPIS0_Handler(void)
{
    ts800x_HAL_SpiS_IRQHandler(&SpisHandle);
}


/************************ (C) COPYRIGHT Techstorm Semiconductor Inc. ***********/
/*************************************END OF FILE*******************************/
