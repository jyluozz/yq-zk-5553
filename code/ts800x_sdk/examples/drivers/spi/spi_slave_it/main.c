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

#include <ts800x_hal_spis.h>
#include "ts800x_ll_gpio.h"

#define SPIS_CLK_PIN        TS_GPIO_PIN5
#define SPIS_CS_PIN         TS_GPIO_PIN4
#define SPIS_MOSI_PIN       TS_GPIO_PIN6
#define SPIS_MISO_PIN       TS_GPIO_PIN7

/* Size of buffer */
#define BUFFERSIZE                       COUNTOF(aTxBuffer)
#define COUNTOF(__BUFFER__)   (sizeof(__BUFFER__) / sizeof(*(__BUFFER__)))

typedef  enum
{
    INT_START = 0,
    INT_RUNNING,
    INT_END,
} SPIS_INT_STS;
volatile uint8_t g_int_flag = INT_START;

/* SPI handler declaration */
TS_HAL_SPIS_HANDLE_ts SpisHandle;

/* Buffer used for transmission */
__attribute__((aligned(2))) uint8_t aTxBuffer[] = "****SPI - Two Boards communication based on it ";
__attribute__((aligned(2))) uint8_t aRxBuffer[BUFFERSIZE];

/* Private function prototypes -----------------------------------------------*/
static void Error_Handler(void);
static uint16_t Buffercmp(uint8_t* pBuff1, uint8_t* pBuff2, uint16_t Length);

void SPIS_init(void)
{
    ts800x_LL_Gpio_Set_Func(SPIS_CLK_PIN, TS_GPIO5_SPIS0_SCK);
    ts800x_LL_Gpio_Set_Func(SPIS_CS_PIN, TS_GPIO4_SPIS0_NCS);
    ts800x_LL_Gpio_Set_Func(SPIS_MOSI_PIN, TS_GPIO6_SPIS0_MOSI);
    ts800x_LL_Gpio_Set_Func(SPIS_MISO_PIN, TS_GPIO7_SPIS0_MISO);
    /* Set the SPI parameters */
    SpisHandle.Instance               = SPIS;
    SpisHandle.Init.CLKPhase          = SPIS_PHASE_1EDGE;
    SpisHandle.Init.CLKPolarity       = SPIS_POLARITY_LOW;
    SpisHandle.Init.DataSize          = SPIS_DATASIZE_8BIT;

    if (HAL_OK != ts800x_HAL_SpiS_Init(&SpisHandle))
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

    LOG_I("this is spi slave transfer!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");
    SPIS_init();
    LOG_I("spi init ok. mode0, 8bit.");

    /* spi slave intrrupt enable */
    NVIC_EnableIRQ(SPIS0_IRQn);

    /* spi slave transfer start */
    g_int_flag=INT_RUNNING;
    ts800x_HAL_SpiS_IT_Receive(&SpisHandle, (uint8_t*)aRxBuffer, BUFFERSIZE);
    while (INT_RUNNING == g_int_flag);
    g_int_flag = INT_RUNNING;
    ts800x_HAL_SpiS_IT_Transmit(&SpisHandle, (uint8_t*)aRxBuffer, BUFFERSIZE);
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
            LOG_I("spi slave transfer success!");
            LOG_I("aRxbuffer:%s", &aRxBuffer[0]);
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

    while (1)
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

void ts800x_HAL_SpiS_CpltCB(TS_HAL_SPIS_HANDLE_ts *hspi)
{
    g_int_flag = INT_END;
}
