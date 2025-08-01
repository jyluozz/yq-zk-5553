#include "cfg_def_app.h"
#include "ts800x.h"
#include "log.h"

void SystemInit (void)
{
   // *(volatile int *)(0x40000024) |= ((2 << 8) | (2 << 4) | (1 << 10));   //switch cpu clk to xtal@24M

    *(volatile uint32_t*)0x40080000 |= 0x100;// en last brank RAM
    AON_CTRL->AON_CTRL0 = 0xFA;

    FEED_WTD(TS_FEED_WDG_TIME);

    SCB->VTOR = 0x10000000;

//#ifdef TS_DEBUG_LOG_EN
//	TS_LOG_INIT();
//#endif
  //  __enable_irq();
}

