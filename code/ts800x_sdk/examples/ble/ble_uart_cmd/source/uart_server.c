/******************************************************************************
 * File: uart_server.c
 * Author: Techstorm Semi Application Team
 * Overview: uart_server source file
 *
 * Date: Created on 2021-11-11, 16:00
 ******************************************************************************/

/******************************************************************************
 Include
 ******************************************************************************/
#include "uart_server.h"
#include "cfg_def_ble.h"
#include "user_simple_profile.h"
#include "roles/ts_ble_slave.h"
#include "roles/ts_ble_master.h"
#include "ts_ble_def.h"
#include "log.h"
#include "ts800x_sleep.h"
#include "ts800x_hal_uart.h"
#include "ts800x_ll_gpio.h"
#include "TaskComm.h"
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

#define MASTER_CONN_MIN_INTVL      80     // 1s = 800 * 1.25ms
#define MASTER_CONN_MAX_INTVL      80     // 1s = 800 * 1.25ms
#define MASTER_CONN_LATENCY        0      // 1
#define MASTER_CONN_TIMEOUT        500    // 600 * 10ms

#define ADV_INTVL_VAL       160   // num of 0.625ms
#define SCAN_WIN_VAL        60    // num of 0.625ms
#define SCAN_INTVL_VAL      1600    // num of 0.625ms

#define DEVICE_NAME         BLE_DEVICE_NAME
#define DEVICE_NAME_LEN     (sizeof(DEVICE_NAME) - 1)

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
    SLAVE_WORK_STS_te WorkSts;
} SLAVE_ts;

typedef struct
{
    uint32_t connHandle;
    bool notifyEnable;
    bool readyToConn;
    MAASTER_WORK_STS_te WorkSts;
    BLE_ADDR_ts connSlaveAddr;
    SLAVE_XDATA_SVC_ATTR_HANDLE_te   svcAttrIdx;
    SLAVE_XDATA_SVC_ATTR_HANDLE_ts   svcAttrHandle;
} MASTER_ts;

uint8_t uart_byte_rcv;
extern ST_COMM 	g_ComSta;					//the status of uart com
extern uint16_t	g_ComTmr;					//Timeout timer for uart
extern uint8_t g_ucaSlaveConnAddr[6];
/******************************************************************************
 Local Const Definition
 ******************************************************************************/

/******************************************************************************
 Local Variable Definition
 ******************************************************************************/

static uint8_t  Is_adv_enble;
static uint8_t  cur_wk_st = 0;
static uint16_t sub_val_hdl = 0;
static bool connect_flag = false;
static SLAVE_ts _SlaveCtrl = {0};
static MASTER_ts _MasterCtrl ={0};

TS_HAL_UART_HANDLE_ts UART_Config;
/******************************************************************************
 Local Function Declaration
 ******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len);
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable);

static void _USER_MASTER_SvcDiscCB(uint32_t conn_handle, uint16_t uuid_attr_handle, const BLE_UUID_ts *uuid, bool disc_done);
static void _USER_MASTER_SvcSubNotifyCB(uint32_t conn_handle, const void *data, uint16_t length);
static void _USER_MASTER_SvcReadResponseCB(uint32_t conn_handle, const void *data, uint16_t length);
static void _USER_MASTER_SvcWriteResponseCB(uint32_t conn_handle, const void *data, uint16_t length);

static void _USER_MASTER_ReportScanInfo(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf);
static void _USER_MASTER_Connect(BLE_ADDR_ts *slave_addr_info);
/******************************************************************************
 Local Function Definition
 ******************************************************************************/
/*******************************************************************************
function:	void uart0_init(void)
param:      coid
explain:    uart0 init function
*******************************************************************************/
void uartServer_UartInit(void)
{
    UART_Config.Instance = UART0;
    UART_Config.Init.BaudRate = 115200;
    UART_Config.Init.WordLength = UART_BYTESIZE8;
    UART_Config.Init.StopBits = UART_STOPBITS1;
    UART_Config.Init.Parity = UART_NOPARITY;
    ts800x_HAL_Uart_Init(&UART_Config);

    ts800x_LL_Gpio_Init(TS_GPIO_PIN20, TS_GPIO_MODE_INPUT_PULLUP, TS_GPIO_DRIVE_STRENTH1);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN20, TS_GPIO20_UART0_RX);
    ts800x_LL_Gpio_Set_Func(TS_GPIO_PIN21, TS_GPIO21_UART0_TX);

    /* Enable interrupt */
    NVIC_EnableIRQ(UART0_IRQn);

    gs_UartServer_Rx.Sta = false;
    gs_UartServer_Tx.Sta = false;
    gs_Server_Ble_Rd.Sta = false;
    ts800x_HAL_Uart_IT_Receive(&UART_Config, &uart_byte_rcv, 1);
    LOG_I("uart0 init ok. 19200,none,1.");
}

/*******************************************************************************
function:	void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
param:      *huart  uart handle
explain:    UART Rx complete callback function
*******************************************************************************/
void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    // static uint8_t brank;
    uint8_t byte = uart_byte_rcv;
    ts800x_HAL_Uart_IT_Receive(&UART_Config, &uart_byte_rcv, 1);
    switch (g_ComSta)
    {
        case ST_RxWait:
            if(byte == 0x55)//the byte is StrCode
            {
                g_ComSta = ST_Rxing;
                g_ComTmr = 0;
                gs_UartServer_Rx.Addr = 0;	 //the buf offset addr fill zero
                gs_UartServer_Rx.Len = 0;	 //the buf len fill zero
                gs_UartServer_Rx.Sta = false;//uart Rx sta fill false
                gs_UartServer_Rx.Buff[gs_UartServer_Rx.Addr++] = byte;
            }
        break;
        case ST_Rxing:
            g_ComTmr = 0;
            gs_UartServer_Rx.Buff[gs_UartServer_Rx.Addr++]= byte;
            if (gs_UartServer_Rx.Addr == 3)		
            {
                gs_UartServer_Rx.Len = gs_UartServer_Rx.Buff[LEN];
                LOG_I("uart command len :%d",gs_UartServer_Rx.Len);
                if(gs_UartServer_Rx.Len > (200))
                {
                    g_ComSta = ST_RxWait;//Com Sta return ST_Reset
                }
            }
            if((gs_UartServer_Rx.Addr >LEN) && (gs_UartServer_Rx.Addr >= (gs_UartServer_Rx.Len+5)))
            {
                g_ComSta = ST_RxOver;
                LOG_I("uart command rx over!");	
                g_ComTmr = 0;         // clear the timeout timer
                g_ComSta = ST_RxWait; // return to wait state
                gs_UartServer_Rx.Sta = true;	
            }
        break;
        default:
        break;
	}
}
/*******************************************************************************
function:	void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
param:      *huart  uart handle
explain:    UART Tx complete callback function
*******************************************************************************/
void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
    gs_UartServer_Tx.Sta = false; 
}

/*******************************************************************************
function:	void uartServer_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
param:  dev_evt_type  device event type
        result  result
explain:    ble user slave device event process function
*******************************************************************************/
void uartServer_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result)
{
    switch (dev_evt_type) 
    {
        case DEVEVT_FAIL: {
            LOG_I("Ble init NG (err %d)\n", result);
        }
        break;
        case DEVEVT_INIT: {
            LOG_I("Ble init!");
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            //uint8_t addr_type = GAPADV_ADDR_PUBLIC;
            //tsBleSlave_Set_AdvData((BLE_AD_ts *)_AdvData,  ARRAY_SIZE(_AdvData));
            //tsBleSlave_Set_AdvScanRspData(_ScanResData, 0);
            userSimpleProfile_AddSvcItems();
            userSimpleProfile_RegistCBs(_USER_SLAVE_SvcRecv_FromMaster, _USER_SLAVE_SvcSend_ToMaster, _USER_SLAVE_SvcNotifyChanged);
        break;
        }
        case DEVEVT_READY: {
            LOG_I("Ble ready(%d)", result);
            tsBleMaster_ScanInfoReport_UpdateCB(_USER_MASTER_ReportScanInfo);
            tsBleMaster_Set_ScanIntervalWindow(SCAN_INTVL_VAL, SCAN_WIN_VAL);
            TS800X_SLEEP_FLAG_CLR();
            _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
            _SlaveCtrl.notifyEnable = false;
            // tsBleSlave_Set_AdvEnable(true);
        }
        break;
        case DEVEVT_ADV: {
            _SlaveCtrl.WorkSts = result ? SLAVE_ADVING : SLAVE_ADV_STOP;
            LOG_I("Ble adv turn %s!!", (result ? "on" : "off"));
        }
        break;
        case DEVEVT_SCAN: {
            LOG_I("Ble scan turn %s!!", (result ? "on" : "off"));
            if (result == 0) {
                _MasterCtrl.WorkSts = MASTER_SACN_STOP;
            }
            else if (result) {
                _MasterCtrl.WorkSts = MASTER_SACNING;
            }
            break;
        }
        default:
            break;
    }
}

/*******************************************************************************
function:	void uartServer_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, 
                        BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
param:   gap_evt_type  gap event type
            gap_evt_info  gap event info
            conn_handle  connection handle
explain:    ble user slave gap event process function
*******************************************************************************/
void uartServer_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle)
{
    switch (gap_evt_type) {
        case GAPEVT_CONNECTED: {
            BLE_GAP_CONNNECTED_ts conn = *(BLE_GAP_CONNNECTED_ts *)gap_evt_info;
            if(MASTER_SACNING == _MasterCtrl.WorkSts)
            {
                LOG_I("master connect!");
                _MasterCtrl.connHandle = conn_handle;
                _MasterCtrl.WorkSts = MASTER_CONNECTED;
                _MasterCtrl.svcAttrIdx = SLAVE_SVC_UUID_ATTR;
                int ret = tsBleMaster_SvcInfo_Discover(conn_handle, BT_ATT_FIRST_ATTRIBUTE_HANDLE, (BLE_UUID_ts *)SLAVE_SVC_UUID, BT_GATT_DISCOVER_PRIMARY, _USER_MASTER_SvcDiscCB);
                LOG_I("svc disc ret: %d", ret);  
                taskComm_BleStsUpdate(); 
			}							
            else 
            {
                uint8_t type;
                LOG_I("connect!");
                _SlaveCtrl.WorkSts = SLAVE_CONNECTED;
                _SlaveCtrl.connHandle = conn_handle;
                tsBle_Get_ConnMasterAddr(_SlaveCtrl.connHandle,&type, g_ucaSlaveConnAddr);
                taskComm_ReverseData(g_ucaSlaveConnAddr, 6);
                TS800X_SLEEP_FLAG_CLR();
                taskComm_BleStsUpdate();
            }
            break;
        }
        case GAPEVT_DISCONNECTED: {
            LOG_I("disconnect!");
            if(_MasterCtrl.connHandle == conn_handle)
            {
                _MasterCtrl.WorkSts = MASTER_DISCONNECTED;
                _MasterCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
                taskComm_BleStsUpdate();
            }
            else if(_SlaveCtrl.connHandle == conn_handle)
            {
                _SlaveCtrl.WorkSts = SLAVE_DISCONNECTED;
                _SlaveCtrl.connHandle = BLE_INVALID_CONN_HANDLE;
                _SlaveCtrl.notifyEnable = false;
                // tsBleSlave_Set_AdvEnable(true);
                taskComm_BleStsUpdate();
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
/*Slave function==========================================================================================================================
=========================================================================================================================================*/
/*******************************************************************************
function:	static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle,
                                             const uint8_t **data, uint16_t *len)
param:   conn_handle  connection handle
            **data  data
            *len  data length
explain:    user slave service send data to master
*******************************************************************************/
static void _USER_SLAVE_SvcSend_ToMaster(uint32_t conn_handle, const uint8_t **data, uint16_t *len)
{
    *data = (uint8_t *)DEVICE_NAME;
    *len = DEVICE_NAME_LEN;
}
/*******************************************************************************
function:	static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, 
                                                const uint8_t *data, uint16_t len)
param:   conn_handle  connection handle
            **data  data
            *len  data length
explain:    user slave service receive data from master
*******************************************************************************/
static void _USER_SLAVE_SvcRecv_FromMaster(uint32_t conn_handle, const uint8_t *data, uint16_t len)
{
    LOG_I("ble recv data len: %d", len);
	TS800X_SLEEP_FLAG_CLR();
    taskComm_DataToUart(CMD_APP_WRITE_RSP,data, len);
}
/*******************************************************************************
function:	static void _USER_SLAVE_SvcNotifyChanged(bool notify_enable)
param:   notify_enable  notify enable
explain:    user slave service notify changed
*******************************************************************************/
static void _USER_SLAVE_SvcNotifyChanged(/*uint32_t conn_handle,*/ bool notify_enable)
{
    _SlaveCtrl.notifyEnable = notify_enable;
    LOG_I("master %s notify, changed[%d]", (notify_enable ? "enable" : "disable"), notify_enable);
}
/*******************************************************************************
function:	SLAVE_WORK_STS_te uartServer_SlaveGetSts(void)
param:      void
explain:    get slave work status
*******************************************************************************/
SLAVE_WORK_STS_te uartServer_SlaveGetSts(void)
{
    return _SlaveCtrl.WorkSts;
}
/*******************************************************************************
function:	uint32_t uartServer_SlaveGetConnectHandle(void)
param:      void 
explain:    get slave connect handle
*******************************************************************************/
uint32_t uartServer_SlaveGetConnectHandle(void)
{
    return _SlaveCtrl.connHandle;
}
/*******************************************************************************
function:	void uart0_init(void)
param:      void
explain:    uart0 init function
*******************************************************************************/
bool uartServer_SlaveIsNotifyEnable(void)
{
    return _SlaveCtrl.notifyEnable;
}
/*******************************************************************************
function:	void uart0_init(void)
param:      void
explain:    uart0 init function
*******************************************************************************/
void uartServer_SlaveSendNotify(uint8_t *buf,uint8_t len)
{
    if (_SlaveCtrl.notifyEnable)
    {
        userSimpleProfile_Notify(_SlaveCtrl.connHandle, buf, len);
    }
}

/*Master function==========================================================================================================================
=========================================================================================================================================*/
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
        LOG_HEX(&buf->data[0], buf->len);
    uint8_t data[50]={0};
    memcpy(data,(uint8_t *)rep_addr,7);
    *(data+7)=rssi;
    memcpy(data+8,(uint8_t *)&buf->data[0],buf->len);
    taskComm_DataToUart(CMD_MASTER_SCAN_ENABLE_CTRL,data, 7+1+buf->len);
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
    taskComm_DataToUart(CMD_MASTER_NOTIFY_RSP,data, length);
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
    taskComm_DataToUart(CMD_MASTER_READ_RSP,data, length);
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
/*******************************************************************************
function:	static void _USER_MASTER_Connect(BLE_ADDR_ts *slave_addr_info)
param:      slave_addr_info:specified device address info
explain:    master is directed to connect to the specified mac device
*******************************************************************************/
static void _USER_MASTER_Connect(BLE_ADDR_ts *slave_addr_info)
{
    LOG_I("try to scan target slave, then connect...");
    tsBleMaster_Set_ScanAddr(slave_addr_info->type, slave_addr_info);
    tsBleMaster_Set_ScanConnInterval(MASTER_CONN_MIN_INTVL, MASTER_CONN_MAX_INTVL);
    tsBleMaster_Set_ScanConnTimeout(MASTER_CONN_TIMEOUT);
    tsBleMaster_Set_Scan2Conn();
}
/*******************************************************************************
function:	MAASTER_WORK_STS_te uartServer_MasterGetSts(void)
param:      void
explain:    get master work status
*******************************************************************************/
MAASTER_WORK_STS_te uartServer_MasterGetSts(void)
{
    return _MasterCtrl.WorkSts;
}
/*******************************************************************************
function:	uint32_t uartServer_MasterGetConnectHandle(void)
param:      void 
explain:    get master connect handle
*******************************************************************************/
uint32_t uartServer_MasterGetConnectHandle(void)
{
    return _MasterCtrl.connHandle;
}
/*******************************************************************************
function:	void uartServer_MasterSetScanParams(uint16_t scan_interval, uint16_t scan_window)
param:      void 
explain:    set master scan parameters
*******************************************************************************/
void uartServer_MasterSetScanParams(uint16_t scan_interval, uint16_t scan_window)
{
    tsBleMaster_Set_ScanIntervalWindow(scan_interval, scan_window);
}
/*******************************************************************************
function:	void uartServer_MasterScanEnableCtrl(uint8_t ctrl)
param:      void 
explain:    master scan enable control
*******************************************************************************/
void uartServer_MasterScanEnableCtrl(uint8_t ctrl)
{
    tsBleMaster_Set_ScanEnable(ctrl);
}
/*******************************************************************************
function:	void uartServer_MasterSetConnParams(uint16_t intvl_min, uint16_t intvl_max, uint16_t latency, uint16_t timeout)
param:      void 
explain:    set master connect parameters
*******************************************************************************/
void uartServer_MasterSetConnParams(uint16_t intvl_min, uint16_t intvl_max, uint16_t latency, uint16_t timeout)
{
    tsBleMaster_Set_ScanConnInterval(intvl_min, intvl_max);
    tsBleMaster_Set_ScanConnLatency(latency);
    tsBleMaster_Set_ScanConnTimeout(timeout);
}

/******************************************************************************
 * Function:void uartServer_MasterSvcRead(void)
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:read slave data
 * Note:
 ******************************************************************************/
void uartServer_MasterSvcRead(void)
{
    if(_MasterCtrl.connHandle != BLE_INVALID_CONN_HANDLE)
    {
        uint8_t ret = tsBleMaster_SvcChar_Read_ViaAttrHandle(_MasterCtrl.connHandle,_MasterCtrl.svcAttrHandle.rdHandle,_USER_MASTER_SvcReadResponseCB);
        LOG_I("master read ret: %d", ret);
    }
}

/******************************************************************************
 * Function:void uartServer_MasterSvcWriteNotRes(void)
 * PreCondition:
 * Input:
 * Output:
 * Return:
 * Side Effects:
 * Overview:write "master write test" to slave
 * Note:
 ******************************************************************************/
void uartServer_MasterSvcWriteNotRes(uint8_t *data, uint16_t len)
{
    if(_MasterCtrl.connHandle != BLE_INVALID_CONN_HANDLE)
    {
        // write without response
        uint8_t ret = tsBleMaster_SvcChar_WriteNotRes_ViaAttrHandle(_MasterCtrl.connHandle,_MasterCtrl.svcAttrHandle.wtHandle,(void *)data,len,0);
        LOG_I("master write ret: %d", ret);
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
void uartServer_MasterConnect(BLE_ADDR_ts *slave_addr_info)
{
    LOG_I("finded slave,connect...");
    _MasterCtrl.WorkSts = MASTER_SACNING;
    _USER_MASTER_Connect(slave_addr_info);
}

/*******************************************************************************
 End of File
 ******************************************************************************/
