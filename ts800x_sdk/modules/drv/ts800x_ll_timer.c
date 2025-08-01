#include <stdint.h>
#include <assert.h>
#include "ts800x_ll_timer.h"
#include "ts800x_ll_gpio.h"


void ts800x_LL_Timer_Init(TIMER_TypeDef *TIMERx, TS_LL_TIMER_CTRL_INIT_ts *timer_struct)
{
    uint8_t timer_num = (TIMERx - TIMER0);
    TIMERx->CONTROL_REG = 0x04; // disable timer

    // LOG_I("TIMERx:%x\r\n", TIMERx);
    // LOG_I("num:%d\r\n", timer_num);
    // LOG_I("count:%d\r\n", TIMERx->LOAD_COUNT);
    // LOG_I("cr:%x\r\n", TIMERx->CONTROL_REG);

    /* set clk source */
    uint16_t clk = *(volatile uint32_t*)(SYS_CTRL_BASE + 0x30);
    clk &= ~(0x3 << (timer_num * 2));
    clk |= (timer_struct->timer_clk << (timer_num * 2));
    *(volatile uint16_t*)(SYS_CTRL_BASE + 0x30) = clk;

    if (TS_TIMER_CLK_SEL_PLL48M == timer_struct->timer_clk)
    {
        *(volatile uint8_t*)(0x42002000) |= 2;
        *(volatile uint32_t*)(SYS_CTRL_BASE + 0x24) &= ~(0X37 << 4);
        *(volatile uint32_t*)(SYS_CTRL_BASE + 0x24) |= (0X23 << 4);
    }

    /* set clk divide */
    uint32_t divide = *(volatile uint32_t*)(SYS_CTRL_BASE + 0x34) ;
    divide &= ~(0xf << (timer_num * 4));
    divide |= (timer_struct->timer_clk_divide << (timer_num * 4));
    *(volatile uint32_t*)(SYS_CTRL_BASE + 0x34) = divide;

    /* set timerx reg */
    uint8_t tmpcr;
    tmpcr = timer_struct->timer_pwm_en | timer_struct->timer_pwm0n100_en | timer_struct->timer_mode;
    TIMERx->CONTROL_REG |= tmpcr;
    TIMERx->LOAD_COUNT  = timer_struct->timer_loadcount;

    if (TS_TIMER_PWM_ENABLE == timer_struct->timer_pwm_en)
        TIMER_CFG->TIMER_LOAD_CCR[timer_num] = timer_struct->pwm_ccr;
}

void ts800x_LL_Timer_Struct_Init(TS_LL_TIMER_CTRL_INIT_ts *timer_struct)
{
    timer_struct->timer_pwm_en = TS_TIMER_PWM_DISABLE;
    timer_struct->timer_pwm0n100_en = TS_TIMER_PWM0N100_DISABLE;
    timer_struct->timer_mode = TS_TIMER_MODE_FREE_RUNNING;
    timer_struct->timer_loadcount = 0xffff;
    timer_struct->pwm_ccr = 0xffff;
    timer_struct->timer_clk = TS_TIMER_CLK_SEL_XTAL24M;
    timer_struct->timer_clk_divide = TS_TIMER_CLK_DIVIDE_2;
}

void ts800x_LL_Timer_State_Set(TIMER_TypeDef *TIMERx, FUNC_STATE_te NEWSTATE)
{
    // if (DISABLE != NEWSTATE)
    // {
    //     TIMERx->CONTROL_REG |= ENABLE;
    // }
    // else
    // {
    //     TIMERx->CONTROL_REG &= ~ENABLE;
    // }
    TIMERx->CONTROL_REG = (DISABLE != NEWSTATE) ? (TIMERx->CONTROL_REG | ENABLE) : (TIMERx->CONTROL_REG & ~ENABLE);
}

void ts800x_LL_Timer_IT_State_Set(TIMER_TypeDef *TIMERx, FUNC_STATE_te NEWSTATE)
{
    // if (DISABLE != NEWSTATE))
    // {
    //     TIMERx->CONTROL_REG &= ~TS_TIMER_INTR_DISABLE;

    // }
    // else
    // {
    //     TIMERx->CONTROL_REG |= TS_TIMER_INTR_DISABLE;
    // }
    TIMERx->CONTROL_REG = (DISABLE != NEWSTATE) ? (TIMERx->CONTROL_REG & ~TS_TIMER_INTR_DISABLE) : (TIMERx->CONTROL_REG | TS_TIMER_INTR_DISABLE);
}

IT_STATE_te ts800x_LL_Timer_Get_IT_State(TIMER_TypeDef *TIMERx)
{
    IT_STATE_te bitstatus = RESET;
    uint8_t itpos = 0;
    uint8_t timer_num = (TIMERx -TIMER0);

    itpos = (TIMER_CFG->TIMERS_INT_STATUS & (0x01 << (timer_num)));

    // if ((uint8_t)RESET != itpos)
    // {
    //     bitstatus = SET;
    // }
    // else
    // {
    //     bitstatus = RESET;
    // }
    bitstatus = ((uint8_t)RESET != itpos) ? SET : RESET;

    return bitstatus;
}

void ts800x_LL_Timers_IT_Clear(void)
{
    // *(volatile uint8_t*)(TIMER_BASE + 0xA4);
  uint8_t tmp = TIMER_CFG->TIMERS_EOI;
}

void ts800x_LL_Timer_IT_Clear(TIMER_TypeDef *TIMERx)
{
  // LOG_I("IVS:%x\r\n",TIMER_CFG->TIMERS_INT_STATUS);
  // LOG_I("RIF:%x\r\n",TIMER_CFG->TIMERS_RAW_INT_STATUS);
    uint8_t tmp = TIMERx->EOI;
}

__WEAK void ts800x_LL_Timer_CaptureCompareCB(void)
{

}

// void ts_timer_clock_sel (TS_LL_TIMER_TYPE_te TIMERx, TS_LL_TIMER_CLK_TYPE_te timer_clk)
// {
//   uint16_t tempreg = *(volatile uint32_t*)(SYS_CTRL_BASE + 0x30) ;
//   tempreg &= ~(0x3 << (TIMERx * 2));
//   tempreg |= (timer_clk << (TIMERx * 2));
//   *(volatile uint16_t*)(SYS_CTRL_BASE + 0x30) = tempreg;
//   if(timer_clk == TS_TIMER_CLK_SEL_PLL48M)
//       *(volatile uint32_t*)(SYS_CTRL_BASE + 0x24) &= ~(7 << 4);
//       *(volatile uint32_t*)(SYS_CTRL_BASE + 0x24) |= (3 << 4);

// }

// void ts_timer_clock_divide (TS_LL_TIMER_TYPE_te TIMERx, TS_LL_TIMER_CLK_DIVIDE_te timer_clk_divide)
// {
//   uint32_t tempreg = *(volatile uint32_t*)(SYS_CTRL_BASE + 0x34) ;
//   tempreg &= ~(0xf << (TIMERx * 4));
//   tempreg |= (timer_clk_divide << (TIMERx * 4));
//   *(volatile uint32_t*)(SYS_CTRL_BASE + 0x34) = tempreg;
// }




