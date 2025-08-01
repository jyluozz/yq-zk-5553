/*****************************************************************************************
 * @Author:
 * @Date: 2024-03-01 17:28:57
 * @LastEditors: Cedric Kong
 * @LastEditTime: 2024-03-05 15:06:48
 * @FilePath: ts800x_hal_i2c.c
 * @Description: 请填写文件说明
 * @Copyright: © 2021-2024 OmniLinkTek, All Rights Reserved.
 ****************************************************************************************/

#include <stdint.h>
#include "ts800x_hal_i2c.h"
#include "log.h"

#define TS_I2C_BASE                 ((uint32_t *)I2C_BASE) // 0x41005000

#define I2C_FIFO_DEPTH              5
#define I2C_TIMEOUT_FLAG            35U             /*!< Timeout 35 ms             */
#define I2C_TIMEOUT_BUSY_FLAG       25U             /*!< Timeout 25 ms             */

#define HAL_I2C_ERROR_NONE          0x00000000U     /*!< No error              */
#define HAL_I2C_ERROR_BERR          0x00000001U     /*!< BERR error            */
#define HAL_I2C_ERROR_ARLO          0x00000002U     /*!< ARLO error            */
#define HAL_I2C_ERROR_NACKF         0x00000004U     /*!< NACK error            */
#define HAL_I2C_ERROR_OVR           0x00000008U     /*!< OVR error             */
#define HAL_I2C_ERROR_DMA           0x00000010U     /*!< DMA transfer error    */
#define HAL_I2C_ERROR_TIMEOUT       0x00000020U     /*!< Timeout Error         */
#define HAL_I2C_ERROR_SIZE          0x00000040U     /*!< Size Management error */
#define HAL_I2C_ERROR_DMA_PARAM     0x00000080U     /*!< DMA Parameter Error   */

#define I2C_PIN_NUM                 2

#define I2C_TX_FIFO_DEPTH           5
#define I2C_TX_FIFO_DEPTH_IT        1

#define I2C_FLAG_BUSY               I2C_IC_STATE_ACTIVITY_Msk
#define I2C_FLAG_TXFIFO_NOTFULL     I2C_IC_STATE_TFNF_Msk
#define I2C_FLAG_TXFIFO_EMPTY       I2C_IC_STATE_TFE_Msk
#define I2C_FLAG_RXFIFO_NOTEMPTY    I2C_IC_STATE_RFNE_Msk
#define I2C_FLAG_RXFIFO_NOTFULL     I2C_IC_STATE_RFNE_Msk
#define I2C_FLAG_MASTER_BUSY        I2C_IC_STATE_MST_ACTIVITY_Msk
#define I2C_FLAG_SLAVE_BUSY         I2C_IC_STATE_SLV_ACTIVITY_Msk

#define __HAL_I2C_ENABLE(__HANDLE__)                        SET_BIT((__HANDLE__)->Instance->ENABLE, I2C_IC_ENABLE_IC_ENABLE_Msk)
#define __HAL_I2C_DISABLE(__HANDLE__)                       CLEAR_BIT((__HANDLE__)->Instance->ENABLE, I2C_IC_ENABLE_IC_ENABLE_Msk)

#define __HAL_I2C_CLR_TXDR(__HANDLE__)                      (((__HANDLE__)->Instance->STATUS) |= I2C_IC_STATE_TFNF_Pos)
#define __HAL_I2C_CLEAR_IF(__HANDLE__, __FLAG__)            SET_BIT((__HANDLE__)->Instance->ICR, (__FLAG__))

/* get I2C Status */
#define __HAL_I2C_GET_FLAG(__HANDLE__, __FLAG__)            (((((__HANDLE__)->Instance->STATUS) & (__FLAG__)) == (__FLAG__)) ? SET : RESET)
#define __HAL_I2C_GET_IT_RIF(__HANDLE__, __INTERRUPT__)     ((((__HANDLE__)->Instance->RAW_INT_STAT & (__INTERRUPT__)) == (__INTERRUPT__)) ? SET : RESET)
#define __I2C_IS_BUSY(__HANDLE__)                           (__HANDLE__->Instance->STATUS & 0x01)
#define __I2C_IS_MASTER_BUSY(__HANDLE__)                    (__HANDLE__->Instance->STATUS & 0x20)
#define __I2C_IS_SLAVE_BUSY(__HANDLE__)                     (__HANDLE__->Instance->STATUS & 0x40)
#define __I2C_IS_TxFIFO_FULL(__HANDLE__)                    (0 == (__HANDLE__->Instance->STATUS & 0x02))
#define __I2C_IS_TxFIFO_EMPTY(__HANDLE__)                   (__HANDLE__->Instance->STATUS & 0x04)
#define __I2C_IS_RxFIFO_FULL(__HANDLE__)                    (__HANDLE__->Instance->STATUS & 0x10)
#define __I2C_IS_RxFIFO_EMPTY(__HANDLE__)                   (0 == (__HANDLE__->Instance->STATUS & 0x08))

/* RxFIFO/TxFIFO Threshold level */
#define __I2C_RxFIFO_THRESHOLD_LEVEL(__HANDLE__, __LEVEL__) (__HANDLE__->Instance->RX_TL = __LEVEL__)
#define __I2C_TxFIFO_THRESHOLD_LEVEL(__HANDLE__, __LEVEL__) (__HANDLE__->Instance->TX_TL = __LEVEL__)

#define __I2C_TX_FIFO_NOT_FULL_IT(__HANDLE__)               (I2C_TX_FIFO_DEPTH_IT > REG_FIELD_RD((__HANDLE__)->Instance->TXFLR, I2C_IC_TXFLR_TXFLR))
#define __I2C_TX_FIFO_NOT_FULL(__HANDLE__)                  (I2C_TX_FIFO_DEPTH > REG_FIELD_RD((__HANDLE__)->Instance->TXFLR, I2C_IC_TXFLR_TXFLR))
#define __I2C_RX_FIFO_NOT_EMPTY(__HANDLE__)                 (0 < REG_FIELD_RD((__HANDLE__)->Instance->RXFLR, I2C_IC_RXFLR_RXFLR))

// TODO: TIMER_VAL ?
#define CURR_TIMER_VAL (*((volatile uint32_t *)0x42000104))

static HAL_ACT_STATE_te I2C_WaitOnFlagUntilTimeout(TS_HAL_I2C_HANDLE_ts *hi2c, uint32_t Flag, FLAG_STATE_te Status, uint32_t Timeout, uint32_t Tickstart);

static void I2C_Init_Enable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index);
static void I2C_Init_Disable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index);
static bool I2C_Init_IsEnable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index);
static bool I2C_Get_Init_State(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index);
static void I2C_Clr_Init_State(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index);

static void I2C_speed_config_calc_master_dft(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    uint32_t speed_array[I2C_SPEED_MAX] = {100 * 1000, 400 * 1000, 1000 * 1000};

    /* HCNT\LCNT
    100K (24M/100K-8)/2 =116
    400K (24M/400K-8)/2 =26
    1M   (24M/1M-8)/2 =8
    HCNT>6 LCNT>8
    */
    uint16_t speed_config = (SDK_HCLK_MHZ / speed_array[hi2c->Init.ClockSpeed] - 8) / 2;

    switch (hi2c->Init.ClockSpeed) {
        case I2C_SPEED_NORMAL_100K: {
            hi2c->Instance->CON |= (1 << 1);
            hi2c->Instance->SS_SCL_HCNT = speed_config;
            hi2c->Instance->SS_SCL_LCNT = speed_config;
            break;
        }
        case I2C_SPEED_FAST_400K: {
            hi2c->Instance->CON |= (2 << 1);
            hi2c->Instance->FS_SCL_HCNT = speed_config;
            hi2c->Instance->FS_SCL_LCNT = speed_config;
            break;
        }
        case I2C_SPEED_FAST_ULTRA_1M: {
            hi2c->Instance->CON |= (3 << 1);
            hi2c->Instance->HS_SCL_HCNT = speed_config;
            hi2c->Instance->HS_SCL_LCNT = speed_config;
            break;
        }
    }
}

static void HAL_I2C_hw_Init(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    __HAL_I2C_DISABLE(hi2c);

    hi2c->Instance->CON = FIELD_BUILD(I2C_IC_CON_IC_SLAVE_DISABLE, hi2c->Init.I2C_Mode) |
                          FIELD_BUILD(I2C_IC_CON_IC_RESTART_EN, ENABLE) |
                          (hi2c->Init.AddressingMode << (I2C_IC_CON_IC_10BITADDR_SLAVE_Pos + hi2c->Init.I2C_Mode)) |
                          FIELD_BUILD(I2C_IC_CON_SPEED, hi2c->Init.ClockSpeed+1) |
                          FIELD_BUILD(I2C_IC_CON_MASTER_MODE, hi2c->Init.I2C_Mode);

    hi2c->Instance->RX_TL = I2C_FIFO_DEPTH;
    hi2c->Instance->TX_TL = I2C_FIFO_DEPTH;

    /* Master */
    if (I2C_MODE_MASTER & hi2c->Init.I2C_Mode)
    {
        hi2c->Instance->TAR = hi2c->Init.OwnAddress1;
        I2C_speed_config_calc_master_dft(hi2c);
    }
    /* Slave */
    else
    {
        hi2c->Instance->SAR = hi2c->Init.OwnAddress1;
    }

    /* Disable all interrupt */
    hi2c->Instance->INT_MASK = 0;

    __HAL_I2C_ENABLE(hi2c);
}

HAL_ACT_STATE_te ts800x_HAL_I2C_Init(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    if (NULL == hi2c)
    {
        return HAL_ERROR;
    }

    hi2c->State = HAL_I2C_STATE_BUSY;
    HAL_I2C_hw_Init(hi2c);

    hi2c->ErrorCode = HAL_I2C_ERROR_NONE;
    hi2c->State = HAL_I2C_STATE_READY;
    hi2c->Mode = HAL_I2C_MODE_NONE;
    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_I2C_DeInit(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    if (NULL == hi2c)
    {
        return HAL_ERROR;
    }

    hi2c->State = HAL_I2C_STATE_BUSY;
    __HAL_I2C_DISABLE(hi2c);

    // HAL_I2C_MSP_DeInit(hi2c);
    // HAL_I2C_MSP_Idle_Set(hi2c);

    hi2c->ErrorCode = HAL_I2C_ERROR_NONE;
    hi2c->State = HAL_I2C_STATE_RESET;
    hi2c->Mode = HAL_I2C_MODE_NONE;

    return HAL_OK;
}

/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Transmit
 *
 * @brief   master send an amount of data in blocking mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Transmit(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Tx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        /*config address*/
        __HAL_I2C_DISABLE(hi2c);
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_BUSY;
        }
        hi2c->Instance->TAR = DevAddress;
        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_TX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->TXferCount = Size;
        hi2c->XferSize = hi2c->TXferCount;

        while (hi2c->TXferCount - 1)
        {
            if (false == __I2C_IS_TxFIFO_FULL(hi2c))
            {
                hi2c->Instance->DATA_CMD = *pData++;
                hi2c->TXferCount--;
            }

            if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
            {
                I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

                __HAL_I2C_DISABLE(hi2c);

                return HAL_ERROR;
            }
        }

        /* Last byte with stop */
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_NOTFULL, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }
        hi2c->Instance->DATA_CMD = *pData++ | CMD_STOP;
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_EMPTY, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }

        if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

            __HAL_I2C_DISABLE(hi2c);

            return HAL_ERROR;
        }
        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return  HAL_OK;
        // return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Receive
 *
 * @brief   master receive an amount of data in blocking mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Receive(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Rx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        __HAL_I2C_DISABLE(hi2c);
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_BUSY;
        }
        hi2c->Instance->TAR = DevAddress;
        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_RX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->TXferCount = Size;
        hi2c->RXferCount = Size;
        hi2c->XferSize = hi2c->RXferCount;

        while (hi2c->TXferCount - 1)
        {

            if (!__I2C_IS_TxFIFO_FULL(hi2c))
            {
                hi2c->Instance->DATA_CMD = CMD_READ;
                hi2c->TXferCount--;
            }

            if (!__I2C_IS_RxFIFO_EMPTY(hi2c))
            {
                *pData++ = hi2c->Instance->DATA_CMD & 0xFF;
                hi2c->RXferCount--;
            }
        }
        /* Last byte with stop */
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_NOTFULL, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }
        hi2c->Instance->DATA_CMD = CMD_READ | CMD_STOP;

        while (hi2c->RXferCount)
        {
            if (false == __I2C_IS_RxFIFO_EMPTY(hi2c))
            {
                *pData++ = hi2c->Instance->DATA_CMD & 0xFF;
                hi2c->RXferCount--;
            }

            if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
            {
                I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

                __HAL_I2C_DISABLE(hi2c);

                return HAL_ERROR;
            }
        }
        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return  HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}



/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Transmit_IT
 *
 * @brief   master send an amount of data in interrupt mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Transmit_IT(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return HAL_ERROR;
        }

        /*config address*/
        __HAL_I2C_DISABLE(hi2c);
        hi2c->Instance->TAR = DevAddress;
        __I2C_TxFIFO_THRESHOLD_LEVEL(hi2c, 16);
        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_TX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->TXferCount = 0;
        hi2c->XferSize = Size-1;

        /* Clear TXFIFO */
        I2C_Clr_Init_State(hi2c, INT_TX_ABRT);
        I2C_Clr_Init_State(hi2c, INT_TX_EMPTY);
        I2C_Init_Enable(hi2c, INT_TX_ABRT);

        while (false == __I2C_IS_TxFIFO_FULL(hi2c))
        {
            if (hi2c->TXferCount < hi2c->XferSize)
            {
                hi2c->Instance->DATA_CMD = hi2c->pBuffPtr[hi2c->TXferCount++];
            }
            else
            {
                hi2c->Instance->DATA_CMD = hi2c->pBuffPtr[hi2c->TXferCount++] | CMD_STOP;
                I2C_Init_Enable(hi2c, INT_STOP_DET);
                return HAL_OK;
            }
        }
        while (__I2C_IS_TxFIFO_FULL(hi2c));

        I2C_Init_Enable(hi2c, INT_TX_EMPTY);

        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Receive
 *
 * @brief   master send an amount of data in blocking mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Receive_IT(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size)
{
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return HAL_ERROR;
        }
        __HAL_I2C_DISABLE(hi2c);
        hi2c->Instance->TAR = DevAddress;
        __I2C_RxFIFO_THRESHOLD_LEVEL(hi2c, 0);
        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_RX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->TXferCount = 0;
        hi2c->RXferCount = 0;
        hi2c->XferSize = Size;

        I2C_Clr_Init_State(hi2c, INT_TX_ABRT);
        I2C_Clr_Init_State(hi2c, INT_RX_FULL);

        while (false == __I2C_IS_TxFIFO_FULL(hi2c))
        {
            if (hi2c->TXferCount < hi2c->XferSize - 1)
            {
                hi2c->Instance->DATA_CMD = CMD_READ;
                hi2c->TXferCount++;
            }
            else
            {
                hi2c->Instance->DATA_CMD = CMD_READ | CMD_STOP;
                break;
            }
        }
        I2C_Init_Enable(hi2c, INT_TX_ABRT);
        I2C_Init_Enable(hi2c, INT_RX_FULL);
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Transmit
 *
 * @brief   master send an amount of data in blocking mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Slave_Transmit(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Tx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_TX;
        hi2c->Mode = HAL_I2C_MODE_SLAVE;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->TXferCount = Size;
        hi2c->XferSize = hi2c->TXferCount;

        while(!(I2C_Get_Init_State(hi2c, INT_RD_REQ)));
        I2C_Clr_Init_State(hi2c, INT_RD_REQ);

        while (hi2c->TXferCount)
        {
            if (false == __I2C_IS_TxFIFO_FULL(hi2c))
            {
                hi2c->Instance->DATA_CMD = *pData++;
                hi2c->TXferCount--;
            }
            if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
            {
                I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

                __HAL_I2C_DISABLE(hi2c);

                return HAL_ERROR;
            }
        }

        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_EMPTY, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }

        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return  HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}
/************************************************************************************
 * @fn      ts800x_HAL_I2C_Master_Receive
 *
 * @brief   master receive an amount of data in blocking mode.
 *
 * @param   hi2c: I2C handle.
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Slave_Receive(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Rx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        __HAL_I2C_ENABLE(hi2c);
        hi2c->State = HAL_I2C_STATE_BUSY_RX;
        hi2c->Mode = HAL_I2C_MODE_SLAVE;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->RXferCount = Size;
        hi2c->XferSize = hi2c->RXferCount;

        while (hi2c->RXferCount)
        {
            if (false == __I2C_IS_RxFIFO_EMPTY(hi2c))
            {
                *hi2c->pBuffPtr++ = hi2c->Instance->DATA_CMD & 0xFF;
                hi2c->RXferCount--;
            }
        }

        if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_ABRT);
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }

        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return  HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

/************************************************************************************
 * @fn      i2c_memory_is_busy
 *
 * @brief   i2c memory is busy.
 */
bool i2c_memory_is_busy(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress)
{
    /*config devaddress*/
    __HAL_I2C_DISABLE(hi2c);
    hi2c->Instance->TAR = DevAddress;
    __HAL_I2C_ENABLE(hi2c);

    hi2c->Instance->DATA_CMD = 0x00;
    hi2c->Instance->DATA_CMD = 0x00 | CMD_STOP;

    while (false == __I2C_IS_TxFIFO_EMPTY(hi2c));

    /* DevAddress NACK */
    if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
    {
        I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

        __HAL_I2C_DISABLE(hi2c);

        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief   i2c master，To device address(DevAddress), specified memory address(MemAddress), Write data in bytes of length Size
 * @param   [in] hi2c: Indicates the configuration information for i2c.Contains the base address of the i2c register
 *          DevAddress: Slave device address
 *          MemAddress: Memory address
 *          MemAddSize: Number of bytes occupied by the memory address
 *          [in] pData: A value that points to the memory address written to
 *          Size: Number of bytes
 *          Timeout: Timeout period of a Write operation, in ms
 * @return
 *          HAL_TIMEOUT:Write timeout
 *          HAL_BUSY:The i2c bus is busy
 *          HAL_ERROR:Bus error
 *          HAL_OK:Write successful
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Mem_Write(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint16_t MemAddress,uint16_t MemAddSize,uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Tx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        /*config devaddress*/
        __HAL_I2C_DISABLE(hi2c);
        hi2c->Instance->TAR = DevAddress;
        __HAL_I2C_ENABLE(hi2c);

        hi2c->State = HAL_I2C_STATE_BUSY_TX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->RXferCount = Size;
        hi2c->TXferCount = Size;
        hi2c->XferSize = hi2c->RXferCount;

        /*config memaddress*/
        if(MemAddSize == I2C_MEMADD_SIZE_8BIT)
        {
            hi2c->Instance->DATA_CMD = MemAddress & 0xFF;
        }
        else if(MemAddSize == I2C_MEMADD_SIZE_16BIT)
        {
            hi2c->Instance->DATA_CMD = (MemAddress >> 8) & 0xFF;
            hi2c->Instance->DATA_CMD = MemAddress & 0xFF;
        }
        else
        {
            return HAL_ERROR;
        }

        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_EMPTY, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }

        /* DevAddress NACK */
        if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

            __HAL_I2C_DISABLE(hi2c);

            return HAL_ERROR;
        }

        /*send date*/
        while (hi2c->TXferCount - 1)
        {
            if (false == __I2C_IS_TxFIFO_FULL(hi2c))
            {
                hi2c->Instance->DATA_CMD = *pData++;
                hi2c->TXferCount--;
            }

            if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
            {
                I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

                __HAL_I2C_DISABLE(hi2c);

                return HAL_ERROR;
            }
        }

        /* Last byte with stop */
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_NOTFULL, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }
        hi2c->Instance->DATA_CMD = *pData++ | CMD_STOP;
        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_BUSY;
        }
        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

/**
 * @brief   i2c master，Read device address(DevAddress)，specified memory address(MemAddress),
 *          The length is Size bytes of data into the memory that pData points to。
 * @param   [in] hi2c:  Indicates the configuration information for i2c.Contains the base address of the i2c register
 *          DevAddress: Slave device address
 *          MemAddress: Memory address
 *          MemAddSize: Number of bytes occupied by the memory address
 *          [out] pData: Refers to the read memory address value
 *          Size: The number of bytes read
 *          Timeout: Timeout period of a read operation, in ms
 * @return
  *         HAL_TIMEOUT:Read timeout
 *          HAL_BUSY:The i2c bus is busy
 *          HAL_ERROR:Bus error
 *          HAL_OK:Read successful
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Mem_Read(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint16_t MemAddress,uint16_t MemAddSize,uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();
    uint8_t rxsize = Size;

    /* Check that a Rx process is not already ongoing */
    if (HAL_I2C_STATE_READY == hi2c->State)
    {
        if ((NULL == pData) || (0 == Size) || (0 == Timeout))
        {
            return HAL_ERROR;
        }

        /*config devaddress*/
        __HAL_I2C_DISABLE(hi2c);
        hi2c->Instance->TAR = DevAddress;
        __HAL_I2C_ENABLE(hi2c);
        hi2c->State = HAL_I2C_STATE_BUSY_RX;
        hi2c->Mode = HAL_I2C_MODE_MASTER;
        hi2c->ErrorCode = HAL_I2C_ERROR_NONE;

        hi2c->pBuffPtr = pData;
        hi2c->RXferCount = Size;
        hi2c->TXferCount = Size;
        hi2c->XferSize = hi2c->RXferCount;

        /*config memaddress*/
        if(I2C_MEMADD_SIZE_8BIT == MemAddSize)
        {
            hi2c->Instance->DATA_CMD = MemAddress & 0xFF;
        }
        else if(I2C_MEMADD_SIZE_16BIT == MemAddSize)
        {
            hi2c->Instance->DATA_CMD = (MemAddress >> 8) & 0xFF;
            hi2c->Instance->DATA_CMD = MemAddress & 0xFF;
        }
        else
        {
            return HAL_ERROR;
        }

        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_EMPTY, RESET, Timeout, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_ERROR;
        }

        /* DevAddress NACK */
        if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

            __HAL_I2C_DISABLE(hi2c);

            return HAL_ERROR;
        }

        if (hi2c->TXferCount > 1)
        {
            hi2c->Instance->DATA_CMD = CMD_RESTART | CMD_READ;

            while (hi2c->TXferCount - 2)
            {
                if (!__I2C_IS_TxFIFO_FULL(hi2c))
                {
                    hi2c->Instance->DATA_CMD = CMD_READ;
                    hi2c->TXferCount --;
                }

                while (!__I2C_IS_RxFIFO_EMPTY(hi2c))
                {
                    *hi2c->pBuffPtr++ = hi2c->Instance->DATA_CMD & 0xFF;
                    hi2c->RXferCount--;
                }

                if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
                {
                    I2C_Clr_Init_State(hi2c, INT_TX_ABRT);
                    __HAL_I2C_DISABLE(hi2c);
                    return HAL_ERROR;
                }
            }

            /* Last byte with stop */
            if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_TXFIFO_NOTFULL, RESET, Timeout, tickstart))
            {
                __HAL_I2C_DISABLE(hi2c);
                return HAL_ERROR;
            }
            hi2c->Instance->DATA_CMD = CMD_READ | CMD_STOP;
        }
        else
        {
            hi2c->Instance->DATA_CMD = CMD_RESTART | CMD_READ | CMD_STOP;
        }

        while (hi2c->RXferCount)
        {
            if (!__I2C_IS_RxFIFO_EMPTY(hi2c))
            {
                *hi2c->pBuffPtr++ = hi2c->Instance->DATA_CMD & 0xFF;
                hi2c->RXferCount --;
            }
        }

        if (HAL_OK != I2C_WaitOnFlagUntilTimeout(hi2c, I2C_FLAG_BUSY, SET, I2C_TIMEOUT_BUSY_FLAG, tickstart))
        {
            __HAL_I2C_DISABLE(hi2c);
            return HAL_BUSY;
        }
        hi2c->State = HAL_I2C_STATE_READY;
        hi2c->Mode = HAL_I2C_MODE_NONE;
        __HAL_I2C_DISABLE(hi2c);
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

static bool I2C_Flag_Poll(va_list va)
{
    TS_HAL_I2C_HANDLE_ts *hi2c = va_arg(va,TS_HAL_I2C_HANDLE_ts *);
    uint32_t flag = va_arg(va,uint32_t);
    uint32_t Status = va_arg(va,uint32_t);
    return __HAL_I2C_GET_FLAG(hi2c, flag) != Status ? true : false;
}

static bool I2C_IT_Source_Poll(va_list va)
{
    TS_HAL_I2C_HANDLE_ts *hi2c = va_arg(va,TS_HAL_I2C_HANDLE_ts *);
    uint32_t itsource = va_arg(va,uint32_t);
    uint32_t Status = va_arg(va,uint32_t);
    return __HAL_I2C_GET_IT_RIF(hi2c, itsource) != Status ? true : false;
}

static HAL_ACT_STATE_te I2C_WaitOnFlagUntilTimeout(TS_HAL_I2C_HANDLE_ts *hi2c, uint32_t Flag, FLAG_STATE_te Status, uint32_t Timeout, uint32_t Tickstart)
{
    uint32_t timeout = Timeout;
    if (Timeout != HAL_MAX_DELAY)
    {
        if(ts800x_HAL_SysTick_Poll_Timeout(Tickstart, timeout, I2C_Flag_Poll, hi2c, Flag,Status))
        {
            hi2c->State             = HAL_I2C_STATE_READY;
            hi2c->Mode              = HAL_I2C_MODE_NONE;
            hi2c->ErrorCode         |= HAL_I2C_ERROR_TIMEOUT;
            return HAL_ERROR;
        }
    }
    else
    {
        while (__HAL_I2C_GET_FLAG(hi2c, Flag) == Status);
    }
    return HAL_OK;
}

static void I2C_Init_Enable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index)
{
    hi2c->Instance->INT_MASK |= fe_INT_Index;
}

static void I2C_Init_Disable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index)
{
    hi2c->Instance->INT_MASK &= ~fe_INT_Index;
}

static bool I2C_Init_IsEnable(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index)
{
    return (hi2c->Instance->INT_MASK & fe_INT_Index) ? true : false;
}

static bool I2C_Get_Init_State(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index)
{
    bool lb_Status = (hi2c->Instance->RAW_INT_STAT & fe_INT_Index) ? true : false;

    return lb_Status;
}

/************************************************************************************
 * @fn      I2C_Clr_Init_State
 *
 * @brief   I2C interrupt status clear.
 *
 * @param   hi2c: I2C handle.
 *          fe_INT_Index: interrupt index.
 */
static void I2C_Clr_Init_State(TS_HAL_I2C_HANDLE_ts *hi2c, TS_HAL_I2C_INT_IDX_te fe_INT_Index)
{
    volatile uint32_t lu32_Temp;

    switch (fe_INT_Index)
    {
        case INT_RX_UNDER:         lu32_Temp = hi2c->Instance->CLR_RX_UNDER;      break;
        case INT_RX_OVER:          lu32_Temp = hi2c->Instance->CLR_RX_OVER;       break;
        case INT_TX_OVER:          lu32_Temp = hi2c->Instance->CLR_TX_OVER;       break;
        case INT_RD_REQ:           lu32_Temp = hi2c->Instance->CLR_RD_REQ;        break;
        case INT_TX_ABRT:          lu32_Temp = hi2c->Instance->CLR_TX_ABRT;       break;
        case INT_RX_DONE:          lu32_Temp = hi2c->Instance->CLR_RX_DONE;       break;
        case INT_ACTIVITY:         lu32_Temp = hi2c->Instance->CLR_ACTIVITY;      break;
        case INT_STOP_DET:         lu32_Temp = hi2c->Instance->CLR_STOP_DET;      break;
        case INT_START_DET:        lu32_Temp = hi2c->Instance->CLR_START_DET;     break;

        default: break;
    }
}

void ts800x_HAL_I2C_IRQHandler(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    TS_HAL_I2C_STATE_te CurrentState = hi2c->State;
        /* Is INT_TX_EMPTY enabled */
    if (I2C_Init_IsEnable(hi2c, INT_TX_EMPTY))
    {
        if (I2C_Get_Init_State(hi2c, INT_TX_EMPTY))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_EMPTY);

            while (false == __I2C_IS_TxFIFO_FULL(hi2c))
            {
                if (hi2c->TXferCount < hi2c->XferSize)
                {
                    hi2c->Instance->DATA_CMD = hi2c->pBuffPtr[hi2c->TXferCount++];
                }
                else
                {
                    hi2c->Instance->DATA_CMD = hi2c->pBuffPtr[hi2c->TXferCount++] | CMD_STOP;
                    I2C_Init_Disable(hi2c, INT_TX_EMPTY);
                    I2C_Init_Enable(hi2c, INT_STOP_DET);
                    break;
                }
            }
        }
    }

    /* Is INT_RX_FULL enabled */
    if (I2C_Init_IsEnable(hi2c, INT_RX_FULL))
    {
        if (I2C_Get_Init_State(hi2c, INT_RX_FULL))
        {
            I2C_Clr_Init_State(hi2c, INT_RX_FULL);

            while (false == __I2C_IS_RxFIFO_EMPTY(hi2c))
            {
                hi2c->pBuffPtr[hi2c->RXferCount++] = hi2c->Instance->DATA_CMD & 0xFF;
                if (hi2c->RXferCount >= hi2c->XferSize)
                {
                    I2C_Init_Disable(hi2c, INT_TX_ABRT);
                    I2C_Init_Disable(hi2c, INT_RX_FULL);
                    I2C_Init_Enable(hi2c, INT_STOP_DET);
                }
            }

            while ((false == __I2C_IS_TxFIFO_FULL(hi2c)) && (hi2c->TXferCount < hi2c->XferSize))
            {
                if (hi2c->TXferCount < (hi2c->XferSize - 1))
                {
                    hi2c->Instance->DATA_CMD = CMD_READ;
                    hi2c->TXferCount++;
                }
                else
                {
                    hi2c->Instance->DATA_CMD = CMD_READ | CMD_STOP;
                    hi2c->TXferCount++;
                    break;
                }
            }
        }
    }

    /* Is INT_TX_ABRT enable */
    if (I2C_Init_IsEnable(hi2c, INT_TX_ABRT))
    {
        if (I2C_Get_Init_State(hi2c, INT_TX_ABRT))
        {
            I2C_Clr_Init_State(hi2c, INT_TX_ABRT);

            hi2c->State = HAL_I2C_STATE_READY;
            hi2c->Mode = HAL_I2C_MODE_NONE;
            I2C_Init_Disable(hi2c, INT_TX_EMPTY);
            I2C_Init_Disable(hi2c, INT_RX_FULL);
            I2C_Init_Disable(hi2c, INT_TX_ABRT);
            LOG_I("ERROR TX ABRT!");
        }
    }
        /* Is INT_TX_ABRT enable */
    if (I2C_Init_IsEnable(hi2c, INT_STOP_DET))
    {
        if (I2C_Get_Init_State(hi2c, INT_STOP_DET))
        {
            if (HAL_I2C_STATE_BUSY_TX == hi2c->State)
            {
                I2C_Clr_Init_State(hi2c, INT_STOP_DET);
                I2C_Init_Disable(hi2c, INT_TX_ABRT);
                I2C_Init_Disable(hi2c, INT_STOP_DET);
                hi2c->State = HAL_I2C_STATE_READY;
                hi2c->Mode = HAL_I2C_MODE_NONE;
                __HAL_I2C_DISABLE(hi2c);
                ts800x_HAL_I2C_Master_TxCpltCB(hi2c);
            }

            if (HAL_I2C_STATE_BUSY_RX == hi2c->State)
            {
                I2C_Clr_Init_State(hi2c, INT_STOP_DET);
                I2C_Init_Disable(hi2c, INT_STOP_DET);
                hi2c->State = HAL_I2C_STATE_READY;
                hi2c->Mode = HAL_I2C_MODE_NONE;
                __HAL_I2C_DISABLE(hi2c);
                ts800x_HAL_I2C_Master_RxCpltCB(hi2c);
            }
        }
    }
}
__WEAK void ts800x_HAL_I2C_Master_TxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    UNUSED(hi2c);
}

__WEAK void ts800x_HAL_I2C_Master_RxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    UNUSED(hi2c);
}

__WEAK void ts800x_HAL_I2C_Slave_TxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    UNUSED(hi2c);
}

__WEAK void ts800x_HAL_I2C_Slave_RxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c)
{
    UNUSED(hi2c);
}
