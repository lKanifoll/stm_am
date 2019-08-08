#include "uart.h"
#include "stm32f0xx.h"
#include "serial.h"
#include "variables.h"
#include "stm32f0xx_hal_uart.h"
#include "system.h"


#define BUF_SIZE 0xFF

#define BAUDRATE 115200



UART_HandleTypeDef huart1;


unsigned long Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_115200;
unsigned long Time_Between_OSDP_Frames_UART4 = TIME_BETWEEN_OSDP_FRAMES_115200;


volatile unsigned char Responce = 0;

unsigned long New_BaudRate = DEFAULT_BAUDRATE;


void Init_UART3(void) 
{
 
  

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_USART3_CLK_ENABLE();
    // UART1 on PA9/PA10
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PB1
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // PB10 PB11
    GPIO_InitStruct.Pin = GPIO_PIN_10 | GPIO_PIN_11;// | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_USART3;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);


    
    ReInit_UART3(New_BaudRate); 
    
    // или указываем BRR или выставляем USART_CR2_ABREN
    ///USART3->BRR = CPU_F / BAUDRATE;
    
    
    // проблемы с автободрейтом: 
    // 1)- до того как нам пошлют что-то 
    // мы не можем посылать -
    // т.к. не знаем скорость, более того - если пошлем - то в зависание попадем
    // железо флаг не выставит
    // 2)если мы определили скорость - то при коннекте к нам на другой не чухнем 
    // - возможно можно и нужно программно бороться = но неудобно
    
    //USART1->CR2 |= USART_CR2_ABREN;
    
    ///USART3->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;
   
    NVIC_EnableIRQ(USART3_6_IRQn);
}

void Init_UART4(void) // PA 0 1 15
{
 
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART4_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PA15
    GPIO_InitStruct.Pin = GPIO_PIN_15;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // PA0 PA1
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_USART3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


    
    
    /*
    // или указываем BRR или выставляем USART_CR2_ABREN
    USART3->BRR = CPU_F / DEFAULT_BAUDRATE;
    
    
    // проблемы с автободрейтом: 
    // 1)- до того как нам пошлют что-то 
    // мы не можем посылать -
    // т.к. не знаем скорость, более того - если пошлем - то в зависание попадем
    // железо флаг не выставит
    // 2)если мы определили скорость - то при коннекте к нам на другой не чухнем 
    // - возможно можно и нужно программно бороться = но неудобно
    
    //USART1->CR2 |= USART_CR2_ABREN;
    
    USART3->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;
    */
    
    ReInit_UART4(New_BaudRate);
    
    

    NVIC_EnableIRQ(USART3_6_IRQn);

}



    
void ReInit_UART3(unsigned long br)
{

  if (!(
       (BAUDRATE9600 == br)  ||
       (BAUDRATE19200 == br) ||
       (BAUDRATE38400 == br) ||
       (BAUDRATE57600 == br) ||
       (BAUDRATE115200 == br)
      ))
    return;

   switch (br)
   {
    case BAUDRATE9600  : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_9600;   break;
    case BAUDRATE19200 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_19200;  break;
    case BAUDRATE38400 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_38400;  break;
    case BAUDRATE57600 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_57600;  break;
    case BAUDRATE115200: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_115200; break;
    default: break;
   }  
  
   USART3->CR1 = 0;
   USART3->CR3 = USART_CR3_OVRDIS;
   USART3->BRR = CPU_F / br;
   USART3->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;

}

   
void ReInit_UART4(unsigned long br)
{

  if (!(
       (BAUDRATE9600 == br)  ||
       (BAUDRATE19200 == br) ||
       (BAUDRATE38400 == br) ||
       (BAUDRATE57600 == br) ||
       (BAUDRATE115200 == br)
      ))
    return;

   switch (br)
   {
    case BAUDRATE9600  : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_9600;   break;
    case BAUDRATE19200 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_19200;  break;
    case BAUDRATE38400 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_38400;  break;
    case BAUDRATE57600 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_57600;  break;
    case BAUDRATE115200: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_115200; break;
    default: break;
   }  
  
   USART4->CR1 = 0;
   USART4->CR3 = USART_CR3_OVRDIS;
   USART4->BRR = CPU_F / br;
   USART4->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;

}
    

void Stop_UARTS()
{
  USART3->CR1 = 0;
  USART4->CR1 = 0;

}


void ReInit_UARTS()
{
  ReInit_UART3(New_BaudRate);
  ReInit_UART4(New_BaudRate);
}   


    

//void DeInit_UART(void) 
//{
/*  
    NVIC_DisableIRQ(USART1_IRQn);
    
    USART1->CR1  = 0;
    USART1->BRR  = 0;

    
    RCC->APB2ENR &= ~RCC_APB2ENR_USART1EN;
    RCC->AHBENR &= ~RCC_AHBENR_GPIOAEN;
*/
  
//     __HAL_RCC_USART1_CLK_DISABLE();

//    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9);    
//}



unsigned char UART3_Transmission_Complete(void) 
{
    return (USART3->ISR & USART_ISR_TC);
}

void UART3_Send_Byte(unsigned char b) 
{
    while(!(USART3->ISR & USART_ISR_TXE)) {}

    USART3->TDR = b;
}

void UART3_Send(const unsigned char* d, unsigned short l) 
{
  
    UART3_TX_ON();
    HAL_Delay(1); // так надо ... ибо без этого ножка не переключается
    
    UART3_Send_Byte(0xFF);// add FF v3
    
    for(; l > 0; ++d, --l)
        UART3_Send_Byte(*d);
    
    while (!UART3_Transmission_Complete());
    
    UART3_TX_OFF();
    
}



unsigned char UART4_Transmission_Complete(void) 
{
    return (USART4->ISR & USART_ISR_TC);
}

void UART4_Send_Byte(unsigned char b) 
{
    while(!(USART4->ISR & USART_ISR_TXE)) {}

    USART4->TDR = b;
}

void UART4_Send(const unsigned char* d, unsigned short l) 
{
  
    UART4_TX_ON();
    HAL_Delay(1); // так надо ... ибо без этого ножка не переключается
    
    UART4_Send_Byte(0xFF);
    
    for(; l > 0; ++d, --l)
        UART4_Send_Byte(*d);
    
    while (!UART4_Transmission_Complete());
    UART4_TX_OFF();
    
}




// ----------------------- uni


void UART_Send(unsigned char* buf, unsigned short buflng)
{
  if (buf == Tx3Buf){UART3_Send(buf, buflng);}

  if (buf == Tx4Buf){UART4_Send(buf, buflng);} 

}

// ---------------------------

















void USART3_6_IRQHandler(void) 
{
  
    if((USART3->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART3->RDR;

        //        UART_Send_Byte(c);
        //Responce = c;
        
        if (Rx3Bufptr == (BUFFER_SIZE_RX-1)) Rx3Bufptr = 0;// overflow
        
        
        Rx3Buf[Rx3Bufptr++] = c;
        
        
        //packet_rx_last_time=GlobalTime;
        packet_rx3_last_time=GlobalTime10us;
        packet_rx3_started=1;        
        
    }// if ISR

    
    
    

    if((USART4->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART4->RDR;

        if (Rx4Bufptr == (BUFFER_SIZE_RX-1)) Rx4Bufptr = 0;// overflow
        
        Rx4Buf[Rx4Bufptr++] = c;
        
        //packet_rx_last_time=GlobalTime;
        packet_rx4_last_time=GlobalTime10us;
        packet_rx4_started=1;        
        
    }// if ISR

  
    
}//






















