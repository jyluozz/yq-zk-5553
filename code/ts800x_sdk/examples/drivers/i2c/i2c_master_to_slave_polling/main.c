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
#include <ts800x_hal_i2c.h>
#include "ts800x_ll_gpio.h"

#define IIC_DEVICE_ADDR 0x5A
#define I2C_MASTER
#ifdef I2C_MASTER
#define I2C_MODE I2C_MODE_MASTER
#else
#define I2C_MODE I2C_MODE_SLAVE
#endif

/* Size of buffer */
#define BUFFERSIZE                       COUNTOF(aTxBuffer)

#define COUNTOF(__BUFFER__)   (sizeof(__BUFFER__) / sizeof(*(__BUFFER__)))

/* I2C handler declaration */
TS_HAL_I2C_HANDLE_ts I2C_Config;

/* Buffer used for transmission */
__attribute__((aligned(2))) uint8_t aTxBuffer[] = "****I2C - Two Boards communication based on Polling";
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

void i2c_init(void)
{
    /* Configure the GPIO AF */
    /* SCL------------GPIO20 */
    /* SDA------------GPIO21 */
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN20, TS_GPIO20_I2C0_SCL);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN21, TS_GPIO21_I2C0_SDA);

    I2C_Config.Instance = I2C;
    I2C_Config.Init.I2C_Mode = I2C_MODE;
    I2C_Config.Init.ClockSpeed = I2C_SPEED_FAST_400K;
    I2C_Config.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    I2C_Config.Init.OwnAddress1 = IIC_DEVICE_ADDR;

    if(ts800x_HAL_I2C_Init(&I2C_Config) != HAL_OK)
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
    LOG_I("this is i2c test!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");

    i2c_init();
    NVIC_EnableIRQ(I2C0_IRQn);
    #ifdef I2C_MASTER
    status = ts800x_HAL_I2C_Master_Transmit(&I2C_Config, IIC_DEVICE_ADDR,aTxBuffer, BUFFERSIZE, 10000);
    delay_ms(2);
    if (HAL_OK == status)
        status = ts800x_HAL_I2C_Master_Receive(&I2C_Config, IIC_DEVICE_ADDR,aRxBuffer, BUFFERSIZE, 10000);
    #else
    status = ts800x_HAL_I2C_Slave_Receive(&I2C_Config, IIC_DEVICE_ADDR,aRxBuffer, BUFFERSIZE, 10000);
    if (HAL_OK == status)
        status = ts800x_HAL_I2C_Slave_Transmit(&I2C_Config, IIC_DEVICE_ADDR,aTxBuffer, BUFFERSIZE, 10000);
    #endif
    LOG_I("i2c rxbuffer:%s",&aRxBuffer[0]);

    switch(status)
    {
        case HAL_OK:
            /* Compare the sent and received buffers */
            if (Buffercmp((uint8_t *)aTxBuffer, (uint8_t *)aRxBuffer, BUFFERSIZE))
            {
                /* Transfer error in transmission process */
                Error_Handler();
            }
            LOG_I("i2c communication success!");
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