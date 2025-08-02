/*
 * log_uart.h
 *
 *  Created on: Jul 31, 2025
 *      Author: xp
 */

#ifndef LOG_H_
#define LOG_H_

#include "log_config.h"
#include "log_uart.h"
#include <stdio.h>

#define CONFIG_PRINTF(...) log_uart(__VA_ARGS__)

/* DEBUG level */
#define DBG_ERROR   0
#define DBG_WARNING 1
#define DBG_INFO    2
#define DBG_LOG     3

#ifndef DBG_TAG
#define DBG_TAG ""
#endif

/*
 * The color for terminal (foreground)
 * BLACK    30
 * RED      31
 * GREEN    32
 * YELLOW   33
 * BLUE     34
 * PURPLE   35
 * CYAN     36
 * WHITE    37
 */

#ifdef  CONFIG_PRINTF_COLOR_ENABLE
#define _DBG_COLOR(n) CONFIG_PRINTF("\033[" #n "m")
#define _DBG_LOG_HDR(lvl_name, color_n) \
    CONFIG_PRINTF("\033[" #color_n "m[" lvl_name "/" DBG_TAG "] ")
#define _DBG_LOG_X_END \
    CONFIG_PRINTF("\033[0m")
#else
#define _DBG_COLOR(n)
#define _DBG_LOG_HDR(lvl_name, color_n) \
    CONFIG_PRINTF("[" lvl_name "::" DBG_TAG "] ")
#define _DBG_LOG_X_END
#endif

#define dbg_log_line(lvl, color_n, fmt, ...) \
    do {                                         \
        _DBG_LOG_HDR(lvl, color_n);          \
        CONFIG_PRINTF(fmt, ##__VA_ARGS__);              \
        _DBG_LOG_X_END;                      \
    } while (0)

#if (CONFIG_DBG_LEVEL >= DBG_LOG)
#define LOG_DBG(fmt, ...) dbg_log_line("DEBUG", 0, fmt, ##__VA_ARGS__)
#else
#define LOG_DBG(...)  {}
#endif

#if (CONFIG_DBG_LEVEL >= DBG_INFO)
#define LOG_INFO(fmt, ...) dbg_log_line("INFO", 32, fmt, ##__VA_ARGS__)
#else
#define LOG_INFO(...) {}
#endif

#if (CONFIG_DBG_LEVEL >= DBG_WARNING)
#define LOG_WRN(fmt, ...) dbg_log_line("WARN", 33, fmt, ##__VA_ARGS__)
#else
#define LOG_WRN(...) {}
#endif

#if (CONFIG_DBG_LEVEL >= DBG_ERROR)
#define LOG_ERR(fmt, ...) dbg_log_line("ERROR", 31, fmt, ##__VA_ARGS__)
#else
#define LOG_ERR(...) {}
#endif

#define LOG_RAW(...) CONFIG_PRINTF(__VA_ARGS__)

#endif /* LOG_H_ */
