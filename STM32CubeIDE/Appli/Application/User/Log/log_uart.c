#include "log_uart.h"
#include "log_config.h"
#include "stm32n6xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

extern UART_HandleTypeDef huart1;

#ifndef LOG_QUEUE_LEN
#define LOG_QUEUE_LEN 			8
#endif
#ifndef LOG_BUFFER_SIZE
#define LOG_BUFFER_SIZE 		128
#endif

#ifdef LOG_NONCACHEABLE
#define LOG_NOCACHE_ATTR __attribute__((section(".noncacheable"))) __attribute__((aligned(32)))
#else
#define LOG_NOCACHE_ATTR
#endif
static LOG_NOCACHE_ATTR uint8_t log_queue[LOG_QUEUE_LEN][LOG_BUFFER_SIZE];
static uint16_t log_lengths[LOG_QUEUE_LEN];
static volatile uint8_t queue_head = 0;
static volatile uint8_t queue_tail = 0;
static volatile uint8_t log_uart_dma_busy = 0;

static inline void log_uart_enqueue(const char *buf, uint16_t len) {
	uint32_t primask = __get_PRIMASK();
	__disable_irq();

	uint8_t next_tail = (queue_tail + 1) % LOG_QUEUE_LEN;
	if (next_tail == queue_head) {
		__set_PRIMASK(primask);
		return; // 队列满
	}

	memcpy(log_queue[queue_tail], buf, len);
	log_lengths[queue_tail] = len;

#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U) && !defined(LOG_NONCACHEABLE)
	size_t clean_len = (len + 31) & ~31; // 向上32字节对齐
	SCB_CleanDCache_by_Addr((uint32_t*) log_queue[queue_tail], clean_len);
#endif

	queue_tail = next_tail;

	if (!log_uart_dma_busy) {
		log_uart_dma_busy = 1;
		HAL_UART_Transmit_DMA(&huart1, (uint8_t*) log_queue[queue_head],
				log_lengths[queue_head]);
	}

	__set_PRIMASK(primask);
}

void log_uart(char *fmt, ...) {
	char tmp_buf[LOG_BUFFER_SIZE];
	va_list args;
	va_start(args, fmt);
	int len = vsnprintf(tmp_buf, LOG_BUFFER_SIZE, fmt, args);
	va_end(args);

	if (len > 0 && len < LOG_BUFFER_SIZE) {
		log_uart_enqueue(tmp_buf, (uint16_t) len);
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
	if (huart == &huart1) {
		uint32_t primask = __get_PRIMASK();
		__disable_irq();

		queue_head = (queue_head + 1) % LOG_QUEUE_LEN;

		if (queue_head != queue_tail) {
			HAL_UART_Transmit_DMA(&huart1, (uint8_t*) log_queue[queue_head],
					log_lengths[queue_head]);
		} else {
			log_uart_dma_busy = 0;
		}

		__set_PRIMASK(primask);
	}
}
