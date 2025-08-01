/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "ts800x_hal_spis.h"
#include "log.h"

/**
 * @}
 */

#define __HAL_SPIS_FIFO_DEPTH 16

/* SPI Enable/Disable */
#define __HAL_SPIS_ENABLE(__HANDLE__)                                   (SET_BIT(__HANDLE__->Instance->SSIENR, SPIS_SSIENR_SSI_EN_Msk))
#define __HAL_SPIS_DISABLE(__HANDLE__)                                  (CLEAR_BIT(__HANDLE__->Instance->SSIENR, SPIS_SSIENR_SSI_EN_Msk))

/* SPI Enable/Disable */
#define __HAL_SPIS_CS_SET(__HANDLE__)                                   (WRITE_REG(__HANDLE__->Instance->SER, 1))
#define __HAL_SPIS_CS_RELEASE(__HANDLE__)                               (WRITE_REG(__HANDLE__->Instance->SER, 0))

/* SPI Slave output Enable */
#define __HAL_SPIS_OUTPUT_ENABLE(__HANDLE__)                            (SET_BIT(__HANDLE__->Instance->SLV_OE, SPIS_CTRLR0_SLV_OE_Msk))
#define __HAL_SPIS_OUTPUT_DISABLE(__HANDLE__)                           (CLEAR_BIT(__HANDLE__->Instance->SLV_OE, SPIS_CTRLR0_SLV_OE_Msk))

/* Transfer mode */
#define __HAL_SPIS_TMODE_RxTx(__HANDLE__)                               REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_TMOD,SPIS_TX_Rx)
#define __HAL_SPIS_TMODE_Tx_ONLY(__HANDLE__)                            REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_TMOD,SPIS_TxOnly)
#define __HAL_SPIS_TMODE_Rx_ONLY(__HANDLE__)                            REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_TMOD,SPIS_RxOnly)
#define __HAL_SPIS_TMODE_FLASH_READ(__HANDLE__)                         REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_TMOD,SPIS_Flash_Read)

/* Data Frame Size */
#define __HAL_SPIS_DATA_FRAME_SIZE(__HANDLE__, __SIZE__)                REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_DFS_32, __SIZE__)
#define __HAL_SPIS_DATA_FRAME_SIZE_GET(__HANDLE__)                      (REG_FIELD_RD(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_DFS_32))

/* RxFIFO_FULL_THRESHOLD */
/* TxFIFO_EMPTY_THRESHOLD */
#define __HAL_SPIS_RxFIFO_FULL_THRESHOLD(__HANDLE__, __THRESHOLD__)     (WRITE_REG(__HANDLE__->Instance->RXFTLR, __THRESHOLD__))
#define __HAL_SPIS_TxFIFO_EMPTY_THRESHOLD(__HANDLE__, __THRESHOLD__)    (WRITE_REG(__HANDLE__->Instance->TXFTLR, __THRESHOLD__))

/* Get Rx/Tx FIFO current level */
#define __HAL_SPIS_GET_RxFIFO_LEVEL(__HANDLE__)                         (READ_REG(__HANDLE__->Instance->RXFLR))
#define __HAL_SPIS_GET_TxFIFO_LEVEL(__HANDLE__)                         (READ_REG(__HANDLE__->Instance->RXFLR))

/* DMA Enable/Disable, level */
#define __HAL_SPIS_DMA_RX_LEVEL(__HANDLE__, __LEVEL__)                  (WRITE_REG(__HANDLE__->Instance->DMARDLR, __LEVEL__))
#define __HAL_SPIS_DMA_TX_LEVEL(__HANDLE__, __LEVEL__)                  (WRITE_REG(__HANDLE__->Instance->DMATDLR, __LEVEL__))

/* SPI busy status */
#define __HAL_SPIS_IS_BUSY(__HANDLE__)                                  (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_BUSY))

/* Tx/Rx FIFO status */
#define __HAL_SPIS_IS_RxFIFO_EMPTY(__HANDLE__)                          (0 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_RFNE))
#define __HAL_SPIS_IS_RxFIFO_NOT_EMPTY(__HANDLE__)                      (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_RFNE))
#define __HAL_SPIS_IS_RxFIFO_FULL(__HANDLE__)                           (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_RFF))
#define __HAL_SPIS_IS_TxFIFO_EMPTY(__HANDLE__)                          (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_TFE))
#define __HAL_SPIS_IS_TxFIFO_FULL(__HANDLE__)                           (0 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_TFNF))

/* Tx/Rx FIFO interrupt */
#define __HAL_SPIS_TxFIFO_EMPTY_INT_ENABLE(__HANDLE__)                  REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIS_IMR_TXEIM, 1)
#define __HAL_SPIS_RxFIFO_FULL_INT_ENABLE(__HANDLE__)                   REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIS_IMR_RXFIM, 1)

#define __HAL_SPIS_TxFIFO_EMPTY_INT_DISABLE(__HANDLE__)                 REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIS_IMR_TXEIM, 0)
#define __HAL_SPIS_RxFIFO_FULL_INT_DISABLE(__HANDLE__)                  REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIS_IMR_RXFIM, 0)

#define __HAL_SPIS_TxFIFO_EMPTY_INT_STATUS(__HANDLE__)                  (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_ITXEIS))
#define __HAL_SPIS_RxFIFO_FULL_INT_STATUS(__HANDLE__)                   (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIS_SR_IRXFIS))

/* SPI Master CS Toggle Enable */
#define __HAL_SPIS_CS_TOGGLE_ENABLE(__HANDLE__)                         REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_SSTE, 1)
#define __HAL_SPIS_CS_TOGGLE_DISABLE(__HANDLE__)                        REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIS_CTRLR0_SSTE, 0)

static void __SPIS_Tx_ISR(TS_HAL_SPIS_HANDLE_ts *hspis);
static void __SPIS_Rx_ISR(TS_HAL_SPIS_HANDLE_ts *hspis);
static void __SPIS_Close_ISR(TS_HAL_SPIS_HANDLE_ts *hspis);

__WEAK void ts800x_HAL_SpiS_MSP_Init(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspis);
    /* NOTE: This function should not be modified, when the callback is needed,
             the ts800x_HAL_SpiS_MSP_Init could be implemented in the user file
     */
}

__WEAK void ts800x_HAL_SpiS_MSP_DeInit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspis);
    /* NOTE: This function should not be modified, when the callback is needed,
             the ts800x_HAL_SpiS_MSP_DeInit could be implemented in the user file
     */
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_Init(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    ts800x_HAL_SpiS_MSP_Init(hspis);
    /*----------------------- SPIx CR1 & CR2 Configuration ---------------------*/
    __HAL_SPIS_DISABLE(hspis);
    MODIFY_REG(hspis->Instance->CTRLR0,
               (SPIS_CTRLR0_SCPOL_Msk | SPIS_CTRLR0_SCPH_Msk | SPIS_CTRLR0_DFS_Msk | SPIS_CTRLR0_SLV_OE_Msk | (2 >> SPIS_CTRLR0_TMOD_Pos)),
               (hspis->Init.CLKPolarity | hspis->Init.CLKPhase | hspis->Init.DataSize | SPIS_CTRLR0_SLV_OE_Msk | SPIS_CTRLR0_TMOD_Msk));
    CLEAR_BIT(hspis->Instance->IMR, SPIS_IMR_TXEIM_Msk | SPIS_IMR_RXFIM_Msk);
    CLEAR_BIT(hspis->Instance->CTRLR0, SPIS_CTRLR0_SSTE_Msk);
    WRITE_REG(hspis->Instance->TXFTLR, 20);
    WRITE_REG(hspis->Instance->RXFTLR, 0);
    __HAL_SPIS_ENABLE(hspis);
    CLEAR_REG(hspis->Instance->IMR);
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_DeInit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    __HAL_SPIS_DISABLE(hspis);
    ts800x_HAL_SpiS_MSP_DeInit(hspis);
    return HAL_OK;
}

static void tx_para_init(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pTxData, uint16_t Size)
{
    hspis->Tx_Env.Interrupt.pBuffPtr = (uint8_t *)pTxData;
    hspis->Tx_Env.Interrupt.Count = Size;
}

static void rx_para_init(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pRxData, uint16_t Size)
{
    hspis->Rx_Env.Interrupt.pBuffPtr = (uint8_t *)pRxData;
    hspis->Rx_Env.Interrupt.Count = Size;
}

static void spis_tx_load_data_8bit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    *((uint8_t *)&hspis->Instance->DR16) = *((uint8_t *)hspis->Tx_Env.Interrupt.pBuffPtr);
    hspis->Tx_Env.Interrupt.pBuffPtr += sizeof(uint8_t);
    hspis->Tx_Env.Interrupt.Count--;
}

static void spis_tx_load_data_16bit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    hspis->Instance->DR16 = hspis->Tx_Env.Interrupt.pBuffPtr[1] << 8 | hspis->Tx_Env.Interrupt.pBuffPtr[0];
    hspis->Tx_Env.Interrupt.pBuffPtr += sizeof(uint16_t);
    hspis->Tx_Env.Interrupt.Count--;
}

static void spis_rx_load_data_8bit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    *((uint8_t *)hspis->Rx_Env.Interrupt.pBuffPtr) = hspis->Instance->DR16;
    hspis->Rx_Env.Interrupt.pBuffPtr += sizeof(uint8_t);
    hspis->Rx_Env.Interrupt.Count--;
}

static void spis_rx_load_data_16bit(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    *((uint16_t *)hspis->Rx_Env.Interrupt.pBuffPtr) = (uint16_t)hspis->Instance->DR16;
    hspis->Rx_Env.Interrupt.pBuffPtr += sizeof(uint16_t);
    hspis->Rx_Env.Interrupt.Count--;
}

static void pre_load_data(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    uint8_t i = hspis->Tx_Env.Interrupt.Count > __HAL_SPIS_FIFO_DEPTH ? __HAL_SPIS_FIFO_DEPTH : hspis->Tx_Env.Interrupt.Count;
    while (i--)
    {
        hspis->Tx_Env.Interrupt.transfer_Fun(hspis);
    }
}

static void spis_disable(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    while (1U == REG_FIELD_RD(hspis->Instance->SR, SPIS_SR_BUSY));
    CLEAR_BIT(hspis->Instance->SSIENR,SPIS_SSIENR_SSI_EN_Msk);
}

static void load_tx_dummy_data(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    *((uint8_t *)&hspis->Instance->DR16) = 0;
    hspis->Tx_Env.Interrupt.Count--;
}

static void load_rx_dummy_data(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    hspis->Instance->DR16;
    hspis->Rx_Env.Interrupt.Count--;
}

static void spis_config(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    if (SPIS_DATASIZE_8BIT < hspis->Init.DataSize)
    {
        hspis->Tx_Env.Interrupt.transfer_Fun = hspis->Tx_Env.Interrupt.pBuffPtr ? spis_tx_load_data_16bit : load_tx_dummy_data;
        hspis->Rx_Env.Interrupt.transfer_Fun = hspis->Rx_Env.Interrupt.pBuffPtr ? spis_rx_load_data_16bit : load_rx_dummy_data;
    }
    else // 8 Bit Mode
    {
        hspis->Tx_Env.Interrupt.transfer_Fun = hspis->Tx_Env.Interrupt.pBuffPtr ? spis_tx_load_data_8bit : load_tx_dummy_data;
        hspis->Rx_Env.Interrupt.transfer_Fun = hspis->Rx_Env.Interrupt.pBuffPtr ? spis_rx_load_data_8bit : load_rx_dummy_data;
    }
    pre_load_data(hspis);
}

static HAL_ACT_STATE_te spis_data_transfer(TS_HAL_SPIS_HANDLE_ts *hspis, uint32_t Timeout)
{
    uint32_t txallowed = 0U;
    while ((0U < hspis->Tx_Env.Interrupt.Count) || (0U < hspis->Rx_Env.Interrupt.Count))
    {
        if (false == __HAL_SPIS_IS_TxFIFO_FULL(hspis) && (0U < hspis->Tx_Env.Interrupt.Count)&& (1U == txallowed))
        {
            hspis->Tx_Env.Interrupt.transfer_Fun(hspis);
            /* Next Data is a reception (Rx). Tx not allowed */
            txallowed = 0U;
        }
        if ((false == __HAL_SPIS_IS_RxFIFO_EMPTY(hspis)) && (0U < hspis->Rx_Env.Interrupt.Count))
        {
            hspis->Rx_Env.Interrupt.transfer_Fun(hspis);
            /* Next Data is a Transmission (Tx). Tx is allowed */
            txallowed = 1U;
        }
    }

    return HAL_OK;
}


HAL_ACT_STATE_te ts800x_HAL_SpiS_Transmit(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pTxData, uint16_t Size, uint32_t Timeout)
{
    HAL_ACT_STATE_te hal_status;
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, pTxData, Size);
    rx_para_init(hspis, NULL, Size);
    spis_config(hspis);
    hal_status = spis_data_transfer(hspis, Timeout);
    while (__HAL_SPIS_IS_BUSY(hspis));
    spis_disable(hspis);
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_Receive(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
{
    HAL_ACT_STATE_te hal_status;
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, NULL, Size);
    rx_para_init(hspis, pRxData, Size);
    spis_config(hspis);
    hal_status = spis_data_transfer(hspis, Timeout);
    while (__HAL_SPIS_IS_BUSY(hspis));
    spis_disable(hspis);
    return HAL_OK;
}


HAL_ACT_STATE_te ts800x_HAL_SpiS_TransmitReceive(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
{
    HAL_ACT_STATE_te hal_status;
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, pTxData, Size);
    rx_para_init(hspis, pRxData, Size);
    spis_config(hspis);
    hal_status = spis_data_transfer(hspis, Timeout);
    while (__HAL_SPIS_IS_BUSY(hspis));
    spis_disable(hspis);
    return hal_status;
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_IT_Transmit(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pTxData, uint16_t Size)
{
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, pTxData, Size);
    rx_para_init(hspis, NULL, Size);
    spis_config(hspis);
    while (false == __HAL_SPIS_IS_TxFIFO_FULL(hspis))
    {
        hspis->Tx_Env.Interrupt.transfer_Fun(hspis);
    }
    __HAL_SPIS_TxFIFO_EMPTY_INT_ENABLE(hspis);
    __HAL_SPIS_RxFIFO_FULL_INT_ENABLE(hspis);
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_IT_Receive(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pRxData, uint16_t Size)
{
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, NULL, Size);
    rx_para_init(hspis, pRxData, Size);
    spis_config(hspis);
    __HAL_SPIS_RxFIFO_FULL_INT_ENABLE(hspis);
    __HAL_SPIS_TxFIFO_EMPTY_INT_ENABLE(hspis);
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiS_IT_TransmitReceive(TS_HAL_SPIS_HANDLE_ts *hspis, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size)
{
    __HAL_SPIS_DISABLE(hspis);
    __HAL_SPIS_TMODE_RxTx(hspis);
    __HAL_SPIS_ENABLE(hspis);
    tx_para_init(hspis, pTxData, Size);
    rx_para_init(hspis, pRxData, Size);
    spis_config(hspis);
    while (false == __HAL_SPIS_IS_TxFIFO_FULL(hspis))
    {
        hspis->Tx_Env.Interrupt.transfer_Fun(hspis);
    }
    __HAL_SPIS_TxFIFO_EMPTY_INT_ENABLE(hspis);
    __HAL_SPIS_RxFIFO_FULL_INT_ENABLE(hspis);
    return HAL_OK;
}

__WEAK void ts800x_HAL_SpiS_CpltCB(TS_HAL_SPIS_HANDLE_ts *hspis) {}

static void __SPIS_Tx_ISR(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    while ((false == __HAL_SPIS_IS_TxFIFO_FULL(hspis)) && (0U < hspis->Tx_Env.Interrupt.Count))
    {
        hspis->Tx_Env.Interrupt.transfer_Fun(hspis);
    }
    if (0U == hspis->Tx_Env.Interrupt.Count)
    {
        CLEAR_BIT(hspis->Instance->IMR, SPIS_IMR_TXEIM_Msk);
    }
}

static void __SPIS_Close_ISR(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    if (0U == hspis->Rx_Env.Interrupt.Count)
    {
        CLEAR_BIT(hspis->Instance->IMR, SPIS_IMR_RXFIM_Msk);
        spis_disable(hspis);
        ts800x_HAL_SpiS_CpltCB(hspis);
    }
}

static void __SPIS_Rx_ISR(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    while (false == __HAL_SPIS_IS_RxFIFO_EMPTY(hspis) && (0U < hspis->Rx_Env.Interrupt.Count))
    {
        hspis->Rx_Env.Interrupt.transfer_Fun(hspis);
    }
    __SPIS_Close_ISR(hspis);
}


void ts800x_HAL_SpiS_IRQHandler(TS_HAL_SPIS_HANDLE_ts *hspis)
{
    /* SPI in mode Receiver ----------------------------------------------------*/
    if (1U == REG_FIELD_RD(hspis->Instance->IMR, SPIS_IMR_RXFIM))
    {
        if (1U == REG_FIELD_RD(hspis->Instance->ISR, SPIS_ISR_RXFIS))
        {
            __SPIS_Rx_ISR(hspis);
        }
    }
    if (1U == REG_FIELD_RD(hspis->Instance->IMR, SPIS_IMR_TXEIM))
    {
        /* SPI in mode Transmitter -------------------------------------------------*/
        if (1U == REG_FIELD_RD(hspis->Instance->ISR, SPIS_ISR_TXEIS))
        {
            __SPIS_Tx_ISR(hspis);
        }
    }

    /* SPI in Error Treatment --------------------------------------------------*/
    if (1U == REG_FIELD_RD(hspis->Instance->ISR, SPIS_ISR_RXOIS))
    {
        LOG_E("rx fifo overrun error");
        while(1);
    }
    if (1U == REG_FIELD_RD(hspis->Instance->ISR, SPIS_ISR_TXOIS))
    {
        LOG_E("tx fifo overrun error");
        while(1);
    }
}
