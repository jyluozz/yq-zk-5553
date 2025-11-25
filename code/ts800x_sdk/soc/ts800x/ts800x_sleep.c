#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ts800x_sleep.h"

#ifdef TS_EN_DEEP_SLEEP

#include "ts800x_rtc.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"

#include "hci_driver.h"

#include "ts800x_vtimer.h"

// #define CALC_USE_GLOBAL_VALUE

#define TS800X_SLEEP_ADDR_LIST_SIZE     (sizeof(addr_list) / sizeof(uint32_t))
#ifdef TS_RSTR_MORE_CR_REGS
#define MORE_CR_REG_NR                  (sizeof(more_cr_regs)  / sizeof(uint32_t))
#endif


static uint32_t * g_save_buf;

#ifdef TS_SAVE_UART0_REGS
static uint32_t * uart0_save_buf;
#endif
#ifdef TS_SAVE_UART1_REGS
static uint32_t * uart1_save_buf;
#endif

static volatile uint32_t sleep_wakeup_reason;
static volatile bool sleep_is_enable = false;

static uint32_t addr_list[] =
{
    /////////////////////////////////////////////// REGS///////////////////////////////////
    /* Device regs */
    // #if defined(TS_SAVE_UART1_REGS) && defined(TS_CMD_CTRL_EN_IT_RX)
    // #ifdef TS_CPU_E902
    // (uint32_t)&CLIC->CLICINT[UART1_IRQn],
    // #else
    // (uint32_t)&NVIC->IP[UART1_IRQn >> 2],
    // #endif
    // #endif
    (uint32_t)&NVIC->IP[0], (uint32_t)&NVIC->IP[1], (uint32_t)&NVIC->IP[2], (uint32_t)&NVIC->IP[3],
    (uint32_t)&NVIC->IP[4], (uint32_t)&NVIC->IP[5], (uint32_t)&NVIC->IP[6], (uint32_t)&NVIC->IP[7],

    0x400000B4, 0x400000B8,

    // #ifdef TS_CPU_E902
    // (uint32_t)&CLIC->CLICINT[RTC_IRQn],
    // #else
    // (uint32_t)&NVIC->IP[RTC_IRQn >> 2],
    // #endif

    /* GPIO regs */
    0x40010200, 0x40010204, 0x40010208, 0x4001020C, 0x40010210, 0x40010214, 0x40010300, 0x40010304,
    0x40010010,
    #ifndef TS_RSTR_MORE_CR_REGS
    0x40010030, 0x40010040,
    #endif
    0x40010170, 0x40010180, 0x40010190, 0x400101A0, 0x40010140,

    /* SPIS regs */

    /* ... */
};

#ifdef CALC_USE_GLOBAL_VALUE
static volatile uint8_t _Sleep_AddrListCnt = TS800X_SLEEP_ADDR_LIST_SIZE;
#define _SLEEP_ADDR_LIST_CNT    _Sleep_AddrListCnt
#else
#define _SLEEP_ADDR_LIST_CNT    TS800X_SLEEP_ADDR_LIST_SIZE
#endif

#ifdef TS_RSTR_MORE_CR_REGS
uint32_t  more_cr_regs[] =
{
    0x40010030, 0x40010040,
    (uint32_t)&NVIC->IP[RADIO_TICK_IRQn >> 2],
    (uint32_t)&NVIC->IP[RADIO_DMA_IRQn >> 2],

    // #ifdef EN_DYNAMIC_AGC
    // 0x42001104,
    // #endif
};
#ifdef CALC_USE_GLOBAL_VALUE
static volatile uint8_t _MoreCR_RegsCnt = MORE_CR_REG_NR;
#define _MORE_CR_REG_CNT    _MoreCR_RegsCnt
#else
#define _MORE_CR_REG_CNT    MORE_CR_REG_NR
#endif
#endif

#if defined(TS_SAVE_UART0_REGS) || defined(TS_SAVE_UART1_REGS)

#define IER_DLL 5
#define IER_DLF (sizeof(uart_addr_idx_list) - 1)

uint8_t uart_addr_idx_list[] =
{
    TS_UART_LCR, TS_UART_LCR_EXT,  TS_UART_FCR, TS_UART_MCR,  TS_UART_IER,
    TS_UART_DLL, TS_UART_DLH, TS_UART_DLF,
};


static void ts800x_sleep_save_uart_reg_info(uint32_t * uart, uint32_t * save_buf)
{
    volatile uint32_t * uart_reg_base = (volatile uint32_t *)uart;

    for (int i = 0; i < sizeof(uart_addr_idx_list); i++)
    {
        if (i == IER_DLL)
        {
            ts800x_HAL_Uart_Wait_Idle(uart);

            uart_reg_base[TS_UART_LCR] |= 0x80; //LCR_DLAB
        }

        save_buf[i] = uart_reg_base[uart_addr_idx_list[i]];
    }
}

void ts800x_sleep_restore_uart_reg_info(uint32_t * uart, uint32_t * save_buf)
{
    volatile uint32_t * uart_reg_base = (volatile uint32_t *)uart;

    for (int i = 0; i < sizeof(uart_addr_idx_list); i++)
    {
        if (i == IER_DLL)
        {
            ts800x_HAL_Uart_Wait_Idle(uart);

            uart_reg_base[TS_UART_LCR] |= 0x80; //LCR_DLAB
        }

        uart_reg_base[uart_addr_idx_list[i]] = save_buf[i];

        if (i == IER_DLF)
        {
            uart_reg_base[TS_UART_LCR] &= (~0x80); //LCR_DLAB
        }
    }
}
#endif

static void ts800x_sleep_save_reg_info_ext()
{
    uint8_t i = 0;

    for (i = 0; i < _SLEEP_ADDR_LIST_CNT; i++)
    {
        g_save_buf[i] = *(uint32_t *)addr_list[i];
    }

#ifdef TS_RSTR_MORE_CR_REGS
    for (i = 0; i < _MORE_CR_REG_CNT; i++)
    {
        g_save_buf[i + _SLEEP_ADDR_LIST_CNT] = *(uint32_t *)more_cr_regs[i];
    }
#endif

#ifdef TS_SAVE_UART0_REGS
    //maybe need to de-init uart gpio
    ts800x_sleep_save_uart_reg_info((uint32_t*)UART0_BASE, uart0_save_buf);
#endif

#ifdef TS_SAVE_UART1_REGS
    //maybe need to de-init uart gpio
    ts800x_sleep_save_uart_reg_info((uint32_t*)UART1_BASE, uart1_save_buf);
#endif
}

static void _TS800X_Sleep_restore_reg_info_ext()
{
    #ifdef TS_SAVE_UART0_REGS
    ts800x_sleep_restore_uart_reg_info((uint32_t*)UART0_BASE, uart0_save_buf);
    #endif

    #ifdef TS_SAVE_UART1_REGS
    ts800x_sleep_restore_uart_reg_info((uint32_t*)UART1_BASE, uart1_save_buf);
    #endif

    for (uint8_t i = 0; i < _SLEEP_ADDR_LIST_CNT; i++)
    {
        *(uint32_t *)addr_list[i] = g_save_buf[i];
    }
}

#ifdef TS_BLE_HOST_V0
uint8_t bt_conn_can_sleep_check();
#endif

static bool ts800x_Sleep_IsAllowed(void)
{
    if (0 == sleep_is_enable) return 0;

    #ifdef TS_BLE_HOST_V0
    if (!bt_conn_can_sleep_check()) return 0;
    #endif

    return 1;
}

SleepModes Bt_SleepMode_Check(void);
#ifndef TS_OTP_ROM_APP
#ifdef TS_BLE_HOST_V0
uint8_t hci_core_sleep_check();
#endif

#ifndef TS_OTP_ROM
__RAM_CODE_SECTION
#endif
SleepModes Bt_SleepMode_Check(void)
{
    #ifdef TS_BLE_HOST_V0
    if (!hci_core_sleep_check()) return SLEEPMODE_RUNNING;
    #endif

    return Bt_Controller_SleepMode_Check();
}
#endif

#ifdef CONFIG_OTP_PROGRAM
extern void (*otp_init_ptr)(void);
#ifdef TS_OTP_ROM_USE_OTP_INIT
#ifdef TS_CPU_E902
void (*otp_init)(void) = (void *)0x00000102;
#else
void (*otp_init)(void) = (void *)(0x000002f8 | 1);
#endif
#endif
#endif

//#ifdef CONFIG_FLASH_PROGRAM
// Description: set flash power GPIO state, from output '1' to '0'
// NOTE:
//   1) if more than one GPIO, invoke this function more than one times
#ifndef TS_OTP_ROM_APP
#ifndef TS_OTP_ROM
__RAM_CODE_SECTION
#endif
void flash_power_off(int p){
    #ifdef CONFIG_FLASH_PROGRAM
    int t;
    t = GPIO_INOUT->GPIO_O;
    t = t & (~(1<<p));
    GPIO_INOUT->GPIO_O = t;
    #endif
}
#endif

__RAM_CODE_SECTION
void qspi_regs_restore()
{
    #ifdef CONFIG_FLASH_PROGRAM
//    REG_WRT(0x40010208, QSPI_VDD_FUNC_REG_VAL);
    REG_WRT(0x40010214, QSPI_VDD_FUNC_REG_VAL);
    REG_WRT(0x4001020C, QSPI_FLASH_FUNC_REG1_VAL);
    REG_WRT(0x40010210, QSPI_FLASH_FUNC_REG2_VAL);
    REG_WRT(0x40010300, QSPI_REMAP_REG_VAL);

    #ifndef TS_RSTR_MORE_CR_REGS
    REG_WRT_OR(0x40010030, QSPI_VDD_OE_REG_VAL);
    REG_WRT_OR(0x40010040, QSPI_VDD_O_REG_VAL);
    #endif
    #endif
}

extern void (* restore_more_ext_cr_regs)(void);
extern void (*qspi_regs_restore_ptr)();
//#endif

extern void (*gpio_regs_restore_before_rel_gpio_hold_ptr)();

__RAM_CODE_SECTION
void gpio_regs_restore_before_rel_gpio_hold()
{//the gpio regs restore here, will not be put into addr_list
    #ifndef TS_RSTR_MORE_CR_REGS
    REG_WRT_BITS(0x40010030, 5, 5, 1);
    REG_WRT_BITS(0x40010040, 5, 5, 1);
    #endif
}

uint32_t calc_and_set_sleep_dur();
void ll_conn_process_before_sleep();
void ts800x_Sleep_CriticalWork(void);
extern uint8_t  is_vtimer_to;

#define MAX_GPIO_NR  24
extern uint32_t   unused_gpio_mask_when_sleep;

void ts800x_cfg_wakeup_gpio(uint32_t gpio_mask, uint8_t is_n_wakeup)
{
    // unused_gpio_mask_when_sleep &= ~gpio_mask;

    for (int i = 0; i < MAX_GPIO_NR; i++)
    {
        if ((gpio_mask >> i) & 0x1)
        {
            uint32_t func_val = is_n_wakeup ? 0x20 : 0x40;
            //TODO: if has remap, need to cfg remap regs
            ts800x_LL_Gpio_Set_Func(i, func_val);
        }
    }

    /* Setup the Wakeup Source */
    if (!is_n_wakeup)
    {
        AON_CTRL->WAKEUP_CTRL1 = 0;
        AON_CTRL->WAKEUP_CTRL0 = gpio_mask;
    }
    else
    {
        AON_CTRL->WAKEUP_CTRL0 = 0;
        AON_CTRL->WAKEUP_CTRL1 = gpio_mask;
    }
}

#ifndef TS_OTP_ROM_USE_OTP_INIT
#define OTP_PWR_ON()  \
do \
{ \
    uint32_t val = *(volatile uint32_t *)0x42002008; \
    *(volatile uint32_t *)0x42002004 |= 0x202; \
    val &= (~0x7F); \
    val |= ((0x1 << 6) | 0x2C); \
    *(volatile uint32_t *)0x42002008 = val; \
}while(0)

extern volatile uint8_t  need_pwr_on;
uint8_t otp_pwr_st;
uint8_t on_sleep_st;

void sleep_pwr_ctrl(uint8_t enlp, uint8_t prv_tm);

extern void (*otp_powup_ptr)();
extern void (*otp_powdown_ptr)();
extern void delay_us(uint32_t us);

// __RAM_CODE_SECTION
// void otp_pwr_delay(uint8_t us)
// {
//     uint32_t st_tms = REG_RD(0x42000104);
//     while((REG_RD(0x42000104) - st_tms) < us);
// }

#ifdef CLK_CMP_TEST
uint32_t test_cnts;
// uint8_t need_print_flag;
#endif

__RAM_CODE_SECTION
void otp_powup()
{
    if (!on_sleep_st) return;
    if (otp_pwr_st) return;

    otp_pwr_st = 1;

    REG_WRT_BITS(0x42002008, 5, 0, 0x1E);

    SET_OTP_CTRL(PENVDD2_VDD2(1));
    delay_us(1); //Tpens 1us
	SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1));
    delay_us(5); //Tpls 5us
	SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1)|PDSTB(1));
    delay_us(1);  //Tsas 2us
	//start otp read
	SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1)|PDSTB(1)|PCE(1));
    delay_us(6); //5us

    // uint32_t st_tms = RADIO_BASEBAND_RDO_TMR->RTMR_VAL;
    // wait_cnts = 0;
    // while((RADIO_BASEBAND_RDO_TMR->RTMR_VAL - st_tms) < 2)
    // {
    //     wait_cnts++;
    // }

    // REG_WRT(0x20005E14, wait_cnts);

    // uint32_t otp_val_chk_val = *(uint32_t *)0x1f803f80;
    // while(otp_val_chk_val != 0x1a140200);

    #ifdef CLK_CMP_TEST
    // if ((REG_RD(0x42000104) - test_cnts) >= 30 * 60 * 1000 * 1000)
    // {
    //     need_pwr_on = 1;
    // }

    // extern uint8_t on_sleep_st;
    // if (on_sleep_st)
    // {
    //     need_pwr_on = 1;
    //     // need_print_flag = 1;
    // }
    #endif
}

#define CHG_PRV_WKUP_CHK_TMS    16
#define CHG_PRV_WKUP_CHK_TM_US  (16 * 1000 * 1000)
#define CHG_PRV_WKUP_NEW_CYCLS  0xFFFF
void ts800x_Sleep_Update_Pre_Wakeup_cycles(uint16_t chg_prv_tms, uint32_t chg_prv_tm_us, uint16_t new_cycls_32k);

__RAM_CODE_SECTION
void otp_powdown()
{
    if (!on_sleep_st) return;
    if (need_pwr_on) return;

    SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1)|PDSTB(1));
    // delay(1);  //Tash 10ns
	SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1));
    // delay(50); //Tplh 0ns
	SET_OTP_CTRL(PENVDD2_VDD2(1));
    // delay(50); //Tpenh 0ns
    SET_OTP_CTRL(0);

    REG_WRT_BITS(0x42002008, 5, 0, 0);

    otp_pwr_st = 0;

    ts800x_Sleep_Update_Pre_Wakeup_cycles(CHG_PRV_WKUP_CHK_TMS, CHG_PRV_WKUP_CHK_TM_US, CHG_PRV_WKUP_NEW_CYCLS);
}

#endif

void ts800x_Sleep_Wakeup_Init(void);
uint32_t val_0x40000024;

__RAM_CODE_SECTION
void otp_pwr_on()
{
    #ifdef TS_EN_WDG
    FEED_WTD(1);
    #endif

    ts800x_Sleep_Wakeup_Init();

    // extern uint32_t sleep_32k_wakeup_flag;
    // if(0 == sleep_32k_wakeup_flag)
    // {
    //     sleep_32k_wakeup_flag = 0x12345678;
    // }

    #ifdef TS_OTP_ROM_USE_OTP_INIT
    otp_init();

    REG_WRT(0x40000024, val_0x40000024);
    #else
    OTP_PWR_ON();
    #endif

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    REG_WRT(0x42000100, 0x1701);

    otp_pwr_st = 0;

    otp_powup();

	// SET_OTP_CTRL(PENVDD2_VDD2(1)|PLDO(1)|PDSTB(1)|PCE(1));

    // uint32_t st_tms = REG_RD(0x42000104);
    // while((REG_RD(0x42000104) - st_tms) < 10);

    // uint32_t otp_val_chk_val = *(uint32_t *)0x1f803f80;
    // while(otp_val_chk_val != 0x1a140200);
    #endif
}

// #define GPIO4_MONITOR_EN    1   // tx_en
// #define GPIO5_MONITOR_EN    1   // rx_en
// #define GPIO6_MONITOR_EN    1   // sync_det
// #define GPIO7_MONITOR_EN    1   // crcerr

// __RAM_CODE_SECTION
// void set_monitor(void){
//     // var
//     int t;
//     // clear gpio function
//     if(GPIO4_MONITOR_EN){
//         t = GPIO_ATF->GPIO_CFG_1;
//         t = t & 0xffffff00;
//         GPIO_ATF->GPIO_CFG_1 = t;
//     }
//     if(GPIO5_MONITOR_EN){
//         t = GPIO_ATF->GPIO_CFG_1;
//         t = t & 0xffff00ff;
//         GPIO_ATF->GPIO_CFG_1 = t;
//     }
//     if(GPIO6_MONITOR_EN){
//         t = GPIO_ATF->GPIO_CFG_1;
//         t = t & 0xff00ffff;
//         GPIO_ATF->GPIO_CFG_1 = t;
//     }
//     if(GPIO7_MONITOR_EN){
//         t = GPIO_ATF->GPIO_CFG_1;
//         t = t & 0x00ffffff;
//         GPIO_ATF->GPIO_CFG_1 = t;
//     }
//     // set monitor_on
//     t = 0;
//     t = t | (GPIO4_MONITOR_EN << 0);
//     t = t | (GPIO5_MONITOR_EN << 1);
//     t = t | (GPIO6_MONITOR_EN << 2);
//     t = t | (GPIO7_MONITOR_EN << 3);
//     // SYS_CTRL->MONITOR_ON = t;
//      *(volatile uint32_t *)0x40000154 = t;
//     // set gpio_oe
//     t = GPIO_INOUT->GPIO_OE;
//     t = t | (GPIO4_MONITOR_EN << 4);
//     t = t | (GPIO5_MONITOR_EN << 5);
//     t = t | (GPIO6_MONITOR_EN << 6);
//     t = t | (GPIO7_MONITOR_EN << 7);
//     GPIO_INOUT->GPIO_OE = t;
// }

#ifdef TS_RSTR_MORE_CR_REGS
__RAM_CODE_SECTION
static void restore_more_regs_when_not_wakeup_fully()
{
    for (uint8_t j = 0; j < _MORE_CR_REG_CNT; j++)
    {
        *(uint32_t *)more_cr_regs[j] = g_save_buf[j + _SLEEP_ADDR_LIST_CNT];
    }
}
#endif

// extern uint8_t  adc_fixed_gain;
extern uint8_t  gpio_vdd_pin1;
extern uint8_t  gpio_vdd_pin2;
// void set_monitor();

void ts800x_Sleep_Init()
{
    // adc_fixed_gain = ADC_FIXED_GAIN;
    unused_gpio_mask_when_sleep = TS_WHEN_SLEEP_GPIO_MASK;

    #ifdef CONFIG_OTP_PROGRAM
    otp_init_ptr = otp_pwr_on;

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    otp_powup_ptr = otp_powup;
    otp_powdown_ptr = otp_powdown;
    #endif
    #endif

    #ifdef CONFIG_FLASH_PROGRAM
    qspi_regs_restore_ptr = qspi_regs_restore;
    #endif

    #ifdef TS_RSTR_MORE_CR_REGS
    restore_more_ext_cr_regs = restore_more_regs_when_not_wakeup_fully;
    #endif

    #ifdef TS_FLASH_VDDIO_PIN1
    gpio_vdd_pin1 = TS_FLASH_VDDIO_PIN1;
    #endif
    #ifdef TS_FLASH_VDDIO_PIN2
    gpio_vdd_pin2 = TS_FLASH_VDDIO_PIN2;
    #endif

    gpio_regs_restore_before_rel_gpio_hold_ptr = gpio_regs_restore_before_rel_gpio_hold;
}

void ts800x_Sleep_Set_Enable(bool sleep_enable)
{
    sleep_is_enable = sleep_enable;
}

bool ts800x_Sleep_IsEnable(void)
{
    return sleep_is_enable;
}

#ifdef CLK_CMP_TEST
static uint16_t hh, mm, ss, msms;
#ifdef TS_CPU_E902
extern uint32_t test_cnts;
#endif

static uint16_t last_rm_us;
void clk_test_set_time(uint8_t h, uint8_t m, uint8_t s)
{
    hh = h;
    mm = m;
    ss = s;

    last_rm_us = 0;
    test_cnts = REG_RD(0x42000104);

    // printf("set current time: %d:%d:%d\n", (int)h, (int)m, (int)s);
}

void clk_test_calc_local_tm(uint8_t np)
{
    // static uint8_t prv_mm = 1;
    // need_print_flag = 0;
    uint32_t  cur_tm = REG_RD(0x42000104);
    uint32_t  elps_tm = cur_tm - test_cnts + last_rm_us;

    uint32_t eh = 0;
    // uint32_t em = 0;
    uint32_t rmus = elps_tm;

    // uint32_t eh = (elps_tm)/ ((60 * 60 * 1000 * 1000UL));
    // uint32_t rmus = (elps_tm - eh * ((60 * 60 * 1000 * 1000UL)));

    uint32_t em =  rmus / (60 * 1000 * 1000);
    rmus -= (em * (60 * 1000 * 1000));

    uint32_t es = rmus / (1000 * 1000);
    rmus -= (es * (1000 * 1000));

    uint32_t ems = rmus / 1000;

    last_rm_us = (rmus - ems * 1000);

    test_cnts = cur_tm;

    msms += ems;
    if (msms >= 1000)
    {
        ss++;
        msms -= 1000;
    }

    ss += es;
    if (ss >= 60)
    {
        mm++;
        ss -= 60;
    }

    mm += em;
    if (mm >= 60)
    {
        hh++;
        mm -= 60;
    }

    hh += eh;
    if (hh > 23) hh -= 24;

    // if ((mm & 0x1) != prv_mm)
    if (np)
    {
        // prv_mm = (mm & 0x1);
        // printf("local time: %u:%u:%u:%u\n", (unsigned int)hh, (unsigned int)mm, (unsigned int)ss, (unsigned int)msms);
    }
}
#endif

static void _TS800X_InternalSleep(SleepModes sleepMode, uint32_t gpioWakeBitMask, uint32_t gpionWakeBitMask)
{
    #ifndef TS_RSTR_MORE_CR_REGS
    uint32_t reg_save_buf[_SLEEP_ADDR_LIST_CNT];
    #else
    uint32_t reg_save_buf[_SLEEP_ADDR_LIST_CNT + _MORE_CR_REG_CNT];
    #endif

    val_0x40000024 = *(uint32_t *)0x40000024;
    g_save_buf = reg_save_buf;
    is_vtimer_to = 0;

	if (sleepMode == SLEEPMODE_NOTIMER)
	{
        if (!gpioWakeBitMask && !gpionWakeBitMask) return; //no wakeup gpio, can not sleep

        is_vtimer_to = 1;
        AON_CTRL->SLEEP_TIME = SYS_CTRL->AON_RTC + 0xFFFFFFFF;
	}
    else if (!calc_and_set_sleep_dur()) return; //sleep time is not valid, can not sleep

    #ifdef TS_SAVE_UART0_REGS
    uint32_t uart0_save_buf_lc[sizeof(uart_addr_idx_list)];
    uart0_save_buf = uart0_save_buf_lc;
    #endif

    #ifdef TS_SAVE_UART1_REGS
    uint32_t uart1_save_buf_lc[sizeof(uart_addr_idx_list)];
    uart1_save_buf = uart1_save_buf_lc;
    #endif

    ts800x_sleep_save_reg_info_ext();

    if (gpioWakeBitMask)  ts800x_cfg_wakeup_gpio(gpioWakeBitMask, 0);
    if (gpionWakeBitMask) ts800x_cfg_wakeup_gpio(gpionWakeBitMask, 1);

    // Clear sleep flag.
    AON_CTRL->CPU_RST_CLR = 0x3ff;
    AON_CTRL->WAKEUP_CLEAR = 0x1000000;

    ll_conn_process_before_sleep();

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    otp_pwr_st = 0;
    on_sleep_st = 1;
    #endif

    //REG_WRT_BITS(0x40080110, 14, 11, 15);  // xtal current, before sleep
   // REG_WRT(0x40080060, (0x96 << 8) | (4 << 4) | 0); //lpm voltage cfg, ram error patch, before sleep

    ts800x_Sleep_CriticalWork();

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    on_sleep_st = 0;
    #endif

    //gpio hold has been released
    _TS800X_Sleep_restore_reg_info_ext();

    // save wakeup info, avoid error in avtive, must clear here.
    sleep_wakeup_reason = AON_CTRL->CPU_RST_RCD;

    // Clear sleep flag.
    AON_CTRL->CPU_RST_CLR = 0x3ff;

    #ifdef TS_ON_FPGA
    *(volatile int *)(0x4009003c) = 0x06;
    #endif

//    set_monitor();
//    *(volatile uint32_t *)0x420020EC = 0xC;

    // return 1;
}

//uint8_t  bt_fast_chk_sleep();
typedef struct
{
    uint16_t state;
    uint16_t rsved; /* Indicate the work prio info, high prio will close current process. */
    void *arg;
    int (*cb_handle)(void *arg, uint32_t arg0, uint32_t arg1, uint32_t arg2, void *p0);
    void (*cb_break)(void *arg, uint32_t arg0);
    void (*cb_close)(void *arg);
} ll_sch_manager;

//typedef void (*BT_TIMER_CallbackType)(void *);

//typedef struct {
//    struct BT_TIMER_HandleTypeS *next; /*!< Managed internally when the timer is started */
//    uint32_t expiryTime; /*!< Managed internally when the timer is started */
//    BT_TIMER_CallbackType callback; /*!< Pointer to the user callback */
//    void *userData; /*!< Pointer to user data */
//} BT_TIMER_HandleType;

ll_sch_manager * ll_sch_mgr_ptr = (ll_sch_manager *)0x20000700;
BT_TIMER_HandleType ** bt_tmr_hdl = (BT_TIMER_HandleType **)0x200007d8;

__RAM_CODE_SECTION
uint8_t bt_fast_chk_sleep1()
{
    // if (!ll_conn_check_allow_sleep_ext()) return 0;
    // struct ll_conn_set *conn = ll_conn_set_get(0);
    // if (conn->status.terminate && bt_conn_is_conned(0)) return 0;
    // if (ll_conn_is_terminate()) return 0;

    #define BT_INT_MIN_ELPS  (30 * 1000)

    uint8_t can_slp = 1;

    if (ll_sch_mgr_ptr->state) 
        can_slp = 0;
    else if (NULL != *bt_tmr_hdl)
    {
        uint32_t int_gap_us = REG_RD(0x42000114) - REG_RD(0x42000104);
        if (int_gap_us < BT_INT_MIN_ELPS || int_gap_us > 0x7FFFFFFF) 
            can_slp = 0;
    }
    return can_slp;
}

void ts800x_Sleep_Check(SleepModes sleepMode, uint32_t gpioWakeBitMask, uint32_t gpionWakeBitMask)
{
    SleepModes bt_sleepMode, timer_sleepMode, sleepMode_allowed;

    sleep_wakeup_reason = 0;

    __disable_irq();

    if (!bt_fast_chk_sleep1()) goto __NO_SLEEP;
    if (!ts800x_Sleep_IsAllowed()) goto __NO_SLEEP;
    if ((bt_sleepMode = Bt_SleepMode_Check()) < SLEEPMODE_WAKETIMER) goto __NO_SLEEP;
    if ((timer_sleepMode = Timer_SleepMode_Check(sleepMode)) < SLEEPMODE_WAKETIMER) goto __NO_SLEEP;

    sleepMode_allowed = (SleepModes)MIN(bt_sleepMode, timer_sleepMode);

__RE_SLEEP:

    _TS800X_InternalSleep(sleepMode_allowed, gpioWakeBitMask, gpionWakeBitMask);

    if (sleepMode_allowed == SLEEPMODE_NOTIMER)
    {
        if (sleep_wakeup_reason)
        {//wakup
            if (AON_CTRL->WAKEUP_RECORD != 0)
            {//wakeup by gpio
                REG_SET_BIT(0x42000100, 4);
            }
            else
            {//wakeup by 0xFFFFFFFF time out
                sleep_wakeup_reason = 0;
                delay_us(1000);  //for re-sleep issue
                goto __RE_SLEEP;
            }
        }
        //else no sleep
    }
    else if (is_vtimer_to) REG_SET_BIT(0x42000100, 4);

__NO_SLEEP:
    __enable_irq();

    return;
}

uint16_t ts800x_Sleep_WakeupSource(void)
{
    return sleep_wakeup_reason;
}

uint32_t ts800x_Sleep_GpioWakeupSource(void)
{
    return AON_CTRL->WAKEUP_RECORD;
}

uint32_t ts800x_Sleep_Clear_Wakeup_Record()
{
    uint32_t  w_rec = AON_CTRL->WAKEUP_RECORD;

    if (w_rec)
    {
        AON_CTRL->WAKEUP_CLEAR = w_rec;
        for (volatile int i = 0; i < 500; i++);
        AON_CTRL->WAKEUP_CLEAR = 0;
    }

    return w_rec;
}
#else
//void flash_power_off(int p)
//{

//}

void qspi_regs_restore()
{

}

//uint32_t ll_conn_is_connected_before_sleep()
//{
//    return 0;
//}

//uint32_t ll_adv_process_wake_up()
//{
//    return 0;
//}

//uint32_t ll_conn_process_wake_up()
//{
//    return 0;
//}

//void unused_gpio_mask_parse_and_set(unsigned int m)
//{

//}

uint32_t ts800x_Sleep_Clear_Wakeup_Record()
{
    return 0;
}

uint32_t ts800x_Sleep_GpioWakeupSource(void)
{
    return 0;
}

uint16_t ts800x_Sleep_WakeupSource(void)
{
    return 0;
}

__WEAK uint8_t  bt_fast_chk_sleep()
{
    return 0;
}
#endif
