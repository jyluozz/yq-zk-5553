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
extern uint8_t ucRemoteTestFlag;
extern const uint8_t c_ucLeftShortPress[8];
extern const uint8_t c_ucRightShortPress[8];
extern const uint8_t c_ucUpShortPress[8];
extern const uint8_t c_ucDownShortPress[8];
extern const uint8_t c_ucLeftLongPress[8];
extern const uint8_t c_ucRightLongPress[8];
extern const uint8_t c_ucUpLongPress[8];
extern const uint8_t c_ucDownLongPress[8];
extern const uint8_t c_ucPP_KeyValue[8];
extern const uint8_t c_ucPPLock_KeyValue[8];
extern const uint8_t c_ucPPLockSw_KeyValue[8];
extern const uint8_t c_ucSwp_KeyValue[8];
extern const uint8_t c_ucCamera_KeyValue[8];
extern const uint8_t c_ucBack_KeyValue[8];
extern const uint8_t c_ucMag_KeyValue[8];
extern const uint8_t c_ucShr_KeyValue[8];
extern const uint8_t c_ucMagHold_KeyValue[8];
extern const uint8_t c_ucShrHold_KeyValue[8];
extern const uint8_t c_ucMagHoldOver_KeyValue[8];
extern const uint8_t c_ucShrHoldOver_KeyValue[8];
extern const uint8_t c_ucEvUpHold_KeyValue[8];
extern const uint8_t c_ucEvDownHold_KeyValue[8];
extern const uint8_t c_ucEvUpHoldOver_KeyValue[8];
extern const uint8_t c_ucEvDownHoldOver_KeyValue[8];
extern const uint8_t c_ucSWFcus_KeyValue[8];


extern const uint8_t c_ucLeftShortPress_iphone[11];
extern const uint8_t c_ucRightShortPress_iphone[11];
extern const uint8_t c_ucUpShortPress_iphone[11];
extern const uint8_t c_ucDownShortPress_iphone[11];
extern const uint8_t c_ucLeftLongPress_iphone[11];
extern const uint8_t c_ucRightLongPress_iphone[11];
extern const uint8_t c_ucUpLongPress_iphone[11];
extern const uint8_t c_ucDownLongPress_iphone[11];
extern const uint8_t c_ucPP_KeyValue_iphone[11];
extern const uint8_t c_ucPPLock_KeyValue_iphone[11];
extern const uint8_t c_ucPPLockSw_KeyValue_iphone[11];
extern const uint8_t c_ucSwp_KeyValue_iphone[11];
extern const uint8_t c_ucCamera_KeyValue_iphone[11];
extern const uint8_t c_ucBack_KeyValue_iphone[11];
extern const uint8_t c_ucMag_KeyValue_iphone[11];
extern const uint8_t c_ucShr_KeyValue_iphone[11];
extern const uint8_t c_ucMagHold_KeyValue_iphone[11];
extern const uint8_t c_ucShrHold_KeyValue_iphone[11];
extern const uint8_t c_ucMagHoldOver_KeyValue_iphone[11];
extern const uint8_t c_ucShrHoldOver_KeyValue_iphone[11];
extern const uint8_t c_ucEvUpHold_KeyValue_iphone[11];
extern const uint8_t c_ucEvDownHold_KeyValue_iphone[11];
extern const uint8_t c_ucEvUpHoldOver_KeyValue_iphone[11];
extern const uint8_t c_ucEvDownHoldOver_KeyValue_iphone[11];
extern const uint8_t c_ucSWFcus_KeyValue_iphone[11];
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
