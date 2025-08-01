#include <stdint.h>

#include "ts800x_ll_gpio.h"


void ts800x_LL_Gpio_Set_Func(TS_LL_GPIO_PIN_NUM_te pinx, TS_LL_GPIO_FUNC_TYPE_te GPIOx_val)
{
    TS_GPIO_PORT_PIN_ts *x = (TS_GPIO_PORT_PIN_ts *)&pinx;

    uint32_t * reg = ( uint32_t *)GPIO_ATF_BASE;
    reg[x->port] &= ~(0x07 << (8 * x->num));
    reg[x->port] |= ((0x07 & GPIOx_val) << (8 * x->num));
}

static void gpio_set_mode(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_MODE_TYPE_te mode)
{
    TS_GPIO_PORT_PIN_ts *x = (TS_GPIO_PORT_PIN_ts *)&pin;

    uint32_t * reg = ( uint32_t *)GPIO_ATF_BASE;
    reg[x->port] &= ~(0xE0 << (8 * x->num));
    reg[x->port] |= ((0xE0 & mode) << (8 * x->num));
}

static void gpio_set_strenth(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_DRIVE_STRENTH_te strenth)
{
    TS_GPIO_PORT_PIN_ts *x = (TS_GPIO_PORT_PIN_ts *)&pin;

    uint32_t * reg = ( uint32_t *)GPIO_ATF_BASE;
    reg[x->port] &= ~(0x18 << (8 * x->num));
    reg[x->port] |= ((0x18 & strenth) << (8 * x->num));
}

void ts800x_LL_Gpio_Init(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_MODE_TYPE_te mode, TS_LL_GPIO_DRIVE_STRENTH_te strenth)
{
    ts800x_LL_Gpio_Set_Func(pin, TS_GPIO0_GPIO);
    gpio_set_mode(pin, mode);

    // if((TS_GPIO_MODE_OUTPUT_OD == mode) || (TS_GPIO_MODE_OUTPUT_PP == mode))
    // {
    //     GPIO_INOUT->GPIO_OE |= (1 << pin);
    // }
    // else
    // {
    //     GPIO_INOUT->GPIO_OE &= ~(1 << pin);
    // }
    GPIO_INOUT->GPIO_OE = ((TS_GPIO_MODE_OUTPUT_OD == mode) || (TS_GPIO_MODE_OUTPUT_PP == mode)) ? (GPIO_INOUT->GPIO_OE | (1 << pin)) : (GPIO_INOUT->GPIO_OE & ~(1 << pin));
    gpio_set_strenth(pin, strenth);
}

bool ts800x_LL_Gpio_Read_Input_PinState(TS_LL_GPIO_PIN_NUM_te pin)
{
    return GPIO_INOUT->GPIO_I >> pin & 0x1;
}

uint32_t ts800x_LL_Gpio_Read_Input_RegState(void)
{
    return GPIO_INOUT->GPIO_I;
}

bool ts800x_LL_Gpio_Read_Output_PinState(TS_LL_GPIO_PIN_NUM_te pin)
{
    return GPIO_INOUT->GPIO_O >> pin & 0x1;
}

uint32_t ts800x_LL_Gpio_Read_Output_RegState(void)
{
    return GPIO_INOUT->GPIO_O;
}

void ts800x_LL_Gpio_Set_Output(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_LEVEL_STATE_te flag)
{
    // if (LOW != flag)
    //     GPIO_INOUT->GPIO_O |= (HIGH << pin);
    // else
    //     GPIO_INOUT->GPIO_O &= ~(HIGH << pin);
    GPIO_INOUT->GPIO_O = (LOW != flag) ? (GPIO_INOUT->GPIO_O | (HIGH << pin)) : (GPIO_INOUT->GPIO_O & ~(HIGH << pin));
}

void ts800x_LL_Gpio_Output_Set(TS_LL_GPIO_PIN_NUM_te pin)
{
    GPIO_INOUT->GPIO_O_SET = (HIGH << pin);
}

void ts800x_LL_Gpio_Output_Clr(TS_LL_GPIO_PIN_NUM_te pin)
{
    GPIO_INOUT->GPIO_O_CLR = (HIGH << pin);
}

void ts800x_LL_Gpio_Output_Toggle(TS_LL_GPIO_PIN_NUM_te pin)
{
    uint32_t sta = (HIGH << pin);

    if (GPIO_INOUT->GPIO_O & sta)
        GPIO_INOUT->GPIO_O_CLR = (HIGH << pin);
    else
        GPIO_INOUT->GPIO_O_SET = (HIGH << pin);
}

void ts800x_LL_Gpio_Set_IT(TS_LL_GPIO_PIN_NUM_te pin, TS_LL_GPIO_IT_EDGE_te GPIO_IT, FUNC_STATE_te NewState)
{
    if (DISABLE != NewState)
    {
        GPIO_INTR->GPIO_IE |= (uint32_t) (ENABLE << pin);
        *(uint32_t*)(GPIO_INTR_BASE + GPIO_IT) |= (uint32_t)(ENABLE << pin);
    }
    else
    {
        GPIO_INTR->GPIO_IE &= ~((uint32_t)(ENABLE << pin));
        *(uint32_t*)(GPIO_INTR_BASE + GPIO_IT) &= ~((uint32_t)(ENABLE << pin));
    }
}

IT_STATE_te ts800x_LL_Gpio_Get_IT_State(TS_LL_GPIO_PIN_NUM_te pin)
{
    return (GPIO_INOUT->GPIO_I >> pin & 0x1) ? SET: RESET;
}

void ts800x_LL_Gpio_IT_Flag_Clr(TS_LL_GPIO_PIN_NUM_te pin)
{
    GPIO_INTR->GPIO_MIS |= (0x01 << pin);
    GPIO_INTR->GPIO_IS |= (0x01 << pin);
}

bool ts800x_LL_Gpio_IT_Flag_Chk(TS_LL_GPIO_PIN_NUM_te pin)
{
    return (((GPIO_INTR->GPIO_MIS & (0x01 << pin)) && (GPIO_INTR->GPIO_IS & (0x01 << pin))));
}

