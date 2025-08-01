/**
 ******************************************************************************
 * @file    main.c
 * @author  MCU Application Team
 * @brief   Main program body
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/
#include "ts800x.h"
#include <ts800x_hal_i2c.h>
#include "ts800x_ll_gpio.h"
#include "cfg_def_app.h"
#include "log.h"

#define I2C_DEVICE_ADDR 0x50
#define I2C_MEM_ADDR 0x00
#define I2C_MEM_SIZE I2C_MEMADD_SIZE_8BIT

/* Size of buffer */
#define BUFFERSIZE                       COUNTOF(aTxBuffer)

#define COUNTOF(__BUFFER__)   (sizeof(__BUFFER__) / sizeof(*(__BUFFER__)))

/* I2C handler declaration */
TS_HAL_I2C_HANDLE_ts I2C_Config;

__attribute__((aligned(2))) uint8_t aTxBuffer[] ={1, 2, 3, 4, 5, 6};
__attribute__((aligned(2))) uint8_t aRxBuffer[BUFFERSIZE];
/* Private function prototypes -----------------------------------------------*/
static void Error_Handler(void);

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
    I2C_Config.Init.I2C_Mode = I2C_MODE_MASTER;
    I2C_Config.Init.ClockSpeed = I2C_SPEED_FAST_ULTRA_1M;
    I2C_Config.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    I2C_Config.Init.OwnAddress1 = I2C_DEVICE_ADDR;
    ts800x_HAL_I2C_Init(&I2C_Config);
}

int main(void)
{
    uint8_t status = HAL_OK;
    /* system initial clock */
    void SystemInit(void);
    SystemInit();
    /* initial systick 1ms */
    ts800x_HAL_SysTick_Init(1);

    LOG_I("this is eeprom examples!!!");
    LOG_I("Copyright (c) Techstorm Semiconductor Inc.\n");

    i2c_init();
    NVIC_EnableIRQ(I2C0_IRQn);

    ts800x_HAL_I2C_Mem_Write(&I2C_Config, I2C_DEVICE_ADDR, I2C_MEM_ADDR,I2C_MEM_SIZE, aTxBuffer, BUFFERSIZE, 1000);
    delay_ms(2);
    status = ts800x_HAL_I2C_Mem_Read(&I2C_Config, I2C_DEVICE_ADDR, I2C_MEM_ADDR,I2C_MEM_SIZE, aRxBuffer, BUFFERSIZE, 1000);

    switch (status)
    {
        case HAL_OK:
            /* Compare the sent and received buffers */
            for (uint8_t i = 0; i < BUFFERSIZE; i++)
            {
                LOG_I("rxbuffer[%d]:%d\n",i,aRxBuffer[i]);
            }
            LOG_I("i2c test over!!!");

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


static void Error_Handler(void)
{
    while (1)
    {
        ;
    }
}