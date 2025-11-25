/******************************************************************************
 * @file:   user_profile_hidkb.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_profile_hidkb source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_profile_hidkb.h"
#include "log.h"

#include "ts800x_config.h"

#ifdef TS_BLE_HOST_V0
#include "host/att.h"
#endif
#ifdef CONFIG_BT_SMP
#include "smp.h"
#include "services/bas.h"
#include "services/dis.h"
#include "services/gap_svc.h"
#include "services/gatt_svc.h"
#else
#error "hid deive must enable [CONFIG_BT_SMP]!"
#endif
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
// bt_bas_get_battery_level()
// bt_bas_set_battery_level(lvl)

#ifdef CONFIG_BT_SMP
extern void bt_storage_kv_init_key_list_info();
ssize_t _USER_PROFILE_HIDKB_CCCWriteCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value);
void _USER_PROFILE_HIDKB_ResetSmpFlash();
void _USER_PROFILE_HIDKB_DelKey_FromFlash(uint8_t id, bt_addr_le_t * addr);
#endif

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
static void _USER_PROFILE_HIDKB_ReadViaMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_PROFILE_HIDKB_WrittenViaMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_PROFILE_HIDKB_NotifyChanged(/*uint32_t conn_handle,*/bool notify_enable);

static void _USER_PROFILE_HIDKB_CCCWriteReqCB(const struct bt_gatt_attr *attr, uint16_t value);

static ssize_t read_hid_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_hid_rpt_map(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_input_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t write_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);
static ssize_t read_rpt_ref_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_output_rpt_ref_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t write_ctrl_point(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);

static uint8_t led_status = 0;
static uint8_t ctrl_point = 0;
static const uint8_t ss_rpt_map[] =
{
    0x05, 0x01,                    // Usage Page (Generic Desktop)
    0x09, 0x06,                    // Usage (Keyboard)
    0xa1, 0x01,                    // Collection (Application)
    0x85,  0x01,                   // Report ID 1

    // Modifier byte
    0x75, 0x01,                    //   Report Size (1)
    0x95, 0x08,                    //   Report Count (8)
    0x05, 0x07,                    //   Usage Page (Key codes)
    0x19, 0xe0,                    //   Usage Minimum (Keyboard LeftControl)
    0x29, 0xe7,                    //   Usage Maxium (Keyboard Right GUI)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x25, 0x01,                    //   Logical Maximum (1)
    0x81, 0x02,                    //   Input (Data, Variable, Absolute)

    // Reserved byte
    0x75, 0x01,                    //   Report Size (1)
    0x95, 0x08,                    //   Report Count (8)
    0x81, 0x03,                    //   Input (Constant, Variable, Absolute)

    // LED report + padding
    0x95, 0x05,                    //   Report Count (5)
    0x75, 0x01,                    //   Report Size (1)
    0x05, 0x08,                    //   Usage Page (LEDs)
    0x19, 0x01,                    //   Usage Minimum (Num Lock)
    0x29, 0x05,                    //   Usage Maxium (Kana)
    0x91, 0x02,                    //   Output (Data, Variable, Absolute)

    0x95, 0x01,                    //   Report Count (1)
    0x75, 0x03,                    //   Report Size (3)
    0x91, 0x03,                    //   Output (Constant, Variable, Absolute)

    // Keycodes
    0x95, 0x06,                    //   Report Count (6)
    0x75, 0x08,                    //   Report Size (8)
    0x15, 0x00,                    //   Logical Minimum (0)
    0x25, 0xff,                    //   Logical Maximum (1)
    0x05, 0x07,                    //   Usage Page (Key codes)
    0x19, 0x00,                    //   Usage Minimum (Reserved (no event indicated))
    0x29, 0xff,                    //   Usage Maxium (Reserved)
    0x81, 0x00,                    //   Input (Data, Array)

    0xc0,                          // End collection
};

static USER_PROFILE_HIDKB_ts _UserProfileHidKB =
{
    .enNotify = false,
    .svcCBs =
    {
        .readAttrCB = _USER_PROFILE_HIDKB_ReadViaMaster,
        .writtenAttrCB = _USER_PROFILE_HIDKB_WrittenViaMaster,
        .notifyChangedCB = _USER_PROFILE_HIDKB_NotifyChanged,
        .notifyCB = NULL,
    }
};

/* data transfer Service Declaration */
BT_GATT_SERVICE_DEFINE
(
    /* Svc Name */
    _HidKBSvc,
    /* Service Attribute Type and Attribute Permission */
    BT_GATT_PRIMARY_SERVICE
    (
        BT_UUID_DECLARE_16(BT_UUID_HIDS_VAL)          /* Service Attribute Value*/
    ),
    /* HID Information */
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_INFO,
                            BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                            read_hid_info, NULL, NULL),
    /* HID Report Map */
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT_MAP,
                            BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                            read_hid_rpt_map, NULL, NULL),

    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT,
                            BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY, BT_GATT_PERM_READ_ENCRYPT,
                            read_input_rpt, NULL, NULL),

    BT_GATT_CCC_EXT(_HidKBSvc, _USER_PROFILE_HIDKB_CCCWriteReqCB,
                BT_GATT_PERM_READ_ENCRYPT | BT_GATT_PERM_WRITE_ENCRYPT, _USER_PROFILE_HIDKB_CCCWriteCB),

    BT_GATT_DESCRIPTOR(BT_UUID_HIDS_REPORT_REF,
                            BT_GATT_PERM_READ,
                            read_rpt_ref_info, NULL, NULL),

    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT,
                            BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE, BT_GATT_PERM_READ_ENCRYPT | BT_GATT_PERM_WRITE_ENCRYPT,
                            read_output_rpt, write_output_rpt, NULL),

    BT_GATT_DESCRIPTOR(BT_UUID_HIDS_REPORT_REF,
                            BT_GATT_PERM_READ,
                            read_output_rpt_ref_info, NULL, NULL),

    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_CTRL_POINT,
                            BT_GATT_CHRC_WRITE_WITHOUT_RESP, BT_GATT_PERM_WRITE,
                            NULL, write_ctrl_point, &ctrl_point)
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
void user_hid_svc_clear(void)
{
	memset(cfg__HidKBSvc, 0, sizeof(cfg__HidKBSvc));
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
void userProfile_HidKB_AddSvcItems(void)
{
    tsBleSlave_AddSvcToList(&_HidKBSvc);
    tsBleSlave_AddSvcToList(&_1_gatt_svc);
    tsBleSlave_AddSvcToList(&_2_gap_svc);
    tsBleSlave_AddSvcToList(&dis_svc);
    tsBleSlave_AddSvcToList(&bas_svc);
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
USER_PROFILE_HIDKB_ts *userSimpleProfile_Get_SvcInfo()
{
    return (void *)&_UserProfileHidKB;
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
void userProfile_HidKB_RegistCBs(GATT_WRITTEN_RES_CB_t writtenCB, GATT_READ_REQ_CB_t readCB, GATT_NOTIFY_CHANGED_CB_t changedCB)
{
    _UserProfileHidKB.svcCBs.writtenAttrCB = writtenCB;
    _UserProfileHidKB.svcCBs.readAttrCB = readCB;
    _UserProfileHidKB.svcCBs.notifyChangedCB = changedCB;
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
int userProfile_HidKB_Notify(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    int ret = -1;
    if (_UserProfileHidKB.enNotify) {
        BLE_NOTIFY_PARAMS_ts params;
        memset(&params, 0, sizeof(params));

        params.attr = &_HidKBSvc.attrs[5];
        params.data = data;
        params.len = len;
        params.func = NULL;
        ret = tsBleSlave_Notify_ViaNtfParam(conn_handle, &params);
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
void userProfile_HidKB_ChkAndSet_CCC(uint32_t conn_handle)
{
    struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
    uint16_t h = bt_gatt_attr_get_handle(&_HidKBSvc.attrs[7]);
    bool kv_set = false;

    if ((false == _UserProfileHidKB.enNotify) && (kv_set = bt_storage_kv_is_ccc_item_set(h, conn_info->id, &conn_info->le.dst))) {
        _UserProfileHidKB.enNotify = 1;
    }
    LOG_I("hid ccc set & chk: %s, notifyState: %d", kv_set ? "succ" : "fail", _UserProfileHidKB.enNotify);
    _UserProfileHidKB.svcCBs.notifyChangedCB(_UserProfileHidKB.enNotify);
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
static ssize_t read_hid_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    uint8_t hid_info[] = {0x01, 0x01, 0x00, 0x02};

    return bt_gatt_attr_read(conn, attr, buf, len, offset, hid_info, sizeof(hid_info));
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
static ssize_t read_hid_rpt_map(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, ss_rpt_map, sizeof(ss_rpt_map));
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
static ssize_t read_input_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, buf, len, offset, NULL, 0);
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
static ssize_t read_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    return bt_gatt_attr_read(conn, attr, &led_status, 1, offset, NULL, 0);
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
static ssize_t write_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    led_status = *(uint8_t *)buf;

    LOG_I("Master wrtie value: %x", led_status);

    return len;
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
static ssize_t read_rpt_ref_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    uint8_t ref_info[] = {0x01, 0x01};  //rpt id, type(1: input)

    return bt_gatt_attr_read(conn, attr, buf, len, offset, ref_info, sizeof(ref_info));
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
static ssize_t read_output_rpt_ref_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    uint8_t ref_info[] = {0x01, 0x02};  //rpt id, type(2: output)

    return bt_gatt_attr_read(conn, attr, buf, len, offset, ref_info, sizeof(ref_info));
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
static ssize_t write_ctrl_point(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    uint8_t *value = attr->user_data;

    if (offset + len > sizeof(ctrl_point)) {
        return BT_GATT_ERR(BT_ATT_ERR_INVALID_OFFSET);
    }

    *value = *(uint8_t *)buf;

    return len;
}
#if defined(TS_BLE_V0_2_0) && defined(CONFIG_BT_SMP)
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
void _USER_PROFILE_HIDKB_ResetSmpFlash()
{
    bt_storage_kv_init_key_list_info();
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
void _USER_PROFILE_HIDKB_DelKey_FromFlash(uint8_t cnnt_id, bt_addr_le_t * addr)
{
    struct bt_keys * tmp_key = bt_keys_find_addr(cnnt_id, addr);

    if (tmp_key) bt_keys_clear(tmp_key);
}
#ifdef CONFIG_BT_FIXED_PASSKEY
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
int bt_passkey_set(unsigned int passkey);
int userProfile_HidKB_SetFixedPasskey(uint32_t pk)
{
    return bt_passkey_set(pk);
}
#endif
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
ssize_t _USER_PROFILE_HIDKB_CCCWriteCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value)
{
    uint16_t hdl = bt_gatt_attr_get_handle(attr);

    if (value)
    {
        bt_storage_kv_add_ccc_item(hdl, conn->id, &conn->le.dst);
    }
    else
    {
        bt_storage_kv_del_ccc_item(hdl, conn->id, &conn->le.dst);
    }

    return sizeof(value);
}
#endif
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
static void _USER_PROFILE_HIDKB_ReadViaMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
{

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
static void _USER_PROFILE_HIDKB_WrittenViaMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{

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
static void _USER_PROFILE_HIDKB_NotifyChanged(/*uint32_t conn_handle,*/bool notify_enable)
{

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
static void _USER_PROFILE_HIDKB_CCCWriteReqCB(const struct bt_gatt_attr *attr, uint16_t value)
{
    _UserProfileHidKB.enNotify = (value == BT_GATT_CCC_NOTIFY) ? true : false;

    _UserProfileHidKB.svcCBs.notifyChangedCB(_UserProfileHidKB.enNotify);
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
static ssize_t _USER_PROFILE_HIDKB_ReadAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    int ret = 0;
    const uint8_t *p_usr_data   = NULL;
    uint16_t  usr_data_len = 0;
    uint32_t  err_data = (uint32_t)(('!' << 24) | ('R' << 16) | ('R' << 8) | 'E');

    if (_UserProfileHidKB.svcCBs.readAttrCB) {
        _UserProfileHidKB.svcCBs.readAttrCB((uint32_t)conn, &p_usr_data, &usr_data_len);
    }
    else {
        p_usr_data = (uint8_t *)&err_data;
        usr_data_len = 4;
    }

    ret = (usr_data_len == bt_gatt_attr_read(conn, attr, buf, len, offset, p_usr_data, usr_data_len)) ? 0 : ret;
    LOG_I("read data ret: %d, len: %d, data ->", ret, usr_data_len);
    LOG_HEX(p_usr_data, usr_data_len);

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
 * Note: when rcvd data, will call this function
 ******************************************************************************/
static ssize_t _USER_PROFILE_HIDKB_WrtieAttrCB(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    if (_UserProfileHidKB.svcCBs.writtenAttrCB) {
        _UserProfileHidKB.svcCBs.writtenAttrCB((uint32_t)conn, buf, len);
    }

    return len;
}
/*******************************************************************************
 End of File
 ******************************************************************************/
