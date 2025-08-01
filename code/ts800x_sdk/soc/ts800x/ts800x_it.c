#include "ts800x_it.h"

//#define ADC_Handler   Interrupt7_Handler
#if defined(TS_HAS_SCH) && (defined(TS_BLE_V0) || defined(TS_BLE_V0_2_0))
#include "ts_rtos.h"
#endif

extern void calc_hp_offset_at_curr_temp();
extern void RF_BT_IRQHandler(void);
extern void RF_BT_IRQHandler_RAM();
#if defined(TS_BLE_V0) || defined(TS_BLE_V0_2_0)
extern void BT_TIMER_IRQHandler(void);
#endif
extern void ts800x_vTimer_IRQHandler(void);
#ifdef TS_EN_DEEP_SLEEP
extern void Check_PwrOn_OnBbDmaIrq();
extern void  Check_PwrOn_OnBbDmaIrq_Before();

#ifdef TS_BLE_V0_2_0
void ll_conn_process_wake_up_pre_chk();
#endif

#ifndef TS_OTP_ROM_USE_OTP_INIT
extern void otp_powup();
extern void otp_powdown();
#endif

// #define SLLEP_PRE_WAKEUP_TM  14
// static uint32_t sleep_rest_time_cnt = 0;
// uint32_t sleep_32k_wakeup_flag = 0;
#endif

#if defined(TS_DEBUG_TIFS) || defined(TS_DEBUG_RX_TIMING)
#include "ts800x_bt.h"

extern volatile uint8_t  tifs_test_flag;
volatile uint32_t rxon_tick;
volatile uint32_t  rx_gap_ticks;
volatile uint16_t  min_rx_gap_ticks = 0xFFFF;
volatile uint16_t  max_rx_gap_ticks;
volatile uint32_t  avg_gap_ticks;

extern RfBtGlobalParameters_t rf_bt_mgr;
#endif

#if defined(CLK_CMP_TEST) && defined(TS_CPU_E902)
uint32_t test_cnts;
extern volatile uint8_t  need_pwr_on;
#endif

#ifdef TS_EN_SLEEP_TMR_CHK
static uint32_t app_last_sleep_chk = 0;
extern uint8_t need_pwr_on;
extern volatile uint8_t ucWkup4sFlag;

__RAM_CODE_SECTION void user_Sleep_SubProcess(void)
{
    uint32_t cur_ticks = GET_CUR_TICK_US();
    if (0 == app_last_sleep_chk)
    {
        app_last_sleep_chk = cur_ticks;
        return;
    }

    if (USER_DEF_SLEEP_ELPS < ((uint32_t)(cur_ticks - app_last_sleep_chk)))
    {
        app_last_sleep_chk = cur_ticks;
        need_pwr_on = 1;
        ucWkup4sFlag = 1;
    }
}
#endif

#ifndef TS_MCU_ONLY
// void  dynamic_agc_info_get();
// void  dynamic_agc_info_get_new();
#endif

ATTRIBUTE_ISR __RAM_CODE_SECTION void RADIO_DMA_Handler(void)
{
    #if defined(TS_DEBUG_TIFS) || defined(TS_DEBUG_RX_TIMING)
    if (0 == tifs_test_flag)
    {
        uint8_t *p0 = rf_bt_mgr.rx_ptr;
        if (p0 != NULL)
        {
            tifs_test_flag = 3;
            REG_WRT(0x42000064, 1);
            return;
        }
    }
    else if (3 == tifs_test_flag)
    {
        tifs_test_flag = 0;
    }
    else if (1 == tifs_test_flag)
    {
        tifs_test_flag = 2;
        rxon_tick = REG_RD(0x42000104);
        REG_WRT(0x42000064, 1);

        return;
    }
    else
    {
        if (tifs_test_flag == 2)
        {
            uint16_t status = RADIO_BASEBAND_DMA->BB_STATUS;
            uint8_t *p0 = rf_bt_mgr.rx_ptr;

           tifs_test_flag = 0;
           if (p0 && (status & BTSTATUS_RXSYNC))
           {
              static uint8_t chk_tms = 0;
              rx_gap_ticks = REG_RD(0x4200003C) - rxon_tick;
              if (rx_gap_ticks < 100)
              {
                  avg_gap_ticks += rx_gap_ticks;
                  if (min_rx_gap_ticks > rx_gap_ticks) min_rx_gap_ticks = rx_gap_ticks;
                  if (max_rx_gap_ticks < rx_gap_ticks) max_rx_gap_ticks = rx_gap_ticks;

                  chk_tms++;

                  if (chk_tms > 63)
                  {
                      avg_gap_ticks = avg_gap_ticks / chk_tms;
                      while(1);
                  }
              }
           }
        }
    }
    #endif

    #ifdef DEBUG_TIMING_BUF_BASE
    REG_WRT(DEBUG_TIMING_BUF_BASE, REG_RD(0x42000104));
    REG_WRT((DEBUG_TIMING_BUF_BASE + 4), 0);
    #endif

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    #ifdef TS_EN_DEEP_SLEEP
    #ifdef DEBUG_TIMING_BUF_BASE
    extern uint8_t otp_pwr_st;
    extern uint8_t on_sleep_st;

    uint8_t  from_sleep = ((!otp_pwr_st) && on_sleep_st);
    #endif

    otp_powup();
    #endif
    #endif

    #if defined(CLK_CMP_TEST) && defined(TS_CPU_E902)
    if ((REG_RD(0x42000104) - test_cnts) >= 30 * 60 * 1000 * 1000)
    {
        need_pwr_on = 1;
    }
    #endif

    #ifndef TS_MCU_ONLY
    // REG_CLR_BIT(0x42001100, 0);
    // dynamic_agc_info_get();
    // dynamic_agc_info_get_new();

    // REG_SET_BIT(0x42001100, 0);
    // REG_WRT(0x42001104, 0x88);
    #endif

    #ifdef TS_EN_DEEP_SLEEP
    Check_PwrOn_OnBbDmaIrq_Before();
    #endif

    TS_HW_SET_IN_IRQ_FLAG();

    // RF_BT_IRQHandler();  //v0: rom api, v0_2_0/v2: source code
    RF_BT_IRQHandler_RAM();

    #ifdef TS_EN_DEEP_SLEEP
    Check_PwrOn_OnBbDmaIrq();

    #ifdef TS_BLE_V0_2_0
    ll_conn_process_wake_up_pre_chk();
    #endif
    #endif

    #if defined(TS_HAS_SCH) && (defined(TS_BLE_V0) || defined(TS_BLE_V0_2_0))
    ts_rtos_Low_Pri_Free_Cpu(TS_CTRL_ARG_FLAG);
    #endif

    TS_HW_CLR_IN_IRQ_FLAG();

    #ifdef DEBUG_TIMING_BUF_BASE
    REG_WRT((DEBUG_TIMING_BUF_BASE + 0x14) , REG_RD(0x42000104));

    #ifdef TS_EN_DEEP_SLEEP
    // uint32_t val11 = REG_RD(DEBUG_TIMING_BUF_BASE);  (val11 & 0xFFFF0000) ==
    uint32_t val22 = REG_RD((DEBUG_TIMING_BUF_BASE + 4));
    while(from_sleep && (val22 != 0));
    #endif
    #endif

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    #ifdef TS_EN_DEEP_SLEEP
    #ifdef TS_EN_SLEEP_TMR_CHK
    user_Sleep_SubProcess();
    #endif

    // if(0x12345678 == sleep_32k_wakeup_flag)
    // {
    //     uint32_t cur_ticks = GET_CUR_TICK_US();
    //     if (0 == sleep_rest_time_cnt)
    //     {
    //         sleep_rest_time_cnt = cur_ticks;

    //     }

    //     if (16000000 < ((uint32_t)(cur_ticks - sleep_rest_time_cnt)))
    //     {
    //         sleep_32k_wakeup_flag = 0x87654321;
    //         extern uint16_t sleep_pre_wkup_tm;
    //         sleep_pre_wkup_tm = SLLEP_PRE_WAKEUP_TM;
    //     }
    // }

    otp_powdown();
    #endif
    #endif
}

#if defined(TS_BLE_V0) || defined(TS_BLE_V0_2_0)
ATTRIBUTE_ISR __RAM_CODE_SECTION void RADIO_TICK_Handler(void)
{
    #ifndef TS_OTP_ROM_USE_OTP_INIT
    #ifdef TS_EN_DEEP_SLEEP
    otp_powup();
    #endif
    #endif

    BT_TIMER_IRQHandler(); //rom api

    #ifdef TX_PLL_48M
    void RADIO_DescInit_TX_Mode();

    RADIO_DescInit_TX_Mode();
    #endif

    // uint16_t  bb_ctrl_val = 0xf700;
    // if (rf_bt_mgr.rx_ptr != NULL)
    // {
    //    bb_ctrl_val = 0xf708;
    // }
    // REG_WRT(0x42000008, bb_ctrl_val);

    #ifdef TS_EN_DEEP_SLEEP
    Check_PwrOn_OnBbDmaIrq();

    #ifdef TS_BLE_V0_2_0
    ll_conn_process_wake_up_pre_chk();
    #endif
    #endif

    #if defined(TS_HAS_SCH)
    ts_rtos_Low_Pri_Free_Cpu(TS_CTRL_ARG_FLAG);
    #endif

    #ifndef TS_OTP_ROM_USE_OTP_INIT
    #ifdef TS_EN_DEEP_SLEEP
    otp_powdown();
    #endif
    #endif

    // #ifdef TS_BLE_V0
    // calc_hp_offset_at_curr_temp(); // move into ble stack.a
    // #endif

}
#endif

#if defined(TS_BLE_HOST_V0) || defined(TS_BLE_HOST_V1) || defined(TS_BLE_HOST_V2) || defined(TS_BLE_HOST_OTHER) || defined(TS_CLTR_SLEEP_TEST)
ATTRIBUTE_ISR void RTC_Handler(void)
{
    TS_HW_SET_IN_IRQ_FLAG();

    ts800x_vTimer_IRQHandler();

    TS_HW_CLR_IN_IRQ_FLAG();
}
#endif

#if 0
ATTRIBUTE_ISR void UART0_Handler(void)
{

}

ATTRIBUTE_ISR void UART1_Handler(void)
{

}

ATTRIBUTE_ISR void ADC_Handler(void)
{

}

ATTRIBUTE_ISR void WDT_Handler(void)
{

}

ATTRIBUTE_ISR void GPIO_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER0_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER1_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER2_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER3_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER4_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER5_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER6_Handler(void)
{

}

ATTRIBUTE_ISR void TIMER7_Handler(void)
{

}
#endif
