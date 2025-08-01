
#ifndef __TS_HAL_TIMER_H__
#define __TS_HAL_TIMER_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "ts800x_hal_def.h"
#include "ts800x_hal_systick.h"

#define TS_TIMER_PWM0N100_ENABLE    (0X10)
#define TS_TIMER_PWM0N100_DISABLE   (0X00)

#define TS_TIMER_PWM_ENABLE         (0x08)
#define TS_TIMER_PWM_DISABLE        (0x00)

#define TS_TIMER_INTR_ENABLE        (0x00)
#define TS_TIMER_INTR_DISABLE       (0x04)

#define TS_TIMER_MODE_USER_DEFINED  (0x02)
#define TS_TIMER_MODE_FREE_RUNNING  (0x00)

typedef enum
{
    TS_TIMER0_GPIO0 = 0x00,
    TS_TIMER1_GPIO1,
    TS_TIMER2_GPIO2,
    TS_TIMER3_GPIO3,
    TS_TIMER4_GPIO4,
    TS_TIMER5_GPIO5,
    TS_TIMER6_GPIO6,
    TS_TIMER7_GPIO7,
    TS_TIMER0_GPIO8,
    TS_TIMER1_GPIO10,
    TS_TIMER2_GPIO12,
    TS_TIMER3_GPIO14,
    TS_TIMER4_GPIO16,
    TS_TIMER5_GPIO18,
    TS_TIMER6_GPIO20,
    TS_TIMER7_GPIO22,
    TS_TIMER0_N_GPIO9,
    TS_TIMER1_N_GPIO11,
    TS_TIMER2_N_GPIO13,
    TS_TIMER3_N_GPIO15,
    TS_TIMER4_N_GPIO17,
    TS_TIMER5_N_GPIO19,
    TS_TIMER6_N_GPIO21,
    TS_TIMER7_N_GPIO23,
} TS_LL_TIMER_GPIO_MAP_te;

// typedef enum
// {
// 	TIMER0  = 0x00,
// 	TIMER1 ,
// 	TIMER2 ,
// 	TIMER3 ,
// 	TIMER4 ,
// 	TIMER5 ,
// 	TIMER6 ,
// 	TIMER7 ,
// } TS_LL_TIMER_TYPE_te;


typedef enum
{
    TS_TIMER_CLK_SEL_XTAL24M = 0X00,
    TS_TIMER_CLK_SEL_RC24M ,
    TS_TIMER_CLK_SEL_PLL48M ,
} TS_LL_TIMER_CLK_TYPE_te;

typedef enum
{
    TS_TIMER_CLK_DIVIDE_2 = 0X00,
    TS_TIMER_CLK_DIVIDE_4 ,
    TS_TIMER_CLK_DIVIDE_8 ,
    TS_TIMER_CLK_DIVIDE_16 ,
    TS_TIMER_CLK_DIVIDE_32 ,
    TS_TIMER_CLK_DIVIDE_64 ,
    TS_TIMER_CLK_DIVIDE_128 ,
    TS_TIMER_CLK_DIVIDE_256 ,
    TS_TIMER_CLK_DIVIDE_512 ,
    TS_TIMER_CLK_DIVIDE_1024 ,
    TS_TIMER_CLK_DIVIDE_2048 ,
    TS_TIMER_CLK_DIVIDE_4096 ,
    TS_TIMER_CLK_NO_DIVIDE ,
} TS_LL_TIMER_CLK_DIVIDE_te;

typedef struct
{
    uint8_t timer_pwm_en;
    uint8_t timer_pwm0n100_en;
    uint8_t timer_mode;
    uint16_t timer_loadcount;
    uint16_t pwm_ccr;
    uint16_t timer_clk;
    uint32_t timer_clk_divide;
} TS_LL_TIMER_CTRL_INIT_ts;


void ts800x_LL_Timer_Init(TIMER_TypeDef *TIMERx, TS_LL_TIMER_CTRL_INIT_ts *timer_struct);
void ts800x_LL_Timer_Struct_Init(TS_LL_TIMER_CTRL_INIT_ts *timer_struct);
// void ts800x_LL_Timer_Gpio_Init(TS_LL_TIMER_TYPE_te TIMER_GPIOx);
//uint16_t ts800x_LL_Timer_Count_Value(TS_LL_TIMER_TYPE_te TIMERx);
void ts800x_LL_Timer_State_Set(TIMER_TypeDef *TIMERx, FUNC_STATE_te STATE);
void ts800x_LL_Timer_IT_State_Set(TIMER_TypeDef *TIMERx, FUNC_STATE_te NEWSTATE);

IT_STATE_te ts800x_LL_Timer_Get_IT_State(TIMER_TypeDef *TIMERx);
void ts800x_LL_Timer_IT_Clear(TIMER_TypeDef *TIMERx);
void ts800x_LL_Timers_IT_Clear(void);

void ts800x_LL_Timer_CaptureCompareCB(void);

#ifdef __cplusplus
}
#endif

#endif // _ts800x_hal_timer_h_