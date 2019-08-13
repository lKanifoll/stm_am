#include "system.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_it.h"


unsigned long serial_number = 0;  

volatile unsigned long GlobalTime = 0UL;
volatile unsigned long long GlobalTime10us = 0UL;


// -----------------------------------------------------------------------------
unsigned long GetTickCount()
{
  return GlobalTime;
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
void Delay(unsigned long ms)
{
  unsigned long dw = GetTickCount();
  while ((GetTickCount()-dw) < ms);

}
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
void GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  
  // --------------- OUT -------------------------------------------------------
  // LED

  GPIO_InitStruct.Pin = LED_LINK1_PIN + LED_LINK2_PIN + LED_ERROR_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_LINK_PORT, &GPIO_InitStruct);

  // --------------- IN --------------------------------------------------------
  // Address
  GPIO_InitStruct.Pin = A0_PIN + A1_PIN + A2_PIN + A3_PIN + A4_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(A01234_PORT, &GPIO_InitStruct);
  
  // TAMPER
  GPIO_InitStruct.Pin = TAMPER_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(TAMPER_PORT, &GPIO_InitStruct);
  
  
  
/* // IN
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);
*/
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
void SystemClock_Config(void)
{

  RCC_OscInitTypeDef RCC_OscInitStruct;
  RCC_ClkInitTypeDef RCC_ClkInitStruct;
  
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL4;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }


  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    _Error_Handler(__FILE__, __LINE__);
  }

    /**Configure the Systick interrupt time 
    */
  //HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/100000);

    /**Configure the Systick 
    */
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);

  /* SysTick_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(SysTick_IRQn, 0, 0);
}
// -----------------------------------------------------------------------------



void _Error_Handler(char *file, int line)
{

  SwitchOnLEDs();


  while(1)
  {
  }
}



// -----------------------------------------------------------------------------
// выключение всех USER LEDs
void SwitchOffLEDs()
{
  LED_ERROR_OFF();
  LED_LINK1_OFF();
  LED_LINK2_OFF();
  

}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Включение всех USER LEDs
void SwitchOnLEDs()
{
  LED_ERROR_ON();
  LED_LINK1_ON();
  LED_LINK2_ON();  
}
// -----------------------------------------------------------------------------









