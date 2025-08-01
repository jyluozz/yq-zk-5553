/*****************************************************************************************
 * @Author: Cedric Kong <dachao.kong@omnilinktek.com>
 * @Date: 2024-03-01 17:28:57
 * @LastEditors: Cedric Kong
 * @LastEditTime: 2024-03-05 15:13:53
 * @FilePath: ts800x_hal_i2c.h
 * @Description: 请填写文件说明
 * @Copyright: © 2021-2024 OmniLinkTek, All Rights Reserved.
 ****************************************************************************************/
#ifndef __TS800X_HAL_I2C_H__
#define __TS800X_HAL_I2C_H__

#include <stdint.h>
#include "ts800x_hal_def.h"
#include "ts800x_hal_systick.h"


/* Exported macro ------------------------------------------------------------*/
#define I2C_MEMADD_SIZE_8BIT       1U
#define I2C_MEMADD_SIZE_16BIT      2U

typedef enum
{
    HAL_I2C_MODE_NONE   = 0x00U,    /*!< No I2C communication on going             */
    HAL_I2C_MODE_MASTER = 0x10U,    /*!< I2C communication is in Master Mode       */
    HAL_I2C_MODE_SLAVE  = 0x20U,    /*!< I2C communication is in Slave Mode        */
} TS_HAL_I2C_MODE_te;

typedef enum
{
    HAL_I2C_STATE_RESET             = 0x00U,    /*!< Peripheral is not yet Initialized         */
    HAL_I2C_STATE_READY             = 0x20U,    /*!< Peripheral Initialized and ready for use  */
    HAL_I2C_STATE_BUSY              = 0x24U,    /*!< An internal process is ongoing            */
    HAL_I2C_STATE_BUSY_TX           = 0x21U,    /*!< Data Transmission process is ongoing      */
    HAL_I2C_STATE_BUSY_RX           = 0x22U,    /*!< Data Reception process is ongoing         */
    HAL_I2C_STATE_LISTEN            = 0x28U,    /*!< Address Listen Mode is ongoing            */
    HAL_I2C_STATE_BUSY_TX_LISTEN    = 0x29U,    /*!< Address Listen Mode and Data Transmission process is ongoing */
    HAL_I2C_STATE_BUSY_RX_LISTEN    = 0x2AU,    /*!< Address Listen Mode and Data Reception process is ongoing */
    HAL_I2C_STATE_ABORT             = 0x60U,    /*!< Abort user request ongoing                */
    HAL_I2C_STATE_TIMEOUT           = 0xA0U,    /*!< Timeout state                             */
    HAL_I2C_STATE_ERROR             = 0xE0U     /*!< Error                                     */
} TS_HAL_I2C_STATE_te;

typedef struct
{
    uint32_t I2C_Mode;          /* This parameter can be a value of @ref enum_I2C_MODE_t */
    uint32_t ClockSpeed;        /*!< Specifies the clock frequency. This parameter must be set to a value lower than 1MHz */
    uint32_t OwnAddress1;       /*!< Specifies the first device own address. This parameter can be a 7-bit or 10-bit address. */
    uint32_t AddressingMode;    /*!< Specifies if 7-bit or 10-bit addressing mode is selected. This parameter can be a value of @ref I2C_addressing_mode */
} TS_HAL_I2C_CTRL_INIT_te;

/**
 * @brief  I2C handle Structure definition
 */
typedef struct __I2C_HandleTypeDef
{
    I2C_TypeDef *Instance;          /*!< I2C registers base address        */
    TS_HAL_I2C_CTRL_INIT_te Init;   /*!< I2C communication parameters      */
    uint8_t *pBuffPtr;              /*!< Pointer to I2C transfer buffer     */
    uint16_t XferSize;              /*!< I2C transfer size                  */
    uint16_t RXferCount;            /*!< I2C transfer counter               */
    uint16_t TXferCount;            /*!< I2C transfer counter               */
    TS_HAL_I2C_STATE_te State;      /*!< I2C communication state            */
    TS_HAL_I2C_MODE_te Mode;        /*!< I2C communication mode             */
    uint32_t ErrorCode;             /*!< I2C Error code                     */
} TS_HAL_I2C_HANDLE_ts;

/* interrupt index */
typedef enum
{
    INT_RX_UNDER            = 0x00000001,
    INT_RX_OVER             = 0x00000002,
    INT_RX_FULL             = 0x00000004,
    INT_TX_OVER             = 0x00000008,
    INT_TX_EMPTY            = 0x00000010,
    INT_RD_REQ              = 0x00000020,
    INT_TX_ABRT             = 0x00000040,
    INT_RX_DONE             = 0x00000080,
    INT_ACTIVITY            = 0x00000100,
    INT_STOP_DET            = 0x00000200,
    INT_START_DET           = 0x00000400,
    INT_RESTART_DET         = 0x00001000,
    INT_MASTER_ON_HOLD      = 0x00002000,
    INT_SCL_STUCK_AT_LOW    = 0x00004000,
} TS_HAL_I2C_INT_IDX_te;

/* interrupt index */
typedef enum
{
    CMD_WRITE = 0x0000,
    CMD_READ = 0x0100,
    CMD_STOP = 0x0200,
    CMD_RESTART = 0x0400,
} TS_HAL_I2C_CMD_te;

enum
{
    I2C_SPEED_STANDARD = 0x2,
    I2C_SPEED_FAST = 0x4
};

enum
{
    I2C_MODE_SLAVE,
    I2C_MODE_MASTER
};

// Fscl = Fplck / (HCNT + LCNT + 7 + 1)
// enum {
//     I2C_CLK_400K = 0x34,
//     I2C_CLK_200K = 0x70,
//     I2C_CLK_100K = 110,
//     I2C_CLK_50K = 0x1d8
// };

enum
{
    I2C_SPEED_NORMAL_100K = 0,
    I2C_SPEED_FAST_400K,
    I2C_SPEED_FAST_ULTRA_1M,
    I2C_SPEED_MAX
};

/**
 *  @defgroup I2C_addressing_mode I2C addressing mode.
 */
enum
{
    I2C_ADDRESSINGMODE_7BIT,
    I2C_ADDRESSINGMODE_10BIT
};

/**
 ****************************************************************************************
 * @brief  Initializes the I2C according to the specified parameters
 *         in the TS_HAL_I2C_CTRL_INIT_te and initialize the associated handle.
 * @param  hi2c Pointer to a TS_HAL_I2C_HANDLE_ts structure that contains
 *                the configuration information for the specified I2C.
 * @return HAL status            returned HAL_OK/HAL_ERROR information
 ****************************************************************************************
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Init(TS_HAL_I2C_HANDLE_ts *hi2c);
/**
 ****************************************************************************************
 * @brief  DeInitialize the I2C peripheral.
 * @param  hi2c Pointer to a TS_HAL_I2C_HANDLE_ts structure that contains
 *         the configuration information for the specified I2C.
 * @return HAL status            returned HAL_OK/HAL_ERROR information
 ****************************************************************************************
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_DeInit(TS_HAL_I2C_HANDLE_ts *hi2c);
/**
 ****************************************************************************************
 * @brief Transmits in master mode an amount of data in blocking mode.(Blocking mode: Polling)
 *
 * @param  hi2c Pointer to a TS_HAL_I2C_HANDLE_ts structure that contains
 *              the configuration information for the specified I2C.
 * @param  DevAddress Target device address: The device 7 bits address value
 *                    in datasheet must be shifted to the left before calling the interface
 * @param  pData Pointer to data buffer
 * @param  Size Amount of data to be sent
 * @param  Timeout Timeout duration.note：when Timeout = HAL_MAX_DELAY，that means the timeout is not valid.
 *
 * @return HAL status            returned HAL_BUSY/HAL_OK/HAL_ERROR information
 ****************************************************************************************
 */
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Transmit(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Receive(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Transmit_IT(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size);
HAL_ACT_STATE_te ts800x_HAL_I2C_Master_Receive_IT(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size);
HAL_ACT_STATE_te ts800x_HAL_I2C_Slave_Transmit(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_ACT_STATE_te ts800x_HAL_I2C_Slave_Receive(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_ACT_STATE_te ts800x_HAL_I2C_Mem_Write(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_ACT_STATE_te ts800x_HAL_I2C_Mem_Read(TS_HAL_I2C_HANDLE_ts *hi2c, uint16_t DevAddress, uint16_t MemAddress, uint16_t MemAddSize, uint8_t *pData, uint16_t Size, uint32_t Timeout);

/* interrupt function */
void ts800x_HAL_I2C_IRQHandler(TS_HAL_I2C_HANDLE_ts *hi2c);
void ts800x_HAL_I2C_Master_TxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c);
void ts800x_HAL_I2C_Master_RxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c);
void ts800x_HAL_I2C_Slave_TxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c);
void ts800x_HAL_I2C_Slave_RxCpltCB(TS_HAL_I2C_HANDLE_ts *hi2c);

#endif //_MODULE_IIC_H
