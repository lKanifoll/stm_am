#include "adc.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_adc.h"




ADC_HandleTypeDef hadc;




void Init_ADC(void)
{
  
  //ADC_InitTypeDef     ADC_InitStructure;
  GPIO_InitTypeDef    GPIO_InitStruct;
  //DMA_InitTypeDef     DMA_InitStructure;
  
  
  
  __HAL_RCC_GPIOA_CLK_ENABLE();  
  __HAL_RCC_GPIOB_CLK_ENABLE(); 
  __HAL_RCC_ADC1_CLK_ENABLE();
  __HAL_RCC_DMA1_CLK_ENABLE();
  
  
    // PA0-5
    GPIO_InitStruct.Pin = GPIO_PIN_0 + GPIO_PIN_1 + GPIO_PIN_2 + GPIO_PIN_3 + GPIO_PIN_4 + GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
    // PB0
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  

  
 /*
    // Настройки DMA
    DMA_DeInit(DMA1_Channel1);
    // Данные будем брать из регистра данных ADC1
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(ADC1->DR);
    // Переправлять данные будем в переменную ADC_Result
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)&ADC_Result;
    // Передача данных из периферии в память
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    // Размер буфера
    DMA_InitStructure.DMA_BufferSize = 1;
    // Адрес источника данных не инкрементируем - он всегда один и 
    // тот же
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    // Аналогично, и с памятью
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Disable;
    // Настройки размера данных
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);
 
    // Включаем первый канал DMA1
    DMA_Cmd(DMA1_Channel1, ENABLE);
 */
 
 
    // Калибровка АЦП
/////    ADC_VoltageRegulatorCmd(ADC1, ENABLE);
/////    ADC_SelectCalibrationMode(ADC1, ADC_CalibrationMode_Single);
/////    ADC_StartCalibration(ADC1);


/*
    ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;                                                                    
    ADC_CommonInitStructure.ADC_Clock = ADC_Clock_AsynClkMode;                    
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;             
    ADC_CommonInitStructure.ADC_DMAMode = ADC_DMAMode_OneShot;                  
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = 0;          
    ADC_CommonInit(ADC1, &ADC_CommonInitStructure);
 
    // Включаем работу ДМА через АЦП
//    ADC_DMACmd(ADC1, ENABLE);
//    ADC_DMAConfig(ADC1, ADC_DMAMode_Circular);
 
//    while(ADC_GetCalibrationStatus(ADC1) != RESET );
 
    // Продолжается настройка АЦП
    ADC_InitStructure.ContinuousConvMode = ContinuousConvMode_Enable;
    ADC_InitStructure.Resolution = ADC_RESOLUTION_12B; 
    ADC_InitStructure.ExternalTrigConvEvent = ADC_ExternalTrigConvEvent_0;         
    ADC_InitStructure.ExternalTrigEventEdge = ADC_ExternalTrigEventEdge_None;
    ADC_InitStructure.DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.OverrunMode = ADC_OverrunMode_Disable;   
    ADC_InitStructure.AutoInjMode = ADC_AutoInjec_Disable;  
    ADC_InitStructure.NbrOfRegChannel = 1;  
  
    ADC_StructInit(&ADC_InitStructure);
  
  
  
  */  
  
 /*  
   
  ADC_ChannelConfTypeDef sConfig;
 
 
  hadc.Instance = ADC1;
  hadc.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc.Init.Resolution = ADC_RESOLUTION_12B;
  hadc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc.Init.ScanConvMode = ADC_SCAN_DIRECTION_FORWARD;
  hadc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc.Init.LowPowerAutoWait = DISABLE;
  hadc.Init.LowPowerAutoPowerOff = DISABLE;
  hadc.Init.ContinuousConvMode = DISABLE;
  hadc.Init.DiscontinuousConvMode = DISABLE;
  hadc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc.Init.DMAContinuousRequests = DISABLE;
  hadc.Init.Overrun = ADC_OVR_DATA_PRESERVED;
   
  if (HAL_ADC_Init(&hadc) != HAL_OK)
  {
  }
  
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = ADC_RANK_CHANNEL_NUMBER;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_10;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_11;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_12;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_13;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_14;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

  sConfig.Channel = ADC_CHANNEL_15;
  if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
  {
  }

   
  */
  
}


void ADC_Enable(void)
{
/* (1) Ensure that ADRDY = 0 */
/* (2) Clear ADRDY */
/* (3) Enable the ADC */
/* (4) Wait until ADC ready */
  
  if ((ADC1->ISR & ADC_ISR_ADRDY) != 0) /* (1) */
  {
    ADC1->ISR |= ADC_ISR_ADRDY; /* (2) */
  }
  
  ADC1->CR |= ADC_CR_ADEN; /* (3) */
  
  while ((ADC1->ISR & ADC_ISR_ADRDY) == 0) /* (4) */
  {
    /* For robust implementation, add here time-out management */
  }
}


void ADC_Disable(void)
{
/* (1) Stop any ongoing conversion */
/* (2) Wait until ADSTP is reset by hardware i.e. conversion is stopped */
/* (3) Disable the ADC */
/* (4) Wait until the ADC is fully disabled */
  
  ADC1->CR |= ADC_CR_ADSTP; /* (1) */
  
  while ((ADC1->CR & ADC_CR_ADSTP) != 0) /* (2) */
  {
    /* For robust implementation, add here time-out management */
  }
  
  ADC1->CR |= ADC_CR_ADDIS; /* (3) */
  
  while ((ADC1->CR & ADC_CR_ADEN) != 0) /* (4) */
  {
    /* For robust implementation, add here time-out management */
  }
}  


void ADC_Clock_Selection(void)
{
/* This code selects the HSI14 as clock source. */
/* (1) Enable the peripheral clock of the ADC */
/* (2) Start HSI14 RC oscillator */
/* (3) Wait HSI14 is ready */
/* (4) Select HSI14 by writing 00 in CKMODE (reset value) */
  
  RCC->APB2ENR |= RCC_APB2ENR_ADC1EN; /* (1) */
  
  RCC->CR2 |= RCC_CR2_HSI14ON; /* (2) */
  
  while ((RCC->CR2 & RCC_CR2_HSI14RDY) == 0) /* (3) */
  {
    /* For robust implementation, add here time-out management */
  }
  
  //ADC1->CFGR2 &= (~ADC_CFGR2_CKMODE); /* (4) */
  
}


void ADC_Calibration()
{
/* (1) Ensure that ADEN = 0 */
/* (2) Clear ADEN by setting ADDIS*/
/* (3) Clear DMAEN */
/* (4) Launch the calibration by setting ADCAL */
/* (5) Wait until ADCAL=0 */
  
  if ((ADC1->CR & ADC_CR_ADEN) != 0) /* (1) */
  {
    ADC1->CR |= ADC_CR_ADDIS; /* (2) */
  }
  
  while ((ADC1->CR & ADC_CR_ADEN) != 0)
  {
  /* For robust implementation, add here time-out management */
  }
  
  ADC1->CFGR1 &= ~ADC_CFGR1_DMAEN; /* (3) */
  
  ADC1->CR |= ADC_CR_ADCAL; /* (4) */
  
  while ((ADC1->CR & ADC_CR_ADCAL) != 0) /* (5) */
  {
    /* For robust implementation, add here time-out management */
  }

}


void ADC1_IRQHandler(void)
{


}