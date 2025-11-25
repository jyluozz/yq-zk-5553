/******************************************************************************
 * @file:   ts_ble_master.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts_ble_master head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef TS_BLE_MASTER_H
#define	TS_BLE_MASTER_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "cfg_def_ble.h"
#include "ts_ble_def.h"

//#include "ts800x_config.h"
#if (BLE_CFG_ROLE_MASTER & BLE_CFG_ROLE_TYPE)
#ifdef TS_BLE_HOST_V0
#include "host/gatt.h"
#include "host/att.h"
#endif

#ifdef TS_BLE_V0_2_0
#include "scan.h"
#include "initial_scan.h"
#endif

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
typedef simple_buf_base_t               SIMPLE_NETWORK_BUF_ts;
typedef struct bt_uuid                  BLE_UUID_ts;
typedef struct bt_gatt_exchange_params  BLE_GATT_MTU_PARAMS_ts;

/**
  * @brief scan param structure.
  */
typedef struct __PACKED //__PACKED
{
    uint8_t type;
    uint16_t interval;
    uint16_t window;
    uint8_t filterPolicy;
    uint8_t ownAddrType;
    BLE_ADDR_ts peerAddr;
} BLE_SCAN_PARAM_ts;

/**
  * @brief scan connect param structure.
  */
typedef struct __PACKED //__PACKED
{
    uint16_t intervalMin;
    uint16_t intervalMax;
    uint16_t latency;
    uint16_t timeout;
    uint16_t ceLenMin;
    uint16_t ceLenMax;
} BLE_SCAN_CONN_PARAM_ts;

/**
 * @typedef SCAN_INFO_CB_t
 * @brief Callback type for reporting LE scan results.
 *
 * A function of this type is given to the bt_le_scan_start() function
 * and will be called for any discovered LE device.
 *
 * @param rep_addr - advertiser LE address and type.
 * @param rssi - strength of advertiser signal.
 * @param adv_type - type of advertising response from advertiser. uses the BT_GAP_ADV_TYPE_* values.
 * @param buf - buffer containing advertiser data.
 */
typedef void (*SCAN_INFO_CB_t)(const BLE_ADDR_ts *rep_addr, int8_t rssi, uint8_t adv_type, SIMPLE_NETWORK_BUF_ts *buf);
/**
 * @brief Ble master gatt service discover event callback function definitions.
 * @param conn_handle - the handle is the target slave that is connected.
 * @param uuid_attr_handle - target discover uuid attr handle.
 * @param uuid - return target discover uuid.
 * @param disc_done - true: means service is discover complete, not find target uuid; false: means unfinished, found target uuid, can discover next uuid.
 */
typedef void (*GATT_SVC_DISC_CB_t)(uint32_t conn_handle, uint16_t uuid_attr_handle, const BLE_UUID_ts *uuid, bool disc_done);
/**
 * @brief Ble master gatt service characteristic read response callback function definitions.
 * @param conn_handle - the handle is the target slave that is connected.
 * @param data - point to response read data from slave.
 * @param length - value to response read data len.
 */
typedef void (*GATT_SVC_CHAR_READ_CB_t)(uint32_t conn_handle, const void *data, uint16_t length);
/**
 * @brief Ble master gatt service characteristic write response callback function definitions.
 * @param conn_handle - the handle is the target slave that is connected.
 * @param data - point to response write data from slave.
 * @param length - value to response write data len.
 */
typedef void (*GATT_SVC_CHAR_WRITE_CB_t)(uint32_t conn_handle, const void *data, uint16_t length);
/**
 * @brief Ble master gatt service notify subscribe event callback function definitions.
 * @param conn_handle - the handle is the target slave that is connected.
 * @param data - point to receive notify data from slave.
 * @param length - value to receive notify data len.
 */
typedef void (*GATT_SVC_NTF_CB_t)(uint32_t conn_handle, const void *data, uint16_t length);
/******************************************************************************
 Provide External Const Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Variable Definition
 ******************************************************************************/
/**
 * @brief
 */

/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
/**
 * @brief   Ble mater set scan type
 * @param   scan_type - scan type
 */
void tsBleMaster_Set_ScanType(uint8_t scan_type);
/**
 * @brief   Ble mater set scan Addr
 * @param   own_addr_type - scan addr type
 * @param   peer_addr_info - scan addr info
 */
void tsBleMaster_Set_ScanAddr(uint8_t own_addr_type, BLE_ADDR_ts *peer_addr_info);
/**
 * @brief   Ble mater set scan filter policy
 * @param   filter_policy - scan filter policy
 */
void tsBleMaster_Set_ScanFilterPolicy(uint8_t filter_policy);
/**
 * @brief   Ble mater set scan interval and window
 * @param   scan_interval - value to scan interval duration
 * @param   scan_window - valve to scan windows duration
 */
void tsBleMaster_Set_ScanIntervalWindow(uint16_t scan_interval, uint16_t scan_window);
/**
 * @brief   Ble mater set scan param
 * @param   scan_param - value to set full scan param
 */
void tsBleMaster_Update_ScanParam(BLE_SCAN_PARAM_ts *scan_param);
/**
 * @brief   Ble mater set connected interval after scan
 * @param   intvl_min - value to set min conection interval after scan done and succ connect to slave
 * @param   intvl_max - value to set max conection interval after scan done and succ connect to slave
 */
void tsBleMaster_Set_ScanConnInterval(uint16_t intvl_min, uint16_t intvl_max);
/**
 * @brief   Ble mater set connected latency after scan
 * @param   latency - value to set latency after scan done and succ connect to slave
 */
void tsBleMaster_Set_ScanConnLatency(uint16_t latency);
/**
 * @brief   Ble mater set connected supervision timeout after scan
 * @param   timeout - value to set timeout after scan done and succ connect to slave
 */
void tsBleMaster_Set_ScanConnTimeout(uint16_t timeout);
/**
 * @brief   Ble mater set connected ce len after scan
 * @param   ce_len_min -
 * @param   ce_len_max -
 */
void tsBleMaster_Set_ScanConnCELen(uint16_t ce_len_min, uint16_t ce_len_max);
/**
 * @brief   Ble mater set connected param after scan
 * @param   scan_conn_param - value to set full connect param after scan done and succ connect to slave
 */
void tsBleMaster_Update_ScanConnParam(BLE_SCAN_CONN_PARAM_ts *scan_conn_param);
/**
 * @brief   Ble mater set enable hopping channel map
 * @param   enable_hop_ch - hopping map, must be 5 bytes. Each bit of the 5 bytes means a channel of the 40 channel
 * @note    param[0]: ch7~0; param[1]: ch15~8; param[2]: ch23~16; param[3]: ch31~24; param[4]: ch39~32, but ch39~37 is invalid
 */
void tsBleMaster_Set_HoppingChannel(uint8_t *enable_hop_ch);
/**
 * @brief   Ble mater set scan enable
 * @param   scan_enable - true:enable scan; false:disable scan
 */
void tsBleMaster_Set_ScanEnable(bool scan_enable);
/**
 * @brief   Ble master clear scan mark
 */
void tsBleMaster_ScanMarkClr(void);
/**
 * @brief   Ble mater update scan info report callback
 * @param   scan_report_cb - the callback function to scan info report, NULL means disable callback
 * @note    this callback is valid when use the function of tsBleMaster_Set_ScanEnable
 */
void tsBleMaster_ScanInfoReport_UpdateCB(SCAN_INFO_CB_t scan_report_cb);
/**
 * @brief   Ble mater set scan enable, and then connect to target slave
 * @note    not report the scan info to callback function of SCAN_INFO_CB_t
 */
void tsBleMaster_Set_Scan2Conn(void);
/**
 * @brief   Ble mater read characteristic from slave via uuid
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   uuid - point to target slave read uuid.
 * @param   read_res_cb - function to receive read response data from slave.
 */
int tsBleMaster_SvcChar_Read_ViaUuid(uint32_t conn_handle, BLE_UUID_ts *uuid, GATT_SVC_CHAR_READ_CB_t read_res_cb);
/**
 * @brief   Ble mater read characteristic from slave via handle
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   attr_handle - value to target slave read arrt handle.
 * @param   read_res_cb - function to receive read response data from slave.
 */
int tsBleMaster_SvcChar_Read_ViaAttrHandle(uint32_t conn_handle, uint16_t attr_handle, GATT_SVC_CHAR_READ_CB_t read_res_cb);
/**
 * @brief   Ble mater write characteristic to slave via attribute handle
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   attr_handle - value to target slave write arrt handle.
 * @param   data - point to write data to slave.
 * @param   len - value to write data len.
 * @param   write_rsp_cb - function to receive write response data.
 */
int tsBleMaster_SvcChar_Write_ViaAttrHandle(uint32_t conn_handle, uint16_t attr_handle, void *data, uint16_t len, GATT_SVC_CHAR_WRITE_CB_t write_rsp_cb);
/**
 * @brief   Ble mater write characteristic to slave via attribute handle
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   attr_handle - value to target slave write arrt handle.
 * @param   data - point to write data to slave.
 * @param   len - value to write data len.
 * @param   sign - 1: means the data is sign data, 0: means the data is not sign data.
 */
int tsBleMaster_SvcChar_WriteNotRes_ViaAttrHandle(uint32_t conn_handle, uint16_t attr_handle, void *data, uint16_t len, uint8_t sign);
/**
 * @brief   Ble mater discover the service info of target slave
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   attr_handle_start - value to discover this uuid from the start attr handle.
 * @param   uuid - point to target discover uuid.
 * @param   disc_type - @ref GATT Discover types.
 * @param   svc_disc_cb - function to callback when the target uuid discovery done every time.
 */
int tsBleMaster_SvcInfo_Discover(uint32_t conn_handle, uint16_t attr_handle_start, BLE_UUID_ts *uuid, uint8_t disc_type, GATT_SVC_DISC_CB_t svc_disc_cb);
/**
 * @brief   Ble mater subscribe the service notify info from target slave
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   ntf_val_handle - value to target slave notify data to master via the handle.
 * @param   ccc_handle - value to target slave cline characteristic configuration handle, will be enable master recive notify data from slave.
 * @param   ntf_val_type - @ref BT_GATT_CCC_NOTIFY or BT_GATT_CCC_INDICATE.
 * @param   svc_ntf_sub_cb - function to receive notify data from slave.
 */
int tsBleMaster_SvcNotify_Subscribe(uint32_t conn_handle, uint16_t ntf_val_handle, uint16_t ccc_handle, uint16_t ntf_val_type, GATT_SVC_NTF_CB_t svc_ntf_sub_cb);
/**
 * @brief   Ble mater unsubscribe the service notify info from target slave
 * @param   conn_handle - the handle is the target slave that is connected.
 * @param   ntf_val_handle - value to target slave notify data to master via the handle.
 * @param   ccc_handle - value to target slave cline characteristic configuration handle, will be enable master recive notify data from slave.
 * @param   ntf_val_type - @ref BT_GATT_CCC_NOTIFY or BT_GATT_CCC_INDICATE.
 */
int tsBleMaster_SvcNotify_UnSubscribe(uint32_t conn_handle, uint16_t ntf_val_handle, uint16_t ccc_handle, uint16_t ntf_val_type);

#endif


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* TS_BLE_MASTER_H */
