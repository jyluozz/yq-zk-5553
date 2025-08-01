/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "ts800x_hal_spim.h"
#include "log.h"


/**
 * @}
 */

#define __HAL_SPIM_FIFO_DEPTH 16

/* SPI Enable/Disable */
#define __HAL_SPIM_ENABLE(__HANDLE__)                                   (SET_BIT(__HANDLE__->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk))
#define __HAL_SPIM_DISABLE(__HANDLE__)                                  (CLEAR_BIT(__HANDLE__->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk))

/* SPI Enable/Disable */
#define __HAL_SPIM_CS_SET(__HANDLE__)                                   (WRITE_REG(__HANDLE__->Instance->SER, 1))
#define __HAL_SPIM_CS_RELEASE(__HANDLE__)                               (WRITE_REG(__HANDLE__->Instance->SER, 0))

/* SPI Slave output Enable */
#define __HAL_SPIM_SLAVE_OUTPUT_ENABLE(__HANDLE__)                      (SET_BIT(__HANDLE__->Instance->SLV_OE, SPIM_CTRLR0_SLV_OE_Msk))
#define __HAL_SPIM_SLAVE_OUTPUT_DISABLE(__HANDLE__)                     (CLEAR_BIT(__HANDLE__->Instance->SLV_OE, SPIM_CTRLR0_SLV_OE_Msk))

/* Transfer mode */
#define __HAL_SPIM_TMODE_RxTx(__HANDLE__)                               REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_TMOD, SPIM_TX_Rx)
#define __HAL_SPIM_TMODE_Tx_ONLY(__HANDLE__)                            REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_TMOD, SPIM_TxOnly)
#define __HAL_SPIM_TMODE_Rx_ONLY(__HANDLE__)                            REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_TMOD, SPIM_RxOnly)
#define __HAL_SPIM_TMODE_FLASH_READ(__HANDLE__)                         REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_TMOD, SPIM_Flash_Read)

/* Data Frame Size */
#define __HAL_SPIM_DATA_FRAME_SIZE(__HANDLE__, __SIZE__)                REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_DFS_32, __SIZE__)
#define __HAL_SPIM_DATA_FRAME_SIZE_GET(__HANDLE__)                      (REG_FIELD_RD(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_DFS_32))

/* RxFIFO_FULL_THRESHOLD */
/* TxFIFO_EMPTY_THRESHOLD */
#define __HAL_SPIM_RxFIFO_FULL_THRESHOLD(__HANDLE__, __THRESHOLD__)     (WRITE_REG(__HANDLE__->Instance->RXFTLR, __THRESHOLD__))
#define __HAL_SPIM_TxFIFO_EMPTY_THRESHOLD(__HANDLE__, __THRESHOLD__)    (WRITE_REG(__HANDLE__->Instance->TXFTLR, __THRESHOLD__))

/* Get Rx/Tx FIFO current level */
#define __HAL_SPIM_GET_RxFIFO_LEVEL(__HANDLE__)                         (READ_REG(__HANDLE__->Instance->RXFLR))
#define __HAL_SPIM_GET_TxFIFO_LEVEL(__HANDLE__)                         (READ_REG(__HANDLE__->Instance->RXFLR))

/* DMA Enable/Disable, level */
#define __HAL_SPIM_DMA_RX_LEVEL(__HANDLE__, __LEVEL__)                  (WRITE_REG(__HANDLE__->Instance->DMARDLR, __LEVEL__))
#define __HAL_SPIM_DMA_TX_LEVEL(__HANDLE__, __LEVEL__)                  (WRITE_REG(__HANDLE__->Instance->DMATDLR, __LEVEL__))

/* SPI busy status */
#define __HAL_SPIM_IS_BUSY(__HANDLE__)                                  (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_BUSY))

/* Tx/Rx FIFO status */
#define __HAL_SPIM_IS_RxFIFO_EMPTY(__HANDLE__)                          (0 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_RFNE))
#define __HAL_SPIM_IS_RxFIFO_NOT_EMPTY(__HANDLE__)                      (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_RFNE))
#define __HAL_SPIM_IS_RxFIFO_FULL(__HANDLE__)                           (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_RFF))
#define __HAL_SPIM_IS_TxFIFO_EMPTY(__HANDLE__)                          (1 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_TFE))
#define __HAL_SPIM_IS_TxFIFO_FULL(__HANDLE__)                           (0 == REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_TFE))

/* Tx/Rx FIFO interrupt */
#define __HAL_SPIM_TxFIFO_EMPTY_INT_ENABLE(__HANDLE__)                  REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIM_IMR_TXEIM, 1)
#define __HAL_SPIM_RxFIFO_FULL_INT_ENABLE(__HANDLE__)                   REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIM_IMR_RXFIM, 1)

#define __HAL_SPIM_TxFIFO_EMPTY_INT_DISABLE(__HANDLE__)                 REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIM_IMR_TXEIM, 0)
#define __HAL_SPIM_RxFIFO_FULL_INT_DISABLE(__HANDLE__)                  REG_FIELD_WR(__HANDLE__->Instance->IMR, SPIM_IMR_RXFIM, 0)

#define __HAL_SPIM_TxFIFO_EMPTY_INT_STATUS(__HANDLE__)                  (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_ITXEIS))
#define __HAL_SPIM_RxFIFO_FULL_INT_STATUS(__HANDLE__)                   (REG_FIELD_RD(__HANDLE__->Instance->SR, SPIM_SR_IRXFIS))

/* SPI Master CS Toggle Enable */
#define __HAL_SPIM_CS_TOGGLE_ENABLE(__HANDLE__)                         REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_SSTE, 1)
#define __HAL_SPIM_CS_TOGGLE_DISABLE(__HANDLE__)                        REG_FIELD_WR(__HANDLE__->Instance->CTRLR0, SPIM_CTRLR0_SSTE, 0)

static void SPIM_Tx_ISR(TS_HAL_SPIM_HANDLE_ts *hspim);
static void SPIM_Rx_ISR(TS_HAL_SPIM_HANDLE_ts *hspim);
static void SPIM_Close_ISR(TS_HAL_SPIM_HANDLE_ts *hspim);

__WEAK void ts800x_HAL_SpiM_MSP_Init(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspim);
    /* NOTE: This function should not be modified, when the callback is needed,
             the ts800x_HAL_SpiM_MSP_Init could be implemented in the user file
     */
}

__WEAK void ts800x_HAL_SpiM_MSP_DeInit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hspim);
    /* NOTE: This function should not be modified, when the callback is needed,
             the ts800x_HAL_SpiM_MSP_DeInit could be implemented in the user file
     */
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_Init(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    ts800x_HAL_SpiM_MSP_Init(hspim);
    /*----------------------- SPIx CR1 & CR2 Configuration ---------------------*/
    CLEAR_REG(hspim->Instance->SSIENR);
    MODIFY_REG(hspim->Instance->CTRLR0,
               (SPIM_CTRLR0_SCPOL_Msk | SPIM_CTRLR0_SCPH_Msk | SPIM_CTRLR0_DFS_Msk),
               (hspim->Init.CLKPolarity | hspim->Init.CLKPhase | hspim->Init.DataSize));
    WRITE_REG(hspim->Instance->BAUDR,hspim->Init.BaudRatePrescaler);
    CLEAR_BIT(hspim->Instance->IMR, SPIM_IMR_TXEIM_Msk|SPIM_IMR_RXFIM_Msk);
    CLEAR_BIT(hspim->Instance->CTRLR0, SPIM_CTRLR0_SSTE_Msk);
    WRITE_REG(hspim->Instance->TXFTLR, 20);
    WRITE_REG(hspim->Instance->RXFTLR, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);

    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_DeInit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    CLEAR_REG(hspim->Instance->SSIENR);
    ts800x_HAL_SpiM_MSP_DeInit(hspim);
    return HAL_OK;
}

static void tx_para_init(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint16_t Size)
{
    hspim->Tx_Env.Interrupt.pBuffPtr = (uint8_t *)pTxData;
    hspim->Tx_Env.Interrupt.Count = Size;
}

static void rx_para_init(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pRxData, uint16_t Size)
{
    hspim->Rx_Env.Interrupt.pBuffPtr = (uint8_t *)pRxData;
    hspim->Rx_Env.Interrupt.Count = Size;
}

static void spi_tx_load_data_8bit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    *((uint8_t *)&hspim->Instance->DR16) = *((uint8_t *)hspim->Tx_Env.Interrupt.pBuffPtr);
    hspim->Tx_Env.Interrupt.pBuffPtr += sizeof(uint8_t);
    hspim->Tx_Env.Interrupt.Count--;
}

static void spi_tx_load_data_16bit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    hspim->Instance->DR16 = hspim->Tx_Env.Interrupt.pBuffPtr[1] << 8 | hspim->Tx_Env.Interrupt.pBuffPtr[0];
    hspim->Tx_Env.Interrupt.pBuffPtr += sizeof(uint16_t);
    hspim->Tx_Env.Interrupt.Count--;
}

static void spi_rx_load_data_8bit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    *((uint8_t *)hspim->Rx_Env.Interrupt.pBuffPtr) = hspim->Instance->DR16;
    hspim->Rx_Env.Interrupt.pBuffPtr += sizeof(uint8_t);
    hspim->Rx_Env.Interrupt.Count--;
}

static void spi_rx_load_data_16bit(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    *((uint16_t *)hspim->Rx_Env.Interrupt.pBuffPtr) = (uint16_t)hspim->Instance->DR16;
    hspim->Rx_Env.Interrupt.pBuffPtr += sizeof(uint16_t);
    hspim->Rx_Env.Interrupt.Count--;
}

static void pre_load_data(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    uint16_t i = hspim->Tx_Env.Interrupt.Count > __HAL_SPIM_FIFO_DEPTH ? __HAL_SPIM_FIFO_DEPTH : hspim->Tx_Env.Interrupt.Count;
    while (i--)
    {
        hspim->Tx_Env.Interrupt.transfer_Fun(hspim);
    }
}

static void spi_disable(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    while (1U == REG_FIELD_RD(hspim->Instance->SR, SPIM_SR_BUSY));
    CLEAR_BIT(hspim->Instance->SSIENR,SPIM_SSIENR_SSI_EN_Msk);
    CLEAR_REG(hspim->Instance->SER);
}

static void load_tx_dummy_data(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    *((uint8_t *)&hspim->Instance->DR16) = 0;
    hspim->Tx_Env.Interrupt.Count--;
}

static void load_rx_dummy_data(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    hspim->Instance->DR16;
    hspim->Rx_Env.Interrupt.Count--;
}

static void spi_config(TS_HAL_SPIM_HANDLE_ts *hspim, bool itmode)
{
    if (SPIM_DATASIZE_8BIT < hspim->Init.DataSize)
    {
        hspim->Tx_Env.Interrupt.transfer_Fun = hspim->Tx_Env.Interrupt.pBuffPtr ? spi_tx_load_data_16bit : load_tx_dummy_data;
        hspim->Rx_Env.Interrupt.transfer_Fun = hspim->Rx_Env.Interrupt.pBuffPtr ? spi_rx_load_data_16bit : load_rx_dummy_data;
    }
    else // 8 Bit Mode
    {
        hspim->Tx_Env.Interrupt.transfer_Fun = hspim->Tx_Env.Interrupt.pBuffPtr ? spi_tx_load_data_8bit : load_tx_dummy_data;
        hspim->Rx_Env.Interrupt.transfer_Fun = hspim->Rx_Env.Interrupt.pBuffPtr ? spi_rx_load_data_8bit : load_rx_dummy_data;
    }
    pre_load_data(hspim);
    if (itmode)
    {
        SET_BIT(hspim->Instance->IMR, SPIM_IMR_TXEIM_Msk | SPIM_IMR_RXFIM_Msk);
    }
}

static HAL_ACT_STATE_te spi_data_transfer(TS_HAL_SPIM_HANDLE_ts *hspim, uint32_t Timeout)
{
    uint32_t end_tick = ts800x_HAL_SysTick_Get() + Timeout;
    uint32_t txallowed = 0U;
    while ((0U < hspim->Tx_Env.Interrupt.Count) || (0U < hspim->Rx_Env.Interrupt.Count))
    {
        if (false == __HAL_SPIM_IS_TxFIFO_FULL(hspim) && (0U < hspim->Tx_Env.Interrupt.Count) && (1U == txallowed))
        {
            hspim->Tx_Env.Interrupt.transfer_Fun(hspim);
            /* Next Data is a reception (Rx). Tx not allowed */
            txallowed = 0U;
        }
        if ((false == __HAL_SPIM_IS_RxFIFO_EMPTY(hspim)) && (0U < hspim->Rx_Env.Interrupt.Count))
        {
            hspim->Rx_Env.Interrupt.transfer_Fun(hspim);
            /* Next Data is a Transmission (Tx). Tx is allowed */
            txallowed = 1U;
        }
        if ((0 < ts800x_HAL_SysTick_TimeTick_Diff(ts800x_HAL_SysTick_Get(), end_tick)))
        {
            return HAL_TIMEOUT;
        }
    }

    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_Transmit(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint16_t Size, uint32_t Timeout)
{
    HAL_ACT_STATE_te hal_status = HAL_OK;
    CLEAR_REG(hspim->Instance->SSIENR);
    REG_FIELD_WR(hspim->Instance->CTRLR0, SPIM_CTRLR0_TMOD, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    WRITE_REG(hspim->Instance->SER, SPIM_SER_SER_Msk);
    tx_para_init(hspim, pTxData, Size);
    rx_para_init(hspim, NULL, Size);
    spi_config(hspim, false);
    spi_data_transfer(hspim, Timeout);
    while(__HAL_SPIM_IS_BUSY(hspim));
    spi_disable(hspim);
    return hal_status;
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_Receive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
{
    HAL_ACT_STATE_te hal_status = HAL_OK;
    uint32_t txallowed = 0U;
    CLEAR_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    REG_FIELD_WR(hspim->Instance->CTRLR0, SPIM_CTRLR0_TMOD, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    WRITE_REG(hspim->Instance->SER, SPIM_SER_SER_Msk);
    tx_para_init(hspim, NULL, Size);
    rx_para_init(hspim, pRxData, Size);
    spi_config(hspim, false);
    spi_data_transfer(hspim,Timeout);
    while(__HAL_SPIM_IS_BUSY(hspim));
    spi_disable(hspim);
    return hal_status;
}


HAL_ACT_STATE_te ts800x_HAL_SpiM_TransmitReceive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size, uint32_t Timeout)
{
    uint32_t txallowed = 0U;
    HAL_ACT_STATE_te hal_status = HAL_OK;
    CLEAR_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    REG_FIELD_WR(hspim->Instance->CTRLR0, SPIM_CTRLR0_TMOD, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    WRITE_REG(hspim->Instance->SER, SPIM_SER_SER_Msk);
    tx_para_init(hspim, pTxData, Size);
    rx_para_init(hspim, pRxData, Size);
    spi_config(hspim, false);
    spi_data_transfer(hspim, Timeout);
    while(__HAL_SPIM_IS_BUSY(hspim));
    spi_disable(hspim);
    return hal_status;
}

__WEAK void ts800x_HAL_SpiM_CpltCB(TS_HAL_SPIM_HANDLE_ts *hspim) {}

static void SPIM_Tx_ISR(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    while ((false == __HAL_SPIM_IS_TxFIFO_FULL(hspim)) && (0U < hspim->Tx_Env.Interrupt.Count))
    {
        hspim->Tx_Env.Interrupt.transfer_Fun(hspim);
    }
    if (0U == hspim->Tx_Env.Interrupt.Count)
    {
        CLEAR_BIT(hspim->Instance->IMR,SPIM_IMR_TXEIM_Msk);
    }
}

static void SPIM_Close_ISR(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    if (0U == hspim->Rx_Env.Interrupt.Count)
    {
        CLEAR_BIT(hspim->Instance->IMR, SPIM_IMR_RXFIM_Msk);
        spi_disable(hspim);
        ts800x_HAL_SpiM_CpltCB(hspim);
    }
}

static void SPIM_Rx_ISR(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    while ((false == __HAL_SPIM_IS_RxFIFO_EMPTY(hspim)) && (0U < hspim->Rx_Env.Interrupt.Count))
    {
        hspim->Rx_Env.Interrupt.transfer_Fun(hspim);
    }
    SPIM_Close_ISR(hspim);
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_IT_Transmit(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pTxData, uint16_t Size)
{
    CLEAR_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    REG_FIELD_WR(hspim->Instance->CTRLR0, SPIM_CTRLR0_TMOD, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    WRITE_REG(hspim->Instance->SER, SPIM_SER_SER_Msk);
    tx_para_init(hspim, pTxData, Size);
    rx_para_init(hspim, NULL, Size);
    spi_config(hspim, true);
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_SpiM_IT_Receive(TS_HAL_SPIM_HANDLE_ts *hspim, uint8_t *pRxData, uint16_t Size)
{
    CLEAR_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    REG_FIELD_WR(hspim->Instance->CTRLR0, SPIM_CTRLR0_TMOD, 0);
    SET_BIT(hspim->Instance->SSIENR, SPIM_SSIENR_SSI_EN_Msk);
    WRITE_REG(hspim->Instance->SER, SPIM_SER_SER_Msk);
    tx_para_init(hspim, NULL, Size);
    rx_para_init(hspim, pRxData, Size);
    spi_config(hspim, true);
    return HAL_OK;
}

void ts800x_HAL_SpiM_IRQHandler(TS_HAL_SPIM_HANDLE_ts *hspim)
{
    /* SPI in mode Receiver ----------------------------------------------------*/
    if (1U == REG_FIELD_RD(hspim->Instance->ISR, SPIM_ISR_RXFIS))
    {
        SPIM_Rx_ISR(hspim);
        // READ_REG(hspim->Instance->ICR);
    }

    /* SPI in mode Transmitter -------------------------------------------------*/
    if (1U == REG_FIELD_RD(hspim->Instance->ISR, SPIM_ISR_TXEIS))
    {
        SPIM_Tx_ISR(hspim);
        // READ_REG(hspim->Instance->ICR);
    }

    /* SPI in Error Treatment --------------------------------------------------*/
    if (1U == REG_FIELD_RD(hspim->Instance->ISR, SPIM_ISR_RXOIS))
    {
        LOG_E("rx fifo overrun error");
        while(1);
    }
    if (1U == REG_FIELD_RD(hspim->Instance->ISR, SPIM_ISR_TXOIS))
    {
        LOG_E("tx fifo overrun error");
        while(1);
    }
}
