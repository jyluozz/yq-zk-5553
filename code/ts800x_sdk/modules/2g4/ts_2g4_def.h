/******************************************************************************
 * @file:   ts_2g4_def.h
 * @author: Techstorm Semi Application Team
 * @brief:  ts_2g4_def head file
 *
 * @date:   Created on 2024-09-19
 ******************************************************************************/

#ifndef TS_2G4_DEF_H
#define	TS_2G4_DEF_H

/******************************************************************************
 Include
 ******************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "cfg_def_app.h"

#ifdef	__cplusplus
extern "C" {
#endif

/******************************************************************************
 Provide External Macro Definition
 ******************************************************************************/

/******************************************************************************
 Provide External Type Definition
 ******************************************************************************/
typedef void (*RF_2G4_COE_TX_END_CB)(void);
typedef void (*RF_2G4_COE_RX_END_CB)(uint8_t is_sync_it, uint8_t sync_ok, uint8_t crc_ok);

/**
 * @brief 2g4 rf rate type definitions.
 */
typedef enum
{
    RF_2G4_RATE_1M,
    RF_2G4_RATE_2M,
    RF_2G4_RATE_S2,
    RF_2G4_RATE_S8,
    RF_2G4_RATE_500K,
    RF_2G4_RATE_250K,
    RF_2G4_RATE_125K,
} RF_2G4_RATE_TYPE_te;

/**
 * @brief 2g4 param structure definitions.
 */
typedef struct rf_2g4_param
{
    uint16_t channel;                   // (bandwidth(Khz) / 100) << 11 | channel
    uint8_t phyMode;

    uint8_t preambleLen;

    uint8_t accessCode[8];
    uint8_t accessLen;

    uint16_t rxTimeout;

    uint8_t whiteEn;
    uint8_t whiteInit;

    uint8_t fecMode;

    uint8_t crcEn;
    uint8_t crcLen;

    uint32_t crcInit;
    uint32_t crcPoly;

    #ifdef TS_2G4_EN_AUTO_LEN
    uint8_t autoLen_size;
    uint8_t autoLen_preSize;
    uint8_t autoLen_headerSign;
    uint8_t autoLen_extSize;
    uint8_t autoLen_ext;
    uint16_t autoLen_maxAllow_rxBits;
    #endif

    uint16_t fifoOffset;
    uint16_t fifoLen;

    #ifdef TS_2G4_EN_AUTO_ACK
    uint8_t autoAck_resendEn;
    uint16_t autoAck_rxTimeout;
    uint16_t autoAck_resendDelay;
    uint16_t autoAck_txDelay;
    uint16_t autoAck_resendLimit;
    #endif

    // WOR/TWOR control, can work independently
    uint8_t worEn;                  // wor activity window, uint ms
    uint8_t tworEn;                 // wor activity window, uint ms

    // WOR
    uint16_t wor;                   // wor sleep interval, uint ms

    // TWOR
    uint16_t twor_activityWin;      // twor activity window, uint ms
    uint16_t twor_sleepIntval;      // twor sleep interval, uint ms

    #ifdef TS_2G4_DBG_DESC_TIMING
    // IO Setting.
    // General io setting
    volatile uint8_t GIOS_WTR;      // WTR (Wait until TX or RX finished)
    volatile uint8_t GIOS_VPOAK;    // VPOAK (Valid Packet or Auto ACK OK Output)
    volatile uint8_t GIOS_TWOR;     // TWOR (Timer Wake On GPIO)
    // Rx work io
    volatile uint8_t GIOS_RX;       // RX (rx work)
    volatile uint8_t GIOS_SYNC;     // SYNC/FSYNC (frame sync)
    volatile uint8_t GIOS_CRC;      // CRC (crc error flag)

    // Tx work io
    volatile uint8_t GIOS_TX;       // TX/TMEO (TX modulation enable)
    #endif

    #ifdef TS_2G4_DMA_EN_IRQ
    // status info.
    volatile uint8_t status_WTR;    // WTR (Wait until TX or RX finished)

    #ifndef TS_2G4_VER_BEACON
    volatile uint8_t status_VPOAK;  // VPOAK (Valid Packet or Auto ACK OK Output)
    #endif

    // reserve for future use.
    uint8_t reserved[10];
    #endif
} __PACKED RF_2G4_PARAM_ts;

#if defined(TS_2G4_RX_BY_TIME) || defined(TS_2G4_TX_BY_TIME)
typedef enum
{
    RF_2G4_MODE_RX,
    RF_2G4_MODE_TX
} RF_2G4_MODE_TYPE_te;

typedef struct rf_2g4_context
{
    uint32_t                timestamp;
    uint32_t                end_timestamp;
    uint8_t*                buff;
    uint16_t                buff_len;
    uint8_t                 direction;
    uint8_t                 status;
    struct rf_2g4_context*  next;
} RF_2G4_CONTEXT_ts;
#endif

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
extern RF_2G4_PARAM_ts rf_2g4_mgr;
/**
 * @brief
 */
extern uint8_t *rf_2g4_fifo;
/**
 * @brief
 */
extern uint8_t rf_2g4_thld[4];

#ifdef	__cplusplus
}
#endif

/*******************************************************************************
 End of File
 ******************************************************************************/

#endif	/* TS_2G4_DEF_H */
