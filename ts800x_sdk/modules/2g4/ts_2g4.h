/******************************************************************************
 * @file:   ts_2g4.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts_2g4 head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef TS_2G4_H
#define	TS_2G4_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts_2g4_def.h"

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/

/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/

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
 * @brief   Initialization of 2g4 coe if user define USE_BLE_COMP_2G4_MODE.
 */
void ts2G4_Coe_Init(void);
/**
 * @brief   Initialization of 2g4 coe via user 2g4 param if user no define USE_BLE_COMP_2G4_MODE.
 * @param   param - pointer to 2g4 param to init
 */
void ts2G4_Coe_Init_ViaParam(RF_2G4_PARAM_ts *param);
/**
 * @brief   2g4 coe set data format direction
 * @param   en_msb - pointer to data format direction to write. 1: use msb, 0: use lsb
 */
void ts2G4_Coe_Set_DataFormat(uint8_t en_msb);
/**
 * @brief   2g4 coe set last of preamble data
 * @param   lst_prm_val: the point of data
            len: len of data
 */
bool ts2G4_Coe_Set_Last_N_Preamble(uint8_t *lst_prm_val, uint8_t len);
/**
 * @brief   2g4 coe set auto tx len
 * @param   auto_tx_len - value to auto tx len to set
 */
void ts2G4_Coe_Set_AutoTxLen(uint16_t auto_tx_len);
/**
 * @brief   2g4 coe stop data of tx and rx
 */
void ts2G4_Coe_Stop_TxRx(void);
/**
 * @brief   2g4 coe check idle state
 * @return  0: means busy, 1: means idle
 */
uint8_t ts2G4_Coe_IsIdle(void);
/**
 * @brief   2g4 coe tx data
 * @param   tx_channel -
 * @param   tx_buf -
 * @param   tx_len -
 * @param   tx_end_cb -
 */
uint8_t ts2G4_Coe_TxData(uint16_t tx_channel, uint8_t *tx_buf, uint8_t tx_len, RF_2G4_COE_TX_END_CB tx_end_cb);
/**
 * @brief   2g4 coe tx data ext
 * @param   tx_channel -
 * @param   whiten_val -
 * @param   tx_buf -
 * @param   tx_len -
 * @param   tx_end_cb -
 */
uint8_t ts2G4_Coe_TxData_Ext(uint16_t tx_channel, uint8_t whiten_val, uint8_t *tx_buf, uint8_t tx_len, RF_2G4_COE_TX_END_CB tx_end_cb);
/**
 * @brief   2g4 coe rx data
 * @param   rx_channel -
 * @param   sync_to -
 * @param   tx_buf -
 * @param   rx_end_cb -
 */
uint8_t ts2G4_Coe_RxData(uint16_t rx_channel, uint16_t sync_timeout, uint8_t *rx_buf, RF_2G4_COE_RX_END_CB rx_end_cb);
/**
 * @brief   2g4 coe rx data ext
 * @param   rx_channel -
 * @param   whiten_val -
 * @param   sync_to -
 * @param   tx_buf -
 * @param   rx_len -
 * @param   rx_end_cb -
 */
uint8_t ts2G4_Coe_RxData_Ext(uint16_t rx_channel, uint8_t whiten_val, uint16_t sync_timeout, uint8_t *rx_buf, uint16_t rx_len, RF_2G4_COE_RX_END_CB rx_end_cb);

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* TS_2G4_H */
