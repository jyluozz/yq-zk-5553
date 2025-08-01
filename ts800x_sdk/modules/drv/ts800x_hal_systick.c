#include "ts800x_hal_systick.h"
#include "cfg_def_app.h"

#define NEW_SYS_TICKS

static uint32_t sys_ticks = 0;

#ifdef NEW_SYS_TICKS
static uint32_t sys_ticks_step = 1;
#endif

void ts800x_HAL_SysTick_Handler(void)
{
    #ifdef NEW_SYS_TICKS
    sys_ticks += sys_ticks_step;
    #else
    sys_ticks += 1;
    #endif
}

void ts800x_HAL_SysTick_Init(uint32_t Tick_ms)
{
    sys_ticks = 0;
    #ifdef NEW_SYS_TICKS
    sys_ticks_step = Tick_ms;
    SysTick->LOAD = (uint32_t)(SDK_HCLK_MHZ * Tick_ms / SYSTICK_RATE_HZ - 1UL);
    #else
    SysTick->LOAD = (uint32_t)(SDK_HCLK_MHZ / SYSTICK_RATE_HZ / Tick_ms - 1UL);
    #endif
    SysTick->VAL  = 0UL;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk   |
                    SysTick_CTRL_ENABLE_Msk;
    /* Enable interrupt */
    NVIC_EnableIRQ(SysTick_IRQn);
    NVIC_SetPriority(SysTick_IRQn, IRQ_MED_PRIORITY);
}

uint32_t ts800x_HAL_SysTick_Get(void)
{
    return sys_ticks;
}

// static int32_t ts800x_HAL_SysTick_TimeTick_Diff(uint32_t time0, uint32_t time1)
// {
//     int32_t diff = time0 - time1;
//     return diff;
// }

bool ts800x_HAL_SysTick_Poll_Timeout(uint32_t start_tick, uint32_t timeout, bool (*poll)(va_list), ...)
{
    va_list ap;
    uint32_t end_tick = start_tick + timeout;
    do
    {
        if (poll)
        {
            va_start(ap, poll);
            if (poll(ap))
            {
                return false;
            }
        }
    // } while (0 > ts800x_HAL_SysTick_TimeTick_Diff(sys_ticks, end_tick));
    } while (sys_ticks < end_tick);
    return true;
}

void ts800x_HAL_SysTick_Stop()
{
    SysTick->CTRL = 0;
    SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;
}
