#include <stdio.h>
#include "log.h"
#include <string.h>

#if (APP_CFG_LOG_TYPE)

void ts_log_init()
{
    #if(APP_CFG_LOG_TYPE & JLINK_RTT)
    {
        memset((int*)0x20005F00, 0x00, 0x100);
        SEGGER_RTT_Init();
    }
    #endif
    #if(APP_CFG_LOG_TYPE & UART_LOG)
    {
        uart_dbg_init();
    }
    #endif
}

void ts_log_deinit()
{
    #if(APP_CFG_LOG_TYPE & UART_LOG)
    uart_dbg_deinit();
    #endif
}

/**
 ****************************************************************************************
 * @brief  tools for printf to  log data.
 *
 * @param[in]  data_pointer      Pointer to the data to be printf.
 * @param[in]  data_length    The length of data to be printf.
 *
 ****************************************************************************************
 */
#define LOG_BUFF_SIZE       136
#define LOG_DATA_MAX_SIZE   128
void log_hex_output(const void * data_pointer, uint16_t data_length)
{
    static const uint8_t hex_num_tab[] = "0123456789ABCDEF";
    char  log_format_buff[LOG_BUFF_SIZE];
    uint8_t  *data = (uint8_t*)data_pointer;
    uint8_t  tmp_h,tmp_l;
    uint32_t offset = 0;

    for(uint16_t i = 0; i < data_length; i++)
    {
        if (offset < LOG_DATA_MAX_SIZE)
        {
            tmp_h = data[i] >> 4;
            tmp_l = data[i] & 0x0F;
            log_format_buff[offset++] = hex_num_tab[tmp_h];
            log_format_buff[offset++] = hex_num_tab[tmp_l];
        }
        else
        {
            log_format_buff[offset++] = '.';
            log_format_buff[offset++] = '.';
            log_format_buff[offset++] = '.';
            break;
        }
    }
    log_format_buff[offset++] = '\0';
    LOG_TRACE("%s", log_format_buff);
}

#endif