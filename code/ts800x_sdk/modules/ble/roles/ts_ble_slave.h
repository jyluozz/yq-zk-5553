/******************************************************************************
 * @file:   ts_ble_slave.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts_ble_slave head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef TS_BLE_SLAVE_H
#define	TS_BLE_SLAVE_H

/******************************************************************************
 Include
 ******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "ts_ble_def.h"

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
typedef struct bt_gatt_notify_params BLE_NOTIFY_PARAMS;
typedef struct bt_gatt_notify_params BLE_NOTIFY_PARAMS_ts;
/**
 * @brief Bluetooth adv channel map definitions.
 */
typedef enum
{
    GAPADV_MAP_CH37 = 0x01,
    GAPADV_MAP_CH38 = 0x02,
    GAPADV_MAP_CH39 = 0x04,
    GAPADV_MAP_ALL  = 0x07
} BLE_GAP_ADV_CHNANEL_te;

/**
 * @brief Bluetooth adv type definitions.
 */
typedef enum
{
    GAPADV_TYPE_IND = 0x00,     /* Scannable and connectable advertising. */
    GAPADV_TYPE_DIRECT_IND,     /* Directed connectable advertising. */
    GAPADV_TYPE_SCAN_IND,       /* Non-connectable and scannable advertising. */
    GAPADV_TYPE_NONCONN_IND,    /* Non-connectable and non-scannable advertising. */
    GAPADV_TYPE_SCAN_RSP,       /* Additional advertising data requested by an active scanner. */
    GAPADV_TYPE_EXT             /* Extended advertising, see advertising properties. */
} BLE_GAP_ADV_TYPE_te;

/**
 * @brief Bluetooth Own address type definitions.
 */
typedef enum
{
    GAPADV_ADDR_PUBLIC = 0x00,
    GAPADV_ADDR_RANDOM,
    GAPADV_ADDR_PUBLIC_ID,
    GAPADV_ADDR_RANDOM_ID,
    GAPADV_ADDR_UNRESOLVED = 0xFE,   /* Resolvable Private Address (Controller unable to resolve) */
    GAPADV_ADDR_ANONYMOUS = 0xFF     /* No address provided (anonymous advertisement) */
} BLE_GAP_ADV_OWN_ADDR_te;

/**
 * @brief Bluetooth adv filter policy definitions.
 */
typedef enum
{
    GAPADV_FP_NO = 0x00,
    GAPADV_FP_SCAN_REQ,
    GAPADV_FP_CONN_IN,
    GAPADV_FP_BOTH
} BLE_GAP_ADV_FP_te;

// typedef enum
// {

// } BLE_GAP_ADV_DIR_ADDR_te;

/**
  * @brief adveristing and scan response data common structure.
  */
 typedef struct
 {
    uint8_t type;
    uint8_t data_len;
    const uint8_t *data;
 } BLE_AD_ts;

typedef struct
{
    uint8_t type; // TODO BLE_GAP_ADV_DIR_ADDR_te
    uint8_t addr[BLE_MAC_ADDR_SIZE];
} BLE_GAP_ADV_DIR_ADDR_INFO_ts;

/**
  * @brief adv param structure.
  */
typedef struct __PACKED
{
    uint16_t intervalMin;                      /* Minimum advertising interval when device is discoverable (units of 625us, 160=100ms) */
    uint16_t intervalMax;                      /* Maximum advertising interval when device is discoverable (units of 625us, 160=100ms) */
    BLE_GAP_ADV_TYPE_te type;
    BLE_GAP_ADV_OWN_ADDR_te ownAddrType;
    BLE_ADDR_ts directAddr;
    BLE_GAP_ADV_CHNANEL_te channelMap;
    BLE_GAP_ADV_FP_te filterPolicy;
} BLE_ADV_PARAM_ts;

typedef void (*GATT_READ_REQ_CB_t)(uint32_t conn_handle, const uint8_t **data, uint16_t *len);
typedef void (*GATT_WRITTEN_RES_CB_t)(uint32_t conn_handle, const uint8_t *data, uint16_t len);
typedef void (*GATT_NOTIFY_CHANGED_CB_t)(/*uint32_t conn_handle,*/ bool notify_enable);
typedef void (*GATT_NOTIFY_CB_t)(uint32_t conn_handle, const uint8_t *data, uint16_t len);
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
 * @brief   Ble slave set adv interval, what is the advertising interval when device is discoverable.
 * @note    The interval units of 625us, 160 = 100ms(160 * 625us).
 *          This setting will take effect on the next adv action.
 * @param   adv_intvl_min - min adv interval to write, the actual interval time is min * units
 * @param   adv_intvl_max - max adv interval to write, the actual interval time is min * units
 */
void tsBleSlave_Set_AdvInterval(uint16_t adv_intvl_min, uint16_t adv_intvl_max);
/**
 * @brief   Ble slave set adv type
 * @param   adv_type - you can set the type of advertising you want to set.
 */
void tsBleSlave_Set_AdvType(BLE_GAP_ADV_TYPE_te adv_type);
/**
 * @brief   Ble slave set adv addr info
 * @param   adv_own_type -
 * @param   direct_addr_info -
 */
void tsBleSlave_Set_AdvAddrInfo(BLE_GAP_ADV_OWN_ADDR_te adv_own_type, BLE_GAP_ADV_DIR_ADDR_INFO_ts *direct_addr_info);
/**
 * @brief   Ble slave set adv channel map
 * @param   adv_ch_map - you can set the channel of advertising you want to set.
 */
void tsBleSlave_Set_AdvChannelMap(BLE_GAP_ADV_CHNANEL_te adv_ch_map);
/**
 * @brief   Ble slave set adv filter policy
 * @param   adv_fp_type - you can set the filter policy of advertising you want to set.
 */
void tsBleSlave_Set_AdvFilterPolicy(BLE_GAP_ADV_FP_te adv_fp_type);
/**
 * @brief   Ble slave update the adv parameter
 * @param   adv_param - pointer to adv param to set and write to hci
 * @note    must be set after ble ready, otherwise ble will not run
 */
void tsBleSlave_Update_AdvParam(BLE_ADV_PARAM_ts *adv_param);
/**
 * @brief   Ble slave set the adv data
 * @param   adv_data - pointer to adv data to set and write to hci
 * @param   len - value to adv data len set and write to hci
 * @note    must be set after ble ready, otherwise ble will not run
 */
void tsBleSlave_Set_AdvData(BLE_AD_ts *adv_data, uint8_t len);
/**
 * @brief   Ble slave get the adv data
 * @param   adv_data - pointer to adv data to read from hci
 * @return  value to adv data len read from hci
 */
uint8_t tsBleSlave_Get_AdvData(uint8_t *adv_data);
/**
 * @brief   Ble slave set the adv scan rsp data
 * @param   scan_rsp_data - pointer to adv scan rsp data to set and write to hci
 * @param   len - value to adv scan rsp data len set and write to hci
 * @note    must be set after ble ready, otherwise ble will not run
 */
void tsBleSlave_Set_AdvScanRspData(BLE_AD_ts *scan_rsp_data, uint8_t len);
/**
 * @brief   Ble slave set the adv start or stop
 * @param   adv_enable - value to adv enable to set, true: start adv, false: stop adv
 * @note    must be set after ble ready, otherwise ble will not run
 */
void tsBleSlave_Set_AdvEnable(bool adv_enable);
/**
 * @brief   Ble slave return adv status from host
 * @return  true: means on adv, false: means stop adv
 */
bool tsBleSlave_IsAdv(void);
/**
 * @brief   Ble slave clear adv mark
 */
void tsBleSlave_AdvMarkClr(void);
/**
 * @brief   Ble slave get last adv status from host, and update adv mark
 * @return  true: means on adv, false: means stop adv
 */
bool tsBleSlave_AdvStateUpdate(void);
/**
 * @brief   Ble slave add service to list
 * @param   svc_name - point to service name to add
 * @return  true: means success, otherwise means fail.
 */
bool tsBleSlave_AddSvcToList(const void *svc_name);
/**
 * @brief   Ble slave delete service from list
 * @param   svc_name - point to service name to delete
 * @return  true: means success, otherwise means fail.
 */
bool tsBleSlave_DelSvcFromList(const void *svc_name);
/**
 * @brief   Ble slave delete service from list
 * @return  0: means success, otherwise means error code on failure.
 * @note    must be register after add all sevice to list, otherwise some service will not be available
 */
int tsBleSlave_Register_SvcList(void);
/**
 * @brief   Ble slave notify data to master
 * @param   conn_handle - connnected handle
 * @param   params - point to param to notify
 */
int tsBleSlave_Notify_ViaNtfParam(uint32_t conn_handle, BLE_NOTIFY_PARAMS_ts *params);


#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* TS_BLE_SLAVE_H */
