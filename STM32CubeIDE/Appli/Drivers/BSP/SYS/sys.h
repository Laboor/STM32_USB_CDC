/**
 ****************************************************************************************************
 * @file        sys.h
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2025-01-13
 * @brief       SYS驱动代码
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 * 
 * 实验平台:正点原子 N647开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 * 
 ****************************************************************************************************
 */

#ifndef __SYS_H
#define __SYS_H

#include "main.h"

/* 函数声明 */
void SystemIsolation_Config(void);
void sys_clock_config_debug(void); /* 配置系统时钟 */
void sys_delay_us(uint32_t us); /* 微秒级延时 */
void DWT_Init(void);
uint32_t dwt_get_cycles(void);
uint32_t cycles_to_us(uint32_t cycles);
void led_blink_500ms(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

/* 测量执行时间宏 */
#define GET_EXEC_TIME_US(code_block, elapsed_us)           \
    do {                                              \
        DWT_Init();                                   \
        uint32_t _start = dwt_get_cycles();           \
        code_block;                                   \
        uint32_t _end = dwt_get_cycles();             \
        elapsed_us = cycles_to_us(_end - _start);     \
    } while (0)

#endif
