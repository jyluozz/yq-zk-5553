/******************************************************************************
 * File: cfg_def_ble.h
 * Author: Techstorm Semi Application Team
 * Overview: ble_config head file
 *
 * Date: Created on 2024-09-19, 16:02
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
#define BLE_DEVICE_NAME     "TS UART SERVER"

/**
 * @brief ble role
 */
#define BLE_CFG_ROLE_MASTER 0x01
#define BLE_CFG_ROLE_SALVE  0x02
#define BLE_CFG_ROLE_TYPE   (BLE_CFG_ROLE_SALVE|BLE_CFG_ROLE_MASTER)

/**
 * @brief Ble service info
 */
#define BLE_SLAVE_SVC_NUM_MAX     2


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* CFG_DEF_BLE_H */
