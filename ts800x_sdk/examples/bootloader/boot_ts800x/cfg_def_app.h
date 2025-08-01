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
#define APP_CFG_DBG_LOG

#ifdef APP_CFG_DBG_LOG
#define LOG_RTT             1
#define LOG_UART            2   // default use uart0
#define APP_CFG_LOG_TYPE    LOG_RTT
#endif
/****************************SYSTEM CFG****************************************/
/**
 * @brief Project is run on mcu, not on ble, when this macro definition is enabled
 */
#define TS_MCU_ONLY
/**
 * @brief Woking main frequency
 */
#define SDK_HCLK_MHZ        24000000u

#define CONFIG_TINYCRYPT_SHA256


/**
 * @brief Watch dog
 */

#define TS_FEED_WDG_TIME    5


/**
 * @brief Ram code section
 */
#define __RAM_CODE_SECTION        __attribute__((noinline, section(".ram_code_section")))


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* CFG_DEF_APP_H */
