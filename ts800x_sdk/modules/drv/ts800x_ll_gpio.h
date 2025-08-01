#ifndef __TS800X_LL_GPIO_H__
#define __TS800X_LL_GPIO_H__

#include <stdbool.h>
#include "ts800x_hal_def.h"

typedef enum
{
    TS_GPIO_PIN0 = 0x00,
    TS_GPIO_PIN1,
    TS_GPIO_PIN2,
    TS_GPIO_PIN3,
    TS_GPIO_PIN4,
    TS_GPIO_PIN5,
    TS_GPIO_PIN6,
    TS_GPIO_PIN7,
    TS_GPIO_PIN8,
    TS_GPIO_PIN9,
    TS_GPIO_PIN10,
    TS_GPIO_PIN11,
    TS_GPIO_PIN12,
    TS_GPIO_PIN13,
    TS_GPIO_PIN14,
    TS_GPIO_PIN15,
    TS_GPIO_PIN16,
    TS_GPIO_PIN17,
    TS_GPIO_PIN18,
    TS_GPIO_PIN19,
    TS_GPIO_PIN20,
    TS_GPIO_PIN21,
    TS_GPIO_PIN22,
    TS_GPIO_PIN23,
} TS_LL_GPIO_PIN_NUM_te;

typedef enum
{
    TS_GPIO_MODE_INPUT_FLOATING = 0x00 ,
    TS_GPIO_MODE_INPUT_PULLUP   = 0x20 ,
    TS_GPIO_MODE_INPUT_PULLDOWN = 0x40,
    TS_GPIO_MODE_ANALOG         = 0x60 ,
    TS_GPIO_MODE_OUTPUT_OD      = 0x80,
    TS_GPIO_MODE_OUTPUT_PP      = 0x01,
} TS_LL_GPIO_MODE_TYPE_te;

typedef enum
{
    TS_GPIO_DRIVE_STRENTH0 = 0x00 , //drive current ~3mA
    TS_GPIO_DRIVE_STRENTH1 = 0x08 , //drive current ~9mA
    TS_GPIO_DRIVE_STRENTH2 = 0x10 , //drive current ~15mA
    TS_GPIO_DRIVE_STRENTH3 = 0x18 , //drive current ~21mA
} TS_LL_GPIO_DRIVE_STRENTH_te;

typedef enum
{
    TS_GPIO0_GPIO           = 0,
    TS_GPIO0_JTAG_TCLK      = 1,
    TS_GPIO0_I2C0_SCL       = 2,
    TS_GPIO0_SPIM0_NCS      = 3,
    TS_GPIO0_UART0_CTS      = 4,
    TS_GPIO0_SPIS0_NCS      = 5,
    TS_GPIO0_QDEC_X_A       = 6,
    TS_GPIO0_PWM_0          = 7,

    TS_GPIO1_GPIO           = 0,
    TS_GPIO1_JTAG_TMS       = 1,
    TS_GPIO1_I2C0_SDA       = 2,
    TS_GPIO1_SPIM0_SCK      = 3,
    TS_GPIO1_UART0_RTS      = 4,
    TS_GPIO1_SPIS0_SCK      = 5,
    TS_GPIO1_QDEC_X_B       = 6,
    TS_GPIO1_PWM_1          = 7,

    TS_GPIO2_GPIO           = 0,
    TS_GPIO2_JTAG_TRSTB     = 1,
    TS_GPIO2_UART0_RX       = 2,
    TS_GPIO2_SPIM0_MOSI     = 3,
    TS_GPIO2_UART1_CTS      = 4,
    TS_GPIO2_SPIS0_MOSI     = 5,
    TS_GPIO2_QDEC_Y_A       = 6,
    TS_GPIO2_PWM_2          = 7,

    TS_GPIO3_GPIO           = 0,
    TS_GPIO3_RESERVED       = 1,
    TS_GPIO3_UART0_TX       = 2,
    TS_GPIO3_SPIM0_MISO     = 3,
    TS_GPIO3_UART1_RTS      = 4,
    TS_GPIO3_SPIS0_MISO     = 5,
    TS_GPIO3_QDEC_Y_B       = 6,
    TS_GPIO3_PWM_3          = 7,

    TS_GPIO4_GPIO           = 0,
    TS_GPIO4_QSPI_NCS       = 1,
    TS_GPIO4_UART1_RX       = 2,
    TS_GPIO4_SPIM1_SCK      = 3,
    TS_GPIO4_SPIS0_NCS      = 4,
    TS_GPIO4_UART0_RX       = 5,
    TS_GPIO4_QDEC_Z_A       = 6,
    TS_GPIO4_PWM_4          = 7,

    TS_GPIO5_GPIO           = 0,
    TS_GPIO5_QSPI_D3        = 1,
    TS_GPIO5_UART1_TX       = 2,
    TS_GPIO5_SPIM1_NCS      = 3,
    TS_GPIO5_SPIS0_SCK      = 4,
    TS_GPIO5_UART0_TX       = 5,
    TS_GPIO5_QDEC_Z_B       = 6,
    TS_GPIO5_PWM_5          = 7,

    TS_GPIO6_GPIO           = 0,
    TS_GPIO6_QSPI_CLK       = 1,
    TS_GPIO6_I2C0_SCL       = 2,
    TS_GPIO6_SPIM1_MOSI     = 3,
    TS_GPIO6_SPIS0_MOSI     = 4,
    TS_GPIO6_UART1_RX       = 5,
    TS_GPIO6_QDEC_LED       = 6,
    TS_GPIO6_PWM_6          = 7,

    TS_GPIO7_GPIO           = 0,
    TS_GPIO7_QSPI_D2        = 1,
    TS_GPIO7_I2C0_SDA       = 2,
    TS_GPIO7_SPIM1_MISO     = 3,
    TS_GPIO7_SPIS0_MISO     = 4,
    TS_GPIO7_UART1_TX       = 5,
    TS_GPIO7_CLK_32K        = 6,
    TS_GPIO7_PWM_7          = 7,

    TS_GPIO8_GPIO           = 0,
    TS_GPIO8_QSPI_D0        = 1,
    TS_GPIO8_UART0_RX       = 2,
    TS_GPIO8_SPIM0_NCS      = 3,
    TS_GPIO8_UART1_CTS      = 4,
    TS_GPIO8_SPIS0_NCS      = 5,
    TS_GPIO8_QDEC_X_A       = 6,
    TS_GPIO8_PWM_0          = 7,

    TS_GPIO9_GPIO           = 0,
    TS_GPIO9_QSPI_D1        = 1,
    TS_GPIO9_UART0_TX       = 2,
    TS_GPIO9_SPIM0_SCK      = 3,
    TS_GPIO9_UART1_RTS      = 4,
    TS_GPIO9_SPIS0_SCK      = 5,
    TS_GPIO9_QDEC_X_B       = 6,
    TS_GPIO9_PWM_0_N        = 7,

    TS_GPIO10_GPIO          = 0,
    TS_GPIO10_QSPI_NCS      = 1,
    TS_GPIO10_UART1_RX      = 2,
    TS_GPIO10_SPIM0_MOSI    = 3,
    TS_GPIO10_UART0_CTS     = 4,
    TS_GPIO10_SPIS0_MOSI    = 5,
    TS_GPIO10_QDEC_Y_A      = 6,
    TS_GPIO10_PWM_1         = 7,

    TS_GPIO11_GPIO          = 0,
    TS_GPIO11_QSPI_D3       = 1,
    TS_GPIO11_UART1_TX      = 2,
    TS_GPIO11_SPIM0_MISO    = 3,
    TS_GPIO11_UART0_RTS     = 4,
    TS_GPIO11_SPIS0_MISO    = 5,
    TS_GPIO11_QDEC_Y_B      = 6,
    TS_GPIO11_PWM_1_N       = 7,

    TS_GPIO12_GPIO          = 0,
    TS_GPIO12_QSPI_CLK      = 1,
    TS_GPIO12_I2C0_SCL      = 2,
    TS_GPIO12_SPIM1_SCK     = 3,
    TS_GPIO12_SPIS0_NCS     = 4,
    TS_GPIO12_UART0_RX      = 5,
    TS_GPIO12_QDEC_Z_A      = 6,
    TS_GPIO12_PWM_2         = 7,

    TS_GPIO13_GPIO          = 0,
    TS_GPIO13_QSPI_D2       = 1,
    TS_GPIO13_I2C0_SDA      = 2,
    TS_GPIO13_SPIM1_NCS     = 3,
    TS_GPIO13_SPIS0_SCK     = 4,
    TS_GPIO13_UART0_TX      = 5,
    TS_GPIO13_QDEC_Z_B      = 6,
    TS_GPIO13_PWM_2_N       = 7,

    TS_GPIO14_GPIO          = 0,
    TS_GPIO14_QSPI_D0       = 1,
    TS_GPIO14_UART0_RX      = 2,
    TS_GPIO14_SPIM1_MOSI    = 3,
    TS_GPIO14_SPIS0_MOSI    = 4,
    TS_GPIO14_UART1_RX      = 5,
    TS_GPIO14_QDEC_LED      = 6,
    TS_GPIO14_PWM_3         = 7,

    TS_GPIO15_GPIO          = 0,
    TS_GPIO15_QSPI_D1       = 1,
    TS_GPIO15_UART0_TX      = 2,
    TS_GPIO15_SPIM1_MISO    = 3,
    TS_GPIO15_SPIS0_MISO    = 4,
    TS_GPIO15_UART1_TX      = 5,
    TS_GPIO15_CLK_24M       = 6,
    TS_GPIO15_PWM_3_N       = 7,

    TS_GPIO16_GPIO          = 0,
    TS_GPIO16_QSPI_NCS      = 1,
    TS_GPIO16_UART1_RX      = 2,
    TS_GPIO16_SPIM0_NCS     = 3,
    TS_GPIO16_I2C0_SCL      = 4,
    TS_GPIO16_SPIS0_NCS     = 5,
    TS_GPIO16_QDEC_X_A      = 6,
    TS_GPIO16_PWM_4         = 7,

    TS_GPIO17_GPIO          = 0,
    TS_GPIO17_QSPI_D3       = 1,
    TS_GPIO17_UART1_TX      = 2,
    TS_GPIO17_SPIM0_SCK     = 3,
    TS_GPIO17_I2C0_SDA      = 4,
    TS_GPIO17_SPIS0_SCK     = 5,
    TS_GPIO17_QDEC_X_B      = 6,
    TS_GPIO17_PWM_4_N       = 7,

    TS_GPIO18_GPIO          = 0,
    TS_GPIO18_QSPI_CLK      = 1,
    TS_GPIO18_I2C0_SCL      = 2,
    TS_GPIO18_SPIM0_MOSI    = 3,
    TS_GPIO18_UART1_CTS     = 4,
    TS_GPIO18_SPIS0_MOSI    = 5,
    TS_GPIO18_QDEC_Y_A      = 6,
    TS_GPIO18_PWM_5         = 7,

    TS_GPIO19_GPIO          = 0,
    TS_GPIO19_QSPI_D2       = 1,
    TS_GPIO19_I2C0_SDA      = 2,
    TS_GPIO19_SPIM0_MISO    = 3,
    TS_GPIO19_UART1_RTS     = 4,
    TS_GPIO19_SPIS0_MISO    = 5,
    TS_GPIO19_QDEC_Y_B      = 6,
    TS_GPIO19_PWM_5_N       = 7,

    TS_GPIO20_GPIO          = 0,
    TS_GPIO20_QSPI_D0       = 1,
    TS_GPIO20_UART0_RX      = 2,
    TS_GPIO20_SPIM1_SCK     = 3,
    TS_GPIO20_SPIS0_NCS     = 4,
    TS_GPIO20_I2C0_SCL      = 5,
    TS_GPIO20_QDEC_Z_A      = 6,
    TS_GPIO20_PWM_6         = 7,

    TS_GPIO21_GPIO          = 0,
    TS_GPIO21_QSPI_D1       = 1,
    TS_GPIO21_UART0_TX      = 2,
    TS_GPIO21_SPIM1_NCS     = 3,
    TS_GPIO21_SPIS0_SCK     = 4,
    TS_GPIO21_I2C0_SDA      = 5,
    TS_GPIO21_QDEC_Z_B      = 6,
    TS_GPIO21_PWM_6_N       = 7,

    TS_GPIO22_GPIO          = 0,
    TS_GPIO22_I2C0_SCL      = 1,
    TS_GPIO22_UART1_RX      = 2,
    TS_GPIO22_SPIM1_MOSI    = 3,
    TS_GPIO22_SPIS0_MOSI    = 4,
    TS_GPIO22_QSPI_CLK      = 5,
    TS_GPIO22_QDEC_LED      = 6,
    TS_GPIO22_PWM_7         = 7,

    TS_GPIO23_GPIO          = 0,
    TS_GPIO23_I2C0_SDA      = 1,
    TS_GPIO23_UART1_TX      = 2,
    TS_GPIO23_SPIM1_MISO    = 3,
    TS_GPIO23_SPIS0_MISO    = 4,
    TS_GPIO23_QSPI_NCS      = 5,
    TS_GPIO23_CLK_48M       = 6,
    TS_GPIO23_PWM_7_N       = 7,
} TS_LL_GPIO_FUNC_TYPE_te;

typedef enum {
    TS_GPIO_IT_HIGH    = 0x30,
    TS_GPIO_IT_LOW     = 0x40,
    TS_GPIO_IT_RISING  = 0x50,
    TS_GPIO_IT_FALLING = 0x60,
} TS_LL_GPIO_IT_EDGE_te;

typedef enum {LOW = 0, HIGH = !LOW} TS_LL_GPIO_LEVEL_STATE_te;

typedef struct
{
    uint8_t num:2,   /*!<gpio pin */
            port:3;  /*!<gpio port */
} TS_GPIO_PORT_PIN_ts;

/**
  * @brief GPIO multiplex function configuration
  * @param  pinx  Specific GPIO pin number
  * @param  val  pin mux function
  * @note  The serial number of the multiplex pin must be the same
  */
void ts800x_LL_Gpio_Set_Func(TS_LL_GPIO_PIN_NUM_te pinx, TS_LL_GPIO_FUNC_TYPE_te GPIOx_val);
/**
  * @brief GPIO init
  * @param  pin  Specific GPIO pin number,This parameter can be a value of @ref TS_LL_GPIO_PIN_NUM_te
  * @param  mode  gpio working mode,This parameter can be a value of @ref TS_LL_GPIO_MODE_TYPE_te
  * @param  strenth  I/O drive current,This parameter can be a value of @ref TS_LL_GPIO_DRIVE_STRENTH_te
  */
void ts800x_LL_Gpio_Init(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_MODE_TYPE_te mode, TS_LL_GPIO_DRIVE_STRENTH_te strenth);

bool ts800x_LL_Gpio_Read_Input_PinState(TS_LL_GPIO_PIN_NUM_te pin);
uint32_t ts800x_LL_Gpio_Read_Input_RegState(void);
bool ts800x_LL_Gpio_Read_Output_PinState(TS_LL_GPIO_PIN_NUM_te pin);
uint32_t ts800x_LL_Gpio_Read_Output_RegState(void);
void ts800x_LL_Gpio_Set_Output(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_LEVEL_STATE_te flag);
void ts800x_LL_Gpio_Output_Set(TS_LL_GPIO_PIN_NUM_te pin);
void ts800x_LL_Gpio_Output_Clr(TS_LL_GPIO_PIN_NUM_te pin);
void ts800x_LL_Gpio_Output_Toggle(TS_LL_GPIO_PIN_NUM_te pin);
void ts800x_LL_Gpio_Set_IT(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_IT_EDGE_te GPIO_IT, FUNC_STATE_te NewState);
IT_STATE_te ts800x_LL_Gpio_Get_IT_State(TS_LL_GPIO_PIN_NUM_te pin);
void ts800x_LL_Gpio_IT_Flag_Clr(TS_LL_GPIO_PIN_NUM_te pin);
bool ts800x_LL_Gpio_IT_Flag_Chk(TS_LL_GPIO_PIN_NUM_te pin);


#endif
