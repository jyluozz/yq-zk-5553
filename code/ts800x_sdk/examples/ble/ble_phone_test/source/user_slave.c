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
#define DFT_SLP_CONN_MIN_INTVL  700     // 64*1.25ms = 80ms
#define DFT_SLP_CONN_MAX_INTVL  800     // 80*1.25ms = 100ms
#define DFT_SLP_CONN_LATENCY    0      // 10ms
#define DFT_SLP_CONN_TIMEOUT    500    // 10ms*500=5s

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
static uint32_t  intvl_led;
static bool  TTL_flag = false;
static bool  intvl_flag = false;
static bool  intvlchange_flag = false;

static uint32_t  pack_num;
static uint16_t mtu_len;
static uint8_t test_buf[516];
static SLAVE_ts _SlaveCtrl = {0};
#if 1
/* Advertising data info */
static uint8_t _ADTypeData_ADFlags[] = {BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR};
static uint8_t _ADTypeData_SvcUuid[] = {BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID)};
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
        .type = (BT_DATA_NAME_COMPLETE),
        .data_len = DEVICE_NAME_LEN,
        .data = (const uint8_t *)(DEVICE_NAME)
    },
};

/* Scan response data info */
static BLE_AD_ts _ScanResData[] = { };

#else
const struct bt_data _AdvData[] = {
        BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
        BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
        BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BLE_XDATA_SVC_UUID))
};

/* Set Scan Response data */
const struct bt_data _ScanResData[] = { };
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

            for (size_t i = 0; i < 516; i++)
            {
                test_buf[i] = i;
            }

            TS800X_SLEEP_FLAG_SET();
            intvl_dec = 0;
            intvl_led = 0x7FFF;
            TTL_flag = false;
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            // TODO user can set adv param, or start adv/scan
            // set adv
            tsBleSlave_Set_AdvData(_AdvData, ARRAY_SIZE(_AdvData));
            tsBleSlave_Set_AdvScanRspData(_ScanResData, ARRAY_SIZE(_ScanResData));
            // add profile
            userSimpleProfile_AddSvcItems();
            // add ble event callback function
            userSimpleProfile_RegistCBs(_USER_SLAVER_SvcRecv_FromMaster, _USER_SLAVER_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
            break;
        }
        case DEVEVT_READY: {
            uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            uint8_t mac_addr[6] = {0};
            tsBle_Get_MacAddr(addr_type, mac_addr);
            LOG_I("Ble ready(%d), get mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            // set adc interval
            tsBleSlave_Set_AdvInterval(0x60, 0x80); //60~80ms,step:0.625us
            // start adv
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
            BLE_CONN_LED_ON();
            TTL_flag = false;
            intvl_flag = false;
            intvlchange_flag = false;
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            intvl_dec = 0;
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_DISCONN_LED_OFF();
            intvl_led = 0x7fff;
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.notifyEnable = false;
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
            LOG_I("param updated: {itv[%d], latency[%d], timeout[%d]",
                    param_updated.interval, param_updated.latency, param_updated.timeout);
            break;
        }
        case GAPEVT_PHY_UPDATED: {
            BLE_GAP_PHY_UPDATED_ts phy_updated = *(BLE_GAP_PHY_UPDATED_ts *)gap_evt_info;
            LOG_I("phy update rx[%d], tx[%d]", phy_updated.rxPhy, phy_updated.txPhy);
            break;
        }
        case GAPEVT_MTU_UPDATE: {
            BLE_GAP_MTU_UPDATED_ts mtu_updated = *(BLE_GAP_MTU_UPDATED_ts *)gap_evt_info;
            LOG_I("mtu changed len[%d]", mtu_updated.mtuLen);
            break;
        }
        default:
            LOG_I("default report gatt type[%d]", gap_evt_type);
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
static uint32_t last_tx_tm = 0;
void userSlave_Update_ConnInterval(void)
{
    // wake-up by gpio
    // if (AON_CTRL->WAKEUP_RECORD != 0)
    // {
    //         TS800X_SLEEP_FLAG_CLR();
    // }
     counter ++;
    uint32_t cur_ticks = GET_CUR_TICK_US();
    BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
    tsBle_Get_ConnParam(_SlaveCtrl.connHandle,&conn_get_param);
    if((TTL_flag == true) && (intvlchange_flag == true)&& (cur_ticks - last_tx_tm > ((conn_get_param.interval * 5000) >> 2)))//&& ((counter & 0xFF) == 0))//
    {
        int ret = -1;
        intvl_led = 0xfff;
        if (_SlaveCtrl.notifyEnable) {
            ret = userSimpleProfile_Notify(_SlaveCtrl.connHandle, test_buf, mtu_len);
        }
        if(ret == 0)
        {
            pack_num--;
            LOG_I("num:%d",pack_num);
            if(pack_num == 0)
            {
                intvl_led = 0x7fff;
                TTL_flag = false;
                intvl_flag = true;
                intvlchange_flag = false;
                last_tx_tm =0;
            }

        }
        last_tx_tm = cur_ticks;

    }
    if((counter & intvl_led) == 0)
    {
        ts800x_LL_Gpio_Output_Toggle(TS_GPIO_PIN9);	// SOC working
    }
    if(intvlchange_flag == false)
    {
        if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE) && ((counter & 0x1FFF) == 0))
        {
            BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
            if(!tsBle_Get_ConnParam(_SlaveCtrl.connHandle,&conn_get_param))
            {
                if (intvl_flag == false)
                {
                    if (conn_get_param.interval > 30)
                    {
                        BLE_CONN_PARAM_ts conn_param = {
                            .intervalMin = 20-intvl_dec,
                            .intervalMax = 30-intvl_dec,
                            .latency = 0,
                            .timeout = DFT_SLP_CONN_TIMEOUT
                        };

                        tsBle_Update_ConnParam(_SlaveCtrl.connHandle, &conn_param);

                        if (intvl_dec < 10)
                        {
                            intvl_dec += 2;
                        }
                    }
                    else
                    {
                        intvl_dec = 0;
                        intvlchange_flag = true;
                    }
                }
                else
                {
                    if (conn_get_param.interval < 100)
                    {
                        BLE_CONN_PARAM_ts conn_param = {
                            .intervalMin = DFT_SLP_CONN_MIN_INTVL-intvl_dec,
                            .intervalMax = DFT_SLP_CONN_MAX_INTVL-intvl_dec,
                            .latency = 0,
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
                        intvl_dec = 0;
                        intvlchange_flag = true;
                    }

                }
            }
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
//     if (_SlaveCtrl.notifyEnable) {
//         ret = userSimpleProfile_Notify(conn_handle, data, len);
//         LOG_HEX(data, len);
//     }

    // LOG_I("notify recv data ret: %d", ret);
    // LOG_HEX(data, len);
    if(data[0] == 0x5A)
    {
        TTL_flag = true;
        mtu_len = tsBle_Get_Mtu(conn_handle)-3;
        pack_num = (102400+(mtu_len/2))/mtu_len;
        LOG_I("mtu_len: %d", mtu_len);
        LOG_I("pack_num: %d", pack_num);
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
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable)
{
    _SlaveCtrl.notifyEnable = notify_enable;
    LOG_I("master %s notify, changed[%d]", (notify_enable ? "enable" : "disable"), notify_enable);
}
/*******************************************************************************
 End of File
 ******************************************************************************/
