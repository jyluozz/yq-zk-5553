/******************************************************************************
 * @file:   user_simple_profile.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_simple_profile head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_SIMPLE_PROFILE_H
#define	USER_SIMPLE_PROFILE_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "roles\ts_ble_slave.h"

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief
 */
#define BLE_XDATA_SVC_UUID      (0xFF00)
#define BLE_XDATA_SVC_WT_UUID   (0xFF01)
#define BLE_XDATA_SVC_RD_UUID   (0xFF02)
/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
/**
 * @brief
 */
/**
 * GATT Structure for service callback functions - must be setup by the application
 * and used when GATT register service is called.
 */
typedef struct
{
    GATT_READ_REQ_CB_t readAttrCB;              /* Read attr callback function pointer, the master read data from slave */
    GATT_WRITTEN_RES_CB_t writtenAttrCB;        /* Written attr callback function pointer, the slave recv data from master */
    GATT_NOTIFY_CHANGED_CB_t notifyChangedCB;   /* Notify changed callback function pointer, changed via master */
    GATT_NOTIFY_CB_t notifyCB;                  /* Notify callback function pointer, slave notify data to master */
} GATT_SVC_CB_ts;

typedef struct
{
    bool enableNotify;
    GATT_SVC_CB_ts svcCBs;
} USER_SIMPLE_PROFILE_ts;
/******************************************************************************
 Provide External Const Definition
 ******************************************************************************/
/**
 * @brief
 */
/******************************************************************************
 Provide External Variable Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
/**
 * @brief
 * @note
 * @param
 * @retval
 * @return
 */
void userSimpleProfile_AddSvcItems(void);
void userSimpleProfile_RegistCBs(GATT_WRITTEN_RES_CB_t writtenCB, GATT_READ_REQ_CB_t readCB, GATT_NOTIFY_CHANGED_CB_t changedCB);
int userSimpleProfile_Notify(uint32_t conn_handle, const uint8_t *data, uint16_t len);

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_SIMPLE_PROFILE_H */
