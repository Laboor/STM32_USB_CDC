/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpdma.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "xspi.h"
#include "xspim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ux_api.h"
#include "app_usbx_device.h"
#include "ux_device_cdc_acm.h"
#include "log.h"
#include <string.h>
#include "SYS/sys.h"
#ifdef DEBUG
#include "HyperRAM/hyperram.h"
#endif
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#ifdef DEBUG
static HyperRAM_ObjectTypeDef HyperRAMObject = { 0 };
#endif
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

	/* USER CODE BEGIN 1 */
	static const ULONG TARGET_LENGTH = 10 * 1024 * 1024;
	static ULONG total_rx_bytes = 0;

	/* USER CODE END 1 */

	/* MPU Configuration--------------------------------------------------------*/
	MPU_Config();

	/* Enable the CPU Cache */

	/* Enable I-Cache---------------------------------------------------------*/
	SCB_EnableICache();

	/* Enable D-Cache---------------------------------------------------------*/
	SCB_EnableDCache();

	/* MCU Configuration--------------------------------------------------------*/
	HAL_Init();

	/* USER CODE BEGIN Init */

	/* USER CODE END Init */

	/* USER CODE BEGIN SysInit */
#ifdef DEBUG
	MX_XSPI1_Init();
	HyperRAM_Init(&HyperRAMObject, &hxspi1);
	HyperRAM_EnableMemoryMappedMode(&HyperRAMObject);
#endif

	/* USER CODE END SysInit */

	/* Initialize all configured peripherals */
	MX_GPIO_Init();
	MX_GPDMA1_Init();
	MX_USART1_UART_Init();
	MX_TIM6_Init();
	SystemIsolation_Config();

	/* USER CODE BEGIN 2 */
	if (app_usbx_device_init() != 0) {
		while (1) {
			LOG_ERR("USB Device Init Failed!");
			HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_10);
			HAL_Delay(500);
		}
	}

	HAL_TIM_Base_Start_IT(&htim6); // 开启计数

	LOG_INFO("SystemCoreClock: %d\n", SystemCoreClock);
	LOG_INFO("START!\n");
	/* USER CODE END 2 */

	/* Infinite loop */
	/* USER CODE BEGIN WHILE */
	while (1) {
		/* USER CODE END WHILE */

		/* USER CODE BEGIN 3 */
		if (g_ux_device_cdc_acm_rx_len != 0) {
//			ux_device_cdc_acm_transmit(g_ux_device_cdc_acm_rx_buffer, g_ux_device_cdc_acm_rx_len);
			total_rx_bytes += g_ux_device_cdc_acm_rx_len;
			g_ux_device_cdc_acm_rx_buffer = NULL;
			g_ux_device_cdc_acm_rx_len = 0;

			if (total_rx_bytes >= TARGET_LENGTH) {
				static uint8_t done_msg[] = "DONE";
				ux_device_cdc_acm_transmit(done_msg, sizeof(done_msg) - 1);
				LOG_INFO("DONE!");
			}
		}

		led_blink_500ms(GPIOE, GPIO_PIN_10);
	}
	/* USER CODE END 3 */
}

/**
 * @brief Peripherals Common Clock Configuration
 * @retval None
 */
void PeriphCommonClock_Config(void) {
	RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = { 0 };

	/** Initializes the peripherals clock
	 */
	PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_TIM;
	PeriphClkInitStruct.TIMPresSelection = RCC_TIMPRES_DIV1;
	if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK) {
		Error_Handler();
	}
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* MPU Configuration */

void MPU_Config(void) {
	MPU_Region_InitTypeDef MPU_InitStruct = { 0 };
	MPU_Attributes_InitTypeDef MPU_AttributesInit = { 0 };
	uint32_t primask_bit = __get_PRIMASK();
	__disable_irq();

	/* Disables the MPU */
	HAL_MPU_Disable();

	/** Initializes and configures the Region 0 and the memory to be protected
	 */
	MPU_InitStruct.Enable = MPU_REGION_ENABLE;
	MPU_InitStruct.Number = MPU_REGION_NUMBER0;
	MPU_InitStruct.BaseAddress = (uint32_t) &__snoncacheable;
	MPU_InitStruct.LimitAddress = (uint32_t) &__enoncacheable;
	MPU_InitStruct.AttributesIndex = MPU_ATTRIBUTES_NUMBER0;
	MPU_InitStruct.AccessPermission = MPU_REGION_ALL_RW;
	MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
	MPU_InitStruct.DisablePrivExec = MPU_PRIV_INSTRUCTION_ACCESS_DISABLE;
	MPU_InitStruct.IsShareable = MPU_ACCESS_NOT_SHAREABLE;

	HAL_MPU_ConfigRegion(&MPU_InitStruct);

	/** Initializes and configures the Attribute 0 and the memory to be protected
	 */
	MPU_AttributesInit.Number = MPU_ATTRIBUTES_NUMBER0;
	MPU_AttributesInit.Attributes = INNER_OUTER(MPU_NOT_CACHEABLE);

	HAL_MPU_ConfigMemoryAttributes(&MPU_AttributesInit);
	/* Enables the MPU */
	HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

	/* Exit critical section to lock the system and avoid any issue around MPU mechanism */
	__set_PRIMASK(primask_bit);

}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
	/* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
	}
	/* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
