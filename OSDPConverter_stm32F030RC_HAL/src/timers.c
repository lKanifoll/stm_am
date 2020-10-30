#include "timers.h" 
#include "stm32f0xx_hal.h"
#include "wiegand.h"
#include "system.h" 
/*
void Init_Ext_Int(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  
  
  __HAL_RCC_GPIOB_CLK_ENABLE();
  
  // PB14
  GPIO_InitStruct.Pin = GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);   
  
  SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI14_PB; 
  
  EXTI->IMR |= EXTI_IMR_MR14; 
  EXTI->RTSR |= EXTI_RTSR_TR14; 

  EXTI->PR |= EXTI_PR_PR14;


  NVIC_EnableIRQ(EXTI4_15_IRQn);
  NVIC_SetPriority(EXTI4_15_IRQn,0);
  

}
*/


void Init_Timer1(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  

  // включаем тактирование портов и таймера
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_TIM1_CLK_ENABLE();

    //              - READER 2 -

  // PA3
  GPIO_InitStruct.Pin = GPIO_PIN_11 + GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF2_TIM1;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct); 
  

  // TIM1
  // прилинкуем 3 4 каналы
  TIM1->CCMR2 |= TIM_CCMR2_CC3S_0 + TIM_CCMR2_CC4S_0; //| TIM_CCMR1_IC1F_0 | TIM_CCMR1_IC1F_1; /* (1)*/ - без фильтров

  TIM1->CCER |= TIM_CCER_CC3E + TIM_CCER_CC4E;  // разрешим по 3 4 каналу

  TIM1->DIER |= TIM_DIER_CC3IE + TIM_DIER_CC4IE;  // разрешим прерывание

  TIM1->PSC =48-1;//CPU_F / ();// прескалер 

  
  //TIM1 ->
  
  TIM1->CCER |= TIM_CCER_CC3P+TIM_CCER_CC3NP; // оба фронта
  TIM1->CCER |= TIM_CCER_CC4P+TIM_CCER_CC4NP; // оба фронта
  
  
  TIM1->CR1 |= TIM_CR1_CEN; // энабля
  


  
  // теперь прерывание и приоритет
  
  NVIC_EnableIRQ(TIM1_CC_IRQn); 

  NVIC_SetPriority(TIM1_CC_IRQn,0); 
  
  

}




void Init_Timer15(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;
  
  // включаем тактирование портов и таймера
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_TIM15_CLK_ENABLE();

 //              - READER 1 -
  // PB14
  GPIO_InitStruct.Pin = GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF1_TIM15;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); 
 
  
  // PA3
  GPIO_InitStruct.Pin = GPIO_PIN_3;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF0_TIM15;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct); 
  

  
  
  // TIM15
  // прилинкуем 1 2 каналы
  TIM15->CCMR1 |= TIM_CCMR1_CC1S_0 + TIM_CCMR1_CC2S_0; //| TIM_CCMR1_IC1F_0 | TIM_CCMR1_IC1F_1;  - без фильтров

  TIM15->CCER |= TIM_CCER_CC1E + TIM_CCER_CC2E;  // разрешим по 1 2 каналу

  TIM15->CCER &= ~ (TIM_CCER_CC1P | TIM_CCER_CC2P);
  
  
  TIM15->CCER |= TIM_CCER_CC1P+TIM_CCER_CC1NP; // оба фронта
  TIM15->CCER |= TIM_CCER_CC2P+TIM_CCER_CC2NP; // оба фронта
  
  TIM15->DIER |= TIM_DIER_CC1IE + TIM_DIER_CC2IE;  // разрешим прерывание

  TIM15->CR1 |= TIM_CR1_CEN; // энабля
    
  NVIC_EnableIRQ(TIM15_IRQn); 

  NVIC_SetPriority(TIM15_IRQn,0); 
  

  
  
  


  
  //MX_TIM15_Init();

  //NVIC_EnableIRQ(TIM15_IRQn); 

  //NVIC_SetPriority(TIM15_IRQn,0); 

}




void Init_Timers(void)
{
  
  Init_Timer15(); // это первый ридер
  
  Init_Timer1(); // это второй ридер
  
}

// debug
volatile unsigned long count_ch3_1 = 0;
volatile unsigned long count_ch4_0 = 0;
volatile unsigned long count_ch1_0 = 0;
volatile unsigned long count_ch2_1 = 0;
////////


unsigned long counter=0;


unsigned char rise1 = 0;
unsigned char rise2 = 0;
unsigned char rise3 = 0;
unsigned char rise4 = 0;

unsigned short backCCR1 = 0;
unsigned short backCCR2 = 0;
unsigned short backCCR3 = 0;
unsigned short backCCR4 = 0;


#define MIN_TICK_PULSE 10



/*
volatile unsigned long back_CCR1=0;
volatile unsigned long back_CCR2=0;
volatile unsigned long back_CCR3=0;
volatile unsigned long back_CCR4=0;
*/

////////////////////////////// READER-1 ////////////////////////////////////////
void TIM15_IRQHandler(void)
{
unsigned char idx = 0;  
unsigned short counter;
unsigned short delta;


  //TIM15->SR &= ~TIM_SR_UIF;
  if ((TIM15->SR & TIM_SR_CC1IF) != 0)
  {
    if ((TIM15->SR & TIM_SR_CC1OF) != 0) // Check the overflow 
    {
       TIM15->SR &= ~(TIM_SR_CC1OF | TIM_SR_CC1IF); // Clear the flags 
       return;
    }
    
    count_ch1_0++;// debug info
   
    TIM15->SR &= ~TIM_SR_CC1IF;
    
    
    //counter = TIM15->CCR1;
    // --------- защита от от small width pulse ------------
    if (!rise1)
    {
      rise1 = 1;
      backCCR1 = TIM15->CCR1; 
    }  
    else
    {
      rise1 = 0;
      counter = TIM15->CCR1;
      if (counter > backCCR1)
           delta = counter - backCCR1;
      else delta = 0xFFFF - backCCR1 + counter;
      
      if (delta >MIN_TICK_PULSE)
      {
        if (!card_array_length[idx]) time_start_card[idx] = GlobalTime;
        card_array_channel[idx][card_array_length[idx]++] = 0;
    
        time_last_card[idx] = GlobalTime;      
      }  
      
    }// else   
    

  }// int 1  
  
    
  // --------- защита от от small width pulse ------------  
  if ((TIM15->SR & TIM_SR_CC2IF) != 0)
  {
    if ((TIM15->SR & TIM_SR_CC2OF) != 0) // Check the overflow 
    {
       TIM15->SR &= ~(TIM_SR_CC2OF | TIM_SR_CC2IF); // Clear the flags 
       return;
    }

    count_ch2_1++;// debug info
   
    TIM15->SR &= ~TIM_SR_CC2IF;
    
    
    //counter = TIM15->CCR2;

    if (!rise2)
    {
      rise2 = 1;
      backCCR2 = TIM15->CCR2; 
    }  
    else
    {
      rise2 = 0;
      counter = TIM15->CCR2;
      if (counter > backCCR2)
           delta = counter - backCCR2;
      else delta = 0xFFFF - backCCR2 + counter;
      
      if (delta >MIN_TICK_PULSE)
      {
        if (!card_array_length[idx]) time_start_card[idx] = GlobalTime;
        card_array_channel[idx][card_array_length[idx]++] = 1;
    
        time_last_card[idx] = GlobalTime;      
      }  
      
    }// else   

    
  }  
  

}


////////////////////////////// READER-2 ////////////////////////////////////////
void TIM1_CC_IRQHandler(void)
{
unsigned char idx = 1;  
unsigned short counter;
unsigned short delta;


  if ((TIM1->SR & TIM_SR_CC3IF) != 0)
  {
    if ((TIM1->SR & TIM_SR_CC3OF) != 0) /* Check the overflow */
    {
       TIM1->SR &= ~(TIM_SR_CC3OF | TIM_SR_CC3IF); /* Clear the flags */
       return;
    }
    
    count_ch3_1++;// debug info
   
    TIM1->SR &= ~TIM_SR_CC3IF;
    
    //counter = TIM1->CCR3;
    // --------- защита от от small width pulse ------------
    if (!rise3)
    {
      rise3 = 1;
      backCCR3 = TIM1->CCR3; 
    }  
    else
    {
      rise3 = 0;
      counter = TIM1->CCR3;
      if (counter > backCCR3)
           delta = counter - backCCR3;
      else delta = 0xFFFF - backCCR3 + counter;
      
      if (delta >MIN_TICK_PULSE)
      {
        if (!card_array_length[idx]) time_start_card[idx] = GlobalTime;
        card_array_channel[idx][card_array_length[idx]++] = 1;
    
        time_last_card[idx] = GlobalTime;      
      }  
      
    }// else   
    
    
  }  
 
  if ((TIM1->SR & TIM_SR_CC4IF) != 0)
  {
    if ((TIM1->SR & TIM_SR_CC4OF) != 0) /* Check the overflow */
    {
      TIM1->SR &= ~(TIM_SR_CC4OF | TIM_SR_CC4IF); /* Clear the flags */
      return;
    }



    count_ch4_0++;// debug info
   
    TIM1->SR &= ~TIM_SR_CC4IF;
    
    //counter = TIM1->CCR4;
  
    // --------- защита от от small width pulse ------------
    if (!rise4)
    {
      rise4 = 1;
      backCCR4 = TIM1->CCR4; 
    }  
    else
    {
      rise4 = 0;
      counter = TIM1->CCR4;
      if (counter > backCCR4)
           delta = counter - backCCR4;
      else delta = 0xFFFF - backCCR4 + counter;
      
      if (delta >MIN_TICK_PULSE)
      {
        if (!card_array_length[idx]) time_start_card[idx] = GlobalTime;
        card_array_channel[idx][card_array_length[idx]++] = 0;
    
        time_last_card[idx] = GlobalTime;      
      }  
      
    }// else   
    
    
    
  }  


  
}// cc





/*
void EXTI4_15_IRQHandler(void)
{
  if ((EXTI->PR & EXTI_PR_PR14) != 0)  // Check line 14 has triggered the IT 
  {
    EXTI->PR |= EXTI_PR_PR14; // Clear the pending bit 
    count_ch1_0++;
    
  }
}
*/


