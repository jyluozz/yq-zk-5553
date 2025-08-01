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

#include "ts800x_ll_timer.h"

//#define UART_INT



TS_LL_TIMER_CTRL_INIT_ts TIMER6_Config;


//TIMER 计时1ms示例 (1/24M*2*12000=1ms)
void time6_init(void)
{
    ts800x_LL_Timer_Struct_Init(&TIMER6_Config);
    TIMER6_Config.timer_mode = TS_TIMER_MODE_USER_DEFINED;  	// 用户自己自由定义count数值，（如果选择：free_mode模式，计数器数值为最大值65535）
    TIMER6_Config.timer_clk = TS_TIMER_CLK_SEL_PLL48M;     		// 时钟选择
    TIMER6_Config.timer_clk_divide = TS_TIMER_CLK_DIVIDE_2; 	// 时钟分频，默认为二分频
    TIMER6_Config.timer_loadcount = 24;                  		// 定义count数值,当前设定下以24M时钟计数器自减
    TIMER6_Config.pwm_ccr = 25;                        			// 当前设定下以24M时钟计数器自减,高电平周期
    TIMER6_Config.timer_pwm_en = TS_TIMER_PWM_ENABLE;      		// pwm使能位
    TIMER6_Config.timer_pwm0n100_en = TS_TIMER_PWM0N100_ENABLE; //pwmn使能
    ts800x_LL_Timer_Init(TIMER6,&TIMER6_Config);
    ts800x_LL_Timer_State_Set(TIMER6,DISABLE);

    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN20, TS_GPIO20_PWM_6);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN21, TS_GPIO21_PWM_6_N);
    /* Enable interrupt */
    // NVIC_SetPriority(TIMER5_IRQn, IRQ_CRITICAL_PRIORITY);
    //NVIC_EnableIRQ(TIMER6_IRQn);
    ts800x_LL_Timer_State_Set(TIMER6,ENABLE);
    ts800x_LL_Timer_IT_State_Set(TIMER6,ENABLE);
    LOG_I("timer6 init ok. Freq:1000Hz.");
}

int main(void)
{
    void SystemInit (void);
    SystemInit();
    ts800x_HAL_SysTick_Init(1);

    time6_init();

    while(1)
    {
    }
}
