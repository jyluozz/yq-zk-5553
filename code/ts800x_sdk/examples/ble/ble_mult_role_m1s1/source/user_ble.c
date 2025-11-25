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
#include "ts800x_sleep.h"

#ifdef TS_BLE_HOST_V0
#include "host/gatt.h"
#include "host/att.h"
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
#define MASTER_CONN_MIN_INTVL      80     // 1s = 800 * 1.25ms
#define MASTER_CONN_MAX_INTVL      80     // 1s = 800 * 1.25ms
#define MASTER_CONN_LATENCY        0      // 1
#define MASTER_CONN_TIMEOUT        500    // 600 * 10ms

#define ADV_INTVL_VAL       160   // num of 0.625ms
#define SCAN_WIN_VAL        60    // num of 0.625ms
#define SCAN_INTVL_VAL      200    // num of 0.625ms

#define MAX_MASTER_CNNT_NR  2
#define MAX_SLAVE_CNNT_NR   (BLE_CONN_NUM_MAX - MAX_MASTER_CNNT_NR)

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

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

static uint8_t  cur_wk_st = 0;

static bool connect_flag = false;
static MASTER_ts _MasterCtrl =
{
    .connSlaveAddr.type = BLE_MAC_ADDR_TYPE_SLAVE,
    .connSlaveAddr.addr.val = BLE_MAC_ADDR_INFO_SLAVE
};

/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);
static void _USER_MASTER_SvcSubNotifyCB(uint32_t conn_handle, const void *data, uint16_t length);
static void _USER_BLE_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf);

static void _USER_MASTER_SvcDiscCB(uint32_t conn_handle, uint16_t uuid_attr_handle, const BLE_UUID_ts *uuid, bool disc_done);
static void _USER_MASTER_SubNotifyCB(uint32_t cn_hdl, const void *data, uint16_t length);

static void _USER_Connect(void);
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
            _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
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

            // TODO user can set adv param, or start adv/scan

            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0/*ARRAY_SIZE(_ScanResData)*/);
            tsBleSlave_Set_AdvEnable(true);

            tsBleMaster_ScanInfoReport_UpdateCB(_USER_BLE_ReportScanInfo);
            tsBleMaster_Set_ScanEnable(true);
            break;
        }
        case DEVEVT_ADV: {
            LOG_I("Ble adv turn %s!!", (result ? "on" : "off"));
            break;
        }
        case DEVEVT_SCAN: {
            LOG_I("Ble scan turn %s!!", (result ? "on" : "off"));
            if((result == 0) &&(connect_flag == true))
            {
                connect_flag = false;
                _USER_Connect();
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
void userBle_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            TS800X_SLEEP_FLAG_CLR();
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);

            if(BWR_MASTER == cur_wk_st)
            {
				cur_wk_st = BWR_SLAVE;
                LOG_I("master connect!");
                _MasterCtrl.connHandle = conn_handle;
                _MasterCtrl.svcAttrIdx = SLAVE_SVC_UUID_ATTR;
                (void)tsBleMaster_SvcInfo_Discover(conn_handle, BT_ATT_FIRST_ATTRIBUTE_HANDLE, (BLE_UUID_ts *)BT_UUID_DECLARE_16(BLE_XDATA_SVC_UUID), BT_GATT_DISCOVER_PRIMARY, _USER_MASTER_SvcDiscCB);
            }
            else
            {
                LOG_I("slave connect!");
                _SlaveCtrl.connHandle = conn_handle;
            }
            break;
        }
        case GAPEVT_DISCONNECTED: {
            TS800X_SLEEP_FLAG_CLR();
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);

            if(_MasterCtrl.connHandle == conn_handle)
            {
                LOG_I("disconnect reason: %X", disconn.reason);
                _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
                tsBleMaster_Set_ScanEnable(true);
            }
            else if(_SlaveCtrl.connHandle == conn_handle)
            {
                _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
                _SlaveCtrl.notifyEnable = false;
                TS800X_SLEEP_FLAG_SET();
                tsBleSlave_Set_AdvEnable(true);
            }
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
static void _USER_BLE_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf)
{
    LOG_I("scan info: addr{type: %d--mac[%02X:%02X:%02X:%02X:%02X:%02X]}, rssi: %d, adv_type: %d, adv_data[%d]: ",
                rep_addr->type, rep_addr->addr.val[0], rep_addr->addr.val[1], rep_addr->addr.val[2],
                rep_addr->addr.val[3], rep_addr->addr.val[4], rep_addr->addr.val[5],
                rssi, adv_type, buf->len);
//    LOG_HEX(buf->data, buf->len);
//    LOG_I("\n");
    if(0 == memcmp(_MasterCtrl.connSlaveAddr.addr.val,rep_addr->addr.val,6))
    {
        connect_flag = true;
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
static void _USER_MASTER_ATT_Write(uint32_t cn_hdl,  uint8_t *data, uint16_t length)
{
    if(cn_hdl != BLE_INVALID_CONN_HANDLE)
    {
        tsBleMaster_SvcChar_WriteNotRes_ViaAttrHandle(cn_hdl, _MasterCtrl.svcAttrHandle.wtHandle, data, length, 0);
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
static void _USER_Connect(void)
{
    cur_wk_st = BWR_MASTER;
    LOG_I("finded slave,connect...");
    tsBleMaster_Set_ScanAddr(BT_ADDR_LE_PUBLIC, (BLE_ADDR_ts *)&_MasterCtrl.connSlaveAddr);
    tsBleMaster_Set_ScanConnInterval(MASTER_CONN_MIN_INTVL, MASTER_CONN_MAX_INTVL);
    tsBleMaster_Set_ScanConnTimeout(MASTER_CONN_TIMEOUT);
    tsBleMaster_Set_Scan2Conn();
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
uint8_t buff_tx[20] = {0x68,0x13,0x00,0x43,0x05,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0xA7,0xE6,0x05,0x01,0x00,0xD5,0x1D,0x16};
 void userBle_Process(void)
{
    static uint32_t  ng_cnts = 0;

    if (_MasterCtrl.connHandle == BLE_INVALID_CONN_HANDLE) return; // not slave or not connected or has pending disconnect req

    ng_cnts++;
    if (0 == (ng_cnts & 0xFFFFF))
    {
        _USER_MASTER_ATT_Write(_MasterCtrl.connHandle, buff_tx, 20);
    }
}
/*******************************************************************************
 End of File
 ******************************************************************************/
