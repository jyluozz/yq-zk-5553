
#ifndef _CPU_CM0_H_
#define _CPU_CM0_H_

#ifdef __cplusplus
extern "C" {
#endif

#define  ATTRIBUTE_ISR

/* -------------------------  Interrupt Number Definition  ------------------------ */

#define TS_SET_IRQ_PRIO     NVIC_SetPriority
#define TS_ENABLE_IRQ       NVIC_EnableIRQ

/* -----------------------  Interrupt Number Level Definition ---------------------- */
#define IRQ_CRITICAL_PRIORITY   0   // note: just for ble stack use, user app donot use this irq level
#define IRQ_HIGH_PRIORITY       1   // note: just for ble rtc use, user app donot use this irq level
#define IRQ_MED_PRIORITY        2   // user app use
#define IRQ_LOW_PRIORITY        3   // user app use

/*!< Interrupt Number Definition */
typedef enum IRQn
{
/* -------------------  Processor Exceptions Numbers  ----------------------------- */
    NonMaskableInt_IRQn           = -14,     /*  2 Non Maskable Interrupt */
    HardFault_IRQn                = -13,     /*  3 HardFault Interrupt */

    SVCall_IRQn                   =  -5,     /* 11 SV Call Interrupt */

    PendSV_IRQn                   =  -2,     /* 14 Pend SV Interrupt */
    SysTick_IRQn                  =  -1,     /* 15 System Tick Interrupt */
/* -------------------  Processor Interrupt Numbers  ------------------------------ */
    WDT_IRQn                      =   0,
    Interrupt1_IRQn               =   1,
    RADIO_DMA_IRQn                =   2,
    RADIO_TICK_IRQn               =   3,
    Interrupt4_IRQn               =   4,
    Interrupt5_IRQn               =   5,
    Interrupt6_IRQn               =   6,
    ADC_IRQn                      =   7,
    UART0_IRQn                    =   8,
    UART1_IRQn                    =   9,
    SPIM0_IRQn                    =   10,
    SPIM1_IRQn                    =   11,
    I2C0_IRQn                     =   12,
    Interrupt13_IRQn              =   13,
    SPIS0_IRQn                    =   14,
    USB_IRQn                      =   15,
    GPIO_IRQn                     =   16,
    QDEC_IRQn                     =   17,
    AES_IRQn                      =   18,
    CAPTURE_IRQn                  =   19,
    CLKCAL_IRQn                   =   20,
    RTC_IRQn                      =   21,
    SDMA_IRQn                     =   22,
    Interrupt23_IRQn              =   23,
    TIMER0_IRQn                   =   24,
    TIMER1_IRQn                   =   25,
    TIMER2_IRQn                   =   26,
    TIMER3_IRQn                   =   27,
    TIMER4_IRQn                   =   28,
    TIMER5_IRQn                   =   29,
    TIMER6_IRQn                   =   30,
    TIMER7_IRQn                   =   31
    /* Interrupts 10 .. 31 are left out */
} IRQn_Type;


/* ================================================================================ */
/* ================      Processor and Core Peripheral Section     ================ */
/* ================================================================================ */



/* --------  Configuration of Core Peripherals  ----------------------------------- */
#define __CM0PLUS_REV             0x0001U   /* Core revision r0p1 */
#define __MPU_PRESENT             0U        /* no MPU present */
#define __VTOR_PRESENT            1U        /* VTOR present */
#define __NVIC_PRIO_BITS          2U        /* Number of Bits used for Priority Levels */
#define __Vendor_SysTickConfig    0U        /* Set to 1 if different SysTick Config is used */

#include "core_cm0plus.h"                   /* Processor and core peripherals */
#include "system.h"                         /* System Header */
#include <stdint.h>

#define ATOMIC_SECTION_BEGIN()    \
uint32_t uwPRIMASK_Bit = __get_PRIMASK(); \
__disable_irq(); \
{
  /* Must be called in the same or in a lower scope of ATOMIC_SECTION_BEGIN */
#define ATOMIC_SECTION_END()  \
} \
__set_PRIMASK(uwPRIMASK_Bit);

void ts800x_Hw_Chk_And_EnIrq(void);

#define TS_HW_SET_IN_IRQ_FLAG()
#define TS_HW_CLR_IN_IRQ_FLAG()

/** @addtogroup Exported_types
  * @{
  */
#if 0
#ifndef FlagStatus
#ifndef IS_FLAG_STATUS_RESET
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus;
#define IS_FLAG_STATUS_RESET(state) ((state== RESET) || (state == RESET))
#endif
#endif

#ifndef FunctionalState
#ifndef IS_FUNCTIONAL_STATE
typedef enum {DISABLE = 0, ENABLE =1} FunctionalState;
#define IS_FUNCTIONAL_STATE(state) ((state== DISABLE) || (state == ENABLE))
#endif
#endif

typedef enum
{
  SUCCESS = 0,
  ERROR = !SUCCESS
} ErrorStatus;
#endif

/**
  * @}
  */


/** @brief Booelan definition */
typedef uint8_t BOOL;

/**@brief TRUE, FALSE definition */
#ifndef Boolean
#ifndef IS_BOOLEAN
typedef enum {FALSE = 0, TRUE =1} Boolean;
#define IS_BOOLEAN(bool) ((bool == FALSE) || (bool == TRUE))
#endif
#endif

/**
  * @}
  */

/** @addtogroup BlueNRG_LP_System_Exported_Macros
  * @{
  */
#if 0
#define SET_BIT(REG, BIT)     ((REG) |= (BIT))

#define CLEAR_BIT(REG, BIT)   ((REG) &= ~(BIT))

#define READ_BIT(REG, BIT)    ((REG) & (BIT))

#define CLEAR_REG(REG)        ((REG) = (0x0))

#define WRITE_REG(REG, VAL)   ((REG) = (VAL))

#define READ_REG(REG)         (REG)

#define TOGGLE_BIT(REG, BIT)  ((REG) ^= (BIT))

#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), ((READ_REG(REG) & (~(CLEARMASK))) | (SETMASK)))

#define MODIFY_REG_FIELD(REG, FIELD_NAME, VAL)  MODIFY_REG(REG, FIELD_NAME##_Msk, ((VAL)<<(FIELD_NAME##_Pos))&(FIELD_NAME##_Msk))
#endif

#ifndef ARG_UNUSED
#define ARG_UNUSED(x) (void)(x)
#endif

#ifndef __unused
#define __unused __attribute__((__unused__))
#endif

/* ========================================  Start of section using anonymous unions  ======================================== */
#if defined (__CC_ARM)
  #pragma push
  #pragma anon_unions
#elif defined (__ICCARM__)
  #pragma language=extended
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wc11-extensions"
  #pragma clang diagnostic ignored "-Wreserved-id-macro"
//   #pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
//   #pragma clang diagnostic ignored "-Wnested-anon-types"
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning 586
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif



#ifdef __cplusplus
}
#endif

#endif  /* _CPU_CM0_H_ */
