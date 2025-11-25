/******************************************************************************
 * @file:   user_profile_hidkb.h
 * @author: Techstorm Semi Application Team
 * @brief:  user_profile_hidkb head file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

#ifndef USER_PROFILE_HIDKB_H
#define	USER_PROFILE_HIDKB_H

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
    bool enNotify;
    GATT_SVC_CB_ts svcCBs;
} USER_PROFILE_HIDKB_ts;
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
 void user_hid_svc_clear(void);
void userProfile_HidKB_AddSvcItems(void);
void userProfile_HidKB_RegistCBs(GATT_WRITTEN_RES_CB_t writtenCB, GATT_READ_REQ_CB_t readCB, GATT_NOTIFY_CHANGED_CB_t changedCB);
int userProfile_HidKB_Notify(uint32_t conn_handle, const uint8_t *data, uint16_t len);
void userProfile_HidKB_ChkAndSet_CCC(uint32_t conn_handle);
#ifdef CONFIG_BT_FIXED_PASSKEY
//pk must <= 999999, pk==0xffffffff: not use fixed pass-key
//0: ok,   !0: error
int userProfile_HidKB_SetFixedPasskey(uint32_t pk);
#endif

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_PROFILE_HIDKB_H */
