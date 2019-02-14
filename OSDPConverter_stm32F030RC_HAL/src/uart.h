// --------------------------------------------------------------
//                          uart.h   
// --------------------------------------------------------------
#ifndef __UART_H__
#define __UART_H__


extern volatile unsigned char Responce;


  void Init_UART3(void);
  //void DeInit_UART(void);

  unsigned char UART3_Transmission_Complete(void);
  void UART3_Send_Byte(unsigned char b);
  void UART3_Send(const unsigned char* d, unsigned short l); 

  
#define UART_Transmission_Complete() UART3_Transmission_Complete()
#define UART_Send(d,l) UART3_Send(d,l)    
#define UART_Send_Byte(b) UART3_Send_Byte(b)
  
  
#define UART3_TX_ON() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET)
#define UART3_TX_OFF() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET)  
  
  
#endif