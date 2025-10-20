/******************************************************************************
 * @file:   user_slave.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_slave source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_slave.h"
#include "user_profile_hidkb.h"
#include "log.h"
#include "ts800x_vtimer.h"
#include "key_ctrl.h"
#include "sleep_ctrl.h"
#include "ts800x_config.h"
#include "task_fun.h"
#include "ts800x_flash.h"
#include "led_ctrl.h"
#include "queue.h"
#ifdef CONFIG_BT_SMP
#include "smp.h"
#else
#error "hid deive must enable [CONFIG_BT_SMP]!"
#endif
#include "roles/ts_ble_master.h"
#include "pdu.h"
#include "host/gatt.h"
#include "host/att.h"
#include "v0_2_0/host/conn.h"
#include "fota_profile.h"
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/
extern uint8_t uc_poweroff_flag;
extern uint32_t ul_DeepSleep_Cnt;
extern uint8_t uc_con_timeout_flag;
extern uint8_t uc_Fisrt_Con_Flag;
/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define DFT_SLP_CONN_INTVL  40     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_LATENCY    0       // 1
#define DFT_SLP_CONN_TIMEOUT    300     // 600 * 10ms

#define ENTER_SLP_CONN_INTVL    40

#define DEF_SLP_ADV_MIN_INTVL   64
#define DEF_SLP_ADV_MAX_INTVL   64

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

#define TIME_CNT 5

/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef struct
{
    uint32_t connHandle;
    bool enNotify;
} SLAVE_ts;

static uint8_t  s_ucMagShrOverSleepFlag = 0;
static uint16_t s_ucCon_intvl = 0;
static uint16_t change_con_interval_cnt = 0;
static uint8_t s_ucNotSleep_flag = false;//连接8S后才能进入休眠
uint8_t s_mag_firt_flag = false;//回连后首次按下变焦按键标志
uint8_t uc_con_flag = false;
uint8_t uc_changing_intavl_flag = 0;
static bool f_CameraEnFlag = 0;

static uint8_t key_hid_type = TYPE_NULL;//按键功能类型
uint8_t key_hid_procing = NONE;//按键处理状态
uint8_t key_hid_update = 0;//按键
static volatile uint16_t uc_key_proc_num = 0;
static uint8_t s_ucOrdenFlag = 0;
// uint8_t a_dev_addr[50][7] = {0};
// uint8_t hdr[6] = {0};

static const struct bt_uuid_128 app_ancs_svc_uuid128 = {
        .uuid = {BT_UUID_TYPE_128},
        .val = {BT_UUID_128_ENCODE(0x7905F431, 0xB5CE, 0x4E99, 0xA40F, 0x4B1E122D00D0)}};
/******************************************************************************
 Local Const Definition
 ******************************************************************************/
static void app_send_conn_addr(struct bt_conn * conn_info)
{
   
    if (conn_info->le.dst.type != 0) return;
    uint8_t *p_addr = conn_info->le.dst.a.val;
    LOG_HEX((void *)p_addr, 9);
}

void app_pairing_complete(struct bt_conn *conn_info, bool bonded)
{
    app_send_conn_addr(conn_info);
}

struct bt_conn_auth_info_cb conn_auth_cb =
{
    .pairing_complete = app_pairing_complete
};

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static uint32_t last_tx_tm = 0;

static SLAVE_ts _SlaveCtrl = {0};

/* Advertising data info */
static uint8_t _ADTypeData_ADFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _ADTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BT_UUID_HIDS_VAL)};
static BLE_AD_ts _AdvData[] =
{
    {
        .type = (BT_DATA_FLAGS),
        .data_len = sizeof(_ADTypeData_ADFlags),
        .data = (const uint8_t *)(_ADTypeData_ADFlags)
    },
    {
        .type = (BT_DATA_UUID16_ALL),
        .data_len = sizeof(_ADTypeData_SvcUuid),
        .data = (const uint8_t *)(_ADTypeData_SvcUuid)
    },
    {
        .type = (BT_DATA_GAP_APPEARANCE),
        .data_len = sizeof((const uint8_t[]){BT_UUID_16_ENCODE(CONFIG_BT_DEVICE_APPEARANCE)}),
        .data = ((const uint8_t[]){BT_UUID_16_ENCODE(CONFIG_BT_DEVICE_APPEARANCE)})
    },
    {
        .type = (BT_DATA_NAME_SHORTENED),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    },
};

/* Scan response data info */
static uint8_t _SRTypeData_SRFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _SRTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BT_UUID_HIDS_VAL)};
static BLE_AD_ts _ScanResData[] =
{
    {
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    }
};


/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void userSlave_SendHidReportIphonNtf(uint8_t report_id,uint8_t pen_finger1, uint8_t pen1_x, uint8_t pen1_xy, uint8_t pen1_y, uint8_t pen_finger2, uint8_t pen2_x, uint8_t pen2_xy, uint8_t pen2_y, uint8_t media_keys);
static void userSlave_SendHidReportAndroidNtf(uint8_t report_id, uint8_t touch_sts, uint16_t x, uint16_t xy, uint16_t y, uint8_t media_keys1, uint8_t media_keys2);
static void userSlave_ConSleep(void);
static void userSlave_KEY_ProcConIntvl(void);
static bool userSlave_Chk_Ancs_Svc(void);
static void userSlave_EnterSleep(void);
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/******************************************************************************
 * Function:void userSever_AdvIntervalChange(uint16_t adv_interval)
 * PreCondition:改变广播江间隔
 * Input:广播间隔
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
void userSever_AdvIntervalChange(uint16_t adv_interval)
{
    if(0 == _SlaveCtrl.connHandle)
    {
        tsBleSlave_Set_AdvEnable(false);
        tsBleSlave_Set_AdvInterval(adv_interval, adv_interval);
        tsBleSlave_Set_AdvEnable(true);
    }
}
/******************************************************************************
 * Function:uint32_t userSever_GetConHandle(void)
 * PreCondition:获取蓝牙连接状态
 * Input:
 * Output:
 * Return:0-未来连接  thoer-连接句柄
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
uint32_t userSever_GetConHandle(void)
{
    return _SlaveCtrl.connHandle;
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
 static void _USER_MASTER_SvcDiscCB(uint32_t conn_handle, uint16_t uuid_attr_handle, const BLE_UUID_ts *uuid, bool disc_done)
{
    // uc_con_flag = 1;
    static uint8_t disc_cnt = 0;
    if (disc_done)
    {
        disc_cnt++;
        if(5 < disc_cnt)
        {
            uc_CurConPhoneType = ANDROID;
            LOG_I("client maybe is Android!");
            disc_cnt = 0;
        }
        else
        {
            userSlave_Chk_Ancs_Svc();
        }
    }
    else
    {
        uc_CurConPhoneType = IPHONE;
        LOG_I("client maybe is ios!");
    }
}
 /******************************************************************************
 * Function:bool userSlave_Chk_Ancs_Svc(void)
 * PreCondition:反向服务发现，识别连接的手机是否位IOS
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static bool userSlave_Chk_Ancs_Svc(void)
{

	if(_SlaveCtrl.connHandle == BLE_INVALID_CONN_HANDLE)
		return FALSE;
    if(0 == tsBleMaster_SvcInfo_Discover(_SlaveCtrl.connHandle, 1, (struct bt_uuid *)&app_ancs_svc_uuid128, BT_GATT_DISCOVER_PRIMARY, _USER_MASTER_SvcDiscCB))
    {
        return TRUE;
    }
    return FALSE;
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
void userSlave_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
{
    switch (dev_evt_type) {
        case DEVEVT_FAIL: {
            LOG_E("Ble init NG (err %d)\n", result);
            break;
        }
        case DEVEVT_INIT: {
            LOG_I("Ble initializing!");
            /* mac addr must be set before ble ready */
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;

            // TODO user can set adv param, or start adv/scan
            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0/*ARRAY_SIZE(_ScanResData)*/);
            userProfile_HidKB_AddSvcItems();
            ts_fota_svc_AddSvcItems();

            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
            tsBleSlave_Set_AdvInterval(64, 64);
            tsBleSlave_Set_AdvEnable(true);
            bt_conn_auth_info_cb_register(&conn_auth_cb);
            break;
        }
        case DEVEVT_ADV: {
            LOG_I("Ble adv turn %s!!", (result ? "on" : "off"));
            break;
        }
        default:
            break;
    }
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
void userSlave_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            _SlaveCtrl.connHandle = conn_handle;
            LOG_I("conn_handle:%d",conn_handle);
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);

            struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
            LOG_I("conn_info.->le.dst:%x",conn_info->le.dst);
            // when SMP and support muti-connection:
            // when bt addr is same: id must be unique and when re-connected must keep same with the last one
            // when bt addr is unique, id set to 0
            userSlave_Chk_Ancs_Svc();
            conn_info->id = 0;
            ul_DeepSleep_Cnt = 0;           //清除空闲超时休眠计数

            key_hid_update = 0;             //按键状态更新
            key_hid_procing = NONE;         //清除按键处理计数值
            key_hid_type = TYPE_NULL;       //清除按键状态
            f_CameraEnFlag = 0;           //清除拍照状态

            s_ucNotSleep_flag = true;       //连接8秒后才能进休眠
            uc_sys_con_sleep_flag = true;   //连接休眠状态标志
            change_con_interval_cnt = 0;

            task_Init();                    //外设和缓存初始化
            if(LED_LOW_POWWER_STS != taskFUN_GetLedType())
            {
                taskFUN_ChangeLedType(LED_SPEED_CON);   //连接状态灯
                keyCtrl_Enable(KEY_ALL);        // 使能全按键
                LOG_I("key enable------");
            }
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.enNotify = false;
            last_tx_tm = 0;
            ul_DeepSleep_Cnt = 0;               //清除超时休眠计数
            uc_sys_con_sleep_flag = false;      //清除连接休眠状态
            key_hid_procing = NONE;             //清除按键处理计数值

            task_Init();                        //外设和缓存初始化
            TS800X_SLEEP_FLAG_CLR();            //清除休眠控制状态
            /* 仅使能电源键 */
            keyCtrl_Disable(KEY_ALL);
            keyCtrl_Enable(KEY_PWR);

            if(LED_SPEED_TURNOFF == taskFUN_GetLedType())
            {
                taskFUN_ChangeLedType(LED_SPEED_TURNOFF);   //关机状态灯
            }
            else if(LED_LOW_POWWER_STS == taskFUN_GetLedType())
            {
                GPIO_LED_SET(P_LED_KEY_OUT);
                taskFUN_ChangeLedType(LED_LOW_POWWER_STS);  //低电量状态灯
            }
            else
            {
                adv_intervasl_type = 0;                     //广播状态计数值
                userSever_AdvIntervalChange(64);
                taskFUN_ChangeLedType(LED_SPEED_LOW);       //广播状态灯
            }

            struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
            uint8_t  * p_addr = conn_info->le.dst.a.val;
            uint8_t  hdr[] = {0xB2, 0xC2, 0x06, p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]};
            LOG_HEX((void *)hdr, 9);
            user_hid_svc_clear();
            break;
        }
        case GAPEVT_CONN_PARAM_REQ: {
            BLE_GAP_CONN_PARAM_REQ_ts param_req = *(BLE_GAP_CONN_PARAM_REQ_ts *)gap_evt_info;
            LOG_I("conn param req: param->{itvmin[%d], itvmax[%d], latency[%d], timeout[%d]}",
                    param_req.connParam->intervalMin, param_req.connParam->intervalMax, param_req.connParam->latency, param_req.connParam->timeout);
            break;
        }
        case GAPEVT_CONN_PARAM_UPDATED: {
            BLE_GAP_CONN_PARAM_UPDATED_ts param_updated = *(BLE_GAP_CONN_PARAM_UPDATED_ts *)gap_evt_info;
            LOG_I("param updated: param->{itv[%d], latency[%d], timeout[%d]",
                    param_updated.interval, param_updated.latency, param_updated.timeout);
            s_ucCon_intvl = param_updated.interval;
            if (1 == uc_changing_intavl_flag)
            {
                uc_changing_intavl_flag = 0;
                if(1 == s_ucMagShrOverSleepFlag)
                {
                    s_ucMagShrOverSleepFlag = 0;
                    TS800X_SLEEP_FLAG_SET();
                }
            }
            break;
        }
        #if defined(BLE_CFG_HID_ENABLE)
        case GAPEVT_IDENTITY_RESOLVED: {
            LOG_I("smp identity resolved!");
            break;
        }
        case GAPEVT_SECURITY_CHANGED: {
            BLE_GAP_SECURITY_CHANGED_ts *smp_sec_changed = (BLE_GAP_SECURITY_CHANGED_ts *)gap_evt_info;
            if (BLE_SECURITY_RES_SUCCESS == smp_sec_changed->result) {
                userProfile_HidKB_ChkAndSet_CCC((uint32_t)conn_handle);

                #ifdef TS_SMP_SIMPLE_TEST
                struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
                if (0 == conn_info->le.dst.type) {
                    uint8_t  *p_addr = conn_info->le.dst.a.val;
                    uint8_t  hdr[6] = {p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]};

                }
                #endif
            }
            LOG_I("smp security changed: res:%d, secLvl:%d", smp_sec_changed->result, smp_sec_changed->secLevel);
            break;
        }
        #endif
        case GAPEVT_PHY_UPDATED: {
            BLE_GAP_PHY_UPDATED_ts phy_updated = *(BLE_GAP_PHY_UPDATED_ts *)gap_evt_info;
            LOG_I("phy updated: tx[%d], rx[%d]", phy_updated.txPhy, phy_updated.rxPhy);
            break;
        }
        case GAPEVT_MTU_UPDATE: {
            BLE_GAP_MTU_UPDATED_ts mtu_updated = *(BLE_GAP_MTU_UPDATED_ts *)gap_evt_info;
            LOG_I("mtu changed len[%d]", mtu_updated.mtuLen);
            break;
        }
        default:
            break;
    }
}
void userSlave_SendAndroid_HidReportProc_10ms(void)
{
    static uint8_t ret = 0;
    static uint8_t s_camera_mag = 0;
    static uint8_t s_camera_shr = 0;
    static uint8_t s_camera_evup = 0;
    static uint8_t s_camera_evdown = 0;
    static uint8_t s_vol_up_flag = 0;
    static uint8_t s_vol_down_flag  = 0;
    static uint8_t s_muise_next_flag = 0;
    static uint8_t s_muise_prev_flag = 0;

    /* 变焦持续放大或缩小变量 */
    static uint16_t s_android_mag_hold_x = 0x1f4;
    static uint16_t s_android_mag_hold_y = 0X196;
    static uint16_t s_android_shr_hold_x = 0x1f4;
    static uint16_t s_android_shr_hold_y = 0x252;
    static uint16_t s_android_left_short_x = 0xc8;
    static uint16_t s_android_left_short_y = 0x131;
    static uint16_t s_android_right_short_x = 0x2bc;
    static uint16_t s_android_right_short_y = 0x131;
    static uint16_t s_camera_mag_shr_cnt = 0;
    static uint16_t s_vol_cnt = 0;
    static uint16_t s_muise_cnt = 0;
    static bool camera_flag = 0;
    if (((IDLE == key_hid_procing) && (TYPE_NULL == key_hid_type)) || (1 == key_hid_update && NONE == key_hid_procing))//按键按下或按键功能处理完成进入
    {
        if (MAG_HOLD != key_hid_type || SHR_HOLD != key_hid_type)
            uc_key_proc_num = 0;
        ret = 0;
        key_hid_update = 0;
        ret = taskFUN_KeyQueuePush(&key_hid_type);                              //从队列中获取按键功能类型
        if ((0 == ret)&&(TYPE_NULL == key_hid_type)&&(0 == uc_key_proc_num))    //队列空时进入休眠
        {
            key_hid_procing = NONE;          //按键处理状态-无
            uc_sys_con_sleep_flag = true;
            if (0 == s_ucNotSleep_flag)//连接8秒后才能进入休眠
            {
                userSlave_ConSleep();
            }
        }
        else if(1 == ret)
        {
            s_camera_mag = 0;
            s_camera_shr = 0;
            s_camera_evup = 0;
            s_camera_evdown = 0;
            s_vol_up_flag = 0;
            s_vol_down_flag = 0;
            s_muise_next_flag = 0;
            s_muise_prev_flag = 0;
            key_hid_procing = ING; // 按键处理状态-处理中
            if (MAG_HOLD != key_hid_type && SHR_HOLD != key_hid_type)
                userSlave_KEY_ProcConIntvl(); // 连接间隔不满足预期时，发起连接间隔变更请求
        }
    }

    /* 按键功能处理程序 */
    if (ING == key_hid_procing)
    {
        switch (key_hid_type)
        {
            case LEFT_SHORT_PRESS:
            {
                uc_key_proc_num++;
                if ((1) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xc8, 0x70, 0x22, 0, 0);
                }
                else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xC2, 0x11, 0x23, 0, 0);
                }
                else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xBC, 0x72, 0x22, 0, 0);
                }
                else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xB6, 0x13, 0x23, 0, 0);
                }
                else if ((1 + 4 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xB6, 0x73, 0x22, 0, 0);
                }
                else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
                {
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case RIGHT_SHORT_PRESS:
            {
                uc_key_proc_num++;
                if ((1) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0x66, 0x73, 0x22, 0, 0);
                }
                else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xbc, 0x12, 0x23, 0, 0);
                }
                else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xC2, 0x71, 0x22, 0, 0);
                }
                else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xC8, 0x10, 0x23, 0, 0);
                }
                else if ((1 + 4 * TIME_CNT) == uc_key_proc_num)
                { 
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xc8, 0x70, 0x22, 0, 0);
                }
                else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
                {
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case UP_SHORT_PRESS:
            {
                uc_key_proc_num++;
                if ((1) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0x81, 0x0c, 0, 0);
                }
                else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf9, 0xe1, 0x15, 0, 0);
                }
                else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0x41, 0x1f, 0, 0);
                }
                else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf9, 0xa1, 0x28, 0, 0);
                }
                else if ((1 + 4 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0x01, 0x32, 0, 0);
                }
                else if ((1 + 5 * TIME_CNT) == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf9, 0x61, 0x3b, 0, 0);
                }
                else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
                {
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
        case DOWN_SHORT_PRESS:
        {
            uc_key_proc_num++;
            if ((1) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0xc1, 0x2b, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf9, 0x61, 0x22, 0, 0);
            }
            else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0x01, 0x19, 0, 0);
            }
            else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf9, 0xa1, 0x0f, 0, 0);
            }
            else if ((1 + 4 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xef, 0x41, 0x06, 0, 0);
            }
            else if ((1 + 5 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf9, 0x01, 0x00, 0, 0);
            }
            else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case LEFT_LONG_PRESS:
        {
            s_muise_prev_flag = 1;
            userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_PREV, 0);
            userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;

            uc_key_proc_num = 0;
            key_hid_procing = IDLE;
        }
            break;
            case RIGHT_LONG_PRESS:
            {
                s_muise_next_flag = 1;
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_NEXT, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case UP_LONG_PRESS:
            {
                s_vol_up_flag = 1;
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_VOL_DOWN, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case DOWN_LONG_PRESS:
            {
                s_vol_down_flag = 1;
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_VOL_UP, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case PP:
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x41, 0x1f, 0, 0);
                }
                else if (7 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x41, 0x1f, 0, 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case PP_LOCK:
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x41, 0x1f, 0, 0);
                }
                else if (80 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x41, 0x1f, 0, 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case SWAP:
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_SWAP, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case CAMERA:
            {
                uc_key_proc_num++;
                switch (uc_key_proc_num)
                {
                case 1:
                {
                    if (camera_flag)
                        userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_VOL_UP, 0);
                    else
                        userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_VOL_DOWN, 0);
                    camera_flag = !camera_flag;
                }
                break;
                case 6:
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
                break;
                default:
                    break;
                }
            }
            break;
            case BACK:
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_HOME, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case MAG:
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_MAG, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case SHR:
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, MEDIA_SHR, 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
            case MAG_HOLD:
            {
                if (0 == uc_changing_intavl_flag && 0 == s_camera_mag)
                {
                    uc_key_proc_num++;
                    s_camera_mag = 1;
                    s_camera_mag_shr_cnt = 0;
                    s_android_mag_hold_x = 0x1f4;
                    s_android_mag_hold_y = 0x193;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x81, 0x0c, 0, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
            break;
            case SHR_HOLD:
            {
                if (0 == uc_changing_intavl_flag && 0 == s_camera_shr)
                {
                    uc_key_proc_num++;
                    s_camera_shr = 1;
                    s_camera_mag_shr_cnt = 0;
                    s_android_shr_hold_x = 0x1f4;
                    s_android_shr_hold_y = 0x252;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x81, 0x0c, 0, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
            break;
            case MAG_HOLD_OVER:
            {
                uc_key_proc_num++;
                s_camera_mag = 0;
                if (1 == uc_key_proc_num)
                {
                    s_android_mag_hold_y += 1;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                }
                else if (2 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x81, 0x0c, 0 , 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case SHR_HOLD_OVER:
            {
                s_camera_shr = 0;
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    s_android_shr_hold_y -= 1;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_shr_hold_x & 0xff, (s_android_shr_hold_x >> 8) | ((s_android_shr_hold_y & 0x0f) << 4), s_android_shr_hold_y >> 4, 0, 0);
                }
                else if (2 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x81, 0x0c, 0 , 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case EVDOWN_HOLD:
            {
                if (0 == uc_changing_intavl_flag && 0 == s_camera_evdown)
                {
                    uc_key_proc_num++;
                    s_camera_evdown = 1;
                    s_camera_mag_shr_cnt = 0;
                    s_android_mag_hold_x = 0x1f4;
                    s_android_mag_hold_y = 0x193;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x81, 0x0c, 0, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
            break;
            case EVUP_HOLD:
            {
                if (0 == uc_changing_intavl_flag && 0 == s_camera_evup)
                {
                    uc_key_proc_num++;
                    s_camera_evup = 1;
                    s_camera_mag_shr_cnt = 0;
                    s_android_shr_hold_x = 0x1f4;
                    s_android_shr_hold_y = 0x252;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x0f, 0xf4, 0x81, 0x0c, 0, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
            break;
            case EVDOWN_HOLD_OVER:
            {
                uc_key_proc_num++;
                s_camera_evdown = 0;
                if (1 == uc_key_proc_num)
                {
                    s_android_mag_hold_y += 1;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                }
                else if (2 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x81, 0x0c, 0 , 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            case EVUP_HOLD_OVER:
            {
                s_camera_evup = 0;
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    s_android_shr_hold_y -= 1;
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_shr_hold_x & 0xff, (s_android_shr_hold_x >> 8) | ((s_android_shr_hold_y & 0x0f) << 4), s_android_shr_hold_y >> 4, 0, 0);
                }
                else if (2 == uc_key_proc_num)
                {
                    userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x08, 0xf4, 0x81, 0x0c, 0 , 0);
                    key_hid_type = TYPE_NULL;
                    uc_key_proc_num = 0;
                    key_hid_procing = IDLE;
                }
            }
            break;
            default:
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            break;
        }
    }
    /* 持续长按变焦放大功能处理 */
    if (1 == s_camera_mag)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_android_mag_hold_y += 0xc;
            if (0x258 <= s_android_mag_hold_y)
            {
                s_android_mag_hold_y = 0x258;
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                s_android_mag_hold_y = 0x193-0x0c;
            }
            else if((0X193 < s_android_mag_hold_y)  && (0x258 > s_android_mag_hold_y))
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x17, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
            }
        }
    }
    /* 持续长按变焦缩小功能处理 */
    if (1 == s_camera_shr)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_android_shr_hold_y -= 0xc;
            if (0x190 >= s_android_shr_hold_y)
            {
                s_android_shr_hold_y = 0x190;
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                s_android_shr_hold_y = 0x252+0x0c;
            }
            else if(0x252 > s_android_shr_hold_y && (0x190 < s_android_shr_hold_y))
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x17, s_android_shr_hold_x & 0xff, (s_android_shr_hold_x >> 8) | ((s_android_shr_hold_y & 0x0f) << 4), s_android_shr_hold_y >> 4, 0, 0);
            }
        }
    }
    /* 持续长按EVV缩小功能处理 */
    if (1 == s_camera_evdown)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_android_mag_hold_y += 0xc;
            if (0x258 <= s_android_mag_hold_y)
            {
                s_android_mag_hold_y = 0x258;
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                s_android_mag_hold_y = 0x193-0x0c;
            }
            else if((0X193 < s_android_mag_hold_y)  && (0x258 > s_android_mag_hold_y))
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x17, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
            }
        }
    }
    /* 持续长按EV放大功能处理 */
    if (1 == s_camera_evup)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_android_shr_hold_y -= 0xc;
            if (0x190 >= s_android_shr_hold_y)
            {
                s_android_shr_hold_y = 0x190;
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x10, s_android_mag_hold_x & 0xff, (s_android_mag_hold_x >> 8) | ((s_android_mag_hold_y & 0x0f) << 4), s_android_mag_hold_y >> 4, 0, 0);
                s_android_shr_hold_y = 0x252+0x0c;
            }
            else if(0x252 > s_android_shr_hold_y && (0x190 < s_android_shr_hold_y))
            {
                userSlave_SendHidReportAndroidNtf(UPP_ID1, 0x17, s_android_shr_hold_x & 0xff, (s_android_shr_hold_x >> 8) | ((s_android_shr_hold_y & 0x0f) << 4), s_android_shr_hold_y >> 4, 0, 0);
            }
        }
    }
    /* 持续长按音量控制功能处理 */
    if (1 == s_vol_down_flag||1 == s_vol_up_flag)
    {
        s_vol_cnt++;
        if(40 <= s_vol_cnt)
        {
            s_vol_cnt = 0;
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, ((1 == s_vol_up_flag)? MEDIA_VOL_DOWN:MEDIA_VOL_UP), 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
        }
    }
    /* 持续长按上一首/下一首控制功能处理 */
    if (1 == s_muise_next_flag||1 == s_muise_prev_flag)
    {
        s_muise_cnt++;
        if(40 <= s_muise_cnt)
        {
            s_muise_cnt = 0;
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, ((1 == s_muise_next_flag)? MEDIA_NEXT:MEDIA_PREV), 0);
                userSlave_SendHidReportAndroidNtf(UPP_ID2, 0, 0, 0, 0, 0, 0);
        }
    }
}
void userSlave_SendIphone_HidReportProc_10ms(void)
{
    static uint8_t ret = 0;
    
    static uint8_t s_camera_mag = 0;
    static uint8_t s_camera_shr = 0;
    static uint8_t s_camera_evup = 0;
    static uint8_t s_camera_evdown = 0;
    static uint8_t s_vol_up_flag = 0;
    static uint8_t s_vol_down_flag  = 0;
    static uint8_t s_muise_next_flag = 0;
    static uint8_t s_muise_prev_flag = 0;

    /* 变焦持续放大或缩小变量 */
    static volatile uint16_t s_mag_hold_x = 0x552;
    static volatile uint16_t s_mag_hold_y = 0x130;
    static volatile uint16_t s_shr_hold_x = 0x552;
    static volatile uint16_t s_shr_hold_y = 0x372;


    static uint16_t s_camera_mag_shr_cnt = 0;
    static uint16_t s_vol_cnt = 0;
    static uint16_t s_muise_cnt = 0;
    static bool camera_flag = 0;
    static uint8_t s_camera_ing_flag = 0;
    static uint16_t s_camera_ing_cnt = 0;

    static uint8_t s_ucSwitchFcusCnt = 0;
    if (((IDLE == key_hid_procing) && (TYPE_NULL == key_hid_type)) || (1 == key_hid_update && NONE == key_hid_procing))
    {
        ret = 0;
        ret = taskFUN_KeyQueuePush(&key_hid_type);
        if(1 == s_camera_ing_flag && SWAP != key_hid_type)
        {
            ret = 0;
            key_hid_type = TYPE_NULL;
        }
        if ((0 == ret)&&(TYPE_NULL == key_hid_type)&&(0 == uc_key_proc_num)&&(1 != s_camera_ing_flag))
        {
            key_hid_procing = NONE;
            key_hid_update = 0;
            uc_sys_con_sleep_flag = true;
            if (0 == s_ucNotSleep_flag)
            {
                userSlave_ConSleep();
            }
        }
        else if(1 == ret)
        {
            uc_key_proc_num = 0;
            s_camera_mag = 0;
            s_camera_shr = 0;
            s_camera_evup = 0;
            s_camera_evdown = 0;
            s_vol_up_flag = 0;
            s_vol_down_flag = 0;
            s_muise_next_flag = 0;
            s_muise_prev_flag = 0;
            key_hid_procing = ING;
            if (MAG_HOLD != key_hid_type && SHR_HOLD != key_hid_type)
                userSlave_KEY_ProcConIntvl(); // 连接间隔不满足预期时，发起连接间隔变更请求
        }
    }
    if (ING == key_hid_procing)
    {
        // if(SWITCH_FCUS != key_hid_type  && SWAP != key_hid_type)
        // {
        //     s_ucSwitchFcusCnt = 1;
        //     s_ucOrdenFlag = 1;
        // }
        switch (key_hid_type)
        {
        case CAMERA:
        {
            f_CameraEnFlag = !f_CameraEnFlag;
            if (camera_flag)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_VOL_DOWN);
            }
            else
            {
                userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_VOL_UP);
            }
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            camera_flag = !camera_flag;
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = IDLE;
        }
        break;
        case LEFT_SHORT_PRESS:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x10, 0x21, 0x19, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x62, 0x04, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0xb4, 0x27, 0x19, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0xA6, 0x0A, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case RIGHT_SHORT_PRESS:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x98, 0x29, 0x19, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x46, 0x06, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0xf4, 0x22, 0x19, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x00, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 4 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x00, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 6 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case UP_SHORT_PRESS:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x46, 0x95, 0x19, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x62, 0x15, 0x26, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x46, 0x95, 0x32, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x62, 0xf5, 0x3f, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 5 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case DOWN_SHORT_PRESS:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x46, 0x25, 0x33, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x62, 0xa5, 0x26, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x46, 0x25, 0x1a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x62, 0xC5, 0x0C, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 5 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case LEFT_LONG_PRESS:
        {
            s_muise_prev_flag = 1;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_PREV);
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = NONE;
        }
        break;
        case RIGHT_LONG_PRESS:
        {
            s_muise_next_flag = 1;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_NEXT);
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = NONE;
        }
        break;
        case UP_LONG_PRESS:
        {
            s_vol_up_flag = 1;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_VOL_DOWN);
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = NONE;
        }
        break;
        case DOWN_LONG_PRESS:
        {
            s_vol_down_flag = 1;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_VOL_UP);
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = NONE;
        }
        break;
        case PP:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0);
            }
            else if ((1 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
            case PP_LOCK:
            {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0);
            }
            else if (200 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0xa5, 0x2a, 0x04, 0, 0, 0, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
            }
            break;
        case SWAP:
        {
            if (0 == s_camera_ing_flag)
            {
                s_camera_ing_flag = 1;
                s_camera_ing_cnt = 0;
                key_hid_type = TYPE_NULL;
                key_hid_procing = IDLE;
            }
            else
            {
                // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x98, 0xE9, 0x4A, 0x04, 0, 0, 0, 0);
                // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x98, 0xE9, 0x4A, 0x04, 0, 0, 0, 0);
                // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0xA5, 0x19, 0x4F, 0x04, 0, 0, 0, 0);
                // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0xA5, 0x19, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x68, 0x19, 0x50, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x68, 0x19, 0x50, 0x04, 0, 0, 0, 0);
                // key_hid_type = SWITCH_FCUS;
                s_ucOrdenFlag = 1;
                s_ucSwitchFcusCnt = 1;
                s_camera_ing_flag = 0;
                s_camera_ing_cnt = 0;
                key_hid_type = TYPE_NULL;
                key_hid_procing = IDLE;
            }
        }
        break;
        // case SWITCH_FCUS:
        // {
        //     static uint8_t s_ucOrdenFlag = 0;
        //     s_ucSwitchFcusCnt++;
        //     switch (s_ucSwitchFcusCnt)
        //     {
        //         case 1:
        //             if(f_CameraEnFlag)
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x24, 0x40, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x24, 0x40, 0x04, 0, 0, 0, 0);
        //             }
        //             else
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
        //             }
        //         break;
        //         case 2:
        //             if(f_CameraEnFlag)
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x25, 0x40, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x25, 0x40, 0x04, 0, 0, 0, 0);
        //             }
        //             else
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x25, 0x3d, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x25, 0x3d, 0x04, 0, 0, 0, 0);
        //             }
        //             break;
        //         case 3:
        //             if(f_CameraEnFlag)
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x26, 0x40, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x26, 0x40, 0x04, 0, 0, 0, 0);
        //             }
        //             else
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
        //             }
        //             break;
        //         case 4:
        //             s_ucSwitchFcusCnt = 0;
        //             if(f_CameraEnFlag)
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x27, 0x40, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x27, 0x40, 0x04, 0, 0, 0, 0);
        //             }
        //             else
        //             {
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x27, 0x3d, 0x04, 0, 0, 0, 0);
        //                 userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x27, 0x3d, 0x04, 0, 0, 0, 0);
        //             }
        //             break;
        //         default:
        //             break;
        //     }
        //     key_hid_type = TYPE_NULL;
        //     uc_key_proc_num = 0; 
        //     key_hid_procing = IDLE;
        // }
        // break;
        case BACK:
        {
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, IPHONE_MEDIA_MENU);
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0; 
            key_hid_procing = IDLE;
        }
        break;
        case MAG:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
            }
            else if (5 + 1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xf5, 0x1a, 0x07, 0x52, 0x15, 0x30, 0);
            }
            else if ((5 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x95, 0x1a, 0x07, 0x56, 0x65, 0x30, 0);
            }
            else if ((5 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x45, 0x1a, 0x07, 0x52, 0xc5, 0x30, 0);
            }
            else if ((5 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xe5, 0x19, 0x07, 0x56, 0x15, 0x31, 0);
            }
            else if ((5 + 4 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x95, 0x19, 0x07, 0x52, 0x75, 0x31, 0);
            }
            else if ((5 + 5 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x35, 0x19, 0x07, 0x56, 0xc5, 0x31, 0);
            }
            else if ((5 + 6 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xe5, 0x18, 0x07, 0x52, 0x25, 0x32, 0);
            }
            else if ((5 + 7 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x85, 0x18, 0x07, 0x56, 0x75, 0x32, 0);
            }
            else if ((5 + 8 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x35, 0x18, 0x04, 0x52, 0xc5, 0x32, 0);
            }
            else if ((5 + 9 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0xd5, 0x17, 0x04, 0x56, 0x25, 0x33, 0);
            }
            else if ((5 + 10 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case SHR:
        {
            uc_key_proc_num++;
            if (1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
            }
            else if (5 + 1 == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xD5, 0x17, 0x07, 0x52, 0x25, 0x33, 0);
            }
            else if ((5 + 1 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x35, 0x18, 0x07, 0x56, 0xc5, 0x32, 0);
            }
            else if ((5 + 2 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x85, 0x18, 0x07, 0x52, 0x75, 0x32, 0);
            }
            else if ((5 + 3 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xe5, 0x18, 0x07, 0x56, 0x25, 0x32, 0);
            }
            else if ((5 + 4 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x35, 0x19, 0x07, 0x52, 0xc5, 0x31, 0);
            }
            else if ((5 + 5 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x95, 0x19, 0x07, 0x56, 0x75, 0x31, 0);
            }
            else if ((5 + 6 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0xe5, 0x19, 0x07, 0x52, 0x15, 0x31, 0);
            }
            else if ((5 + 7 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x45, 0x1A, 0x07, 0x56, 0xc5, 0x30, 0);
            }
            else if ((5 + 8 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x95, 0x1A, 0x07, 0x52, 0x65, 0x30, 0);
            }
            else if ((5 + 9 * TIME_CNT) == uc_key_proc_num)
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0xF5, 0x1A, 0x04, 0x54, 0x5, 0x30, 0);
            }
            else if ((5 + 10 * TIME_CNT) == uc_key_proc_num)
            {
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case MAG_HOLD:
        {
            if (0 == uc_changing_intavl_flag && 0 == s_camera_mag)
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (5 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (10 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if ((10 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    s_camera_mag = 1;
                    s_mag_hold_x = 0x552;
                    s_mag_hold_y = 0x130;
                    s_camera_mag_shr_cnt = 0;
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x05, 0x13, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
        }
        break;
        case SHR_HOLD:
        {
            if (0 == uc_changing_intavl_flag && 0 == s_camera_shr)
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (5 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if ((5 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    s_camera_shr = 1;
                    s_shr_hold_x = 0x552;
                    s_shr_hold_y = 0x372;
                    s_camera_mag_shr_cnt = 0;
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x25, 0x37, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
        }
        break;
        case MAG_HOLD_OVER:
        {
            s_camera_mag = 0;
            uc_key_proc_num++;
            if (2 == uc_key_proc_num)
            {
                s_mag_hold_y += 0x0c;

                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = NONE;
            }
        }
        break;
        case SHR_HOLD_OVER:
        {
            s_camera_shr = 0;
            uc_key_proc_num++;
            if (2 == uc_key_proc_num)
            {
                s_shr_hold_y -= 0x0c;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        case EVDOWN_HOLD:
        {
            if (0 == uc_changing_intavl_flag && 0 == s_camera_evdown)
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (5 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (10 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if ((10 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    s_camera_evdown = 1;
                    s_mag_hold_x = 0x552;
                    s_mag_hold_y = 0x230;
                    s_camera_mag_shr_cnt = 0;
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x05, 0x13, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
        }
        break;
        case EVUP_HOLD:
        {
            if (0 == uc_changing_intavl_flag && 0 == s_camera_evup)
            {
                uc_key_proc_num++;
                if (1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if (5 + 1 == uc_key_proc_num)
                {
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x10, 0x4F, 0x04, 0, 0, 0, 0);
                }
                else if ((5 + 1 * TIME_CNT) == uc_key_proc_num)
                {
                    s_camera_evup = 1;
                    s_shr_hold_x = 0x552;
                    s_shr_hold_y = 0x372;
                    s_camera_mag_shr_cnt = 0;
                    userSlave_SendHidReportIphonNtf(UPP_ID1, 0, 0x54, 0x15, 0x0C, 0x07, 0x52, 0x25, 0x37, 0);
                    uc_key_proc_num = 0;
                    key_hid_procing = NONE;
                }
            }
        }
        break;
        case EVDOWN_HOLD_OVER:
        {
            s_camera_evup = 0;
            uc_key_proc_num++;
            if (2 == uc_key_proc_num)
            {
                s_mag_hold_y += 0xc;

                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = NONE;
            }
        }
        break;
        case EVUP_HOLD_OVER:
        {
            s_camera_evdown = 0;
            uc_key_proc_num++;
            if (2 == uc_key_proc_num)
            {
                s_shr_hold_y -= 0x1c;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
                key_hid_type = TYPE_NULL;
                uc_key_proc_num = 0;
                key_hid_procing = IDLE;
            }
        }
        break;
        default:
        {
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = IDLE;
        }
        break;
        }
    }
    /* 无极变焦放大，变焦长按 */
    if (1 == s_camera_mag)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_mag_hold_y += 0x0c;
            if((0x130 <= s_mag_hold_y) && (0x538 > s_mag_hold_y))
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x15, 0x0C, 0x07, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
            }
            else if(0x538 <= s_mag_hold_y)
            {
                s_mag_hold_y = 0x538;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
                s_mag_hold_y = 0x130-0x0c;  
            }
        }
    }
    /* 无极变焦缩小，变焦长按 */
    if (1 == s_camera_shr)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_shr_hold_y -= 0x0c;
            if((0x372 >= s_shr_hold_y) && (0x12c < s_shr_hold_y))
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x54, 0x15, 0x0C, 0x07, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
            }
            else if (0x12c >= s_shr_hold_y)
            {
                s_shr_hold_y = 0x12c;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
                s_shr_hold_y = 0x372+0x0c;
            }
        }
    }
    /* 无极EV缩小 */
    if (1 == s_camera_evdown)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_mag_hold_y += 0x1c;
            if((0x230 <= s_mag_hold_y) && (0x538 > s_mag_hold_y))
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x07, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
            }
            else if(0x538 <= s_mag_hold_y)
            {
                s_mag_hold_y = 0x538;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_mag_hold_x & 0xff, (s_mag_hold_x >> 8) | ((s_mag_hold_y & 0x0f) << 4), s_mag_hold_y >> 4, 0);
                s_mag_hold_y = 0x230-0x1c;  
            }
        }
    }
    /* 无极EV增大 */
    if (1 == s_camera_evup)
    {
        s_camera_mag_shr_cnt++;
        if(5 <= s_camera_mag_shr_cnt)
        {
            s_camera_mag_shr_cnt = 0;
            s_shr_hold_y -= 0x1c;
            if((0x372 >= s_shr_hold_y) && (0x12c < s_shr_hold_y))
            {
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x07, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
            }
            else if (0x12c >= s_shr_hold_y)
            {
                s_shr_hold_y = 0x12c;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x54, 0x15, 0x0C, 0x04, s_shr_hold_x & 0xff, (s_shr_hold_x >> 8) | ((s_shr_hold_y & 0x0f) << 4), s_shr_hold_y >> 4, 0);
                s_shr_hold_y = 0x372+0x1c;
            }
        }
    }
    /* 音量持续增加，up长按 */
    if (1 == s_vol_down_flag || 1 == s_vol_up_flag)
    {
        s_vol_cnt++;
        if (40 <= s_vol_cnt)
        {
            s_vol_cnt = 0;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, ((1 == s_vol_up_flag) ? IPHONE_MEDIA_VOL_DOWN : IPHONE_MEDIA_VOL_UP));
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    /* 音量持续减少，down长按 */
    if (1 == s_muise_next_flag||1 == s_muise_prev_flag)
    {
        s_muise_cnt++;
        if(40 <= s_muise_cnt)
        {
            s_muise_cnt = 0;
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, ((1 == s_muise_next_flag) ? IPHONE_MEDIA_NEXT : IPHONE_MEDIA_PREV));
            userSlave_SendHidReportIphonNtf(UPP_ID2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (1 == s_camera_ing_flag)
    {
        s_camera_ing_cnt++;
        if (60 <= s_camera_ing_cnt)
        {
            // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x98, 0xE9, 0x4A, 0x04, 0, 0, 0, 0);
            // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x98, 0xE9, 0x4A, 0x04, 0, 0, 0, 0);
            // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0xA5, 0x19, 0x4F, 0x04, 0, 0, 0, 0);
            // userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0xA5, 0x19, 0x4F, 0x04, 0, 0, 0, 0);
            if(0>=s_ucSwitchFcusCnt)
            {
                s_ucOrdenFlag = 1;
            }
            else if(3<=s_ucSwitchFcusCnt)
            {
                s_ucOrdenFlag = 0;
            }
            if (s_ucOrdenFlag)
            {
                s_ucSwitchFcusCnt++;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
            }
            else
            {
                s_ucSwitchFcusCnt--;
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
                userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
            }
            // s_ucSwitchFcusCnt++;
            // switch (s_ucSwitchFcusCnt)
            // {
            //     case 1:
            //         if(f_CameraEnFlag)
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x24, 0x40, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x24, 0x40, 0x04, 0, 0, 0, 0);
            //         }
            //         else
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x24, 0x3d, 0x04, 0, 0, 0, 0);
            //         }
            //     break;
            //     case 2:
            //         if(f_CameraEnFlag)
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x25, 0x40, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x25, 0x40, 0x04, 0, 0, 0, 0);
            //         }
            //         else
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x25, 0x3d, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x25, 0x3d, 0x04, 0, 0, 0, 0);
            //         }
            //         break;
            //     case 3:
            //         if(f_CameraEnFlag)
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x26, 0x40, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x26, 0x40, 0x04, 0, 0, 0, 0);
            //         }
            //         else
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x26, 0x3d, 0x04, 0, 0, 0, 0);
            //         }
            //         break;
            //     case 4:
            //         s_ucSwitchFcusCnt = 0;
            //         if(f_CameraEnFlag)
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x27, 0x40, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x27, 0x40, 0x04, 0, 0, 0, 0);
            //         }
            //         else
            //         {
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x03, 0x00, 0x27, 0x3d, 0x04, 0, 0, 0, 0);
            //             userSlave_SendHidReportIphonNtf(UPP_ID1, 0x00, 0x00, 0x27, 0x3d, 0x04, 0, 0, 0, 0);
            //         }
            //         break;
            //     default:
            //         break;
            // }
            key_hid_type = TYPE_NULL;
            uc_key_proc_num = 0;
            key_hid_procing = IDLE;
            s_camera_ing_cnt = 0;
            s_camera_ing_flag = 0;
        }
    }
}
/******************************************************************************
 * Function:
 * PreCondition:苹果上报NOTIFY数据
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void userSlave_SendHidReportIphonNtf(uint8_t report_id,uint8_t pen_finger1, uint8_t pen1_x, uint8_t pen1_xy, uint8_t pen1_y, uint8_t pen_finger2, uint8_t pen2_x, uint8_t pen2_xy, uint8_t pen2_y, uint8_t media_keys)
{
    uint8_t ret = 0;
    ul_DeepSleep_Cnt = 0;
    if (_SlaveCtrl.connHandle)
    {
        uint8_t hid_data[] = {pen_finger1, pen1_x, pen1_xy, pen1_y, pen_finger2, pen2_x, pen2_xy, pen2_y, 0x08, 0, 0, 0, 0, media_keys, 0};
        ret = userProfile_HidKB_Notify(_SlaveCtrl.connHandle, hid_data, report_id);
    }
}
/******************************************************************************
 * Function:
 * PreCondition:安卓上报NOTIFY数据
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:
 * Note:
 ******************************************************************************/
static void userSlave_SendHidReportAndroidNtf(uint8_t report_id, uint8_t touch_sts, uint16_t x, uint16_t xy, uint16_t y, uint8_t media_keys1, uint8_t media_keys2)
{
    ul_DeepSleep_Cnt = 0;
    if (_SlaveCtrl.connHandle)
    {
        uint8_t hid_data[] = {touch_sts, x, xy, y, media_keys1, media_keys2};
        userProfile_HidKB_Notify(_SlaveCtrl.connHandle, hid_data, report_id);
    }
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
void userSlave_Change_SleepInterval(void)
{
    BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;

    if (_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE && SHR_HOLD != key_hid_type && MAG_HOLD != key_hid_type)
    {
        change_con_interval_cnt++;
        if (change_con_interval_cnt >= 800)
        {
            if (0 == tsBle_Get_ConnParam(_SlaveCtrl.connHandle, &conn_get_param))
            {
                change_con_interval_cnt = 0;
                s_ucNotSleep_flag = 0;
                if (ENTER_SLP_CONN_INTVL > conn_get_param.interval)
                {
                    BLE_CONN_PARAM_ts conn_param = {
                        .intervalMin = DFT_SLP_CONN_INTVL,
                        .intervalMax = DFT_SLP_CONN_INTVL,
                        .latency = 0,
                        .timeout = 500};
                    int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
                    if (0 == ret)
                    {
                        uc_changing_intavl_flag = 1;
                    }
                }
                else
                {
                    userSlave_EnterSleep();
                }
            }
        }
    }
    else
    {
        change_con_interval_cnt = 0;
    }
}
static void userSlave_ConSleep(void)
{
    BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
    if (_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE)
    {
        if (0 == tsBle_Get_ConnParam(_SlaveCtrl.connHandle, &conn_get_param))
        {
            if (ENTER_SLP_CONN_INTVL > conn_get_param.interval)
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = DFT_SLP_CONN_INTVL,
                    .intervalMax = DFT_SLP_CONN_INTVL,
                    .latency = 0,
                    .timeout = 500};
                int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
                if (0 == ret)
                {
                    uc_changing_intavl_flag = 1;
                    s_ucMagShrOverSleepFlag = 1;
                }
            }
            else
            {
                userSlave_EnterSleep();
            }
        }
    }
}

void userSlave_ChangeConIntvl(uint8_t intvl)
{

    BLE_CONN_PARAM_ts conn_param = {
        .intervalMin = intvl,
        .intervalMax = intvl,
        .latency = 0,
        .timeout = 500};
    int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
    LOG_I("ret %d-----------------------------", ret);
    if (0 != ret)
    {
        LOG_I("INTVASL:%d", s_ucCon_intvl);
        ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
        LOG_I("ret %d-----------------------------", ret);
    }
    if(0 == ret)
    {
        uc_changing_intavl_flag = 1;
    }
}
void userSlave_KEY_ProcConIntvl(void)
{
    BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
    if (_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE)
    {
        if (0 == tsBle_Get_ConnParam(_SlaveCtrl.connHandle, &conn_get_param))
        {
            if (ENTER_SLP_CONN_INTVL > conn_get_param.interval)
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = DFT_SLP_CONN_INTVL,
                    .intervalMax = DFT_SLP_CONN_INTVL,
                    .latency = 0,
                    .timeout = 500};
                int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
                if (0 == ret)
                {
                    uc_changing_intavl_flag = 1;
                }
            }
        }
    }
}
uint16_t userSlave_GetConintvl(void)
{
    return s_ucCon_intvl;
}

static void userSlave_EnterSleep(void)
{
    if (0 == uc_changing_intavl_flag)
    {
        TS800X_SLEEP_FLAG_SET();
    }
}
    /*******************************************************************************
     End of File
     ******************************************************************************/
