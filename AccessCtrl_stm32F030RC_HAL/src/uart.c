#include "uart.h"
#include "stm32f0xx.h"
#include "serial.h"
#include "variables.h"
#include "stm32f0xx_hal_uart.h"
#include "system.h"


#define BUF_SIZE 0xFF



//#define TIME_BETWEEN_OSDP_FRAMES 2  

//#define TIME_BETWEEN_OSDP_FRAMES_RPi_100us 50
/*
#define TIME_BETWEEN_OSDP_FRAMES_9600_100us   50  
#define TIME_BETWEEN_OSDP_FRAMES_19200_100us  50  
#define TIME_BETWEEN_OSDP_FRAMES_38400_100us  50  
#define TIME_BETWEEN_OSDP_FRAMES_57600_100us  50  
#define TIME_BETWEEN_OSDP_FRAMES_115200_100us 20 
*/

// 2 SYMBOLS  =>  115200 /(8+STOP+START) = 11520 / 1000 = 11.52 => 86.8us / 1 symbol
// 10us
#define TIME_BETWEEN_OSDP_FRAMES_9600   209  
#define TIME_BETWEEN_OSDP_FRAMES_19200  105  
#define TIME_BETWEEN_OSDP_FRAMES_38400  53  
#define TIME_BETWEEN_OSDP_FRAMES_57600  35  
#define TIME_BETWEEN_OSDP_FRAMES_115200 18  
#define TIME_BETWEEN_OSDP_FRAMES_230400 9
#define TIME_BETWEEN_OSDP_FRAMES_460800 4
#define TIME_BETWEEN_OSDP_FRAMES_921600 2
// 10us * 
//#define TIME_BETWEEN_OSDP_FRAMES_RPi 2
#define TIME_BETWEEN_OSDP_FRAMES_RPi 50

#define BAUDRATE_UART1 BAUDRATE921600


//#define BAUDRATE_UART2 BAUDRATE115200
//#define BAUDRATE_UART3 BAUDRATE115200 

#define BAUDRATE_UART4 BAUDRATE921600 


unsigned long Time_Between_OSDP_Frames_UART1 = TIME_BETWEEN_OSDP_FRAMES_RPi;
unsigned long Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_115200;
unsigned long Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_115200;
unsigned long Time_Between_OSDP_Frames_UART4 = TIME_BETWEEN_OSDP_FRAMES_RPi;

volatile unsigned char Responce = 0;



unsigned long Baudrate_UART2 = DEFAULT_BAUDRATE_RS485;
unsigned long Baudrate_UART3 = DEFAULT_BAUDRATE_RS485;



unsigned long time_reinit_uart2 = 0UL;
unsigned long time_reinit_uart3 = 0UL;

void Init_UART1_To_Console(void)
{ 
    // все ножки на вход, чтобы не мешали консоли
  
    // uart1 - console 
    GPIO_InitTypeDef GPIO_InitStruct;

    // PA9 PA10
    GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
}// end




void Init_UART1(void) 
{
 
  

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();
    // UART1 on PA9/PA10
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PA12
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    

   
    // PA9 PA10
    GPIO_InitStruct.Pin = GPIO_PIN_9 | GPIO_PIN_10;// | GPIO_PIN_11 | GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


    
    USART1->CR1 = 0;
    
    // или указываем BRR или выставляем USART_CR2_ABREN
    USART1->BRR = CPU_F / BAUDRATE_UART1;
    
    // проблемы с автободрейтом: 
    // 1)- до того как нам пошлют что-то 
    // мы не можем посылать -
    // т.к. не знаем скорость, более того - если пошлем - то в зависание попадем
    // железо флаг не выставит
    // 2)если мы определили скорость - то при коннекте к нам на другой не чухнем 
    // - возможно можно и нужно программно бороться = но неудобно
    
    //USART1->CR2 |= USART_CR2_ABREN;
    
    USART1->CR3 = USART_CR3_OVRDIS;
    USART1->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;
    
    NVIC_EnableIRQ(USART1_IRQn);
}


void Init_UART2(void) 
{
 
  

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    // UART1 on PA9/PA10
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PA1
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
    
    // PA2 PA3
    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;// 
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);


    
    
    /*
    // или указываем BRR или выставляем USART_CR2_ABREN
    USART2->BRR = CPU_F / BAUDRATE_UART2;
    
    
    // проблемы с автободрейтом: 
    // 1)- до того как нам пошлют что-то 
    // мы не можем посылать -
    // т.к. не знаем скорость, более того - если пошлем - то в зависание попадем
    // железо флаг не выставит
    // 2)если мы определили скорость - то при коннекте к нам на другой не чухнем 
    // - возможно можно и нужно программно бороться = но неудобно
    
    //USART1->CR2 |= USART_CR2_ABREN;
    
    USART2->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;
    */ 
    
    ReInit_UART2(DEFAULT_BAUDRATE_RS485);
    
    NVIC_EnableIRQ(USART2_IRQn);
}


void Init_UART3(void) 
{
 
  

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_USART3_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PB14
    GPIO_InitStruct.Pin = GPIO_PIN_14;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // PC4 PC5
    GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5;//
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF1_USART3;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);


    
    
   /*
    // или указываем BRR или выставляем USART_CR2_ABREN
    USART3->BRR = CPU_F / BAUDRATE_UART3;
    
    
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
    ReInit_UART3(DEFAULT_BAUDRATE_RS485);
    
    NVIC_EnableIRQ(USART3_6_IRQn);
}

void Init_UART4(void) 
{
 
  

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_USART4_CLK_ENABLE();
    
    GPIO_InitTypeDef GPIO_InitStruct;

    
    // PB7
    GPIO_InitStruct.Pin = GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    
    // PC10 PC11
    GPIO_InitStruct.Pin = GPIO_PIN_10 | GPIO_PIN_11;//
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF0_USART4;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);


    
    USART4->CR1 = 0;
    
    // или указываем BRR или выставляем USART_CR2_ABREN
    USART4->BRR = CPU_F / BAUDRATE_UART4;
    
    
    // проблемы с автободрейтом: 
    // 1)- до того как нам пошлют что-то 
    // мы не можем посылать -
    // т.к. не знаем скорость, более того - если пошлем - то в зависание попадем
    // железо флаг не выставит
    // 2)если мы определили скорость - то при коннекте к нам на другой не чухнем 
    // - возможно можно и нужно программно бороться = но неудобно
    
    //USART1->CR2 |= USART_CR2_ABREN;
    USART4->CR3 = USART_CR3_OVRDIS;
    USART4->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;
 
    NVIC_EnableIRQ(USART3_6_IRQn);
}



void ReInit_UART2(unsigned long br)
{
  if (!(
       (BAUDRATE9600 == br)  ||
       (BAUDRATE19200 == br) ||
       (BAUDRATE38400 == br) ||
       (BAUDRATE57600 == br) ||
       (BAUDRATE115200 == br) ||
	   (BAUDRATE230400  == br) ||
	   (BAUDRATE460800  == br) ||
	   (BAUDRATE921600 == br)
      ))
    return;

   switch (br)
   {
    case BAUDRATE9600  : Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_9600  ; break;
    case BAUDRATE19200 : Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_19200 ; break;
    case BAUDRATE38400 : Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_38400 ; break;
    case BAUDRATE57600 : Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_57600 ; break;
    case BAUDRATE115200: Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_115200; break;
	case BAUDRATE230400: Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_230400; break;
	case BAUDRATE460800: Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_460800; break;
	case BAUDRATE921600: Time_Between_OSDP_Frames_UART2 = TIME_BETWEEN_OSDP_FRAMES_921600; break;
    default: break;
   }  
  
   USART2->CR1 = 0;
   USART2->BRR = CPU_F / br;
   USART2->CR3 = USART_CR3_OVRDIS;
   USART2->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;

}


void ReInit_UART3(unsigned long br)
{
  if (!(
       (BAUDRATE9600 == br)  ||
       (BAUDRATE19200 == br) ||
       (BAUDRATE38400 == br) ||
       (BAUDRATE57600 == br) ||
       (BAUDRATE115200 == br) ||
	   (BAUDRATE230400  == br) ||
	   (BAUDRATE460800  == br) ||
	   (BAUDRATE921600 == br)
      ))
    return;

   switch (br)
   {
    case BAUDRATE9600  : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_9600  ; break;
    case BAUDRATE19200 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_19200 ; break;
    case BAUDRATE38400 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_38400 ; break;
    case BAUDRATE57600 : Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_57600 ; break;
    case BAUDRATE115200: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_115200; break;
	case BAUDRATE230400: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_230400; break;
	case BAUDRATE460800: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_460800; break;
	case BAUDRATE921600: Time_Between_OSDP_Frames_UART3 = TIME_BETWEEN_OSDP_FRAMES_921600; break;
    default: break;
   }  
  
   USART3->CR1 = 0;
   USART3->BRR = CPU_F / br;
   USART3->CR3 = USART_CR3_OVRDIS;
   USART3->CR1 = USART_CR1_RXNEIE | USART_CR1_RE | USART_CR1_TE | USART_CR1_UE;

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


unsigned char UART1_Transmission_Complete(void) 
{
    return (USART1->ISR & USART_ISR_TC);
}

unsigned char UART2_Transmission_Complete(void) 
{
    return (USART2->ISR & USART_ISR_TC);
}


unsigned char UART3_Transmission_Complete(void) 
{
    return (USART3->ISR & USART_ISR_TC);
}

unsigned char UART4_Transmission_Complete(void) 
{
    return (USART4->ISR & USART_ISR_TC);
}



void UART1_Send_Byte(unsigned char b) 
{
    while(!(USART1->ISR & USART_ISR_TXE)) {}

    USART1->TDR = b;
}

void UART2_Send_Byte(unsigned char b) 
{
    while(!(USART2->ISR & USART_ISR_TXE)) {}

    USART2->TDR = b;
}


void UART3_Send_Byte(unsigned char b) 
{
    while(!(USART3->ISR & USART_ISR_TXE)) {}

    USART3->TDR = b;
}


void UART4_Send_Byte(unsigned char b) 
{
    while(!(USART4->ISR & USART_ISR_TXE)) {}

    USART4->TDR = b;
}


void UART1_Send(const unsigned char* d, unsigned short l) 
{
  
    for(; l > 0; ++d, --l)
        UART1_Send_Byte(*d);
    
    
}


void UART2_Send(const unsigned char* d, unsigned short l) 
{
  
    UART2_TX_ON();
    HAL_Delay(1); // так надо ... ибо без этого ножка не переключается
    for(; l > 0; ++d, --l)
        UART2_Send_Byte(*d);
    
    while (!UART2_Transmission_Complete());
    UART2_TX_OFF();
    
}


void UART3_Send(const unsigned char* d, unsigned short l) 
{
  
    UART3_TX_ON();
    HAL_Delay(1); // так надо ... ибо без этого ножка не переключается
    for(; l > 0; ++d, --l)
        UART3_Send_Byte(*d);
    
     
    while (!UART3_Transmission_Complete());
    UART3_TX_OFF();
    
}


void UART4_Send(const unsigned char* d, unsigned short l) 
{
  
    for(; l > 0; ++d, --l)
        UART4_Send_Byte(*d);
    
    
}



void USART1_IRQHandler(void) 
{
  
    if((USART1->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART1->RDR;

        
        //Responce = c;
        
        
        if (RxBufptr1 == (BUFFER_SIZE_RX-1)) RxBufptr1 = 0;// overflow
        
        
        RxBuf1[RxBufptr1++] = c;
        
        
        //packet_rx_last_time1=GlobalTime;
        packet_rx_last_time1=GlobalTime10us;
        
        packet_rx_started1=1;        
        
    }// if ISR
  
}//


void USART2_IRQHandler(void) 
{

/*
  if (  ((USART2->ISR & USART_ISR_FE) == USART_ISR_FE) 
     || ((USART2->ISR & USART_ISR_PE) == USART_ISR_PE) 
     || ((USART2->ISR & USART_ISR_NE) == USART_ISR_NE) 
     || ((USART2->ISR & USART_ISR_ORE) == USART_ISR_ORE))
    //NE- шум налинии//PE-ошибка четности//FE- ошибка кадрирования//ORE- ошибка переполнения
  {
    USART2->ICR |= USART_ISR_PE;
    USART2->ICR |= USART_ISR_FE;
    USART2->ICR |= USART_ISR_NE;
    USART2->ICR |= USART_ISR_ORE;   
  }
*/
  
    if((USART2->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART2->RDR;

        //UART1_Send_Byte(c);
        

        if (RxBufptr2 == (BUFFER_SIZE_RX-1)) RxBufptr2 = 0;// overflow
        
        
        RxBuf2[RxBufptr2++] = c;
        
        
        //packet_rx_last_time2=GlobalTime;
        packet_rx_last_time2=GlobalTime10us;
        packet_rx_started2=1;        

    }// if ISR
  
}//



void USART3_6_IRQHandler(void) 
{
  
    if((USART3->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART3->RDR;

        //UART4_Send_Byte(c);

        if (RxBufptr3 == (BUFFER_SIZE_RX-1)) RxBufptr3 = 0;// overflow
        
        
        RxBuf3[RxBufptr3++] = c;
        
        
        //packet_rx_last_time3=GlobalTime;
        packet_rx_last_time3=GlobalTime10us;
        packet_rx_started3=1;        


    }// if ISR

    
    
    if((USART4->ISR & USART_ISR_RXNE) == USART_ISR_RXNE) 
    {
        unsigned char c = USART4->RDR;

        
        //Responce = c;
        
        
        if (RxBufptr4 == (BUFFER_SIZE_RX-1)) RxBufptr4 = 0;// overflow
        
        
        RxBuf4[RxBufptr4++] = c;
        
        
        //packet_rx_last_time4=GlobalTime;
        packet_rx_last_time4=GlobalTime10us;
        packet_rx_started4=1;        
        
        
    }// if ISR
    
    
}//


