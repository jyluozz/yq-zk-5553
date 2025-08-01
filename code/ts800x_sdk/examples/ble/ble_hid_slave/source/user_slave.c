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
#include "user_led.h"
#include "ts800x_vtimer.h"
#include "fota_profile.h"
#include "ts800x_config.h"
#ifdef CONFIG_BT_SMP
#include "smp.h"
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

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define DFT_SLP_CONN_MIN_INTVL      400     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_MAX_INTVL      600     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_LATENCY        0      // 1
#define DFT_SLP_CONN_TIMEOUT        400    // 600 * 10ms

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef struct
{
    uint32_t connHandle;
    bool enNotify;
} SLAVE_ts;

/******************************************************************************
 Local Const Definition
 ******************************************************************************/
#ifndef TS_SMP_SIMPLE_TEST
void app_disp_key(struct bt_conn *conn, unsigned int passkey)
{
    LOG_I("smp key: %u\n", passkey);
}

void app_smp_cancel(struct bt_conn *conn)
{
    LOG_I("smp cancel\n");
}

const struct bt_conn_auth_cb  smp_cb =
{
    .passkey_display = app_disp_key,
    .cancel = app_smp_cancel
};

#else
static void app_send_conn_addr(struct bt_conn * conn_info)
{
    if (conn_info->le.dst.type != 0) return;

    uint8_t  * p_addr = conn_info->le.dst.a.val;
    uint8_t  hdr[9] = {0xB2, 0xC1, 0x06, p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]};

    LOG_HEX((void *)hdr, 9);
}

void app_pairing_complete(struct bt_conn *conn_info, bool bonded)
{
    app_send_conn_addr(conn_info);
}

struct bt_conn_auth_info_cb conn_auth_cb =
{
    .pairing_complete = app_pairing_complete
};

#endif
/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static uint32_t last_tx_tm = 0;

static SLAVE_ts _SlaveCtrl = {0};
#if 1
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
#else
const struct bt_data _AdvData[] = {
    BT_DATA_BYTES(BT_DATA_GAP_APPEARANCE, BT_UUID_16_ENCODE(CONFIG_BT_DEVICE_APPEARANCE)),
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BT_UUID_HIDS_VAL))
        };

/* Set Scan Response data */
const struct bt_data _ScanResData[] = {
        BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};
#endif

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVER_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVER_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);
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

            TS800X_SLEEP_FLAG_CLR();
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;

            // TODO user can set adv param, or start adv/scan
            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0/*ARRAY_SIZE(_ScanResData)*/);
            userProfile_HidKB_AddSvcItems();
            ts_fota_svc_AddSvcItems();
            // userProfile_HidKB_RegistCBs(_USER_SLAVER_SvcRecv_FromMaster, _USER_SLAVER_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            userProfile_HidKB_RegistCBs(NULL, NULL, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
            tsBleSlave_Set_AdvInterval(480, 480);
            tsBleSlave_Set_AdvEnable(true);
            #ifndef TS_SMP_SIMPLE_TEST
            bt_conn_auth_cb_register(&smp_cb);
            #else
            bt_conn_auth_info_cb_register(&conn_auth_cb);
            #endif

            #ifdef CONFIG_BT_FIXED_PASSKEY
            //pk must <= 999999, pk==0xffffffff: not use fixed pass-key
            //0: ok,   !0: error
            uint32_t fixed_pk = 888888;
            if (userProfile_HidKB_SetFixedPasskey(fixed_pk)) {
            // set error
            }
            #endif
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
            BLE_CONN_LED_ON();
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);

            struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
            //when SMP and support muti-connection:
            //when bt addr is same: id must be unique and when re-connected must keep same with the last one
            //when bt addr is unique, id set to 0
            conn_info->id = 0;

            #ifndef TS_SMP_SIMPLE_TEST
            if (bt_conn_set_security(conn_info, BT_SECURITY_L2)) {
                LOG_I("Failed to set security\n");
            }
            LOG_I("set security L2 succ!");
            #endif
            LOG_I("new connect! smp method:%d", TS_SMP_DFT_METHOD);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_DISCONN_LED_OFF();
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.enNotify = false;
            TS800X_SLEEP_FLAG_SET();
            last_tx_tm = 0;

            #ifdef TS_SMP_SIMPLE_TEST
            struct bt_conn * conn_info = (struct bt_conn *)conn_handle;
            uint8_t  * p_addr = conn_info->le.dst.a.val;
            uint8_t  hdr[] = {0xB2, 0xC2, 0x06, p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]};
            //at_cmd_send(TS_CMD_CTRL_UART, (void *)hdr, 9);
            LOG_HEX((void *)hdr, 9);
            #endif
            // start next adv when disconnect, user can set new adv param before start adv
            // tsBleSlave_Set_AdvEnable(true);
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
                    uint8_t  hdr[9] = {0xB2, 0xC1, 0x06, p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]};

                    LOG_HEX((void *)hdr, 9);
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
#ifndef TS_SMP_SIMPLE_TEST
#define CHAR_ILLEGAL     0xff
#define CHAR_RETURN     '\n'
#define CHAR_ESCAPE      27
#define CHAR_TAB         '\t'
#define CHAR_BACKSPACE   0x7f

// Simplified US Keyboard with Shift modifier

/**
 * English (US)
 */
static const uint8_t keytable_us_none [] = {
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /*   0-3 */
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',                   /*  4-13 */
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',                   /* 14-23 */
    'u', 'v', 'w', 'x', 'y', 'z',                                       /* 24-29 */
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',                   /* 30-39 */
    CHAR_RETURN, CHAR_ESCAPE, CHAR_BACKSPACE, CHAR_TAB, ' ',            /* 40-44 */
    '-', '=', '[', ']', '\\', CHAR_ILLEGAL, ';', '\'', 0x60, ',',       /* 45-54 */
    '.', '/', CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,   /* 55-60 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 61-64 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 65-68 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 69-72 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 73-76 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 77-80 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 81-84 */
    '*', '-', '+', '\n', '1', '2', '3', '4', '5',                       /* 85-97 */
    '6', '7', '8', '9', '0', '.', 0xa7,                                 /* 97-100 */
};

static const uint8_t keytable_us_shift[] = {
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /*  0-3  */
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',                   /*  4-13 */
    'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T',                   /* 14-23 */
    'U', 'V', 'W', 'X', 'Y', 'Z',                                       /* 24-29 */
    '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',                   /* 30-39 */
    CHAR_RETURN, CHAR_ESCAPE, CHAR_BACKSPACE, CHAR_TAB, ' ',            /* 40-44 */
    '_', '+', '{', '}', '|', CHAR_ILLEGAL, ':', '"', 0x7E, '<',         /* 45-54 */
    '>', '?', CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,   /* 55-60 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 61-64 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 65-68 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 69-72 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 73-76 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 77-80 */
    CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL, CHAR_ILLEGAL,             /* 81-84 */
    '*', '-', '+', '\n', '1', '2', '3', '4', '5',                       /* 85-97 */
    '6', '7', '8', '9', '0', '.', 0xb1,                                 /* 97-100 */
};


// HID Keyboard lookup
static int lookup_keycode(uint8_t character, const uint8_t * table, int size, uint8_t * keycode){
    int i;
    for (i=0;i<size;i++){
        if (table[i] != character) continue;
        *keycode = i;
        return 1;
    }
    return 0;
}

static int keycode_and_modifer_us_for_character(uint8_t character, uint8_t * keycode, uint8_t * modifier){
    int found;
    found = lookup_keycode(character, keytable_us_none, sizeof(keytable_us_none), keycode);
    if (found) {
        *modifier = 0;  // none
        return 1;
    }
    found = lookup_keycode(character, keytable_us_shift, sizeof(keytable_us_shift), keycode);
    if (found) {
        *modifier = 2;  // shift
        return 1;
    }
    return 0;
}

uint8_t test_str[] = "Hello, This is TS Hid Keyboad Test!\n";
uint8_t test_char_idx = 0;
uint8_t test_key_st = 0;

static void send_key(uint8_t m, uint8_t k)
{
    uint8_t report[] = { m, 0, k, 0, 0, 0, 0, 0};
    userProfile_HidKB_Notify(_SlaveCtrl.connHandle, report, sizeof(report));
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
void hid_input_test()
{
    if (_SlaveCtrl.connHandle && _SlaveCtrl.enNotify) {

        uint32_t cur_tm = ts800x_vTimer_GetCurrentSysTime();
        uint32_t elps_tm = ts800x_vTimer_ConvertTickToMs(cur_tm - last_tx_tm);

        if (elps_tm < 50 && last_tx_tm != 0) return;
        if (test_key_st)
        {
            send_key(0, 0);
        }
        else
        {
            uint8_t md = 0, kc = 0;
            (void)keycode_and_modifer_us_for_character(test_str[test_char_idx], &kc, &md);
            send_key(md, kc);
            test_char_idx = (test_char_idx + 1) % (sizeof(test_str) - 1);
            _SlaveCtrl.enNotify = ('!' == test_str[test_char_idx]) ? false : true;
        }

        last_tx_tm = cur_tm;
        test_key_st = 1 - test_key_st;
    }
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
static void _USER_SLAVER_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
{
    *data = (uint8_t *)DEVICE_NAME;
    *len = DEVICE_NAME_LEN;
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
static void _USER_SLAVER_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    int ret = -1;
    if (_SlaveCtrl.enNotify) {
        ret = userProfile_HidKB_Notify(conn_handle, data, len);
        LOG_HEX(data, len);
    }

    LOG_I("notify recv data ret: %d", ret);
    LOG_HEX(data, len);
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
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/bool notify_enable)
{
    _SlaveCtrl.enNotify = notify_enable;
    LOG_I("master %s notify, changed[%d]", (notify_enable ? "enable" : "disable"), notify_enable);
}
/*******************************************************************************
 End of File
 ******************************************************************************/
void userSlave_Change_SleepInterval(void)
{
    static uint32_t  counter = 0;

    if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE))
    {
        counter++;
        if ((counter & 0xFFFF) == 0)
            tsBle_TerminateConnection(_SlaveCtrl.connHandle, 0x13);
    }
}