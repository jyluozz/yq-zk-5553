#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"

void ts800x_Otp_LoadCfgInfo(void);
void ts800x_Otp_ApplyCfgInfo(void);

void SystemInit (void)
{
    *(volatile int *)(0x40000024) |= ((2 << 8) | (2 << 4) | (1 << 10));   //switch cpu clk to xtal@24M

    #ifndef TS_EN_WDG
    // wdt_en=0
    SYS_CTRL->WDT_CFG = 0x00;
    #endif

    SCB->VTOR = 0x10000000;

    ts800x_Otp_LoadCfgInfo();
    ts800x_Otp_ApplyCfgInfo();
	
#ifdef APP_CFG_DBG_LOG
	TS_LOG_INIT();
#endif
    __enable_irq();
}

