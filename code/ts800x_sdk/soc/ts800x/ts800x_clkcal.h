#ifndef __TS800X_CLKCAL_H__
#define __TS800X_CLKCAL_H__

// inc
#include "ts800x.h"
#include <stdint.h>

// macro
#ifndef CLKCAL_XTAL_FREQ
#define CLKCAL_XTAL_FREQ        (XTAL_FREQ * 1000000) // xtal frequency must equal or more than rc24m target frequency
#endif
#ifndef CLKCAL_RC24M_TGT_FREQ
#define CLKCAL_RC24M_TGT_FREQ   24000000        // target frequency
#endif
#ifndef CLKCAL_RC32K_TGT_FREQ
#define CLKCAL_RC32K_TGT_FREQ   32768
#endif
#ifndef CLKCAL_RC24M_CAL_MS
#define CLKCAL_RC24M_CAL_MS     10
#endif
#ifndef CLKCAL_RC32K_CAL_MS
#define CLKCAL_RC32K_CAL_MS     10
#endif

#define CLKCAL_CLK_CORNER       4       // 200K
#define CLKCAL_CLK_XT24M        3       // 24M
#define CLKCAL_CLK_XT32K        2       // 32K
#define CLKCAL_CLK_RC24M        1       // 24M
#define CLKCAL_CLK_RC32K        0       // 32K

#define RCO_FREQ_DEV_XO_SU      0.9
#define RCO_FREQ_DEV_XO_SU_INT  ((int)(RCO_FREQ_DEV_XO_SU * 100))

// func
void ts800x_ClkCal_DelayUs(int delay_us);
void ts800x_ClkCal_DelayMs(int delay_ms);
void ts800x_ClkCal_Reset(void);
void ts800x_ClkCal_DeInit(void);
void ts800x_ClkCal_Init(int refclk, int calclk, int cyc, int ie);
void ts800x_ClkCal_Enable(bool is_enable);
void ts800x_ClkCal_CalPool(int refclk, int calclk, int cyc);
void ts800x_ClkCal_Calint(int refclk, int calclk, int cyc);
void ts800x_ClkCal_RC24M_Calibration(void);
void ts800x_ClkCal_RC32k_Calibration(void);
#endif

