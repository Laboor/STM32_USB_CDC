/**
 ****************************************************************************************************
 * @file        sys.c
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

#include "sys.h"

extern DMA_HandleTypeDef handle_GPDMA1_Channel0;

/**
  * @brief RIF Initialization Function
  * @param None
  * @retval None
  */
void SystemIsolation_Config(void)
{

/* USER CODE BEGIN RIF_Init 0 */

/* USER CODE END RIF_Init 0 */

  /* set all required IPs as secure privileged */
  __HAL_RCC_RIFSC_CLK_ENABLE();

  /*RISUP configuration*/
  HAL_RIF_RISC_SetSlaveSecureAttributes(RIF_RISC_PERIPH_INDEX_OTG1HS , RIF_ATTRIBUTE_SEC | RIF_ATTRIBUTE_PRIV);

  /* RIF-Aware IPs Config */

  /* set up PWR configuration */
  HAL_PWR_ConfigAttributes(PWR_ITEM_0,PWR_SEC_NPRIV);

  /* set up GPDMA configuration */
  /* set GPDMA1 channel 0 used by USART1 */
  if (HAL_DMA_ConfigChannelAttributes(&handle_GPDMA1_Channel0,DMA_CHANNEL_SEC|DMA_CHANNEL_PRIV|DMA_CHANNEL_SRC_SEC|DMA_CHANNEL_DEST_SEC)!= HAL_OK )
  {
    Error_Handler();
  }

  /* set up GPIO configuration */
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_5,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_6,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOE,GPIO_PIN_10,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOG,GPIO_PIN_10,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOO,GPIO_PIN_0,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOO,GPIO_PIN_2,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOO,GPIO_PIN_4,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOO,GPIO_PIN_5,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_0,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_1,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_2,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_3,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_4,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_5,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_6,GPIO_PIN_SEC|GPIO_PIN_NPRIV);
  HAL_GPIO_ConfigPinAttributes(GPIOP,GPIO_PIN_7,GPIO_PIN_SEC|GPIO_PIN_NPRIV);

/* USER CODE BEGIN RIF_Init 1 */

/* USER CODE END RIF_Init 1 */
/* USER CODE BEGIN RIF_Init 2 */

/* USER CODE END RIF_Init 2 */

}

/**
 * @brief   配置系统时钟
 * @param   无
 * @retval  无
 */
void sys_clock_config_debug(void) {
	RCC_OscInitTypeDef rcc_osc_init_struct = { 0 };
	RCC_ClkInitTypeDef rcc_clk_init_struct = { 0 };

	HAL_PWREx_ConfigSupply(PWR_SMPS_SUPPLY);

	rcc_osc_init_struct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	rcc_osc_init_struct.HSIState = RCC_HSI_ON;
	rcc_osc_init_struct.HSIDiv = RCC_HSI_DIV1;
	rcc_osc_init_struct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	rcc_osc_init_struct.PLL1.PLLState = RCC_PLL_NONE;
	rcc_osc_init_struct.PLL2.PLLState = RCC_PLL_NONE;
	rcc_osc_init_struct.PLL3.PLLState = RCC_PLL_NONE;
	rcc_osc_init_struct.PLL4.PLLState = RCC_PLL_NONE;
	HAL_RCC_OscConfig(&rcc_osc_init_struct);

	HAL_RCC_GetClockConfig(&rcc_clk_init_struct);
	if ((rcc_clk_init_struct.CPUCLKSource == RCC_CPUCLKSOURCE_IC1)
			|| (rcc_clk_init_struct.SYSCLKSource == RCC_SYSCLKSOURCE_IC2_IC6_IC11)) {
		rcc_clk_init_struct.ClockType = RCC_CLOCKTYPE_CPUCLK | RCC_CLOCKTYPE_SYSCLK;
		rcc_clk_init_struct.CPUCLKSource = RCC_CPUCLKSOURCE_HSI;
		rcc_clk_init_struct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
		HAL_RCC_ClockConfig(&rcc_clk_init_struct);
	}

	rcc_osc_init_struct.OscillatorType = RCC_OSCILLATORTYPE_NONE;
	rcc_osc_init_struct.PLL1.PLLState = RCC_PLL_ON;
	rcc_osc_init_struct.PLL1.PLLSource = RCC_PLLSOURCE_HSI;
	rcc_osc_init_struct.PLL1.PLLM = 4;
	rcc_osc_init_struct.PLL1.PLLN = 75;
	rcc_osc_init_struct.PLL1.PLLFractional = 0;
	rcc_osc_init_struct.PLL1.PLLP1 = 1;
	rcc_osc_init_struct.PLL1.PLLP2 = 1;
	rcc_osc_init_struct.PLL2.PLLState = RCC_PLL_NONE;
	rcc_osc_init_struct.PLL3.PLLState = RCC_PLL_NONE;
	rcc_osc_init_struct.PLL4.PLLState = RCC_PLL_NONE;
	HAL_RCC_OscConfig(&rcc_osc_init_struct);

	rcc_clk_init_struct.ClockType = RCC_CLOCKTYPE_CPUCLK | RCC_CLOCKTYPE_HCLK
			| RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2
			| RCC_CLOCKTYPE_PCLK5 | RCC_CLOCKTYPE_PCLK4;
	rcc_clk_init_struct.CPUCLKSource = RCC_CPUCLKSOURCE_IC1;
	rcc_clk_init_struct.SYSCLKSource = RCC_SYSCLKSOURCE_IC2_IC6_IC11;
	rcc_clk_init_struct.AHBCLKDivider = RCC_HCLK_DIV2;
	rcc_clk_init_struct.APB1CLKDivider = RCC_APB1_DIV1;
	rcc_clk_init_struct.APB2CLKDivider = RCC_APB2_DIV1;
	rcc_clk_init_struct.APB4CLKDivider = RCC_APB4_DIV1;
	rcc_clk_init_struct.APB5CLKDivider = RCC_APB5_DIV1;
	rcc_clk_init_struct.IC1Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
	rcc_clk_init_struct.IC1Selection.ClockDivider = 2;
	rcc_clk_init_struct.IC2Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
	rcc_clk_init_struct.IC2Selection.ClockDivider = 3;
	rcc_clk_init_struct.IC6Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
	rcc_clk_init_struct.IC6Selection.ClockDivider = 4;
	rcc_clk_init_struct.IC11Selection.ClockSelection = RCC_ICCLKSOURCE_PLL1;
	rcc_clk_init_struct.IC11Selection.ClockDivider = 3;
	HAL_RCC_ClockConfig(&rcc_clk_init_struct);
}

/**
 * @brief   微秒级延时
 * @param   us: 延时时间
 * @retval  无
 */
void sys_delay_us(uint32_t us) {
	uint32_t reload;
	uint32_t ticks;
	uint32_t told;
	uint32_t tnow;
	uint32_t tcnt = 0;

	reload = SysTick->LOAD;
	ticks = us * (SystemCoreClock / 1000000);
	told = SysTick->VAL;

	while (1) {
		tnow = SysTick->VAL;
		if (tnow != told) {
			if (tnow < told) {
				tcnt += told - tnow;
			} else {
				tcnt += reload - tnow + told;
			}

			told = tnow;

			if (tcnt >= ticks) {
				break;
			}
		}
	}
}

// 使能DWT计数器
void DWT_Init(void) {
	static volatile uint8_t dwt_started = 0;

	if (!dwt_started) {
		__disable_irq();  // 禁止中断，防止并发访问

		if (!dwt_started) {  // 双重检查，避免被中断打断后重复执行
			CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
			DWT->CYCCNT = 0;
			DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
			dwt_started = 1;
		}

		__enable_irq();   // 恢复中断
	}
}

// 获取当前周期数
uint32_t dwt_get_cycles(void) {
	return DWT->CYCCNT;
}

// 把CPU周期数转成微秒
uint32_t cycles_to_us(uint32_t cycles) {
	return (uint32_t) ((uint64_t) cycles * 1000000ULL / SystemCoreClock);
}

// 非阻塞LED闪烁函数，需在主循环中持续调用
void led_blink_500ms(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
    static uint32_t last_time = 0;

    uint32_t now = HAL_GetTick();

    if (now - last_time >= 500)
    {
        last_time = now;
        HAL_GPIO_TogglePin(GPIOx, GPIO_Pin);
    }
}

