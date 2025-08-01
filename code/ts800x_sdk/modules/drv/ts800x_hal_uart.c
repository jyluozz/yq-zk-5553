#include <stdio.h>
#include <ts800x_hal_uart.h>

static void UART_SetConfig(TS_HAL_UART_HANDLE_ts *huart)
{
    int divisor = (SDK_HCLK_MHZ + (huart->Init.BaudRate / 2)) / huart->Init.BaudRate;

    //make uart device in idle state before starting to config
    huart->Instance->LCR |= UART_LCR_DLAB_Msk;
    huart->Instance->DLL = (divisor >> 4) & 0xff;
    huart->Instance->DLH = (divisor >> 12) & 0xff;
    huart->Instance->DLF = divisor & 0x0f;
    huart->Instance->LCR &= (~UART_LCR_DLAB_Msk);

    //SetParity: NONE
    huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_RFIFOR_Msk | UART_FCR_XFIFOR_Msk | ( 0x03 << UART_FCR_RT_Pos);

    huart->Instance->LCR = FIELD_BUILD(UART_LCR_DLS, huart->Init.WordLength) |
                            FIELD_BUILD(UART_LCR_STOP, huart->Init.StopBits) |
                            FIELD_BUILD(UART_LCR_PARITY, huart->Init.Parity);
}

__WEAK void HAL_UART_MspInit(TS_HAL_UART_HANDLE_ts *huart)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(huart);
  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_UART_MspInit could be implemented in the user file
   */
}

__WEAK void HAL_UART_MSP_DeInit(TS_HAL_UART_HANDLE_ts *huart)
{
    int i;
  /* Prevent unused argument(s) compilation warning */
    if (UART0 == huart->Instance)
    {
        SYS_CTRL->SYS_RESET |= (1 << 10);
        for(i=0; i<10; i++);
        SYS_CTRL->SYS_RESET &= (~(1 << 10));
        /* CLK */
        REG_WRT_BITS(0x40000028, 6, 6, 0);
    }
    else if (UART1 == huart->Instance)
    {
        SYS_CTRL->SYS_RESET |= (1 << 11);
        for(i=0; i<10; i++);
        SYS_CTRL->SYS_RESET &= (~(1 << 11));
        /* CLK */
        REG_WRT_BITS(0x40000028, 7, 7, 0);
    }
    // if both uart are disabled, turn off uart clock
    if(((*(volatile int *)(0x40000028)) & (0x3<<6)) == 0)
        REG_WRT_BITS(0x40000020, 5, 5, 0);
}

HAL_ACT_STATE_te ts800x_HAL_Uart_Init(TS_HAL_UART_HANDLE_ts *huart)
{
    /* Check the UART handle allocation */
    if (NULL == huart)
    {
        return HAL_ERROR;
    }
    /* CLK */
    REG_WRT_BITS(0x40000020, 5, 5, 1);

    if (UART0 == huart->Instance)
    {
        REG_WRT_BITS(0x40000028, 6, 6, 1);
    }
    else if (UART1 == huart->Instance)
    {
        REG_WRT_BITS(0x40000028, 7, 7, 1);
    }
    /* Check the parameters */
    //TODO
    HAL_UART_MspInit(huart);
    /* Set the UART Communication parameters */
    UART_SetConfig(huart);

    /* Initialize the UART state */
    huart->gState = HAL_UART_STATE_READY;
    huart->RxState = HAL_UART_STATE_READY;

    return HAL_OK;
}

HAL_ACT_STATE_te ts800x_HAL_Uart_DeInit(TS_HAL_UART_HANDLE_ts *huart)
{
    /* Check the UART handle allocation */
    if (NULL == huart)
    {
        return HAL_ERROR;
    }
    while(huart->Instance->USR & UART_USR_BUSY_Msk);
    /* Check the parameters */
    HAL_UART_MSP_DeInit(huart);

    huart->gState = HAL_UART_STATE_RESET;
    huart->RxState = HAL_UART_STATE_RESET;
    return HAL_OK;
}

static bool uart_LSR_poll(va_list va)
{
    TS_HAL_UART_HANDLE_ts *huart = va_arg(va,TS_HAL_UART_HANDLE_ts *);
    uint32_t flag = va_arg(va, uint32_t);
    return (huart->Instance->LSR & flag) ? true : false;
}

HAL_ACT_STATE_te ts800x_HAL_Uart_Transmit(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();
    /* Check that a Tx process is not already ongoing */
    if (HAL_UART_STATE_READY == huart->gState)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return  HAL_ERROR;
        }

        huart->gState = HAL_UART_STATE_BUSY_TX;
        /* Init tickstart for timeout managment */
        //TODO
        huart->Tx_Env.XferCount = Size;
        if (HAL_MAX_DELAY != Timeout)
        {
            while (0U < huart->Tx_Env.XferCount)
            {
                if (ts800x_HAL_SysTick_Poll_Timeout(tickstart, Timeout, uart_LSR_poll, huart, UART_LSR_THRE_Msk))
                {
                    huart->gState = HAL_UART_STATE_READY;
                    return HAL_TIMEOUT;
                }
                else
                {
                    //Transmit FIFO Not Full
                    huart->Tx_Env.XferCount--;
                    huart->Instance->THR = (*pData++ & (uint8_t)0xFF);
                    if (0 == huart->Tx_Env.XferCount)
                    {
                        break;
                    }
                }
            }
            // Wait until TX Finish
            if (ts800x_HAL_SysTick_Poll_Timeout(tickstart, Timeout, uart_LSR_poll, huart, UART_LSR_TEMT_Msk))
            {
                huart->gState = HAL_UART_STATE_READY;
                return HAL_TIMEOUT;
            }
        }
        else
        {
            while (0U < huart->Tx_Env.XferCount)
            {
                // Wait until TX fifo not empty
                if(huart->Instance->LSR & UART_LSR_THRE_Msk)
                {
                    huart->Tx_Env.XferCount--;
                    huart->Instance->THR = (*pData++ & (uint8_t)0xFF);
                }
            }
            // Wait until TX Finish
            while (huart->Instance->LSR & UART_LSR_TEMT_Msk);
        }
        /* At end of Tx process, restore huart->gState to Ready */
        huart->gState = HAL_UART_STATE_READY;
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

HAL_ACT_STATE_te ts800x_HAL_Uart_Receive(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
    uint32_t tickstart = ts800x_HAL_SysTick_Get();

    /* Check that a Rx process is not already ongoing */
    if (HAL_UART_STATE_READY == huart->RxState)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return  HAL_ERROR;
        }
        huart->RxState = HAL_UART_STATE_BUSY_RX;

        /* Init tickstart for timeout managment */
        //todo

        huart->Rx_Env.XferCount = Size;
        if (HAL_MAX_DELAY != Timeout)
        {
            /* Check the remain data to be received */
            while (0U < huart->Rx_Env.XferCount)
            {
                if (ts800x_HAL_SysTick_Poll_Timeout(tickstart, Timeout, uart_LSR_poll, huart, UART_LSR_DR_Msk))
                {
                    huart->RxState = HAL_UART_STATE_READY;
                    return HAL_TIMEOUT;
                }
                else
                {
                    huart->Rx_Env.XferCount--;
                    *pData++ = (uint8_t)(huart->Instance->RBR & (uint8_t)0xFF);
                }
            }
        }
        else
        {
            while (0U < huart->Rx_Env.XferCount)
            {
                if (huart->Instance->LSR & UART_LSR_DR_Msk)
                {
                    huart->Rx_Env.XferCount--;
                    *pData++ = (uint8_t)(huart->Instance->RBR & (uint8_t)0xFF);
                }
            }
        }
        /* At end of Rx process, restore huart->RxState to Ready */
        huart->RxState = HAL_UART_STATE_READY;
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

HAL_ACT_STATE_te ts800x_HAL_Uart_IT_Transmit(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size)
{
    /* Check that a Tx process is not already ongoing */
    if (HAL_UART_STATE_READY == huart->gState)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return HAL_ERROR;
        }
        huart->Tx_Env.pBuffPtr = pData;
        huart->Tx_Env.XferCount = Size;
        huart->gState = HAL_UART_STATE_BUSY_TX;
        //LL_UART_SetTXTL(huart->UARTX,FIFO_TRABSMIT_TRIGGER_0BYTE);
        huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_XFIFOR_Msk;
        huart->Tx_Env.XferCount--;
        huart->Instance->THR = (*huart->Tx_Env.pBuffPtr++ & (uint8_t)0xFF);
        huart->Instance->IER |= UART_IER_ETBEI_Msk;
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

HAL_ACT_STATE_te ts800x_HAL_Uart_IT_Receive(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size)
{
    /* Check that a Rx process is not already ongoing */
    if (HAL_UART_STATE_READY == huart->RxState)
    {
        if ((NULL == pData) || (0 == Size))
        {
            return HAL_ERROR;
        }
        huart->Rx_Env.pBuffPtr = pData;
        huart->Rx_Env.XferCount = Size;
        huart->RxState = HAL_UART_STATE_BUSY_RX;
//        if (8 > huart->Rx_Env.XferCount)
//        {
//            huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_RFIFOR_Msk | (0x00 << UART_FCR_RT_Pos); // 1 char
//        }
//        else
//        {
//            huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_RFIFOR_Msk | (0x02 << UART_FCR_RT_Pos); // 1/2 full=8
//        }
        /* Enable the UART Data Register not empty Interrupt */
        huart->Instance->IER |= UART_IER_ERBFI_Msk;
        return HAL_OK;
    }
    else
    {
        return HAL_BUSY;
    }
}

// HAL_ACT_STATE_te ts800x_HAL_Uart_IT_ReceiveToIdle(TS_HAL_UART_HANDLE_ts *huart, uint8_t *pData, uint16_t Size)
// {
//     /* Check that a Rx process is not already ongoing */
//     if (HAL_UART_STATE_READY == huart->RxState)
//     {
//         if ((NULL == pData) || (0 == Size))
//         {
//             return HAL_INVALIAD_PARAM;
//         }

//         REG_FIELD_WR(huart->UARTX->MCR, UART_MCR_DMAEN, 0);
//         huart->Rx_Env.Interrupt.pBuffPtr = pData;
//         huart->Rx_Env.Interrupt.XferCount = Size;
//         huart->RxState = HAL_UART_STATE_BUSY_RX;

//         if (8 > huart->Rx_Env.Interrupt.XferCount)
//         {
//             LL_UART_SetRXTL(huart->UARTX, FIFO_RECEIVE_TRIGGER_1BYTE);
//         }
//         else
//         {
//             LL_UART_SetRXTL(huart->UARTX, FIFO_RECEIVE_TRIGGER_8BYTE);
//         }
//         /* Enable the UART Data Register not empty Interrupt */
//         huart->UARTX->RTOR = huart->RTOValue;
//         REG_FIELD_WR(huart->UARTX->LCR, UART_LCR_RTOEN, 1);
//         huart->UARTX->IER = UART_IT_RXRD | UART_IT_RTO;
//         return HAL_OK;
//     }
//     else
//     {
//         return HAL_BUSY;
//     }
// }

__WEAK void ts800x_HAL_Uart_TxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
  /* NOTE: This function should not be modified, when the callback is needed,
           the ts800x_HAL_Uart_TxCpltCB could be implemented in the user file
   */
}

__WEAK void ts800x_HAL_Uart_RxCpltCB(TS_HAL_UART_HANDLE_ts *huart)
{
  /* NOTE: This function should not be modified, when the callback is needed,
           the ts800x_HAL_Uart_RxCpltCB could be implemented in the user file
   */
}

// __WEAK void ts800x_HAL_Uart_RxToIdleCpltCB(TS_HAL_UART_HANDLE_ts *huart, uint16_t loseLength)
// {
//   /* NOTE: This function should not be modified, when the callback is needed,
//            the ts800x_HAL_Uart_RxToIdleCpltCB could be implemented in the user file
//    */
// }

static void UART_Transmit_IT(TS_HAL_UART_HANDLE_ts *huart)
{
    /* Check that a Tx process is ongoing */
    if (HAL_UART_STATE_BUSY_TX == huart->gState)
    {
        if (huart->Instance->LSR & UART_LSR_THRE_Msk)
        {
            if (0U == huart->Tx_Env.XferCount)
            {
                huart->Instance->IER &= ~UART_IER_ETBEI_Msk;
                /* Tx process is ended, restore huart->gState to Ready */
                huart->gState = HAL_UART_STATE_READY;
                ts800x_HAL_Uart_TxCpltCB(huart);
            }
            else
            {
                //while(huart->Instance->USR & UART_USR_TFNF_Msk)
                while (huart->Instance->LSR & UART_LSR_THRE_Msk)
                {
                    if (0U == huart->Tx_Env.XferCount)
                    {
                        break;
                    }
                    huart->Tx_Env.XferCount--;
                    huart->Instance->THR = (*huart->Tx_Env.pBuffPtr++ & (uint8_t)0xFF);
                }
            }
        }
    }
}

static void UART_Receive_IT(TS_HAL_UART_HANDLE_ts *huart)
{
    //uint8_t fifo_level;
    /* Check that a Rx process is ongoing */
    if (HAL_UART_STATE_BUSY_RX == huart->RxState)
    {
        /* The RTO is not opened */
        while (huart->Instance->LSR & UART_LSR_DR_Msk)
        {
            *huart->Rx_Env.pBuffPtr++ = (uint8_t)(huart->Instance->RBR & (uint8_t)0xFF);
            if (0U == (--huart->Rx_Env.XferCount))
            {
                huart->RxState = HAL_UART_STATE_READY;
                huart->Instance->IER &= ~UART_IER_ERBFI_Msk;
                ts800x_HAL_Uart_RxCpltCB(huart);
                return;
            }
        }
//        if (8 > huart->Rx_Env.XferCount)
//        {
//            huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_RFIFOR_Msk | (0x00 << UART_FCR_RT_Pos); // 1 char
//        }
//        else
//        {
//            huart->Instance->FCR = UART_FCR_FIFOE_Msk | UART_FCR_RFIFOR_Msk | (0x02 << UART_FCR_RT_Pos); // 1/2 full=8
//        }
    }
}

void ts800x_HAL_UartX_IRQHandler(TS_HAL_UART_HANDLE_ts *huart)
{
    uint8_t IIR_IID = (huart->Instance->FCR & 0x0F);

    if (UART_IT_TX_EMPTY == (IIR_IID & UART_IT_TX_EMPTY))
    {
        UART_Transmit_IT(huart);
    }

    if (UART_IT_RX_FINISH == (IIR_IID & UART_IT_RX_FINISH))
    {
        UART_Receive_IT(huart);
    }
}
//     uint32_t isrflags   = huart->UARTX->IFM;
//     uint32_t status_reg = huart->UARTX->SR;


void ts800x_HAL_Uart_Wait_Idle(uint32_t * uart_base_addr)
{
    volatile uint32_t * uart_cfg_addr = uart_base_addr;

    while (uart_cfg_addr[TS_UART_USR] & 0x1)
    {
        if (uart_cfg_addr[TS_UART_LSR] & 0x1)
        {
            uart_cfg_addr[TS_UART_RBR];
        }
    }
}
