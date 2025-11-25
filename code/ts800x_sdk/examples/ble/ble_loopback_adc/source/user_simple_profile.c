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
#include "user_slave.h"
#include "log.h"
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
    /* Svc Name */
    _XDataSvc,
    /* Service Attribute Type and Attribute Permission */
    BT_GATT_PRIMARY_SERVICE
    (
        BT_UUID_DECLARE_16(BLE_XDATA_SVC_UUID)          /* Service Attribute Value*/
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
    #if 0
    const struct bt_gatt_attr *attr;
    for (uint8_t i = 0; i < _XDataSvc.attr_count; i++) {
        attr = &_XDataSvc.attrs[i];
        LOG_I("svc_attr[%d]uuid = {type: 0x%02X, val: 0x%02X}", i, BT_UUID_16(attr->uuid)->uuid.type, BT_UUID_16(attr->uuid)->val);
    }
    #endif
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
USER_SIMPLE_PROFILE_ts *userSimpleProfile_Get_SvcInfo()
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
    if (_UserSimpleProfile.enableNotify) {
        BLE_NOTIFY_PARAMS_ts params;
        memset(&params, 0, sizeof(params));
        params.attr = bt_gatt_find_by_uuid(_XDataSvc.attrs, _XDataSvc.attr_count, BT_UUID_DECLARE_16(BLE_XDATA_SVC_RD_UUID));
//        params.attr = &_XDataSvc.attrs[3];
        params.data = data;
        params.len = len;
        params.func = NULL;
        ret = tsBleSlave_Notify_ViaNtfParam(conn_handle, &params);
    }
    else {
        ret = -1;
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
    if (_UserSimpleProfile.svcCBs.writtenAttrCB) {
        _UserSimpleProfile.svcCBs.writtenAttrCB((uint32_t)conn, buf, len);
    }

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
