/******************************************************************************
 * @file:   user_master.c
 * @author: Techstorm Semi Application Team
 * @brief:  user_master source file
 *
 * @date:   Created on 2024-11-11
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "user_master.h"
#include "roles/ts_ble_master.h"
#include "ts_ble_def.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"
#include "log.h"
#include "ts800x_sleep.h"
#include "user_led.h"

#include "pdu.h"
#ifdef TS_BLE_HOST_V0
#include "host/gatt.h"
#include "host/att.h"
#include "v0_2_0/host/conn.h"
#endif
/******************************************************************************
 Quote External Const Declaration
 ******************************************************************************/

/******************************************************************************
 Quote External Variable Declaration
 ******************************************************************************/
TS_HAL_UART_HANDLE_ts CMD_UART_Config; // just be used only as master cmd option
volatile bool MTU_UpdateReq = false;
volatile bool PHY_UpdateReq = false;
volatile uint16_t LED_BlinkFreq = 0;
/******************************************************************************
 Quote External Function Declaration
 ******************************************************************************/

/******************************************************************************
 Local Macro Definition
 ******************************************************************************/
#define MASTER_CONN_MIN_INTVL       80   // 1s = 800 * 1.25ms
#define MASTER_CONN_MAX_INTVL       80   // 1s = 800 * 1.25ms
#define MASTER_CONN_LATENCY         0    // 1
#define MASTER_CONN_TIMEOUT         500  // 600 * 10ms

#define MASTER_SCAN_WIN_VAL         20   // num of 0.625ms
#define MASTER_SCAN_INTVL_VAL       400  // num of 0.625ms

#define DEVICE_NAME                 BLE_DEVICE_NAME
#define DEVICE_NAME_LEN             (sizeof(DEVICE_NAME) - 1)

// data xfer project primary service uuid
#define SLAVE_XDATA_SVC_UUID_VAL             (0xFF00)
#define SLAVE_XDATA_SVC_UUID                 BT_UUID_DECLARE_16(SLAVE_XDATA_SVC_UUID_VAL)

#define SLAVE_XDATA_SVC_CHAR_WT_UUID_VAL     (0xFF01)
#define SLAVE_XDATA_SVC_CHAR_WT_UUID         BT_UUID_DECLARE_16(SLAVE_XDATA_SVC_CHAR_WT_UUID_VAL)

#define SLAVE_XDATA_SVC_CHAR_RD_UUID_VAL     (0xFF02)
#define SLAVE_XDATA_SVC_CHAR_RD_UUID         BT_UUID_DECLARE_16(SLAVE_XDATA_SVC_CHAR_RD_UUID_VAL)

#define SLAVE_XDATA_SVC_CHAR_DESC_UUID_VAL   (0x2803)
#define SLAVE_XDATA_SVC_CHAR_DESC_UUID       BT_UUID_DECLARE_16(SLAVE_XDATA_SVC_CHAR_DESC_UUID_VAL)

#define SLAVE_XDATA_SVC_CCC_UUID_VAL         (0x2902)
#define SLAVE_XDATA_SVC_CCC_UUID             BT_UUID_DECLARE_16(SLAVE_XDATA_SVC_CCC_UUID_VAL)

#define SLAVE_SVC_UUID                      SLAVE_XDATA_SVC_UUID
#define SLAVE_SVC_CHAR_WT_DESC_UUID         SLAVE_XDATA_SVC_CHAR_DESC_UUID
#define SLAVE_SVC_CHAR_WT_UUID              SLAVE_XDATA_SVC_CHAR_WT_UUID
#define SLAVE_SVC_CHAR_RD_DESC_UUID         SLAVE_XDATA_SVC_CHAR_DESC_UUID
#define SLAVE_SVC_CHAR_RD_UUID              SLAVE_XDATA_SVC_CHAR_RD_UUID
#define SLAVE_SVC_CHAR_CCC_UUID             SLAVE_XDATA_SVC_CCC_UUID

#define LED_BLINK_DEF_FREQ                  0x1FFF
/******************************************************************************
 Local Type Definition
 ******************************************************************************/
typedef enum
{
    XDATA_SVC_UUID_ATTR_IDX,
    XDATA_SVC_CHAR_WT_DESC_UUID_ATTR_IDX,
    XDATA_SVC_CHAR_WT_UUID_ATTR_IDX,
    XDATA_SVC_CHAR_RD_DESC_UUID_ATTR_IDX,
    XDATA_SVC_CHAR_RD_UUID_ATTR_IDX,
    XDATA_SVC_CHAR_CCC_UUID_ATTR_IDX,
    XDATA_SVC_ATTR_MAX,
} SLAVE_XDATA_SVC_ATTR_HANDLE_te;

typedef struct
{
    uint16_t wtHandle;  // master write data to slave via the handle
    uint16_t rdHandle;  // master read data from slave via the handle
    uint16_t cccHandle; // change slave notify enable or disable, 1:enable notify, 0:disable notify
    uint16_t ntfHandle; // master subscribe notify data from slave
} SLAVE_XDATA_SVC_ATTR_HANDLE_ts;

#define SLAVE_SVC_UUID_ATTR                 XDATA_SVC_UUID_ATTR_IDX
#define SLAVE_SVC_CHAR_WT_DESC_UUID_ATTR    XDATA_SVC_CHAR_WT_DESC_UUID_ATTR_IDX
#define SLAVE_SVC_CHAR_WT_UUID_ATTR         XDATA_SVC_CHAR_WT_UUID_ATTR_IDX
#define SLAVE_SVC_CHAR_RD_DESC_UUID_ATTR    XDATA_SVC_CHAR_RD_DESC_UUID_ATTR_IDX
#define SLAVE_SVC_CHAR_RD_UUID_ATTR         XDATA_SVC_CHAR_RD_UUID_ATTR_IDX
#define SLAVE_SVC_CHAR_CCC_UUID_ATTR        XDATA_SVC_CHAR_CCC_UUID_ATTR_IDX
#define SLAVE_SVC_ATTR_MAX                  XDATA_SVC_ATTR_MAX

typedef struct
{
    uint32_t connHandle;
    bool notifyEnable;
    bool readyToConn;
    BLE_ADDR_ts connSlaveAddr;
    SLAVE_XDATA_SVC_ATTR_HANDLE_te   svcAttrIdx;
    SLAVE_XDATA_SVC_ATTR_HANDLE_ts   svcAttrHandle;
} MASTER_ts;

typedef struct
{
    uint8_t recvByte;
    bool recvCpl;
} CMD_INFO_ts;

/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/
static MASTER_ts _MasterCtrl =
{
    .connSlaveAddr.type = BLE_MAC_ADDR_TYPE_SLAVE,
    .connSlaveAddr.addr.val = BLE_MAC_ADDR_INFO_SLAVE
};

static BLE_GATT_MTU_PARAMS_ts _MTU_Params = {0};
static CMD_INFO_ts _CmdInfo = {0};
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_MASTER_SvcDiscCB(uint32_t conn_handle, uint16_t uuid_attr_handle, const BLE_UUID_ts *uuid, bool disc_done);
static void _USER_MASTER_SvcSubNotifyCB(uint32_t conn_handle, const void *data, uint16_t length);
static void _USER_MASTER_SvcReadResponseCB(uint32_t conn_handle, const void *data, uint16_t length);
static void _USER_MASTER_SvcWriteResponseCB(uint32_t conn_handle, const void *data, uint16_t length);

static void _USER_MASTER_MTUExchangeCB(struct bt_conn *conn, uint8_t err, BLE_GATT_MTU_PARAMS_ts *params);
static void _USER_MASTER_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf);
static void _USER_MASTER_Connect(BLE_ADDR_ts *slave_addr_info);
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
void userMaster_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
{
    switch (dev_evt_type) {
        case DEVEVT_FAIL: {
            LOG_E("Ble init NG (err %d)\n", result);
            break;
        }
        case DEVEVT_INIT: {
            LOG_I("Ble initializing!");
            /* mac addr must be set before ble ready */

            // TS800X_SLEEP_FLAG_CLR();
            _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _MTU_Params.func = _USER_MASTER_MTUExchangeCB;
            LED_BlinkFreq = LED_BLINK_DEF_FREQ;
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = 0;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), get mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            // TODO user can set adv param, or start adv/scan
            tsBleMaster_ScanInfoReport_UpdateCB(_USER_MASTER_ReportScanInfo);
            tsBleMaster_Set_ScanIntervalWindow(MASTER_SCAN_INTVL_VAL, MASTER_SCAN_WIN_VAL);
            // tsBleMaster_Set_ScanEnable(true);
            _USER_MASTER_Connect((BLE_ADDR_ts *)&_MasterCtrl.connSlaveAddr);
            break;
        }
        case DEVEVT_SCAN: {
            LOG_I("Ble scan turn %s!!", (result ? "on" : "off"));
            if ((result == 0) && (_MasterCtrl.readyToConn)) {
                _USER_MASTER_Connect((BLE_ADDR_ts *)&_MasterCtrl.connSlaveAddr);
            }
            else if (result) {
                _MasterCtrl.readyToConn = false;
            }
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
void userMaster_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            LED_BlinkFreq = LED_BLINK_DEF_FREQ;
            BLE_CONN_LED_ON();
            _MasterCtrl.connHandle = conn_handle;
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            _MasterCtrl.svcAttrIdx = SLAVE_SVC_UUID_ATTR;
            int ret = tsBleMaster_SvcInfo_Discover(conn_handle, BT_ATT_FIRST_ATTRIBUTE_HANDLE, (BLE_UUID_ts *)SLAVE_SVC_UUID, BT_GATT_DISCOVER_PRIMARY, _USER_MASTER_SvcDiscCB);
            LOG_I("svc disc ret: %d", ret);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            LED_BlinkFreq = LED_BLINK_DEF_FREQ;
            BLE_DISCONN_LED_OFF();
            _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _USER_MASTER_Connect((BLE_ADDR_ts *)&_MasterCtrl.connSlaveAddr);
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
void userMaster_CmdInit(void)
{

    CMD_UART_Config.Instance = TS_CMD_CTRL_UART_CH;
    CMD_UART_Config.Init.BaudRate = TS_CMD_CTRL_UART_BAUDRATE;
    CMD_UART_Config.Init.WordLength = UART_BYTESIZE8;
    CMD_UART_Config.Init.StopBits = UART_STOPBITS1;
    CMD_UART_Config.Init.Parity = UART_NOPARITY;
    ts800x_HAL_Uart_Init(&CMD_UART_Config);

    ts800x_LL_Gpio_Init(TS_CMD_CTRL_UART_RX_PIN, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH1);
    ts800x_LL_Gpio_Set_Func(TS_CMD_CTRL_UART_RX_PIN, TS_CMD_CTRL_UART_RX_FUNC);
    ts800x_LL_Gpio_Set_Func(TS_CMD_CTRL_UART_TX_PIN, TS_CMD_CTRL_UART_TX_FUNC);
    
    NVIC_EnableIRQ(TS_CMD_CTRL_UART_IQR);
    char *hw = "cmd uart init ok";
    ts800x_HAL_Uart_Transmit(&CMD_UART_Config, (uint8_t *)hw, strlen(hw), 100);
    ts800x_HAL_Uart_IT_Receive(&CMD_UART_Config, &_CmdInfo.recvByte, 1);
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
void userMaster_CmdProcess(void)
{
    if ((BLE_INVALID_CONN_HANDLE != _MasterCtrl.connHandle)
            && (0 != _MasterCtrl.svcAttrHandle.cccHandle)
            && _CmdInfo.recvCpl) {

        int ret = 0;
        _CmdInfo.recvCpl = false;

        switch (_CmdInfo.recvByte) {
            case 'w':{
                // write data to slave
                char *data = "master write test";
                uint16_t len = strlen(data);
                #if 0
                // write with response
                ret = tsBleMaster_SvcChar_Write_ViaAttrHandle(
                                            _MasterCtrl.connHandle,
                                            _MasterCtrl.svcAttrHandle.wtHandle,
                                            (void *)data,
                                            len,
                                            _USER_MASTER_SvcWriteResponseCB
                                        );
                #else
                // write without response
                ret = tsBleMaster_SvcChar_WriteNotRes_ViaAttrHandle(
                                            _MasterCtrl.connHandle,
                                            _MasterCtrl.svcAttrHandle.wtHandle,
                                            (void *)data,
                                            len,
                                            0
                                        );
                #endif
                LOG_I("master write ret: %d", ret);
                break;
            }
            case 'r':{
                // read data from slave
                #if 0
                ret = tsBleMaster_SvcChar_Read_ViaUuid(
                                            _MasterCtrl.connHandle,
                                            SLAVE_SVC_CHAR_RD_UUID,
                                            _USER_MASTER_SvcReadResponseCB
                                        );
                #else
                ret = tsBleMaster_SvcChar_Read_ViaAttrHandle(
                                            _MasterCtrl.connHandle,
                                            _MasterCtrl.svcAttrHandle.rdHandle,
                                            _USER_MASTER_SvcReadResponseCB
                                        );
                #endif
                LOG_I("master read ret: %d", ret);
                break;
            }
            case 'e':{
                // enable slave ntf to master
                ret = tsBleMaster_SvcNotify_Subscribe(
                                            _MasterCtrl.connHandle,
                                            _MasterCtrl.svcAttrHandle.ntfHandle,
                                            _MasterCtrl.svcAttrHandle.cccHandle,
                                            BT_GATT_CCC_NOTIFY,
                                            _USER_MASTER_SvcSubNotifyCB
                                        );
                LOG_I("master enntf ret: %d", ret);
                break;
            }
            case 'd':{
                // disable slave ntf to master
                ret = tsBleMaster_SvcNotify_UnSubscribe(
                                            _MasterCtrl.connHandle,
                                            _MasterCtrl.svcAttrHandle.ntfHandle,
                                            _MasterCtrl.svcAttrHandle.cccHandle,
                                            BT_GATT_CCC_NOTIFY
                                        );
                LOG_I("master disntf ret: %d", ret);
                break;
            }
            default:
                LOG_I("unknow: %x", _CmdInfo.recvByte);
                break;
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
void userMaster_MTU_UpdateReq(void)
{
    if (MTU_UpdateReq && (BLE_INVALID_CONN_HANDLE != _MasterCtrl.connHandle)) {
        MTU_UpdateReq = false;
        bool ret = bt_gatt_exchange_mtu((BLE_CONN_ts *)_MasterCtrl.connHandle, &_MTU_Params);
        LOG_I("mtu change res: %d", ret);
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
void userMaster_PHY_UpdateReq(void)
{
    if (PHY_UpdateReq && (BLE_INVALID_CONN_HANDLE != _MasterCtrl.connHandle)) {
        PHY_UpdateReq = false;
        static uint8_t idx = 0;
        struct bt_conn_le_phy_param phy_param = {0};
        char phy_mode[3] = {0};

        switch (idx++) {
            case 0: {
                phy_param.options = BT_CONN_LE_PHY_OPT_CODED_S8;
                phy_param.pref_tx_phy = BT_GAP_LE_PHY_CODED;
                phy_param.pref_rx_phy = BT_GAP_LE_PHY_CODED;
                LED_BlinkFreq = 0xFFFF;
                phy_mode[0] = 'S';
                phy_mode[1] = '8';
                break;
            }
            case 1: {
                phy_param.options = BT_CONN_LE_PHY_OPT_NONE;
                phy_param.pref_tx_phy = BT_GAP_LE_PHY_1M;
                phy_param.pref_rx_phy = BT_GAP_LE_PHY_1M;
                LED_BlinkFreq = 0x3FFF;
                phy_mode[0] = '1';
                phy_mode[1] = 'M';
                break;
            }
            case 2: {
                phy_param.options = BT_CONN_LE_PHY_OPT_NONE;
                phy_param.pref_tx_phy = BT_GAP_LE_PHY_2M;
                phy_param.pref_rx_phy = BT_GAP_LE_PHY_2M;
                LED_BlinkFreq = 0xFFF;
                phy_mode[0] = '2';
                phy_mode[1] = 'M';
                break;
            }
            case 3: {
                phy_param.options = BT_CONN_LE_PHY_OPT_CODED_S2;
                phy_param.pref_tx_phy = BT_GAP_LE_PHY_CODED;
                phy_param.pref_rx_phy = BT_GAP_LE_PHY_CODED;
                LED_BlinkFreq = 0x7FFF;
                phy_mode[0] = 'S';
                phy_mode[1] = '2';
                break;
            }
            default:
                LED_BlinkFreq = LED_BLINK_DEF_FREQ;
                phy_mode[0] = 'D';
                phy_mode[1] = 'F';
                idx = 0;
                break;
        }
        bool ret = bt_conn_le_phy_update((BLE_CONN_ts *)_MasterCtrl.connHandle, &phy_param);
        LOG_I("%c%c phy change res: %d", phy_mode[0], phy_mode[1], ret);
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
void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    _CmdInfo.recvCpl = true;
    ts800x_HAL_Uart_IT_Receive(&CMD_UART_Config, &_CmdInfo.recvByte, 1);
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
static void _USER_MASTER_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf)
{
    LOG_I("scan info: addr{type: %d--mac[%02X:%02X:%02X:%02X:%02X:%02X]}, rssi: %d, adv_type: %d, adv_data[%d]: ",
            rep_addr->type, rep_addr->addr.val[0], rep_addr->addr.val[1], rep_addr->addr.val[2],
            rep_addr->addr.val[3], rep_addr->addr.val[4], rep_addr->addr.val[5],
            rssi, adv_type, buf->len);
    LOG_HEX(buf->data, buf->len);

	if ((false == _MasterCtrl.readyToConn) &&
        (rep_addr->type == _MasterCtrl.connSlaveAddr.type) &&
        (0 == memcmp(&_MasterCtrl.connSlaveAddr.addr.val[0], rep_addr->addr.val, BLE_MAC_ADDR_SIZE))) {

        _MasterCtrl.readyToConn = true;
        tsBleMaster_Set_ScanEnable(false);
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
static void _USER_MASTER_SvcSubNotifyCB(uint32_t conn_handle, const void *data, uint16_t length)
{
    LOG_I("master recv notify data[%d]: ", length);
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
static void _USER_MASTER_SvcReadResponseCB(uint32_t conn_handle, const void *data, uint16_t length)
{
    LOG_I("master read char res data[%d]: ", length);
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
static void _USER_MASTER_SvcWriteResponseCB(uint32_t conn_handle, const void *data, uint16_t length)
{
    LOG_I("master write char res data[%d]: ", length);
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
static void _USER_MASTER_MTUExchangeCB(struct bt_conn *conn, uint8_t err, BLE_GATT_MTU_PARAMS_ts *params)
{
    static bool idx = false;
    bool ret = false;
    struct bt_conn_le_data_len_param data_len_param;
    uint16_t cur_mtu = bt_att_get_mtu(conn);
    uint16_t tx_max_len = MIN(PDU_PAYLOAD_SIZE_MAX, cur_mtu);

    idx = !idx;

    data_len_param.tx_max_len = idx ? tx_max_len : 0x100;
    data_len_param.tx_max_time = data_len_param.tx_max_len << 3;

    ret = bt_conn_le_data_len_update(conn, &data_len_param);
    LOG_I("mtu exchange cb conn handle:%d, err:%d, mtu:%d\n", conn->handle, err, cur_mtu);
    LOG_I("data len change tx len: %d,tx time: %d, res: %d", data_len_param.tx_max_len, data_len_param.tx_max_time, ret);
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
    if (false == disc_done) {
        uint16_t next_uuid_attr_handle = uuid_attr_handle + 1;
        bool find_attr = true;

        do {
            find_attr = true;
            switch (_MasterCtrl.svcAttrIdx++) {
                case SLAVE_SVC_UUID_ATTR: {
                    if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, SLAVE_SVC_UUID)) {
                        LOG_I("disc xfer svc uuid:[type->0x%X, val->0x%04X], attr:[handle->0x%X/%X], next to disc char wt uuid",
                                uuid->type, BT_UUID_16(uuid)->val, uuid_attr_handle, next_uuid_attr_handle);

                        (void)tsBleMaster_SvcInfo_Discover(conn_handle, next_uuid_attr_handle, (BLE_UUID_ts *)SLAVE_SVC_CHAR_WT_UUID, BT_GATT_DISCOVER_ATTRIBUTE, _USER_MASTER_SvcDiscCB);
                    }
                    break;
                }
                case SLAVE_SVC_CHAR_WT_UUID_ATTR: {
                    if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, SLAVE_SVC_CHAR_WT_UUID)) {
                        LOG_I("disc xfer svc char wt uuid:[type->0x%X, val->0x%04X], attr:[handle->0x%X/%X], next to disc char rd uuid",
                                uuid->type, BT_UUID_16(uuid)->val, uuid_attr_handle, next_uuid_attr_handle);

                        (void)tsBleMaster_SvcInfo_Discover(conn_handle, next_uuid_attr_handle, (BLE_UUID_ts *)SLAVE_SVC_CHAR_RD_UUID, BT_GATT_DISCOVER_ATTRIBUTE, _USER_MASTER_SvcDiscCB);

                        _MasterCtrl.svcAttrHandle.wtHandle = uuid_attr_handle;
                        LOG_I("save wt handle:0x%04X", _MasterCtrl.svcAttrHandle.wtHandle);
                    }
                    break;
                }
                case SLAVE_SVC_CHAR_RD_UUID_ATTR: {
                    if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, SLAVE_SVC_CHAR_RD_UUID)) {
                        LOG_I("disc xfer svc char rd uuid:[type->0x%X, val->0x%04X], attr:[handle->0x%X/%X]",
                                uuid->type, BT_UUID_16(uuid)->val, uuid_attr_handle, next_uuid_attr_handle);

                        (void)tsBleMaster_SvcInfo_Discover(conn_handle, next_uuid_attr_handle, (BLE_UUID_ts *)SLAVE_SVC_CHAR_CCC_UUID, BT_GATT_DISCOVER_DESCRIPTOR, _USER_MASTER_SvcDiscCB);

                        _MasterCtrl.svcAttrHandle.rdHandle = uuid_attr_handle;
                        LOG_I("save rd handle:0x%04X", _MasterCtrl.svcAttrHandle.rdHandle);
                    }
                    break;
                }
                case SLAVE_SVC_CHAR_CCC_UUID_ATTR: {
                    if (0 == bt_uuid_cmp((struct bt_uuid *)uuid, SLAVE_SVC_CHAR_CCC_UUID)) {
                        LOG_I("disc xfer svc char ccc uuid:[type->0x%X, val->0x%04X], attr:[handle->0x%X/%X]",
                                uuid->type, BT_UUID_16(uuid)->val, uuid_attr_handle, next_uuid_attr_handle);

                        _MasterCtrl.svcAttrHandle.ntfHandle = uuid_attr_handle - 1; // master recv slave notify data handle
                        _MasterCtrl.svcAttrHandle.cccHandle = uuid_attr_handle;

                        // master enable slave notify ddata, and subscribe slave notify data
                        (void)tsBleMaster_SvcNotify_Subscribe(conn_handle, _MasterCtrl.svcAttrHandle.ntfHandle, uuid_attr_handle, BT_GATT_CCC_NOTIFY, _USER_MASTER_SvcSubNotifyCB);

                        LOG_I("save ccc handle:0x%04X, sub val handle:0x%04X", _MasterCtrl.svcAttrHandle.cccHandle, _MasterCtrl.svcAttrHandle.ntfHandle);
                    }
                    break;
                }
                default:
                    find_attr = false;
                    break;
            }
        } while((false == find_attr) && (SLAVE_SVC_ATTR_MAX != _MasterCtrl.svcAttrIdx));
    }
    else {
        LOG_I("svc discover complete!!");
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
static void _USER_MASTER_Connect(BLE_ADDR_ts *slave_addr_info)
{
    LOG_I("try to scan target slave, then connect...");
    tsBleMaster_Set_ScanAddr(BT_ADDR_LE_PUBLIC, slave_addr_info);
    tsBleMaster_Set_ScanConnInterval(MASTER_CONN_MIN_INTVL, MASTER_CONN_MAX_INTVL);
    tsBleMaster_Set_ScanConnTimeout(MASTER_CONN_TIMEOUT);
    tsBleMaster_Set_Scan2Conn();
}
/*******************************************************************************
 End of File
 ******************************************************************************/
