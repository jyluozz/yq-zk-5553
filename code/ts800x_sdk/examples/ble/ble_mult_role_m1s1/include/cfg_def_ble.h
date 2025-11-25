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

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief Ble device info
 */
#define BLE_DEVICE_NAME         "TS ROLE M1S1"
#define BLE_MAC_ADDR_INFO       {0x54, 0x53, 0x42, 0x4D, 0x53, 0x01}

/**
 * @brief Ble connect slave device info
 * @note set scan addr as lsb {0x22, 0x15, 0xB8, 0xA2, 0x93, 0x34},
 *          if slave addr be set as msb {0x34, 0x73, 0x62, 0xE8, 0x15, 0x22},
 *          and the type should be the same as target slave addr type
 */
#define BLE_MAC_ADDR_TYPE_SLAVE 0   // 0: means public, 1: means random
#define BLE_MAC_ADDR_INFO_SLAVE {0x00, 0x73, 0x09, 0x13, 0x1F, 0xC6}  // lsb

/**
 * @brief Ble role
 */
#define BLE_CFG_ROLE_MASTER     0x01
#define BLE_CFG_ROLE_SALVE      0x02
#define BLE_CFG_ROLE_TYPE       (BLE_CFG_ROLE_MASTER | BLE_CFG_ROLE_SALVE)

/**
 * @brief Ble connected max num
 */
#define BLE_CONN_NUM_MAX        2

/**
 * @brief Ble max number of services
 */
#define BLE_SLAVE_SVC_NUM_MAX   8


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* CFG_DEF_BLE_H */
