#ifndef __TS800X_CONFIG_H__
#define __TS800X_CONFIG_H__

#ifdef __cplusplus
 extern "C" {
#endif

#ifndef TS_INCLUDE_IN_ASM
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>

extern uint8_t  ble_max_conn_nr;
#endif

#include "cfg_def_app.h"
#ifndef TS_MCU_ONLY
#ifndef TS_2G4_ONLY 
#include "cfg_def_ble.h"
#endif
#endif

/************************ OTP CFG START ****************************************/
// #define TS_OTP_ROM_TEST
#ifndef TS_MCU_ONLY
#define TS_OTP_ROM_APP
#endif
// #define TS_OTP_ROM_USE_OTP_INIT

#define TS_ADC_FT_VER_V02


/************************ SLEEP CFG START ****************************************/
#ifdef TS_EN_DEEP_SLEEP
#define CONFIG_OTP_PROGRAM
#define CONFIG_FLASH_PROGRAM
#define TS800X_FLASH_PROGRAM
#ifndef TS_MCU_ONLY
#define TS_RSTR_MORE_CR_REGS    // recover more regs for the moment small wake up
#endif

#ifdef CONFIG_FLASH_PROGRAM
    #ifdef TS800X_FLASH_PROGRAM
        #define QSPI_VDD_FUNC_REG_VAL       0x00180000     // PIN22
        #define QSPI_VDD_OE_REG_VAL         0x00400000
        #define QSPI_VDD_O_REG_VAL          0x00400000

        #define QSPI_FLASH_FUNC_REG1_VAL    0x00191900     // PIN 13, 14
        #define QSPI_FLASH_FUNC_REG2_VAL    0x00190019     // PIN 16, 18
        #define QSPI_REMAP_REG_VAL          0x00534012

        #define TS_FLASH_VDDIO_PIN1         22
        #define TS_FLASH_VDDIO_PIN2         22
    #else
        #define QSPI_VDD_FUNC_REG_VAL       0x18180000   //PIN 10, 11
        #define QSPI_VDD_OE_REG_VAL         0x00000C00
        #define QSPI_VDD_O_REG_VAL          0x00000C00

        #define QSPI_FLASH_FUNC_REG1_VAL    0x00001919   //PIN 12, 13
        #define QSPI_FLASH_FUNC_REG2_VAL    0x00001919   //PIN 16, 17
        #define QSPI_REMAP_REG_VAL          0x00015423

        #define TS_FLASH_VDDIO_PIN1         10
        #define TS_FLASH_VDDIO_PIN2         11
    #endif
#endif
#endif


/************************ BLE CFG START ****************************************/
#ifndef TS_MCU_ONLY
/************************ BLE TX PLL CFG ************************/
#define TX_PLL_48M
/************************ BLE STACK DEB CFG ************************/
//#define CONFIG_BT_DEBUG
/************************ BLE STACK VERSION CFG ************************/
#define TS_BLE_CNTR_V0   // V2
#define TS_BLE_HOST_V0   // V1, V2
#define TS_BLE_HCI_RAM
// #define TS_BLE_HCI_H4

#if defined(TS_BLE_CNTR_V0) || defined(TS_BLE_HOST_V0)
#define TS_BLE_V0_2_0
#ifndef TS_BLE_V0_2_0
#define TS_BLE_V0
#endif
#endif

#if defined(TS_BLE_CNTR_V0) && defined(TS_BLE_HOST_V0)
#define TS_BLE_ONLY_V0
#endif

#if (defined(TS_BLE_CNTR_V0) && defined(TS_BLE_CNTR_V1)) || (defined(TS_BLE_CNTR_V0) && defined(TS_BLE_CNTR_V2)) || \
    (defined(TS_BLE_CNTR_V1) && defined(TS_BLE_CNTR_V2))
#error "can not defined two controller at same time!"
#endif

#if (defined(TS_BLE_HOST_V0) && defined(TS_BLE_HOST_V1)) || (defined(TS_BLE_HOST_V0) && defined(TS_BLE_HOST_V2)) || \
    (defined(TS_BLE_HOST_V1) && defined(TS_BLE_HOST_V2))
#error "can not defined two host at same time!"
#endif

#if defined(TS_BLE_HCI_RAM) && defined(TS_BLE_HCI_H4)
#error "HCI error: can not define H4 and RAM at same time!"
#endif

#if !defined(TS_BLE_HCI_RAM) && !defined(TS_BLE_HCI_H4)
#error "HCI error: must define one of H4 or RAM!"
#endif

/************************ BLE COMPANY IDENTIFIERS INFO CFG ************************/
#define TS_BT_COMPANY_ID            (0x05F1)  /* The Linux Foundation */
#define TS_BT_SUBVERSION_NUMBER     (0xABCD)
/************************ BLE INIT BUF CFG ************************/
#define TS_BT_BUF_SIZE              0x800    // 2KB bt buf size

#define CONFIG_BT_HCI_RESERVE       4
#define CONFIG_BT_BUF_ACL_TX_COUNT  5
#define CONFIG_BT_BUF_ACL_RX_COUNT  5
#define CONFIG_BT_BUF_EVT_RX_COUNT  3
#define CONFIG_BT_BUF_CMD_TX_COUNT  3
/************************ BLE DEV INFO CFG ************************/
#ifdef BLE_DEVICE_NAME
#define CONFIG_BT_DEVICE_NAME   BLE_DEVICE_NAME
#else
#define CONFIG_BT_DEVICE_NAME   "TS BLE"
#endif
/************************ BLE DIS SVC CFG ************************/
#define CONFIG_BT_DIS_MODEL  "TS800x"
#define CONFIG_BT_DIS_MANUF  "Techstorm Semi"
/************************ BLE CONN NUM AND GATT CCC NUM CFG ************************/
// NOT COMPILE ROM, NEED TO DEFINE CONFIG_BT_MAX_CONN/CONFIG_BT_MAX_CONN_NEW
#ifdef BLE_CONN_NUM_MAX
#define CONFIG_BT_MAX_CONN_NEW  BLE_CONN_NUM_MAX
#else
#define CONFIG_BT_MAX_CONN_NEW  2
#endif
#define CONFIG_BT_MAX_CONN      ble_max_conn_nr
#define CONFIG_BT_CONN          1
/************************ BLE TINYCRYPT CFG ************************/
 #define CONFIG_TINYCRYPT_SHA256
/************************ BLE ROLE CFG ************************/
#ifdef BLE_CFG_ROLE_TYPE
    #if (BLE_CFG_ROLE_MASTER & BLE_CFG_ROLE_TYPE)
    #define CONFIG_BT_CENTRAL   0
    #define CONFIG_BT_GATT_CLIENT
    #endif
    #if (BLE_CFG_ROLE_SALVE & BLE_CFG_ROLE_TYPE)
    #define CONFIG_BT_PERIPHERAL  1
    #endif
#else
    #define CONFIG_BT_PERIPHERAL  1
    #pragma messages ("Ble default to the slave role!!")
#endif
/************************ BLE HID CFG **************************/
#define CONFIG_BT_SMP
#ifdef BLE_CFG_HID_ENABLE

#ifdef CONFIG_BT_SMP
#define CONFIG_BT_SMP_MIN_ENC_KEY_SIZE  0x07
#define CONFIG_TINYCRYPT_AES            1
#define CONFIG_BT_MAX_PAIRED            1
#define CONFIG_BT_CRYPTO                1
#define CONFIG_TINYCRYPT_AES_CMAC       1
#define CONFIG_BT_BONDABLE
#define CONFIG_BT_KEY_STORE
// #define CONFIG_BT_FIXED_PASSKEY         1
#endif

#ifdef BLE_CFG_HID_METHOD
#define TS_SMP_DFT_METHOD  BLE_CFG_HID_METHOD
#else
#define TS_SMP_DFT_METHOD  JUST_WORKS
#pragma messages ("Ble default to the just work of smp method!!")
#endif

#ifdef BLE_CFG_DEV_APPEARANCE
#define CONFIG_BT_DEVICE_APPEARANCE BLE_CFG_DEV_APPEARANCE
#else
#define CONFIG_BT_DEVICE_APPEARANCE 0   // @ref GAP_APPEARANCE_VALUES
#pragma message ("Ble default to the unknown gap appearance!!")
#endif
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif


