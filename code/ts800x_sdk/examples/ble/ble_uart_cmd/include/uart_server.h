/******************************************************************************
 * File: uart_server.h
 * Author: Techstorm Semi Application Team
 * Overview: uart_server head file
 *
 * Date: Created on 2021-11-11, 16:00
 ******************************************************************************/

#ifndef UART_SERVER_H
#define	UART_SERVER_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts_ble.h"

#ifdef	__cplusplus
extern "C" {
#endif

#define MAC_NUM    6
/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
typedef enum
{
    MASTER_NULL,
    MASTER_SACN_STOP,
    MASTER_SACNING,
    MASTER_CONNECTED,
    MASTER_DISCONNECTED
} MAASTER_WORK_STS_te;

typedef enum
{
    SLAVE_NULL,
    SLAVE_ADV_STOP,
    SLAVE_ADVING,
    SLAVE_CONNECTED,
    SLAVE_DISCONNECTED,
} SLAVE_WORK_STS_te;
/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
void uartServer_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result);
void uartServer_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle);

void uartServer_UartInit(void);

SLAVE_WORK_STS_te uartServer_SlaveGetSts(void);
uint32_t uartServer_SlaveGetConnectHandle(void);
bool uartServer_SlaveIsNotifyEnable(void);
void uartServer_SlaveSendNotify(uint8_t *buf,uint8_t len);

MAASTER_WORK_STS_te uartServer_MasterGetSts(void);
uint32_t uartServer_MasterGetConnectHandle(void);
void uartServer_MasterSetScanParams(uint16_t scan_interval, uint16_t scan_window);
void uartServer_MasterScanEnableCtrl(uint8_t ctrl);
void uartServer_MasterSetConnParams(uint16_t intvl_min, uint16_t intvl_max, uint16_t latency, uint16_t timeout);
void uartServer_MasterSvcRead(void);
void uartServer_MasterSvcWriteNotRes(uint8_t *data, uint16_t len);
void uartServer_MasterConnect(BLE_ADDR_ts *slave_addr_info);
#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* UART_SERVER_H */
