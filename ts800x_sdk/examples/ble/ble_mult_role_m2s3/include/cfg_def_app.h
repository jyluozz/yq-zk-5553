/******************************************************************************
 * @file:   cfg_def_app.h
 * @author: Techstorm Semi Application Team
 * @brief:  cfg_def_app head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef CFG_DEF_APP_H
#define	CFG_DEF_APP_H

/******************************************************************************
 Include
 ******************************************************************************/

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief Debug log config
 */
/*If the user wishes to enable log, Please open: APP_CFG_DBG_LOG*/
#define APP_CFG_DBG_LOG

#ifdef APP_CFG_DBG_LOG
#define LOG_RTT             1
#define LOG_UART            2   // default use uart0
#define APP_CFG_LOG_TYPE    LOG_UART

#define TS_LOG_UART_CH          UART1
#define TS_LOG_UART_RX_PIN      TS_GPIO_PIN10
#define TS_LOG_UART_TX_PIN      TS_GPIO_PIN11
#define TS_LOG_UART_RX_FUNC     TS_GPIO10_UART1_RX
#define TS_LOG_UART_TX_FUNC     TS_GPIO11_UART1_TX
#define TS_LOG_UART_BAUDRATE    115200
#endif
/**
 * @brief Uart at cmd
 */
#define AT_CMD_CTRL
#if defined(AT_CMD_CTRL) || defined(TS_AT_CMD)
#define TS_CMD_CTRL_UART_CH         UART0//UART1
#define TS_CMD_CTRL_UART_RX_PIN     TS_GPIO_PIN20//TS_GPIO_PIN10
#define TS_CMD_CTRL_UART_TX_PIN     TS_GPIO_PIN21//TS_GPIO_PIN11
#define TS_CMD_CTRL_UART_RX_FUNC    TS_GPIO20_UART0_RX//TS_GPIO10_UART1_RX
#define TS_CMD_CTRL_UART_TX_FUNC    TS_GPIO21_UART0_TX//TS_GPIO11_UART1_TX
#define TS_CMD_CTRL_UART_BAUDRATE   115200
#endif
/****************************SYSTEM CFG****************************************/
/**
 * @brief Project is run on mcu, not on ble, when this macro definition is enabled
 */
// #define TS_MCU_ONLY
/**
 * @brief Woking main frequency
 */
#define SDK_HCLK_MHZ        24000000u

/**
 * @brief Firmware encryption
 */
/*If the user wishes the firmware to be protected and not read by SWD,Please open:APP_FW_PROTECT_EN*/
//#define APP_FW_PROTECT_EN 

/**
 * @brief Low power
 */
/*If the user wishes to enable sleep mode, Please open: TS_EN_DEEP_SLEEP*/
// #define TS_EN_DEEP_SLEEP

#ifdef TS_EN_DEEP_SLEEP
/*if the user needs to keep the last 8k of ram when sleep,Please open:TS_RAM_SAVE_24K*/
//#define TS_RAM_SAVE_24K

/* open the define of UART0/1 when sleep, if uartX is enable. LOG_UART default use UART0 */
// #define TS_SAVE_UART0_REGS
// #define TS_SAVE_UART1_REGS

#define TS_EN_CLK_CAL
#define TS_GPIO_WAKEUP_MASK  0  // Configure the high-level wake-up sleep of GPIO ,1 bit corresponds to 1 gpio
#define TS_GPIO_nWAKEUP_MASK 0  // Configure the low-level wake-up sleep of GPIO ,1 bit corresponds to 1 gpio

/* The configured GPIO is set to a high-impedance state by default */
#define TS_EN_UNUSED_GPIO

    #ifdef TS_EN_UNUSED_GPIO
    /* QFN20: 10, 11,   12,13,16,17, 20,21,14,  0,1 JTAG, HIGH */
    // #define TS_UNUSED_GPIO_MASK        (0xCC83FC)
    // #define TS_WHEN_SLEEP_GPIO_MASK    (0x337000)
    /* QFN24: 13,14,16,18, 20,21,22,0,1 JTAG, HIGH */
    #define TS_UNUSED_GPIO_MASK        (0x8A9FFC)      // forever unused IO mask
    #define TS_WHEN_SLEEP_GPIO_MASK    (0x356000)      // SLEEP unused IO mask
    /* COB: 10,12,14,15, 20, 21, 0,1 JTAG, HIGH */
    // #define TS_UNUSED_GPIO_MASK        (0xCF2BFC)
    // #define TS_WHEN_SLEEP_GPIO_MASK    (0x30D400)
    #else
    #define TS_FAKE_GPIO_HOLD
    #define TS_UNUSED_GPIO_MASK        0
    #define TS_WHEN_SLEEP_GPIO_MASK    0
    #endif
#endif

/**
 * @brief Watch dog
 */
/*If the user wishes to enable watch dog, Please open: TS_EN_WDG*/
//#define TS_EN_WDG
#ifdef TS_EN_WDG
#define TS_FEED_WDG_TIME    5
#endif


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* CFG_DEF_APP_H */
