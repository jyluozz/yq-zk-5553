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
#define ANDROID     0
#define IPHONE      1
/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
/**
 * @brief
 */
typedef enum
{
    UPP_ID1,
    UPP_ID2,
    UPP_ID3,
    UPP_ID4,
    UPP_ID5,
    UPP_ID6,
    UPP_MAX
} USER_PENCIL_REP_ID_te;

// 键值定义
typedef enum {
    // 媒体控制 (位图)
    MEDIA_VOL_UP    = 0x01,
    MEDIA_VOL_DOWN  = 0x02,
    MEDIA_HOME    = 0x4,
    MEDIA_SWAP    = 0x8,
    MEDIA_NEXT    = 0x10,
    MEDIA_PREV    = 0x20,
    MEDIA_MAG    = 0x40,
    MEDIA_SHR    = 0x80,
}ANDRIOD_MEDIA_e;

// 键值定义
typedef enum {
    // 媒体控制 (位图)
    IPHONE_MEDIA_VOL_UP    = 0x01,
    IPHONE_MEDIA_VOL_DOWN  = 0x02,
    IPHONE_MEDIA_MENU    = 0x4,
    IPHONE_MEDIA_NEXT    = 0x8,
    IPHONE_MEDIA_PREV    = 0x10,
    IPHONE_MEDIA_PUASE_PLAY  = 0x20,
}IPHONE_MEDIA_e;

typedef struct
{
    bool enNotify[UPP_MAX];
    GATT_NOTIFY_CHANGED_CB_t ntfChangedCB[UPP_MAX];   /* Notify changed callback function pointer, changed via master */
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
extern uint8_t uc_CurConPhoneType;
extern uint8_t uc_hid_read_report_flag;
extern uint8_t uc_report_map_change_flag;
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
int userProfile_HidKB_Notify(uint32_t conn_handle, uint8_t *data, uint8_t report_id);
void userProfile_HidKB_ChkAndSet_CCC(uint32_t conn_handle);
#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* USER_PROFILE_HIDKB_H */
