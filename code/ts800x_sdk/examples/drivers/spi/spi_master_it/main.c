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

typedef  enum
{
    INT_START = 0,
    INT_RUNNING,
    INT_END,
} SPIS_INT_STS;

volatile uint8_t g_int_flag = INT_START;

/* Buffer used for transmission */
__attribute__((aligned(2))) uint8_t aTxBuffer[] = "****SPI - Two Boards communication based on IT ";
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
    LOG_I("spi init ok. 750KHz, mode0, 8bit.");

    /* spi master intrrupt enable */
    NVIC_EnableIRQ(SPIM1_IRQn);

    /* spi master transfer start */
    g_int_flag = INT_RUNNING;
    ts800x_HAL_SpiM_IT_Transmit(&SpimHandle, (uint8_t*)aTxBuffer, BUFFERSIZE);
    while (INT_RUNNING == g_int_flag);
    delay_ms(2);
    g_int_flag = INT_RUNNING;
    ts800x_HAL_SpiM_IT_Receive(&SpimHandle, (uint8_t*)aRxBuffer, BUFFERSIZE);
    while (INT_RUNNING == g_int_flag);

    switch(status)
    {
        case HAL_OK:
            /* Compare the sent and received buffers */
            if (Buffercmp((uint8_t *)aTxBuffer, (uint8_t *)aRxBuffer, BUFFERSIZE))
            {
                /* Transfer error in transmission process */
                Error_Handler();
            }
            LOG_I("spi master test success!");
            LOG_I("aRxbuffer:%s",&aRxBuffer[0]);

            break;
        case HAL_TIMEOUT:
            LOG_I("timeout!");
            Error_Handler();
            break;
        case HAL_ERROR:
            LOG_I("error!");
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
        if ((*pBuff1) != *pBuff2)
        {
            return Length;
        }
        pBuff1++;
        pBuff2++;
    }
    return 0;
}

static void Error_Handler(void)
{
    while (1)
    {
        ;
    }
}

void ts800x_HAL_SpiM_CpltCB(TS_HAL_SPIM_HANDLE_ts *hspim)
{

    g_int_flag = INT_END;
}

