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
#include "user_slave.h"
#include "cfg_def_ble.h"
#include "roles/ts_ble_slave.h"
#include "log.h"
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
#define DFT_SLP_CONN_MIN_INTVL  400     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_MAX_INTVL  600     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_LATENCY    0      // 1
#define DFT_SLP_CONN_TIMEOUT    400    // 600 * 10ms

#define DEVICE_NAME             BLE_DEVICE_NAME
#define DEVICE_NAME_LEN         (sizeof(DEVICE_NAME) - 1)

/******************************************************************************
 Local Type Definition
 ******************************************************************************/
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
static uint32_t  intvl_dec;

static SLAVE_ts _SlaveCtrl = {0};

/* Advertising data info */
static uint8_t _ADTypeData_ADFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _ADTypeData_DevAppearance[] = {BT_UUID_16_ENCODE(BLE_CFG_DEV_APPEARANCE)};
static BLE_AD_ts _AdvData[] =
{
    {
        .type = (BT_DATA_FLAGS),
        .data_len = sizeof(_ADTypeData_ADFlags),
        .data = (const uint8_t *)(_ADTypeData_ADFlags)
    },
    {
        .type = (BT_DATA_GAP_APPEARANCE),
        .data_len = sizeof(_ADTypeData_DevAppearance),
        .data = (const uint8_t *)(_ADTypeData_DevAppearance)
    },
    {
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    }
};

/* Scan response data info */
static uint8_t _SRTypeData_SRFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static BLE_AD_ts _ScanResData[] =
{
    {
        .type = (BT_DATA_FLAGS),
        .data_len = sizeof(_SRTypeData_SRFlags),
        .data = (const uint8_t *)(_SRTypeData_SRFlags)
    }
};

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
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[] = BLE_MAC_ADDR_INFO;
            tsBle_Set_MacAddr(addr_type, mac_addr);
            LOG_I("set mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            TS800X_SLEEP_FLAG_SET();
            intvl_dec = 0;
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;

            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0/*ARRAY_SIZE(_ScanResData)*/);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            // TODO user can set adv param, or start adv/scan
             BLE_ADV_PARAM_ts advParam = {
                .intervalMin = 1600,
                .intervalMax = 1600,
                .type = GAPADV_TYPE_NONCONN_IND,
                .ownAddrType = GAPADV_ADDR_PUBLIC,
                .directAddr = {0},
                .channelMap = GAPADV_MAP_ALL,
                .filterPolicy = GAPADV_FP_NO
             };
            tsBleSlave_Update_AdvParam(&advParam);
            tsBleSlave_Set_AdvEnable(true);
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
            TS800X_SLEEP_FLAG_CLR();
            intvl_dec = 0;
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            TS800X_SLEEP_FLAG_SET();
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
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
/*******************************************************************************
 End of File
 ******************************************************************************/
