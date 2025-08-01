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
#define DFT_SLP_CONN_MIN_INTVL  800     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_MAX_INTVL  850     // 1s = 800 * 1.25ms
#define DFT_SLP_CONN_LATENCY    0       // 1
#define DFT_SLP_CONN_TIMEOUT    500     // 600 * 10ms

#define ENTER_SLP_CONN_INTVL    700

#define DEF_SLP_ADV_MIN_INTVL   1600
#define DEF_SLP_ADV_MAX_INTVL   1600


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
//    {
//        .type = (BT_DATA_FLAGS),
//        .data_len = sizeof(_ADTypeData_ADFlags),
//        .data = (const uint8_t *)(_ADTypeData_ADFlags)
//    },
//    {
//        .type = (BT_DATA_UUID16_ALL),
//        .data_len = sizeof(_ADTypeData_SvcUuid),
//        .data = (const uint8_t *)(_ADTypeData_SvcUuid)
//    },
//    {
//        .type = (BT_DATA_NAME_COMPLETE),
//        .data_len = DEVICE_NAME_LEN,
//        .data = (const uint8_t *)(DEVICE_NAME)
//    }
    #endif
};

/* Scan response data info */
static uint8_t _SRTypeData_SRFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _SRTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
static BLE_AD_ts _ScanResData[] =
{
    #if 0
    BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID))
    #else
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
    {
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    }
    #endif
};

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

            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;

            tsBleSlave_Set_AdvData(_AdvData, 0/*ARRAY_SIZE(_AdvData)*/);
            tsBleSlave_Set_AdvScanRspData(_ScanResData, ARRAY_SIZE(_ScanResData));
            userSimpleProfile_AddSvcItems();
            userSimpleProfile_RegistCBs(_USER_SLAVER_SvcRecv_FromMaster, _USER_SLAVER_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
						if(DEF_SLP_ADV_MIN_INTVL >= 3200)
						{
							ts800x_Sleep_Set_Pre_Wakeup_Time(60);
							ts800x_Sleep_Update_Pre_Wakeup_Val(30);
						}
            tsBleSlave_Set_AdvInterval(DEF_SLP_ADV_MIN_INTVL, DEF_SLP_ADV_MAX_INTVL);
            tsBleSlave_Set_AdvEnable(true);
            TS800X_SLEEP_FLAG_SET();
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
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            // start next adv when disconnect, user can set new adv param before start adv
            tsBleSlave_Set_AdvEnable(true);
            TS800X_SLEEP_FLAG_SET();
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
            LOG_I("param updated: {itv[%d], latency[%d], timeout[%d]",
                    param_updated.interval, param_updated.latency, param_updated.timeout);

            // if(param_updated.interval>100)
            // {
            //     LOG_I("change 50");
            //     BLE_CONN_PARAM_ts conn_param = {
            //         .intervalMin = 30,
            //         .intervalMax = 50,
            //         .latency = DFT_SLP_CONN_LATENCY,
            //         .timeout = DFT_SLP_CONN_TIMEOUT};

            //     int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
                
            // }

            // if(param_updated.interval<100)
            // {
            //     LOG_I("change 800");
            //     BLE_CONN_PARAM_ts conn_param = {
            //         .intervalMin = 800,
            //         .intervalMax = 800,
            //         .latency = DFT_SLP_CONN_LATENCY,
            //         .timeout = DFT_SLP_CONN_TIMEOUT};

            //     int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
            // }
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
void userSlave_Change_SleepInterval(void)
{
    static uint32_t  counter = 0;
    counter ++;

    if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE) && (0 == TS800X_SLEEP_FLAG_GET()) && ((counter & 0xFFFF) == 0))
    {
        BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
        if(0 == tsBle_Get_ConnParam(_SlaveCtrl.connHandle, &conn_get_param))
        {

            if (conn_get_param.interval < 32)
            {
                BLE_CONN_PARAM_ts conn_param = {
                    .intervalMin = 32,
                    .intervalMax = 32,
                    .latency = DFT_SLP_CONN_LATENCY,
                    .timeout = DFT_SLP_CONN_TIMEOUT
                };

                int ret = tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);
            }
            else
            {
                LOG_I("sleep..z..z..");
                TS800X_SLEEP_FLAG_SET();
            }
        }
        else {
            LOG_I("conn param get err");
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
