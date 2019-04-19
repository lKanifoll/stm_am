#include "adc.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_adc.h"

#define NUMBER_OF_ADC_CHANNEL 7

unsigned short ADC_Array[NUMBER_OF_ADC_CHANNEL] = {0,0,0,0,0,0,0};
unsigned long CurrentChannel = 0;



// predefinition
void  ConfigureGPIOforADC(void);
void SetClockForADC(void);
void  CalibrateADC(void);
void ConfigureADC(void);
void EnableADC(void);
void DisableADC(void);



void Init_ADC(void)
{
  __HAL_RCC_ADC1_CLK_ENABLE();
 // __HAL_RCC_DMA1_CLK_ENABLE();
  
  
    ConfigureGPIOforADC();
    SetClockForADC();
    ConfigureADC();
    CalibrateADC();
    EnableADC();
    CurrentChannel = 0; /* Initializes the CurrentChannel */
    ADC1->CR |= ADC_CR_ADSTART; /* start the ADC conversions */

    
    
}

void  ConfigureGPIOforADC(void)
{
  GPIO_InitTypeDef    GPIO_InitStruct;
 
  __HAL_RCC_GPIOA_CLK_ENABLE();  
  __HAL_RCC_GPIOB_CLK_ENABLE(); 
  
  
    // PA0-5
    GPIO_InitStruct.Pin = GPIO_PIN_0 + GPIO_PIN_1 + GPIO_PIN_2 + GPIO_PIN_3 + GPIO_PIN_4 + GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
    // PB0
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);



}


void SetClockForADC(void)
{
  /* (1) Enable the peripheral clock of the ADC and SYSCFG */
  RCC->APB2ENR |= RCC_APB2ENR_ADC1EN | RCC_APB2ENR_SYSCFGEN; /* (1) */
}


void  CalibrateADC(void)
{
  /* (1) Ensure that ADEN = 0 */
  /* (2) Clear ADEN */ 
  /* (3) Set ADCAL=1 */
  /* (4) Wait until EOCAL=1 */
  /* (5) Clear EOCAL */
  //if ((ADC1->CR & ADC_CR_ADEN) != 0) /* (1) */
  //{
  //  ADC1->CR &= (uint32_t)(~ADC_CR_ADEN);  /* (2) */  
  //}
  //ADC1->CR |= ADC_CR_ADCAL; /* (3) */
  //while ((ADC1->ISR & ADC_ISR_EOC) == 0) /* (4) */
  //{
    /* For robust implementation, add here time-out management */
  //}
  //ADC1->ISR |= ADC_ISR_EOC; /* (5) */
  
  
  
  
  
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



void ConfigureADC(void)
{
  /* (1) Select HSI16 by writing 00 in CKMODE (reset value) */ 
  /* (2) Select the continuous mode and scanning direction */
  /* (3) Select CHSEL4, CHSEL9 and CHSEL17 */
  /* (4) Select a sampling mode of 111 i.e. 239.5 ADC clk to be greater than 5 us */
  /* (5) Enable interrupts on EOC, EOSEQ and overrrun */
  /* (6) Wake-up the VREFINT (only for VLCD, Temp sensor and VRefInt) */
  //ADC1->CFGR2 &= ~ADC_CFGR2_CKMODE; /* (1) */
  
  // Wait conversion mode + Continuous mode + Scan sequence direction
  ADC1->CFGR1 |= ADC_CFGR1_WAIT |ADC_CFGR1_CONT | ADC_CFGR1_SCANDIR; /* (2) */
  
  // каналы  - количество NUMBER_OF_ADC_CHANNEL
  ADC1->CHSELR = ADC_CHSELR_CHSEL8 | ADC_CHSELR_CHSEL10 | ADC_CHSELR_CHSEL11 | ADC_CHSELR_CHSEL12 | ADC_CHSELR_CHSEL13| ADC_CHSELR_CHSEL14 | ADC_CHSELR_CHSEL15;             /* (3) */
 
  // sampling time
  ADC1->SMPR |= ADC_SMPR_SMP_0 | ADC_SMPR_SMP_1 | ADC_SMPR_SMP_2; /* (4) */
  
  // end of conversion interrupt + overrun inteerrupt + end of conversion sequence einterrupt
  ADC1->IER = ADC_IER_EOCIE | ADC_IER_EOSEQIE | ADC_IER_OVRIE; /* (5) */
  
  // V ref int enable
  ADC->CCR |= ADC_CCR_VREFEN; /* (6) */

  /* Configure NVIC for ADC */
  /* (1) Enable Interrupt on ADC */
  /* (2) Set priority for ADC */
  NVIC_EnableIRQ(ADC1_COMP_IRQn); /* (1) */
  NVIC_SetPriority(ADC1_COMP_IRQn,0); /* (2) */
}


void EnableADC(void)
{
  /* (1) Enable the ADC */
  /* (2) Wait until ADC ready if AUTOFF is not set */
  ADC1->CR |= ADC_CR_ADEN; /* (1) */
  if ((ADC1->CFGR1 &  ADC_CFGR1_AUTOFF) == 0)
  {
    while ((ADC1->ISR & ADC_ISR_ADRDY) == 0) /* (2) */
    {
      /* For robust implementation, add here time-out management */
    }
  }
}

void DisableADC(void)
{
  /* (1) Ensure that no conversion on going */
  /* (2) Stop any ongoing conversion */
  /* (3) Wait until ADSTP is reset by hardware i.e. conversion is stopped */
  /* (4) Disable the ADC */
  /* (5) Wait until the ADC is fully disabled */
  if ((ADC1->CR & ADC_CR_ADSTART) != 0) /* (1) */
  {
    ADC1->CR |= ADC_CR_ADSTP; /* (2) */
  }
  while ((ADC1->CR & ADC_CR_ADSTP) != 0) /* (3) */
  {
     /* For robust implementation, add here time-out management */
  }
  ADC1->CR |= ADC_CR_ADDIS; /* (4) */
  while ((ADC1->CR & ADC_CR_ADEN) != 0) /* (5) */
  {
    /* For robust implementation, add here time-out management */
  }  
}









void ADC1_IRQHandler(void)
{
 // ADC_Array[0] = ADC1->DR; 
  if ((ADC1->ISR & (ADC_ISR_EOC | ADC_ISR_EOSEQ | ADC_ISR_OVR)) == 0) /* Check if one the expected flag is set */
  {
    //error |= ERROR_UNEXPECTED_ADC_IT; /* Report an error */
  }
  else
  {
    if ((ADC1->ISR & ADC_ISR_OVR) != 0)  /* Check OVR has triggered the IT */
    {
      ADC1->ISR |= ADC_ISR_EOC | ADC_ISR_EOSEQ | ADC_ISR_OVR; /* Clear all pending flags */
      ADC1->CR |= ADC_CR_ADSTP; /* Stop the sequence conversion */
      /* the data in the DR is considered as not valid */
    }
    else
    {
      if ((ADC1->ISR & ADC_ISR_EOC) != 0)  /* Check EOC has triggered the IT */
      {
        ADC_Array[CurrentChannel] = ADC1->DR; /* Read data and clears EOC flag */
        CurrentChannel++;  /* Increment the index on ADC_array */        
      }
      if ((ADC1->ISR & ADC_ISR_EOSEQ) != 0)  /* Check EOSEQ has triggered the IT */
      {
        ADC1->ISR |= ADC_ISR_EOSEQ; /* Clear the pending bit */
        CurrentChannel = 0; /* Reinitialize the CurrentChannel */
       
      }
    }
  }

}