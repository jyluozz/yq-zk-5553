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
#define BLE_DEVICE_NAME         "TS BLE AND 24G"
#define BLE_MAC_ADDR_INFO       {0x54, 0x53, 0x42, 0x32, 0x47, 0x34}

/**
 * @brief Ble role
 */
#define BLE_CFG_ROLE_MASTER     0x01
#define BLE_CFG_ROLE_SALVE      0x02
#define BLE_CFG_ROLE_TYPE       (BLE_CFG_ROLE_SALVE)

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
