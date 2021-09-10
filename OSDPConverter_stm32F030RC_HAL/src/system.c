#include "system.h"
///#include "stm32f0xx_hal.h"
#include "stm32f0xx_it.h"

#include "osdp_global.h"
#include "adc.h"
#include "osdp_server.h"
#include "mmodbus.h"


volatile unsigned long GlobalTime               = 0UL;
volatile unsigned long long GlobalTime10us      = 0UL;

unsigned long Time_Error_LED  =         0UL;
unsigned long Time_RS485_LED1 =         0UL;
unsigned long Time_RS485_LED2 =         0UL;

unsigned char Need_Stop_Error_LED  =    0;
unsigned char Need_Stop_RS485_LED1 =    0;
unsigned char Need_Stop_RS485_LED2 =    0;


// Серийный номер
unsigned long serial_number = 0;


TEXTDEVConfig icp_con_IO[ICP_CON_COUNT]; 
// -----------------------------------------------------------------------------
unsigned long GetTickCount()
{
  return GlobalTime;
}

unsigned long long GetGlobalCount()
{
	return GlobalTime10us;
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
  
  // RELAY  
  GPIO_InitStruct.Pin = RELAY1_PIN + RELAY2_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RELAY_PORT, &GPIO_InitStruct);
  
  // RED_LED
  GPIO_InitStruct.Pin = RED_LED1_PIN + RED_LED2_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RED_LED_PORT, &GPIO_InitStruct);
    
  // GREEN_LED
  GPIO_InitStruct.Pin = GREEN_LED1_PIN + GREEN_LED2_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GREEN_LED_PORT, &GPIO_InitStruct);
  
  // BEEP
  GPIO_InitStruct.Pin = BEEP1_PIN + BEEP2_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BEEP_PORT, &GPIO_InitStruct);
  
  
  

  // --------------- IN --------------------------------------------------------
  // Address
  GPIO_InitStruct.Pin = A0_PIN + A1_PIN + A2_PIN + A3_PIN + A4_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(A01234_PORT, &GPIO_InitStruct);
  
  // TAMPER
  GPIO_InitStruct.Pin = TAMPER_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(TAMPER_PORT, &GPIO_InitStruct);
  
  // ACT
  GPIO_InitStruct.Pin = ACT_LED_PIN + ACT_BEEP_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ACT_PORT, &GPIO_InitStruct);
  
  
  
/* // IN
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_EVT_RISGPIO_MODE_INPUTING;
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


// color: SYSTEM_LED_COLOR_RED/SYSTEM_LED_COLOR_GREEN       
// num: SYSTEM_LED_CHANNEL1 / SYSTEM_LED_CHANNEL2
// onoff: SYSTEM_LED_ON / SYSTEM_LED_OFF
void LED_CONTROL(unsigned char color, unsigned char num, unsigned char onoff)
{
  if (!ACT_LED()) {if (SYSTEM_LED_ON == onoff) onoff = SYSTEM_LED_OFF; else onoff = SYSTEM_LED_ON;}
    
  
  switch (color)
  {
    case SYSTEM_LED_COLOR_RED:
         if (SYSTEM_LED_CHANNEL1 == num){   if (SYSTEM_LED_ON == onoff) RED_LED1_ON(); else RED_LED1_OFF(); } 
         if (SYSTEM_LED_CHANNEL2 == num){   if (SYSTEM_LED_ON == onoff) RED_LED2_ON(); else RED_LED2_OFF(); } 
    break;  
    case SYSTEM_LED_COLOR_GREEN:
         if (SYSTEM_LED_CHANNEL1 == num){   if (SYSTEM_LED_ON == onoff) GREEN_LED1_ON(); else GREEN_LED1_OFF(); } 
         if (SYSTEM_LED_CHANNEL2 == num){   if (SYSTEM_LED_ON == onoff) GREEN_LED2_ON(); else GREEN_LED2_OFF(); } 
      break;  
    default:break;  
  }  


}// 



// num: SYSTEM_BEEP_CHANNEL1 / SYSTEM_BEEP_CHANNEL2
// onoff: SYSTEM_BEEP_ON / SYSTEM_BEEP_OFF
void BEEP_CONTROL(unsigned char num, unsigned char onoff)
{
  if (!ACT_BEEP()) {if (SYSTEM_BEEP_ON == onoff) onoff = SYSTEM_BEEP_OFF; else onoff = SYSTEM_BEEP_ON;}
    
  if (SYSTEM_BEEP_CHANNEL1 == num){   if (SYSTEM_BEEP_ON == onoff) BEEP1_ON(); else BEEP1_OFF(); } 
  if (SYSTEM_BEEP_CHANNEL2 == num){   if (SYSTEM_BEEP_ON == onoff) BEEP2_ON(); else BEEP2_OFF(); } 


}// 



                                                           // все вызовы из osdp_server надо с 1 - остальные с 0
void RELAY_CONTROL(unsigned char num, unsigned char onoff, unsigned char supress_reason)
{

  if (!supress_reason) Polling_Reason.relay = 1; 
  
  if (SYSTEM_RELAY_CHANNEL1 == num)
  { Polling_Reason.relay_onoff[num] = onoff;  if (SYSTEM_RELAY_ON == onoff) RELAY1_ON(); else RELAY1_OFF(); } 
  
  else if (SYSTEM_RELAY_CHANNEL2 == num)
  { Polling_Reason.relay_onoff[num] = onoff;  if (SYSTEM_RELAY_ON == onoff) RELAY2_ON(); else RELAY2_OFF(); } 
	
  else // Relays on EXT modbus device
	{
		Polling_Reason.relay_onoff[num] = onoff; 

		for(uint8_t dev_num = 0; dev_num < ICP_CON_COUNT; dev_num++)
		{
			if(num < (icp_con_IO[dev_num].dev_out_count_end + SYSTEM_RELAY_COUNT))
			{
				uint8_t coil_num = num - (dev_num * ICP_CON_OUT_COUNT) - SYSTEM_RELAY_COUNT;
				
				if (SYSTEM_RELAY_ON == onoff) 
				{
				  icp_con_IO[dev_num].out_status |= (1 << coil_num);
				}
				else
				{
				  icp_con_IO[dev_num].out_status &= ~(1 << coil_num);
				}
			}
		}
	}
}


void init_icp_cons(uint8_t icp_con_count)
{
	mmodbus_init(1500); // Я скорректировал библиотеку под наши функции таймингов в systick.
	
	for(uint8_t i = 0; i < icp_con_count; i++)
	{
		icp_con_IO[i].addr = (i + 2);
		icp_con_IO[i].dev_in_count_end = ICP_CON_OUT_COUNT*(i+1);
		icp_con_IO[i].dev_out_count_end = ICP_CON_OUT_COUNT*(i+1);
		icp_con_IO[i].out_status = 0;
		icp_con_IO[i].offline = 0;
	}
}












unsigned char tamper_state = 0;

void Process_Tamper(void)
{
  unsigned char tmp_tamper;
  
  
  tmp_tamper = TAMPER();
  ////if (tmp_tamper)// сработала защита
  ////{
    
    if (tmp_tamper != tamper_state)
    {
      Polling_Reason.tamper = 1;
      
      if (tmp_tamper)
             Polling_Reason.tamper_state = TAMPER_STATE_ON;
      else   Polling_Reason.tamper_state = TAMPER_STATE_OFF;
      
    }  
  
  ////}  

  tamper_state = tmp_tamper;// актуализируем состояние защелки

}


/*

unsigned char LowPower(void)
{
  unsigned char res = 0;
  
  if (U_Power<(CRITICAL_U_POWER_ADC)) res = 1; 
  
  return res;

}
*/

// 
//    U_in = (U_adc *3.3)/4096     * (1/0.0996)
//
//    ERROR = U < 9 В

//  в единицах АЦП =>    123.6247*U_in = U_adc
//  1112 ед. АЦП соотв. 9 В

#define CRITICAL_U_POWER_ADC 1112
#define DELTA_CRITICAL_U_POWER_ADC 50

unsigned long critical_power = 0;

unsigned char LowPower(void)
{
  unsigned char res = POWER_STATE_NORMAL;
  
  if (U_Power<(CRITICAL_U_POWER_ADC)) {critical_power = res = POWER_STATE_FAILURE;} // абсолютно ставим низкое питание
  else {// выше 9 вольт
          if (critical_power) 
          {  
            if (U_Power > (CRITICAL_U_POWER_ADC + DELTA_CRITICAL_U_POWER_ADC)) // проверяем гистерезис
            {critical_power = res = POWER_STATE_NORMAL;} // если выше 9 с копейками - то отсутствие питания снимаем
            else
            {                 res = POWER_STATE_FAILURE;} // считаем что хоть и выше 9 вольт, но не сильно и не снимаем флаг  
          }  
       }// else
  
  return res;

}


