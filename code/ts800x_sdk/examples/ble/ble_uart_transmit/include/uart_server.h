/******************************************************************************
 * @file:   uart_server.h
 * @author: Techstorm Semi Application Team
 * @brief:  uart_server head file
 *
 * @date:   Created on 2024-11-11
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

/******************************************************************************
 Provide External Function Definition
 ******************************************************************************/
void userSlave_DevEvt_Process(BLE_DEV_EVT_TYPE_te dev_evt_type, uint8_t result);
void userSlave_GapEvt_Process(BLE_GAP_EVT_TYPE_te gap_evt_type, BLE_GAP_EVT_INFO_tu *gap_evt_info, uint32_t conn_handle);

void uart0_init(void);
void time5_init(void);

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* UART_SERVER_H */
