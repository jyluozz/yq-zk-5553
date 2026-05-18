/******************************************************************************
 * @file:   user_simple_profile.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_simple_profile source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_simple_profile.h"
#include "log.h"
#include "key_ctrl.h"
#include "user_profile_hidkb.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
// #define GATT_DESCRIPOT(UUID, PERMI, VALUE, READ_CB, WRITE_CB) BT_GATT_DESCRIPTOR(UUID, PERM, READ_CB, WRITE_CB, VALUE)
/******************************************************************************
 Local Type Definition
 ******************************************************************************/

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
uint8_t ucRemoteTestFlag = 0;

const uint8_t c_ucRemoteTestBuff[] = {0xAA,0x55,0xAA,0x55,0xAA,0x55};
const uint8_t c_ucRemoteTestAndriod[2] = {0xAA,0X55};
const uint8_t c_ucRemoteTestIphone[2] = {0x55,0XAA};

const uint8_t c_ucLeftShortPress[8] = {0xAA, LEFT_SHORT_PRESS, 0x0f, 0xc8, 0x70, 0x22, 0, 0};
const uint8_t c_ucRightShortPress[8] = {0xAA, RIGHT_SHORT_PRESS, 0x0f, 0x66, 0x73, 0x22, 0, 0};
const uint8_t c_ucUpShortPress[8] = {0xAA, UP_SHORT_PRESS, 0x0f, 0xef, 0x81, 0x0c, 0, 0};
const uint8_t c_ucDownShortPress[8] = {0xAA, DOWN_SHORT_PRESS, 0x0f, 0xef, 0xc1, 0x2b, 0, 0};
const uint8_t c_ucLeftLongPress[8] = {0xAA, LEFT_LONG_PRESS, 0, 0, 0, 0, 32, 0};
const uint8_t c_ucRightLongPress[8] = {0xAA, RIGHT_LONG_PRESS, 0, 0, 0, 0, 16, 0};
const uint8_t c_ucUpLongPress[8] = {0xAA, UP_LONG_PRESS, 0, 0, 0, 0, 32, 0};
const uint8_t c_ucDownLongPress[8] = {0xAA, DOWN_LONG_PRESS, 0, 0, 0, 0, 2, 0};
const uint8_t c_ucPP_KeyValue[8] = {0xAA, PP, 0x0f, 0xf4, 0x41, 0x1f, 0, 0};
const uint8_t c_ucPPLock_KeyValue[8] = {0xAA, PP_LOCK, 0x0f, 0xf4, 0x41, 0x1f, 0, 0};
const uint8_t c_ucPPLockSw_KeyValue[8] = {0xAA, PP_LOCK_SWICH, 0x0f, 0xf4, 0x41, 0x1f, 0, 0};
const uint8_t c_ucSwp_KeyValue[8] = {0xAA, SWAP, 0, 0, 0, 0, 8, 0};
const uint8_t c_ucCamera_KeyValue[8] = {0xAA, CAMERA, 0, 0, 0, 0, 8, 0};
const uint8_t c_ucBack_KeyValue[8] = {0xAA, BACK, 0, 0, 0, 0, 4, 0};
const uint8_t c_ucMag_KeyValue[8] = {0xAA, MAG,  0, 0, 0, 0, 64, 0};
const uint8_t c_ucShr_KeyValue[8] = {0xAA, SHR, 0, 0, 0, 0, 128, 0};
const uint8_t c_ucMagHold_KeyValue[8] = {0xAA, MAG_HOLD, 0x0f, 0xf4, 0x81, 0x0c, 0, 0};
const uint8_t c_ucShrHold_KeyValue[8] = {0xAA, SHR_HOLD, 0x0f, 0xf4, 0x81, 0x0c, 0, 0};
const uint8_t c_ucMagHoldOver_KeyValue[8] = {0xAA, MAG_HOLD_OVER, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucShrHoldOver_KeyValue[8] = {0xAA, SHR_HOLD_OVER, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucEvUpHold_KeyValue[8] = {0xAA, EVUP_HOLD, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucEvDownHold_KeyValue[8] = {0xAA, EVDOWN_HOLD, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucEvUpHoldOver_KeyValue[8] = {0xAA, EVUP_HOLD_OVER, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucEvDownHoldOver_KeyValue[8] = {0xAA, EVDOWN_HOLD_OVER, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};
const uint8_t c_ucSWFcus_KeyValue[8] = {0xAA, SWITCH_FCUS, 0x08, 0xf4, 0x81, 0x0c, 0 , 0};


const uint8_t c_ucLeftShortPress_iphone[11] = {0x55, LEFT_SHORT_PRESS, 0x03, 0x10, 0x21, 0x19, 0x04, 0, 0, 0, 0};
const uint8_t c_ucRightShortPress_iphone[11] = {0x55, RIGHT_SHORT_PRESS, 0x03, 0x98, 0x29, 0x19, 0x04, 0, 0, 0, 0};
const uint8_t c_ucUpShortPress_iphone[11] = {0x55, UP_SHORT_PRESS, 0x03, 0x46, 0x95, 0x19, 0x04, 0, 0, 0, 0};
const uint8_t c_ucDownShortPress_iphone[11] = {0x55, DOWN_SHORT_PRESS, 0x03, 0x46, 0x25, 0x33, 0x04, 0, 0, 0, 0};
const uint8_t c_ucLeftLongPress_iphone[11] = {0x55, LEFT_LONG_PRESS, 0, 0, 0, 0, 0, 0, 0, 0, 16};
const uint8_t c_ucRightLongPress_iphone[11] = {0x55, RIGHT_LONG_PRESS, 0, 0, 0, 0, 0, 0, 0, 0, 8};
const uint8_t c_ucUpLongPress_iphone[11] = {0x55, UP_LONG_PRESS, 0, 0, 0, 0, 0, 0, 0, 0, 2};
const uint8_t c_ucDownLongPress_iphone[11] = {0x55, DOWN_LONG_PRESS, 0, 0, 0, 0, 0, 0, 0, 0, 1};
const uint8_t c_ucPP_KeyValue_iphone[11] = {0x55, PP, 0x03, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0};
const uint8_t c_ucPPLock_KeyValue_iphone[11] = {0x55, PP_LOCK, 0x03, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0};
const uint8_t c_ucPPLockSw_KeyValue_iphone[11] = {0x55, PP_LOCK_SWICH, 0x03, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0};
const uint8_t c_ucSwp_KeyValue_iphone[11] = {0x55, SWAP, 0x03, 0x98, 0xE9, 0x4A, 0x04, 0, 0, 0, 0};
const uint8_t c_ucCamera_KeyValue_iphone[11] = {0x55, CAMERA, 0, 0, 0, 0, 0, 0, 0, 0, 2};
const uint8_t c_ucBack_KeyValue_iphone[11] = {0x55, BACK, 0, 0, 0, 0, 0, 0, 0, 0, 4};
const uint8_t c_ucMag_KeyValue_iphone[11] = {0x55, MAG,  0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucShr_KeyValue_iphone[11] = {0x55, SHR, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucMagHold_KeyValue_iphone[11] = {0x55, MAG_HOLD, 0x03, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x05, 0x13, 0};
const uint8_t c_ucShrHold_KeyValue_iphone[11] = {0x55, SHR_HOLD, 0x03, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x25, 0x37, 0};
const uint8_t c_ucMagHoldOver_KeyValue_iphone[11] = {0x55, MAG_HOLD_OVER, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucShrHoldOver_KeyValue_iphone[11] = {0x55, SHR_HOLD_OVER, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucEvUpHold_KeyValue_iphone[11] = {0x55, EVUP_HOLD, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucEvDownHold_KeyValue_iphone[11] = {0x55, EVDOWN_HOLD, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucEvUpHoldOver_KeyValue_iphone[11] = {0x55, EVUP_HOLD_OVER, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucEvDownHoldOver_KeyValue_iphone[11] = {0x55, EVDOWN_HOLD_OVER, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};
const uint8_t c_ucSWFcus_KeyValue_iphone[11] = {0x55, SWITCH_FCUS, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0};


static void _USER_SIMPLE_PROFILE_ReadViaMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SIMPLE_PROFILE_WrittenViaMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SIMPLE_PROFILE_NotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);

static void _USER_SIMPLE_PROFILE_CCCWriteReqCB(const struct bt_gatt_attr *attr, uint16_t value);
static ssize_t _USER_SIMPLE_PROFILE_WrtieAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);
static ssize_t _USER_SIMPLE_PROFILE_ReadAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);

static USER_SIMPLE_PROFILE_ts _UserSimpleProfile =
{
    .enableNotify = false,
    .svcCBs =
    {
        .readAttrCB = _USER_SIMPLE_PROFILE_ReadViaMaster,
        .writtenAttrCB = _USER_SIMPLE_PROFILE_WrittenViaMaster,
        .notifyChangedCB = _USER_SIMPLE_PROFILE_NotifyChanged,
        .notifyCB = NULL,
    }
};

/* data transfer Service Declaration */
BT_GATT_SERVICE_DEFINE
(
    _XDataSvc,
    BT_GATT_PRIMARY_SERVICE
    (
        BT_UUID_DECLARE_16(BLE_XDATA_SVC_UUID)
    ),
    /* Written charac, the slave recv data from master */
    BT_GATT_CHARACTERISTIC
    (
        BT_UUID_DECLARE_16(BLE_XDATA_SVC_WT_UUID),      /* uuid Characteristic attribute uuid. */
        BT_GATT_CHRC_WRITE_WITHOUT_RESP,                /* Characteristic attribute properties, a bitmap of BT_GATT_CHRC_* macros. */
        BT_GATT_PERM_WRITE,                             /* Characteristic Attribute access permissions, a bitmap of @ref bt_gatt_perm values. */
        NULL,                                           /* Characteristic Attribute read callback (@ref bt_gatt_attr_read_func_t). */
        _USER_SIMPLE_PROFILE_WrtieAttrCB,               /* Characteristic Attribute write callback (@ref bt_gatt_attr_write_func_t). */
        NULL                                            /* Characteristic Attribute user data. */
    ),
    /* Read charac, the master read data from slave */
    BT_GATT_CHARACTERISTIC
    (
        BT_UUID_DECLARE_16(BLE_XDATA_SVC_RD_UUID),
        (BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY),
        BT_GATT_PERM_READ,
        _USER_SIMPLE_PROFILE_ReadAttrCB,
        NULL,
        NULL
    ),
    /* CCCD charac, slave notify is enable will be set from master */
    BT_GATT_CCC
    (
        #ifdef TS_BLE_V0_2_0
        _XDataSvc,
        #endif
        _USER_SIMPLE_PROFILE_CCCWriteReqCB,
        (BT_GATT_PERM_READ | BT_GATT_PERM_WRITE)
    )
);
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userSimpleProfile_AddSvcItems(void)
{
    tsBleSlave_AddSvcToList(&_XDataSvc);
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
USER_SIMPLE_PROFILE_ts *userSimpleProfile_GetT_SvcInfo()
{
    return (void *)&_UserSimpleProfile;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userSimpleProfile_RegistCBs(GATT_WRITTEN_RES_CB_t writtenCB, GATT_READ_REQ_CB_t readCB, GATT_NOTIFY_CHANGED_CB_t changedCB)
{
    _UserSimpleProfile.svcCBs.writtenAttrCB = writtenCB;
    _UserSimpleProfile.svcCBs.readAttrCB = readCB;
    _UserSimpleProfile.svcCBs.notifyChangedCB = changedCB;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
int userSimpleProfile_Notify(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    int ret = 0;
    if (ucRemoteTestFlag)
    {
        if (_UserSimpleProfile.enableNotify)
        {
            BLE_NOTIFY_PARAMS_ts params;
            memset(&params, 0, sizeof(params));
            params.attr = &_XDataSvc.attrs[3];
            params.data = data;
            params.len = len;
            params.func = NULL;
            ret = tsBleSlave_Notify_ViaNtfParam(conn_handle, &params);
        }
        else
        {
            ret = -1;
        }
    }

    return ret;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void _USER_SIMPLE_PROFILE_CCCWriteReqCB(const struct bt_gatt_attr *attr, uint16_t value)
{
    _UserSimpleProfile.enableNotify = (value == BT_GATT_CCC_NOTIFY) ? true : false;

    _UserSimpleProfile.svcCBs.notifyChangedCB(_UserSimpleProfile.enableNotify);
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static ssize_t _USER_SIMPLE_PROFILE_ReadAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    bool ret = false;
    const uint8_t *p_usr_data = NULL;
    uint16_t  usr_data_len = 0;
    uint32_t  err_data = (uint32_t)(('!' << 24) | ('R' << 16) | ('R' << 8) | 'E');

    if (_UserSimpleProfile.svcCBs.readAttrCB) {
        _UserSimpleProfile.svcCBs.readAttrCB((uint32_t)conn, &p_usr_data, &usr_data_len);
    }
    else {
        p_usr_data = (uint8_t *)&err_data;
        usr_data_len = 4;
    }

    ret = (usr_data_len == bt_gatt_attr_read(conn, attr, buf, len, offset, p_usr_data, usr_data_len)) ? true : false;
    LOG_I("read data ret: %d, len: %d, data ->", ret, usr_data_len);
    LOG_HEX(p_usr_data, usr_data_len);

    return usr_data_len;
}
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note: when rcvd data, will call this function
 ******************************************************************************/
static ssize_t _USER_SIMPLE_PROFILE_WrtieAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    if(0 == memcmp(buf,c_ucRemoteTestBuff,6))
    {
        ucRemoteTestFlag = 1;
    }
    if(0 == memcmp(buf,c_ucRemoteTestAndriod,2))
    {
        uc_CurConPhoneType = ANDROID;
    }
    else if(0 == memcmp(buf,c_ucRemoteTestIphone,2))
    {
        uc_CurConPhoneType = IPHONE;
    }
    // if (_UserSimpleProfile.svcCBs.writtenAttrCB) {
    //     _UserSimpleProfile.svcCBs.writtenAttrCB((uint32_t)conn, buf, len);
    // }

    return len;
}

static void _USER_SIMPLE_PROFILE_ReadViaMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
{

}
static void _USER_SIMPLE_PROFILE_WrittenViaMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{

}
static void _USER_SIMPLE_PROFILE_NotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable)
{

}
/*******************************************************************************
 End of File
 ******************************************************************************/
