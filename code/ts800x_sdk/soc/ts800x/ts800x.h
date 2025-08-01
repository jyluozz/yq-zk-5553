#ifndef _TS800X_H_
#define _TS800X_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "ts800x_config.h"
#include "cpu_cm0.h"

#if defined (__CC_ARM)
#pragma anon_unions
#endif

/* -----------------------  XTAL Frequency Definition ---------------------- */
#ifndef XTAL_FREQ
#define XTAL_FREQ   24
#endif

/* -----------------------  RF 1M Rate Delta Definition ---------------------- */
#ifndef TS_RF_1M_DELTA
#define TS_RF_1M_DELTA ((2 << 20) / XTAL_FREQ)
#endif

/* -----------------------  MEMORY Option Definition ---------------------- */
#define TS_MEMCPY_U32(dst, src, wl) ({uint32_t * pdst = (uint32_t *)(dst); const uint32_t * psrc = (const uint32_t *)(src);for(int i = 0; i < wl; i++){pdst[i] = psrc[i];}})
#define TS_MEMCPY(dst, src, len)    ({uint8_t * pdst = (uint8_t *)(dst); const uint8_t * psrc = (const uint8_t *)(src);for(int i = 0; i < len; i++){pdst[i] = psrc[i];}})
#define TS_MEMSET(dst, val, len)    ({uint8_t * pdst = (uint8_t *)(dst); for(int i = 0; i < len; i++){pdst[i] = val;}})

/* -----------------------  ABS Option Definition ---------------------- */
#ifdef ABS
#undef ABS
#endif

#define ABS(n)              ((n) < 0 ? (-(n)) : (n))

/* ============================================================================================================================ */
/* =================                            Device Specific Peripheral Section                            ================= */
/* ============================================================================================================================ */


/** @addtogroup Device_Peripheral_peripherals
  * @{
  */



/* ============================================================================================================================ */
/* =================                                         SYS_CTRL                                         ================= */
/* ============================================================================================================================ */


/**
  * @brief SYS_CTRL (SYS_CTRL)
  */

typedef struct {                                /*!< (@ 0x40000000) SYS_CTRL Structure                                          */

    __IO uint32_t REVISION;                     /*!< (@ 0x00000000) REVISION                                                    */
    __I  uint32_t RESERVED0;
    __IO uint32_t SYS_RESET;                    /*!< (@ 0x00000008) SYS_RESET                                                   */
    __I  uint32_t SYS_STATUS;                   /*!< (@ 0x0000000C) SYS_STATUS                                                  */
    __I  uint32_t RESERVED1;
    __IO uint32_t LOCKUP_CTRL;                  /*!< (@ 0x00000014) LOCKUP_CTRL                                                 */
    __I  uint32_t RESERVED2[3];
    __IO uint32_t SYS_CLKSEL;                   /*!< SYS_CLKSEL                                                                 */
    __I  uint32_t RESERVED3[2];
    __IO uint32_t PWMTT_CLK_SYSSEL;             /*!< PWMTT_CLK_SYSSEL                                                           */
    __IO uint32_t PWMTT_CLK_SEL;                /*!< (@ 0x00000034) PWMTT_CLK_SEL                                               */
    __IO uint32_t PWM_OUT_SEL;                  /*!< (@ 0x00000038) PWM_OUT_SEL                                                 */
    __I  uint32_t RESERVED4;
    __IO uint32_t BIST_CTRL;                    /*!< (@ 0x00000040) BIST_CTRL                                                   */
    __IO uint32_t BIST_STATE;                   /*!< (@ 0x00000044) BIST_STATE                                                  */
    __IO uint32_t BIST_STATE_NORST;             /*!< (@ 0x00000048) BIST_STATE_NORST                                            */
    __I  uint32_t RESERVED5;
    __IO uint32_t OTP_CTRL;                     /*!< (@ 0x00000050) OTP_CTRL                                                    */
    __IO uint32_t OTP_PADDR;                    /*!< (@ 0x00000054) OTP_PADDR                                                   */
    __IO uint32_t OTP_PDIN;                     /*!< (@ 0x00000058) OTP_PDIN                                                    */
    __IO uint32_t OTP_PDOUT;                    /*!< (@ 0x0000005C) OTP_PDOUT                                                   */
    __IO uint32_t OTP_PRG_STATE;                /*!< (@ 0x00000060) OTP_PRG_STATE                                               */
    __IO uint32_t OTP_PRG_CFG0;                 /*!< (@ 0x00000064) OTP_PRG_CFG0                                                */
    __IO uint32_t OTP_PRG_CFG1;                 /*!< (@ 0x00000068) OTP_PRG_CFG1                                                */
    __I  uint32_t RESERVED6;
    __IO uint32_t CLKCAL_CTRL;                  /*!< (@ 0x00000070) CLKCAL_CTRL                                                 */
    __IO uint32_t CLKCAL_CLKSEL;                /*!< (@ 0x00000074) CLKCAL_CLKSEL                                               */
    __IO uint32_t CLKCAL_CNT0;                  /*!< (@ 0x00000078) CLKCAL_CNT0                                                 */
    __IO uint32_t CLKCAL_CNT1;                  /*!< (@ 0x0000007C) CLKCAL_CNT1                                                 */
    __I  uint32_t RESERVED7[4];
    __IO uint32_t SPIS0_CTRL;                   /*!< (@ 0x00000090) SPIS0_CTRL                                                  */
    __I  uint32_t RESERVED8[7];
    __IO uint32_t AON_RTC;                      /*!< AON_RTC                                                                    */
    __IO uint32_t AON_RTC_TO;                   /*!< (@ 0x000000B4) AON_RTC_TO                                                  */
    __IO uint32_t AON_RTC_IRQ;                  /*!< (@ 0x000000B8) AON_RTC_IRQ                                                 */
    __I  uint32_t RESERVED9;
    __IO uint32_t LVD_CTRL_DIG;                 /*!< (@ 0x000000C0) LVD_CTRL_DIG                                                */
    __IO uint32_t LVD_CTRL_ANA;                 /*!< LVD_CTRL_ANA                                                               */
    __I  uint32_t RESERVED10[14];
    __IO uint32_t WDT_SET;                      /*!< (@ 0x00000100) WDT_SET                                                     */
    __IO uint32_t WDT_CFG;                      /*!< (@ 0x00000104) WDT_CFG                                                     */
    __IO uint32_t WDT_STATUS;                   /*!< (@ 0x00000108) WDT_STATUS                                                  */
    __I  uint32_t RESERVED11;
    __IO uint32_t SDMA_EN;                      /*!< (@ 0x00000110) SDMA_EN                                                     */
    __IO uint32_t SDMA_TASK_TABLE_ADDR;         /*!< (@ 0x00000114) SDMA_TASK_TABLE_ADDR                                        */
    __IO uint32_t SDMA_ACTION;                  /*!< (@ 0x00000118) SDMA_ACTION                                                 */
    __IO uint32_t SDMA_TASK_VAL;                /*!< (@ 0x0000011C) SDMA_TASK_VAL                                               */
    __IO uint32_t SDMA_TASK_STATUS;             /*!< (@ 0x00000120) SDMA_TASK_STATUS                                            */
    __IO uint32_t SDMA_INT_STATUS;              /*!< (@ 0x00000124) SDMA_INT_STATUS                                             */
    __IO uint32_t SDMA_INT_CLEAR;               /*!< (@ 0x00000128) SDMA_INT_CLEAR                                              */
} SYS_CTRL_Type;                                /*!< Size = 300 (0x12c)                                                         */



/* ============================================================================================================================ */
/* =================                                        GPIO_INOUT                                        ================= */
/* ============================================================================================================================ */


/**
  * @brief GPIO_INOUT (GPIO_INOUT)
  */

typedef struct {                                    /*!< (@ 0x40010010) GPIO_INOUT Structure                                    */

    union {
        __IOM uint32_t GPIO_FILT_CTRL;              /*!< (@ 0x00000000) GPIO_FILT_CTRL                                          */

        struct {
            __IOM uint32_t GPIO_GRP_EN      : 3;    /*!< [2..0] nan                                                             */
            uint32_t                        : 5;
            __IOM uint32_t GPIO_FILT_EN     : 3;    /*!< [10..8] nan                                                            */
            uint32_t                        : 5;
            __IOM uint32_t GPIO_FILT_WIN    : 4;    /*!< [19..16] nan                                                           */
            uint32_t                        : 4;
            __IOM uint32_t RESERVE          : 8;    /*!< [31..24] nan                                                           */
        } GPIO_FILT_CTRL_b;
    };
    __IM  uint32_t  RESERVED[3];

    union {
        __IOM uint32_t GPIO_I;                      /*!< (@ 0x00000010) GPIO_I                                                  */

        struct {
            __IM  uint32_t GPIO_I     : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_I_b;
    };
    __IM  uint32_t  RESERVED1[3];

    union {
        __IOM uint32_t GPIO_OE;                     /*!< (@ 0x00000020) GPIO_OE                                                 */

        struct {
            __IOM uint32_t GPIO_OE    : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_OE_b;
    };
    __IM  uint32_t  RESERVED2[3];

    union {
        __IOM uint32_t GPIO_O;                      /*!< (@ 0x00000030) GPIO_O                                                  */

        struct {
            __IOM uint32_t GPIO_O     : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_O_b;
    };
    __IM  uint32_t  RESERVED3[15];

    union {
        __IOM uint32_t GPIO_O_SET;                  /*!< (@ 0x00000070) GPIO_O_SET                                              */

        struct {
            __OM  uint32_t GPIO_O_SET : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_O_SET_b;
    };
    __IM  uint32_t  RESERVED4[3];

    union {
        __IOM uint32_t GPIO_O_CLR;                  /*!< (@ 0x00000080) GPIO_O_CLR                                              */

        struct {
            __OM  uint32_t GPIO_O_CLR : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_O_CLR_b;
    };
} GPIO_INOUT_Type;                                  /*!< Size = 132 (0x84)                                                      */



/* ============================================================================================================================ */
/* ================                                         GPIO_INTR                                         ================= */
/* ============================================================================================================================ */


/**
  * @brief GPIO_INTR (GPIO_INTR)
  */

typedef struct {                                    /*!< (@ 0x40010140) GPIO_INTR Structure                                     */

    union {
        __IOM uint32_t GPIO_IE;                     /*!< (@ 0x00000000) GPIO_IE                                                 */

        struct {
            __IOM uint32_t GPIO_IE    : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IE_b;
    };
    __IM  uint32_t  RESERVED[3];

    union {
        __IOM uint32_t GPIO_IS;                     /*!< (@ 0x00000010) GPIO_IS                                                 */

        struct {
            __IOM uint32_t GPIO_IS    : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IS_b;
    };
    __IM  uint32_t  RESERVED1[3];

    union {
        __IOM uint32_t GPIO_MIS;                    /*!< (@ 0x00000020) GPIO_MIS                                                */

        struct {
            __IOM uint32_t GPIO_MIS   : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_MIS_b;
    };
    __IM  uint32_t  RESERVED2[3];

    union {
        __IOM uint32_t GPIO_IT_HI;                  /*!< (@ 0x00000030) GPIO_IT_HI                                              */

        struct {
            __IOM uint32_t GPIO_IT_HI : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IT_HI_b;
    };
    __IM  uint32_t  RESERVED3[3];

    union {
        __IOM uint32_t GPIO_IT_LO;                  /*!< (@ 0x00000040) GPIO_IT_LO                                              */

        struct {
            __IOM uint32_t GPIO_IT_LO : 24;         /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IT_LO_b;
    };
    __IM  uint32_t  RESERVED4[3];

    union {
        __IOM uint32_t GPIO_IT_PEDGE;               /*!< (@ 0x00000050) GPIO_IT_PEDGE                                           */

        struct {
            __IOM uint32_t GPIO_IT_PEDGE : 24;      /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IT_PEDGE_b;
    };
    __IM  uint32_t  RESERVED5[3];

    union {
        __IOM uint32_t GPIO_IT_NEDGE;               /*!< (@ 0x00000060) GPIO_IT_NEDGE                                           */

        struct {
            __IOM uint32_t GPIO_IT_NEDGE : 24;      /*!< [23..0] nan                                                            */
            __IOM uint32_t RESERVE    : 8;          /*!< [31..24] nan                                                           */
        } GPIO_IT_NEDGE_b;
    };
} GPIO_INTR_Type;                                   /*!< Size = 100 (0x64)                                                      */



/* ============================================================================================================================ */
/* ================                                         GPIO_ATF                                          ================= */
/* ============================================================================================================================ */


/**
  * @brief GPIO_ATF (GPIO_ATF)
  */

typedef struct {                                    /*!< (@ 0x40010200) GPIO_ATF Structure                                      */

    union {
        __IOM uint32_t GPIO_CFG_0;                  /*!< (@ 0x00000000) GPIO_CFG_0                                              */

        struct {
            __IOM uint32_t GPIO0_CFG  : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO1_CFG  : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO2_CFG  : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO3_CFG  : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_0_b;
    };

    union {
        __IOM uint32_t GPIO_CFG_1;                  /*!< (@ 0x00000004) GPIO_CFG_1                                              */

        struct {
            __IOM uint32_t GPIO4_CFG  : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO5_CFG  : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO6_CFG  : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO7_CFG  : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_1_b;
    };

    union {
        __IOM uint32_t GPIO_CFG_2;                  /*!< (@ 0x00000008) GPIO_CFG_2                                              */

        struct {
            __IOM uint32_t GPIO8_CFG  : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO9_CFG  : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO10_CFG : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO11_CFG : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_2_b;
    };

    union {
        __IOM uint32_t GPIO_CFG_3;                  /*!< (@ 0x0000000C) GPIO_CFG_3                                              */

        struct {
            __IOM uint32_t GPIO12_CFG : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO13_CFG : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO14_CFG : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO15_CFG : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_3_b;
    };

    union {
        __IOM uint32_t GPIO_CFG_4;                  /*!< (@ 0x00000010) GPIO_CFG_4                                              */

        struct {
            __IOM uint32_t GPIO16_CFG : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO17_CFG : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO18_CFG : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO19_CFG : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_4_b;
    };

    union {
        __IOM uint32_t GPIO_CFG_5;                  /*!< (@ 0x00000014) GPIO_CFG_5                                              */

        struct {
            __IOM uint32_t GPIO20_CFG : 8;          /*!< [7..0] nan                                                             */
            __IOM uint32_t GPIO21_CFG : 8;          /*!< [15..8] nan                                                            */
            __IOM uint32_t GPIO22_CFG : 8;          /*!< [23..16] nan                                                           */
            __IOM uint32_t GPIO23_CFG : 8;          /*!< [31..24] nan                                                           */
        } GPIO_CFG_5_b;
    };
} GPIO_ATF_Type;                                    /*!< Size = 24 (0x18)                                                       */



/* ============================================================================================================================ */
/* ================                                           ADC                                             ================= */
/* ============================================================================================================================ */


/**
  * @brief ADC_Type (ADC_Type)
  */

typedef struct {                                    /*!< (@ 0x40040000) ADC Structure                                           */

    __IOM uint32_t EN;                              /*!< (@ 0x00000000) ADC_EN                                                  */
    __IOM uint32_t CTRL0;                           /*!< (@ 0x00000004) ADC_CTRL0                                               */
    __IOM uint32_t CFG0;                            /*!< (@ 0x00000008) ADC_CFG0                                                */
    __IOM uint32_t RESERVED[21];
    __IOM uint32_t CFG1;                            /*!< (@ 0x00000060) ADC_CFG1                                                */
    __IOM uint32_t CFG2;                            /*!< (@ 0x00000064) ADC_CFG2                                                */
    __IOM uint32_t CTRL1;                           /*!< (@ 0x00000068) ADC_CTRL1                                               */
    __IOM uint32_t DATA;                            /*!< (@ 0x0000006C) ADC_SAMP                                                */
    __IOM uint32_t CLK;                             /*!< (@ 0x00000070) ADC_CLK                                                 */

} ADC_Type;                                         /*!< Size = 116 (0x74)                                                      */



/* ============================================================================================================================ */
/* ================                                         AON_CTRL                                          ================= */
/* ============================================================================================================================ */


/**
  * @brief AON_CTRL (AON_CTRL)
  */

typedef struct {                                            /*!< AON_CTRL Structure                                             */

    union {
        __IOM uint8_t AON_CTRL0;                            /*!< AON_CTRL0                                                      */

        struct {
            __IOM uint8_t HOLD_MODE   : 1;                  /*!< nan                                                            */
            __IOM uint8_t RET_MODE    : 1;                  /*!< nan                                                            */
            __IOM uint8_t RET_EN      : 1;                  /*!< nan                                                            */
            __IOM uint8_t ISO_EN      : 1;                  /*!< nan                                                            */
            __IOM uint8_t RET_OPEN    : 4;                  /*!< nan                                                            */
        } AON_CTRL0_b;
    };
    __IM  uint8_t   RESERVED;
    __IM  uint16_t  RESERVED1;

    union {
        __IOM uint32_t SLEEP_TIME;                          /*!< SLEEP_TIME                                                     */

        struct {
            __IOM uint32_t SLEEP_TIME : 32;                 /*!< nan                                                            */
        } SLEEP_TIME_b;
    };
    __IM  uint32_t  RESERVED2[2];

    union {
        __IOM uint32_t WAKEUP_CTRL0;                        /*!< WAKEUP_CTRL0                                                   */

        struct {
            __IOM uint32_t GPIO_WAKEUP_EN   : 24;           /*!< nan                                                            */
            __IOM uint32_t RESERVE          : 8;            /*!< nan                                                            */
        } WAKEUP_CTRL0_b;
    };

    union {
        __IOM uint32_t WAKEUP_CTRL1;                        /*!< WAKEUP_CTRL1                                                   */

        struct {
            __IOM uint32_t GPION_WAKEUP_EN  : 24;           /*!< nan                                                            */
            __IOM uint32_t RESERVE          : 8;            /*!< nan                                                            */
        } WAKEUP_CTRL1_b;
    };

    union {
        __IOM uint32_t WAKEUP_CLEAR;                        /*!< WAKEUP_CLEAR                                                   */

        struct {
            __IOM uint32_t WAKEUP_CLEAR     : 24;           /*!< nan                                                            */
            __IOM uint32_t WAKEUP_AUTOCLEAR : 1;            /*!< nan                                                            */
            uint32_t                        : 7;
        } WAKEUP_CLEAR_b;
    };

    union {
        __IOM uint32_t WAKEUP_RECORD;                       /*!< WAKEUP_RECORD                                                  */

        struct {
            __IM  uint32_t WAKEUP_RECORD    : 24;           /*!< nan                                                            */
            __IOM uint32_t RESERVE          : 8;            /*!< nan                                                            */
        } WAKEUP_RECORD_b;
    };
    __IM  uint32_t  RESERVED3[5];

    union {
        __IOM uint32_t QSPI_CTRL;                           /*!< QSPI_CTRLm                                                     */

        struct {
            __IOM uint32_t REG_CMD_DUMMY    : 5;            /*!< nan                                                            */
            uint32_t                        : 3;
            __IOM uint32_t REG_ADDR_DUMMY   : 6;            /*!< nan                                                            */
            uint32_t                        : 2;
            __IOM uint32_t REG_ADDR_MODE    : 1;            /*!< nan                                                            */
            uint32_t                        : 7;
            __IOM uint32_t RESERVE          : 8;            /*!< nan                                                            */
        } QSPI_CTRL_b;
    };

    union {
        __IOM uint16_t QSPI_CMD_CFG;                        /*!< QSPI_CMD_CFG                                                   */

        struct {
            __IOM uint16_t REG_CMD_TYPE_RD  : 4;            /*!< nan                                                            */
            uint16_t                        : 4;
            __IOM uint16_t REG_CMD_CODE_RD  : 8;            /*!< nan                                                            */
        } QSPI_CMD_CFG_b;
    };
    __IM  uint16_t  RESERVED4;
    __IM  uint32_t  RESERVED5;

    union {
        __IOM uint8_t SET_SCAN_MODE;                        /*!< SET_SCAN_MODE                                                  */

        struct {
            __IOM uint8_t SET_SCAN_MODE : 1;                /*!< nan                                                            */
            uint8_t                     : 7;
        } SET_SCAN_MODE_b;
    };
    __IM  uint8_t   RESERVED6;
    __IM  uint16_t  RESERVED7;
    __IM  uint32_t  RESERVED8;

    union {
        __IOM uint8_t GOSLEEP;                              /*!< GOSLEEP                                                        */

        struct {
            __IOM uint8_t GOSLEEP   : 1;                    /*!< nan                                                            */
            uint8_t                 : 7;
        } GOSLEEP_b;
    };
    __IM  uint8_t   RESERVED9;
    __IM  uint16_t  RESERVED10;

    union {
        __IOM uint8_t GPIO_HOLD;                            /*!< GPIO_HOLD                                                      */

        struct {
            __IOM uint8_t GPIO_HOLD : 1;                    /*!< nan                                                            */
            uint8_t                 : 7;
        } GPIO_HOLD_b;
    };
    __IM  uint8_t   RESERVED11;
    __IM  uint16_t  RESERVED12;

    union {
        __IOM uint8_t RTC_CTRL;                             /*!< RTC_CTRL                                                       */

        struct {
            __IOM uint8_t RTC_EN    : 1;                    /*!< nan                                                            */
            __IOM uint8_t RTC_LD    : 1;                    /*!< nan                                                            */
            __IOM uint8_t RTC_ADD   : 1;                    /*!< nan                                                            */
            __IOM uint8_t RTC_SUB   : 1;                    /*!< nan                                                            */
            uint8_t                 : 4;
        } RTC_CTRL_b;
    };
    __IM  uint8_t   RESERVED13;
    __IM  uint16_t  RESERVED14;

    union {
        __IOM uint32_t RTC_VAL;                             /*!< RTC_VAL                                                        */

        struct {
            __IOM uint32_t RTC_VAL  : 32;                   /*!< nan                                                            */
        } RTC_VAL_b;
    };
    __IM  uint32_t  RESERVED15[10];

    union {
        __IOM uint16_t CPU_RST_RCD;                         /*!< CPU_RST_RCD                                                    */

        struct {
            __IM  uint16_t CPU_RST_RCD  : 10;               /*!< nan                                                            */
            uint16_t                    : 6;
        } CPU_RST_RCD_b;
    };
    __IM  uint16_t  RESERVED16;

    union {
        __IOM uint16_t CPU_RST_CLR;                         /*!< CPU_RST_CLR                                                    */

        struct {
            __OM  uint16_t CPU_RST_CLR  : 10;               /*!< nan                                                            */
            uint16_t                    : 6;
        } CPU_RST_CLR_b;
    };
    __IM  uint16_t  RESERVED17;

    union {
        __IOM uint8_t RST_IGNORE_CTRL;                      /*!< RST_IGNORE_CTRL                                                */

        struct {
            __IOM uint8_t RST_IGNORE_CTRL   : 6;            /*!< nan                                                            */
            uint8_t                         : 2;
        } RST_IGNORE_CTRL_b;
    };
    __IM  uint8_t   RESERVED18;
    __IM  uint16_t  RESERVED19;
    __IM  uint32_t  RESERVED20[31];

    union {
        __IOM uint32_t RCO24M_CFG;                          /*!< RCO24M_CFG                                                     */

        struct {
            __IOM uint32_t AON_RG_RCO24M_TCC        : 4;    /*!< nan                                                            */
            __IOM uint32_t AON_RG_RCO24M_FREQ_SEL   : 3;    /*!< nan                                                            */
            __IOM uint32_t AON_RG_RCO24M_CMP_HP     : 1;    /*!< nan                                                            */
            __IOM uint32_t AON_RCO24M_CC            : 8;    /*!< nan                                                            */
            __IOM uint32_t AON_RCO24M_CC_XO_SU      : 8;    /*!< nan                                                            */
            __IOM uint32_t RESERVE                  : 8;    /*!< nan                                                            */
        } RCO24M_CFG_b;
    };

    union {
        __IOM uint16_t RCO32K_CFG;                          /*!< RCO32K_CFG                                                     */

        struct {
            __IOM uint16_t AON_RG_RCO32K_TCC    : 4;        /*!< nan                                                            */
            __IOM uint16_t AON_RG_RCO32K_IC     : 2;        /*!< nan                                                            */
            __IOM uint16_t AON_RG_RCO32K_CMP_HP : 1;        /*!< nan                                                            */
            __IOM uint16_t AON_RG_RCO32K_CC     : 8;        /*!< nan                                                            */
            uint16_t                            : 1;
        } RCO32K_CFG_b;
    };
    __IM  uint16_t  RESERVED21;

    union {
        __IOM uint8_t XO_CFG_24_sub_0;                      /*!< XO_CFG_24_sub_0                                                */

        struct {
            __IOM uint8_t XO_CFG_24_sub_field_0 : 8;        /*!< 0                                                              */
        } XO_CFG_24_sub_0_b;
    };

    union {
        __IOM uint8_t XO_CFG_24_sub_1;                      /*!< XO_CFG_24_sub_1                                                */

        struct {
            __IOM uint8_t XO_CFG_24_sub_field_1 : 8;        /*!< 0                                                              */
        } XO_CFG_24_sub_1_b;
    };

    union {
        __IOM uint8_t XO_CFG_24_sub_2;                      /*!< XO_CFG_24_sub_2                                                */

        struct {
            __IOM uint8_t XO_CFG_24_sub_field_2 : 8;        /*!< 0                                                              */
        } XO_CFG_24_sub_2_b;
    };
    __IM  uint8_t   RESERVED22;
} AON_CTRL_Type;                                            /*!< Size = 276 (0x114)                                             */


/* ============================================================================================================================ */
/* ================                                           UART                                            ================= */
/* ============================================================================================================================ */


/**
  * @brief UART (UART)
  */

typedef struct {
    union {                            /*!< Address offset: 0x00, 3 reg func      */
        __I  uint32_t RBR;
        __IO uint32_t THR;
        __IO uint32_t DLL;
    };
    union {                            /*!< Address offset: 0x04, 2 reg func      */
        __IO uint32_t DLH;
        __IO uint32_t IER;
    };
    __IO uint32_t FCR;                  /*!< Address offset: 0x08, 2 reg func      */
    __IO uint32_t LCR;                  /*!< Address offset: 0x0C    */
    __IO uint32_t MCR;                  /*!< Address offset: 0x10    */
    __I  uint32_t LSR;                  /*!< Address offset: 0x14    */
    __I  uint32_t MSR;                  /*!< Address offset: 0x18    */
    __I  uint32_t RESERVED0[24];
    __I  uint32_t USR;                  /*!< Address offset: 0x7C    */
    __I  uint32_t RESERVED1[11];
    __IO uint32_t TCR;                  /*!< Address offset: 0xAC    */
    __IO uint32_t DE;                   /*!< Address offset: 0xB0    */
    __IO uint32_t RE;                   /*!< Address offset: 0xB4    */
    __I  uint32_t RESERVED2[2];
    __IO uint32_t DLF;                  /*!< Address offset: 0xC0    */
    __I  uint32_t RESERVED3[2];
    __IO uint32_t EXT;                  /*!< Address offset: 0xCC    */
} UART_TypeDef;



/* ============================================================================================================================ */
/* ================                                           SPIM                                            ================= */
/* ============================================================================================================================ */
/**
* @brief SPIM (SPIM)
*/
typedef struct
{
    __IO uint32_t CTRLR0;               /* Offset 0x00 */
    __IO uint32_t CTRLR1;               /* Offset 0x04 */
    __IO uint32_t SSIENR;               /* Offset 0x08 */
    __I  uint32_t RESERVED0[1];
    __IO uint32_t SER;                  /* Offset 0x10 */
    __IO uint32_t BAUDR;                /* Offset 0x14 */
    __IO uint32_t TXFTLR;               /* Offset 0x18 */
    __IO uint32_t RXFTLR;               /* Offset 0x1C */
    __IO uint32_t TXFLR;                /* Offset 0x20 */
    __IO uint32_t RXFLR;                /* Offest 0x24 */
    __IO uint32_t SR;                   /* Offest 0x28 */
    __IO uint32_t IMR;                  /* Offest 0x2C */
    __IO uint32_t ISR;                  /* Offest 0x30 */
    __I uint32_t RESERVED1[5];
    __IO uint32_t ICR;                  /* Offest 0x48 */
    __I uint32_t RESERVED2[5];
    __IO uint32_t DR16;                 /* Offest 0x60 */
} SPIM_TypeDef;



/* ============================================================================================================================ */
/* ================                                            I2C                                            ================= */
/* ============================================================================================================================ */


/**
  * @brief I2C (I2C)
  */
typedef struct
{
    __IO uint32_t              CON;                      /* Offset 0x00 */
    __IO uint32_t              TAR;                      /* Offset 0x04 */
    __IO uint32_t              SAR;                      /* Offset 0x08 */
    // __IO uint32_t           HS_MADDR;                   /* Offset 0x0C */
    __I  uint32_t              RESERVED0[1];
    __IO uint32_t              DATA_CMD;                 /* Offset 0x10 */
    __IO uint32_t              SS_SCL_HCNT;              /* Offset 0x14 */
    __IO uint32_t              SS_SCL_LCNT;              /* Offset 0x18 */
    __IO uint32_t              FS_SCL_HCNT;              /* Offset 0x1C */
    __IO uint32_t              FS_SCL_LCNT;              /* Offset 0x20 */
    __IO uint32_t              HS_SCL_HCNT;              /* Offest 0x24 */
    __IO uint32_t              HS_SCL_LCNT;              /* Offest 0x28 */
    // __I  uint32_t              RESERVED1[2];
    __IO uint32_t              INT_STAT;                 /* Offest 0x2C */
    __IO uint32_t              INT_MASK;                 /* Offest 0x30 */
    __IO uint32_t              RAW_INT_STAT;             /* Offest 0x34 */
    __IO uint32_t              RX_TL;                    /* Offest 0x38 */
    __IO uint32_t              TX_TL;                    /* Offest 0x3C */
    __IO uint32_t              CLR_INTR;                 /* Offest 0x40 */
    __IO uint32_t              CLR_RX_UNDER;             /* Offest 0x44 */
    __IO uint32_t              CLR_RX_OVER;              /* Offest 0x48 */
    __IO uint32_t              CLR_TX_OVER;              /* Offest 0x4C */
    __IO uint32_t              CLR_RD_REQ;               /* Offest 0x50 */
    __IO uint32_t              CLR_TX_ABRT;              /* Offest 0x54 */
    __IO uint32_t              CLR_RX_DONE;              /* Offest 0x58 */
    __IO uint32_t              CLR_ACTIVITY;             /* Offest 0x5C */
    __IO uint32_t              CLR_STOP_DET;             /* Offest 0x60 */
    __IO uint32_t              CLR_START_DET;            /* Offest 0x64 */
    __I  uint32_t              RESERVED2[1];
    __IO uint32_t              ENABLE;                   /* Offest 0x6C */
    __IO uint32_t              STATUS;                   /* Offest 0x70 */
    // __I  uint32_t              RESERVED3[1];
    __IO uint32_t              TXFLR;                    /* Offest 0x74 */
    __IO uint32_t              RXFLR;                    /* Offest 0x78 */
    // __IO REG_SDA_HOLD_t        SDA_HOLD;                 /* Offest 0x7C */
    // __IO REG_TX_ABRT_SOURCE_t  TX_ABRT_SOURCE;           /* Offest 0x80 */
    // __IO uint32_t              SLV_DATA_NACK;            /* Offest 0x84 */
    // __IO REG_DMA_CR_t          DMA_CTRL;                 /* Offest 0x88 */
    // __IO uint32_t              DMATDL;                   /* Offest 0x8C */
    // __IO uint32_t              DMARDL;                   /* Offest 0x90 */
    // __IO uint32_t              SDA_SETUP;                /* Offest 0x94 */
    // __IO uint32_t              rsv_1[2];
    // __IO uint32_t              FS_SPKLEN;                /* Offest 0xA0 */
    // __IO uint32_t              HS_SPKLEN;                /* Offest 0xA4 */
    // __IO uint32_t              CLR_RESTART_DET;          /* Offest 0xA8 */
    // __IO uint32_t              SCL_STUCK_LOW_TIMEOUT;    /* Offest 0xAC */
    // __IO uint32_t              SDA_STUCK_LOW_TIMEOUT;    /* Offest 0xB0 */
    // __IO uint32_t              CLR_SCL_STUCK_DET;        /* Offest 0xB4 */
} I2C_TypeDef;



/* ============================================================================================================================ */
/* ================                                           SPIS                                            ================= */
/* ============================================================================================================================ */


/**
  * @brief SPIS (SPIS)
  */
typedef struct
{
    __IO uint32_t CTRLR0;               /* Offset 0x00 */
    __I  uint32_t RESERVED0[1];
    __IO uint32_t SSIENR;               /* Offset 0x08 */
    __IO uint32_t MWCR;                 /* Offset 0x0C */
    __IO uint32_t SER;                  /* Offset 0x10 */
    __I  uint32_t RESERVED1[1];
    __IO uint32_t TXFTLR;               /* Offset 0x18 */
    __IO uint32_t RXFTLR;               /* Offset 0x1C */
    __IO uint32_t TXFLR;                /* Offset 0x20 */
    __IO uint32_t RXFLR;                /* Offest 0x24 */
    __IO uint32_t SR;                   /* Offest 0x28 */
    __IO uint32_t IMR;                  /* Offest 0x2C */
    __IO uint32_t ISR;                  /* Offest 0x30 */
    __IO uint32_t RISR;                 /* Offest 0x34 */
    __IO uint32_t TXOICR;               /* Offest 0x38 */
    __IO uint32_t RXOICR;               /* Offest 0x3C */
    __IO uint32_t RXUICR;               /* Offest 0x40 */
    __I uint32_t RESERVED2[1];
    __IO uint32_t ICR;                  /* Offest 0x48 */
    __IO uint32_t DMACR;                /* Offest 0x4C */
    __IO uint32_t DMATDLR;              /* Offest 0x50 */
    __IO uint32_t DMARDLR;              /* Offest 0x54 */
    __I uint32_t RESERVED3[2];
    __IO uint32_t DR16;                 /* Offest 0x60 */
} SPIS_TypeDef;



/* ============================================================================================================================ */
/* ================                                           TIMER                                           ================= */
/* ============================================================================================================================ */


/**
  * @brief TIMER (TIMER)
  */

typedef struct                              /*!< (@ 0x41008000) TIMER Structure                                                 */
{
    __IO uint32_t LOAD_COUNT;               /*!< Address offset: 0x00    */
    __IO uint32_t CURRRENT_VALUE;           /*!< Address offset: 0x04    */
    __IO uint32_t CONTROL_REG;              /*!< Address offset: 0x08    */
    __IO uint32_t EOI;                      /*!< Address offset: 0x0C    */
    __IO uint32_t INT_STATUS;               /*!< Address offset: 0x10    */
} TIMER_TypeDef;                            /*!< Size = 206 (0xce)                                                              */

typedef struct                              /*!< (@ 0x410080A0) TIMER_CFG Structure                                             */
{
    __IO uint32_t TIMERS_INT_STATUS;        /*!< Address offset: 0xA0    */
    __IO uint32_t TIMERS_EOI;               /*!< Address offset: 0xA4    */
    __IO uint32_t TIMERS_RAW_INT_STATUS;    /*!< Address offset: 0xA8    */
    __I  uint32_t RESERVED;                 /*!< Address offset: 0xAC    */
    __IO uint32_t TIMER_LOAD_CCR[8];        /*!< Address offset: 0xB0~0xCF                                                      */
} TIMER_CFG_TypeDef;

/* ============================================================================================================================ */
/* ================                                        ANA_BIAS_EN                                        ================= */
/* ============================================================================================================================ */


/**
  * @brief ANA_BIAS_EN (ANA_BIAS_EN)
  */

typedef struct {                                        /*!< (@ 0x42002000) ANA_BIAS_EN Structure                               */

    union {
        __IOM uint16_t RF_LDO_EN;                       /*!< (@ 0x00000004) RF_LDO_EN                                           */

        struct {
            __IOM uint16_t DA_RX_ADC_VREF_EN    : 1;    /*!< [0..0] nan                                                         */
            __IOM uint16_t DA_LDO_TX_PA_EN      : 1;    /*!< [1..1] nan                                                         */
            __IOM uint16_t DA_LDO_SX_VCO_FC_EN  : 1;    /*!< [2..2] nan                                                         */
            __IOM uint16_t DA_LDO_SX_VCO_EN     : 1;    /*!< [3..3] nan                                                         */
            __IOM uint16_t DA_LDO_SX_EN         : 1;    /*!< [4..4] nan                                                         */
            __IOM uint16_t DA_LDO_RX_LO_EN      : 1;    /*!< [5..5] nan                                                         */
            __IOM uint16_t DA_LDO_RX_LNA_EN     : 1;    /*!< [6..6] nan                                                         */
            __IOM uint16_t DA_LDO_RX_ABB_EN     : 1;    /*!< [7..7] nan                                                         */
            __IOM uint16_t DA_LDO_ADDA_EN       : 1;    /*!< [8..8] nan                                                         */
            __IOM uint16_t DA_BG_EN             : 1;    /*!< [9..9] nan                                                         */
            uint16_t                            : 6;
        } RF_LDO_EN_b;
    };
    __IM  uint16_t  RESERVED;

    union {
        __IOM uint32_t RF_LDO_CFG;                      /*!< (@ 0x00000008) RF_LDO_CFG                                          */

        struct {
            __IOM uint32_t RG_LDO_TX_PA_VC      : 6;    /*!< [5..0] nan                                                         */
            __IOM uint32_t RG_LDO_TX_PA_PWR_SEL : 1;    /*!< [6..6] nan                                                         */
            __IOM uint32_t RG_LDO_SX_VC         : 4;    /*!< [10..7] nan                                                        */
            __IOM uint32_t RG_LDO_SX_VCO_VC     : 4;    /*!< [14..11] nan                                                       */
            __IOM uint32_t RG_LDO_RX_LO_VC      : 4;    /*!< [18..15] nan                                                       */
            __IOM uint32_t RG_LDO_RX_LNA_VC     : 4;    /*!< [22..19] nan                                                       */
            __IOM uint32_t RG_LDO_RX_ABB_VC     : 4;    /*!< [26..23] nan                                                       */
            __IOM uint32_t RG_BG_VTRIM          : 4;    /*!< [30..27] nan                                                       */
            uint32_t                            : 1;
        } RF_LDO_CFG_b;
    };
} ANA_BIAS_EN_Type;                                     /*!< Size = 8 (0x8)                                                     */



/* ============================================================================================================================ */
/* ================                                         ANA_TEST                                          ================= */
/* ============================================================================================================================ */


/**
  * @brief ANA_TEST (ANA_TEST)
  */

typedef struct {                                        /*!< (@ 0x420020ec) ANA_TEST Structure                                  */

    union {
        __IOM uint16_t TEST_CTRL;                       /*!< (@ 0x00000000) TEST_CTRL                                           */

        struct {
            __IOM uint16_t RG_TEST_VOQ_TIA_EN   : 1;    /*!< [0..0] nan                                                         */
            __IOM uint16_t RG_TEST_VOI_TIA_EN   : 1;    /*!< [1..1] nan                                                         */
            __IOM uint16_t RG_TEST_VOQ_BQ_EN    : 1;    /*!< [2..2] nan                                                         */
            __IOM uint16_t RG_TEST_VOI_BQ_EN    : 1;    /*!< [3..3] nan                                                         */
            __IOM uint16_t RG_TEST_DC_SEL       : 4;    /*!< [7..4] nan                                                         */
            __IOM uint16_t RG_TEST_DC_EN        : 1;    /*!< [8..8] nan                                                         */
            __IOM uint16_t RG_BG_AON_TEST_EN    : 1;    /*!< [9..9] nan                                                         */
            __IOM uint16_t RG_BG_TEST_EN        : 1;    /*!< [10..10] nan                                                       */
            uint16_t                            : 5;
        } TEST_CTRL_b;
    };
} ANA_TEST_Type;                                        /*!< Size = 2 (0x2)                                                     */


/** @} */ /* End of group Device_Peripheral_peripherals */


/* ============================================================================================================================ */
/* ================                          Device Specific Peripheral Address Map                           ================= */
/* ============================================================================================================================ */
/** @addtogroup Peripheral_memory_map
  * @{
  */
#define FLASH_BASE          (0x10000000UL)  /*!< FLASH base address */
#define SRAM_BASE           (0x20000000UL)  /*!< SRAM base address */
#define PERIPH_BASE         (0x40000000UL)  /*!< Peripheral base address */

/** @addtogroup Device_Peripheral_peripheralAddr
  * @{
  */
/*!< Peripheral memory map */
#define APBPERIPH_BASE      (PERIPH_BASE)

#define SYS_CTRL_BASE       (APBPERIPH_BASE + 0x00000000UL)
#define GPIO_INOUT_BASE     (APBPERIPH_BASE + 0x00010010UL)
#define GPIO_INTR_BASE      (APBPERIPH_BASE + 0x00010140UL)
#define GPIO_ATF_BASE       (APBPERIPH_BASE + 0x00010200UL)
#define ADC_BASE            (APBPERIPH_BASE + 0x00040000UL)
#define AON_CTRL_BASE       (APBPERIPH_BASE + 0x00080000UL)
#define UART0_BASE          (APBPERIPH_BASE + 0x01001000UL)
#define UART1_BASE          (APBPERIPH_BASE + 0x01002000UL)
#define SPIM0_BASE          (APBPERIPH_BASE + 0x01003000UL)
#define SPIM1_BASE          (APBPERIPH_BASE + 0x01004000UL)
#define I2C_BASE            (APBPERIPH_BASE + 0x01005000UL)
#define SPIS_BASE           (APBPERIPH_BASE + 0x01007000UL)
#define TIMER_BASE          (APBPERIPH_BASE + 0x01008000UL)
#define TIMER1_BASE         (APBPERIPH_BASE + 0x01008014UL)
#define TIMER2_BASE         (APBPERIPH_BASE + 0x01008028UL)
#define TIMER3_BASE         (APBPERIPH_BASE + 0x0100803CUL)
#define TIMER4_BASE         (APBPERIPH_BASE + 0x01008050UL)
#define TIMER5_BASE         (APBPERIPH_BASE + 0x01008064UL)
#define TIMER6_BASE         (APBPERIPH_BASE + 0x01008078UL)
#define TIMER7_BASE         (APBPERIPH_BASE + 0x0100808CUL)
#define TIMER_CFG_BASE      (APBPERIPH_BASE + 0x010080A0UL)
#define ANA_BIAS_EN_BASE    (APBPERIPH_BASE + 0x02002004UL)
#define ANA_TEST_BASE       (APBPERIPH_BASE + 0x020020ECUL)

/** @} */ /* End of group Device_Peripheral_peripheralAddr */


/* ============================================================================================================================ */
/* ================                                  Peripheral declaration                                   ================= */
/* ============================================================================================================================ */


/** @addtogroup Device_Peripheral_declaration
  * @{
  */

#define SYS_CTRL        ((SYS_CTRL_Type *)      SYS_CTRL_BASE)
#define GPIO_INOUT      ((GPIO_INOUT_Type *)    GPIO_INOUT_BASE)
#define GPIO_INTR       ((GPIO_INTR_Type *)     GPIO_INTR_BASE)
#define GPIO_ATF        ((GPIO_ATF_Type *)      GPIO_ATF_BASE)
#define ADC             ((ADC_Type *)           ADC_BASE)
#define AON_CTRL        ((AON_CTRL_Type *)      AON_CTRL_BASE)
#define UART0           ((UART_TypeDef *)       UART0_BASE)
#define UART1           ((UART_TypeDef *)       UART1_BASE)
#define SPIM0           ((SPIM_TypeDef *)       SPIM0_BASE)
#define SPIM1           ((SPIM_TypeDef *)       SPIM1_BASE)
#define I2C             ((I2C_TypeDef *)        I2C_BASE)
#define SPIS            ((SPIS_TypeDef *)       SPIS_BASE)
#define TIMER0          ((TIMER_TypeDef *)      TIMER_BASE)
#define TIMER1          ((TIMER_TypeDef *)      TIMER1_BASE)
#define TIMER2          ((TIMER_TypeDef *)      TIMER2_BASE)
#define TIMER3          ((TIMER_TypeDef *)      TIMER3_BASE)
#define TIMER4          ((TIMER_TypeDef *)      TIMER4_BASE)
#define TIMER5          ((TIMER_TypeDef *)      TIMER5_BASE)
#define TIMER6          ((TIMER_TypeDef *)      TIMER6_BASE)
#define TIMER7          ((TIMER_TypeDef *)      TIMER7_BASE)
#define TIMER_CFG       ((TIMER_CFG_TypeDef *)  TIMER_CFG_BASE)
#define ANA_BIAS_EN     ((ANA_BIAS_EN_Type *)   ANA_BIAS_EN_BASE)
#define ANA_TEST        ((ANA_TEST_Type *)      ANA_TEST_BASE)
/** @} */ /* End of group Device_Peripheral_declaration */


/* =========================================  End of section using anonymous unions  ========================================= */
#if defined (__CC_ARM)
  #pragma pop
#elif defined (__ICCARM__)
  /* leave anonymous unions enabled */
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic pop
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning restore
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#endif


/* ============================================================================================================================ */
/* ================                                Pos/Mask Peripheral Section                                ================= */
/* ============================================================================================================================ */


/** @addtogroup PosMask_peripherals
  * @{
  */


/* ============================================================================================================================ */
/* ================                                         SYS_CTRL                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  REVISION  ========================================================= */
#define SYS_CTRL_REVISION_REVISION_Pos                          (0UL)           /*!< REVISION (Bit 0)                           */
#define SYS_CTRL_REVISION_REVISION_Msk                          (0xffffUL)      /*!< REVISION (Bitfield-Mask: 0xffff)           */
/* =======================================================  SYS_RESET  ======================================================== */
#define SYS_CTRL_SYS_RESET_REG_SWRST_Pos                        (0UL)           /*!< REG_SWRST (Bit 0)                          */
#define SYS_CTRL_SYS_RESET_REG_SWRST_Msk                        (0xffffffffUL)  /*!< REG_SWRST (Bitfield-Mask: 0xffffffff)      */
/* ======================================================  SYS_STATUS  ======================================================== */
#define SYS_CTRL_SYS_STATUS_CODE_CRC_FAIL_Pos                   (2UL)           /*!< CODE_CRC_FAIL (Bit 2)                      */
#define SYS_CTRL_SYS_STATUS_CODE_CRC_FAIL_Msk                   (0x4UL)         /*!< CODE_CRC_FAIL (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_SYS_STATUS_LPO_CLOCK_Pos                       (1UL)           /*!< LPO_CLOCK (Bit 1)                          */
#define SYS_CTRL_SYS_STATUS_LPO_CLOCK_Msk                       (0x2UL)         /*!< LPO_CLOCK (Bitfield-Mask: 0x01)            */
#define SYS_CTRL_SYS_STATUS_CRYSTAL_STABLE_Pos                  (0UL)           /*!< CRYSTAL_STABLE (Bit 0)                     */
#define SYS_CTRL_SYS_STATUS_CRYSTAL_STABLE_Msk                  (0x1UL)         /*!< CRYSTAL_STABLE (Bitfield-Mask: 0x01)       */
/* ======================================================  LOCKUP_CTRL  ======================================================= */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_CNT_Pos               (8UL)           /*!< LOCKUP_RESET_CNT (Bit 8)                   */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_CNT_Msk               (0xff00UL)      /*!< LOCKUP_RESET_CNT (Bitfield-Mask: 0xff)     */
#define SYS_CTRL_LOCKUP_CTRL_MATRIX_WDATA_GATE_EN_Pos           (3UL)           /*!< MATRIX_WDATA_GATE_EN (Bit 3)               */
#define SYS_CTRL_LOCKUP_CTRL_MATRIX_WDATA_GATE_EN_Msk           (0x8UL)         /*!< MATRIX_WDATA_GATE_EN (Bitfield-Mask: 0x01) */
#define SYS_CTRL_LOCKUP_CTRL_MATRIX_BUS_GATE_EN_Pos             (2UL)           /*!< MATRIX_BUS_GATE_EN (Bit 2)                 */
#define SYS_CTRL_LOCKUP_CTRL_MATRIX_BUS_GATE_EN_Msk             (0x4UL)         /*!< MATRIX_BUS_GATE_EN (Bitfield-Mask: 0x01)   */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_MODE_Pos              (1UL)           /*!< LOCKUP_RESET_MODE (Bit 1)                  */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_MODE_Msk              (0x2UL)         /*!< LOCKUP_RESET_MODE (Bitfield-Mask: 0x01)    */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_EN_Pos                (0UL)           /*!< LOCKUP_RESET_EN (Bit 0)                    */
#define SYS_CTRL_LOCKUP_CTRL_LOCKUP_RESET_EN_Msk                (0x1UL)         /*!< LOCKUP_RESET_EN (Bitfield-Mask: 0x01)      */
/* ======================================================  SYS_CLKSEL  ======================================================== */
#define SYS_CTRL_SYS_CLKSEL_REG_SPIS0_CLK_SEL_Pos               (18UL)          /*!< REG_SPIS0_CLK_SEL (Bit 18)                 */
#define SYS_CTRL_SYS_CLKSEL_REG_SPIS0_CLK_SEL_Msk               (0xc0000UL)     /*!< REG_SPIS0_CLK_SEL (Bitfield-Mask: 0x03)    */
#define SYS_CTRL_SYS_CLKSEL_REG_OTP_CLK_SEL_Pos                 (16UL)          /*!< REG_OTP_CLK_SEL (Bit 16)                   */
#define SYS_CTRL_SYS_CLKSEL_REG_OTP_CLK_SEL_Msk                 (0x30000UL)     /*!< REG_OTP_CLK_SEL (Bitfield-Mask: 0x03)      */
#define SYS_CTRL_SYS_CLKSEL_REG_UART_CLK_SEL_Pos                (10UL)          /*!< REG_UART_CLK_SEL (Bit 10)                  */
#define SYS_CTRL_SYS_CLKSEL_REG_UART_CLK_SEL_Msk                (0xc00UL)       /*!< REG_UART_CLK_SEL (Bitfield-Mask: 0x03)     */
#define SYS_CTRL_SYS_CLKSEL_REG_CPU_CLK_SYSSEL_Pos              (8UL)           /*!< REG_CPU_CLK_SYSSEL (Bit 8)                 */
#define SYS_CTRL_SYS_CLKSEL_REG_CPU_CLK_SYSSEL_Msk              (0x300UL)       /*!< REG_CPU_CLK_SYSSEL (Bitfield-Mask: 0x03)   */
#define SYS_CTRL_SYS_CLKSEL_REG_CPU_CLK_SEL_Pos                 (4UL)           /*!< REG_CPU_CLK_SEL (Bit 4)                    */
#define SYS_CTRL_SYS_CLKSEL_REG_CPU_CLK_SEL_Msk                 (0x70UL)        /*!< REG_CPU_CLK_SEL (Bitfield-Mask: 0x07)      */
#define SYS_CTRL_SYS_CLKSEL_REG_QSPI_CLK_SYSSEL_Pos             (2UL)           /*!< REG_QSPI_CLK_SYSSEL (Bit 2)                */
#define SYS_CTRL_SYS_CLKSEL_REG_QSPI_CLK_SYSSEL_Msk             (0xcUL)         /*!< REG_QSPI_CLK_SYSSEL (Bitfield-Mask: 0x03)  */
#define SYS_CTRL_SYS_CLKSEL_REG_QSPI_CLK_SEL_Pos                (0UL)           /*!< REG_QSPI_CLK_SEL (Bit 0)                   */
#define SYS_CTRL_SYS_CLKSEL_REG_QSPI_CLK_SEL_Msk                (0x3UL)         /*!< REG_QSPI_CLK_SEL (Bitfield-Mask: 0x03)     */
#define SYS_CTRL_SYS_CLKSEL_RESERVE_Pos                         (24UL)          /*!< RESERVE (Bit 24)                           */
#define SYS_CTRL_SYS_CLKSEL_RESERVE_Msk                         (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)              */
/* ===================================================  PWMTT_CLK_SYSSEL  ===================================================== */
#define SYS_CTRL_PWMTT_CLK_SYSSEL_REG_PWMTT_CLK_SYSSEL_Pos      (0UL)           /*!< REG_PWMTT_CLK_SYSSEL (Bit 0)               */
#define SYS_CTRL_PWMTT_CLK_SYSSEL_REG_PWMTT_CLK_SYSSEL_Msk      (0xffffUL)      /*!< REG_PWMTT_CLK_SYSSEL (Bitfield-Mask:0xffff)*/
/* =====================================================  PWMTT_CLK_SEL  ====================================================== */
#define SYS_CTRL_PWMTT_CLK_SEL_REG_PWMTT_CLK_SEL_Pos            (0UL)           /*!< REG_PWMTT_CLK_SEL (Bit 0)                  */
#define SYS_CTRL_PWMTT_CLK_SEL_REG_PWMTT_CLK_SEL_Msk            (0xffffffffUL)  /*!< REG_PWMTT_CLK_SEL (Bitfield-Mask:0xffffffff)*/
/* ======================================================  PWM_OUT_SEL  ======================================================= */
#define SYS_CTRL_PWM_OUT_SEL_PWM_OUT_SEL_Pos                    (0UL)           /*!< PWM_OUT_SEL (Bit 0)                        */
#define SYS_CTRL_PWM_OUT_SEL_PWM_OUT_SEL_Msk                    (0x1UL)         /*!< PWM_OUT_SEL (Bitfield-Mask: 0x01)          */
/* =======================================================  BIST_CTRL  ======================================================== */
#define SYS_CTRL_BIST_CTRL_BIST_TMR_EN_Pos                      (4UL)           /*!< BIST_TMR_EN (Bit 4)                        */
#define SYS_CTRL_BIST_CTRL_BIST_TMR_EN_Msk                      (0x10UL)        /*!< BIST_TMR_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_BIST_CTRL_BIST_RST_EN_Pos                      (3UL)           /*!< BIST_RST_EN (Bit 3)                        */
#define SYS_CTRL_BIST_CTRL_BIST_RST_EN_Msk                      (0x8UL)         /*!< BIST_RST_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_BIST_CTRL_BIST_MUX_MODE_Pos                    (2UL)           /*!< BIST_MUX_MODE (Bit 2)                      */
#define SYS_CTRL_BIST_CTRL_BIST_MUX_MODE_Msk                    (0x4UL)         /*!< BIST_MUX_MODE (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_BIST_CTRL_BIST_EN_Pos                          (1UL)           /*!< BIST_EN (Bit 1)                            */
#define SYS_CTRL_BIST_CTRL_BIST_EN_Msk                          (0x2UL)         /*!< BIST_EN (Bitfield-Mask: 0x01)              */
#define SYS_CTRL_BIST_CTRL_BIST_MODE_Pos                        (0UL)           /*!< BIST_MODE (Bit 0)                          */
#define SYS_CTRL_BIST_CTRL_BIST_MODE_Msk                        (0x1UL)         /*!< BIST_MODE (Bitfield-Mask: 0x01)            */
/* ======================================================  BIST_STATE  ======================================================== */
#define SYS_CTRL_BIST_STATE_BIST_FAIL_Pos                       (16UL)          /*!< BIST_FAIL (Bit 16)                         */
#define SYS_CTRL_BIST_STATE_BIST_FAIL_Msk                       (0xffff0000UL)  /*!< BIST_FAIL (Bitfield-Mask: 0xffff)          */
#define SYS_CTRL_BIST_STATE_BIST_DONE_Pos                       (0UL)           /*!< BIST_DONE (Bit 0)                          */
#define SYS_CTRL_BIST_STATE_BIST_DONE_Msk                       (0xffffUL)      /*!< BIST_DONE (Bitfield-Mask: 0xffff)          */
/* ===================================================  BIST_STATE_NORST  ===================================================== */
#define SYS_CTRL_BIST_STATE_NORST_BIST_FAIL_NORST_Pos           (16UL)          /*!< BIST_FAIL_NORST (Bit 16)                   */
#define SYS_CTRL_BIST_STATE_NORST_BIST_FAIL_NORST_Msk           (0xffff0000UL)  /*!< BIST_FAIL_NORST (Bitfield-Mask: 0xffff)    */
#define SYS_CTRL_BIST_STATE_NORST_BIST_DONE_NORST_Pos           (0UL)           /*!< BIST_DONE_NORST (Bit 0)                    */
#define SYS_CTRL_BIST_STATE_NORST_BIST_DONE_NORST_Msk           (0x1UL)         /*!< BIST_DONE_NORST (Bitfield-Mask: 0x01)      */
/* =======================================================  OTP_CTRL  ========================================================= */
#define SYS_CTRL_OTP_CTRL_OTP_CTRL_Pos                          (0UL)           /*!< OTP_CTRL (Bit 0)                           */
#define SYS_CTRL_OTP_CTRL_OTP_CTRL_Msk                          (0x7ffUL)       /*!< OTP_CTRL (Bitfield-Mask: 0x7ff)            */
/* =======================================================  OTP_PADDR  ======================================================== */
#define SYS_CTRL_OTP_PADDR_OTP_PA_EN_Pos                        (20UL)          /*!< OTP_PA_EN (Bit 20)                         */
#define SYS_CTRL_OTP_PADDR_OTP_PA_EN_Msk                        (0x100000UL)    /*!< OTP_PA_EN (Bitfield-Mask: 0x01)            */
#define SYS_CTRL_OTP_PADDR_OTP_PA_Pos                           (8UL)           /*!< OTP_PA (Bit 8)                             */
#define SYS_CTRL_OTP_PADDR_OTP_PA_Msk                           (0xfff00UL)     /*!< OTP_PA (Bitfield-Mask: 0xfff)              */
#define SYS_CTRL_OTP_PADDR_OTP_PAIO_Pos                         (0UL)           /*!< OTP_PAIO (Bit 0)                           */
#define SYS_CTRL_OTP_PADDR_OTP_PAIO_Msk                         (0x3fUL)        /*!< OTP_PAIO (Bitfield-Mask: 0x3f)             */
#define SYS_CTRL_OTP_PADDR_RESERVE_Pos                          (24UL)          /*!< RESERVE (Bit 24)                           */
#define SYS_CTRL_OTP_PADDR_RESERVE_Msk                          (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)              */
/* =======================================================  OTP_PDIN  ========================================================= */
#define SYS_CTRL_OTP_PDIN_OTP_PDIN_Pos                          (0UL)           /*!< OTP_PDIN (Bit 0)                           */
#define SYS_CTRL_OTP_PDIN_OTP_PDIN_Msk                          (0xffffffffUL)  /*!< OTP_PDIN (Bitfield-Mask: 0xffffffff)       */
/* =======================================================  OTP_PDOUT  ======================================================== */
#define SYS_CTRL_OTP_PDOUT_OTP_PDOUT_Pos                        (0UL)           /*!< OTP_PDOUT (Bit 0)                          */
#define SYS_CTRL_OTP_PDOUT_OTP_PDOUT_Msk                        (0xffffffffUL)  /*!< OTP_PDOUT (Bitfield-Mask: 0xffffffff)      */
/* =====================================================  OTP_PRG_STATE  ====================================================== */
#define SYS_CTRL_OTP_PRG_STATE_OTP_PRG_STATE_Pos                (0UL)           /*!< OTP_PRG_STATE (Bit 0)                      */
#define SYS_CTRL_OTP_PRG_STATE_OTP_PRG_STATE_Msk                (0x7UL)         /*!< OTP_PRG_STATE (Bitfield-Mask: 0x07)        */
/* =====================================================  OTP_PRG_CFG0  ======================================================= */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TPPH_Pos                      (24UL)          /*!< OTP_TPPH (Bit 24)                          */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TPPH_Msk                      (0x1f000000UL)  /*!< OTP_TPPH (Bitfield-Mask: 0x1f)             */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TPPS_Pos                      (16UL)          /*!< OTP_TPPS (Bit 16)                          */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TPPS_Msk                      (0x1f0000UL)    /*!< OTP_TPPS (Bitfield-Mask: 0x1f)             */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TCSH_Pos                      (8UL)           /*!< OTP_TCSH (Bit 8)                           */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TCSH_Msk                      (0xf00UL)       /*!< OTP_TCSH (Bitfield-Mask: 0x0f)             */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TCSP_Pos                      (0UL)           /*!< OTP_TCSP (Bit 0)                           */
#define SYS_CTRL_OTP_PRG_CFG0_OTP_TCSP_Msk                      (0x3fUL)        /*!< OTP_TCSP (Bitfield-Mask: 0x3f)             */
/* =====================================================  OTP_PRG_CFG1  ======================================================= */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_PWE_MODE_Pos                  (24UL)          /*!< OTP_PWE_MODE (Bit 24)                      */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_PWE_MODE_Msk                  (0x1000000UL)   /*!< OTP_PWE_MODE (Bitfield-Mask: 0x01)         */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_PRG_PULSE_Pos                 (16UL)          /*!< OTP_PRG_PULSE (Bit 16)                     */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_PRG_PULSE_Msk                 (0x3f0000UL)    /*!< OTP_PRG_PULSE (Bitfield-Mask: 0x3f)        */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_TPWI_Pos                      (8UL)           /*!< OTP_TPWI (Bit 8)                           */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_TPWI_Msk                      (0xf00UL)       /*!< OTP_TPWI (Bitfield-Mask: 0x0f)             */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_TPW_Pos                       (0UL)           /*!< OTP_TPW (Bit 0)                            */
#define SYS_CTRL_OTP_PRG_CFG1_OTP_TPW_Msk                       (0x3fUL)        /*!< OTP_TPW (Bitfield-Mask: 0x3f)              */
/* ======================================================  CLKCAL_CTRL  ======================================================= */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_Pos                     (5UL)           /*!< CLKCAL_INT (Bit 5)                         */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_Msk                     (0x20UL)        /*!< CLKCAL_INT (Bitfield-Mask: 0x01)           */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_FINISH_Pos                  (4UL)           /*!< CLKCAL_FINISH (Bit 4)                      */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_FINISH_Msk                  (0x10UL)        /*!< CLKCAL_FINISH (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_CLR_Pos                 (3UL)           /*!< CLKCAL_INT_CLR (Bit 3)                     */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_CLR_Msk                 (0x8UL)         /*!< CLKCAL_INT_CLR (Bitfield-Mask: 0x01)       */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_EN_Pos                  (2UL)           /*!< CLKCAL_INT_EN (Bit 2)                      */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_INT_EN_Msk                  (0x4UL)         /*!< CLKCAL_INT_EN (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_RESET_Pos                   (1UL)           /*!< CLKCAL_RESET (Bit 1)                       */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_RESET_Msk                   (0x2UL)         /*!< CLKCAL_RESET (Bitfield-Mask: 0x01)         */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_ENABLE_Pos                  (0UL)           /*!< CLKCAL_ENABLE (Bit 0)                      */
#define SYS_CTRL_CLKCAL_CTRL_CLKCAL_ENABLE_Msk                  (0x1UL)         /*!< CLKCAL_ENABLE (Bitfield-Mask: 0x01)        */
/* =====================================================  CLKCAL_CLKSEL  ====================================================== */
#define SYS_CTRL_CLKCAL_CLKSEL_CLKCAL_CLK1_SEL_Pos              (8UL)           /*!< CLKCAL_CLK1_SEL (Bit 8)                    */
#define SYS_CTRL_CLKCAL_CLKSEL_CLKCAL_CLK1_SEL_Msk              (0x1f00UL)      /*!< CLKCAL_CLK1_SEL (Bitfield-Mask: 0x1f)      */
#define SYS_CTRL_CLKCAL_CLKSEL_CLKCAL_CLK0_SEL_Pos              (0UL)           /*!< CLKCAL_CLK0_SEL (Bit 0)                    */
#define SYS_CTRL_CLKCAL_CLKSEL_CLKCAL_CLK0_SEL_Msk              (0x1fUL)        /*!< CLKCAL_CLK0_SEL (Bitfield-Mask: 0x1f)      */
/* ======================================================  CLKCAL_CNT0  ======================================================= */
#define SYS_CTRL_CLKCAL_CNT0_CLKCAL_CNT0_Pos                    (0UL)           /*!< CLKCAL_CNT0 (Bit 0)                        */
#define SYS_CTRL_CLKCAL_CNT0_CLKCAL_CNT0_Msk                    (0xffffffffUL)  /*!< CLKCAL_CNT0 (Bitfield-Mask: 0xffffffff)    */
/* ======================================================  CLKCAL_CNT1  ======================================================= */
#define SYS_CTRL_CLKCAL_CNT1_CLKCAL_CNT1_Pos                    (0UL)           /*!< CLKCAL_CNT1 (Bit 0)                        */
#define SYS_CTRL_CLKCAL_CNT1_CLKCAL_CNT1_Msk                    (0xffffffffUL)  /*!< CLKCAL_CNT1 (Bitfield-Mask: 0xffffffff)    */
/* ======================================================  SPIS0_CTRL  ======================================================== */
#define SYS_CTRL_SPIS0_CTRL_SPIS0_NCS_FORCE_VAL_Pos             (1UL)           /*!< SPIS0_NCS_FORCE_VAL (Bit 1)                */
#define SYS_CTRL_SPIS0_CTRL_SPIS0_NCS_FORCE_VAL_Msk             (0x2UL)         /*!< SPIS0_NCS_FORCE_VAL (Bitfield-Mask: 0x01)  */
#define SYS_CTRL_SPIS0_CTRL_SPIS0_NCS_FORCE_EN_Pos              (0UL)           /*!< SPIS0_NCS_FORCE_EN (Bit 0)                 */
#define SYS_CTRL_SPIS0_CTRL_SPIS0_NCS_FORCE_EN_Msk              (0x1UL)         /*!< SPIS0_NCS_FORCE_EN (Bitfield-Mask: 0x01)   */
/* ========================================================  AON_RTC  ========================================================= */
#define SYS_CTRL_AON_RTC_AON_RTC_Pos                            (0UL)           /*!< AON_RTC (Bit 0)                            */
#define SYS_CTRL_AON_RTC_AON_RTC_Msk                            (0xffffffffUL)  /*!< AON_RTC (Bitfield-Mask: 0xffffffff)        */
/* ======================================================  AON_RTC_TO  ======================================================== */
#define SYS_CTRL_AON_RTC_TO_AON_RTC_TO_Pos                      (0UL)           /*!< AON_RTC_TO (Bit 0)                         */
#define SYS_CTRL_AON_RTC_TO_AON_RTC_TO_Msk                      (0xffffffffUL)  /*!< AON_RTC_TO (Bitfield-Mask: 0xffffffff)     */
/* ======================================================  AON_RTC_IRQ  ======================================================= */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_OVFL_IS_Pos                (9UL)           /*!< AON_RTC_OVFL_IS (Bit 9)                    */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_OVFL_IS_Msk                (0x200UL)       /*!< AON_RTC_OVFL_IS (Bitfield-Mask: 0x01)      */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_TO_IS_Pos                  (8UL)           /*!< AON_RTC_TO_IS (Bit 8)                      */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_TO_IS_Msk                  (0x100UL)       /*!< AON_RTC_TO_IS (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_OVFL_IE_Pos                (1UL)           /*!< AON_RTC_OVFL_IE (Bit 1)                    */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_OVFL_IE_Msk                (0x2UL)         /*!< AON_RTC_OVFL_IE (Bitfield-Mask: 0x01)      */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_TO_IE_Pos                  (0UL)           /*!< AON_RTC_TO_IE (Bit 0)                      */
#define SYS_CTRL_AON_RTC_IRQ_AON_RTC_TO_IE_Msk                  (0x1UL)         /*!< AON_RTC_TO_IE (Bitfield-Mask: 0x01)        */
/* =====================================================  LVD_CTRL_DIG  ======================================================= */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FALL_STAT_Pos                 (27UL)          /*!< LVD_FALL_STAT (Bit 27)                     */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FALL_STAT_Msk                 (0x8000000UL)   /*!< LVD_FALL_STAT (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RISE_STAT_Pos                 (26UL)          /*!< LVD_RISE_STAT (Bit 26)                     */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RISE_STAT_Msk                 (0x4000000UL)   /*!< LVD_RISE_STAT (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_LOW_STAT_Pos                  (25UL)          /*!< LVD_LOW_STAT (Bit 25)                      */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_LOW_STAT_Msk                  (0x2000000UL)   /*!< LVD_LOW_STAT (Bitfield-Mask: 0x01)         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_HIGH_STAT_Pos                 (24UL)          /*!< LVD_HIGH_STAT (Bit 24)                     */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_HIGH_STAT_Msk                 (0x1000000UL)   /*!< LVD_HIGH_STAT (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FALL_EN_Pos                   (19UL)          /*!< LVD_FALL_EN (Bit 19)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FALL_EN_Msk                   (0x80000UL)     /*!< LVD_FALL_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RISE_EN_Pos                   (18UL)          /*!< LVD_RISE_EN (Bit 18)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RISE_EN_Msk                   (0x40000UL)     /*!< LVD_RISE_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_LOW_EN_Pos                    (17UL)          /*!< LVD_LOW_EN (Bit 17)                        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_LOW_EN_Msk                    (0x20000UL)     /*!< LVD_LOW_EN (Bitfield-Mask: 0x01)           */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_HIGH_EN_Pos                   (16UL)          /*!< LVD_HIGH_EN (Bit 16)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_HIGH_EN_Msk                   (0x10000UL)     /*!< LVD_HIGH_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FILT_WIN_Pos                  (8UL)           /*!< LVD_FILT_WIN (Bit 8)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FILT_WIN_Msk                  (0x1f00UL)      /*!< LVD_FILT_WIN (Bitfield-Mask: 0x1f)         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_PIN_FILT_Pos                  (7UL)           /*!< LVD_PIN_FILT (Bit 7)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_PIN_FILT_Msk                  (0x80UL)        /*!< LVD_PIN_FILT (Bitfield-Mask: 0x01)         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_PIN_RAW_Pos                   (6UL)           /*!< LVD_PIN_RAW (Bit 6)                        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_PIN_RAW_Msk                   (0x40UL)        /*!< LVD_PIN_RAW (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_STAT_CLR_Pos                  (4UL)           /*!< LVD_STAT_CLR (Bit 4)                       */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_STAT_CLR_Msk                  (0x10UL)        /*!< LVD_STAT_CLR (Bitfield-Mask: 0x01)         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FILT_EN_Pos                   (3UL)           /*!< LVD_FILT_EN (Bit 3)                        */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_FILT_EN_Msk                   (0x8UL)         /*!< LVD_FILT_EN (Bitfield-Mask: 0x01)          */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_INT_EN_Pos                    (2UL)           /*!< LVD_INT_EN (Bit 2)                         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_INT_EN_Msk                    (0x4UL)         /*!< LVD_INT_EN (Bitfield-Mask: 0x01)           */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RST_EN_Pos                    (1UL)           /*!< LVD_RST_EN (Bit 1)                         */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_RST_EN_Msk                    (0x2UL)         /*!< LVD_RST_EN (Bitfield-Mask: 0x01)           */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_EN_Pos                        (0UL)           /*!< LVD_EN (Bit 0)                             */
#define SYS_CTRL_LVD_CTRL_DIG_LVD_EN_Msk                        (0x1UL)         /*!< LVD_EN (Bitfield-Mask: 0x01)               */
/* =====================================================  LVD_CTRL_ANA  ======================================================= */
#define SYS_CTRL_LVD_CTRL_ANA_DA_LVD_EN_Pos                     (8UL)           /*!< DA_LVD_EN (Bit 8)                          */
#define SYS_CTRL_LVD_CTRL_ANA_DA_LVD_EN_Msk                     (0x100UL)       /*!< DA_LVD_EN (Bitfield-Mask: 0x01)            */
#define SYS_CTRL_LVD_CTRL_ANA_DA_LVD_SEL_Pos                    (6UL)           /*!< DA_LVD_SEL (Bit 6)                         */
#define SYS_CTRL_LVD_CTRL_ANA_DA_LVD_SEL_Msk                    (0xc0UL)        /*!< DA_LVD_SEL (Bitfield-Mask: 0x03)           */
#define SYS_CTRL_LVD_CTRL_ANA_RG_LVD_VTHC_Pos                   (0UL)           /*!< RG_LVD_VTHC (Bit 0)                        */
#define SYS_CTRL_LVD_CTRL_ANA_RG_LVD_VTHC_Msk                   (0x3fUL)        /*!< RG_LVD_VTHC (Bitfield-Mask: 0x3f)          */
/* ========================================================  WDT_SET  ========================================================= */
#define SYS_CTRL_WDT_SET_WDT_CNT_Pos                            (0UL)           /*!< WDT_CNT (Bit 0)                            */
#define SYS_CTRL_WDT_SET_WDT_CNT_Msk                            (0xffUL)        /*!< WDT_CNT (Bitfield-Mask: 0xff)              */
/* ========================================================  WDT_CFG  ========================================================= */
#define SYS_CTRL_WDT_CFG_WDT_INT_EN_Pos                         (1UL)           /*!< WDT_INT_EN (Bit 1)                         */
#define SYS_CTRL_WDT_CFG_WDT_INT_EN_Msk                         (0x2UL)         /*!< WDT_INT_EN (Bitfield-Mask: 0x01)           */
#define SYS_CTRL_WDT_CFG_WDT_EN_Pos                             (0UL)           /*!< WDT_EN (Bit 0)                             */
#define SYS_CTRL_WDT_CFG_WDT_EN_Msk                             (0x1UL)         /*!< WDT_EN (Bitfield-Mask: 0x01)               */
/* ======================================================  WDT_STATUS  ======================================================== */
#define SYS_CTRL_WDT_STATUS_WDT_RSTN_Pos                        (13UL)          /*!< WDT_RSTN (Bit 13)                          */
#define SYS_CTRL_WDT_STATUS_WDT_RSTN_Msk                        (0x2000UL)      /*!< WDT_RSTN (Bitfield-Mask: 0x01)             */
#define SYS_CTRL_WDT_STATUS_WDT_RST_STATUS_Pos                  (12UL)          /*!< WDT_RST_STATUS (Bit 12)                    */
#define SYS_CTRL_WDT_STATUS_WDT_RST_STATUS_Msk                  (0x1000UL)      /*!< WDT_RST_STATUS (Bitfield-Mask: 0x01)       */
#define SYS_CTRL_WDT_STATUS_WDT_CNT_MONITOR_Pos                 (0UL)           /*!< WDT_CNT_MONITOR (Bit 0)                    */
#define SYS_CTRL_WDT_STATUS_WDT_CNT_MONITOR_Msk                 (0x1ffUL)       /*!< WDT_CNT_MONITOR (Bitfield-Mask: 0x1ff)     */
/* ========================================================  SDMA_EN  ========================================================= */
#define SYS_CTRL_SDMA_EN_SDMA_EN_Pos                            (0UL)           /*!< SDMA_EN (Bit 0)                            */
#define SYS_CTRL_SDMA_EN_SDMA_EN_Msk                            (0x1UL)         /*!< SDMA_EN (Bitfield-Mask: 0x01)              */
/* =================================================  SDMA_TASK_TABLE_ADDR  =================================================== */
#define SYS_CTRL_SDMA_TASK_TABLE_ADDR_SDMA_TASK_TABLE_ADDR_Pos  (0UL)           /*!< SDMA_TASK_TABLE_ADDR (Bit 0)               */
#define SYS_CTRL_SDMA_TASK_TABLE_ADDR_SDMA_TASK_TABLE_ADDR_Msk  (0xffffffffUL)  /*!< SDMA_TASK_TABLE_ADDR (Bitfield-Mask:0xffffffff)*/
/* ======================================================  SDMA_ACTION  ======================================================= */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_REMOVE_Pos               (2UL)           /*!< SDMA_TASK_REMOVE (Bit 2)                   */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_REMOVE_Msk               (0x4UL)         /*!< SDMA_TASK_REMOVE (Bitfield-Mask: 0x01)     */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_ADD_Pos                  (1UL)           /*!< SDMA_TASK_ADD (Bit 1)                      */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_ADD_Msk                  (0x2UL)         /*!< SDMA_TASK_ADD (Bitfield-Mask: 0x01)        */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_LOAD_Pos                 (0UL)           /*!< SDMA_TASK_LOAD (Bit 0)                     */
#define SYS_CTRL_SDMA_ACTION_SDMA_TASK_LOAD_Msk                 (0x1UL)         /*!< SDMA_TASK_LOAD (Bitfield-Mask: 0x01)       */
/* =====================================================  SDMA_TASK_VAL  ====================================================== */
#define SYS_CTRL_SDMA_TASK_VAL_SDMA_TASK_VAL_Pos                (0UL)           /*!< SDMA_TASK_VAL (Bit 0)                      */
#define SYS_CTRL_SDMA_TASK_VAL_SDMA_TASK_VAL_Msk                (0xffffffffUL)  /*!< SDMA_TASK_VAL (Bitfield-Mask: 0xffffffff)  */
/* ===================================================  SDMA_TASK_STATUS  ===================================================== */
#define SYS_CTRL_SDMA_TASK_STATUS_SDMA_TASK_STATUS_Pos          (0UL)           /*!< SDMA_TASK_STATUS (Bit 0)                   */
#define SYS_CTRL_SDMA_TASK_STATUS_SDMA_TASK_STATUS_Msk          (0xffffffffUL)  /*!< SDMA_TASK_STATUS (Bitfield-Mask:0xffffffff)*/
/* ====================================================  SDMA_INT_STATUS  ===================================================== */
#define SYS_CTRL_SDMA_INT_STATUS_SDMA_INT_STATUS_Pos            (0UL)           /*!< SDMA_INT_STATUS (Bit 0)                    */
#define SYS_CTRL_SDMA_INT_STATUS_SDMA_INT_STATUS_Msk            (0xffffffffUL)  /*!< SDMA_INT_STATUS (Bitfield-Mask: 0xffffffff)*/
/* ====================================================  SDMA_INT_CLEAR  ====================================================== */
#define SYS_CTRL_SDMA_INT_CLEAR_SDMA_INT_CLEAR_Pos              (0UL)           /*!< SDMA_INT_CLEAR (Bit 0)                     */
#define SYS_CTRL_SDMA_INT_CLEAR_SDMA_INT_CLEAR_Msk              (0xffffffffUL)  /*!< SDMA_INT_CLEAR (Bitfield-Mask: 0xffffffff) */


/* ============================================================================================================================ */
/* ================                                        GPIO_INOUT                                         ================= */
/* ============================================================================================================================ */

/* ====================================================  GPIO_FILT_CTRL  ====================================================== */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_FILT_WIN_Pos (16UL)              /*!< GPIO_FILT_WIN (Bit 16)                             */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_FILT_WIN_Msk (0xf0000UL)         /*!< GPIO_FILT_WIN (Bitfield-Mask: 0x0f)                */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_FILT_EN_Pos  (8UL)               /*!< GPIO_FILT_EN (Bit 8)                               */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_FILT_EN_Msk  (0x700UL)           /*!< GPIO_FILT_EN (Bitfield-Mask: 0x07)                 */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_GRP_EN_Pos   (0UL)               /*!< GPIO_GRP_EN (Bit 0)                                */
#define GPIO_INOUT_GPIO_FILT_CTRL_GPIO_GRP_EN_Msk   (0x7UL)             /*!< GPIO_GRP_EN (Bitfield-Mask: 0x07)                  */
#define GPIO_INOUT_GPIO_FILT_CTRL_RESERVE_Pos       (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_FILT_CTRL_RESERVE_Msk       (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ========================================================  GPIO_I  ========================================================== */
#define GPIO_INOUT_GPIO_I_GPIO_I_Pos                (0UL)               /*!< GPIO_I (Bit 0)                                     */
#define GPIO_INOUT_GPIO_I_GPIO_I_Msk                (0xffffffUL)        /*!< GPIO_I (Bitfield-Mask: 0xffffff)                   */
#define GPIO_INOUT_GPIO_I_RESERVE_Pos               (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_I_RESERVE_Msk               (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ========================================================  GPIO_OE  ========================================================= */
#define GPIO_INOUT_GPIO_OE_GPIO_OE_Pos              (0UL)               /*!< GPIO_OE (Bit 0)                                    */
#define GPIO_INOUT_GPIO_OE_GPIO_OE_Msk              (0xffffffUL)        /*!< GPIO_OE (Bitfield-Mask: 0xffffff)                  */
#define GPIO_INOUT_GPIO_OE_RESERVE_Pos              (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_OE_RESERVE_Msk              (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ========================================================  GPIO_O  ========================================================== */
#define GPIO_INOUT_GPIO_O_GPIO_O_Pos                (0UL)               /*!< GPIO_O (Bit 0)                                     */
#define GPIO_INOUT_GPIO_O_GPIO_O_Msk                (0xffffffUL)        /*!< GPIO_O (Bitfield-Mask: 0xffffff)                   */
#define GPIO_INOUT_GPIO_O_RESERVE_Pos               (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_O_RESERVE_Msk               (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ======================================================  GPIO_O_SET  ======================================================== */
#define GPIO_INOUT_GPIO_O_SET_GPIO_O_SET_Pos        (0UL)               /*!< GPIO_O_SET (Bit 0)                                 */
#define GPIO_INOUT_GPIO_O_SET_GPIO_O_SET_Msk        (0xffffffUL)        /*!< GPIO_O_SET (Bitfield-Mask: 0xffffff)               */
#define GPIO_INOUT_GPIO_O_SET_RESERVE_Pos           (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_O_SET_RESERVE_Msk           (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ======================================================  GPIO_O_CLR  ======================================================== */
#define GPIO_INOUT_GPIO_O_CLR_GPIO_O_CLR_Pos        (0UL)               /*!< GPIO_O_CLR (Bit 0)                                 */
#define GPIO_INOUT_GPIO_O_CLR_GPIO_O_CLR_Msk        (0xffffffUL)        /*!< GPIO_O_CLR (Bitfield-Mask: 0xffffff)               */
#define GPIO_INOUT_GPIO_O_CLR_RESERVE_Pos           (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INOUT_GPIO_O_CLR_RESERVE_Msk           (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */


/* ============================================================================================================================ */
/* ================                                         GPIO_INTR                                         ================= */
/* ============================================================================================================================ */

/* ========================================================  GPIO_IE  ========================================================= */
#define GPIO_INTR_GPIO_IE_GPIO_IE_Pos               (0UL)               /*!< GPIO_IE (Bit 0)                                    */
#define GPIO_INTR_GPIO_IE_GPIO_IE_Msk               (0xffffffUL)        /*!< GPIO_IE (Bitfield-Mask: 0xffffff)                  */
#define GPIO_INTR_GPIO_IE_RESERVE_Pos               (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IE_RESERVE_Msk               (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ========================================================  GPIO_IS  ========================================================= */
#define GPIO_INTR_GPIO_IS_GPIO_IS_Pos               (0UL)               /*!< GPIO_IS (Bit 0)                                    */
#define GPIO_INTR_GPIO_IS_GPIO_IS_Msk               (0xffffffUL)        /*!< GPIO_IS (Bitfield-Mask: 0xffffff)                  */
#define GPIO_INTR_GPIO_IS_RESERVE_Pos               (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IS_RESERVE_Msk               (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* =======================================================  GPIO_MIS  ========================================================= */
#define GPIO_INTR_GPIO_MIS_GPIO_MIS_Pos             (0UL)               /*!< GPIO_MIS (Bit 0)                                   */
#define GPIO_INTR_GPIO_MIS_GPIO_MIS_Msk             (0xffffffUL)        /*!< GPIO_MIS (Bitfield-Mask: 0xffffff)                 */
#define GPIO_INTR_GPIO_MIS_RESERVE_Pos              (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_MIS_RESERVE_Msk              (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ======================================================  GPIO_IT_HI  ======================================================== */
#define GPIO_INTR_GPIO_IT_HI_GPIO_IT_HI_Pos         (0UL)               /*!< GPIO_IT_HI (Bit 0)                                 */
#define GPIO_INTR_GPIO_IT_HI_GPIO_IT_HI_Msk         (0xffffffUL)        /*!< GPIO_IT_HI (Bitfield-Mask: 0xffffff)               */
#define GPIO_INTR_GPIO_IT_HI_RESERVE_Pos            (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IT_HI_RESERVE_Msk            (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* ======================================================  GPIO_IT_LO  ======================================================== */
#define GPIO_INTR_GPIO_IT_LO_GPIO_IT_LO_Pos         (0UL)               /*!< GPIO_IT_LO (Bit 0)                                 */
#define GPIO_INTR_GPIO_IT_LO_GPIO_IT_LO_Msk         (0xffffffUL)        /*!< GPIO_IT_LO (Bitfield-Mask: 0xffffff)               */
#define GPIO_INTR_GPIO_IT_LO_RESERVE_Pos            (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IT_LO_RESERVE_Msk            (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* =====================================================  GPIO_IT_PEDGE  ====================================================== */
#define GPIO_INTR_GPIO_IT_PEDGE_GPIO_IT_PEDGE_Pos   (0UL)               /*!< GPIO_IT_PEDGE (Bit 0)                              */
#define GPIO_INTR_GPIO_IT_PEDGE_GPIO_IT_PEDGE_Msk   (0xffffffUL)        /*!< GPIO_IT_PEDGE (Bitfield-Mask: 0xffffff)            */
#define GPIO_INTR_GPIO_IT_PEDGE_RESERVE_Pos         (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IT_PEDGE_RESERVE_Msk         (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */
/* =====================================================  GPIO_IT_NEDGE  ====================================================== */
#define GPIO_INTR_GPIO_IT_NEDGE_GPIO_IT_NEDGE_Pos   (0UL)               /*!< GPIO_IT_NEDGE (Bit 0)                              */
#define GPIO_INTR_GPIO_IT_NEDGE_GPIO_IT_NEDGE_Msk   (0xffffffUL)        /*!< GPIO_IT_NEDGE (Bitfield-Mask: 0xffffff)            */
#define GPIO_INTR_GPIO_IT_NEDGE_RESERVE_Pos         (24UL)              /*!< RESERVE (Bit 24)                                   */
#define GPIO_INTR_GPIO_IT_NEDGE_RESERVE_Msk         (0xff000000UL)      /*!< RESERVE (Bitfield-Mask: 0xff)                      */


/* ============================================================================================================================ */
/* ================                                         GPIO_ATF                                          ================= */
/* ============================================================================================================================ */

/* ======================================================  GPIO_CFG_0  ======================================================== */
#define GPIO_ATF_GPIO_CFG_0_GPIO3_CFG_Pos   (24UL)                      /*!< GPIO3_CFG (Bit 24)                                 */
#define GPIO_ATF_GPIO_CFG_0_GPIO3_CFG_Msk   (0xff000000UL)              /*!< GPIO3_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_0_GPIO2_CFG_Pos   (16UL)                      /*!< GPIO2_CFG (Bit 16)                                 */
#define GPIO_ATF_GPIO_CFG_0_GPIO2_CFG_Msk   (0xff0000UL)                /*!< GPIO2_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_0_GPIO1_CFG_Pos   (8UL)                       /*!< GPIO1_CFG (Bit 8)                                  */
#define GPIO_ATF_GPIO_CFG_0_GPIO1_CFG_Msk   (0xff00UL)                  /*!< GPIO1_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_0_GPIO0_CFG_Pos   (0UL)                       /*!< GPIO0_CFG (Bit 0)                                  */
#define GPIO_ATF_GPIO_CFG_0_GPIO0_CFG_Msk   (0xffUL)                    /*!< GPIO0_CFG (Bitfield-Mask: 0xff)                    */
/* ======================================================  GPIO_CFG_1  ======================================================== */
#define GPIO_ATF_GPIO_CFG_1_GPIO7_CFG_Pos   (24UL)                      /*!< GPIO7_CFG (Bit 24)                                 */
#define GPIO_ATF_GPIO_CFG_1_GPIO7_CFG_Msk   (0xff000000UL)              /*!< GPIO7_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_1_GPIO6_CFG_Pos   (16UL)                      /*!< GPIO6_CFG (Bit 16)                                 */
#define GPIO_ATF_GPIO_CFG_1_GPIO6_CFG_Msk   (0xff0000UL)                /*!< GPIO6_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_1_GPIO5_CFG_Pos   (8UL)                       /*!< GPIO5_CFG (Bit 8)                                  */
#define GPIO_ATF_GPIO_CFG_1_GPIO5_CFG_Msk   (0xff00UL)                  /*!< GPIO5_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_1_GPIO4_CFG_Pos   (0UL)                       /*!< GPIO4_CFG (Bit 0)                                  */
#define GPIO_ATF_GPIO_CFG_1_GPIO4_CFG_Msk   (0xffUL)                    /*!< GPIO4_CFG (Bitfield-Mask: 0xff)                    */
/* ======================================================  GPIO_CFG_2  ======================================================== */
#define GPIO_ATF_GPIO_CFG_2_GPIO11_CFG_Pos  (24UL)                      /*!< GPIO11_CFG (Bit 24)                                */
#define GPIO_ATF_GPIO_CFG_2_GPIO11_CFG_Msk  (0xff000000UL)              /*!< GPIO11_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_2_GPIO10_CFG_Pos  (16UL)                      /*!< GPIO10_CFG (Bit 16)                                */
#define GPIO_ATF_GPIO_CFG_2_GPIO10_CFG_Msk  (0xff0000UL)                /*!< GPIO10_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_2_GPIO9_CFG_Pos   (8UL)                       /*!< GPIO9_CFG (Bit 8)                                  */
#define GPIO_ATF_GPIO_CFG_2_GPIO9_CFG_Msk   (0xff00UL)                  /*!< GPIO9_CFG (Bitfield-Mask: 0xff)                    */
#define GPIO_ATF_GPIO_CFG_2_GPIO8_CFG_Pos   (0UL)                       /*!< GPIO8_CFG (Bit 0)                                  */
#define GPIO_ATF_GPIO_CFG_2_GPIO8_CFG_Msk   (0xffUL)                    /*!< GPIO8_CFG (Bitfield-Mask: 0xff)                    */
/* ======================================================  GPIO_CFG_3  ======================================================== */
#define GPIO_ATF_GPIO_CFG_3_GPIO15_CFG_Pos  (24UL)                      /*!< GPIO15_CFG (Bit 24)                                */
#define GPIO_ATF_GPIO_CFG_3_GPIO15_CFG_Msk  (0xff000000UL)              /*!< GPIO15_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_3_GPIO14_CFG_Pos  (16UL)                      /*!< GPIO14_CFG (Bit 16)                                */
#define GPIO_ATF_GPIO_CFG_3_GPIO14_CFG_Msk  (0xff0000UL)                /*!< GPIO14_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_3_GPIO13_CFG_Pos  (8UL)                       /*!< GPIO13_CFG (Bit 8)                                 */
#define GPIO_ATF_GPIO_CFG_3_GPIO13_CFG_Msk  (0xff00UL)                  /*!< GPIO13_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_3_GPIO12_CFG_Pos  (0UL)                       /*!< GPIO12_CFG (Bit 0)                                 */
#define GPIO_ATF_GPIO_CFG_3_GPIO12_CFG_Msk  (0xffUL)                    /*!< GPIO12_CFG (Bitfield-Mask: 0xff)                   */
/* ======================================================  GPIO_CFG_4  ======================================================== */
#define GPIO_ATF_GPIO_CFG_4_GPIO19_CFG_Pos  (24UL)                      /*!< GPIO19_CFG (Bit 24)                                */
#define GPIO_ATF_GPIO_CFG_4_GPIO19_CFG_Msk  (0xff000000UL)              /*!< GPIO19_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_4_GPIO18_CFG_Pos  (16UL)                      /*!< GPIO18_CFG (Bit 16)                                */
#define GPIO_ATF_GPIO_CFG_4_GPIO18_CFG_Msk  (0xff0000UL)                /*!< GPIO18_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_4_GPIO17_CFG_Pos  (8UL)                       /*!< GPIO17_CFG (Bit 8)                                 */
#define GPIO_ATF_GPIO_CFG_4_GPIO17_CFG_Msk  (0xff00UL)                  /*!< GPIO17_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_4_GPIO16_CFG_Pos  (0UL)                       /*!< GPIO16_CFG (Bit 0)                                 */
#define GPIO_ATF_GPIO_CFG_4_GPIO16_CFG_Msk  (0xffUL)                    /*!< GPIO16_CFG (Bitfield-Mask: 0xff)                   */
/* ======================================================  GPIO_CFG_5  ======================================================== */
#define GPIO_ATF_GPIO_CFG_5_GPIO23_CFG_Pos  (24UL)                      /*!< GPIO23_CFG (Bit 24)                                */
#define GPIO_ATF_GPIO_CFG_5_GPIO23_CFG_Msk  (0xff000000UL)              /*!< GPIO23_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_5_GPIO22_CFG_Pos  (16UL)                      /*!< GPIO22_CFG (Bit 16)                                */
#define GPIO_ATF_GPIO_CFG_5_GPIO22_CFG_Msk  (0xff0000UL)                /*!< GPIO22_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_5_GPIO21_CFG_Pos  (8UL)                       /*!< GPIO21_CFG (Bit 8)                                 */
#define GPIO_ATF_GPIO_CFG_5_GPIO21_CFG_Msk  (0xff00UL)                  /*!< GPIO21_CFG (Bitfield-Mask: 0xff)                   */
#define GPIO_ATF_GPIO_CFG_5_GPIO20_CFG_Pos  (0UL)                       /*!< GPIO20_CFG (Bit 0)                                 */
#define GPIO_ATF_GPIO_CFG_5_GPIO20_CFG_Msk  (0xffUL)                    /*!< GPIO20_CFG (Bitfield-Mask: 0xff)                   */

/* ============================================================================================================================ */
/* ================                                         ADC                                               ================= */
/* ============================================================================================================================ */

/* =======================================================  ADC_EN  =========================================================== */
#define ADC_EN_EN_Pos               (1UL)                           /*!< ADC_EN (Bit 1)                                         */
#define ADC_EN_EN_Msk               (0x2UL)                         /*!< ADC_EN (Bitfield-Mask: 0x01)                           */
#define ADC_EN_PGA_EN_Pos           (0UL)                           /*!< ADC_PGA_EN (Bit 0)                                     */
#define ADC_EN_PGA_EN_Msk           (0x1UL)                         /*!< ADC_PGA_EN (Bitfield-Mask: 0x01)                       */
/* ======================================================  ADC_CTRL  ========================================================== */
#define ADC_CTRL0_ATT_SEL_Pos       (13UL)                          /*!< ADC_ATT_SEL (Bit 13)                                   */
#define ADC_CTRL0_ATT_SEL_Msk       (0x6000UL)                      /*!< ADC_ATT_SEL (Bitfield-Mask: 0x03)                      */
#define ADC_CTRL0_DIFF_EN_Pos       (12UL)                          /*!< ADC_DIFF_EN (Bit 12)                                   */
#define ADC_CTRL0_DIFF_EN_Msk       (0x1000UL)                      /*!< ADC_DIFF_EN (Bitfield-Mask: 0x01)                      */
#define ADC_CTRL0_PGA_GC_Pos        (8UL)                           /*!< ADC_PGA_GC (Bit 8)                                     */
#define ADC_CTRL0_PGA_GC_Msk        (0xf00UL)                       /*!< ADC_PGA_GC (Bitfield-Mask: 0x0f)                       */
#define ADC_CTRL0_VREF_Pos          (4UL)                           /*!< ADC_VIN_SEL (Bit 4)                                    */
#define ADC_CTRL0_VREF_Msk          (0xf0UL)                        /*!< ADC_VIN_SEL (Bitfield-Mask: 0x0f)                      */
#define ADC_CTRL0_VIN_SEL_Pos       (0UL)                           /*!< ADC_VIP_SEL (Bit 0)                                    */
#define ADC_CTRL0_VIN_SEL_Msk       (0xfUL)                         /*!< ADC_VIP_SEL (Bitfield-Mask: 0x0f)                      */
/* =======================================================  ADC_CFG0  ========================================================= */
#define ADC_CFG0_VCM_CM1_Pos        (9UL)                           /*!< ADC_PGA_CM1 (Bit 9)                                    */
#define ADC_CFG0_VCM_CM1_Msk        (0x600UL)                       /*!< ADC_PGA_CM1 (Bitfield-Mask: 0x03)                      */
#define ADC_CFG0_VCM_CM3_Pos        (7UL)                           /*!< ADC_PGA_CM3 (Bit 7)                                    */
#define ADC_CFG0_VCM_CM3_Msk        (0x180UL)                       /*!< ADC_PGA_CM3 (Bitfield-Mask: 0x03)                      */
#define ADC_CFG0_VCM_RS_Pos         (3UL)                           /*!< ADC_RS (Bit 3)                                         */
#define ADC_CFG0_VCM_RS_Msk         (0x78UL)                        /*!< ADC_RS (Bitfield-Mask: 0x0f)                           */
#define ADC_CFG0_VCM_SEL_Pos        (0UL)                           /*!< ADC_VCM_SEL (Bit 0)                                    */
#define ADC_CFG0_VCM_SEL_Msk        (0x7UL)                         /*!< ADC_VCM_SEL (Bitfield-Mask: 0x07)                      */
/* =====================================================  ADC_CFG1  =========================================================== */
#define ADC_CFG1_DMA_EN_Pos         (0UL)                           /*!< ADC_DMA_EN (Bit 0)                                     */
#define ADC_CFG1_DMA_EN_Msk         (0x1UL)                         /*!< ADC_DMA_EN (Bitfield-Mask: 0x01)                       */
#define ADC_CFG1_SAMP_EN_Pos        (1UL)                           /*!< ADC_SAMP_EN (Bit 1)                                    */
#define ADC_CFG1_SAMP_EN_Msk        (0x2UL)                         /*!< ADC_SAMP_EN (Bitfield-Mask: 0x01)                      */
#define ADC_CFG1_CONT_MODE_Pos      (2UL)                           /*!< ADC_CONT_MODE (Bit 2)                                  */
#define ADC_CFG1_CONT_MODE_Msk      (0x4UL)                         /*!< ADC_CONT_MODE (Bitfield-Mask: 0x01)                    */
#define ADC_CFG1_TIMER_MODE_Pos     (3UL)                           /*!< ADC_TIMER_MODE (Bit 3)                                 */
#define ADC_CFG1_TIMER_MODE_Msk     (0x8UL)                         /*!< ADC_TIMER_MODE (Bitfield-Mask: 0x01)                   */
#define ADC_CFG1_TIMER_SEL_Pos      (4UL)                           /*!< ADC_TIMER_SEL (Bit 4)                                  */
#define ADC_CFG1_TIMER_SEL_Msk      (0x70UL)                        /*!< ADC_TIMER_SEL (Bitfield-Mask: 0x07)                    */
#define ADC_CFG1_AVG_WIN_Pos        (12UL)                          /*!< ADC_AVG_WIN (Bit 12)                                   */
#define ADC_CFG1_AVG_WIN_Msk        (0xf000UL)                      /*!< ADC_AVG_WIN (Bitfield-Mask: 0x0f)                      */
#define ADC_CFG1_WP_Pos             (16UL)                          /*!< ADC_WP (Bit 16)                                        */
#define ADC_CFG1_WP_Msk             (0x7ff0000UL)                   /*!< ADC_WP (Bitfield-Mask: 0x7ff)                          */
#define ADC_CFG1_TRIG_Pos           (31UL)                          /*!< ADC_TRIG (Bit 31)                                      */
#define ADC_CFG1_TRIG_Msk           (0x80000000UL)                  /*!< ADC_TRIG (Bitfield-Mask: 0x01)                         */
/* =======================================================  ADC_CFG2  ========================================================= */
#define ADC_CFG2_STORE_MODE_Pos     (0UL)                           /*!< ADC_STORE_MODE (Bit 0)                                 */
#define ADC_CFG2_STORE_MODE_Msk     (0x1UL)                         /*!< ADC_STORE_MODE (Bitfield-Mask: 0x01)                   */
#define ADC_CFG2_FORMAT_Pos         (1UL)                           /*!< ADC_FORMAT (Bit 1)                                     */
#define ADC_CFG2_FORMAT_Msk         (0x2UL)                         /*!< ADC_FORMAT (Bitfield-Mask: 0x01)                       */
#define ADC_CFG2_SIGNEXT_Pos        (2UL)                           /*!< ADC_SIGNEXT (Bit 2)                                    */
#define ADC_CFG2_SIGNEXT_Msk        (0x4UL)                         /*!< ADC_SIGNEXT (Bitfield-Mask: 0x01)                      */
#define ADC_CFG2_ADDR_Pos           (4UL)                           /*!< ADC_CFG2_ADDR (Bit 4)                                  */
#define ADC_CFG2_ADDR_Msk           (0x30UL)                        /*!< ADC_CFG2_ADDR (Bitfield-Mask: 0x03)                    */
#define ADC_CFG2_SIZE_Pos           (6UL)                           /*!< ADC_CFG2_SIZE (Bit 6)                                  */
#define ADC_CFG2_SIZE_Msk           (0xc0UL)                        /*!< ADC_CFG2_SIZE (Bitfield-Mask: 0x03)                    */
#define ADC_CFG2_INT_INTERVAL_Pos   (8UL)                           /*!< ADC_INT_INTERVAL (Bit 8)                               */
#define ADC_CFG2_INT_INTERVAL_Msk   (0xff00UL)                      /*!< ADC_INT_INTERVAL (Bitfield-Mask: 0xff)                 */
/* ====================================================  ADC_CTRL1  =========================================================== */
#define ADC_CTRL1_IE_Pos            (16UL)                          /*!< ADC_IE (Bit 16)                                        */
#define ADC_CTRL1_IE_Msk            (0x30000UL)                     /*!< ADC_IE (Bitfield-Mask: 0x03)                           */
#define ADC_CTRL1_MIS_Pos           (8UL)                           /*!< ADC_MIS (Bit 8)                                        */
#define ADC_CTRL1_MIS_Msk           (0x300UL)                       /*!< ADC_MIS (Bitfield-Mask: 0x03)                          */
#define ADC_CTRL1_IS_Pos            (0UL)                           /*!< ADC_IS (Bit 0)                                         */
#define ADC_CTRL1_IS_Msk            (0x3UL)                         /*!< ADC_IS (Bitfield-Mask: 0x03)                           */
/* ===================================================  ADC_DATA  ============================================================= */
#define ADC_DATA_Pos                (0UL)                           /*!< ADC_SAMP (Bit 0)                                       */
#define ADC_DATA_Msk                (0xffffffffUL)                  /*!< ADC_SAMP (Bitfield-Mask: 0xffffffff)                   */
/* ====================================================  ADC_CLK  ============================================================= */
#define ADC_CLK_CLK_PRE_Pos         (16UL)                          /*!< ADC_CLK_PRE (Bit 16)                                   */
#define ADC_CLK_CLK_PRE_Msk         (0xf0000UL)                     /*!< ADC_CLK_PRE (Bitfield-Mask: 0x0f)                      */
#define ADC_CLK_CLK_DIV_Pos         (8UL)                           /*!< ADC_CLK_DIV (Bit 8)                                    */
#define ADC_CLK_CLK_DIV_Msk         (0xff00UL)                      /*!< ADC_CLK_DIV (Bitfield-Mask: 0xff)                      */
#define ADC_CLK_CLK_OUT_POL_Pos     (5UL)                           /*!< ADC_CLK_OUT_POL (Bit 5)                                */
#define ADC_CLK_CLK_OUT_POL_Msk     (0x20UL)                        /*!< ADC_CLK_OUT_POL (Bitfield-Mask: 0x01)                  */
#define ADC_CLK_CLK_OUT_INV_Pos     (4UL)                           /*!< ADC_CLK_OUT_INV (Bit 4)                                */
#define ADC_CLK_CLK_OUT_INV_Msk     (0x10UL)                        /*!< ADC_CLK_OUT_INV (Bitfield-Mask: 0x01)                  */
#define ADC_CLK_CLK_SAMP_INV_Pos    (3UL)                           /*!< ADC_CLK_SAMP_INV (Bit 3)                               */
#define ADC_CLK_CLK_SAMP_INV_Msk    (0x8UL)                         /*!< ADC_CLK_SAMP_INV (Bitfield-Mask: 0x01)                 */
#define ADC_CLK_CLK_EN_Pos          (2UL)                           /*!< ADC_CLK_EN (Bit 2)                                     */
#define ADC_CLK_CLK_EN_Msk          (0x4UL)                         /*!< ADC_CLK_EN (Bitfield-Mask: 0x01)                       */
#define ADC_CLK_CLK_AUTOCG_Pos      (1UL)                           /*!< ADC_CLK_AUTOCG (Bit 1)                                 */
#define ADC_CLK_CLK_AUTOCG_Msk      (0x2UL)                         /*!< ADC_CLK_AUTOCG (Bitfield-Mask: 0x01)                   */
#define ADC_CLK_CLK_SEL_Pos         (0UL)                           /*!< ADC_CLK_SEL (Bit 0)                                    */
#define ADC_CLK_CLK_SEL_Msk         (0x1UL)                         /*!< ADC_CLK_SEL (Bitfield-Mask: 0x01)                      */


/* ============================================================================================================================ */
/* ================                                         AON_CTRL                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  AON_CTRL0  ======================================================== */
#define AON_CTRL_AON_CTRL0_RET_OPEN_Pos                     (4UL)           /*!< RET_OPEN (Bit 4)                               */
#define AON_CTRL_AON_CTRL0_RET_OPEN_Msk                     (0xf0UL)        /*!< RET_OPEN (Bitfield-Mask: 0x0f)                 */
#define AON_CTRL_AON_CTRL0_ISO_EN_Pos                       (3UL)           /*!< ISO_EN (Bit 3)                                 */
#define AON_CTRL_AON_CTRL0_ISO_EN_Msk                       (0x8UL)         /*!< ISO_EN (Bitfield-Mask: 0x01)                   */
#define AON_CTRL_AON_CTRL0_RET_EN_Pos                       (2UL)           /*!< RET_EN (Bit 2)                                 */
#define AON_CTRL_AON_CTRL0_RET_EN_Msk                       (0x4UL)         /*!< RET_EN (Bitfield-Mask: 0x01)                   */
#define AON_CTRL_AON_CTRL0_RET_MODE_Pos                     (1UL)           /*!< RET_MODE (Bit 1)                               */
#define AON_CTRL_AON_CTRL0_RET_MODE_Msk                     (0x2UL)         /*!< RET_MODE (Bitfield-Mask: 0x01)                 */
#define AON_CTRL_AON_CTRL0_HOLD_MODE_Pos                    (0UL)           /*!< HOLD_MODE (Bit 0)                              */
#define AON_CTRL_AON_CTRL0_HOLD_MODE_Msk                    (0x1UL)         /*!< HOLD_MODE (Bitfield-Mask: 0x01)                */
/* ======================================================  SLEEP_TIME  ======================================================== */
#define AON_CTRL_SLEEP_TIME_SLEEP_TIME_Pos                  (0UL)           /*!< SLEEP_TIME (Bit 0)                             */
#define AON_CTRL_SLEEP_TIME_SLEEP_TIME_Msk                  (0xffffffffUL)  /*!< SLEEP_TIME (Bitfield-Mask: 0xffffffff)         */
/* =====================================================  WAKEUP_CTRL0  ======================================================= */
#define AON_CTRL_WAKEUP_CTRL0_GPIO_WAKEUP_EN_Pos            (0UL)           /*!< GPIO_WAKEUP_EN (Bit 0)                         */
#define AON_CTRL_WAKEUP_CTRL0_GPIO_WAKEUP_EN_Msk            (0xffffffUL)    /*!< GPIO_WAKEUP_EN (Bitfield-Mask: 0xffffff)       */
#define AON_CTRL_WAKEUP_CTRL0_RESERVE_Pos                   (24UL)          /*!< RESERVE (Bit 24)                               */
#define AON_CTRL_WAKEUP_CTRL0_RESERVE_Msk                   (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)                  */
/* =====================================================  WAKEUP_CTRL1  ======================================================= */
#define AON_CTRL_WAKEUP_CTRL1_GPION_WAKEUP_EN_Pos           (0UL)           /*!< GPION_WAKEUP_EN (Bit 0)                        */
#define AON_CTRL_WAKEUP_CTRL1_GPION_WAKEUP_EN_Msk           (0xffffffUL)    /*!< GPION_WAKEUP_EN (Bitfield-Mask: 0xffffff)      */
#define AON_CTRL_WAKEUP_CTRL1_RESERVE_Pos                   (24UL)          /*!< RESERVE (Bit 24)                               */
#define AON_CTRL_WAKEUP_CTRL1_RESERVE_Msk                   (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)                  */
/* =====================================================  WAKEUP_CLEAR  ======================================================= */
#define AON_CTRL_WAKEUP_CLEAR_WAKEUP_AUTOCLEAR_Pos          (24UL)          /*!< WAKEUP_AUTOCLEAR (Bit 24)                      */
#define AON_CTRL_WAKEUP_CLEAR_WAKEUP_AUTOCLEAR_Msk          (0x1000000UL)   /*!< WAKEUP_AUTOCLEAR (Bitfield-Mask: 0x01)         */
#define AON_CTRL_WAKEUP_CLEAR_WAKEUP_CLEAR_Pos              (0UL)           /*!< WAKEUP_CLEAR (Bit 0)                           */
#define AON_CTRL_WAKEUP_CLEAR_WAKEUP_CLEAR_Msk              (0xffffffUL)    /*!< WAKEUP_CLEAR (Bitfield-Mask: 0xffffff)         */
/* =====================================================  WAKEUP_RECORD  ====================================================== */
#define AON_CTRL_WAKEUP_RECORD_WAKEUP_RECORD_Pos            (0UL)           /*!< WAKEUP_RECORD (Bit 0)                          */
#define AON_CTRL_WAKEUP_RECORD_WAKEUP_RECORD_Msk            (0xffffffUL)    /*!< WAKEUP_RECORD (Bitfield-Mask: 0xffffff)        */
#define AON_CTRL_WAKEUP_RECORD_RESERVE_Pos                  (24UL)          /*!< RESERVE (Bit 24)                               */
#define AON_CTRL_WAKEUP_RECORD_RESERVE_Msk                  (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)                  */
/* =======================================================  QSPI_CTRL  ======================================================== */
#define AON_CTRL_QSPI_CTRL_REG_ADDR_MODE_Pos                (16UL)          /*!< REG_ADDR_MODE (Bit 16)                         */
#define AON_CTRL_QSPI_CTRL_REG_ADDR_MODE_Msk                (0x10000UL)     /*!< REG_ADDR_MODE (Bitfield-Mask: 0x01)            */
#define AON_CTRL_QSPI_CTRL_REG_ADDR_DUMMY_Pos               (8UL)           /*!< REG_ADDR_DUMMY (Bit 8)                         */
#define AON_CTRL_QSPI_CTRL_REG_ADDR_DUMMY_Msk               (0x3f00UL)      /*!< REG_ADDR_DUMMY (Bitfield-Mask: 0x3f)           */
#define AON_CTRL_QSPI_CTRL_REG_CMD_DUMMY_Pos                (0UL)           /*!< REG_CMD_DUMMY (Bit 0)                          */
#define AON_CTRL_QSPI_CTRL_REG_CMD_DUMMY_Msk                (0x1fUL)        /*!< REG_CMD_DUMMY (Bitfield-Mask: 0x1f)            */
#define AON_CTRL_QSPI_CTRL_RESERVE_Pos                      (24UL)          /*!< RESERVE (Bit 24)                               */
#define AON_CTRL_QSPI_CTRL_RESERVE_Msk                      (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)                  */
/* =====================================================  QSPI_CMD_CFG  ======================================================= */
#define AON_CTRL_QSPI_CMD_CFG_REG_CMD_CODE_RD_Pos           (8UL)           /*!< REG_CMD_CODE_RD (Bit 8)                        */
#define AON_CTRL_QSPI_CMD_CFG_REG_CMD_CODE_RD_Msk           (0xff00UL)      /*!< REG_CMD_CODE_RD (Bitfield-Mask: 0xff)          */
#define AON_CTRL_QSPI_CMD_CFG_REG_CMD_TYPE_RD_Pos           (0UL)           /*!< REG_CMD_TYPE_RD (Bit 0)                        */
#define AON_CTRL_QSPI_CMD_CFG_REG_CMD_TYPE_RD_Msk           (0xfUL)         /*!< REG_CMD_TYPE_RD (Bitfield-Mask: 0x0f)          */
/* =====================================================  SET_SCAN_MODE  ====================================================== */
#define AON_CTRL_SET_SCAN_MODE_SET_SCAN_MODE_Pos            (0UL)           /*!< SET_SCAN_MODE (Bit 0)                          */
#define AON_CTRL_SET_SCAN_MODE_SET_SCAN_MODE_Msk            (0x1UL)         /*!< SET_SCAN_MODE (Bitfield-Mask: 0x01)            */
/* ========================================================  GOSLEEP  ========================================================= */
#define AON_CTRL_GOSLEEP_GOSLEEP_Pos                        (0UL)           /*!< GOSLEEP (Bit 0)                                */
#define AON_CTRL_GOSLEEP_GOSLEEP_Msk                        (0x1UL)         /*!< GOSLEEP (Bitfield-Mask: 0x01)                  */
/* =======================================================  GPIO_HOLD  ======================================================== */
#define AON_CTRL_GPIO_HOLD_GPIO_HOLD_Pos                    (0UL)           /*!< GPIO_HOLD (Bit 0)                              */
#define AON_CTRL_GPIO_HOLD_GPIO_HOLD_Msk                    (0x1UL)         /*!< GPIO_HOLD (Bitfield-Mask: 0x01)                */
/* =======================================================  RTC_CTRL  ========================================================= */
#define AON_CTRL_RTC_CTRL_RTC_SUB_Pos                       (3UL)           /*!< RTC_SUB (Bit 3)                                */
#define AON_CTRL_RTC_CTRL_RTC_SUB_Msk                       (0x8UL)         /*!< RTC_SUB (Bitfield-Mask: 0x01)                  */
#define AON_CTRL_RTC_CTRL_RTC_ADD_Pos                       (2UL)           /*!< RTC_ADD (Bit 2)                                */
#define AON_CTRL_RTC_CTRL_RTC_ADD_Msk                       (0x4UL)         /*!< RTC_ADD (Bitfield-Mask: 0x01)                  */
#define AON_CTRL_RTC_CTRL_RTC_LD_Pos                        (1UL)           /*!< RTC_LD (Bit 1)                                 */
#define AON_CTRL_RTC_CTRL_RTC_LD_Msk                        (0x2UL)         /*!< RTC_LD (Bitfield-Mask: 0x01)                   */
#define AON_CTRL_RTC_CTRL_RTC_EN_Pos                        (0UL)           /*!< RTC_EN (Bit 0)                                 */
#define AON_CTRL_RTC_CTRL_RTC_EN_Msk                        (0x1UL)         /*!< RTC_EN (Bitfield-Mask: 0x01)                   */
/* ========================================================  RTC_VAL  ========================================================= */
#define AON_CTRL_RTC_VAL_RTC_VAL_Pos                        (0UL)           /*!< RTC_VAL (Bit 0)                                */
#define AON_CTRL_RTC_VAL_RTC_VAL_Msk                        (0xffffffffUL)  /*!< RTC_VAL (Bitfield-Mask: 0xffffffff)            */
/* ======================================================  CPU_RST_RCD  ======================================================= */
#define AON_CTRL_CPU_RST_RCD_CPU_RST_RCD_Pos                (0UL)           /*!< CPU_RST_RCD (Bit 0)                            */
#define AON_CTRL_CPU_RST_RCD_CPU_RST_RCD_Msk                (0x3ffUL)       /*!< CPU_RST_RCD (Bitfield-Mask: 0x3ff)             */
/* ======================================================  CPU_RST_CLR  ======================================================= */
#define AON_CTRL_CPU_RST_CLR_CPU_RST_CLR_Pos                (0UL)           /*!< CPU_RST_CLR (Bit 0)                            */
#define AON_CTRL_CPU_RST_CLR_CPU_RST_CLR_Msk                (0x3ffUL)       /*!< CPU_RST_CLR (Bitfield-Mask: 0x3ff)             */
/* ====================================================  RST_IGNORE_CTRL  ===================================================== */
#define AON_CTRL_RST_IGNORE_CTRL_RST_IGNORE_CTRL_Pos        (0UL)           /*!< RST_IGNORE_CTRL (Bit 0)                        */
#define AON_CTRL_RST_IGNORE_CTRL_RST_IGNORE_CTRL_Msk        (0x3fUL)        /*!< RST_IGNORE_CTRL (Bitfield-Mask: 0x3f)          */
/* ======================================================  RCO24M_CFG  ======================================================== */
#define AON_CTRL_RCO24M_CFG_AON_RCO24M_CC_XO_SU_Pos         (16UL)          /*!< AON_RCO24M_CC_XO_SU (Bit 16)                   */
#define AON_CTRL_RCO24M_CFG_AON_RCO24M_CC_XO_SU_Msk         (0xff0000UL)    /*!< AON_RCO24M_CC_XO_SU (Bitfield-Mask: 0xff)      */
#define AON_CTRL_RCO24M_CFG_AON_RCO24M_CC_Pos               (8UL)           /*!< AON_RCO24M_CC (Bit 8)                          */
#define AON_CTRL_RCO24M_CFG_AON_RCO24M_CC_Msk               (0xff00UL)      /*!< AON_RCO24M_CC (Bitfield-Mask: 0xff)            */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_CMP_HP_Pos        (7UL)           /*!< AON_RG_RCO24M_CMP_HP (Bit 7)                   */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_CMP_HP_Msk        (0x80UL)        /*!< AON_RG_RCO24M_CMP_HP (Bitfield-Mask: 0x01)     */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_FREQ_SEL_Pos      (4UL)           /*!< AON_RG_RCO24M_FREQ_SEL (Bit 4)                 */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_FREQ_SEL_Msk      (0x70UL)        /*!< AON_RG_RCO24M_FREQ_SEL (Bitfield-Mask: 0x07)   */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_TCC_Pos           (0UL)           /*!< AON_RG_RCO24M_TCC (Bit 0)                      */
#define AON_CTRL_RCO24M_CFG_AON_RG_RCO24M_TCC_Msk           (0xfUL)         /*!< AON_RG_RCO24M_TCC (Bitfield-Mask: 0x0f)        */
#define AON_CTRL_RCO24M_CFG_RESERVE_Pos                     (24UL)          /*!< RESERVE (Bit 24)                               */
#define AON_CTRL_RCO24M_CFG_RESERVE_Msk                     (0xff000000UL)  /*!< RESERVE (Bitfield-Mask: 0xff)                  */
/* ======================================================  RCO32K_CFG  ======================================================== */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_CC_Pos            (7UL)           /*!< AON_RG_RCO32K_CC (Bit 7)                       */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_CC_Msk            (0x7f80UL)      /*!< AON_RG_RCO32K_CC (Bitfield-Mask: 0xff)         */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_CMP_HP_Pos        (6UL)           /*!< AON_RG_RCO32K_CMP_HP (Bit 6)                   */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_CMP_HP_Msk        (0x40UL)        /*!< AON_RG_RCO32K_CMP_HP (Bitfield-Mask: 0x01)     */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_IC_Pos            (4UL)           /*!< AON_RG_RCO32K_IC (Bit 4)                       */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_IC_Msk            (0x30UL)        /*!< AON_RG_RCO32K_IC (Bitfield-Mask: 0x03)         */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_TCC_Pos           (0UL)           /*!< AON_RG_RCO32K_TCC (Bit 0)                      */
#define AON_CTRL_RCO32K_CFG_AON_RG_RCO32K_TCC_Msk           (0xfUL)         /*!< AON_RG_RCO32K_TCC (Bitfield-Mask: 0x0f)        */
/* ====================================================  XO_CFG_24_sub_0  ===================================================== */
#define AON_CTRL_XO_CFG_24_sub_0_XO_CFG_24_sub_field_0_Pos  (0UL)    /*!< XO_CFG_24_sub_field_0 (Bit 0)                         */
#define AON_CTRL_XO_CFG_24_sub_0_XO_CFG_24_sub_field_0_Msk  (0xffUL) /*!< XO_CFG_24_sub_field_0 (Bitfield-Mask: 0xff)           */
/* ====================================================  XO_CFG_24_sub_1  ===================================================== */
#define AON_CTRL_XO_CFG_24_sub_1_XO_CFG_24_sub_field_1_Pos  (0UL)    /*!< XO_CFG_24_sub_field_1 (Bit 0)                         */
#define AON_CTRL_XO_CFG_24_sub_1_XO_CFG_24_sub_field_1_Msk  (0xffUL) /*!< XO_CFG_24_sub_field_1 (Bitfield-Mask: 0xff)           */
/* ====================================================  XO_CFG_24_sub_2  ===================================================== */
#define AON_CTRL_XO_CFG_24_sub_2_XO_CFG_24_sub_field_2_Pos  (0UL)    /*!< XO_CFG_24_sub_field_2 (Bit 0)                         */
#define AON_CTRL_XO_CFG_24_sub_2_XO_CFG_24_sub_field_2_Msk  (0xffUL) /*!< XO_CFG_24_sub_field_2 (Bitfield-Mask: 0xff)           */


/* ============================================================================================================================ */
/* ================                                           UART                                            ================= */
/* ============================================================================================================================ */

/* ==========================================================  RBR  =========================================================== */
#define UART_RBR_RBR_Pos                  (0UL)                     /*!< RBR (Bit 0)                                            */
#define UART_RBR_RBR_Msk                  (0x1ffUL)                 /*!< RBR (Bitfield-Mask: 0x1ff)                             */
/* ==========================================================  THR  =========================================================== */
#define UART_THR_THR_Pos                  (0UL)                     /*!< THR (Bit 0)                                            */
#define UART_THR_THR_Msk                  (0x1ffUL)                 /*!< THR (Bitfield-Mask: 0x1ff)                             */
/* ==========================================================  DLL  =========================================================== */
#define UART_DLL_DLL_Pos                  (0UL)                     /*!< DLL (Bit 0)                                            */
#define UART_DLL_DLL_Msk                  (0xffUL)                  /*!< DLL (Bitfield-Mask: 0xff)                              */
/* ==========================================================  DLH  =========================================================== */
#define UART_DLH_DLH_Pos                  (0UL)                     /*!< DLH (Bit 0)                                            */
#define UART_DLH_DLH_Msk                  (0xffUL)                  /*!< DLH (Bitfield-Mask: 0xff)                              */
/* ==========================================================  IER  =========================================================== */
#define UART_IER_PTME_Pos                 (7UL)                     /*!< PTME (Bit 7)                                           */
#define UART_IER_PTME_Msk                 (0x80UL)                  /*!< PTME (Bitfield-Mask: 0x01)                             */
#define UART_IER_ELCOLR_Pos               (4UL)                     /*!< ELCOLR (Bit 4)                                         */
#define UART_IER_ELCOLR_Msk               (0x10UL)                  /*!< ELCOLR (Bitfield-Mask: 0x01)                           */
#define UART_IER_EDSSI_Pos                (3UL)                     /*!< EDSSI (Bit 3)                                          */
#define UART_IER_EDSSI_Msk                (0x8UL)                   /*!< EDSSI (Bitfield-Mask: 0x01)                            */
#define UART_IER_ELSI_Pos                 (2UL)                     /*!< ELSI (Bit 2)                                           */
#define UART_IER_ELSI_Msk                 (0x4UL)                   /*!< ELSI (Bitfield-Mask: 0x01)                             */
#define UART_IER_ETBEI_Pos                (1UL)                     /*!< ETBEI (Bit 1)                                          */
#define UART_IER_ETBEI_Msk                (0x2UL)                   /*!< ETBEI (Bitfield-Mask: 0x01)                            */
#define UART_IER_ERBFI_Pos                (0UL)                     /*!< ERBFI (Bit 0)                                          */
#define UART_IER_ERBFI_Msk                (0x1UL)                   /*!< ERBFI (Bitfield-Mask: 0x01)                            */
/* ==========================================================  IIR  =========================================================== */
#define UART_IIR_FIFOSE_Pos               (6UL)                     /*!< FIFOSE (Bit 6)                                         */
#define UART_IIR_FIFOSE_Msk               (0xc0UL)                  /*!< FIFOSE (Bitfield-Mask: 0x03)                           */
#define UART_IIR_IID_Pos                  (0UL)                     /*!< IID (Bit 0)                                            */
#define UART_IIR_IID_Msk                  (0xfUL)                   /*!< IID (Bitfield-Mask: 0x0f)                              */
/* ==========================================================  FCR  =========================================================== */
#define UART_FCR_RT_Pos                   (6UL)                     /*!< RT (Bit 6)                                             */
#define UART_FCR_RT_Msk                   (0xc0UL)                  /*!< RT (Bitfield-Mask: 0x03)                               */
#define UART_FCR_TET_Pos                  (4UL)                     /*!< TET (Bit 4)                                            */
#define UART_FCR_TET_Msk                  (0x30UL)                  /*!< TET (Bitfield-Mask: 0x03)                              */
#define UART_FCR_DMAM_Pos                 (3UL)                     /*!< DMAM (Bit 3)                                           */
#define UART_FCR_DMAM_Msk                 (0x8UL)                   /*!< DMAM (Bitfield-Mask: 0x01)                             */
#define UART_FCR_XFIFOR_Pos               (2UL)                     /*!< XFIFOR (Bit 2)                                         */
#define UART_FCR_XFIFOR_Msk               (0x4UL)                   /*!< XFIFOR (Bitfield-Mask: 0x01)                           */
#define UART_FCR_RFIFOR_Pos               (1UL)                     /*!< RFIFOR (Bit 1)                                         */
#define UART_FCR_RFIFOR_Msk               (0x2UL)                   /*!< RFIFOR (Bitfield-Mask: 0x01)                           */
#define UART_FCR_FIFOE_Pos                (0UL)                     /*!< FIFOE (Bit 0)                                          */
#define UART_FCR_FIFOE_Msk                (0x1UL)                   /*!< FIFOE (Bitfield-Mask: 0x01)                            */
/* ==========================================================  LCR  =========================================================== */
#define UART_LCR_DLAB_Pos                 (7UL)                     /*!< DLAB (Bit 7)                                           */
#define UART_LCR_DLAB_Msk                 (0x80UL)                  /*!< DLAB (Bitfield-Mask: 0x01)                             */
#define UART_LCR_BC_Pos                   (6UL)                     /*!< BC (Bit 6)                                             */
#define UART_LCR_BC_Msk                   (0x40UL)                  /*!< BC (Bitfield-Mask: 0x01)                               */
#define UART_LCR_SP_Pos                   (5UL)                     /*!< SP (Bit 5)                                             */
#define UART_LCR_SP_Msk                   (0x20UL)                  /*!< SP (Bitfield-Mask: 0x01)                               */
#define UART_LCR_PARITY_Pos               (3UL)                     /*!< PEN (Bit 3)                                            */
#define UART_LCR_PARITY_Msk               (0x18UL)                  /*!< PEN (Bitfield-Mask: 0x01)                              */
#define UART_LCR_STOP_Pos                 (2UL)                     /*!< STOP (Bit 2)                                           */
#define UART_LCR_STOP_Msk                 (0x4UL)                   /*!< STOP (Bitfield-Mask: 0x01)                             */
#define UART_LCR_DLS_Pos                  (0UL)                     /*!< DLS (Bit 0)                                            */
#define UART_LCR_DLS_Msk                  (0x3UL)                   /*!< DLS (Bitfield-Mask: 0x03)                              */
/* ==========================================================  MCR  =========================================================== */
#define UART_MCR_AFCE_Pos                 (5UL)                     /*!< AFCE (Bit 5)                                           */
#define UART_MCR_AFCE_Msk                 (0x20UL)                  /*!< AFCE (Bitfield-Mask: 0x01)                             */
#define UART_MCR_LOOPBACK_Pos             (4UL)                     /*!< LOOPBACK (Bit 4)                                       */
#define UART_MCR_LOOPBACK_Msk             (0x10UL)                  /*!< LOOPBACK (Bitfield-Mask: 0x01)                         */
#define UART_MCR_OUT2_Pos                 (3UL)                     /*!< OUT2 (Bit 3)                                           */
#define UART_MCR_OUT2_Msk                 (0x8UL)                   /*!< OUT2 (Bitfield-Mask: 0x01)                             */
#define UART_MCR_OUT1_Pos                 (2UL)                     /*!< OUT1 (Bit 2)                                           */
#define UART_MCR_OUT1_Msk                 (0x4UL)                   /*!< OUT1 (Bitfield-Mask: 0x01)                             */
#define UART_MCR_RTS_Pos                  (1UL)                     /*!< RTS (Bit 1)                                            */
#define UART_MCR_RTS_Msk                  (0x2UL)                   /*!< RTS (Bitfield-Mask: 0x01)                              */
#define UART_MCR_DTR_Pos                  (0UL)                     /*!< DTR (Bit 0)                                            */
#define UART_MCR_DTR_Msk                  (0x1UL)                   /*!< DTR (Bitfield-Mask: 0x01)                              */
/* ==========================================================  LSR  =========================================================== */
#define UART_LSR_ADDR_RCVD_Pos            (8UL)                     /*!< ADDR_RCVD (Bit 8)                                      */
#define UART_LSR_ADDR_RCVD_Msk            (0x100UL)                 /*!< ADDR_RCVD (Bitfield-Mask: 0x01)                        */
#define UART_LSR_RFE_Pos                  (7UL)                     /*!< RFE (Bit 7)                                            */
#define UART_LSR_RFE_Msk                  (0x80UL)                  /*!< RFE (Bitfield-Mask: 0x01)                              */
#define UART_LSR_TEMT_Pos                 (6UL)                     /*!< TEMT (Bit 6)                                           */
#define UART_LSR_TEMT_Msk                 (0x40UL)                  /*!< TEMT (Bitfield-Mask: 0x01)                             */
#define UART_LSR_THRE_Pos                 (5UL)                     /*!< THRE (Bit 5)                                           */
#define UART_LSR_THRE_Msk                 (0x20UL)                  /*!< THRE (Bitfield-Mask: 0x01)                             */
#define UART_LSR_BI_Pos                   (4UL)                     /*!< BI (Bit 4)                                             */
#define UART_LSR_BI_Msk                   (0x10UL)                  /*!< BI (Bitfield-Mask: 0x01)                               */
#define UART_LSR_FE_Pos                   (3UL)                     /*!< FE (Bit 3)                                             */
#define UART_LSR_FE_Msk                   (0x8UL)                   /*!< FE (Bitfield-Mask: 0x01)                               */
#define UART_LSR_PE_Pos                   (2UL)                     /*!< PE (Bit 2)                                             */
#define UART_LSR_PE_Msk                   (0x4UL)                   /*!< PE (Bitfield-Mask: 0x01)                               */
#define UART_LSR_OE_Pos                   (1UL)                     /*!< OE (Bit 1)                                             */
#define UART_LSR_OE_Msk                   (0x2UL)                   /*!< OE (Bitfield-Mask: 0x01)                               */
#define UART_LSR_DR_Pos                   (0UL)                     /*!< DR (Bit 0)                                             */
#define UART_LSR_DR_Msk                   (0x1UL)                   /*!< DR (Bitfield-Mask: 0x01)                               */
/* ==========================================================  MSR  =========================================================== */
#define UART_MSR_DCD_Pos                  (7UL)                     /*!< DCD (Bit 7)                                            */
#define UART_MSR_DCD_Msk                  (0x80UL)                  /*!< DCD (Bitfield-Mask: 0x01)                              */
#define UART_MSR_RI_Pos                   (6UL)                     /*!< RI (Bit 6)                                             */
#define UART_MSR_RI_Msk                   (0x40UL)                  /*!< RI (Bitfield-Mask: 0x01)                               */
#define UART_MSR_DSR_Pos                  (5UL)                     /*!< DSR (Bit 5)                                            */
#define UART_MSR_DSR_Msk                  (0x20UL)                  /*!< DSR (Bitfield-Mask: 0x01)                              */
#define UART_MSR_CTS_Pos                  (4UL)                     /*!< CTS (Bit 4)                                            */
#define UART_MSR_CTS_Msk                  (0x10UL)                  /*!< CTS (Bitfield-Mask: 0x01)                              */
#define UART_MSR_DDCD_Pos                 (3UL)                     /*!< DDCD (Bit 3)                                           */
#define UART_MSR_DDCD_Msk                 (0x8UL)                   /*!< DDCD (Bitfield-Mask: 0x01)                             */
#define UART_MSR_TERI_Pos                 (2UL)                     /*!< TERI (Bit 2)                                           */
#define UART_MSR_TERI_Msk                 (0x4UL)                   /*!< TERI (Bitfield-Mask: 0x01)                             */
#define UART_MSR_DDSR_Pos                 (1UL)                     /*!< DDSR (Bit 1)                                           */
#define UART_MSR_DDSR_Msk                 (0x2UL)                   /*!< DDSR (Bitfield-Mask: 0x01)                             */
#define UART_MSR_DCTS_Pos                 (0UL)                     /*!< DCTS (Bit 0)                                           */
#define UART_MSR_DCTS_Msk                 (0x1UL)                   /*!< DCTS (Bitfield-Mask: 0x01)                             */
/* ==========================================================  USR  =========================================================== */
#define UART_USR_RFF_Pos                  (4UL)                     /*!< RFF (Bit 4)                                            */
#define UART_USR_RFF_Msk                  (0x10UL)                  /*!< RFF (Bitfield-Mask: 0x01)                              */
#define UART_USR_RFNE_Pos                 (3UL)                     /*!< RFNE (Bit 3)                                           */
#define UART_USR_RFNE_Msk                 (0x8UL)                   /*!< RFNE (Bitfield-Mask: 0x01)                             */
#define UART_USR_TFE_Pos                  (2UL)                     /*!< TFE (Bit 2)                                            */
#define UART_USR_TFE_Msk                  (0x4UL)                   /*!< TFE (Bitfield-Mask: 0x01)                              */
#define UART_USR_TFNF_Pos                 (1UL)                     /*!< TFNF (Bit 1)                                           */
#define UART_USR_TFNF_Msk                 (0x2UL)                   /*!< TFNF (Bitfield-Mask: 0x01)                             */
#define UART_USR_BUSY_Pos                 (0UL)                     /*!< BUSY (Bit 0)                                           */
#define UART_USR_BUSY_Msk                 (0x1UL)                   /*!< BUSY (Bitfield-Mask: 0x01)                             */
/* ==========================================================  DLF  =========================================================== */
#define UART_DLF_DLF_Pos                  (0UL)                     /*!< DLF (Bit 0)                                            */
#define UART_DLF_DLF_Msk                  (0xfUL)                   /*!< DLF (Bitfield-Mask: 0x0f)                              */
/* ========================================================  LCR_EXT  ========================================================= */
#define UART_LCR_EXT_TRANSMIT_MODE_Pos    (3UL)                     /*!< TRANSMIT_MODE (Bit 3)                                  */
#define UART_LCR_EXT_TRANSMIT_MODE_Msk    (0x8UL)                   /*!< TRANSMIT_MODE (Bitfield-Mask: 0x01)                    */
#define UART_LCR_EXT_SEND_ADDR_Pos        (2UL)                     /*!< SEND_ADDR (Bit 2)                                      */
#define UART_LCR_EXT_SEND_ADDR_Msk        (0x4UL)                   /*!< SEND_ADDR (Bitfield-Mask: 0x01)                        */
#define UART_LCR_EXT_ADDR_MATCH_Pos       (1UL)                     /*!< ADDR_MATCH (Bit 1)                                     */
#define UART_LCR_EXT_ADDR_MATCH_Msk       (0x2UL)                   /*!< ADDR_MATCH (Bitfield-Mask: 0x01)                       */
#define UART_LCR_EXT_DLS_E_Pos            (0UL)                     /*!< DLS_E (Bit 0)                                          */
#define UART_LCR_EXT_DLS_E_Msk            (0x1UL)                   /*!< DLS_E (Bitfield-Mask: 0x01)                            */


/* ============================================================================================================================ */
/* ================                                           SPIM                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  CTRLR0  ========================================================== */
#define SPIM_CTRLR0_SSTE_Pos              (24UL)                    /*!< SSTE (Bit 24)                                          */
#define SPIM_CTRLR0_SSTE_Msk              (0x1000000UL)             /*!< SSTE (Bitfield-Mask: 0x01)                             */
#define SPIM_CTRLR0_SPI_FRF_Pos           (21UL)                    /*!< SPI_FRF (Bit 21)                                       */
#define SPIM_CTRLR0_SPI_FRF_Msk           (0x600000UL)              /*!< SPI_FRF (Bitfield-Mask: 0x03)                          */
#define SPIM_CTRLR0_DFS_32_Pos            (16UL)                    /*!< DFS_32 (Bit 16)                                        */
#define SPIM_CTRLR0_DFS_32_Msk            (0x1f0000UL)              /*!< DFS_32 (Bitfield-Mask: 0x1f)                           */
#define SPIM_CTRLR0_CFS_Pos               (12UL)                    /*!< CFS (Bit 12)                                           */
#define SPIM_CTRLR0_CFS_Msk               (0xf000UL)                /*!< CFS (Bitfield-Mask: 0x0f)                              */
#define SPIM_CTRLR0_SRL_Pos               (11UL)                    /*!< SRL (Bit 11)                                           */
#define SPIM_CTRLR0_SRL_Msk               (0x800UL)                 /*!< SRL (Bitfield-Mask: 0x01)                              */
#define SPIM_CTRLR0_SLV_OE_Pos            (10UL)                    /*!< SLV_OE (Bit 10)                                        */
#define SPIM_CTRLR0_SLV_OE_Msk            (0x400UL)                 /*!< SLV_OE (Bitfield-Mask: 0x01)                           */
#define SPIM_CTRLR0_TMOD_Pos              (8UL)                     /*!< TMOD (Bit 8)                                           */
#define SPIM_CTRLR0_TMOD_Msk              (0x300UL)                 /*!< TMOD (Bitfield-Mask: 0x03)                             */
#define SPIM_CTRLR0_SCPOL_Pos             (7UL)                     /*!< SCPOL (Bit 7)                                          */
#define SPIM_CTRLR0_SCPOL_Msk             (0x80UL)                  /*!< SCPOL (Bitfield-Mask: 0x01)                            */
#define SPIM_CTRLR0_SCPH_Pos              (6UL)                     /*!< SCPH (Bit 6)                                           */
#define SPIM_CTRLR0_SCPH_Msk              (0x40UL)                  /*!< SCPH (Bitfield-Mask: 0x01)                             */
#define SPIM_CTRLR0_FRF_Pos               (4UL)                     /*!< FRF (Bit 4)                                            */
#define SPIM_CTRLR0_FRF_Msk               (0x30UL)                  /*!< FRF (Bitfield-Mask: 0x03)                              */
#define SPIM_CTRLR0_DFS_Pos               (0UL)                     /*!< DFS (Bit 0)                                            */
#define SPIM_CTRLR0_DFS_Msk               (0xfUL)                   /*!< DFS (Bitfield-Mask: 0x0f)                              */
/* ========================================================  CTRLR1  ========================================================== */
#define SPIM_CTRLR1_NDF_Pos               (0UL)                     /*!< NDF (Bit 0)                                            */
#define SPIM_CTRLR1_NDF_Msk               (0xffffUL)                /*!< NDF (Bitfield-Mask: 0xffff)                            */
/* ========================================================  SSIENR  ========================================================== */
#define SPIM_SSIENR_MODE_3WIRE_Pos        (1UL)                     /*!< MODE_3WIRE (Bit 1)                                     */
#define SPIM_SSIENR_MODE_3WIRE_Msk        (0x2UL)                   /*!< MODE_3WIRE (Bitfield-Mask: 0x01)                       */
#define SPIM_SSIENR_SSI_EN_Pos            (0UL)                     /*!< SSI_EN (Bit 0)                                         */
#define SPIM_SSIENR_SSI_EN_Msk            (0x1UL)                   /*!< SSI_EN (Bitfield-Mask: 0x01)                           */
/* ==========================================================  SER  =========================================================== */
#define SPIM_SER_SER_Pos                  (0UL)                     /*!< SER (Bit 0)                                            */
#define SPIM_SER_SER_Msk                  (0x1UL)                   /*!< SER (Bitfield-Mask: 0x01)                              */
/* =========================================================  BAUDR  ========================================================== */
#define SPIM_BAUDR_SCKDV_Pos              (0UL)                     /*!< SCKDV (Bit 0)                                          */
#define SPIM_BAUDR_SCKDV_Msk              (0xffffUL)                /*!< SCKDV (Bitfield-Mask: 0xffff)                          */
/* ========================================================  TXFTLR  ========================================================== */
#define SPIM_TXFTLR_TFT_Pos               (0UL)                     /*!< TFT (Bit 0)                                            */
#define SPIM_TXFTLR_TFT_Msk               (0xffUL)                  /*!< TFT (Bitfield-Mask: 0xff)                              */
/* ========================================================  RXFTLR  ========================================================== */
#define SPIM_RXFTLR_RFT_Pos               (0UL)                     /*!< RFT (Bit 0)                                            */
#define SPIM_RXFTLR_RFT_Msk               (0xffUL)                  /*!< RFT (Bitfield-Mask: 0xff)                              */
/* =========================================================  TXFLR  ========================================================== */
#define SPIM_TXFLR_TXTFL_Pos              (0UL)                     /*!< TXTFL (Bit 0)                                          */
#define SPIM_TXFLR_TXTFL_Msk              (0x1ffUL)                 /*!< TXTFL (Bitfield-Mask: 0x1ff)                           */
/* =========================================================  RXFLR  ========================================================== */
#define SPIM_RXFLR_RXTFL_Pos              (0UL)                     /*!< RXTFL (Bit 0)                                          */
#define SPIM_RXFLR_RXTFL_Msk              (0x1ffUL)                 /*!< RXTFL (Bitfield-Mask: 0x1ff)                           */
/* ==========================================================  SR  ============================================================ */
#define SPIM_SR_DCOL_Pos                  (6UL)                     /*!< DCOL (Bit 6)                                           */
#define SPIM_SR_DCOL_Msk                  (0x40UL)                  /*!< DCOL (Bitfield-Mask: 0x01)                             */
#define SPIM_SR_TXE_Pos                   (5UL)                     /*!< TXE (Bit 5)                                            */
#define SPIM_SR_TXE_Msk                   (0x20UL)                  /*!< TXE (Bitfield-Mask: 0x01)                              */
#define SPIM_SR_RFF_Pos                   (4UL)                     /*!< RFF (Bit 4)                                            */
#define SPIM_SR_RFF_Msk                   (0x10UL)                  /*!< RFF (Bitfield-Mask: 0x01)                              */
#define SPIM_SR_RFNE_Pos                  (3UL)                     /*!< RFNE (Bit 3)                                           */
#define SPIM_SR_RFNE_Msk                  (0x8UL)                   /*!< RFNE (Bitfield-Mask: 0x01)                             */
#define SPIM_SR_TFE_Pos                   (2UL)                     /*!< TFE (Bit 2)                                            */
#define SPIM_SR_TFE_Msk                   (0x4UL)                   /*!< TFE (Bitfield-Mask: 0x01)                              */
#define SPIM_SR_TFNF_Pos                  (1UL)                     /*!< TFNF (Bit 1)                                           */
#define SPIM_SR_TFNF_Msk                  (0x2UL)                   /*!< TFNF (Bitfield-Mask: 0x01)                             */
#define SPIM_SR_BUSY_Pos                  (0UL)                     /*!< BUSY (Bit 0)                                           */
#define SPIM_SR_BUSY_Msk                  (0x1UL)                   /*!< BUSY (Bitfield-Mask: 0x01)                             */
/* ==========================================================  IMR  =========================================================== */
#define SPIM_IMR_MSTIM_Pos                (5UL)                     /*!< MSTIM (Bit 5)                                          */
#define SPIM_IMR_MSTIM_Msk                (0x20UL)                  /*!< MSTIM (Bitfield-Mask: 0x01)                            */
#define SPIM_IMR_RXFIM_Pos                (4UL)                     /*!< RXFIM (Bit 4)                                          */
#define SPIM_IMR_RXFIM_Msk                (0x10UL)                  /*!< RXFIM (Bitfield-Mask: 0x01)                            */
#define SPIM_IMR_RXOIM_Pos                (3UL)                     /*!< RXOIM (Bit 3)                                          */
#define SPIM_IMR_RXOIM_Msk                (0x8UL)                   /*!< RXOIM (Bitfield-Mask: 0x01)                            */
#define SPIM_IMR_RXUIM_Pos                (2UL)                     /*!< RXUIM (Bit 2)                                          */
#define SPIM_IMR_RXUIM_Msk                (0x4UL)                   /*!< RXUIM (Bitfield-Mask: 0x01)                            */
#define SPIM_IMR_TXOIM_Pos                (1UL)                     /*!< TXOIM (Bit 1)                                          */
#define SPIM_IMR_TXOIM_Msk                (0x2UL)                   /*!< TXOIM (Bitfield-Mask: 0x01)                            */
#define SPIM_IMR_TXEIM_Pos                (0UL)                     /*!< TXEIM (Bit 0)                                          */
#define SPIM_IMR_TXEIM_Msk                (0x1UL)                   /*!< TXEIM (Bitfield-Mask: 0x01)                            */
/* ==========================================================  ISR  =========================================================== */
#define SPIM_ISR_MSTIS_Pos                (5UL)                     /*!< MSTIS (Bit 5)                                          */
#define SPIM_ISR_MSTIS_Msk                (0x20UL)                  /*!< MSTIS (Bitfield-Mask: 0x01)                            */
#define SPIM_ISR_RXFIS_Pos                (4UL)                     /*!< RXFIS (Bit 4)                                          */
#define SPIM_ISR_RXFIS_Msk                (0x10UL)                  /*!< RXFIS (Bitfield-Mask: 0x01)                            */
#define SPIM_ISR_RXOIS_Pos                (3UL)                     /*!< RXOIS (Bit 3)                                          */
#define SPIM_ISR_RXOIS_Msk                (0x8UL)                   /*!< RXOIS (Bitfield-Mask: 0x01)                            */
#define SPIM_ISR_RXUIS_Pos                (2UL)                     /*!< RXUIS (Bit 2)                                          */
#define SPIM_ISR_RXUIS_Msk                (0x4UL)                   /*!< RXUIS (Bitfield-Mask: 0x01)                            */
#define SPIM_ISR_TXOIS_Pos                (1UL)                     /*!< TXOIS (Bit 1)                                          */
#define SPIM_ISR_TXOIS_Msk                (0x2UL)                   /*!< TXOIS (Bitfield-Mask: 0x01)                            */
#define SPIM_ISR_TXEIS_Pos                (0UL)                     /*!< TXEIS (Bit 0)                                          */
#define SPIM_ISR_TXEIS_Msk                (0x1UL)                   /*!< TXEIS (Bitfield-Mask: 0x01)                            */
/* ==========================================================  ICR  =========================================================== */
#define SPIM_ICR_ICR_Pos                  (0UL)                     /*!< ICR (Bit 0)                                            */
#define SPIM_ICR_ICR_Msk                  (0x1UL)                   /*!< ICR (Bitfield-Mask: 0x01)                              */
/* =========================================================  DR16  =========================================================== */
#define SPIM_DR16_DR_Pos                  (0UL)                     /*!< DR (Bit 0)                                             */
#define SPIM_DR16_DR_Msk                  (0xffffUL)                /*!< DR (Bitfield-Mask: 0xffff)                             */


/* ============================================================================================================================ */
/* ================                                            I2C                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  IC_CON  ========================================================== */
#define I2C_IC_CON_RSVD_IC_CON_2_Pos                (20UL)          /*!< RSVD_IC_CON_2 (Bit 20)                                 */
#define I2C_IC_CON_RSVD_IC_CON_2_Msk                (0xfff00000UL)  /*!< RSVD_IC_CON_2 (Bitfield-Mask: 0xfff)                   */
#define I2C_IC_CON_SMBUS_PERSISTENT_SLV_ADDR_EN_Pos (19UL)          /*!< SMBUS_PERSISTENT_SLV_ADDR_EN (Bit 19)                  */
#define I2C_IC_CON_SMBUS_PERSISTENT_SLV_ADDR_EN_Msk (0x80000UL)     /*!< SMBUS_PERSISTENT_SLV_ADDR_EN (Bitfield-Mask: 0x01)     */
#define I2C_IC_CON_SMBUS_ARP_EN_Pos                 (18UL)          /*!< SMBUS_ARP_EN (Bit 18)                                  */
#define I2C_IC_CON_SMBUS_ARP_EN_Msk                 (0x40000UL)     /*!< SMBUS_ARP_EN (Bitfield-Mask: 0x01)                     */
#define I2C_IC_CON_SMBUS_SLAVE_QUICK_EN_Pos         (17UL)          /*!< SMBUS_SLAVE_QUICK_EN (Bit 17)                          */
#define I2C_IC_CON_SMBUS_SLAVE_QUICK_EN_Msk         (0x20000UL)     /*!< SMBUS_SLAVE_QUICK_EN (Bitfield-Mask: 0x01)             */
#define I2C_IC_CON_OPTIONAL_SAR_CTRL_Pos            (16UL)          /*!< OPTIONAL_SAR_CTRL (Bit 16)                             */
#define I2C_IC_CON_OPTIONAL_SAR_CTRL_Msk            (0x10000UL)     /*!< OPTIONAL_SAR_CTRL (Bitfield-Mask: 0x01)                */
#define I2C_IC_CON_RSVD_IC_CON_1_Pos                (12UL)          /*!< RSVD_IC_CON_1 (Bit 12)                                 */
#define I2C_IC_CON_RSVD_IC_CON_1_Msk                (0xf000UL)      /*!< RSVD_IC_CON_1 (Bitfield-Mask: 0x0f)                    */
#define I2C_IC_CON_BUS_CLEAR_FEATURE_CTRL_Pos       (11UL)          /*!< BUS_CLEAR_FEATURE_CTRL (Bit 11)                        */
#define I2C_IC_CON_BUS_CLEAR_FEATURE_CTRL_Msk       (0x800UL)       /*!< BUS_CLEAR_FEATURE_CTRL (Bitfield-Mask: 0x01)           */
#define I2C_IC_CON_STOP_DET_IF_MASTER_ACTIVE_Pos    (10UL)          /*!< STOP_DET_IF_MASTER_ACTIVE (Bit 10)                     */
#define I2C_IC_CON_STOP_DET_IF_MASTER_ACTIVE_Msk    (0x400UL)       /*!< STOP_DET_IF_MASTER_ACTIVE (Bitfield-Mask: 0x01)        */
#define I2C_IC_CON_RX_FIFO_FULL_HLD_CTRL_Pos        (9UL)           /*!< RX_FIFO_FULL_HLD_CTRL (Bit 9)                          */
#define I2C_IC_CON_RX_FIFO_FULL_HLD_CTRL_Msk        (0x200UL)       /*!< RX_FIFO_FULL_HLD_CTRL (Bitfield-Mask: 0x01)            */
#define I2C_IC_CON_TX_EMPTY_CTRL_Pos                (8UL)           /*!< TX_EMPTY_CTRL (Bit 8)                                  */
#define I2C_IC_CON_TX_EMPTY_CTRL_Msk                (0x100UL)       /*!< TX_EMPTY_CTRL (Bitfield-Mask: 0x01)                    */
#define I2C_IC_CON_STOP_DET_IFADDRESSED_Pos         (7UL)           /*!< STOP_DET_IFADDRESSED (Bit 7)                           */
#define I2C_IC_CON_STOP_DET_IFADDRESSED_Msk         (0x80UL)        /*!< STOP_DET_IFADDRESSED (Bitfield-Mask: 0x01)             */
#define I2C_IC_CON_IC_SLAVE_DISABLE_Pos             (6UL)           /*!< IC_SLAVE_DISABLE (Bit 6)                               */
#define I2C_IC_CON_IC_SLAVE_DISABLE_Msk             (0x40UL)        /*!< IC_SLAVE_DISABLE (Bitfield-Mask: 0x01)                 */
#define I2C_IC_CON_IC_RESTART_EN_Pos                (5UL)           /*!< IC_RESTART_EN (Bit 5)                                  */
#define I2C_IC_CON_IC_RESTART_EN_Msk                (0x20UL)        /*!< IC_RESTART_EN (Bitfield-Mask: 0x01)                    */
#define I2C_IC_CON_IC_10BITADDR_MASTER_Pos          (4UL)           /*!< IC_10BITADDR_MASTER (Bit 4)                            */
#define I2C_IC_CON_IC_10BITADDR_MASTER_Msk          (0x10UL)        /*!< IC_10BITADDR_MASTER (Bitfield-Mask: 0x01)              */
#define I2C_IC_CON_IC_10BITADDR_SLAVE_Pos           (3UL)           /*!< IC_10BITADDR_SLAVE (Bit 3)                             */
#define I2C_IC_CON_IC_10BITADDR_SLAVE_Msk           (0x8UL)         /*!< IC_10BITADDR_SLAVE (Bitfield-Mask: 0x01)               */
#define I2C_IC_CON_SPEED_Pos                        (1UL)           /*!< SPEED (Bit 1)                                          */
#define I2C_IC_CON_SPEED_Msk                        (0x6UL)         /*!< SPEED (Bitfield-Mask: 0x03)                            */
#define I2C_IC_CON_MASTER_MODE_Pos                  (0UL)           /*!< MASTER_MODE (Bit 0)                                    */
#define I2C_IC_CON_MASTER_MODE_Msk                  (0x1UL)         /*!< MASTER_MODE (Bitfield-Mask: 0x01)                      */
/* ========================================================  IC_TAR  ========================================================== */
#define I2C_IC_TAR_RSVD_IC_TAR_2_Pos                (17UL)          /*!< RSVD_IC_TAR_2 (Bit 17)                                 */
#define I2C_IC_TAR_RSVD_IC_TAR_2_Msk                (0xfffe0000UL)  /*!< RSVD_IC_TAR_2 (Bitfield-Mask: 0x7fff)                  */
#define I2C_IC_TAR_SMBUS_QUICK_CMD_Pos              (16UL)          /*!< SMBUS_QUICK_CMD (Bit 16)                               */
#define I2C_IC_TAR_SMBUS_QUICK_CMD_Msk              (0x10000UL)     /*!< SMBUS_QUICK_CMD (Bitfield-Mask: 0x01)                  */
#define I2C_IC_TAR_RSVD_IC_TAR_1_Pos                (14UL)          /*!< RSVD_IC_TAR_1 (Bit 14)                                 */
#define I2C_IC_TAR_RSVD_IC_TAR_1_Msk                (0xc000UL)      /*!< RSVD_IC_TAR_1 (Bitfield-Mask: 0x03)                    */
#define I2C_IC_TAR_DEVICE_ID_Pos                    (13UL)          /*!< DEVICE_ID (Bit 13)                                     */
#define I2C_IC_TAR_DEVICE_ID_Msk                    (0x2000UL)      /*!< DEVICE_ID (Bitfield-Mask: 0x01)                        */
#define I2C_IC_TAR_IC_10BITADDR_MASTER_Pos          (12UL)          /*!< IC_10BITADDR_MASTER (Bit 12)                           */
#define I2C_IC_TAR_IC_10BITADDR_MASTER_Msk          (0x1000UL)      /*!< IC_10BITADDR_MASTER (Bitfield-Mask: 0x01)              */
#define I2C_IC_TAR_SPECIAL_Pos                      (11UL)          /*!< SPECIAL (Bit 11)                                       */
#define I2C_IC_TAR_SPECIAL_Msk                      (0x800UL)       /*!< SPECIAL (Bitfield-Mask: 0x01)                          */
#define I2C_IC_TAR_GC_OR_START_Pos                  (10UL)          /*!< GC_OR_START (Bit 10)                                   */
#define I2C_IC_TAR_GC_OR_START_Msk                  (0x400UL)       /*!< GC_OR_START (Bitfield-Mask: 0x01)                      */
#define I2C_IC_TAR_IC_TAR_Pos                       (0UL)           /*!< IC_TAR (Bit 0)                                         */
#define I2C_IC_TAR_IC_TAR_Msk                       (0x3ffUL)       /*!< IC_TAR (Bitfield-Mask: 0x3ff)                          */
/* ========================================================  IC_SAR  ========================================================== */
#define I2C_IC_SAR_RSVD_IC_SAR_Pos                  (10UL)          /*!< RSVD_IC_SAR (Bit 10)                                   */
#define I2C_IC_SAR_RSVD_IC_SAR_Msk                  (0xfffffc00UL)  /*!< RSVD_IC_SAR (Bitfield-Mask: 0x3fffff)                  */
#define I2C_IC_SAR_IC_SAR_Pos                       (0UL)           /*!< IC_SAR (Bit 0)                                         */
#define I2C_IC_SAR_IC_SAR_Msk                       (0x3ffUL)       /*!< IC_SAR (Bitfield-Mask: 0x3ff)                          */
/* ======================================================  IC_DATA_CMD  ======================================================= */
#define I2C_IC_DATA_CMD_RSVD_IC_DATA_CMD_Pos        (12UL)          /*!< RSVD_IC_DATA_CMD (Bit 12)                              */
#define I2C_IC_DATA_CMD_RSVD_IC_DATA_CMD_Msk        (0xfffff000UL)  /*!< RSVD_IC_DATA_CMD (Bitfield-Mask: 0xfffff)              */
#define I2C_IC_DATA_CMD_FIRST_DATA_BYTE_Pos         (11UL)          /*!< FIRST_DATA_BYTE (Bit 11)                               */
#define I2C_IC_DATA_CMD_FIRST_DATA_BYTE_Msk         (0x800UL)       /*!< FIRST_DATA_BYTE (Bitfield-Mask: 0x01)                  */
#define I2C_IC_DATA_CMD_RESTART_Pos                 (10UL)          /*!< RESTART (Bit 10)                                       */
#define I2C_IC_DATA_CMD_RESTART_Msk                 (0x400UL)       /*!< RESTART (Bitfield-Mask: 0x01)                          */
#define I2C_IC_DATA_CMD_STOP_Pos                    (9UL)           /*!< STOP (Bit 9)                                           */
#define I2C_IC_DATA_CMD_STOP_Msk                    (0x200UL)       /*!< STOP (Bitfield-Mask: 0x01)                             */
#define I2C_IC_DATA_CMD_CMD_Pos                     (8UL)           /*!< CMD (Bit 8)                                            */
#define I2C_IC_DATA_CMD_CMD_Msk                     (0x100UL)       /*!< CMD (Bitfield-Mask: 0x01)                              */
#define I2C_IC_DATA_CMD_DAT_Pos                     (0UL)           /*!< DAT (Bit 0)                                            */
#define I2C_IC_DATA_CMD_DAT_Msk                     (0xffUL)        /*!< DAT (Bitfield-Mask: 0xff)                              */
/* ====================================================  IC_SS_SCL_HCNT  ====================================================== */
#define I2C_IC_SS_SCL_HCNT_IC_SS_SCL_HCNT_Pos       (0UL)           /*!< IC_SS_SCL_HCNT (Bit 0)                                 */
#define I2C_IC_SS_SCL_HCNT_IC_SS_SCL_HCNT_Msk       (0xffffUL)      /*!< IC_SS_SCL_HCNT (Bitfield-Mask: 0xffff)                 */
/* ====================================================  IC_SS_SCL_LCNT  ====================================================== */
#define I2C_IC_SS_SCL_LCNT_IC_SS_SCL_LCNT_Pos       (0UL)           /*!< IC_SS_SCL_LCNT (Bit 0)                                 */
#define I2C_IC_SS_SCL_LCNT_IC_SS_SCL_LCNT_Msk       (0xffffUL)      /*!< IC_SS_SCL_LCNT (Bitfield-Mask: 0xffff)                 */
/* ====================================================  IC_FS_SCL_HCNT  ====================================================== */
#define I2C_IC_FS_SCL_HCNT_IC_FS_SCL_HCNT_Pos       (0UL)           /*!< IC_FS_SCL_HCNT (Bit 0)                                 */
#define I2C_IC_FS_SCL_HCNT_IC_FS_SCL_HCNT_Msk       (0xffffUL)      /*!< IC_FS_SCL_HCNT (Bitfield-Mask: 0xffff)                 */
/* ====================================================  IC_FS_SCL_LCNT  ====================================================== */
#define I2C_IC_FS_SCL_LCNT_IC_FS_SCL_LCNT_Pos       (0UL)           /*!< IC_FS_SCL_LCNT (Bit 0)                                 */
#define I2C_IC_FS_SCL_LCNT_IC_FS_SCL_LCNT_Msk       (0xffffUL)      /*!< IC_FS_SCL_LCNT (Bitfield-Mask: 0xffff)                 */
/* =====================================================  IC_INTR_STAT  ======================================================= */
#define I2C_IC_INTR_STAT_R_GEN_CALL_Pos             (11UL)          /*!< R_GEN_CALL (Bit 11)                                    */
#define I2C_IC_INTR_STAT_R_GEN_CALL_Msk             (0x800UL)       /*!< R_GEN_CALL (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_STAT_R_START_DET_Pos            (10UL)          /*!< R_START_DET (Bit 10)                                   */
#define I2C_IC_INTR_STAT_R_START_DET_Msk            (0x400UL)       /*!< R_START_DET (Bitfield-Mask: 0x01)                      */
#define I2C_IC_INTR_STAT_R_STOP_DET_Pos             (9UL)           /*!< R_STOP_DET (Bit 9)                                     */
#define I2C_IC_INTR_STAT_R_STOP_DET_Msk             (0x200UL)       /*!< R_STOP_DET (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_STAT_R_ACTIVITY_Pos             (8UL)           /*!< R_ACTIVITY (Bit 8)                                     */
#define I2C_IC_INTR_STAT_R_ACTIVITY_Msk             (0x100UL)       /*!< R_ACTIVITY (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_STAT_R_RX_DONE_Pos              (7UL)           /*!< R_RX_DONE (Bit 7)                                      */
#define I2C_IC_INTR_STAT_R_RX_DONE_Msk              (0x80UL)        /*!< R_RX_DONE (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_STAT_R_TX_ABRT_Pos              (6UL)           /*!< R_TX_ABRT (Bit 6)                                      */
#define I2C_IC_INTR_STAT_R_TX_ABRT_Msk              (0x40UL)        /*!< R_TX_ABRT (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_STAT_R_RD_REQ_Pos               (5UL)           /*!< R_RD_REQ (Bit 5)                                       */
#define I2C_IC_INTR_STAT_R_RD_REQ_Msk               (0x20UL)        /*!< R_RD_REQ (Bitfield-Mask: 0x01)                         */
#define I2C_IC_INTR_STAT_R_TX_EMPTY_Pos             (4UL)           /*!< R_TX_EMPTY (Bit 4)                                     */
#define I2C_IC_INTR_STAT_R_TX_EMPTY_Msk             (0x10UL)        /*!< R_TX_EMPTY (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_STAT_R_TX_OVER_Pos              (3UL)           /*!< R_TX_OVER (Bit 3)                                      */
#define I2C_IC_INTR_STAT_R_TX_OVER_Msk              (0x8UL)         /*!< R_TX_OVER (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_STAT_R_RX_FULL_Pos              (2UL)           /*!< R_RX_FULL (Bit 2)                                      */
#define I2C_IC_INTR_STAT_R_RX_FULL_Msk              (0x4UL)         /*!< R_RX_FULL (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_STAT_R_RX_OVER_Pos              (1UL)           /*!< R_RX_OVER (Bit 1)                                      */
#define I2C_IC_INTR_STAT_R_RX_OVER_Msk              (0x2UL)         /*!< R_RX_OVER (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_STAT_R_RX_UNDER_Pos             (0UL)           /*!< R_RX_UNDER (Bit 0)                                     */
#define I2C_IC_INTR_STAT_R_RX_UNDER_Msk             (0x1UL)         /*!< R_RX_UNDER (Bitfield-Mask: 0x01)                       */
/* =====================================================  IC_INTR_MASK  ======================================================= */
#define I2C_IC_INTR_MASK_RSVD_IC_INTR_STAT_Pos      (15UL)          /*!< RSVD_IC_INTR_STAT (Bit 15)                             */
#define I2C_IC_INTR_MASK_RSVD_IC_INTR_STAT_Msk      (0xffff8000UL)  /*!< RSVD_IC_INTR_STAT (Bitfield-Mask: 0x1ffff)             */
#define I2C_IC_INTR_MASK_M_SCL_STUCK_AT_LOW_Pos     (14UL)          /*!< M_SCL_STUCK_AT_LOW (Bit 14)                            */
#define I2C_IC_INTR_MASK_M_SCL_STUCK_AT_LOW_Msk     (0x4000UL)      /*!< M_SCL_STUCK_AT_LOW (Bitfield-Mask: 0x01)               */
#define I2C_IC_INTR_MASK_M_MASTER_ON_HOLD_Pos       (13UL)          /*!< M_MASTER_ON_HOLD (Bit 13)                              */
#define I2C_IC_INTR_MASK_M_MASTER_ON_HOLD_Msk       (0x2000UL)      /*!< M_MASTER_ON_HOLD (Bitfield-Mask: 0x01)                 */
#define I2C_IC_INTR_MASK_M_RESTART_DET_Pos          (12UL)          /*!< M_RESTART_DET (Bit 12)                                 */
#define I2C_IC_INTR_MASK_M_RESTART_DET_Msk          (0x1000UL)      /*!< M_RESTART_DET (Bitfield-Mask: 0x01)                    */
#define I2C_IC_INTR_MASK_M_GEN_CALL_Pos             (11UL)          /*!< M_GEN_CALL (Bit 11)                                    */
#define I2C_IC_INTR_MASK_M_GEN_CALL_Msk             (0x800UL)       /*!< M_GEN_CALL (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_MASK_M_START_DET_Pos            (10UL)          /*!< M_START_DET (Bit 10)                                   */
#define I2C_IC_INTR_MASK_M_START_DET_Msk            (0x400UL)       /*!< M_START_DET (Bitfield-Mask: 0x01)                      */
#define I2C_IC_INTR_MASK_M_STOP_DET_Pos             (9UL)           /*!< M_STOP_DET (Bit 9)                                     */
#define I2C_IC_INTR_MASK_M_STOP_DET_Msk             (0x200UL)       /*!< M_STOP_DET (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_MASK_M_ACTIVITY_Pos             (8UL)           /*!< M_ACTIVITY (Bit 8)                                     */
#define I2C_IC_INTR_MASK_M_ACTIVITY_Msk             (0x100UL)       /*!< M_ACTIVITY (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_MASK_M_RX_DONE_Pos              (7UL)           /*!< M_RX_DONE (Bit 7)                                      */
#define I2C_IC_INTR_MASK_M_RX_DONE_Msk              (0x80UL)        /*!< M_RX_DONE (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_MASK_M_TX_ABRT_Pos              (6UL)           /*!< M_TX_ABRT (Bit 6)                                      */
#define I2C_IC_INTR_MASK_M_TX_ABRT_Msk              (0x40UL)        /*!< M_TX_ABRT (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_MASK_M_RD_REQ_Pos               (5UL)           /*!< M_RD_REQ (Bit 5)                                       */
#define I2C_IC_INTR_MASK_M_RD_REQ_Msk               (0x20UL)        /*!< M_RD_REQ (Bitfield-Mask: 0x01)                         */
#define I2C_IC_INTR_MASK_M_TX_EMPTY_Pos             (4UL)           /*!< M_TX_EMPTY (Bit 4)                                     */
#define I2C_IC_INTR_MASK_M_TX_EMPTY_Msk             (0x10UL)        /*!< M_TX_EMPTY (Bitfield-Mask: 0x01)                       */
#define I2C_IC_INTR_MASK_M_TX_OVER_Pos              (3UL)           /*!< M_TX_OVER (Bit 3)                                      */
#define I2C_IC_INTR_MASK_M_TX_OVER_Msk              (0x8UL)         /*!< M_TX_OVER (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_MASK_M_RX_FULL_Pos              (2UL)           /*!< M_RX_FULL (Bit 2)                                      */
#define I2C_IC_INTR_MASK_M_RX_FULL_Msk              (0x4UL)         /*!< M_RX_FULL (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_MASK_M_RX_OVER_Pos              (1UL)           /*!< M_RX_OVER (Bit 1)                                      */
#define I2C_IC_INTR_MASK_M_RX_OVER_Msk              (0x2UL)         /*!< M_RX_OVER (Bitfield-Mask: 0x01)                        */
#define I2C_IC_INTR_MASK_M_RX_UNDER_Pos             (0UL)           /*!< M_RX_UNDER (Bit 0)                                     */
#define I2C_IC_INTR_MASK_M_RX_UNDER_Msk             (0x1UL)         /*!< M_RX_UNDER (Bitfield-Mask: 0x01)                       */
/* ===================================================  IC_RAW_INTR_STAT  ===================================================== */
#define I2C_IC_RAW_INTR_STAT_SCL_STUCK_AT_LOW_Pos   (14UL)          /*!< SCL_STUCK_AT_LOW (Bit 14)                              */
#define I2C_IC_RAW_INTR_STAT_SCL_STUCK_AT_LOW_Msk   (0x4000UL)      /*!< SCL_STUCK_AT_LOW (Bitfield-Mask: 0x01)                 */
#define I2C_IC_RAW_INTR_STAT_MASTER_ON_HOLD_Pos     (13UL)          /*!< MASTER_ON_HOLD (Bit 13)                                */
#define I2C_IC_RAW_INTR_STAT_MASTER_ON_HOLD_Msk     (0x2000UL)      /*!< MASTER_ON_HOLD (Bitfield-Mask: 0x01)                   */
#define I2C_IC_RAW_INTR_STAT_RESTART_DET_Pos        (12UL)          /*!< RESTART_DET (Bit 12)                                   */
#define I2C_IC_RAW_INTR_STAT_RESTART_DET_Msk        (0x1000UL)      /*!< RESTART_DET (Bitfield-Mask: 0x01)                      */
#define I2C_IC_RAW_INTR_STAT_GEN_CALL_Pos           (11UL)          /*!< GEN_CALL (Bit 11)                                      */
#define I2C_IC_RAW_INTR_STAT_GEN_CALL_Msk           (0x800UL)       /*!< GEN_CALL (Bitfield-Mask: 0x01)                         */
#define I2C_IC_RAW_INTR_STAT_START_DET_Pos          (10UL)          /*!< START_DET (Bit 10)                                     */
#define I2C_IC_RAW_INTR_STAT_START_DET_Msk          (0x400UL)       /*!< START_DET (Bitfield-Mask: 0x01)                        */
#define I2C_IC_RAW_INTR_STAT_STOP_DET_Pos           (9UL)           /*!< STOP_DET (Bit 9)                                       */
#define I2C_IC_RAW_INTR_STAT_STOP_DET_Msk           (0x200UL)       /*!< STOP_DET (Bitfield-Mask: 0x01)                         */
#define I2C_IC_RAW_INTR_STAT_ACTIVITY_Pos           (8UL)           /*!< ACTIVITY (Bit 8)                                       */
#define I2C_IC_RAW_INTR_STAT_ACTIVITY_Msk           (0x100UL)       /*!< ACTIVITY (Bitfield-Mask: 0x01)                         */
#define I2C_IC_RAW_INTR_STAT_RX_DONE_Pos            (7UL)           /*!< RX_DONE (Bit 7)                                        */
#define I2C_IC_RAW_INTR_STAT_RX_DONE_Msk            (0x80UL)        /*!< RX_DONE (Bitfield-Mask: 0x01)                          */
#define I2C_IC_RAW_INTR_STAT_TX_ABRT_Pos            (6UL)           /*!< TX_ABRT (Bit 6)                                        */
#define I2C_IC_RAW_INTR_STAT_TX_ABRT_Msk            (0x40UL)        /*!< TX_ABRT (Bitfield-Mask: 0x01)                          */
#define I2C_IC_RAW_INTR_STAT_RD_REQ_Pos             (5UL)           /*!< RD_REQ (Bit 5)                                         */
#define I2C_IC_RAW_INTR_STAT_RD_REQ_Msk             (0x20UL)        /*!< RD_REQ (Bitfield-Mask: 0x01)                           */
#define I2C_IC_RAW_INTR_STAT_TX_EMPTY_Pos           (4UL)           /*!< TX_EMPTY (Bit 4)                                       */
#define I2C_IC_RAW_INTR_STAT_TX_EMPTY_Msk           (0x10UL)        /*!< TX_EMPTY (Bitfield-Mask: 0x01)                         */
#define I2C_IC_RAW_INTR_STAT_TX_OVER_Pos            (3UL)           /*!< TX_OVER (Bit 3)                                        */
#define I2C_IC_RAW_INTR_STAT_TX_OVER_Msk            (0x8UL)         /*!< TX_OVER (Bitfield-Mask: 0x01)                          */
#define I2C_IC_RAW_INTR_STAT_RX_FULL_Pos            (2UL)           /*!< RX_FULL (Bit 2)                                        */
#define I2C_IC_RAW_INTR_STAT_RX_FULL_Msk            (0x4UL)         /*!< RX_FULL (Bitfield-Mask: 0x01)                          */
#define I2C_IC_RAW_INTR_STAT_RX_OVER_Pos            (1UL)           /*!< RX_OVER (Bit 1)                                        */
#define I2C_IC_RAW_INTR_STAT_RX_OVER_Msk            (0x2UL)         /*!< RX_OVER (Bitfield-Mask: 0x01)                          */
#define I2C_IC_RAW_INTR_STAT_RX_UNDER_Pos           (0UL)           /*!< RX_UNDER (Bit 0)                                       */
#define I2C_IC_RAW_INTR_STAT_RX_UNDER_Msk           (0x1UL)         /*!< RX_UNDER (Bitfield-Mask: 0x01)                         */
/* =======================================================  IC_RX_TL  ========================================================= */
#define I2C_IC_RX_TL_RX_TL_Pos                      (0UL)           /*!< RX_TL (Bit 0)                                          */
#define I2C_IC_RX_TL_RX_TL_Msk                      (0xffUL)        /*!< RX_TL (Bitfield-Mask: 0xff)                            */
/* =======================================================  IC_TX_TL  ========================================================= */
#define I2C_IC_TX_TL_TX_TL_Pos                      (0UL)           /*!< TX_TL (Bit 0)                                          */
#define I2C_IC_TX_TL_TX_TL_Msk                      (0xffUL)        /*!< TX_TL (Bitfield-Mask: 0xff)                            */
/* ======================================================  IC_CLR_INTR  ======================================================= */
#define I2C_IC_CLR_INTR_CLR_INTR_Pos                (0UL)           /*!< CLR_INTR (Bit 0)                                       */
#define I2C_IC_CLR_INTR_CLR_INTR_Msk                (0x1UL)         /*!< CLR_INTR (Bitfield-Mask: 0x01)                         */
/* ====================================================  IC_CLR_RX_UNDER  ===================================================== */
#define I2C_IC_CLR_RX_UNDER_CLR_RX_UNDER_Pos        (0UL)           /*!< CLR_RX_UNDER (Bit 0)                                   */
#define I2C_IC_CLR_RX_UNDER_CLR_RX_UNDER_Msk        (0x1UL)         /*!< CLR_RX_UNDER (Bitfield-Mask: 0x01)                     */
/* ====================================================  IC_CLR_RX_OVER  ====================================================== */
#define I2C_IC_CLR_RX_OVER_CLR_RX_OVER_Pos          (0UL)           /*!< CLR_RX_OVER (Bit 0)                                    */
#define I2C_IC_CLR_RX_OVER_CLR_RX_OVER_Msk          (0x1UL)         /*!< CLR_RX_OVER (Bitfield-Mask: 0x01)                      */
/* ====================================================  IC_CLR_TX_OVER  ====================================================== */
#define I2C_IC_CLR_TX_OVER_CLR_TX_OVER_Pos          (0UL)           /*!< CLR_TX_OVER (Bit 0)                                    */
#define I2C_IC_CLR_TX_OVER_CLR_TX_OVER_Msk          (0x1UL)         /*!< CLR_TX_OVER (Bitfield-Mask: 0x01)                      */
/* =====================================================  IC_CLR_RD_REQ  ===================================================== */
#define I2C_IC_CLR_RD_REQ_CLR_RD_REQ_Pos            (0UL)           /*!< CLR_RD_REQ (Bit 0)                                     */
#define I2C_IC_CLR_RD_REQ_CLR_RD_REQ_Msk            (0x1UL)         /*!< CLR_RD_REQ (Bitfield-Mask: 0x01)                       */
/* ====================================================  IC_CLR_TX_ABRT  ====================================================== */
#define I2C_IC_CLR_TX_ABRT_CLR_TX_ABRT_Pos          (0UL)           /*!< CLR_TX_ABRT (Bit 0)                                    */
#define I2C_IC_CLR_TX_ABRT_CLR_TX_ABRT_Msk          (0x1UL)         /*!< CLR_TX_ABRT (Bitfield-Mask: 0x01)                      */
/* ====================================================  IC_CLR_RX_DONE  ====================================================== */
#define I2C_IC_CLR_RX_DONE_CLR_RX_DONE_Pos          (0UL)           /*!< CLR_RX_DONE (Bit 0)                                    */
#define I2C_IC_CLR_RX_DONE_CLR_RX_DONE_Msk          (0x1UL)         /*!< CLR_RX_DONE (Bitfield-Mask: 0x01)                      */
/* ====================================================  IC_CLR_ACTIVITY  ===================================================== */
#define I2C_IC_CLR_ACTIVITY_CLR_ACTIVITY_Pos        (0UL)           /*!< CLR_ACTIVITY (Bit 0)                                   */
#define I2C_IC_CLR_ACTIVITY_CLR_ACTIVITY_Msk        (0x1UL)         /*!< CLR_ACTIVITY (Bitfield-Mask: 0x01)                     */
/* ====================================================  IC_CLR_STOP_DET  ===================================================== */
#define I2C_IC_CLR_STOP_DET_CLR_STOP_DET_Pos        (0UL)           /*!< CLR_STOP_DET (Bit 0)                                   */
#define I2C_IC_CLR_STOP_DET_CLR_STOP_DET_Msk        (0x1UL)         /*!< CLR_STOP_DET (Bitfield-Mask: 0x01)                     */
/* ===================================================  IC_CLR_START_DET  ===================================================== */
#define I2C_IC_CLR_START_DET_CLR_START_DET_Pos      (0UL)           /*!< CLR_START_DET (Bit 0)                                  */
#define I2C_IC_CLR_START_DET_CLR_START_DET_Msk      (0x1UL)         /*!< CLR_START_DET (Bitfield-Mask: 0x01)                    */
/* =======================================================  IC_ENABLE  ======================================================== */
#define I2C_IC_ENABLE_IC_ENABLE_Pos                 (0UL)           /*!< IC_ENABLE (Bit 0)                                      */
#define I2C_IC_ENABLE_IC_ENABLE_Msk                 (0x1UL)         /*!< IC_ENABLE (Bitfield-Mask: 0x01)                        */
/* =======================================================  IC_STATE  ========================================================= */
#define I2C_IC_STATE_ACTIVITY_Pos                   (0UL)           /*!< RXFLR (Bit 0)                                          */
#define I2C_IC_STATE_ACTIVITY_Msk                   (0x1UL)         /*!< RXFLR (Bitfield-Mask: 0x1)                             */
#define I2C_IC_STATE_TFNF_Pos                       (1UL)           /*!< RXFLR (Bit 1)                                          */
#define I2C_IC_STATE_TFNF_Msk                       (0x2UL)         /*!< RXFLR (Bitfield-Mask: 0x2)                             */
#define I2C_IC_STATE_TFE_Pos                        (2UL)           /*!< RXFLR (Bit 2)                                          */
#define I2C_IC_STATE_TFE_Msk                        (0x4UL)         /*!< RXFLR (Bitfield-Mask: 0x4)                             */
#define I2C_IC_STATE_RFNE_Pos                       (3UL)           /*!< RXFLR (Bit 3)                                          */
#define I2C_IC_STATE_RFNE_Msk                       (0x8UL)         /*!< RXFLR (Bitfield-Mask: 0x8)                             */
#define I2C_IC_STATE_RFF_Pos                        (4UL)           /*!< RXFLR (Bit 4)                                          */
#define I2C_IC_STATE_RFF_Msk                        (0x10UL)        /*!< RXFLR (Bitfield-Mask: 0x10)                            */
#define I2C_IC_STATE_MST_ACTIVITY_Pos               (5UL)           /*!< RXFLR (Bit 5)                                          */
#define I2C_IC_STATE_MST_ACTIVITY_Msk               (0x20UL)        /*!< RXFLR (Bitfield-Mask: 0x20)                            */
#define I2C_IC_STATE_SLV_ACTIVITY_Pos               (6UL)           /*!< RXFLR (Bit 6)                                          */
#define I2C_IC_STATE_SLV_ACTIVITY_Msk               (0x40UL)        /*!< RXFLR (Bitfield-Mask: 0x40)                            */
#define I2C_IC_STATE_MST_HOLD_TX_FIFO_EMPTY_Pos     (7UL)           /*!< RXFLR (Bit 7)                                          */
#define I2C_IC_STATE_MST_HOLD_TX_FIFO_EMPTY_Msk     (0x80UL)        /*!< RXFLR (Bitfield-Mask: 0x80)                            */
#define I2C_IC_STATE_MST_HOLD_RX_FIFO_FULL_Pos      (8UL)           /*!< RXFLR (Bit 7)                                          */
#define I2C_IC_STATE_MST_HOLD_RX_FIFO_FULL_Msk      (0x100UL)       /*!< RXFLR (Bitfield-Mask: 0x100)                           */
#define I2C_IC_STATE_SLV_HOLD_TX_FIFO_EMPTY_Pos     (9UL)           /*!< RXFLR (Bit 7)                                          */
#define I2C_IC_STATE_SLV_HOLD_TX_FIFO_EMPTY_Msk     (0x200UL)       /*!< RXFLR (Bitfield-Mask: 0x200)                           */
#define I2C_IC_STATE_SLV_HOLD_RX_FIFO_FULL_Pos      (10UL)          /*!< RXFLR (Bit 7)                                          */
#define I2C_IC_STATE_SLV_HOLD_RX_FIFO_FULL_Msk      (0x400UL)       /*!< RXFLR (Bitfield-Mask: 0x400)                           */
#define I2C_IC_STATE_SDA_STUCK_NOT_RECOVERED_Pos    (11UL)          /*!< RXFLR (Bit 7)                                          */
#define I2C_IC_STATE_SDA_STUCK_NOT_RECOVERED_Msk    (0x800UL)       /*!< RXFLR (Bitfield-Mask: 0x800)                           */
/* =======================================================  IC_TXFLR  ========================================================= */
#define I2C_IC_TXFLR_TXFLR_Pos                      (0UL)           /*!< TXFLR (Bit 0)                                          */
#define I2C_IC_TXFLR_TXFLR_Msk                      (0xffUL)        /*!< TXFLR (Bitfield-Mask: 0xff)                            */
/* =======================================================  IC_RXFLR  ========================================================= */
#define I2C_IC_RXFLR_RXFLR_Pos                      (0UL)           /*!< RXFLR (Bit 0)                                          */
#define I2C_IC_RXFLR_RXFLR_Msk                      (0xffUL)        /*!< RXFLR (Bitfield-Mask: 0xff)                            */


/* ============================================================================================================================ */
/* ================                                           SPIS                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  CTRLR0  ========================================================== */
#define SPIS_CTRLR0_SSTE_Pos              (24UL)                    /*!< SSTE (Bit 24)                                          */
#define SPIS_CTRLR0_SSTE_Msk              (0x1000000UL)             /*!< SSTE (Bitfield-Mask: 0x01)                             */
#define SPIS_CTRLR0_SPI_FRF_Pos           (21UL)                    /*!< SPI_FRF (Bit 21)                                       */
#define SPIS_CTRLR0_SPI_FRF_Msk           (0x600000UL)              /*!< SPI_FRF (Bitfield-Mask: 0x03)                          */
#define SPIS_CTRLR0_DFS_32_Pos            (16UL)                    /*!< DFS_32 (Bit 16)                                        */
#define SPIS_CTRLR0_DFS_32_Msk            (0x1f0000UL)              /*!< DFS_32 (Bitfield-Mask: 0x1f)                           */
#define SPIS_CTRLR0_CFS_Pos               (12UL)                    /*!< CFS (Bit 12)                                           */
#define SPIS_CTRLR0_CFS_Msk               (0xf000UL)                /*!< CFS (Bitfield-Mask: 0x0f)                              */
#define SPIS_CTRLR0_SRL_Pos               (11UL)                    /*!< SRL (Bit 11)                                           */
#define SPIS_CTRLR0_SRL_Msk               (0x800UL)                 /*!< SRL (Bitfield-Mask: 0x01)                              */
#define SPIS_CTRLR0_SLV_OE_Pos            (10UL)                    /*!< SLV_OE (Bit 10)                                        */
#define SPIS_CTRLR0_SLV_OE_Msk            (0x400UL)                 /*!< SLV_OE (Bitfield-Mask: 0x01)                           */
#define SPIS_CTRLR0_TMOD_Pos              (8UL)                     /*!< TMOD (Bit 8)                                           */
#define SPIS_CTRLR0_TMOD_Msk              (0x300UL)                 /*!< TMOD (Bitfield-Mask: 0x03)                             */
#define SPIS_CTRLR0_SCPOL_Pos             (7UL)                     /*!< SCPOL (Bit 7)                                          */
#define SPIS_CTRLR0_SCPOL_Msk             (0x80UL)                  /*!< SCPOL (Bitfield-Mask: 0x01)                            */
#define SPIS_CTRLR0_SCPH_Pos              (6UL)                     /*!< SCPH (Bit 6)                                           */
#define SPIS_CTRLR0_SCPH_Msk              (0x40UL)                  /*!< SCPH (Bitfield-Mask: 0x01)                             */
#define SPIS_CTRLR0_FRF_Pos               (4UL)                     /*!< FRF (Bit 4)                                            */
#define SPIS_CTRLR0_FRF_Msk               (0x30UL)                  /*!< FRF (Bitfield-Mask: 0x03)                              */
#define SPIS_CTRLR0_DFS_Pos               (0UL)                     /*!< DFS (Bit 0)                                            */
#define SPIS_CTRLR0_DFS_Msk               (0xfUL)                   /*!< DFS (Bitfield-Mask: 0x0f)                              */
/* ========================================================  SSIENR  ========================================================== */
#define SPIS_SSIENR_NCS_MODE_Pos          (4UL)                     /*!< NCS_MODE (Bit 4)                                       */
#define SPIS_SSIENR_NCS_MODE_Msk          (0x30UL)                  /*!< NCS_MODE (Bitfield-Mask: 0x03)                         */
#define SPIS_SSIENR_FRX_MODE_Pos          (3UL)                     /*!< FRX_MODE (Bit 3)                                       */
#define SPIS_SSIENR_FRX_MODE_Msk          (0x8UL)                   /*!< FRX_MODE (Bitfield-Mask: 0x01)                         */
#define SPIS_SSIENR_FIFO_FEN_Pos          (2UL)                     /*!< FIFO_FEN (Bit 2)                                       */
#define SPIS_SSIENR_FIFO_FEN_Msk          (0x4UL)                   /*!< FIFO_FEN (Bitfield-Mask: 0x01)                         */
#define SPIS_SSIENR_MODE_3WIRE_Pos        (1UL)                     /*!< MODE_3WIRE (Bit 1)                                     */
#define SPIS_SSIENR_MODE_3WIRE_Msk        (0x2UL)                   /*!< MODE_3WIRE (Bitfield-Mask: 0x01)                       */
#define SPIS_SSIENR_SSI_EN_Pos            (0UL)                     /*!< SSI_EN (Bit 0)                                         */
#define SPIS_SSIENR_SSI_EN_Msk            (0x1UL)                   /*!< SSI_EN (Bitfield-Mask: 0x01)                           */
/* ========================================================  TXFTLR  ========================================================== */
#define SPIS_TXFTLR_TFT_Pos               (0UL)                     /*!< TFT (Bit 0)                                            */
#define SPIS_TXFTLR_TFT_Msk               (0xffUL)                  /*!< TFT (Bitfield-Mask: 0xff)                              */
/* ========================================================  RXFTLR  ========================================================== */
#define SPIS_RXFTLR_RFT_Pos               (0UL)                     /*!< RFT (Bit 0)                                            */
#define SPIS_RXFTLR_RFT_Msk               (0xffUL)                  /*!< RFT (Bitfield-Mask: 0xff)                              */
/* =========================================================  TXFLR  ========================================================== */
#define SPIS_TXFLR_TXTFL_Pos              (0UL)                     /*!< TXTFL (Bit 0)                                          */
#define SPIS_TXFLR_TXTFL_Msk              (0x1ffUL)                 /*!< TXTFL (Bitfield-Mask: 0x1ff)                           */
/* =========================================================  RXFLR  ========================================================== */
#define SPIS_RXFLR_RXTFL_Pos              (0UL)                     /*!< RXTFL (Bit 0)                                          */
#define SPIS_RXFLR_RXTFL_Msk              (0x1ffUL)                 /*!< RXTFL (Bitfield-Mask: 0x1ff)                           */
/* ==========================================================  SR  ============================================================ */
#define SPIS_SR_DCOL_Pos                  (6UL)                     /*!< DCOL (Bit 6)                                           */
#define SPIS_SR_DCOL_Msk                  (0x40UL)                  /*!< DCOL (Bitfield-Mask: 0x01)                             */
#define SPIS_SR_TXE_Pos                   (5UL)                     /*!< TXE (Bit 5)                                            */
#define SPIS_SR_TXE_Msk                   (0x20UL)                  /*!< TXE (Bitfield-Mask: 0x01)                              */
#define SPIS_SR_RFF_Pos                   (4UL)                     /*!< RFF (Bit 4)                                            */
#define SPIS_SR_RFF_Msk                   (0x10UL)                  /*!< RFF (Bitfield-Mask: 0x01)                              */
#define SPIS_SR_RFNE_Pos                  (3UL)                     /*!< RFNE (Bit 3)                                           */
#define SPIS_SR_RFNE_Msk                  (0x8UL)                   /*!< RFNE (Bitfield-Mask: 0x01)                             */
#define SPIS_SR_TFE_Pos                   (2UL)                     /*!< TFE (Bit 2)                                            */
#define SPIS_SR_TFE_Msk                   (0x4UL)                   /*!< TFE (Bitfield-Mask: 0x01)                              */
#define SPIS_SR_TFNF_Pos                  (1UL)                     /*!< TFNF (Bit 1)                                           */
#define SPIS_SR_TFNF_Msk                  (0x2UL)                   /*!< TFNF (Bitfield-Mask: 0x01)                             */
#define SPIS_SR_BUSY_Pos                  (0UL)                     /*!< BUSY (Bit 0)                                           */
#define SPIS_SR_BUSY_Msk                  (0x1UL)                   /*!< BUSY (Bitfield-Mask: 0x01)                             */
/* ==========================================================  IMR  =========================================================== */
#define SPIS_IMR_RXFIM_Pos                (4UL)                     /*!< RXFIM (Bit 4)                                          */
#define SPIS_IMR_RXFIM_Msk                (0x10UL)                  /*!< RXFIM (Bitfield-Mask: 0x01)                            */
#define SPIS_IMR_RXOIM_Pos                (3UL)                     /*!< RXOIM (Bit 3)                                          */
#define SPIS_IMR_RXOIM_Msk                (0x8UL)                   /*!< RXOIM (Bitfield-Mask: 0x01)                            */
#define SPIS_IMR_RXUIM_Pos                (2UL)                     /*!< RXUIM (Bit 2)                                          */
#define SPIS_IMR_RXUIM_Msk                (0x4UL)                   /*!< RXUIM (Bitfield-Mask: 0x01)                            */
#define SPIS_IMR_TXOIM_Pos                (1UL)                     /*!< TXOIM (Bit 1)                                          */
#define SPIS_IMR_TXOIM_Msk                (0x2UL)                   /*!< TXOIM (Bitfield-Mask: 0x01)                            */
#define SPIS_IMR_TXEIM_Pos                (0UL)                     /*!< TXEIM (Bit 0)                                          */
#define SPIS_IMR_TXEIM_Msk                (0x1UL)                   /*!< TXEIM (Bitfield-Mask: 0x01)                            */
/* ==========================================================  ISR  =========================================================== */
#define SPIS_ISR_RXFIS_Pos                (4UL)                     /*!< RXFIS (Bit 4)                                          */
#define SPIS_ISR_RXFIS_Msk                (0x10UL)                  /*!< RXFIS (Bitfield-Mask: 0x01)                            */
#define SPIS_ISR_RXOIS_Pos                (3UL)                     /*!< RXOIS (Bit 3)                                          */
#define SPIS_ISR_RXOIS_Msk                (0x8UL)                   /*!< RXOIS (Bitfield-Mask: 0x01)                            */
#define SPIS_ISR_RXUIS_Pos                (2UL)                     /*!< RXUIS (Bit 2)                                          */
#define SPIS_ISR_RXUIS_Msk                (0x4UL)                   /*!< RXUIS (Bitfield-Mask: 0x01)                            */
#define SPIS_ISR_TXOIS_Pos                (1UL)                     /*!< TXOIS (Bit 1)                                          */
#define SPIS_ISR_TXOIS_Msk                (0x2UL)                   /*!< TXOIS (Bitfield-Mask: 0x01)                            */
#define SPIS_ISR_TXEIS_Pos                (0UL)                     /*!< TXEIS (Bit 0)                                          */
#define SPIS_ISR_TXEIS_Msk                (0x1UL)                   /*!< TXEIS (Bitfield-Mask: 0x01)                            */
/* ==========================================================  ICR  =========================================================== */
#define SPIS_ICR_ICR_Pos                  (0UL)                     /*!< ICR (Bit 0)                                            */
#define SPIS_ICR_ICR_Msk                  (0x1UL)                   /*!< ICR (Bitfield-Mask: 0x01)                              */
/* =========================================================  DR16  =========================================================== */
#define SPIS_DR16_DR_Pos                  (0UL)                     /*!< DR (Bit 0)                                             */
#define SPIS_DR16_DR_Msk                  (0xffffUL)                /*!< DR (Bitfield-Mask: 0xffff)                             */


/* ============================================================================================================================ */
/* ================                                           TIMER                                           ================= */
/* ============================================================================================================================ */

/* ===================================================  TIMER0_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER0_LOAD_COUNT_TIMER0_LOAD_COUNT_Pos           (0UL)       /*!< TIMER0_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER0_LOAD_COUNT_TIMER0_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER0_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER0_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER0_CURRENT_VALUE_TIMER0_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER0_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER0_CURRENT_VALUE_TIMER0_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER0_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER0_CONTROL_REG  ==================================================== */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_0N100PWM_EN_Pos         (4UL)       /*!< TIMER0_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER0_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_PWM_Pos                 (3UL)       /*!< TIMER0_PWM (Bit 3)                             */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_PWM_Msk                 (0x8UL)     /*!< TIMER0_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER0_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER0_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_MODE_Pos                (1UL)       /*!< TIMER0_MODE (Bit 1)                            */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_MODE_Msk                (0x2UL)     /*!< TIMER0_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_ENABLE_Pos              (0UL)       /*!< TIMER0_ENABLE (Bit 0)                          */
#define TIMER_TIMER0_CONTROL_REG_TIMER0_ENABLE_Msk              (0x1UL)     /*!< TIMER0_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER0_EOI  ======================================================== */
#define TIMER_TIMER0_EOI_TIMER0_EOI_Pos                         (0UL)       /*!< TIMER0_EOI (Bit 0)                             */
#define TIMER_TIMER0_EOI_TIMER0_EOI_Msk                         (0x1UL)     /*!< TIMER0_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER0_INT_STATUS  ==================================================== */
#define TIMER_TIMER0_INT_STATUS_TIMER0_INT_STATUS_Pos           (0UL)       /*!< TIMER0_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER0_INT_STATUS_TIMER0_INT_STATUS_Msk           (0x1UL)     /*!< TIMER0_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER1_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER1_LOAD_COUNT_TIMER1_LOAD_COUNT_Pos           (0UL)       /*!< TIMER1_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER1_LOAD_COUNT_TIMER1_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER1_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER1_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER1_CURRENT_VALUE_TIMER1_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER1_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER1_CURRENT_VALUE_TIMER1_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER1_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER1_CONTROL_REG  ==================================================== */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_0N100PWM_EN_Pos         (4UL)       /*!< TIMER1_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER1_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_PWM_Pos                 (3UL)       /*!< TIMER1_PWM (Bit 3)                             */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_PWM_Msk                 (0x8UL)     /*!< TIMER1_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER1_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER1_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_MODE_Pos                (1UL)       /*!< TIMER1_MODE (Bit 1)                            */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_MODE_Msk                (0x2UL)     /*!< TIMER1_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_ENABLE_Pos              (0UL)       /*!< TIMER1_ENABLE (Bit 0)                          */
#define TIMER_TIMER1_CONTROL_REG_TIMER1_ENABLE_Msk              (0x1UL)     /*!< TIMER1_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER1_EOI  ======================================================== */
#define TIMER_TIMER1_EOI_TIMER1_EOI_Pos                         (0UL)       /*!< TIMER1_EOI (Bit 0)                             */
#define TIMER_TIMER1_EOI_TIMER1_EOI_Msk                         (0x1UL)     /*!< TIMER1_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER1_INT_STATUS  ==================================================== */
#define TIMER_TIMER1_INT_STATUS_TIMER1_INT_STATUS_Pos           (0UL)       /*!< TIMER1_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER1_INT_STATUS_TIMER1_INT_STATUS_Msk           (0x1UL)     /*!< TIMER1_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER2_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER2_LOAD_COUNT_TIMER2_LOAD_COUNT_Pos           (0UL)       /*!< TIMER2_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER2_LOAD_COUNT_TIMER2_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER2_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER2_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER2_CURRENT_VALUE_TIMER2_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER2_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER2_CURRENT_VALUE_TIMER2_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER2_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER2_CONTROL_REG  ==================================================== */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_0N100PWM_EN_Pos         (4UL)       /*!< TIMER2_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER2_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_PWM_Pos                 (3UL)       /*!< TIMER2_PWM (Bit 3)                             */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_PWM_Msk                 (0x8UL)     /*!< TIMER2_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER2_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER2_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_MODE_Pos                (1UL)       /*!< TIMER2_MODE (Bit 1)                            */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_MODE_Msk                (0x2UL)     /*!< TIMER2_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_ENABLE_Pos              (0UL)       /*!< TIMER2_ENABLE (Bit 0)                          */
#define TIMER_TIMER2_CONTROL_REG_TIMER2_ENABLE_Msk              (0x1UL)     /*!< TIMER2_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER2_EOI  ======================================================== */
#define TIMER_TIMER2_EOI_TIMER2_EOI_Pos                         (0UL)       /*!< TIMER2_EOI (Bit 0)                             */
#define TIMER_TIMER2_EOI_TIMER2_EOI_Msk                         (0x1UL)     /*!< TIMER2_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER2_INT_STATUS  ==================================================== */
#define TIMER_TIMER2_INT_STATUS_TIMER2_INT_STATUS_Pos           (0UL)       /*!< TIMER2_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER2_INT_STATUS_TIMER2_INT_STATUS_Msk           (0x1UL)     /*!< TIMER2_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER3_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER3_LOAD_COUNT_TIMER3_LOAD_COUNT_Pos           (0UL)       /*!< TIMER3_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER3_LOAD_COUNT_TIMER3_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER3_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER3_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER3_CURRENT_VALUE_TIMER3_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER3_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER3_CURRENT_VALUE_TIMER3_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER3_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER3_CONTROL_REG  ==================================================== */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_0N100PWM_EN_Pos         (4UL)       /*!< TIMER3_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER3_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_PWM_Pos                 (3UL)       /*!< TIMER3_PWM (Bit 3)                             */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_PWM_Msk                 (0x8UL)     /*!< TIMER3_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER3_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER3_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_MODE_Pos                (1UL)       /*!< TIMER3_MODE (Bit 1)                            */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_MODE_Msk                (0x2UL)     /*!< TIMER3_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_ENABLE_Pos              (0UL)       /*!< TIMER3_ENABLE (Bit 0)                          */
#define TIMER_TIMER3_CONTROL_REG_TIMER3_ENABLE_Msk              (0x1UL)     /*!< TIMER3_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER3_EOI  ======================================================== */
#define TIMER_TIMER3_EOI_TIMER3_EOI_Pos                         (0UL)       /*!< TIMER3_EOI (Bit 0)                             */
#define TIMER_TIMER3_EOI_TIMER3_EOI_Msk                         (0x1UL)     /*!< TIMER3_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER3_INT_STATUS  ==================================================== */
#define TIMER_TIMER3_INT_STATUS_TIMER3_INT_STATUS_Pos           (0UL)       /*!< TIMER3_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER3_INT_STATUS_TIMER3_INT_STATUS_Msk           (0x1UL)     /*!< TIMER3_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER4_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER4_LOAD_COUNT_TIMER4_LOAD_COUNT_Pos           (0UL)       /*!< TIMER4_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER4_LOAD_COUNT_TIMER4_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER4_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER4_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER4_CURRENT_VALUE_TIMER4_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER4_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER4_CURRENT_VALUE_TIMER4_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER4_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER4_CONTROL_REG  ==================================================== */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_0N100PWM_EN_Pos         (4UL)       /*!< TIMER4_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER4_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_PWM_Pos                 (3UL)       /*!< TIMER4_PWM (Bit 3)                             */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_PWM_Msk                 (0x8UL)     /*!< TIMER4_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER4_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER4_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_MODE_Pos                (1UL)       /*!< TIMER4_MODE (Bit 1)                            */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_MODE_Msk                (0x2UL)     /*!< TIMER4_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_ENABLE_Pos              (0UL)       /*!< TIMER4_ENABLE (Bit 0)                          */
#define TIMER_TIMER4_CONTROL_REG_TIMER4_ENABLE_Msk              (0x1UL)     /*!< TIMER4_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER4_EOI  ======================================================== */
#define TIMER_TIMER4_EOI_TIMER4_EOI_Pos                         (0UL)       /*!< TIMER4_EOI (Bit 0)                             */
#define TIMER_TIMER4_EOI_TIMER4_EOI_Msk                         (0x1UL)     /*!< TIMER4_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER4_INT_STATUS  ==================================================== */
#define TIMER_TIMER4_INT_STATUS_TIMER4_INT_STATUS_Pos           (0UL)       /*!< TIMER4_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER4_INT_STATUS_TIMER4_INT_STATUS_Msk           (0x1UL)     /*!< TIMER4_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER5_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER5_LOAD_COUNT_TIMER5_LOAD_COUNT_Pos           (0UL)       /*!< TIMER5_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER5_LOAD_COUNT_TIMER5_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER5_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER5_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER5_CURRENT_VALUE_TIMER5_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER5_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER5_CURRENT_VALUE_TIMER5_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER5_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER5_CONTROL_REG  ==================================================== */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_0N100PWM_EN_Pos         (4UL)       /*!< TIMER5_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER5_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_PWM_Pos                 (3UL)       /*!< TIMER5_PWM (Bit 3)                             */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_PWM_Msk                 (0x8UL)     /*!< TIMER5_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER5_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER5_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_MODE_Pos                (1UL)       /*!< TIMER5_MODE (Bit 1)                            */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_MODE_Msk                (0x2UL)     /*!< TIMER5_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_ENABLE_Pos              (0UL)       /*!< TIMER5_ENABLE (Bit 0)                          */
#define TIMER_TIMER5_CONTROL_REG_TIMER5_ENABLE_Msk              (0x1UL)     /*!< TIMER5_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER5_EOI  ======================================================== */
#define TIMER_TIMER5_EOI_TIMER5_EOI_Pos                         (0UL)       /*!< TIMER5_EOI (Bit 0)                             */
#define TIMER_TIMER5_EOI_TIMER5_EOI_Msk                         (0x1UL)     /*!< TIMER5_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER5_INT_STATUS  ==================================================== */
#define TIMER_TIMER5_INT_STATUS_TIMER5_INT_STATUS_Pos           (0UL)       /*!< TIMER5_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER5_INT_STATUS_TIMER5_INT_STATUS_Msk           (0x1UL)     /*!< TIMER5_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER6_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER6_LOAD_COUNT_TIMER6_LOAD_COUNT_Pos           (0UL)       /*!< TIMER6_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER6_LOAD_COUNT_TIMER6_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER6_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER6_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER6_CURRENT_VALUE_TIMER6_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER6_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER6_CURRENT_VALUE_TIMER6_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER6_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER6_CONTROL_REG  ==================================================== */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_0N100PWM_EN_Pos         (4UL)       /*!< TIMER6_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER6_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_PWM_Pos                 (3UL)       /*!< TIMER6_PWM (Bit 3)                             */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_PWM_Msk                 (0x8UL)     /*!< TIMER6_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER6_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER6_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_MODE_Pos                (1UL)       /*!< TIMER6_MODE (Bit 1)                            */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_MODE_Msk                (0x2UL)     /*!< TIMER6_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_ENABLE_Pos              (0UL)       /*!< TIMER6_ENABLE (Bit 0)                          */
#define TIMER_TIMER6_CONTROL_REG_TIMER6_ENABLE_Msk              (0x1UL)     /*!< TIMER6_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER6_EOI  ======================================================== */
#define TIMER_TIMER6_EOI_TIMER6_EOI_Pos                         (0UL)       /*!< TIMER6_EOI (Bit 0)                             */
#define TIMER_TIMER6_EOI_TIMER6_EOI_Msk                         (0x1UL)     /*!< TIMER6_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER6_INT_STATUS  ==================================================== */
#define TIMER_TIMER6_INT_STATUS_TIMER6_INT_STATUS_Pos           (0UL)       /*!< TIMER6_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER6_INT_STATUS_TIMER6_INT_STATUS_Msk           (0x1UL)     /*!< TIMER6_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMER7_LOAD_COUNT  ==================================================== */
#define TIMER_TIMER7_LOAD_COUNT_TIMER7_LOAD_COUNT_Pos           (0UL)       /*!< TIMER7_LOAD_COUNT (Bit 0)                      */
#define TIMER_TIMER7_LOAD_COUNT_TIMER7_LOAD_COUNT_Msk           (0xffffUL)  /*!< TIMER7_LOAD_COUNT (Bitfield-Mask: 0xffff)      */
/* =================================================  TIMER7_CURRENT_VALUE  =================================================== */
#define TIMER_TIMER7_CURRENT_VALUE_TIMER7_CURRENT_VALUE_Pos     (0UL)       /*!< TIMER7_CURRENT_VALUE (Bit 0)                   */
#define TIMER_TIMER7_CURRENT_VALUE_TIMER7_CURRENT_VALUE_Msk     (0xffffUL)  /*!< TIMER7_CURRENT_VALUE (Bitfield-Mask: 0xffff)   */
/* ==================================================  TIMER7_CONTROL_REG  ==================================================== */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_0N100PWM_EN_Pos         (4UL)       /*!< TIMER7_0N100PWM_EN (Bit 4)                     */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_0N100PWM_EN_Msk         (0x10UL)    /*!< TIMER7_0N100PWM_EN (Bitfield-Mask: 0x01)       */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_PWM_Pos                 (3UL)       /*!< TIMER7_PWM (Bit 3)                             */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_PWM_Msk                 (0x8UL)     /*!< TIMER7_PWM (Bitfield-Mask: 0x01)               */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_INTERRUPT_MASK_Pos      (2UL)       /*!< TIMER7_INTERRUPT_MASK (Bit 2)                  */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_INTERRUPT_MASK_Msk      (0x4UL)     /*!< TIMER7_INTERRUPT_MASK (Bitfield-Mask: 0x01)    */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_MODE_Pos                (1UL)       /*!< TIMER7_MODE (Bit 1)                            */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_MODE_Msk                (0x2UL)     /*!< TIMER7_MODE (Bitfield-Mask: 0x01)              */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_ENABLE_Pos              (0UL)       /*!< TIMER7_ENABLE (Bit 0)                          */
#define TIMER_TIMER7_CONTROL_REG_TIMER7_ENABLE_Msk              (0x1UL)     /*!< TIMER7_ENABLE (Bitfield-Mask: 0x01)            */
/* ======================================================  TIMER7_EOI  ======================================================== */
#define TIMER_TIMER7_EOI_TIMER7_EOI_Pos                         (0UL)       /*!< TIMER7_EOI (Bit 0)                             */
#define TIMER_TIMER7_EOI_TIMER7_EOI_Msk                         (0x1UL)     /*!< TIMER7_EOI (Bitfield-Mask: 0x01)               */
/* ===================================================  TIMER7_INT_STATUS  ==================================================== */
#define TIMER_TIMER7_INT_STATUS_TIMER7_INT_STATUS_Pos           (0UL)       /*!< TIMER7_INT_STATUS (Bit 0)                      */
#define TIMER_TIMER7_INT_STATUS_TIMER7_INT_STATUS_Msk           (0x1UL)     /*!< TIMER7_INT_STATUS (Bitfield-Mask: 0x01)        */
/* ===================================================  TIMERS_INT_STATUS  ==================================================== */
#define TIMER_TIMERS_INT_STATUS_TIMERS_INT_STATUS_Pos           (0UL)       /*!< TIMERS_INT_STATUS (Bit 0)                      */
#define TIMER_TIMERS_INT_STATUS_TIMERS_INT_STATUS_Msk           (0xffUL)    /*!< TIMERS_INT_STATUS (Bitfield-Mask: 0xff)        */
/* ======================================================  TIMERS_EOI  ======================================================== */
#define TIMER_TIMERS_EOI_TIMERS_EOI_Pos                         (0UL)       /*!< TIMERS_EOI (Bit 0)                             */
#define TIMER_TIMERS_EOI_TIMERS_EOI_Msk                         (0xffUL)    /*!< TIMERS_EOI (Bitfield-Mask: 0xff)               */
/* =================================================  TIMERS_RAW_INT_STATUS  ================================================== */
#define TIMER_TIMERS_RAW_INT_STATUS_TIMERS_RAW_INT_STATUS_Pos   (0UL)       /*!< TIMERS_RAW_INT_STATUS (Bit 0)                  */
#define TIMER_TIMERS_RAW_INT_STATUS_TIMERS_RAW_INT_STATUS_Msk   (0xffUL)    /*!< TIMERS_RAW_INT_STATUS (Bitfield-Mask: 0xff)    */
/* ==================================================  TIMER0_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER0_LOAD_COUNT2_TIMER0_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER0_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER0_LOAD_COUNT2_TIMER0_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER0_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER1_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER1_LOAD_COUNT2_TIMER1_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER1_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER1_LOAD_COUNT2_TIMER1_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER1_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER2_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER2_LOAD_COUNT2_TIMER2_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER2_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER2_LOAD_COUNT2_TIMER2_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER2_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER3_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER3_LOAD_COUNT2_TIMER3_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER3_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER3_LOAD_COUNT2_TIMER3_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER3_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER4_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER4_LOAD_COUNT2_TIMER4_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER4_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER4_LOAD_COUNT2_TIMER4_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER4_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER5_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER5_LOAD_COUNT2_TIMER5_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER5_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER5_LOAD_COUNT2_TIMER5_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER5_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER6_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER6_LOAD_COUNT2_TIMER6_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER6_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER6_LOAD_COUNT2_TIMER6_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER6_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */
/* ==================================================  TIMER7_LOAD_COUNT2  ==================================================== */
#define TIMER_TIMER7_LOAD_COUNT2_TIMER7_LOAD_COUNT2_Pos         (0UL)       /*!< TIMER7_LOAD_COUNT2 (Bit 0)                     */
#define TIMER_TIMER7_LOAD_COUNT2_TIMER7_LOAD_COUNT2_Msk         (0xffffUL)  /*!< TIMER7_LOAD_COUNT2 (Bitfield-Mask: 0xffff)     */


/* ============================================================================================================================ */
/* ================                                        ANA_BIAS_EN                                        ================= */
/* ============================================================================================================================ */

/* =======================================================  RF_LDO_EN  ======================================================== */
#define ANA_BIAS_EN_RF_LDO_EN_DA_BG_EN_Pos              (9UL)           /*!< DA_BG_EN (Bit 9)                                   */
#define ANA_BIAS_EN_RF_LDO_EN_DA_BG_EN_Msk              (0x200UL)       /*!< DA_BG_EN (Bitfield-Mask: 0x01)                     */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_ADDA_EN_Pos        (8UL)           /*!< DA_LDO_ADDA_EN (Bit 8)                             */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_ADDA_EN_Msk        (0x100UL)       /*!< DA_LDO_ADDA_EN (Bitfield-Mask: 0x01)               */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_ABB_EN_Pos      (7UL)           /*!< DA_LDO_RX_ABB_EN (Bit 7)                           */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_ABB_EN_Msk      (0x80UL)        /*!< DA_LDO_RX_ABB_EN (Bitfield-Mask: 0x01)             */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_LNA_EN_Pos      (6UL)           /*!< DA_LDO_RX_LNA_EN (Bit 6)                           */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_LNA_EN_Msk      (0x40UL)        /*!< DA_LDO_RX_LNA_EN (Bitfield-Mask: 0x01)             */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_LO_EN_Pos       (5UL)           /*!< DA_LDO_RX_LO_EN (Bit 5)                            */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_RX_LO_EN_Msk       (0x20UL)        /*!< DA_LDO_RX_LO_EN (Bitfield-Mask: 0x01)              */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_EN_Pos          (4UL)           /*!< DA_LDO_SX_EN (Bit 4)                               */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_EN_Msk          (0x10UL)        /*!< DA_LDO_SX_EN (Bitfield-Mask: 0x01)                 */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_VCO_EN_Pos      (3UL)           /*!< DA_LDO_SX_VCO_EN (Bit 3)                           */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_VCO_EN_Msk      (0x8UL)         /*!< DA_LDO_SX_VCO_EN (Bitfield-Mask: 0x01)             */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_VCO_FC_EN_Pos   (2UL)           /*!< DA_LDO_SX_VCO_FC_EN (Bit 2)                        */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_SX_VCO_FC_EN_Msk   (0x4UL)         /*!< DA_LDO_SX_VCO_FC_EN (Bitfield-Mask: 0x01)          */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_TX_PA_EN_Pos       (1UL)           /*!< DA_LDO_TX_PA_EN (Bit 1)                            */
#define ANA_BIAS_EN_RF_LDO_EN_DA_LDO_TX_PA_EN_Msk       (0x2UL)         /*!< DA_LDO_TX_PA_EN (Bitfield-Mask: 0x01)              */
#define ANA_BIAS_EN_RF_LDO_EN_DA_RX_ADC_VREF_EN_Pos     (0UL)           /*!< DA_RX_ADC_VREF_EN (Bit 0)                          */
#define ANA_BIAS_EN_RF_LDO_EN_DA_RX_ADC_VREF_EN_Msk     (0x1UL)         /*!< DA_RX_ADC_VREF_EN (Bitfield-Mask: 0x01)            */
/* ======================================================  RF_LDO_CFG  ======================================================== */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_BG_VTRIM_Pos          (27UL)          /*!< RG_BG_VTRIM (Bit 27)                               */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_BG_VTRIM_Msk          (0x78000000UL)  /*!< RG_BG_VTRIM (Bitfield-Mask: 0x0f)                  */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_ABB_VC_Pos     (23UL)          /*!< RG_LDO_RX_ABB_VC (Bit 23)                          */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_ABB_VC_Msk     (0x7800000UL)   /*!< RG_LDO_RX_ABB_VC (Bitfield-Mask: 0x0f)             */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_LNA_VC_Pos     (19UL)          /*!< RG_LDO_RX_LNA_VC (Bit 19)                          */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_LNA_VC_Msk     (0x780000UL)    /*!< RG_LDO_RX_LNA_VC (Bitfield-Mask: 0x0f)             */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_LO_VC_Pos      (15UL)          /*!< RG_LDO_RX_LO_VC (Bit 15)                           */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_RX_LO_VC_Msk      (0x78000UL)     /*!< RG_LDO_RX_LO_VC (Bitfield-Mask: 0x0f)              */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_SX_VCO_VC_Pos     (11UL)          /*!< RG_LDO_SX_VCO_VC (Bit 11)                          */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_SX_VCO_VC_Msk     (0x7800UL)      /*!< RG_LDO_SX_VCO_VC (Bitfield-Mask: 0x0f)             */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_SX_VC_Pos         (7UL)           /*!< RG_LDO_SX_VC (Bit 7)                               */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_SX_VC_Msk         (0x780UL)       /*!< RG_LDO_SX_VC (Bitfield-Mask: 0x0f)                 */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_TX_PA_PWR_SEL_Pos (6UL)           /*!< RG_LDO_TX_PA_PWR_SEL (Bit 6)                       */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_TX_PA_PWR_SEL_Msk (0x40UL)        /*!< RG_LDO_TX_PA_PWR_SEL (Bitfield-Mask: 0x01)         */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_TX_PA_VC_Pos      (0UL)           /*!< RG_LDO_TX_PA_VC (Bit 0)                            */
#define ANA_BIAS_EN_RF_LDO_CFG_RG_LDO_TX_PA_VC_Msk      (0x3fUL)        /*!< RG_LDO_TX_PA_VC (Bitfield-Mask: 0x3f)              */


/* ============================================================================================================================ */
/* ================                                         ANA_TEST                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  TEST_CTRL  ======================================================== */
#define ANA_TEST_TEST_CTRL_RG_BG_TEST_EN_Pos        (10UL)              /*!< RG_BG_TEST_EN (Bit 10)                             */
#define ANA_TEST_TEST_CTRL_RG_BG_TEST_EN_Msk        (0x400UL)           /*!< RG_BG_TEST_EN (Bitfield-Mask: 0x01)                */
#define ANA_TEST_TEST_CTRL_RG_BG_AON_TEST_EN_Pos    (9UL)               /*!< RG_BG_AON_TEST_EN (Bit 9)                          */
#define ANA_TEST_TEST_CTRL_RG_BG_AON_TEST_EN_Msk    (0x200UL)           /*!< RG_BG_AON_TEST_EN (Bitfield-Mask: 0x01)            */
#define ANA_TEST_TEST_CTRL_RG_TEST_DC_EN_Pos        (8UL)               /*!< RG_TEST_DC_EN (Bit 8)                              */
#define ANA_TEST_TEST_CTRL_RG_TEST_DC_EN_Msk        (0x100UL)           /*!< RG_TEST_DC_EN (Bitfield-Mask: 0x01)                */
#define ANA_TEST_TEST_CTRL_RG_TEST_DC_SEL_Pos       (4UL)               /*!< RG_TEST_DC_SEL (Bit 4)                             */
#define ANA_TEST_TEST_CTRL_RG_TEST_DC_SEL_Msk       (0xf0UL)            /*!< RG_TEST_DC_SEL (Bitfield-Mask: 0x0f)               */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOI_BQ_EN_Pos    (3UL)               /*!< RG_TEST_VOI_BQ_EN (Bit 3)                          */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOI_BQ_EN_Msk    (0x8UL)             /*!< RG_TEST_VOI_BQ_EN (Bitfield-Mask: 0x01)            */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOQ_BQ_EN_Pos    (2UL)               /*!< RG_TEST_VOQ_BQ_EN (Bit 2)                          */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOQ_BQ_EN_Msk    (0x4UL)             /*!< RG_TEST_VOQ_BQ_EN (Bitfield-Mask: 0x01)            */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOI_TIA_EN_Pos   (1UL)               /*!< RG_TEST_VOI_TIA_EN (Bit 1)                         */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOI_TIA_EN_Msk   (0x2UL)             /*!< RG_TEST_VOI_TIA_EN (Bitfield-Mask: 0x01)           */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOQ_TIA_EN_Pos   (0UL)               /*!< RG_TEST_VOQ_TIA_EN (Bit 0)                         */
#define ANA_TEST_TEST_CTRL_RG_TEST_VOQ_TIA_EN_Msk   (0x1UL)             /*!< RG_TEST_VOQ_TIA_EN (Bitfield-Mask: 0x01)           */

/** @} */ /* End of group PosMask_peripherals */


/* ============================================================================================================================ */
/* ================                           Enumerated Values Peripheral Section                            ================= */
/* ============================================================================================================================ */


/** @addtogroup EnumValue_peripherals
  * @{
  */



/* ============================================================================================================================ */
/* ================                                         SYS_CTRL                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  REVISION  ========================================================= */
/* =======================================================  SYS_RESET  ======================================================== */
/* ======================================================  SYS_STATUS  ======================================================== */
/* ======================================================  LOCKUP_CTRL  ======================================================= */
/* ======================================================  SYS_CLKSEL  ======================================================== */
/* ===================================================  PWMTT_CLK_SYSSEL  ===================================================== */
/* =====================================================  PWMTT_CLK_SEL  ====================================================== */
/* ======================================================  PWM_OUT_SEL  ======================================================= */
/* =======================================================  BIST_CTRL  ======================================================== */
/* ======================================================  BIST_STATE  ======================================================== */
/* ===================================================  BIST_STATE_NORST  ===================================================== */
/* =======================================================  OTP_CTRL  ========================================================= */
/* =======================================================  OTP_PADDR  ======================================================== */
/* =======================================================  OTP_PDIN  ========================================================= */
/* =======================================================  OTP_PDOUT  ======================================================== */
/* =====================================================  OTP_PRG_STATE  ====================================================== */
/* =====================================================  OTP_PRG_CFG0  ======================================================= */
/* =====================================================  OTP_PRG_CFG1  ======================================================= */
/* ======================================================  CLKCAL_CTRL  ======================================================= */
/* =====================================================  CLKCAL_CLKSEL  ====================================================== */
/* ======================================================  CLKCAL_CNT0  ======================================================= */
/* ======================================================  CLKCAL_CNT1  ======================================================= */
/* ======================================================  SPIS0_CTRL  ======================================================== */
/* ========================================================  AON_RTC  ========================================================= */
/* ======================================================  AON_RTC_TO  ======================================================== */
/* ======================================================  AON_RTC_IRQ  ======================================================= */
/* =====================================================  LVD_CTRL_DIG  ======================================================= */
/* =====================================================  LVD_CTRL_ANA  ======================================================= */
/* ========================================================  WDT_SET  ========================================================= */
/* ========================================================  WDT_CFG  ========================================================= */
/* ======================================================  WDT_STATUS  ======================================================== */
/* ========================================================  SDMA_EN  ========================================================= */
/* =================================================  SDMA_TASK_TABLE_ADDR  =================================================== */
/* ======================================================  SDMA_ACTION  ======================================================= */
/* =====================================================  SDMA_TASK_VAL  ====================================================== */
/* ===================================================  SDMA_TASK_STATUS  ===================================================== */
/* ====================================================  SDMA_INT_STATUS  ===================================================== */
/* ====================================================  SDMA_INT_CLEAR  ====================================================== */


/* ============================================================================================================================ */
/* ================                                        GPIO_INOUT                                         ================= */
/* ============================================================================================================================ */

/* ====================================================  GPIO_FILT_CTRL  ====================================================== */
/* ========================================================  GPIO_I  ========================================================== */
/* ========================================================  GPIO_OE  ========================================================= */
/* ========================================================  GPIO_O  ========================================================== */
/* ======================================================  GPIO_O_SET  ======================================================== */
/* ======================================================  GPIO_O_CLR  ======================================================== */


/* ============================================================================================================================ */
/* ================                                         GPIO_INTR                                         ================= */
/* ============================================================================================================================ */

/* ========================================================  GPIO_IE  ========================================================= */
/* ========================================================  GPIO_IS  ========================================================= */
/* =======================================================  GPIO_MIS  ========================================================= */
/* ======================================================  GPIO_IT_HI  ======================================================== */
/* ======================================================  GPIO_IT_LO  ======================================================== */
/* =====================================================  GPIO_IT_PEDGE  ====================================================== */
/* =====================================================  GPIO_IT_NEDGE  ====================================================== */


/* ============================================================================================================================ */
/* ================                                         GPIO_ATF                                          ================= */
/* ============================================================================================================================ */

/* ======================================================  GPIO_CFG_0  ======================================================== */
/* ======================================================  GPIO_CFG_1  ======================================================== */
/* ======================================================  GPIO_CFG_2  ======================================================== */
/* ======================================================  GPIO_CFG_3  ======================================================== */
/* ======================================================  GPIO_CFG_4  ======================================================== */
/* ======================================================  GPIO_CFG_5  ======================================================== */


/* ============================================================================================================================ */
/* ================                                         ADC_ANA                                         ================= */
/* ============================================================================================================================ */

/* =======================================================  ADC_EN  ========================================================= */
/* ======================================================  ADC_CTRL  ======================================================== */
/* =======================================================  ADC_CFG  ======================================================== */


/* ============================================================================================================================ */
/* ================                                         ADC_DIG                                         ================= */
/* ============================================================================================================================ */

/* =====================================================  ADC_ACTION  ======================================================= */
/* =======================================================  ADC_CFG  ======================================================== */
/* ====================================================  ADC_INT_CTRL  ====================================================== */
/* ======================================================  ADC_SAMP  ======================================================== */
/* ====================================================  ADC_CLK_CTRL  ====================================================== */


/* ============================================================================================================================ */
/* ================                                         AON_CTRL                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  AON_CTRL0  ======================================================== */
/* ======================================================  SLEEP_TIME  ======================================================== */
/* =====================================================  WAKEUP_CTRL0  ======================================================= */
/* =====================================================  WAKEUP_CTRL1  ======================================================= */
/* =====================================================  WAKEUP_CLEAR  ======================================================= */
/* =====================================================  WAKEUP_RECORD  ====================================================== */
/* =======================================================  QSPI_CTRL  ======================================================== */
/* =====================================================  QSPI_CMD_CFG  ======================================================= */
/* =====================================================  SET_SCAN_MODE  ====================================================== */
/* ========================================================  GOSLEEP  ========================================================= */
/* =======================================================  GPIO_HOLD  ======================================================== */
/* =======================================================  RTC_CTRL  ========================================================= */
/* ========================================================  RTC_VAL  ========================================================= */
/* ======================================================  CPU_RST_RCD  ======================================================= */
/* ======================================================  CPU_RST_CLR  ======================================================= */
/* ====================================================  RST_IGNORE_CTRL  ===================================================== */
/* ======================================================  RCO24M_CFG  ======================================================== */
/* ======================================================  RCO32K_CFG  ======================================================== */
/* ====================================================  XO_CFG_24_sub_0  ===================================================== */
/* ====================================================  XO_CFG_24_sub_1  ===================================================== */
/* ====================================================  XO_CFG_24_sub_2  ===================================================== */


/* ============================================================================================================================ */
/* ================                                           UART                                            ================= */
/* ============================================================================================================================ */

/* ==========================================================  RBR  =========================================================== */
/* ==========================================================  THR  =========================================================== */
/* ==========================================================  DLL  =========================================================== */
/* ==========================================================  DLH  =========================================================== */
/* ==========================================================  IER  =========================================================== */
/* ==========================================================  IIR  =========================================================== */
/* ==========================================================  FCR  =========================================================== */
/* ==========================================================  LCR  =========================================================== */
/* ==========================================================  MCR  =========================================================== */
/* ==========================================================  LSR  =========================================================== */
/* ==========================================================  MSR  =========================================================== */
/* ==========================================================  USR  =========================================================== */
/* ==========================================================  DLF  =========================================================== */
/* ========================================================  LCR_EXT  ========================================================= */


/* ============================================================================================================================ */
/* ================                                           SPIM                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  CTRLR0  ========================================================== */
/* ========================================================  CTRLR1  ========================================================== */
/* ========================================================  SSIENR  ========================================================== */
/* ==========================================================  SER  =========================================================== */
/* =========================================================  BAUDR  ========================================================== */
/* ========================================================  TXFTLR  ========================================================== */
/* ========================================================  RXFTLR  ========================================================== */
/* =========================================================  TXFLR  ========================================================== */
/* =========================================================  RXFLR  ========================================================== */
/* ==========================================================  SR  ============================================================ */
/* ==========================================================  IMR  =========================================================== */
/* ==========================================================  ISR  =========================================================== */
/* ==========================================================  ICR  =========================================================== */
/* =========================================================  DR16  =========================================================== */


/* ============================================================================================================================ */
/* ================                                            I2C                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  IC_CON  ========================================================== */
/* ========================================================  IC_TAR  ========================================================== */
/* ========================================================  IC_SAR  ========================================================== */
/* ======================================================  IC_DATA_CMD  ======================================================= */
/* ====================================================  IC_SS_SCL_HCNT  ====================================================== */
/* ====================================================  IC_SS_SCL_LCNT  ====================================================== */
/* ====================================================  IC_FS_SCL_HCNT  ====================================================== */
/* ====================================================  IC_FS_SCL_LCNT  ====================================================== */
/* =====================================================  IC_INTR_STAT  ======================================================= */
/* =====================================================  IC_INTR_MASK  ======================================================= */
/* ===================================================  IC_RAW_INTR_STAT  ===================================================== */
/* =======================================================  IC_RX_TL  ========================================================= */
/* =======================================================  IC_TX_TL  ========================================================= */
/* ======================================================  IC_CLR_INTR  ======================================================= */
/* ====================================================  IC_CLR_RX_UNDER  ===================================================== */
/* ====================================================  IC_CLR_RX_OVER  ====================================================== */
/* ====================================================  IC_CLR_TX_OVER  ====================================================== */
/* =====================================================  IC_CLR_RD_REQ  ====================================================== */
/* ====================================================  IC_CLR_TX_ABRT  ====================================================== */
/* ====================================================  IC_CLR_RX_DONE  ====================================================== */
/* ====================================================  IC_CLR_ACTIVITY  ===================================================== */
/* ====================================================  IC_CLR_STOP_DET  ===================================================== */
/* ===================================================  IC_CLR_START_DET  ===================================================== */
/* =======================================================  IC_ENABLE  ======================================================== */
/* =======================================================  IC_TXFLR  ========================================================= */
/* =======================================================  IC_RXFLR  ========================================================= */


/* ============================================================================================================================ */
/* ================                                           SPIS                                            ================= */
/* ============================================================================================================================ */

/* ========================================================  CTRLR0  ========================================================== */
/* ========================================================  SSIENR  ========================================================== */
/* ========================================================  TXFTLR  ========================================================== */
/* ========================================================  RXFTLR  ========================================================== */
/* =========================================================  TXFLR  ========================================================== */
/* =========================================================  RXFLR  ========================================================== */
/* ==========================================================  SR  ============================================================ */
/* ==========================================================  IMR  =========================================================== */
/* ==========================================================  ISR  =========================================================== */
/* ==========================================================  ICR  =========================================================== */
/* =========================================================  DR16  =========================================================== */


/* ============================================================================================================================ */
/* ================                                           TIMER                                           ================= */
/* ============================================================================================================================ */

/* ===================================================  TIMER0_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER0_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER0_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER0_EOI  ======================================================== */
/* ===================================================  TIMER0_INT_STATUS  ==================================================== */
/* ===================================================  TIMER1_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER1_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER1_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER1_EOI  ======================================================== */
/* ===================================================  TIMER1_INT_STATUS  ==================================================== */
/* ===================================================  TIMER2_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER2_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER2_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER2_EOI  ======================================================== */
/* ===================================================  TIMER2_INT_STATUS  ==================================================== */
/* ===================================================  TIMER3_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER3_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER3_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER3_EOI  ======================================================== */
/* ===================================================  TIMER3_INT_STATUS  ==================================================== */
/* ===================================================  TIMER4_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER4_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER4_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER4_EOI  ======================================================== */
/* ===================================================  TIMER4_INT_STATUS  ==================================================== */
/* ===================================================  TIMER5_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER5_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER5_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER5_EOI  ======================================================== */
/* ===================================================  TIMER5_INT_STATUS  ==================================================== */
/* ===================================================  TIMER6_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER6_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER6_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER6_EOI  ======================================================== */
/* ===================================================  TIMER6_INT_STATUS  ==================================================== */
/* ===================================================  TIMER7_LOAD_COUNT  ==================================================== */
/* =================================================  TIMER7_CURRENT_VALUE  =================================================== */
/* ==================================================  TIMER7_CONTROL_REG  ==================================================== */
/* ======================================================  TIMER7_EOI  ======================================================== */
/* ===================================================  TIMER7_INT_STATUS  ==================================================== */
/* ===================================================  TIMERS_INT_STATUS  ==================================================== */
/* ======================================================  TIMERS_EOI  ======================================================== */
/* =================================================  TIMERS_RAW_INT_STATUS  ================================================== */
/* ==================================================  TIMER0_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER1_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER2_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER3_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER4_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER5_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER6_LOAD_COUNT2  ==================================================== */
/* ==================================================  TIMER7_LOAD_COUNT2  ==================================================== */


/* ============================================================================================================================ */
/* ================                                        ANA_BIAS_EN                                        ================= */
/* ============================================================================================================================ */

/* =======================================================  RF_LDO_EN  ======================================================== */
/* ======================================================  RF_LDO_CFG  ======================================================== */


/* ============================================================================================================================ */
/* ================                                         ANA_TEST                                          ================= */
/* ============================================================================================================================ */

/* =======================================================  TEST_CTRL  ======================================================== */


/** @} */ /* End of group EnumValue_peripherals */


#ifdef __cplusplus
}
#endif

#endif  /* _TS800X_H_ */
