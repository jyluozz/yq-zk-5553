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
#include "user_simple_profile.h"
#include "fota_profile.h"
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
#define DFT_SLP_CONN_MIN_INTVL      100     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_MAX_INTVL      200     // 1s = 800 * 1.25ms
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
static uint8_t _ADTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static BLE_AD_ts _AdvData[] =
{
    #if 0
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)),
    #else
    {
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    },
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
    #endif
};

/* Scan response data info */
static BLE_AD_ts _ScanResData[] ={};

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


            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, 0);
            ts_fota_svc_AddSvcItems();
            userSimpleProfile_AddSvcItems();
            
            userSimpleProfile_RegistCBs(_USER_SLAVER_SvcRecv_FromMaster, _USER_SLAVER_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), get mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            TS800X_SLEEP_FLAG_SET();
            intvl_dec = 0;
            ts_ota_tx_enable_set(0);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            tsBleSlave_Set_AdvInterval(0x40, 0x50);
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
            LOG_I("new connect!");
            break;
        }
        case GAPEVT_DISCONNECTED: {
            LOG_I("disconnect!");
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            TS800X_SLEEP_FLAG_SET();
            ts_ota_tx_enable_set(0);
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
            break;
        }
        case GAPEVT_CONN_PARAM_REQ: {
            /* code */
            break;
        }
        case GAPEVT_CONN_PARAM_UPDATED: {
            BLE_GAP_CONN_PARAM_UPDATED_ts param_updated = *(BLE_GAP_CONN_PARAM_UPDATED_ts *)gap_evt_info;
            LOG_I("conn param updated: {itv[%d], latency[%d], timeout[%d]",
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
uint32_t  counter = 0;
void _USER_SLAVE_Change_Interval(void)
{
    // if (AON_CTRL->WAKEUP_RECORD != 0)
    // {//is wake-up by gpio
    //         TS800X_SLEEP_FLAG_CLR();
    // }
    counter ++;

#ifdef TS_EN_DEEP_SLEEP
    if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE) && (0 == TS800X_SLEEP_FLAG_GET()) && ((counter & 0xFFFF) == 0))
    {
        BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
        if(!tsBle_Get_ConnParam(_SlaveCtrl.connHandle, &conn_get_param))
        {
            if (conn_get_param.interval < 100)
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = DFT_SLP_CONN_MIN_INTVL - intvl_dec,
                    .intervalMax = DFT_SLP_CONN_MAX_INTVL - intvl_dec,
                    .latency = DFT_SLP_CONN_LATENCY,
                    .timeout = DFT_SLP_CONN_TIMEOUT
                };

                tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);

                if (intvl_dec < DFT_SLP_CONN_MIN_INTVL)
                {
                   intvl_dec += 10;
                }
            }
            else
            {
                TS800X_SLEEP_FLAG_SET();
            }
        }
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


/*******************************************************************************
 End of File
 ******************************************************************************/
