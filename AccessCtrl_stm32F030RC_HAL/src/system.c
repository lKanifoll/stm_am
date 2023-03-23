#include "system.h"
///////////////////////////#include "stm32f0xx_hal.h"
#include "stm32f0xx_it.h"

#include "uart.h"
#include "adc.h"

volatile unsigned long GlobalTime = 0UL;
volatile unsigned long long GlobalTime10us = 0UL;

// -----------------------------------------------------------------------------
unsigned long GetTickCount()
{
  return GlobalTime;
}
// -----------------------------------------------------------------------------




void Delay(unsigned long ms)
{
  unsigned long dw = GetTickCount();
  while ((GetTickCount()-dw) < ms);

}

// -----------------------------------------------------------------------------
void GPIO_Init(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  
  
  /* GPIO Ports Clock Enable */
//  __HAL_RCC_GPIOC_CLK_ENABLE();
//  __HAL_RCC_GPIOA_CLK_ENABLE();
//  __HAL_RCC_GPIOB_CLK_ENABLE();

  
  { // для лампочек - временно
      
  
    
    // PA1
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // PB14
    GPIO_InitStruct.Pin = GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);    
    
  }
  
  
  // для связи с распберри
    GPIO_InitStruct.Pin = RASPBERRY_GPIO11_PIN + RASPBERRY_GPIO27_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(RASPBERRY_GPIO_PORT, &GPIO_InitStruct);    
  
  
  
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
  UART2_TX_OFF();
  UART3_TX_OFF();
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Включение всех USER LEDs
void SwitchOnLEDs()
{
  UART2_TX_ON();
  UART3_TX_ON();
}
// -----------------------------------------------------------------------------





// 
//    U_in = (U_adc *3.3)/4096     * (1/0.0996)
//
//    ERROR = U < 9 В

//  в единицах АЦП =>    123.6247*U_in = U_adc
//  1112 ед. АЦП соотв. 9 В

#define CRITICAL_U_POWER_ADC 900
#define DELTA_CRITICAL_U_POWER_ADC 50

unsigned long critical_power = 0;

unsigned char LowPower(void)
{
  unsigned char res = POWER_STATE_NORMAL;
  
  if (U_Power<(CRITICAL_U_POWER_ADC)) 
	{
			res = POWER_STATE_FAILURE;
			critical_power = res;
	} // абсолютно ставим низкое питание
  else {// выше 9 вольт
          if (critical_power) 
          {  
            if (U_Power > (CRITICAL_U_POWER_ADC + DELTA_CRITICAL_U_POWER_ADC)) // проверяем гистерезис
            {
								res = POWER_STATE_NORMAL;
								critical_power = res;
						} // если выше 9 с копейками - то отсутствие питания снимаем
            else
            {                 
								res = POWER_STATE_FAILURE;
						} // считаем что хоть и выше 9 вольт, но не сильно и не снимаем флаг  
          }  
       }// else
  
  
  
  return res;

}



