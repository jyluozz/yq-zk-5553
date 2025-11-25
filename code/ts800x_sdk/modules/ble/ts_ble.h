/******************************************************************************
 * @file:   ts_ble.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts_ble head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef TS_BLE_H
#define	TS_BLE_H

/******************************************************************************
 Include
 ******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "cfg_def_ble.h"
#include "ts_ble_def.h"

#ifdef TS_BLE_HOST_V0

#ifdef BLE_CFG_HID_ENABLE
#include "smp.h"
#endif
#endif

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/

/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
/******************************DEVICE**************************************************************************/
/**
 * @brief Bluetooth device event types definitions.
 */
typedef enum
{
    DEVEVT_INIT,        /* ble stack init start */
    DEVEVT_FAIL,        /* ble stack init fail */
    DEVEVT_READY,       /* ble stack ready */
    DEVEVT_ADV,         /* ble adv state */
    DEVEVT_SCAN,        /* ble scan state */
} BLE_DEV_EVT_TYPE_te;

/**
 * @brief Bluetooth device event changed callback function definitions.
 */
typedef void (*DEV_EVT_CB_t)(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result);

/******************************GAP**************************************************************************/
#if defined(CONFIG_BT_SMP)
/**
 * @brief Bluetooth security pairing status types definitions.
 */
typedef enum
{
    BLE_SECURITY_RES_SUCCESS,              /* Security procedure successful. */
    BLE_SECURITY_RES_AUTH_FAIL,            /* Authentication failed. */
    BLE_SECURITY_RES_PIN_OR_KEY_MISSING,   /* PIN or encryption key is missing. */
    BLE_SECURITY_RES_OOB_NOT_AVAILABLE,    /* OOB data is not available.  */
    BLE_SECURITY_RES_AUTH_REQUIREMENT,     /* The requested security level could not be reached. */
    BLE_SECURITY_RES_PAIR_NOT_SUPPORTED,   /* Pairing is not supported */
    BLE_SECURITY_RES_PAIR_NOT_ALLOWED,     /* Pairing is not allowed. */
    BLE_SECURITY_RES_INVALID_PARAM,        /* Invalid parameters. */
    BLE_SECURITY_RES_KEY_REJECTED,         /* Distributed Key Rejected */
    BLE_SECURITY_RES_UNSPECIFIED,          /* Pairing failed but the exact reason could not be specified. */
} BLE_SECURITY_RES_te;

/**
 * @brief Bluetooth security level types definitions.
 */
typedef enum
{
    BLE_SECURITY_L0,                     /* Level 0: Only for BR/EDR special cases, like SDP */
    BLE_SECURITY_L1,                     /* Level 1: No encryption and no authentication. */
    BLE_SECURITY_L2,                     /* Level 2: Encryption and no authentication (no MITM). */
    BLE_SECURITY_L3,                     /* Level 3: Encryption and authentication (MITM). */
    BLE_SECURITY_L4,                     /* Level 4: Authenticated Secure Connections and 128-bit key. */
    BLE_SECURITY_FORCE_PAIR = (1 << 7),  /* Bit to force new pairing procedure, bit-wise OR with requested security level. */
} BLE_SECURITY_LEVLE_te;
#endif

/**
 * @brief Bluetooth GAP event types definitions.
 */
typedef enum
{
    GAPEVT_CONNECTED,           /* new connection has been established */
    GAPEVT_DISCONNECTED,        /* connection has been disconnected */
    GAPEVT_CONN_PARAM_REQ,      /* connection parameter update request from master to slave, the slave can accept this param, or update new param, or disconnect */
    GAPEVT_CONN_PARAM_UPDATED,  /* the parameters for an LE connection have been updated from slave to master */
    #if defined(CONFIG_BT_SMP)
    GAPEVT_IDENTITY_RESOLVED,   /* remote Identity Address has been resolved */
    GAPEVT_SECURITY_CHANGED,    /* The security level of a connection has changed */
    #endif
    GAPEVT_REMOTE_INFO_VALID,   /* remote information procedures has completed */
    GAPEVT_PHY_UPDATED,         /* the PHY of the connection has changed */
    GAPEVT_MTU_UPDATE,          /* the data length parameters of the connection has changed */
    #if defined(CONFIG_BT_DF_CONNECTION_CTE_RX)
    GAPEVT_CTE_REP,             /* iq samples report collected when sampling CTE received by data channel PDU */
    #endif
} BLE_GAP_EVT_TYPE_te;

/** @brief LE Connection Remote Info Structure
 */
typedef struct
{
    const uint8_t *features;    /** Remote LE feature set (bitmask). */
} BT_CONN_REMOTE_INFO_LE_ts;

/** @brief BR/EDR Connection Remote Info structure
 */
typedef struct
{
    const uint8_t *features;    /** Remote feature set (pages of bitmasks). */
    uint8_t num_pages;          /** Number of pages in the remote feature set. */
} BT_CONN_REMOTE_INFO_BR_ts;

/** @brief Connection remote info structure
 *  @note The version, manufacturer and subversion fields will only contain
 *        valid data if @kconfig{CONFIG_BT_REMOTE_VERSION} is enabled.
 */
typedef struct
{
    uint8_t type;           /* Connection Type */
    uint8_t version;        /* Remote Link Layer version */
    uint16_t manufacturer;  /* Remote manufacturer identifier */
    uint16_t subversion;    /* Per-manufacturer unique revision */
    union
    {
        BT_CONN_REMOTE_INFO_LE_ts le;   /* LE connection remote info */
        BT_CONN_REMOTE_INFO_BR_ts br;   /* BR/EDR connection remote info */
    };
} BLE_CONN_REMOTE_INFO_ts;

/**
  * @brief Connected param structure.
  * @note Interval Max * (Slave Latency + 1) ≤ 2 seconds
  *       Interval Min ≥ 20 ms, and Interval Min + 20 ms ≤ Interval Max
  *       Slave Latency ≤ 4
  *       connSupervisionTimeout ≤ 6 seconds
  *       Interval Max * (Slave Latency + 1) * 3 < connSupervisionTimeout
  */
typedef struct
{
    uint16_t intervalMin;  /* Minimum connection interval (ranges of 6-3200, units of 1.25ms, 80=100ms) */
    uint16_t intervalMax;  /* Maximum connection interval (ranges of 6-3200, units of 1.25ms, 800=1000ms) */
    uint16_t latency;       /* Slave latency value (ranges of 0-499) */
    uint16_t timeout;       /* Supervision timeout value (ranges of 10-3200, units of 10ms, 1000=10s) */
} BLE_CONN_PARAM_ts;

/**
  * @brief Connected event data structure.
  */
typedef struct
{
    uint16_t interval;          /* Connection interval (ranges of 6~3200[7.5ms~4s], units of 1.25ms) */
    uint16_t intervalMin;       /* Connection min interval */
    uint16_t intervalMax;       /* Connection max interval */

    uint16_t latency;           /* latency max times (ranges of 0-499, the value < ([timeout / interval] - 1)) */
    uint16_t timeout;           /* supervision timeout (ranges of 10~3200[100ms~32s], units of 10ms, the value > ([1 + latency] * interval)) */
    // uint16_t pendingLatency;
    // uint16_t pendingTimeout;
    // uint8_t features[8];
    uint8_t result;             /* HCI connect result. Zero for success, non-zero otherwise. */
} BLE_GAP_CONNNECTED_ts;

/**
  * @brief Connected event data structure.
  */
typedef struct
{
    uint8_t reason;     /* Reason for disconnection */
} BLE_GAP_DISCONNNECTED_ts;

/**
  * @brief Connection parameters request.
  */
typedef struct
{
  BLE_CONN_PARAM_ts *connParam;     /* Connection parameters received */
  bool accept;                      /* True = accept, False = reject */
} BLE_GAP_CONN_PARAM_REQ_ts;

/**
  * @brief Connection parameters updated indication.
  */
typedef struct
{
    uint16_t interval;              /* Connection interval value */
    uint16_t latency;               /* Connection latency value */
    uint16_t timeout;               /* Supervision timeout */
} BLE_GAP_CONN_PARAM_UPDATED_ts;

#if defined(CONFIG_BT_SMP)
/**
  * @brief Connection identity resolved Structure
  */
typedef struct
{
    BLE_ADDR_ts rpAddr;     /* Resolvable Private Address */
    BLE_ADDR_ts idAddr;     /* Identity Address */
} BLE_GAP_IDENTITY_RESOLVED_ts;

/**
  * @brief Connection security changed Structure
  */
typedef struct
{
    BLE_SECURITY_LEVLE_te secLevel;
    BLE_SECURITY_RES_te result;
} BLE_GAP_SECURITY_CHANGED_ts;
#endif

/**
  * @brief Connection Remote Info Structure
  */
typedef struct
{
    BLE_CONN_REMOTE_INFO_ts remoteInfo;
} BLE_GAP_REMOTE_INFO_ts;

/**
  * @brief Connection phy updated Structure
  */
typedef struct
{
    uint8_t txPhy;                  /* LE PHY for data transmission */
    uint8_t rxPhy;                  /* LE PHY for data reception */
} BLE_GAP_PHY_UPDATED_ts;

/**
  * @brief Connection data length information for LE connections
  */
typedef struct
{
    // uint16_t txMaxLen;      /* Maximum Link Layer transmission payload size in bytes. */
    // uint16_t txMaxTime;     /* Maximum Link Layer transmission payload time in us. */
    // uint16_t rxMaxLen;      /* Maximum Link Layer reception payload size in bytes. */
    // uint16_t rxMaxTime;     /* Maximum Link Layer reception payload time in us. */
    uint16_t mtuLen;        /* Maximum Link Layer reception payload time in us. */
} BLE_GAP_MTU_UPDATED_ts;

#if defined(CONFIG_BT_DF_CONNECTION_CTE_RX)
/**
  * @brief CTE report event structure.
  */
typedef struct
{
    struct bt_df_conn_iq_samples_report *iqRep;
} BLE_GAP_CTE_REP_ts;
#endif

/**
 * @brief Bluetooth gap event info union structure definitions.
 */
typedef union
{
    BLE_GAP_CONNNECTED_ts connnected;                   /* connected evt */
    BLE_GAP_DISCONNNECTED_ts disconnnected;             /* disconnected evt */
    BLE_GAP_CONN_PARAM_REQ_ts connParamReq;             /* connected param request evt */
    BLE_GAP_CONN_PARAM_UPDATED_ts connParamUpdated;     /* connected param updated evt */
    #if defined(BLE_CFG_HID_ENABLE)
    BLE_GAP_IDENTITY_RESOLVED_ts identityResolved;      /* identity resolved evt */
    BLE_GAP_SECURITY_CHANGED_ts securityChanged;        /* security changed evt */
    #endif
    BLE_GAP_REMOTE_INFO_ts remoteInfo;                  /* connected remote info evt */
    BLE_GAP_PHY_UPDATED_ts phyUpdated;                  /* phy updated evt */
    BLE_GAP_MTU_UPDATED_ts dataLenUpdated;              /* connected data length info evt */
    #if defined(CONFIG_BT_DF_CONNECTION_CTE_RX)
    BLE_GAP_CTE_REP_ts cteReq;                          /* cte report evt */
    #endif
} BLE_GAP_EVT_INFO_tu;

/**
 * @brief Bluetooth gap event changed callback function definitions.
 */
typedef void (*GAP_EVT_CB_t)(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle);

/******************************GATT**************************************************************************/
/**
 * @brief Bluetooth  structure.
 */
typedef struct
{
    // uuid;
    // perm;
    // value;
    // readCB;
    // writeCB;
} GATT_DESCRIPOT_ts;

/**
 * @brief Bluetooth gatt event types definitions.
 */
typedef enum
{
    GATTEVT_READ_REQ,       /* ble gatt read data req from master */
    GATTEVT_WRITE_REQ,      /* ble gatt write data req from master */
    GATTEVT_NOTIFY,         /* ble gatt notify data from slave to master */
} BLE_GATT_EVT_TYPE_te;

/**
 * @brief Bluetooth gatt attribute Type format.
 */
typedef struct
{
  uint8_t len;         /* Length of UUID */
  const uint8_t *uuid; /* Pointer to UUID */
} BLE_GATT_ATTR_TYPE_ts;

/**
 * @brief Bluetooth gatt attribute format.
 */
typedef struct
{
  BLE_GATT_ATTR_TYPE_ts type;   /* Attribute type (2 or 16 octet UUIDs) */
  uint16_t permissions;         /* Attribute permissions */
  uint16_t handle;              /* Attribute handle - assigned internally by attribute server */
  uint8_t* const value;         /* Attribute value - encoding of the octet array is defined in
                                    the applicable profile. The maximum length of an attribute
                                    value shall be 512 octets. */
} BLE_GATT_ATTRIBUTE_ts;

typedef union
{
  /* data */
} BLE_GATT_EVT_INFO_tu;


/**
 * @brief Bluetooth gatt event changed callback function definitions.
 */
typedef void (*GATT_EVT_CB_t)(BLE_GATT_EVT_TYPE_te gatt_evt_type, BLE_GATT_EVT_INFO_tu *gatt_evt_info, uint32_t conn_handle);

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
 * @brief   Initialization of Ble Stack.
 */
void tsBle_Init(DEV_EVT_CB_t dev_evt_cb, GAP_EVT_CB_t gap_evt_cb, GATT_EVT_CB_t gatt_evt_cb);
/**
 * @brief   Ble Event Loop Handle.
 * @note    User apps event execution time must be less than the ble min connected interval
 */
void tsBle_Loop(void);
/**
 * @brief   Ble device event callback register.
 * @param   dev_evt_cb - the callback function to device event to set, NULL means disable callback
 */
void tsBle_DevEvt_UpdateCBs(DEV_EVT_CB_t dev_evt_cb);
/**
 * @brief   Ble gap event callback register.
 * @param   gap_evt_cb - the callback function to gap event to set, NULL means disable callback
 */
void tsBle_GapEvt_UpdateCBs(GAP_EVT_CB_t gap_evt_cb);
/**
 * @brief   Ble gatt event callback register.
 * @param   gatt_evt_cb - the callback function to gatt event to set, NULL means disable callback
 */
void tsBle_GattEvt_UpdateCBs(GATT_EVT_CB_t gatt_evt_cb);
/**
 * @brief   Ble set tx power dbm.
 * @param   tx_pwr_dbm - value to tx power dbm to write(-25dbm ~ 12dbm)
 * @return  0: means success, otherwise means error code on failure.
 */
int tsBle_Set_TxPower(int tx_pwr_dbm);
/**
 * @brief   Ble set rx high gain.
 * @param   rx_gain_high_enable - value to rx gain(true: enable high gain; false: disable high gain)
 * @note    the rx sensitivity will increase by 2~3dBm when rx gain is set high
 */
void tsBle_Set_RxGain(bool rx_gain_high_enable);
/**
 * @brief   Ble set xtal start-up time.
 * @param   time_us - value to start-up time
 */
void tsBle_Set_Xtal_StartUp_Time(uint32_t time_us);
/**
 * @brief   Ble set device name of gap gatt attributes to product name.
 * @param   dev_name - pointer to device name to write
 * @param   name_len - the len must be 6 bytes
 */
// void tsBle_Set_DevName(uint8_t *dev_name, uint8_t name_len);
/**
 * @brief   Ble set mac addr and store in flash, addr len is 6 bytes.
 * @param   addr_type - value to addr type to write, @ref BLE_GAP_ADV_OWN_ADDR_te
 * @param   mac_addr - pointer to mac addr to write, the len must be 6 bytes
 * @note    must be set before ble init, otherwise invalid, and the addr will be stored in flash
 */
void tsBle_Set_MacAddr(uint8_t addr_type, uint8_t *mac_addr);
/**
 * @brief   Ble set mac addr type to host cache, but not store. the addr type will be invalid after power off.
 * @param   addr_type - value to addr type to write, @ref BLE_GAP_ADV_OWN_ADDR_te
 * @note    must be set before ble init, otherwise invalid, and the addr will be stored in flash
 */
void tsBle_Set_AddrTypeCache(uint8_t addr_type);
/**
 * @brief   Ble set mac addr to host cache, but not store. the addr will be invalid after power off.
 * @param   mac_addr - pointer to mac addr to write, the len must be 6 bytes
 * @note    must be set before ble init, otherwise invalid, and the addr will be stored in flash
 */
void tsBle_Set_AddrCache(uint8_t *mac_addr);
/**
 * @brief   Ble get mac addr from host, addr buf len is 6 bytes.
 * @param   addr_type - value to addr type to write, @ref BLE_GAP_ADV_OWN_ADDR_te
 * @param   mac_addr - pointer to mac addr to write, the len must be 6 bytes
 * @note    must be set before ble init, otherwise invalid
 */
void tsBle_Get_MacAddr(uint8_t addr_type, uint8_t *mac_addr);
/**
 * @brief   Ble active disconnect from the connected handle
 * @param   conn_handle - value to connected handle to disconnected
 * @param   reason - value to connected handle to report disconnect reason. @ref bt_err.h
 */
void tsBle_TerminateConnection(uint32_t conn_handle, uint8_t reason);
/**
 * @brief   Ble request update connected parameter to master
 * @param   conn_handle - value to connected handle to request
 * @param   conn_param - point to connected parameter to update
 * @note      conn_param.interval_min - Minimum connection interval (ranges of 6-3200, units of 1.25ms, 80=100ms)
 *            conn_param.interval_max - Maximum connection interval (ranges of 6-3200, units of 1.25ms, 800=1000ms)
 *            conn_param.latency - Slave latency value (ranges of 0-499)
 *            conn_param.timeout - Supervision timeout value (ranges of 10-3200, units of 10ms, 1000=10s)
 *       Interval Max * (Slave Latency + 1) ≤ 2 seconds
 *       Interval Min ≥ 20 ms, and Interval Min + 20 ms ≤ Interval Max
 *       Slave Latency ≤ 4
 *       connSupervisionTimeout ≤ 6 seconds
 *       Interval Max * (Slave Latency + 1) * 3 < connSupervisionTimeout
 */
int tsBle_Update_ConnParam(uint32_t conn_handle, BLE_CONN_PARAM_ts *conn_param);
/**
 * @brief   Ble get connparam now
 * @param   conn_handle - value to connected handle to request
 * @param   conn_param - point to connected parameter to update
 */
int tsBle_Get_ConnParam(uint32_t conn_handle, BLE_GAP_CONN_PARAM_UPDATED_ts *conn_param);
/**
 * @brief   Ble get connected rssi.
 * @param   conn_handle - value to connected handle to get
 * @return  connected rssi value
 */
int8_t tsBle_Get_ConnRssi(uint32_t conn_handle);
/**
 * @brief   Ble get connected mtu.
 * @param   conn_handle - value to connected handle to get
 * @return  connected mtu value
 */
uint16_t tsBle_Get_Mtu(uint32_t conn_handle);
/**
 * @brief   Ble get connected master mac addr.
 * @param   conn_handle - value to connected handle to get
 * @param   addr_type - point to return master mac addr type
 * @param   master_addr - point to return master mac addr, the buf size is 6 bytes
 * @return  true: succ; false: fail
 */
bool tsBle_Get_ConnMasterAddr(uint32_t conn_handle, uint8_t *addr_type, uint8_t *master_addr);
/**
 * @brief   Ble get connected slave mac addr.
 * @param   conn_handle - value to connected handle to get
 * @param   addr_type - point to return slave mac addr type
 * @param   master_addr - point to return slave mac addr, the buf size is 6 bytes
 * @return  true: succ; false: fail
 */
bool tsBle_Get_ConnSlaveAddr(uint32_t conn_handle, uint8_t *addr_type, uint8_t *slave_addr);
/**
 * @brief   Ble set sca param when there is a connection event.
 * @param   new_sca_ppm - value to connected sca param to set.
 * @note    You can optionally set this parameter if it is prone to disconnection.
 *          The default sca param is 100ppm. The range of sca is from 0 to 500.
 *          It must be set after ble ready event, if necessary
 *          0:251ppm~500ppm;    1:151ppm~250ppm;    2:101ppm~150ppm;
 *          3:76ppm~100ppm;     4:51ppm~75ppm;      5:31ppm~50ppm;
 *          6:21ppm~30ppm;      7:0ppm~20ppm;
 */
void tsBle_Set_ConnScaParam(uint16_t new_sca_ppm);
/**
 * @brief   Ble set rx windows size when there is a connection event.
 * @param   win_size_us - value to connected rx windows size to set.
 * @note    You can optionally set this parameter if the master is prone to disconnection.
 *          It will increase the power if the rx windows is too large, and it is easy to
 *          lose connnection data if it is too small.
 *          It must be set after ble ready event, if necessary
 */
void tsBle_Set_ConnRxWinSize(int16_t win_size_us);
/**
 * @brief   Init ble default maximum MTU.
 * @param   mtu - mtu size.
 * @note    caller must be sure that: mm >=23 && <=517. api not check the value is valid or not
 */
void ts800x_Set_Mtu_Max(uint16_t mtu);
// /**
//  * @brief   Ble slave set latency value.
//  * @param   lt_val - latency value.
//  * @note    （latency + 1）*3 ≤ timeout
//  */
// void ts800x_Set_Local_Latency(uint8_t lt_val);

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* TS_BLE_H */
