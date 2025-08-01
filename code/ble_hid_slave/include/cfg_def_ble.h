/******************************************************************************
 * @file:   cfg_def_ble.h
 * @author: Techstorm Semi Application Team
 * @brief:  cfg_def_ble head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef CFG_DEF_BLE_H
#define	CFG_DEF_BLE_H

/******************************************************************************
 Include
 ******************************************************************************/
//#include "ts_ble_def.h"

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief Ble hid
 */
#define BLE_CFG_HID_ENABLE
#define BLE_CFG_HID_METHOD      0   // 0:JUST_WORKS 2:PASSKEY_DISPLAY
/**
 * @brief Ble device info
 */
#if (JUST_WORKS == BLE_CFG_HID_METHOD)
#define TS_SMP_SIMPLE_TEST
#define BLE_DEVICE_NAME         "SmallRing WR-08.1"
#define BLE_MAC_ADDR_INFO       {0x54, 0x53, 0x42, 0x48, 0x4A, 0x57}
#else
#define BLE_DEVICE_NAME         "TS HID PD"
#define BLE_MAC_ADDR_INFO       {0x54, 0x53, 0x42, 0x48, 0x50, 0x44}
#endif

/**
 * @brief Ble role
 */
#define BLE_CFG_ROLE_MASTER     0x01
#define BLE_CFG_ROLE_SALVE      0x02
#define BLE_CFG_ROLE_TYPE       (BLE_CFG_ROLE_SALVE)

/**
 * @brief Ble connected max num
 */
#define BLE_CONN_NUM_MAX        2

/**
 * @brief Ble max number of services
 */
#define BLE_SLAVE_SVC_NUM_MAX   8

/**
 * @brief Ble device appearance
 */
#if (JUST_WORKS == BLE_CFG_HID_METHOD)
#define BLE_CFG_DEV_APPEARANCE  960 // @ref GAP_APPEARE_GENERIC_HID[960:键鼠]
#else
#define BLE_CFG_DEV_APPEARANCE  961 // @ref GAP_APPEARE_GENERIC_HID[961:键盘]
#endif


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* CFG_DEF_BLE_H */
