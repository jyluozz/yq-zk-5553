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
#include "ts_2g4.h"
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
#define DFT_SLP_CONN_MIN_INTVL      64     // 64*1.25ms = 80ms
#define DFT_SLP_CONN_MAX_INTVL      80     // 80*1.25ms = 100ms
#define DFT_SLP_CONN_LATENCY        0      // 10ms
#define DFT_SLP_CONN_TIMEOUT        500    // 10ms*500=5s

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

// #define USE_BLE_COMP_2G4_MODE


static uint8_t cnnt_flag = 1;

#ifndef USE_BLE_COMP_2G4_MODE
extern RF_2G4_PARAM_ts rf_2g4_mgr;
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
#define  TS_24G_TX
#define  TS_24G_RX

#if defined(TS_24G_TX) || defined(TS_24G_RX)
static uint8_t cur_st;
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
void tsBle_24G_Init(void)
{
    #ifdef USE_BLE_COMP_2G4_MODE
    ts2G4_Coe_Init();
    #else
    #if defined(TS_24G_TX) || defined(TS_24G_RX)
    RF_2G4_PARAM_ts tmp_rf_cfg = {
        .channel = 60,
        .phyMode = RF_2G4_RATE_2M,  //2M: RF_2G4_RATE_2M
        .preambleLen = 2, //2M/TLW: 2
        // .accessCode = { 0xD6, 0xBE, 0x89, 0x8E },
        .accessCode = { 0x11,0x22,0x33,0x44 },
        .accessLen = 4,

        .whiteEn = 0,
        .whiteInit = 37,

        .crcEn = 1,
        .crcLen = 2,
        .crcInit = 0x5D9B, //bit ok
        .crcPoly = 0x1021,

        .rxTimeout = 0x5000,
        .fifoLen   = 32,

       // .autoLen_preSize = 8,
        .autoLen_size = 6,
    // .autoLen_extSize = 0,
        .autoLen_extSize = 3,
       //  .autoLen_ext = '\x7',
    };
    uint8_t  last_prmble = 0xA9;  //0x95

    ts2G4_Coe_Init_ViaParam(&tmp_rf_cfg);
    ts2G4_Coe_Set_Last_N_Preamble(&last_prmble, 1);
     //if need, set:
    ts2G4_Coe_Set_DataFormat(1);

    #ifdef TS_24G_TX
    cur_st = 0;
    #elif defined(TS_24G_RX)
    cur_st = 3;
    #endif
    #endif
    #endif
}

//called in Interrupt context, had better not to do long time business, such as: call printf
//is_sync_it only valid for NOT USE_BLE_COMP_2G4_MODE
void _USER_2G4_RxEndCB(uint8_t is_sync_it, uint8_t sync_ok, uint8_t crc_ok)
{
  //  printf("over\n");
    //TODO:
    #ifdef TS_24G_RX
    if (sync_ok)
    {
        #ifndef USE_BLE_COMP_2G4_MODE
        //only when sync ok, SYNC OK callback
        if (is_sync_it)
        {
            //TODO:
            return;
        }
        #endif

        //DONE callback
        if (crc_ok)
        {
            cur_st = 5;
        }
        else
        {
            cur_st = 6;
        }
    }
    else
    {
        cur_st = 7;
    }
    #endif
}
//called in Interrupt context, had better not to do long time business, such as: call printf
void _USER_2G4_TxEndCB()
{
    //TODO:
    #ifdef TS_24G_TX
    cur_st = 2;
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

            TS800X_SLEEP_FLAG_SET();
            intvl_dec = 0;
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
            LOG_I("Ble ready(%d), mac addr[%02X:%02X:%02X:%02X:%02X:%02X]", result, mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);

            // set adc interval
            tsBleSlave_Set_AdvInterval(0xA0, 0xB0); //60~80ms,step:0.625us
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
            _SlaveCtrl.connHandle = conn_handle;
            TS800X_SLEEP_FLAG_CLR();
            intvl_dec = 0;
            cnnt_flag = 0;
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            LOG_I("connected param: itv[%d], itvmin[%d], itvmax[%d], latency[%d], timeout[%d]",
                    conn.interval, conn.intervalMin, conn.intervalMax, conn.latency, conn.timeout);
            break;
        }
        case GAPEVT_DISCONNECTED: {
            BLE_DISCONN_LED_OFF();
            BLE_GAP_DISCONNNECTED_ts disconn = *(BLE_GAP_DISCONNNECTED_ts *)gap_evt_info;
            LOG_I("disconnect reason: %X", disconn.reason);
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            TS800X_SLEEP_FLAG_SET();
            cnnt_flag = 1;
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
            LOG_I("param updated: {itv[%d], latency[%d], timeout[%d]",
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
uint8_t rx_ble_adv_data_buf[256];
uint8_t tx_ble_adv_data_buf[] = {
    // //BLE ADV HDR
    // 0x42, 0x10,   //ADV TYPE, RFU, TX/RX ADDR, LEN = 6(DEVICE ADDR) + PAYLOAD LEN
    // 0x20, 0x15, 0xFB, 0x92, 0xA3, 0x34,  //DEVICE ADDR

    // //PAYLOAD
     0x02, 0x01, 0x06, 0x06, 0xAA, 0x78, 0x9F, 0x04, 0x43, 0x08,

    0x00, 0x53, 0x54, 0xE0, 0xFB, 0x4D, 0x30, 0x00, 0x00, 0x4C, 0x0F, 0x3B, 0x53, 0xB2, 0x4F,
};
void userSlave_Update_ConnInterval(void)
{
    // wake-up by gpio
    // if (AON_CTRL->WAKEUP_RECORD != 0)
    // {
    //         TS800X_SLEEP_FLAG_CLR();
    // }
    counter ++;
    if((counter & 0x7FFF) == 0)
    {
        ts800x_LL_Gpio_Output_Toggle(TS_GPIO_PIN9);	// SOC working
    }
    if(0 == cnnt_flag )
    {
        if ((_SlaveCtrl.connHandle != BLE_INVALID_CONN_HANDLE) &&  ((counter & 0xFFFFF) == 0))
        {
            BLE_GAP_CONN_PARAM_UPDATED_ts conn_get_param;
            if(!tsBle_Get_ConnParam(_SlaveCtrl.connHandle,&conn_get_param))
            {
                if (conn_get_param.interval < DFT_SLP_CONN_MIN_INTVL)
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
                    TS800X_SLEEP_FLAG_SET();
                    cnnt_flag = 1;
                }
            }
        }
    }
    #if defined(TS_24G_TX) || defined(TS_24G_RX)
    if (cur_st == 2)
    {
        // printf("2g4 data tx end!\n");
        #ifdef TS_24G_RX
        cur_st = 3;
        #else
        cur_st = 0;
        #endif
    }
    else if (cur_st >= 5)
    {
        if (cur_st < 7)
        {
           // LOG_I("2g4 data rx end: st = %d", cur_st);
            if(rf_2g4_mgr.fifoLen != 0x00)
            {
                if(cur_st == 5)
                {
                    LOG_I("2g4 rx ok!");
                    LOG_I("len:%X ",rf_2g4_mgr.fifoLen);
                    LOG_HEX(rx_ble_adv_data_buf,rf_2g4_mgr.fifoLen);
                }
            }

        }
        #ifdef TS_24G_TX
        cur_st = 0;
        #else
        cur_st = 3;
        #endif
    }

    if ((_SlaveCtrl.connHandle == BLE_INVALID_CONN_HANDLE) || cnnt_flag)
    {
        if ( /*(counter & 0x3FF) == 0 && */ ts2G4_Coe_IsIdle())
        {
            if (cur_st == 0)
            {
                #ifdef USE_BLE_COMP_2G4_MODE
                if (0 == ts2G4_Coe_TxData(38, tx_ble_adv_data_buf, sizeof(tx_ble_adv_data_buf), _USER_2G4_TxEndCB))
                #else
                if (rf_2g4_mgr.autoLen_size)
                {
                    if (rf_2g4_mgr.autoLen_preSize)
                    {
                        rf_2g4_mgr.autoLen_headerSign = 0;
                    }

                    if (rf_2g4_mgr.autoLen_extSize)
                    {
                        rf_2g4_mgr.autoLen_ext = 0;
                    }
                }
                uint8_t tmp_access_code[] = {0x88,0x44,0xCC,0x22};
                memcpy(rf_2g4_mgr.accessCode, tmp_access_code, 4);

                if (0 == ts2G4_Coe_TxData_Ext((20 << 11) | 53, 32, tx_ble_adv_data_buf, sizeof(tx_ble_adv_data_buf), _USER_2G4_TxEndCB))
                #endif
                {
                    cur_st = 1;

                    // LOG_I("start tx 2g4 ok!\n");
                }
                else
                {
                    LOG_I("start tx 2g4 failed!\n");
                }
            }
            else if (cur_st == 3)
            {
                //wait sync ok time-out: 50ms
                #ifdef USE_BLE_COMP_2G4_MODE
                if (0 == ts2G4_Coe_RxData(38, 50, rx_ble_adv_data_buf, _USER_2G4_RxEndCB))
                #else
                //if autoLen_preSize != 0, the first byte data before len will be rx to rf_2g4_mgr.autoLen_headerSign
                //if autoLen_size != 0, the len will be rx to rf_2g4_mgr.fifoLen
                //if autoLen_extSize != 0, the byte data after len will be rx to rf_2g4_mgr.autoLen_ext
                uint8_t tmp_access_code[] = {0x11,0x22,0x33,0x44};
                memcpy(rf_2g4_mgr.accessCode, tmp_access_code, 4);
                if (0 == ts2G4_Coe_RxData_Ext((20 << 11) | 53, 32, 20, rx_ble_adv_data_buf, sizeof(rx_ble_adv_data_buf), _USER_2G4_RxEndCB))
                #endif
                {
                    cur_st = 4;

                   //  printf("start rx 2g4 ok!\n");
                }
                else
                {
                    LOG_I("start rx 2g4 failed!");
                }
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
