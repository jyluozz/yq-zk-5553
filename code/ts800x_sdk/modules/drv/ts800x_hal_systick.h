#ifndef _TS800X_HAL_SYSTICK_H_
#define _TS800X_HAL_SYSTICK_H_
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

#include "cfg_def_app.h"

#include "ts800x_hal_def.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SYSTICK_RATE_HZ
#define SYSTICK_RATE_HZ (1000)
#endif


void ts800x_HAL_SysTick_Handler(void);

/**
  * @brief  systick init.
  * @note
  * @param  Tick_ms  Systick periodic time,The unit is ms.
  * @retval null
  */
void ts800x_HAL_SysTick_Init(uint32_t Tick_ms);

/**
  * @brief  systick init.
  * @note
  * @param  null
  * @retval Systick count value,The unit is ms.
  */
uint32_t ts800x_HAL_SysTick_Get(void);

bool ts800x_HAL_SysTick_Poll_Timeout(uint32_t start_tick, uint32_t timeout, bool (*poll)(va_list), ...);

void ts800x_HAL_SysTick_Stop(void);

__attribute__((always_inline)) static inline int32_t ts800x_HAL_SysTick_TimeTick_Diff(uint32_t time0, uint32_t time1)
{
    int32_t diff = (int32_t)(time0 - time1);
    return diff;
}

#ifdef __cplusplus
}
#endif

#endif
