/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"

#include <ts800x_hal_systick.h>
#include <ts800x_hal_uart.h>
#include "ts800x_ll_gpio.h"

//#define UART_INT

static uint8_t buff[10];
static uint8_t sta;

TS_HAL_UART_HANDLE_ts UART_Config;

void uart_init(void)
{
    UART_Config.Instance = UART0;
    UART_Config.Init.BaudRate = 921600;
    UART_Config.Init.WordLength = UART_BYTESIZE8;
    UART_Config.Init.StopBits = UART_STOPBITS1;
    UART_Config.Init.Parity = UART_NOPARITY;
    ts800x_HAL_Uart_Init(&UART_Config);

    ts800x_LL_Gpio_Init(TS_GPIO_PIN20, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH1);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN20, TS_GPIO20_UART0_RX);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN21, TS_GPIO21_UART0_TX);

#ifdef	UART_INT
    /* Enable interrupt */
    NVIC_EnableIRQ(UART0_IRQn);
#endif

}

#ifdef	UART_INT
void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    LOG_I("Data received, loopback test.");
    ts800x_HAL_Uart_IT_Transmit(&UART_Config, buff, 10);
}

void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    sta = true;
}
#endif

int main(void)
{
    void SystemInit (void);
    SystemInit();
    ts800x_HAL_SysTick_Init(1);

    LOG_I("this is uart test!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");
    uart_init();
    LOG_I("uart init ok. 921600,n,1.");
    sta = false;
    LOG_I("Please pass in 10 bytes by uart");
#ifdef	UART_INT
    ts800x_HAL_Uart_IT_Receive(&UART_Config, buff, 10);
#endif

    while(1)
    {
        #ifdef	UART_INT
        if(sta == true)
        {
            LOG_I("Please pass in 10 bytes by uart again !");
            ts800x_HAL_Uart_IT_Receive(&UART_Config, buff, 10);
            sta = false;
        }
        #else
        if(HAL_OK == ts800x_HAL_Uart_Receive(&UART_Config, buff, 5, 1000))
        {
            LOG_I("Data received, loopback test.");
            ts800x_HAL_Uart_Transmit(&UART_Config, buff, 5, 1000);
            LOG_I("Please pass in 10 bytes by uart again !");
        }
        #endif
    }
}
