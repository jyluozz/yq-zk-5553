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

#include <ts800x_hal_spim.h>
#include "ts800x_ll_gpio.h"

#define SPIM_CLK_PIN        TS_GPIO_PIN4
#define SPIM_CS_PIN         TS_GPIO_PIN5
#define SPIM_MOSI_PIN       TS_GPIO_PIN6
#define SPIM_MISO_PIN       TS_GPIO_PIN7

/* Size of buffer */
#define BUFFERSIZE                       COUNTOF(aTxBuffer)

#define COUNTOF(__BUFFER__)   (sizeof(__BUFFER__) / sizeof(*(__BUFFER__)))

/* SPI handler declaration */
TS_HAL_SPIM_HANDLE_ts SpimHandle;

/* Buffer used for transmission */
__attribute__((aligned(2))) uint8_t aTxBuffer[] = "****SPI - Two Boards communication based on Polling ";
__attribute__((aligned(2))) uint8_t aRxBuffer[BUFFERSIZE];

/* Private function prototypes -----------------------------------------------*/
static void Error_Handler(void);
static uint16_t Buffercmp(uint8_t* pBuff1, uint8_t* pBuff2, uint16_t Length);

static void delay_ms(uint32_t us)
{
    uint32_t i, k;

    for (i = 0; i < us; i++)
    {
        for (k = 0; k < 900 * 6; k++)
        __NOP();
    }
}

void spi_master_init(void)
{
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
    uint8_t status = HAL_OK;
    /* system initial clock */
    void SystemInit(void);
    SystemInit();
    /* initial systick 1ms */
    ts800x_HAL_SysTick_Init(1);

    LOG_I("this is spi master test!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");
    spi_master_init();
    LOG_I("spi init ok. 750KHz, mode0, 8bit.\n");

    // status = ts800x_HAL_SpiM_Transmit(&SpimHandle, (uint8_t*)aTxBuffer, BUFFERSIZE, 10000);
    // delay_ms(2);
    // if(HAL_OK == status)
    // status = ts800x_HAL_SpiM_Receive(&SpimHandle, (uint8_t*)aRxBuffer, BUFFERSIZE, 10000);

    status = ts800x_HAL_SpiM_TransmitReceive(&SpimHandle, (uint8_t*)aTxBuffer, (uint8_t*)aRxBuffer, BUFFERSIZE, 10000);
    LOG_I("aRxbuffer:%s\n", &aRxBuffer[0]);

    switch(status)
    {
        case HAL_OK:
            /* Compare the sent and received buffers */
            Buffercmp((uint8_t *)aTxBuffer, (uint8_t *)aRxBuffer, BUFFERSIZE-1);
            LOG_I("spi master test success!\n");
            break;
        case HAL_TIMEOUT:
            LOG_I("timeout!\n");
            Error_Handler();
            break;
        case HAL_ERROR:
            LOG_I("error!\n");
            Error_Handler();
            break;
        default:
            break;
    }

    while(1)
    {
        ;
    }
}

static uint16_t Buffercmp(uint8_t* pBuff1, uint8_t* pBuff2, uint16_t Length)
{
    while (Length--)
    {
        if((*pBuff1) != *pBuff2)
        {
            Error_Handler();
        }
        pBuff1++;
        pBuff2++;
    }

    return 0;
}

static void Error_Handler(void)
{
    LOG_I("data error!\n");
    while (1)
    {
        ;
    }
}

