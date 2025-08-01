#ifndef LOG_H_
#define LOG_H_
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "cfg_def_app.h"

#ifdef __cplusplus
extern "C" {
#endif

#define JLINK_RTT   1
#define UART_LOG    2

#define LOG_NONE    0
#define LVL_ERROR   1
#define LVL_WARN    2
#define LVL_INFO    3
#define LVL_DBG     4

#ifdef APP_CFG_DBG_LOG
    #ifndef APP_CFG_LOG_TYPE
    #define APP_CFG_LOG_TYPE (JLINK_RTT) // JLINK_RTT
    #endif

    #ifndef APP_CFG_LOG_LVL
    #define APP_CFG_LOG_LVL     (LVL_DBG)
    #endif
#else
    #ifdef APP_CFG_LOG_TYPE
    #undef APP_CFG_LOG_TYPE
    #define APP_CFG_LOG_TYPE    (LOG_NONE)
    #endif

    #ifdef APP_CFG_LOG_LVL
    #undef APP_CFG_LOG_LVL
    #define APP_CFG_LOG_LVL     (LOG_NONE)
    #endif
#endif

#if (APP_CFG_LOG_TYPE & JLINK_RTT)
    #include "SEGGER_RTT.h"
//    #pragma messages("Log output use rtt!!")
#elif (APP_CFG_LOG_TYPE & UART_LOG)
    #include "uart_dbg.h"
//    #pragma message("Log output use uart!!")
#else
//    #pragma messages("Log output disable!!")
#endif

#define TITLE_DEBUG         "[D]:"
#define TITLE_INFO          "[I]:"
#define TITLE_WARN          "[W]:"
#define TITLE_ERROR         "[E]:"

#if (APP_CFG_LOG_LVL)
void ts_log_init(void);
void ts_log_deinit(void);
void log_hex_output(const void * data_pointer , uint16_t data_length);

#if (APP_CFG_LOG_TYPE & JLINK_RTT)
#define LOG_TRACE(fmt,...)   SEGGER_RTT_printf(0, fmt, ##__VA_ARGS__);
#elif (APP_CFG_LOG_TYPE & UART_LOG)
#define LOG_TRACE(fmt,...)   uart_dbg_print_string(fmt, ##__VA_ARGS__);
#else
#define LOG_TRACE(fmt,...)
#endif

//Debug
#if LVL_DBG <= APP_CFG_LOG_LVL
#define LOG_DEBUG(fmt,...)  	LOG_TRACE("[D]:"fmt, ##__VA_ARGS__)
#else
#define LOG_DEBUG(...)

#endif

//Information
#if LVL_INFO <= APP_CFG_LOG_LVL
#define LOG_INFO(fmt,...)   LOG_TRACE("[I]:"fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(...)
#endif

//Warning
#if LVL_WARN <= APP_CFG_LOG_LVL
#define LOG_WARN(fmt,...)   LOG_TRACE("[W]:"fmt, ##__VA_ARGS__)
#else
#define LOG_WARN(...)
#endif

//Error
#if LVL_ERROR <= APP_CFG_LOG_LVL
#define LOG_ERROR(fmt,...)  LOG_TRACE("[E]:"fmt, ##__VA_ARGS__)
#else
#define LOG_ERROR(...)
#endif

#define LOG_HEX(data_pointer,data_length)   log_hex_output(data_pointer,data_length)
#define DEBUG_STRING(...)  LOG_TRACE(__VA_ARGS__)
#define TS_LOG_INIT()      ts_log_init()
#define TS_LOG_DEINIT()    ts_log_deinit()

//Output info log prototypes at all levels
#define LOG_D(format, ...)    LOG_DEBUG(format, ##__VA_ARGS__)
#define LOG_I(format, ...)    LOG_INFO(format, ##__VA_ARGS__)
#define LOG_W(format, ...)    LOG_WARN(format, ##__VA_ARGS__)
#define LOG_E(format, ...)    LOG_ERROR(format, ##__VA_ARGS__)
#else
#define LOG_HEX(data_pointer,data_length)
#define LOG_INIT()
#define TS_LOG_DEINIT()

#define LOG_D(...)
#define LOG_I(...)
#define LOG_W(...)
#define LOG_E(...)
#endif

#ifdef __cplusplus
}
#endif

#endif
