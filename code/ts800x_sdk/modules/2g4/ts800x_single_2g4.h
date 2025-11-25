/******************************************************************************
 * @file:   ts800x_single_2g4.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts800x_single_2g4 head file
 *
 * @date:   Created on 2025-04-19
 ******************************************************************************/

#ifndef TS800X_SINGLE_2G4_H
#define TS800X_SINGLE_2G4_H

/******************************************************************************
 Include
 ******************************************************************************/
#include "ts_2g4_def.h"
#include "ts800x_2g4_rf.h"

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
 * @brief   Initialization of 2g4 svc via user 2g4 param.
 * @param   param - pointer to 2g4 param to init
 */
void ts2G4_Single_Init(RF_2G4_PARAM_ts* param);

/** 
 * @brief 2.4G send buffer data
 *
 * support freq:   2364M ~ 2520M,
 * channel width:  100K, 500K, 1M, 2M
 *
 * channel idx = (freq - 2364M) / width
 * channel idx[100K]:  0 ~ 1559
 * channel idx[500K]:  0 ~ 311
 * channel idx[1M]:    0 ~ 155
 * channel idx[2M]:    0 ~ 77
 *
 * rf_chl: bits[15:11] channel width,  0=default 1M,  1=100K, 5=500K, 10=1M, 20=2M
 * rf_chl: bits[10:0]  channel idx
 * whiten_chl: for whiten, such as 37/38/39
 *
 * tx/rx can not cfg at the same time
 *  @param data: Buffer data
 *  @param len:  Buffer length in bytes
 *  @param rf_chl:  RF Channel
 *  @param whiten_chl:  Whitening initial value
 */
void ts2G4_Single_TxData(uint8_t *tx_buf, uint16_t tx_len, uint16_t tx_channel, uint8_t whiten_val);

/**
 *  @brief 2.4G receive data to buffer
 *  @param data Buffer
 *  @param len RX length in bytes
 *  @param rf_chl RF Channel
 *  @param whiten Whitening initial value 
 */
void ts2G4_Single_RxData(uint8_t *rx_buf, uint16_t rx_len, uint16_t rx_channel, uint8_t whiten_val);

/**
 *  @brief Set RF to IDLE state, current operation will be aborted.
 */
void ts2G4_Single_SetIdle(void);

/** 
 *  @brief Check if the RF module is idle.
 *  @return  0: means busy, 1: means idle
 *  @Note: If call this function, must after you HAVE START TX/RX 
 */
uint8_t ts2G4_Single_IsIdle(void);

/** 
 *  @brief Entering sleep state. App will be blocked until wake up
 *  @return  0:  Woke up by timeout; !0: Woke up by GPIO trigger. 
 */
uint32_t ts2G4_sleep_goto_sleep();

/** 
 *  @brief Set sleeping timeout
 *  @param sleep_ms: Timeout value in microseconds */
void ts2G4_Single_SleepTime(uint32_t sleep_ms);

/** 
 *  @brief Toggle whitening state of TX
 *  @param tx_en 1: Enable; 0: Disable 
 */
void ts2G4_Single_EnWhiten_Tx(uint8_t tx_en);

/** 
 *  @brief Toggle whitening state of RX
 *  @param rx_en 1: Enable; 0: Disable 
 */
void ts2G4_Single_EnWhiten_Rx(uint8_t rx_en);

/** 
 *  @brief Retrieve 2.4G FIFO buffer
 *  @return Pointer of the buffer 
 */
uint8_t *ts2G4_Single_Get_Fifo(void);

/** 
 *  @brief Retrieve 2.4G parameter
 *  @return Pointer of the parameter 
 */
RF_2G4_PARAM_ts *ts2G4_Single_Get_Param(void);

/** 
 *  @brief Update rx wait sync timeout val
 *  @param timeout_val: timeout val(us)
 */
void ts2G4_Single_Update_Rx_TimeOut(uint32_t timeout_val);

/** 
 *  @brief Update access word
 *  @param acc_word access word value 
 */
void ts2G4_Single_Set_AccessWord(uint32_t acc_word);

/** 
 *  @brief Set the bits sequence of data bytes on air to the MSB first
 *  @param en_msb 1: Enable the MSB first; 
 *                0: Enable the LSB first 
 */
void ts2G4_Single_Set_DataFormat(uint8_t en_msb);

/** 
 *  @brief Get the timestamp of last successful SYNC in microsecond.
 *  @return Timestamp value in microsecond 
 */
uint32_t ts2G4_Single_Get_Sync_timestamp(void);

/** 
 *  @brief Get the timestamp of last RX END in microsecond.
 *  @return Timestamp value in microsecond 
 */
uint32_t ts2G4_Single_Get_RxEnd_timestamp(void);

/** 
 * \brief Set the PHY divisor
 * \param div PHY divisor value, [1:255] 
 */
void ts2G4_Single_set_phy_divisor(uint8_t div);

#endif // TS800X_SINGLE_2G4_H