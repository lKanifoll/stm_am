#include "adc.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_adc.h"
#include "osdp_server.h"

#define NUMBER_OF_ADC_CHANNEL 7


// так договорились
#define ADC_BUF_IND_AI8  0
#define ADC_BUF_IND_AI10 1
#define ADC_BUF_IND_AI11 2
#define ADC_BUF_IND_AI12 3
#define ADC_BUF_IND_AI13 4
#define ADC_BUF_IND_AI14 5
#define ADC_BUF_IND_AI15 6



volatile unsigned short ADC_Array[NUMBER_OF_ADC_CHANNEL] = {0,0,0,0,0,0,0};
unsigned long CurrentChannel = 0;

unsigned short ADC_complete = 0;

unsigned char success_measurement = 0;

unsigned short U_Power = 0xFFFF;


// predefinition
void ConfigureGPIOforADC(void);
void SetClockForADC(void);
void CalibrateADC(void);
void ConfigureADC(void);
void EnableADC(void);
void DisableADC(void);



void Init_ADC(void)
{
  __HAL_RCC_ADC1_CLK_ENABLE();// предвключение, чтоб CR=0
 
    ADC1->CR = 0;
    
    CurrentChannel = 0; // Initializes the CurrentChannel 
    
    // ножки
    ConfigureGPIOforADC();
    
    // CLK Enable (но мы то знаем, что выше мы уже)
    SetClockForADC();
    // тут весь конфиг
    ConfigureADC();
    // при выключеном АЦП производим калибровку
    CalibrateADC();
    // включаем АЦП
    EnableADC();
    // Запускаем конверсию (если я ничего не сломал, то она бесконечная)    
    ADC1->CR |= ADC_CR_ADSTART; /* start the ADC conversions */

    
    
}

void  ConfigureGPIOforADC(void)
{
  GPIO_InitTypeDef    GPIO_InitStruct;
 
  __HAL_RCC_GPIOC_CLK_ENABLE();  
  __HAL_RCC_GPIOB_CLK_ENABLE(); 
  
  
    // PC0-5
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
  // (1) Enable the peripheral clock of the ADC and SYSCFG 
  RCC->APB2ENR |= RCC_APB2ENR_ADC1EN | RCC_APB2ENR_SYSCFGEN; 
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
  ADC1->CFGR1 |= ADC_CFGR1_WAIT | ADC_CFGR1_CONT ;//| ADC_CFGR1_SCANDIR; /* (2) */
  
  // каналы  - количество NUMBER_OF_ADC_CHANNEL (сами задали, исходя из схемы)
  ADC1->CHSELR = ADC_CHSELR_CHSEL8  | ADC_CHSELR_CHSEL10 | ADC_CHSELR_CHSEL11 \
               | ADC_CHSELR_CHSEL12 | ADC_CHSELR_CHSEL13 | ADC_CHSELR_CHSEL14 \
               | ADC_CHSELR_CHSEL15;             /* (3) */
 
  // sampling time
  ADC1->SMPR |= ADC_SMPR_SMP_0 | ADC_SMPR_SMP_1 | ADC_SMPR_SMP_2; /* (4) */
  
  // end of conversion interrupt + overrun inteerrupt + end of conversion sequence einterrupt
  ADC1->IER = ADC_IER_EOCIE | ADC_IER_EOSEQIE;// | ADC_IER_OVRIE; /* (5) */

  
  // V ref int enable
  //ADC->CCR |= ADC_CCR_VREFEN; /* (6) */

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
  
  if ((ADC1->ISR & (ADC_ISR_EOC | ADC_ISR_EOSEQ | ADC_ISR_OVR)) == 0) // Check if one the expected flag is set 
  {
    //error |= ERROR_UNEXPECTED_ADC_IT; // Report an error 
  }
  else
  {
    if ((ADC1->ISR & ADC_ISR_OVR) != 0)  // Check OVR has triggered the IT
    {
      ADC1->ISR |= ADC_ISR_EOC | ADC_ISR_EOSEQ | ADC_ISR_OVR; // Clear all pending flags 
      ADC1->CR |= ADC_CR_ADSTP; // Stop the sequence conversion 
      // the data in the DR is considered as not valid 
    }
    else
    {
      if ((ADC1->ISR & ADC_ISR_EOC) != 0)  // Check EOC has triggered the IT 
      {
      //  ADC_Array[CurrentChannel] = ADC1->DR; // Read data and clears EOC flag 
      //  CurrentChannel++;  // Increment the index on ADC_array         
        __NOP(); // тут ставить брейкпоинт
        ADC_Array[CurrentChannel++] = ADC1->DR; 
      }
      if ((ADC1->ISR & ADC_ISR_EOSEQ) != 0)  // Check EOSEQ has triggered the IT
      {
        ADC1->ISR |= ADC_ISR_EOSEQ; // Clear the pending bit
        CurrentChannel = 0; // Reinitialize the CurrentChannel
        ADC_complete = 1;
       
      }
       
    }
  }

}













#define DELTA_ADC 200

#define DELTA_ADC_SENS 400

unsigned char Validate_SENS(unsigned short input)
{
  unsigned char res = 0;
  
  if (input<(ADC_SENS_BREAK + DELTA_ADC_SENS))
  {
    res = VAL_SENS_BREAK; 
  }  
  else
  {
    if ((input>(ADC_SENS_1 - DELTA_ADC_SENS))&&(input<(ADC_SENS_1 + DELTA_ADC_SENS)))
    {
      res = VAL_SENS_1; 
    }  
    else
    {
      if ((input>(ADC_SENS_0 - DELTA_ADC_SENS))&&(input<(ADC_SENS_0 + DELTA_ADC_SENS)))
      {
        res = VAL_SENS_0;
      }
      else
      {
        if (input>(ADC_SENS_SHORTCUT - DELTA_ADC_SENS))
        {
          res = VAL_SENS_SHORTCUT;
        }  
      }  

    }   
  }  

    
  return res;
  
}


unsigned char Validate_EXIT(unsigned short input)
{
  unsigned char res = 0;
  
  if (input<(ADC_EXIT_SHORTCUT + DELTA_ADC))
  {
    res = VAL_EXIT_SHORTCUT; 
  }  
  else
  {
    if ((input>(ADC_EXIT_1 - DELTA_ADC))&&(input<(ADC_EXIT_1 + DELTA_ADC)))
    {
      res = VAL_EXIT_1; 
    }  
    else
    {
      if ((input>(ADC_EXIT_0 - DELTA_ADC))&&(input<(ADC_EXIT_0 + DELTA_ADC)))
      {
        res = VAL_EXIT_0;
      }
      else
      {
        if (input>(ADC_EXIT_BREAK - DELTA_ADC))
        {
          res = VAL_EXIT_BREAK;
        }  
      }  
    }   
  }  

  
  return res;

}








unsigned char Validate_DOOR(unsigned short input)
{
  unsigned char res = 0;

  if (input<(ADC_DOOR_SHORTCUT + DELTA_ADC))
  {
    res = VAL_DOOR_SHORTCUT; 
  }  
  else
  {
    if ((input>(ADC_DOOR_1 - DELTA_ADC))&&(input<(ADC_DOOR_1 + DELTA_ADC)))
    {
      res = VAL_DOOR_1; 
    }  
    else
    {
      if ((input>(ADC_DOOR_0 - DELTA_ADC))&&(input<(ADC_DOOR_0 + DELTA_ADC)))
      {
        res = VAL_DOOR_0;
      }
      else
      {
        if (input>(ADC_DOOR_BREAK - DELTA_ADC))
        {
          res = VAL_DOOR_BREAK;
        }  
      }  
    }   
  }  
  
  return res;
  
}



#define VALIDATE_TYPE_SENS 0
#define VALIDATE_TYPE_EXIT 1
#define VALIDATE_TYPE_DOOR 2

unsigned char Validate(unsigned char type, unsigned short input)
{

  unsigned char res = 0; 
  switch (type)
  {
    case VALIDATE_TYPE_SENS: res = Validate_SENS(input); break;
    case VALIDATE_TYPE_EXIT: res = Validate_EXIT(input); break;
    case VALIDATE_TYPE_DOOR: res = Validate_DOOR(input); break;
  
  } 

  return res;
}





// SENS1 EXT1  DOOR1
//  AI10  AI14  AI12  
//
// SENS2 EXT2  DOOR2
//  AI11  AI8  AI15  


void Process_ADC(void)
{
  
  if (ADC_complete)
  {
    ADC_complete = 0;
 

    U_Power = ADC_Array[ADC_BUF_IND_AI13];
    
    //sens
    Istatr.di[ISTATR_BUF_IND_AI10] = Validate(VALIDATE_TYPE_SENS , ADC_Array[ADC_BUF_IND_AI10]);
    //exit
    Istatr.di[ISTATR_BUF_IND_AI14] = Validate(VALIDATE_TYPE_EXIT , ADC_Array[ADC_BUF_IND_AI14]);
    // door
    Istatr.di[ISTATR_BUF_IND_AI12] = Validate(VALIDATE_TYPE_DOOR , ADC_Array[ADC_BUF_IND_AI12]);

    // sens
    Istatr.di[ISTATR_BUF_IND_AI11] = Validate(VALIDATE_TYPE_SENS , ADC_Array[ADC_BUF_IND_AI11]);
    // exit
    Istatr.di[ISTATR_BUF_IND_AI8]  = Validate(VALIDATE_TYPE_EXIT , ADC_Array[ADC_BUF_IND_AI8]);
    // door
    Istatr.di[ISTATR_BUF_IND_AI15] = Validate(VALIDATE_TYPE_DOOR , ADC_Array[ADC_BUF_IND_AI15]);
    
    
    if (success_measurement < 2) {success_measurement++;}
    
  }  
  
}