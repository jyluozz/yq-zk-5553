#ifndef TS800X_HAL_SPIM_H_
#define TS800X_HAL_SPIM_H_
#include <stdint.h>
#include "ts800x_hal_def.h"
#include "ts800x_hal_systick.h"

#ifdef __cplusplus
extern "C"
{
#endif

/** \addtogroup PERIPHERAL
 *  @{
 */

/** \addtogroup LSSPI
 *  @{
 */
/**
 * @}
 */

// /** @defgroup SPIM_Mode SPI Mode
//  * @{
//  */
// #define SPIM_MODE_SLAVE (0x00000000U)                           /*!< The mode is slave      */
// #define SPIM_MODE_MASTER (SPIM_CR1_MSTR_MASK | SPIM_CR1_SSI_MASK) /*!< The mode is master     */
// /**
//  * @}
//  */

/** @defgroup SPIM_Data_Size SPI Data Size
 * @{
 */
#define SPIM_DATASIZE_8BIT  (0x00000007U << SPIM_CTRLR0_DFS_Pos) /*!< The SPI Data Size is 8BIT     */
#define SPIM_DATASIZE_16BIT (0x0000000fU << SPIM_CTRLR0_DFS_Pos) /*!< The SPI Data Size is 16BIT     */
/**
 * @}
 */

/** @defgroup SPIM_Clock_Polarity SPI Clock Polarity
 * @{
 */
#define SPIM_POLARITY_LOW   (0x00000000U)           /*!< The SPI Clock Polarity is LOW    */
#define SPIM_POLARITY_HIGH  SPIM_CTRLR0_SCPOL_Msk   /*!< The SPI Clock Polarity is HIGH   */
/**
 * @}
 */

/** @defgroup SPIM_Clock_Phase SPI Clock Phase
 * @{
 */
#define SPIM_PHASE_1EDGE    (0x00000000U)           /*!< The SPI Clock Phase is 1 edge    */
#define SPIM_PHASE_2EDGE    SPIM_CTRLR0_SCPH_Msk    /*!< The SPI Clock Phase is 2 edge    */
/**
 * @}
 */

/** @defgroup SPIM_BaudRate_Prescaler SPI BaudRate Prescaler
 * @{
 */
#define SPIM_BAUDRATEPRESCALER_8    (8)   /*!< The BaudRate is 8 frequency of the SPI clock   */
#define SPIM_BAUDRATEPRESCALER_16   (16)  /*!< The BaudRate is 16 frequency of the SPI clock  */
#define SPIM_BAUDRATEPRESCALER_32   (32)  /*!< The BaudRate is 32 frequency of the SPI clock  */
#define SPIM_BAUDRATEPRESCALER_64   (64)  /*!< The BaudRate is 64 frequency of the SPI clock  */
#define SPIM_BAUDRATEPRESCALER_128  (128) /*!< The BaudRate is 128 frequency of the SPI clock */
#define SPIM_BAUDRATEPRESCALER_256  (256) /*!< The BaudRate is 256 frequency of the SPI clock */
/**
 * @}
 */
/** @defgroup SPIM_Transfer_Mode_definition SPI Transfer Mode Definition
 * @{
 */
#define SPIM_TX_Rx          (0) /*!< SPI Tx and Rx Transfer Mode */
#define SPIM_TxOnly         (1) /*!< SPI Only Rx Transfer Mode */
#define SPIM_RxOnly         (2) /*!< SPI Only Tx Transfer Mode */
#define SPIM_Flash_Read     (3)

/**
 * @brief  SPI Configuration Structure definition
 */
typedef struct
{
    uint32_t Mode;              /*!< Specifies the SPI operating mode.
                                    This parameter can be a value of @ref SPIM_Mode */

    uint32_t DataSize;          /*!< Specifies the SPI data size.
                                    This parameter can be a value of @ref SPIM_Data_Size */

    uint32_t CLKPolarity;       /*!< Specifies the serial clock steady state.
                                    This parameter can be a value of @ref SPIM_Clock_Polarity */

    uint32_t CLKPhase;          /*!< Specifies the clock active edge for the bit capture.
                                    This parameter can be a value of @ref SPIM_Clock_Phase */

    uint32_t BaudRatePrescaler; /*!< Specifies the Baud Rate prescaler value which will be
                                    used to configure the transmit and receive SCK clock.
                                    This parameter can be a value of @ref SPIM_BaudRate_Prescaler
                                    @note The communication clock is derived from the master
                                    clock. The slave clock does not need to be set. */

    uint32_t FirstBit;          /*!< Specifies whether data transfers start from MSB or LSB bit.
                                    This parameter can be a value of @ref SPIM_MSB_LSB_transmission */

    uint32_t TIMode;            /*!< Specifies if the TI mode is enabled or not.
                                    This parameter can be a value of @ref SPIM_TI_mode */
} TS_HAL_SPIM_CTRL_INIT_ts;

/**
 * @}
 */
struct __SPIM_HandleTypeDef;

/**
 * @brief  Interrupt Environment
 */
struct Interrupt_Env
{
    uint8_t *pBuffPtr;                                          /*!< Pointer to transfer Buffer */
    uint16_t Count;                                             /*!< SPI Transfer Counter */
    void (*transfer_Fun)(struct __SPIM_HandleTypeDef *hspim);   /*!< function pointer on transfer_Fun */
};

/**
 * @brief  DMA Environment
 */
struct DMA_Env
{
    uint8_t DMA_Channel;
    uint8_t dummy;
};

/**
 * @brief SPI handle Structure definition
 */
typedef struct __SPIM_HandleTypeDef
{
    SPIM_TypeDef                *Instance;      /*!< SPI registers base address               */
    TS_HAL_SPIM_CTRL_INIT_ts    Init;           /*!< SPI communication parameters             */
    void                        *DMAC_Instance;
    union
    {
        struct Interrupt_Env    Interrupt;      /*!< Interrupt Env  */
        struct DMA_Env          DMA;            /*!< DMA Env  */
    } Tx_Env, Rx_Env;                           /*!< Tx Rx Environment */

} TS_HAL_SPIM_HANDLE_ts;

/* Initialization/de-initialization functions  ********************************/
/**
 * @brief  Initialize the SPI according to the specified parameters
 *         in the TS_HAL_SPIM_CTRL_INIT_ts and initialize the associated handle.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_Init(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  De-Initialize the SPI peripheral.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_DeInit(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  Initialize the SPI MSP.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
void ts800x_HAL_SpiM_MSP_Init(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  De-Initialize the SPI MSP.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
void ts800x_HAL_SpiM_MSP_DeInit(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  Transmit an amount of data in blocking mode.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pTxData pointer to data buffer
 * @param  Size amount of data to be sent
 * @param  Timeout Timeout duration
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_Transmit(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint16_t Size, uint32_t Timeout);

/**
 * @brief  Receive an amount of data in blocking mode.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pRxData pointer to data buffer
 * @param  Size amount of data to be received
 * @param  Timeout Timeout duration
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_Receive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pRxData, uint16_t Size, uint32_t Timeout);

/**
 * @brief  Transmit and Receive an amount of data in blocking mode.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pTxData pointer to transmission data buffer
 * @param  pRxData pointer to reception data buffer
 * @param  Size amount of data to be sent and received
 * @param  Timeout Timeout duration
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_TransmitReceive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size,
                                            uint32_t Timeout);

/**
 * @brief  Transmit an amount of data in non-blocking mode with Interrupt.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pTxData pointer to data buffer
 * @param  Size amount of data to be sent
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_IT_Transmit(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint16_t Size);

/**
 * @brief  Receive an amount of data in non-blocking mode with Interrupt.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pRxData pointer to data buffer
 * @param  Size amount of data to be sent
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_IT_Receive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pRxData, uint16_t Size);

/**
 * @brief  Transmit and Receive an amount of data in non-blocking mode with Interrupt.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @param  pTxData pointer to transmission data buffer
 * @param  pRxData pointer to reception data buffer
 * @param  Size amount of data to be sent and received
 * @retval HAL status
 */
HAL_ACT_STATE_te ts800x_HAL_SpiM_IT_TransmitReceive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size);

/**
 * @brief  This function handles SPI interrupt request.
 * @param  hspim  Pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *                the configuration information for the specified SPI module.
 * @retval None
 */
void ts800x_HAL_SpiM_IRQHandler(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  Transfer completed callback.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
void ts800x_HAL_SpiM_CpltCB(TS_HAL_SPIM_HANDLE_ts *hspim);

/**
 * @brief  Transfer completed callback in DMA.
 * @param  hspim pointer to a TS_HAL_SPIM_HANDLE_ts structure that contains
 *               the configuration information for SPI module.
 * @retval None
 */
void ts800x_HAL_SpiM_DMA_CpltCB(TS_HAL_SPIM_HANDLE_ts *hspim);


#ifdef __cplusplus
}
#endif

#endif

/************************ (C) COPYRIGHT linkedsemi *************END OF FILE****/
