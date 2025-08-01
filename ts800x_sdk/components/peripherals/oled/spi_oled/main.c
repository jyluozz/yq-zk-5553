/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "ts800x.h"

#include <ts800x_hal_spim.h>
#include "ts800x_ll_gpio.h"

#include "cfg_def_app.h"
#include "log.h"
#include "oled.h"

#define SPIM_CLK_PIN        TS_GPIO_PIN4
#define SPIM_CS_PIN         TS_GPIO_PIN5
#define SPIM_MOSI_PIN       TS_GPIO_PIN6
#define SPIM_MISO_PIN       TS_GPIO_PIN7

/* SPI handler declaration */
TS_HAL_SPIM_HANDLE_ts SpimHandle;

/* Private function prototypes -----------------------------------------------*/
static void Error_Handler(void);

void spi_Master_init(void)
{
  ts800x_LL_Gpio_Init(TS_GPIO_PIN10, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH3);
  ts800x_LL_Gpio_Init(TS_GPIO_PIN11, TS_GPIO_MODE_OUTPUT_PP, TS_GPIO_DRIVE_STRENTH3);
  ts800x_LL_Gpio_Set_Func(SPIM_CLK_PIN, TS_GPIO4_SPIM1_SCK);
  ts800x_LL_Gpio_Set_Func(SPIM_CS_PIN, TS_GPIO5_SPIM1_NCS);
  ts800x_LL_Gpio_Set_Func(SPIM_MOSI_PIN, TS_GPIO6_SPIM1_MOSI);
  ts800x_LL_Gpio_Set_Func(SPIM_MISO_PIN, TS_GPIO7_SPIM1_MISO);
  /* Set the SPI parameters */
  SpimHandle.Instance               = SPIM1;
  SpimHandle.Init.BaudRatePrescaler = SPIM_BAUDRATEPRESCALER_32;
  SpimHandle.Init.CLKPhase          = SPIM_PHASE_1EDGE;
  SpimHandle.Init.CLKPolarity       = SPIM_POLARITY_LOW;
  SpimHandle.Init.DataSize          = SPIM_DATASIZE_8BIT;

  if (HAL_OK != ts800x_HAL_SpiM_Init(&SpimHandle))
  {
      /* Initialization Error */
      Error_Handler();
  }
}

int main(void)
{
    /* system initial clock */
    void SystemInit(void);
    SystemInit();
    /* initial systick 1ms */
    ts800x_HAL_SysTick_Init(1);

    LOG_I("this is spi oled test!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");
    spi_Master_init();
    LOG_I("spi init ok. 750KHz, mode0, 8bit.");

    OLED_Init();
    OLED_ColorTurn(0);
    OLED_DisplayTurn(0);
    OLED_Refresh();
    OLED_Clear();
    OLED_ShowChinese(0, 0, 0, 16);  // 煜
    OLED_ShowChinese(18, 0, 1, 16); // 铨
    OLED_ShowChinese(36, 0, 2, 16); // 半
    OLED_ShowChinese(54, 0, 3, 16); // 导
    OLED_ShowChinese(72, 0, 4, 16); // 体
    OLED_ShowString(20, 32, "2014/05/01", 16);
    OLED_ShowString(0, 48, "ASCII:", 16);
    OLED_ShowString(63, 48, "CODE:", 16);
    OLED_Refresh();
    delay_ms(500);
    OLED_Clear();
    OLED_ShowChinese(0, 0, 0, 16);      // 16*16
    OLED_ShowChinese(16, 0, 0, 24);     // 24*24
    OLED_ShowChinese(24, 20, 0, 32);    // 32*32
    OLED_ShowChinese(64, 0, 0, 64);     // 64*64
    OLED_Refresh();
    delay_ms(500);
    OLED_Clear();
    OLED_ShowString(0, 0, "ABC", 12);   // 6*12
    OLED_ShowString(0, 12, "ABC", 16);  // 8*16
    OLED_ShowString(0, 28, "ABC", 24);  // 12*24
    OLED_Refresh();
    delay_ms(500);
    OLED_ScrollDisplay(5, 4);

    while (1)
    {
        ;
    }
}

static void Error_Handler(void)
{
    while (1)
    {
        ;
    }
}
