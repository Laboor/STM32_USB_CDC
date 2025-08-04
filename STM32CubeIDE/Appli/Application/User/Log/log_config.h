/*
 * log_config.h
 *
 *  Created on: Aug 2, 2025
 *      Author: xp
 */

#ifndef LOG_LOG_CONFIG_H_
#define LOG_LOG_CONFIG_H_

#define LOG_QUEUE_LEN 								8			// 日志队列长度
#define LOG_BUFFER_SIZE 							128		// 日志Buffer长度

#define DBG_SEPARATOR									""
#define DBG_TAG												""		// 日志tag
#define CONFIG_DBG_LEVEL   						2			// 日志等级
//#define CONFIG_PRINTF_COLOR_ENABLE				// 是否启用颜色打印

#define LOG_NONCACHEABLE										// 是否启用NONCACHEABLE

#endif /* LOG_LOG_CONFIG_H_ */
