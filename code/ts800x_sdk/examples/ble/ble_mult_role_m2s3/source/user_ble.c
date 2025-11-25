/******************************************************************************
 * @file:   user_ble.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_ble source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_ble.h"
#include "user_simple_profile.h"
#include "roles/ts_ble_slave.h"
#include "roles/ts_ble_master.h"
#include "ts_ble_def.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"
#include "log.h"
#include "user_led.h"
#include "ts800x_sleep.h"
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
#define MAX_UART_RX_BUF_LEN         9
#define DEV_FLAG_POS                7
#define DEV_FLAG_MASTER_UPPER_LIMIT 0x64    // 100
#define DEV_FLAG_SLAVE_LOWER_LIMIT  0x64    // 100
#define DEV_FLAG_INVALID_ROLE       0xFF
#define CMD_TYPE_SCAN_START         0xAA
#define CMD_TYPE_SCAN_STOP          0xAB
#define CMD_TYPE_ADV_START          0xBA
#define CMD_TYPE_ADV_STOP           0xBB
#define CMD_TYPE_DISCONN            0xCA
#define CMD_TYPE_SET_DEV_ADDR       0xDA

#define ADV_INTVL_VAL               160   // num of 0.625ms
#define SCAN_WIN_VAL                48    // num of 0.625ms
#define SCAN_INTVL_VAL              61    // num of 0.625ms
#define MAX_MASTER_CNNT_NR          2
#define MAX_SLAVE_CNNT_NR           (BLE_CONN_NUM_MAX - MAX_MASTER_CNNT_NR)

#define DEVICE_NAME                 BLE_DEVICE_NAME
#define DEVICE_NAME_LEN             (sizeof(DEVICE_NAME) - 1)

/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef enum
{
    BWR_IDLE,
    BWR_MASTER,
    BWR_SLAVE
} BLE_WORK_ROLE_te;

typedef struct
{
    uint32_t connHandle;
    bool notifyEnable;
} SLAVE_ts;

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static SLAVE_ts _SlaveCtrl = {0};
/* Advertising data info */
// static uint8_t _ADTypeData_ADFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
// static uint8_t _ADTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static BLE_AD_ts _AdvData[] =
{
    {
        .type = (BT_DATA_NAME_SHORTENED),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    },
    // {
    //     .type = (BT_DATA_FLAGS),
    //     .data_len = sizeof(_ADTypeData_ADFlags),
    //     .data = (const uint8_t *)(_ADTypeData_ADFlags)
    // },
    // {
    //     .type = (BT_DATA_UUID16_ALL),
    //     .data_len = sizeof(_ADTypeData_SvcUuid),
    //     .data = (const uint8_t *)(_ADTypeData_SvcUuid)
    // }
};

/* Scan response data info */
static uint8_t _SRTypeData_SRFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _SRTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static BLE_AD_ts _ScanResData[] =
{
    {
        .type = (BT_DATA_FLAGS),
        .data_len = sizeof(_SRTypeData_SRFlags),
        .data = (const uint8_t *)(_SRTypeData_SRFlags)
    },
    {
        .type = (BT_DATA_UUID16_ALL),
        .data_len = sizeof(_SRTypeData_SvcUuid),
        .data = (const uint8_t *)(_SRTypeData_SvcUuid)
    },
};

static uint16_t sub_val_hdl = 0;
static uint8_t cur_wk_st = 0;
static uint8_t cur_mst_nr = 0;
static uint8_t cur_slv_nr = 0;
static uint8_t pending_disc = 0;
static uint8_t cur_unused_idx = 0;
static uint32_t cnnt_hdl_list[BLE_CONN_NUM_MAX] = {0};
static uint8_t bt_addr_list[BLE_CONN_NUM_MAX][DEV_FLAG_POS + 1] = {0};
static const uint16_t cnnt_to_val[BLE_CONN_NUM_MAX] = {500, 600, 700, 800, 900};    // num of 10ms
static const uint16_t cnnt_intvl_val[BLE_CONN_NUM_MAX] = {73, 107, 139, 173, 211};  // num of 1.25ms

static TS_HAL_UART_HANDLE_ts _CMD_UART;
static uint8_t rcv_buf[MAX_UART_RX_BUF_LEN] = {0};
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);
static uint8_t _USER_BLE_MapValidDevIdx(uint8_t flag);
static void _USER_BLE_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf);
static void _USER_SLAVE_Update_CurConnParam(uint8_t conn_hdl_idx);
static void _USER_MASTER_SvcDiscCB(uint32_t cn_hdl, uint16_t attr_hdl, const BLE_UUID_ts *uuid, bool disc_done);
static void _USER_MASTER_SubNotifyCB(uint32_t cn_hdl, const void *data, uint16_t length);
static bool _USER_Cmd_Init(void);
static bool _USER_Cmd_Send(uint8_t *data, uint16_t len, uint32_t timeout);
static bool _USER_Cmd_Recv(uint8_t *data, uint16_t len, uint32_t timeout);
static void _USER_CmdProcess(void);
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
void userBle_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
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

            cur_wk_st = BWR_SLAVE;

            tsBleSlave_Set_AdvInterval(ADV_INTVL_VAL, ADV_INTVL_VAL);
            tsBleMaster_Set_ScanIntervalWindow(SCAN_INTVL_VAL, SCAN_WIN_VAL);
            userSimpleProfile_AddSvcItems();
            userSimpleProfile_RegistCBs(_USER_SLAVE_SvcRecv_FromMaster, _USER_SLAVE_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            memcpy(bt_addr_list[0] + 1, mac_addr, 6);
            bt_addr_list[0][DEV_FLAG_POS] = 100;

            for (int i = 1; i < BLE_CONN_NUM_MAX; i++) {
                bt_addr_list[i][DEV_FLAG_POS] = 0xFF;
            }

            LOG_I("conn num max: %d, slave num: %d, master num: %d", BLE_CONN_NUM_MAX, MAX_SLAVE_CNNT_NR, MAX_MASTER_CNNT_NR);
            for (int i = 0; i < BLE_CONN_NUM_MAX; i++) {
                LOG_I("bt_addr_list[%d]={%d:%02x:%02x:%02x:%02x:%02x:%02x:%x}", i,
                    bt_addr_list[i][0], bt_addr_list[i][1], bt_addr_list[i][2], bt_addr_list[i][3],
                    bt_addr_list[i][4], bt_addr_list[i][5], bt_addr_list[i][6], bt_addr_list[i][7]);
            }

           _USER_Cmd_Init();
           char *hw = "hello world\n";
           _USER_Cmd_Send((uint8_t *)hw, strlen(hw), 50);
            // TODO user can set adv param, or start adv/scan

            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0/*ARRAY_SIZE(_ScanResData)*/);
            tsBleSlave_Set_AdvEnable(true);

            tsBleMaster_ScanInfoReport_UpdateCB(_USER_BLE_ReportScanInfo);
            break;
        }
        case DEVEVT_ADV: {
            LOG_I("Ble adv turn %s!!", (result ? "on" : "off"));
            break;
        }
        case DEVEVT_SCAN: {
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
void userBle_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);

            if (BWR_IDLE == cur_wk_st) {
                LOG_I("cur wk st is idle, so disconnect the new connect!!!");
                tsBle_TerminateConnection(conn_handle, 0x13);
            }
            else {
                for (int i = 0; i < BLE_CONN_NUM_MAX; i++) {
                    LOG_I("conn update bt_addr_list[%d]={%d:%02x:%02x:%02x:%02x:%02x:%02x:%x}", i,
                        bt_addr_list[i][0], bt_addr_list[i][1], bt_addr_list[i][2], bt_addr_list[i][3],
                        bt_addr_list[i][4], bt_addr_list[i][5], bt_addr_list[i][6], bt_addr_list[i][7]);
                }

                uint8_t * p_addr = bt_addr_list[cur_unused_idx] + 1;

                cnnt_hdl_list[cur_unused_idx] = conn_handle;

                if (BWR_MASTER == cur_wk_st) {
                    cur_wk_st = BWR_IDLE;
                    cur_mst_nr++;
                    (void)tsBleMaster_SvcInfo_Discover(conn_handle, BT_ATT_FIRST_ATTRIBUTE_HANDLE, (BLE_UUID_ts *)BT_UUID_HRS, BT_GATT_DISCOVER_PRIMARY, _USER_MASTER_SvcDiscCB);
                    LOG_I("cnnt: master is connecte new slave, cnnt_hdl_list[%d]-hdl:%08X, mstr_nr=%d, slv_nr=%d, addr[%02X:%02X:%02X:%02X:%02X:%02X]",
                            cur_unused_idx, (unsigned int)conn_handle, cur_mst_nr, cur_slv_nr,
                            p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0]);
                }
                else {
                    cur_slv_nr++;
                    LOG_I("cnnt: slave is connected by master, cnnt_hdl_list[%d]-hdl:%08X, mstr_nr=%d, slv_nr=%d, addr[%02X:%02X:%02X:%02X:%02X:%02X]",
                            cur_unused_idx, (unsigned int)conn_handle, cur_mst_nr, cur_slv_nr,
                            p_addr[0], p_addr[1], p_addr[2], p_addr[3], p_addr[4], p_addr[5]);
                }
            }
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            TS800X_SLEEP_FLAG_SET();

            for (int i = 0; i < BLE_CONN_NUM_MAX; i++) {
                if (conn_handle == cnnt_hdl_list[i]) {
                    uint8_t is_master = (bt_addr_list[i][DEV_FLAG_POS] < 100);

                    bt_addr_list[i][DEV_FLAG_POS] = 0xFF;
                    cnnt_hdl_list[i] = 0;

                    if (pending_disc == i + 1) pending_disc = 0;
                    if (i == cur_unused_idx && cur_wk_st == 2) cur_wk_st = 0;

                    uint8_t * p_addr = bt_addr_list[i] + 1;

                    if (is_master) {
                        cur_mst_nr--;
                        LOG_I("disc handle[%08X]: master, mstr_nr=%d, slv_nr=%d, addr[%02X:%02X:%02X:%02X:%02X:%02X], you can restart scan via at cmd, pending_disc=%d, cur_unused_idx=%d, cur_wk_st=%d",
                                (unsigned int)conn_handle, cur_mst_nr, cur_slv_nr,
                                p_addr[5], p_addr[4], p_addr[3], p_addr[2], p_addr[1], p_addr[0], pending_disc, cur_unused_idx, cur_wk_st);
                    }
                    else {
                        cur_slv_nr--;
                        LOG_I("disc handle[%08X]: slave, mstr_nr=%d, slv_nr=%d, addr[%02X:%02X:%02X:%02X:%02X:%02X], you can restart adv via at cmd, pending_disc=%d, cur_unused_idx=%d, cur_wk_st=%d",
                                (unsigned int)conn_handle, cur_mst_nr, cur_slv_nr,
                                p_addr[0], p_addr[1], p_addr[2], p_addr[3], p_addr[4], p_addr[5], pending_disc, cur_unused_idx, cur_wk_st);
                    }
                }
            }
            for (int i = 0; i < BLE_CONN_NUM_MAX; i++) {
                LOG_I("disc update bt_addr_list[%d]={%d:%02x:%02x:%02x:%02x:%02x:%02x:%x}", i,
                bt_addr_list[i][0], bt_addr_list[i][1], bt_addr_list[i][2], bt_addr_list[i][3],
                bt_addr_list[i][4], bt_addr_list[i][5], bt_addr_list[i][6], bt_addr_list[i][7]);
            }
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
            break;
        }
        case GAPEVT_CONN_PARAM_REQ: {
            BLE_GAP_CONN_PARAM_REQ_ts param_req = *(BLE_GAP_CONN_PARAM_REQ_ts *)gap_evt_info;
            LOG_I("conn param req: {itvmin[%d], itvmax[%d], latency[%d], timeout[%d]}",
                    param_req.connParam->intervalMin, param_req.connParam->intervalMax, param_req.connParam->latency, param_req.connParam->timeout);
            break;
        }
        case GAPEVT_CONN_PARAM_UPDATED: {
            BLE_GAP_CONN_PARAM_UPDATED_ts param_updated = *(BLE_GAP_CONN_PARAM_UPDATED_ts *)gap_evt_info;
            LOG_I("param updated: param->{itv[%d], latency[%d], timeout[%d]",
                    param_updated.interval, param_updated.latency, param_updated.timeout);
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
void userBle_GattEvt_Process(BLE_GATT_EVT_TYPE_te gatt_evt_type, BLE_GATT_EVT_INFO_tu *gatt_evt_info, uint32_t conn_handle)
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
void userBle_Process(void)
{
    _USER_CmdProcess();
    _USER_SLAVE_Update_CurConnParam(cur_unused_idx);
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
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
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
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    int ret = -1;
    if (_SlaveCtrl.notifyEnable) {
        ret = userSimpleProfile_Notify(conn_handle, data, len);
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
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable)
{
    _SlaveCtrl.notifyEnable = notify_enable;
    LOG_I("master %s notify, changed[%d]", (notify_enable ? "enable" : "disable"), notify_enable);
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
static uint8_t _USER_BLE_MapValidDevIdx(uint8_t flag)
{
    uint8_t map_dev_idx = DEV_FLAG_INVALID_ROLE;
    for (uint8_t i = 0; i < BLE_CONN_NUM_MAX; i++) {
        if (flag == bt_addr_list[i][DEV_FLAG_POS]) {
            map_dev_idx = i;
            break;
        }
        else if (DEV_FLAG_INVALID_ROLE == bt_addr_list[i][DEV_FLAG_POS]) {
            cur_unused_idx = i;
        }
    }

    return map_dev_idx;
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
static void _USER_BLE_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf)
{
    LOG_I("scan info: addr{type: %d--mac[%02X:%02X:%02X:%02X:%02X:%02X]}, rssi: %d, adv_type: %d, adv_data[%d]: ",
            rep_addr->type, rep_addr->addr.val[0], rep_addr->addr.val[1], rep_addr->addr.val[2],
            rep_addr->addr.val[3], rep_addr->addr.val[4], rep_addr->addr.val[5],
            rssi, adv_type, buf->len);
    LOG_HEX(buf, buf->len);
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
static void _USER_SLAVE_Update_CurConnParam(uint8_t conn_hdl_idx)
{
    static uint32_t ng_cnts = 0;
    static uint32_t blink_cnts = 0;

    uint32_t c_h = cnnt_hdl_list[conn_hdl_idx];

    blink_cnts++;
    if (0 == (blink_cnts & 0xFFF)) {
        SYS_WORKING_LED_BLINK();    // SOC working
    }

    if ((BWR_SLAVE != cur_wk_st) || (0 == c_h) || (pending_disc)) return; // not slave or not connected or has pending disconnect req

    ng_cnts++;
    if (0 == (ng_cnts & 0xFFFF)) {
        struct bt_conn_info info;
        uint16_t c_iv = cnnt_intvl_val[conn_hdl_idx];

        (void)bt_conn_get_info((struct bt_conn *)c_h, &info);

        if (info.le.interval != c_iv) {
            BLE_CONN_PARAM_ts conn_param = {
                .intervalMin = c_iv,
                .intervalMax = c_iv,
                .latency = 0,
                .timeout = cnnt_to_val[conn_hdl_idx]
            };
            (void)tsBle_Update_ConnParam(c_h, &conn_param);
            cur_wk_st = BWR_IDLE;
            ng_cnts = 0;
            LOG_I("conn handle list[%d] update conn param", conn_hdl_idx);
        }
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
static void _USER_MASTER_SubNotifyCB(uint32_t cn_hdl, const void *data, uint16_t length)
{
    //must be master
    LOG_I("master rx notify data[%d]: ", length);
    LOG_HEX(data, length);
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
static void _USER_MASTER_SvcDiscCB(uint32_t cn_hdl, uint16_t attr_hdl, const BLE_UUID_ts *uuid, bool disc_done)
{
    if (false == disc_done) {
        if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, BT_UUID_HRS)) {
            (void)tsBleMaster_SvcInfo_Discover(cn_hdl, attr_hdl + 1, (BLE_UUID_ts *)BT_UUID_HRS_MEASUREMENT, BT_GATT_DISCOVER_CHARACTERISTIC, _USER_MASTER_SvcDiscCB);
        }
        else if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, BT_UUID_HRS_MEASUREMENT)) {
            (void)tsBleMaster_SvcInfo_Discover(cn_hdl, attr_hdl + 2, (BLE_UUID_ts *)BT_UUID_GATT_CCC, BT_GATT_DISCOVER_DESCRIPTOR, _USER_MASTER_SvcDiscCB);
            sub_val_hdl = attr_hdl + 1;
        }
        else {
            (void)tsBleMaster_SvcNotify_Subscribe(cn_hdl, sub_val_hdl, attr_hdl, BT_GATT_CCC_NOTIFY, _USER_MASTER_SubNotifyCB);
        }
    }
    else {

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
static bool _USER_Cmd_Init(void)
{
    ts800x_LL_Gpio_Init(TS_CMD_CTRL_UART_RX_PIN, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH1);
    ts800x_LL_Gpio_Set_Func(TS_CMD_CTRL_UART_RX_PIN, TS_CMD_CTRL_UART_RX_FUNC);
    ts800x_LL_Gpio_Set_Func(TS_CMD_CTRL_UART_TX_PIN, TS_CMD_CTRL_UART_TX_FUNC);

    _CMD_UART.Instance = TS_CMD_CTRL_UART_CH;
    _CMD_UART.Init.BaudRate = TS_CMD_CTRL_UART_BAUDRATE;
    _CMD_UART.Init.WordLength = UART_BYTESIZE8;
    _CMD_UART.Init.StopBits = UART_STOPBITS1;
    _CMD_UART.Init.Parity = UART_NOPARITY;
    return (HAL_OK == ts800x_HAL_Uart_Init(&_CMD_UART));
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
static bool _USER_Cmd_Send(uint8_t *data, uint16_t len, uint32_t timeout)
{
    return (HAL_OK == ts800x_HAL_Uart_Transmit(&_CMD_UART, data, len, timeout));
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
static bool _USER_Cmd_Recv(uint8_t *data, uint16_t len, uint32_t timeout)
{
    #if 0
    bool ret = true;
    for (uint16_t idx = 0, step_len = 4; (ret && (idx < len)); idx += step_len) {
        ret = (HAL_OK == ts800x_HAL_Uart_Receive(&_CMD_UART, &data[idx], step_len, timeout));
    }
    return ret;
    #else
    return (HAL_OK == ts800x_HAL_Uart_Receive(&_CMD_UART, data, len, timeout));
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
static void _USER_CmdProcess(void)
{
    if (_USER_Cmd_Recv(rcv_buf, MAX_UART_RX_BUF_LEN, 2)) {
        LOG_I("\nin cmd: cmd:%x, addr_type:%x, addr[%02x:%02x:%02x:%02x:%02x:%02x], dev_flag:%x",
                rcv_buf[0], rcv_buf[1],
                rcv_buf[2], rcv_buf[3], rcv_buf[4], rcv_buf[5], rcv_buf[6], rcv_buf[7],
                rcv_buf[8]);

        LOG_I("before cmd: pending_disc: %d, cur_wk_st: %d, cur_mst_nr: %d, cur_slv_nr: %d, cur_unused_idx: %d",
                        pending_disc, cur_wk_st, cur_mst_nr, cur_slv_nr, cur_unused_idx);
        uint8_t err = 0xFF;

        do
        {
            if (pending_disc) break; // disconnect pending...

            uint8_t cmd_type = rcv_buf[0];

            if (CMD_TYPE_SET_DEV_ADDR == cmd_type) {
                // set addr
                if (BWR_IDLE == cur_wk_st) {
                    tsBle_Set_MacAddr(0, rcv_buf + 2);

                    err = 0;
                    LOG_I("addr set succ");
                }
                else {
                    LOG_I("addr set err, cur_wk_st[%d] != 0", cur_wk_st);
                }
            }
            else {
                uint8_t dev_flag = rcv_buf[MAX_UART_RX_BUF_LEN - 1];
                uint8_t dev_idx = _USER_BLE_MapValidDevIdx(dev_flag);

                if (DEV_FLAG_INVALID_ROLE != dev_idx) {
                    // found
                    LOG_I("dev found idx[%d], ", dev_idx);
                    if (CMD_TYPE_DISCONN == cmd_type) {
                        // disconnect
                        tsBle_TerminateConnection(cnnt_hdl_list[dev_idx], 0x13);
                        pending_disc = dev_idx + 1;
                        err = 0;

                        LOG_I("dev idx[%d]-flag[%02X] disconnect", dev_idx, dev_flag);
                    }
                    else if ((CMD_TYPE_SCAN_STOP == cmd_type) && (DEV_FLAG_MASTER_UPPER_LIMIT > dev_flag)) {
                        // stop scan
                        if (BWR_MASTER == cur_wk_st) {
                            tsBleMaster_Set_ScanEnable(false);
                            bt_addr_list[dev_idx][DEV_FLAG_POS] = DEV_FLAG_INVALID_ROLE;
                            cur_wk_st = BWR_IDLE;
                            err = 0;
                            LOG_I("dev idx stop scan, then clear the def flag");
                        }
                        else {
                            LOG_I("dev idx stop scan err, cur_wk_st[%d] != 1", cur_wk_st);
                        }
                    }
                    else if ((CMD_TYPE_ADV_STOP == cmd_type) && (DEV_FLAG_SLAVE_LOWER_LIMIT <= dev_flag)) {
                        // stop adv
                        if (cur_wk_st == BWR_SLAVE) {
                            tsBleSlave_Set_AdvEnable(false);
                            bt_addr_list[dev_idx][DEV_FLAG_POS] = DEV_FLAG_INVALID_ROLE;
                            cur_wk_st = BWR_IDLE;
                            err = 0;
                            LOG_I("dev idx stop adv, then clear the def flag");
                        }
                        else {
                            LOG_I("dev idx stop adv err, cur_wk_st[%d] != 2", cur_wk_st);
                        }
                    }
                    else {
                        LOG_I("but cmd type[%x] or dev_flag[%x] not cmp", cmd_type, dev_flag);

                        if (DEV_FLAG_MASTER_UPPER_LIMIT > dev_flag) {
                            if (CMD_TYPE_SCAN_START == cmd_type) {
                            // start scan
                                if ((MAX_MASTER_CNNT_NR > cur_mst_nr) && (BWR_IDLE == cur_wk_st)) {
                                    bt_addr_list[cur_unused_idx][0] = rcv_buf[1];  // addr type
                                    bt_addr_list[cur_unused_idx][1] = rcv_buf[2];
                                    bt_addr_list[cur_unused_idx][2] = rcv_buf[3];
                                    bt_addr_list[cur_unused_idx][3] = rcv_buf[4];
                                    bt_addr_list[cur_unused_idx][4] = rcv_buf[5];
                                    bt_addr_list[cur_unused_idx][5] = rcv_buf[6];
                                    bt_addr_list[cur_unused_idx][6] = rcv_buf[7];
                                    bt_addr_list[cur_unused_idx][7] = rcv_buf[8];  // dev flag

                                    tsBleMaster_Set_ScanAddr(BT_ADDR_LE_PUBLIC, (BLE_ADDR_ts *)bt_addr_list[cur_unused_idx]);
                                    tsBleMaster_Set_ScanConnInterval(cnnt_intvl_val[cur_unused_idx], cnnt_intvl_val[cur_unused_idx]);
                                    tsBleMaster_Set_ScanConnTimeout(cnnt_to_val[cur_unused_idx]);
                                    tsBleMaster_Set_Scan2Conn();
                                    // tsBleMaster_ScanInfoReport_UpdateCB(_USER_BLE_ReportScanInfo);
                                    // tsBleMaster_Set_ScanEnable(true);

                                    cur_wk_st = BWR_MASTER;
                                    err = 0;
                                    LOG_I("new master add to list and start scan succ");
                                }
                                else {
                                    LOG_I("new master start scan err, cur_mst_nr[%d >= %d] or cur_wk_st[%d] != 0", cur_mst_nr, MAX_MASTER_CNNT_NR, cur_wk_st);
                                }
                            }
                            else {
                                LOG_I("new master cmd type[%x] isnot start scan", cmd_type);
                            }
                        }
                        else {
                            if (CMD_TYPE_ADV_START == cmd_type) {
                                // start adv
                                if ((MAX_SLAVE_CNNT_NR > cur_slv_nr) && (BWR_IDLE == cur_wk_st)) {
                                    memcpy(bt_addr_list[cur_unused_idx], rcv_buf + 1, MAX_UART_RX_BUF_LEN - 1);
                                    tsBle_Set_MacAddr(0, rcv_buf + 2);

                                    tsBleSlave_Set_AdvEnable(true);

                                    cur_wk_st = BWR_SLAVE;
                                    err = 0;
                                    LOG_I("new slave add to list and start adv succ");
                                }
                                else {
                                    LOG_I("new slave start adv err, cur_slv_nr[%d >= %d] or cur_wk_st[%d] != 0", cur_slv_nr, MAX_SLAVE_CNNT_NR, cur_wk_st);
                                }
                            }
                            else {
                                LOG_I("new slave cmd type[%x] isnot start adv", cmd_type);
                            }
                        }
                    }
                }
                else {
                    LOG_I("dev not found...");

                    if (DEV_FLAG_MASTER_UPPER_LIMIT > dev_flag) {
                        // is master op
                        if (CMD_TYPE_SCAN_START == cmd_type) {
                            // start scan
                            if ((MAX_MASTER_CNNT_NR > cur_mst_nr) && (BWR_IDLE == cur_wk_st)) {
                                bt_addr_list[cur_unused_idx][0] = rcv_buf[1];  // addr type
                                bt_addr_list[cur_unused_idx][1] = rcv_buf[2];
                                bt_addr_list[cur_unused_idx][2] = rcv_buf[3];
                                bt_addr_list[cur_unused_idx][3] = rcv_buf[4];
                                bt_addr_list[cur_unused_idx][4] = rcv_buf[5];
                                bt_addr_list[cur_unused_idx][5] = rcv_buf[6];
                                bt_addr_list[cur_unused_idx][6] = rcv_buf[7];
                                bt_addr_list[cur_unused_idx][7] = rcv_buf[8];  // dev flag

                                tsBleMaster_Set_ScanAddr(BT_ADDR_LE_PUBLIC, (BLE_ADDR_ts *)bt_addr_list[cur_unused_idx]);
                                tsBleMaster_Set_ScanConnInterval(cnnt_intvl_val[cur_unused_idx], cnnt_intvl_val[cur_unused_idx]);
                                tsBleMaster_Set_ScanConnTimeout(cnnt_to_val[cur_unused_idx]);
                                tsBleMaster_Set_Scan2Conn();
                                // tsBleMaster_ScanInfoReport_UpdateCB(_USER_BLE_ReportScanInfo);
                                // tsBleMaster_Set_ScanEnable(true);

                                cur_wk_st = BWR_MASTER;
                                err = 0;
                                LOG_I("new master add to list and start scan succ");
                            }
                            else {
                                LOG_I("new master start scan err, cur_mst_nr[%d >= %d] or cur_wk_st[%d] != 0", cur_mst_nr, MAX_MASTER_CNNT_NR, cur_wk_st);
                            }
                        }
                        else {
                            LOG_I("new master cmd type[%x] isnot start scan", cmd_type);
                        }
                    }
                    else {
                        // else is slave op
                        if (CMD_TYPE_ADV_START == cmd_type) {
                            // start adv
                            if ((MAX_SLAVE_CNNT_NR > cur_slv_nr) && (BWR_IDLE == cur_wk_st)) {
                                memcpy(bt_addr_list[cur_unused_idx], rcv_buf + 1, MAX_UART_RX_BUF_LEN - 1);
                                tsBle_Set_MacAddr(0, rcv_buf + 2);

                                tsBleSlave_Set_AdvEnable(true);

                                cur_wk_st = BWR_SLAVE;
                                err = 0;
                                LOG_I("new slave add to list and start adv succ");
                            }
                            else {
                                LOG_I("new slave start adv err, cur_slv_nr[%d >= %d] or cur_wk_st[%d] != 0", cur_slv_nr, MAX_SLAVE_CNNT_NR, cur_wk_st);
                            }
                        }
                        else {
                            LOG_I("new slave cmd type[%x] isnot start adv", cmd_type);
                        }
                    }
                }
            }
        } while (0);

        LOG_I("after cmd: pending_disc: %d, cur_wk_st: %d, cur_mst_nr: %d, cur_slv_nr: %d, cur_unused_idx: %d",
                        pending_disc, cur_wk_st, cur_mst_nr, cur_slv_nr, cur_unused_idx);

        for (int i = 0; i < BLE_CONN_NUM_MAX; i++) {
            LOG_I("cmd update bt_addr_list[%d]={%d:%02x:%02x:%02x:%02x:%02x:%02x:%x}", i,
                bt_addr_list[i][0], bt_addr_list[i][1], bt_addr_list[i][2], bt_addr_list[i][3],
                bt_addr_list[i][4], bt_addr_list[i][5], bt_addr_list[i][6], bt_addr_list[i][7]);
        }

        _USER_Cmd_Send(&err, 1, 10);
    }
}
/*******************************************************************************
 End of File
 ******************************************************************************/
