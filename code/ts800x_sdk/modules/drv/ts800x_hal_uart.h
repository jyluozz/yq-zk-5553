#ifndef _TS800X_HAL_UART_H_
#define _TS800X_HAL_UART_H_

#include "ts800x_hal_def.h"
#include "ts800x_hal_systick.h"

#ifdef __cplusplus
extern "C" {
#endif

/** \addtogroup PERIPHERAL
 *  @{
 */

/** \addtogroup UART
 *  @{
 */

/* UART registers addr definition */
#define TS_UART_RBR       0x00    /* Receive Buffer Register (32 bits, R) */
#define TS_UART_THR       0x00    /* Transmit Holding Register (32 bits, W) */
#define TS_UART_DLL       0x00    /* Divisor Latch(Low)  (32 bits, R/W) */
#define TS_UART_IER       0x01    /* Interrupt Enable Register (32 bits, R/W) */
#define TS_UART_DLH       0x01    /* Divisor Latch(High) (32 bits, R/W) */
#define TS_UART_IIR       0x02    /* Interrupt Identity Register (32 bits, R) */
#define TS_UART_FCR       0x02    /* fifo Countrol Register (32 bits, W) */
#define TS_UART_LCR       0x03    /* Line Control Register (32 bits, R/W) */
#define TS_UART_MCR       0x04    /* Modem Control Register (32 bits, W) */
#define TS_UART_LSR       0x05    /* Line Status Register (32 bits, R) */
#define TS_UART_MSR       0x06    /* Modem Status Register (32 bits, R/W) */
#define TS_UART_USR       0x1f    /* UART Status Register (32 bits, R/W) */
#define TS_UART_DLF       0x30    /* UART Divisor Latch(Float)(4 bits, R/W) */
#define TS_UART_LCR_EXT   0x33    /* UART Divisor Latch(Float)(4 bits, R/W) */

/**
  * @brief UART clock type
  */
typedef enum
{
    UART_CLK_RC24M    = 0,
    UART_CLK_XTAL24M  = 1,
    UART_CLK_DPLL48M  = 2
} TS_HAL_UART_CLK_TYPE_te;

/**
  * @brief UART parity type
  */
typedef enum
{
    UART_NOPARITY             = 0x00U,    /*!< Parity diable*/
    UART_ODDPARITY            = 0x01U,    /*!< Parity Odd*/
    UART_EVENPARITY           = 0x03U     /*!< Parity Even*/
} TS_HAL_UART_PARITY_TYPE_te;

/**
  * @brief UART bytesize type
  */
typedef enum
{
    UART_BYTESIZE5             = 0x00U,    /*!< Byte size 5 bits*/
    UART_BYTESIZE6             = 0x01U,    /*!< Byte size 6 bits*/
    UART_BYTESIZE7             = 0x02U,    /*!< Byte size 7 bits*/
    UART_BYTESIZE8             = 0x03U     /*!< Byte size 8 bits*/
} TS_HAL_UART_BYTE_SIZE_te;

/**
  * @brief UART stopbit type
  */
typedef enum
{
    UART_STOPBITS1             = 0x00U,    /*!< Stop 1 bits*/
    UART_STOPBITS2             = 0x01U,    /*!< Stop 2 bits*/
} TS_HAL_UART_STOP_BIT_te;

/**
  * @brief UART bytesize type
  */
typedef enum
{
    UART_IT_MODEM             = 0x00U,      /*!< INT modem*/
    UART_IT_NULL              = 0x01U,      /*!< no interrupt pending*/
    UART_IT_TX_EMPTY          = 0x02U,      /*!< THR empty*/
    UART_IT_RX_FINISH         = 0x04U,      /*!< received data available*/
    UART_IT_RX_LINE           = 0x06U,      /*!< receiver line status*/
    UART_IT_BUSY_DETECT       = 0x07U,      /*!< busy detect*/
    UART_IT_TIMEOUT           = 0x0CU,      /*!< character timeout*/
} TS_HAL_UART_IT_TYPE_te;

typedef struct
{
    uint32_t BaudRate;

    uint8_t WordLength:2,   /*!< config ls_hal_uart byte size
                                This parameter can be a value of @ref app_uart_bytesizetype*/
            StopBits:1,     /*!< config ls_hal_uart stop bits.
                                This parameter can be a value of @ref app_uart_stopbittype  */
            Parity:2;       /*!< config ls_hal_uart parity type.
                                This parameter can be a value of @ref app_uart_paritytype  */
} TS_HAL_UART_CTRL_INIT_ts;

/**
  * @brief HAL UART State structures definition
  * @note  HAL UART State value is a combination of 2 different substates: gState and RxState.
  *        - gState contains UART state information related to global Handle management
  *          and also information related to Tx operations.
  */
typedef enum
{
    HAL_UART_STATE_RESET    = 0x00U,    /*!< Peripheral is not yet Initialized
                                            Value is allowed for gState and RxState */
    HAL_UART_STATE_READY    = 0x20U,    /*!< Peripheral Initialized and ready for use
                                            Value is allowed for gState and RxState */
    HAL_UART_STATE_BUSY     = 0x24U,    /*!< an internal process is ongoing
                                            Value is allowed for gState only */
    HAL_UART_STATE_BUSY_TX  = 0x21U,    /*!< Data Transmission process is ongoing
                                            Value is allowed for gState only */
    HAL_UART_STATE_BUSY_RX  = 0x22U,    /*!< Data Reception process is ongoing
                                            Value is allowed for RxState only */
} TS_HAL_UART_STATE_te;


/**
  * @brief  UART DMA TX RX Environment
  */

struct UartDMAEnv
{
    uint8_t DMA_Channel;
};

/**
  * @brief  UART Interrupt TX Environment
  */
typedef struct
{
    uint8_t     *pBuffPtr;      /*!< Pointer to UART Tx transfer Buffer */
    uint16_t    XferCount;      /*!< UART Tx Transfer Counter           */
} TS_HAL_UART_INT_ENV_ts;

/**
  * @brief  UART Interrupt TX Environment
  */
typedef struct
{
    uint8_t     *pBuffPtr;      /*!< Pointer to UART Tx transfer Buffer */
    uint16_t    XferCount;      /*!< UART Tx Transfer Counter           */
    uint16_t    Xfernum;        /*!< UART Tx Transfer num               */
} TS_HAL_UART_INT_RX_ts;

/**
  * @brief  UART handle Structure definition
  */

typedef struct __UART_HandleTypeDef
{
    UART_TypeDef                *Instance;  /*!< UART registers base address        */

    TS_HAL_UART_CTRL_INIT_ts    Init;       /*!< UART communication parameters      */

    TS_HAL_UART_INT_ENV_ts      Tx_Env;

    TS_HAL_UART_INT_RX_ts       Rx_Env;

    TS_HAL_UART_STATE_te        gState;     /*!< UART state information related to global Handle management
                                                and also related to Tx operations.
                                                This parameter can be a value of @ref TS_HAL_UART_STATE_te */

    TS_HAL_UART_STATE_te        RxState;    /*!< UART state information related to Rx operations.*/

} TS_HAL_UART_HANDLE_ts;

/* operation functions *******************************************************/
/**
  * @brief  Sends an amount of data in blocking mode.
  * @note
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.
  * @param  pData Pointer to data buffer (uint8_t data elements).
  * @param  Size  Amount of data elements (uint8_t) to be sent
  * @param  Timeout Timeout duration
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_Transmit(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout);

/**
  * @brief  Receives an amount of data in blocking mode.
  * @note
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.
  * @param  pData Pointer to data buffer (uint8_t data elements).
  * @param  Size  Amount of data elements (uint8_t) to be received.
  * @param  Timeout Timeout duration
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_Receive(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size,uint32_t Timeout);

/**
 * @brief  Receives an amount of data in blocking mode and enable RTOEN
 *
 * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
 *               the configuration information for the specified UART module.
 * @param  pData Pointer to data buffer (uint8_t data elements).
 * @param  Size  Amount of data elements (uint8_t) to be received.
 * @param  RxLen  The actual length of data received
 * @param  Timeout Timeout duration
 * @return HAL_ACT_STATE_te
 */
//HAL_ACT_STATE_te ts800x_HAL_Uart_ReceiveToIdle(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size, uint16_t *RxLen, uint32_t Timeout);

/**
  * @brief  Sends an amount of data in non blocking mode.
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.int_t
  * @param  pData Pointer to data buffer (uint8_t  data elements).
  * @param  Size  Amount of data elements (uint8_t) to be sent
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_IT_Transmit(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size);

/**
  * @brief  Receives an amount of data in non blocking mode.
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.
  * @param  pData Pointer to data buffer (uint8_t data elements).
  * @param  Size  Amount of data elements (uint8_t) to be received.
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_IT_Receive(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size);

/**
 * @brief Receive an amount of data in interrupt mode till either the expected number of data is received or an DLE event occurs.
 *        the expected number of data is received or an DLE event occurs.
 *
 * @param huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
 *               the configuration information for the specified UART module.
 * @param pData Pointer to data buffer (uint8_t data elements).
 * @param Size  Amount of data elements (uint8_t) to be received.
 * @return HAL_ACT_STATE_te
 */
//HAL_ACT_STATE_te ts800x_HAL_Uart_IT_ReceiveToIdle(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size);

/**
  * @brief  Sends an amount of data in DMA mode.
  * @param  huart  Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *                the configuration information for the specified UART module.
  * @param  pData Pointer to data buffer (uint_8 data elements).
  * @param  Size  Amount of data elements (uint_8) to be sent.
  * @retval HAL status
  */
//HAL_ACT_STATE_te ts800x_HAL_Uart_DMA_Transmit(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size);

/**
  * @brief  Receives an amount of data in DMA mode.
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.
  * @param  pData Pointer to data buffer (uint_8  data elements).
  * @param  Size  Amount of data elements (uint_8 ) to be received.
  * @note   When the UART parity is enabled (PCE = 1) the received data contains the parity bit.
  * @retval HAL status
  */
//HAL_ACT_STATE_te ts800x_HAL_Uart_DMA_Receive(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size);

/**
  * @brief  Stop receiving data in DMA mode.
  * @param  huart Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *               the configuration information for the specified UART module.
  * @retval The length of the data received
  */
//uint32_t ts800x_HAL_Uart_DMA_RecvAbort(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  Initializes the UART mode according to the specified parameters in
  *         the TS_HAL_UART_CTRL_INIT_ts and create the associated handle.
  * @param  huart  Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *                the configuration information for the specified UART module.
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_Init(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  DeInitializes the UART peripheral.
  * @param  huart  Pointer to a TS_HAL_UART_HANDLE_ts structure that contains
  *                the configuration information for the specified UART module.
  * @retval HAL status
  */
HAL_ACT_STATE_te ts800x_HAL_Uart_DeInit(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  This function handles UARTx interrupt request.
  * @param  huart  Pointer to a UARTx_HandleTypeDef structure that contains
  *                the configuration information for the specified UART module.
  */
void ts800x_HAL_UartX_IRQHandler(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  Tx Transfer completed callbacks.
  * @note  This function needs to be implemented when the callback is needed,
           the ts800x_HAL_Uart_TxCpltCB could be implemented in the user file
  * @param  huart  Pointer to a UARTx_HandleTypeDef structure that contains
  *                the configuration information for the specified UART module.
  */
//void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  Rx Transfer completed callbacks.
  * @note  This function needs to be implemented when the callback is needed,
           the ts800x_HAL_Uart_RxCpltCB could be implemented in the user file
  * @param  huart  Pointer to a UARTx_HandleTypeDef structure that contains
  *                the configuration information for the specified UART module.
  */
//void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart);

/**
 * @brief  Rx Transfer timeout completed callbacks.
 * @note   This function needs to be implemented when the callback is needed,
           the ts800x_HAL_Uart_RxToIdleCpltCB could be implemented in the user file
 * @param huart Pointer to a UARTx_HandleTypeDef structure that contains
 *             the configuration information for the specified UART module.
 * @param loseLength The length of the data not received
 */
//void ts800x_HAL_Uart_RxToIdleCpltCB(TS_HAL_UART_HANDLE_ts *huart, uint16_t loseLength);

/**
  * @brief  DMA UART Tx Transfer completed callbacks.
  * @note   This function needs to be implemented when the callback is needed,
           the ts800x_HAL_Uart_DMA_TxCpltCB could be implemented in the user file
  * @param  huart  Pointer to a UARTx_HandleTypeDef structure that contains
  *                the configuration information for the specified UART module.
  */
//void ts800x_HAL_Uart_DMA_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart);

/**
  * @brief  DMA UART Rx Transfer completed callbacks.
  * @note  This function needs to be implemented when the callback is needed,
           the ts800x_HAL_Uart_DMA_RxCpltCB could be implemented in the user file
  * @param  huart  Pointer to a UARTx_HandleTypeDef structure that contains
  *                the configuration information for the specified UART module.
  */
//void ts800x_HAL_Uart_DMA_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart);

void ts800x_HAL_Uart_Wait_Idle(uint32_t * uart_base_addr);
/** @}*/


/** @}*/

#ifdef __cplusplus
}
#endif

#endif // _ts800x_hal_uart_h_

