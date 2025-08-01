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
#include "sleep_ctrl.h"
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
uint8_t uc_report_map_change_flag = 0;
uint8_t uc_con_timeout_flag = 0;
uint8_t uc_CurConPhoneType = ANDROID;
uint8_t uc_Fisrt_Con_Flag = 0;
extern uint8_t s_mag_firt_flag;
extern uint8_t  hdr[9];
extern uint8_t a_dev_addr[20][10];
/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/
// bt_bas_get_battery_level()
// bt_bas_set_battery_level(lvl)

#ifdef CONFIG_BT_SMP
extern void bt_storage_kv_init_key_list_info();
void _USER_PROFILE_HIDKB_CCCSetAndCheckCB(uint32_t cn_hdl, const struct bt_gatt_attr * attr);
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
static ssize_t _USER_PENCIL_PROFILE_Read_HidProtocol(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t _USER_PENCIL_PROFILE_Write_HidProtocol(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);

ssize_t _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value);
static void _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID1(const struct bt_gatt_attr *attr, uint16_t value);
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReport_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);

ssize_t _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value);
static void _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID2(const struct bt_gatt_attr *attr, uint16_t value);
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReport_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);

static ssize_t read_hid_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_hid_rpt_map(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t read_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t write_output_rpt(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);
static ssize_t read_output_rpt_ref_info(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset);
static ssize_t write_ctrl_point(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags);

static uint8_t led_status = 0;
static uint8_t ctrl_point = 0;
static const uint8_t ss_rpt_map1[] =
{
    // #######################################
    // ### 第一部分：触摸屏输入报告（Report ID 6）
    // #######################################
  0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    
    // Usage (Touch Screen) - 用途(触摸屏)
    0x09, 0x04,        // USAGE (Touch Screen)
    
    // Collection (Application) - 集合(应用)
    0xA1, 0x01,        // COLLECTION (Application)
    
    // Report ID (1) - 报告ID(1)
    0x85, 0x01,        // REPORT_ID (1)
    
    // Usage Page (Digitizers) - 用途页面(数字转换器)
    0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    
    // Usage (Finger) - 用途(手指)
    0x09, 0x22,        // USAGE (Finger)
    
    // Collection (Logical) - 集合(逻辑)
    0xA1, 0x02,        // COLLECTION (Logical)
    
    // Usage (Tip Switch) - 用途(尖端开关)
    0x09, 0x42,        // USAGE (Tip Switch)
    
    // Logical Minimum (0) - 逻辑最小值(0)
    0x15, 0x00,        // LOGICAL_MINIMUM (0)
    
    // Logical Maximum (1) - 逻辑最大值(1)
    0x25, 0x01,        // LOGICAL_MAXIMUM (1)
    
    // Report Size (1) - 报告大小(1位)
    0x75, 0x01,        // REPORT_SIZE (1)
    
    // Report Count (1) - 报告数量(1)
    0x95, 0x01,        // REPORT_COUNT (1)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage (In Range) - 用途(在范围内)
    0x09, 0x32,        // USAGE (In Range)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage (Touch Valid) - 用途(触摸有效)
    0x09, 0x47,        // USAGE (Touch Valid)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage (Contact Identifier) - 用途(接触标识符)
    0x09, 0x51,        // USAGE (Contact Identifier)
    
    // Report Size (5) - 报告大小(5位)
    0x75, 0x05,        // REPORT_SIZE (5)
    
    // Report Count (1) - 报告数量(1)
    0x95, 0x01,        // REPORT_COUNT (1)
    
    // Logical Minimum (0) - 逻辑最小值(0)
    0x15, 0x00,        // LOGICAL_MINIMUM (0)
    
    // Logical Maximum (5) - 逻辑最大值(5)
    0x25, 0x05,        // LOGICAL_MAXIMUM (5)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage Page (Generic Desktop) - 用途页面(通用桌面)
    0x05, 0x01,        // USAGE_PAGE (Generic Desktop)
    
    // Usage (X) - 用途(X轴)
    0x09, 0x30,        // USAGE (X)
    
    // Report Size (12) - 报告大小(12位)
    0x75, 0x0C,        // REPORT_SIZE (12)
    
    // Report Count (1) - 报告数量(1)
    0x95, 0x01,        // REPORT_COUNT (1)
    
    // Unit Exponent (-2) - 单位指数(-2)
    0x55, 0x0E,        // UNIT_EXPONENT (-2)
    
    // Unit (SI Linear, Length: cm) - 单位(SI线性，长度:厘米)
    0x65, 0x33,        // UNIT (SI Linear, Length: cm)
    
    // Physical Maximum (1000) - 物理最大值(1000)
    0x26, 0xE8, 0x03,  // PHYSICAL_MAXIMUM (1000)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage (Y) - 用途(Y轴)
    0x09, 0x31,        // USAGE (Y)
    
    // Input (Data,Var,Abs) - 输入(数据，变量，绝对值)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // End Collection - 结束集合
    0xC0,              // END_COLLECTION
    
    // End Collection - 结束集合
    0xC0,              // END_COLLECTION
    // #######################################
    // ### 第二部分：媒体控制（Report ID 2）
    // #######################################
    0x05, 0x0C,        // Usage Page (Consumer)
    0x09, 0x01,        // Usage (Consumer Control)
    0xA1, 0x01,        // Collection (Application)
    
    0x85, 0x02,        //   Report ID (2)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (2)
    0x95, 0x8,        //   Report Count (7)
    
    // 控制按钮定义
    0x09, 0xE9,        //     Usage (Volume Increment)
    0x09, 0xEA,        //     Usage (Volume Decrement)

    0x0A, 0x23, 0x02,  //     Usage (AC Home)

    0x09,0x82,       // Usage (Mode Step)

    0x09, 0xB5,        //   用法(Usage): 0xB5 下一曲(Scan Next Track)
    0x09, 0xB6,        //   用法(Usage): 0xB6 上一曲(Scan Previous Track)
    
    0x0A,0x2D,0x02,    //     Usage (AC Zoom In)
    0x0A,0x2E,0x02,    //     Usage (AC Zoom Out)
    
    0x81, 0x06,        //   Input (Data,Var,Rel)
    0xC0,              // End Collection
};
static const uint8_t ss_rpt_map2[] =
{
// Usage Page (Digitizer) - 用途页(数字化仪)
    0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    
    // Usage (Touch Screen) - 用途(触摸屏)
    0x09, 0x05,        // USAGE (Touch Screen)
    
    // Collection (Application) - 集合(应用)
    0xA1, 0x01,        // COLLECTION (Application)
    
    // Report ID (1) - 报告ID(1)
    0x85, 0x01,        // REPORT_ID (1)
    
    // Usage Page (Digitizer) - 用途页(数字化仪)
    0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    
    // Usage (Finger) - 用途(手指)
    0x09, 0x22,        // USAGE (Finger)
    
    // Collection (Logical) - 集合(逻辑)
    0xA1, 0x00,        // COLLECTION (Logical)
    
    // Usage (Tip Switch) and (Barrel Switch) - 用途(尖端开关)和(笔筒开关)
    0x09, 0x42,        // USAGE (Tip Switch)
    0x09, 0x47,        // USAGE (Barrel Switch)
    
    // Logical Minimum (0) - 逻辑最小值(0)
    0x75, 0x01,        // REPORT_SIZE (1)
    0x95, 0x02,        // REPORT_COUNT (2)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage (In Range) - 用途(在范围内)
    0x25, 0x05,        // LOGICAL_MAXIMUM (5)
    0x09, 0x38,        // USAGE (In Range)
    
    // Input (Data,Var,Abs) - 输入(数据,变量,绝对值)
    0x75, 0x06,        // REPORT_SIZE (6)
    0x95, 0x01,        // REPORT_COUNT (1)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // Usage Page (Generic Desktop) - 用途页(通用桌面)
    0x05, 0x01,        // USAGE_PAGE (Generic Desktop)
    
    // Usage (X) and (Y) - 用途(X轴)和(Y轴)
    0x46, 0xDC, 0x05,  // PHYSICAL_MAXIMUM (1500)
    0x35, 0x00,        // PHYSICAL_MINIMUM (0)
    0x26, 0xA9, 0x0A,  // LOGICAL_MAXIMUM (2729)
    0x75, 0x0C,        // REPORT_SIZE (12)
    0x55, 0x0E,        // UNIT_EXPONENT (-2)
    0x65, 0x11,        // UNIT (cm)
    0x09, 0x30,        // USAGE (X)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x46, 0xBC, 0x02,  // PHYSICAL_MAXIMUM (700)
    0x26, 0x54, 0x05,  // LOGICAL_MAXIMUM (1364)
    0x09, 0x31,        // USAGE (Y)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    
    // End Collection - 结束集合
    0xC0,              // END_COLLECTION
    
    // (以下部分重复了之前的数字化仪配置，可能是多指触控支持)
    // (The following section repeats the previous digitizer configuration, possibly for multi-touch support)
    0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    0x09, 0x22,        // USAGE (Finger)
    0xA1, 0x00,        // COLLECTION (Logical)
    0x09, 0x42,        // USAGE (Tip Switch)
    0x09, 0x47,        // USAGE (Barrel Switch)
    0x75, 0x01,        // REPORT_SIZE (1)
    0x95, 0x02,        // REPORT_COUNT (2)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x25, 0x05,        // LOGICAL_MAXIMUM (5)
    0x09, 0x38,        // USAGE (In Range)
    0x75, 0x06,        // REPORT_SIZE (6)
    0x95, 0x01,        // REPORT_COUNT (1)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x05, 0x01,        // USAGE_PAGE (Generic Desktop)
    0x46, 0xDC, 0x05,  // PHYSICAL_MAXIMUM (1500)
    0x35, 0x00,        // PHYSICAL_MINIMUM (0)
    0x26, 0xA9, 0x0A,  // LOGICAL_MAXIMUM (2729)
    0x75, 0x0C,        // REPORT_SIZE (12)
    0x55, 0x0E,        // UNIT_EXPONENT (-2)
    0x65, 0x11,        // UNIT (cm)
    0x09, 0x30,        // USAGE (X)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x46, 0xBC, 0x02,  // PHYSICAL_MAXIMUM (700)
    0x26, 0x54, 0x05,  // LOGICAL_MAXIMUM (1364)
    0x09, 0x31,        // USAGE (Y)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0xC0,              // END_COLLECTION
    
    // (第三次重复数字化仪配置)
    // (Third repetition of digitizer configuration)
    0x05, 0x0D,        // USAGE_PAGE (Digitizers)
    0x09, 0x22,        // USAGE (Finger)
    0xA1, 0x00,        // COLLECTION (Logical)
    0x09, 0x42,        // USAGE (Tip Switch)
    0x09, 0x47,        // USAGE (Barrel Switch)
    0x75, 0x01,        // REPORT_SIZE (1)
    0x95, 0x02,        // REPORT_COUNT (2)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x25, 0x05,        // LOGICAL_MAXIMUM (5)
    0x09, 0x38,        // USAGE (In Range)
    0x75, 0x06,        // REPORT_SIZE (6)
    0x95, 0x01,        // REPORT_COUNT (1)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x05, 0x01,        // USAGE_PAGE (Generic Desktop)
    0x46, 0xDC, 0x05,  // PHYSICAL_MAXIMUM (1500)
    0x35, 0x00,        // PHYSICAL_MINIMUM (0)
    0x26, 0xA9, 0x0A,  // LOGICAL_MAXIMUM (2729)
    0x75, 0x0C,        // REPORT_SIZE (12)
    0x55, 0x0E,        // UNIT_EXPONENT (-2)
    0x65, 0x11,        // UNIT (cm)
    0x09, 0x30,        // USAGE (X)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x46, 0xBC, 0x02,  // PHYSICAL_MAXIMUM (700)
    0x26, 0x54, 0x05,  // LOGICAL_MAXIMUM (1364)
    0x09, 0x31,        // USAGE (Y)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0xC0,              // END_COLLECTION
    
    // Usage Page (Button) - 用途页(按钮)
    0x05, 0x09,        // USAGE_PAGE (Button)
    0x25, 0x01,        // LOGICAL_MAXIMUM (1)
    0x19, 0x01,        // USAGE_MINIMUM (Button 1)
    0x29, 0x02,        // USAGE_MAXIMUM (Button 2)
    0x95, 0x02,        // REPORT_COUNT (2)
    0x75, 0x01,        // REPORT_SIZE (1)
    0x81, 0x02,        // INPUT (Data,Var,Abs)
    0x95, 0x06,        // REPORT_COUNT (6)
    0x81, 0x01,        // INPUT (Cnst,Ary,Abs)
    
    // End Collection - 结束集合
    0xC0,              // 
    
    // #######################################
    // ### 第二部分：媒体控制（Report ID 2）
    // #######################################
    0x05, 0x0C,        // Usage Page (Consumer)
    0x09, 0x01,        // Usage (Consumer Control)
    0xA1, 0x01,        // Collection (Application)
    
    0x85, 0x02,        //   Report ID (2)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x06,        //   Report Count (5)
    
    // 控制按钮定义
    0x09, 0xE9,        //     Usage (Volume Increment)
    0x09, 0xEA,        //     Usage (Volume Decrement)
    0x09, 0x40,        //     Usage (Menu)
    0x09, 0xB6,        //     USAGE (Scan Previous Track)
    0x09, 0xB5,        //     USAGE (Scan Next Track)
    0x09, 0xCD,        //     USAGE (Usage (Play/Pause)
    0x81, 0x06,        //   Input (Data,Var,Rel)
    0xC0,              // End Collection

};

static USER_PROFILE_HIDKB_ts _UserProfileHidKB =
{
    .enNotify = {false, false},
    .ntfChangedCB = {NULL, NULL}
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
        /* HID Protocol */
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_PROTOCOL_MODE,
                            BT_GATT_CHRC_READ | BT_GATT_CHRC_WRITE_WITHOUT_RESP, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE,
                            _USER_PENCIL_PROFILE_Read_HidProtocol, _USER_PENCIL_PROFILE_Write_HidProtocol, NULL),

    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT,
                            BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY, BT_GATT_PERM_READ_ENCRYPT,
                            _USER_PENCIL_PROFILE_Read_HidInputReport_ID1, NULL, NULL),

    BT_GATT_CCC_EXT(_HidKBSvc, _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID1,
                BT_GATT_PERM_READ_ENCRYPT | BT_GATT_PERM_WRITE_ENCRYPT, _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID1),

    BT_GATT_DESCRIPTOR(BT_UUID_HIDS_REPORT_REF,
                            BT_GATT_PERM_READ,
                            _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID1, NULL, NULL),

    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT,
                            BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY, BT_GATT_PERM_READ_ENCRYPT,
                            _USER_PENCIL_PROFILE_Read_HidInputReport_ID2, NULL, NULL),

    BT_GATT_CCC_EXT(_HidKBSvc, _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID2,
                BT_GATT_PERM_READ_ENCRYPT | BT_GATT_PERM_WRITE_ENCRYPT, _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID2),

    BT_GATT_DESCRIPTOR(BT_UUID_HIDS_REPORT_REF,
                            BT_GATT_PERM_READ,
                            _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID2, NULL, NULL),

    /* HID Report Map */
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_REPORT_MAP,
                            BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                            read_hid_rpt_map, NULL, NULL),
    /* HID Information */
    BT_GATT_CHARACTERISTIC(BT_UUID_HIDS_INFO,
                            BT_GATT_CHRC_READ, BT_GATT_PERM_READ,
                            read_hid_info, NULL, NULL),
);



/******************************************************************************
 Local Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Function Definition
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
int userProfile_HidKB_Notify(uint32_t conn_handle, uint8_t *data, uint8_t report_id)
{
    int ret = -1;
    if  (1)  {
        BLE_NOTIFY_PARAMS_ts params;
        memset(&params, 0, sizeof(params));
        params.func = NULL;
        uint8_t report_id1_len = 0;

        if (ANDROID == uc_CurConPhoneType)
        {
            report_id1_len = 4;
        }
        else
        {
            report_id1_len = 13;
        }
        if(UPP_ID1 == report_id)
        {
            params.attr = &_HidKBSvc.attrs[3];
            params.data = &data[0];
            params.len = report_id1_len;
            ret = tsBleSlave_Notify_ViaNtfParam(conn_handle, &params);
        }
        else if(UPP_ID2 == report_id)
        {
            params.attr = &_HidKBSvc.attrs[7];
            params.data = &data[report_id1_len];
            params.len = 2;
            ret = tsBleSlave_Notify_ViaNtfParam(conn_handle, &params);
        }
    }

    return ret;
}
// /******************************************************************************
//  * Function:
//  * PreCondition:
//  * Input:
//  * Output:
//  * Return:
//  * Side Effects:
//  * Overview:
//  * Note:
//  ******************************************************************************/
// void _USER_PROFILE_HIDKB_CCCSetAndCheckCB(uint32_t cn_hdl, const struct bt_gatt_attr * attr)
// {
//     struct bt_conn * conn_info = (struct bt_conn *)cn_hdl;

//     uint16_t h = bt_gatt_attr_get_handle(attr);
//     bt_storage_kv_is_ccc_item_set(h, conn_info->id, &conn_info->le.dst);

//     // if ((false == _UserProfileHidKB.enNotify) && bt_storage_kv_is_ccc_item_set(h, conn_info->id, &conn_info->le.dst)) {
//         memset(_UserProfileHidKB.enNotify,1,6);
//     // }
// }
/******************************************************************************
 * Function:
 * PreCondition:
 * Input:
 * Return:
 * Output:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userProfile_HidKB_ChkAndSet_CCC(uint32_t conn_handle)
{
    // _USER_PROFILE_HIDKB_CCCSetAndCheckCB(conn_handle, &_HidKBSvc.attrs[7]);
    // _USER_PROFILE_HIDKB_CCCSetAndCheckCB(conn_handle, &_HidKBSvc.attrs[11]);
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
static ssize_t _USER_PENCIL_PROFILE_Read_HidProtocol(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    LOG_I("hid protocol read req len: %d, offset: %d, buf:", len, offset);
    LOG_I("attr[%p] .handle: %04X/%04X, uuid:{type: 0x%02X, val: 0x%02X}", attr, bt_gatt_attr_get_handle(attr), attr->handle, BT_UUID_16(attr->uuid)->uuid.type, BT_UUID_16(attr->uuid)->val);

    return len;
    // uint8_t hid_info[] = {0x11, 0x01, 0x00, 0x01};
    // return bt_gatt_attr_read(conn, attr, buf, len, offset, hid_info, sizeof(hid_info));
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
static ssize_t _USER_PENCIL_PROFILE_Write_HidProtocol(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    LOG_I("hid protocol write req len: %d, offset: %d, flags: %d, buf:", len, offset, flags);
    LOG_I("attr[%p] .handle: %04X/%04X, uuid:{type: 0x%02X, val: 0x%02X}", attr, bt_gatt_attr_get_handle(attr), attr->handle, BT_UUID_16(attr->uuid)->uuid.type, BT_UUID_16(attr->uuid)->val);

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
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReport_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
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
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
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
static void _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID1(const struct bt_gatt_attr *attr, uint16_t value)
{
    LOG_I("hid input report id1 ccc value: %04X", value);
    _UserProfileHidKB.enNotify[UPP_ID1] = (value == BT_GATT_CCC_NOTIFY) ? true : false;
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
ssize_t _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID1(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value)
{
    LOG_I("hid input report id1 ccc write: %04X", value);
    uint16_t hdl = bt_gatt_attr_get_handle(attr);

    if (value) {
        bt_storage_kv_add_ccc_item(hdl, conn->id, &conn->le.dst);
    }
    else {
        bt_storage_kv_del_ccc_item(hdl, conn->id, &conn->le.dst);
    }

    return sizeof(value);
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
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReport_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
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
static ssize_t _USER_PENCIL_PROFILE_Read_HidInputReportRef_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, void *buf, uint16_t len, uint16_t offset)
{
    uint8_t ref_info[] = {0x02, 0x01};  //rpt id, type(1: input)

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
static void _USER_PENCIL_PROFILE_HidInputReport_CCC_Changed_ID2(const struct bt_gatt_attr *attr, uint16_t value)
{
    LOG_I("hid input report id2 ccc value: %04X", value);
    _UserProfileHidKB.enNotify[UPP_ID2] = (value == BT_GATT_CCC_NOTIFY) ? true : false;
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
ssize_t _USER_PENCIL_PROFILE_HidInputReport_CCC_Write_ID2(struct bt_conn *conn, const struct bt_gatt_attr *attr, uint16_t value)
{

    LOG_I("hid input report id2 ccc write: %04X", value);
    uint16_t hdl = bt_gatt_attr_get_handle(attr);

    if (value) {
        LOG_I("hid input 2");
        bt_storage_kv_add_ccc_item(hdl, conn->id, &conn->le.dst);
    }
    else {
        LOG_I("hid input 22");
        bt_storage_kv_del_ccc_item(hdl, conn->id, &conn->le.dst);
    }

    return sizeof(value);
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
    uint8_t hid_info[] = {0x11, 0x01, 0x00, 0x01};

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
static ssize_t write_ctrl_point(struct bt_conn *conn, const struct bt_gatt_attr *attr, const void *buf, uint16_t len, uint16_t offset, uint8_t flags)
{
    uint8_t *value = attr->user_data;

    if (offset + len > sizeof(ctrl_point)) {
        return BT_GATT_ERR(BT_ATT_ERR_INVALID_OFFSET);
    }

    *value = *(uint8_t *)buf;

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
    if (IPHONE == uc_CurConPhoneType)
    {
        LOG_I("iphone report map read");
        return bt_gatt_attr_read(conn, attr, buf, len, offset, ss_rpt_map2, sizeof(ss_rpt_map2));
    }
    else
    {
        LOG_I("andrio report map read");
        return bt_gatt_attr_read(conn, attr, buf, len, offset, ss_rpt_map1, sizeof(ss_rpt_map1));
    }
}

/*******************************************************************************
 End of File
 ******************************************************************************/
