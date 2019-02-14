// --------------------------------------------------------------
//                          uart.h   
// --------------------------------------------------------------
#ifndef __UART_H__
#define __UART_H__


extern volatile unsigned char Responce;

void Init_UART1_To_Console(void);

  void Init_UART1(void);
  void Init_UART2(void);
  void Init_UART3(void);
  void Init_UART4(void);  
  //void DeInit_UART(void);

  unsigned char UART1_Transmission_Complete(void);
  unsigned char UART2_Transmission_Complete(void);
  unsigned char UART3_Transmission_Complete(void);
  unsigned char UART4_Transmission_Complete(void);   
  
  void UART1_Send_Byte(unsigned char b); 
  void UART2_Send_Byte(unsigned char b);     
  void UART3_Send_Byte(unsigned char b);
  void UART4_Send_Byte(unsigned char b);   
  
  
  void UART1_Send(const unsigned char* d, unsigned short l);  
  void UART2_Send(const unsigned char* d, unsigned short l);  
  void UART3_Send(const unsigned char* d, unsigned short l); 
  void UART4_Send(const unsigned char* d, unsigned short l);
  
#define UART_Transmission_Complete() UART3_Transmission_Complete()
#define UART_Send(d,l) UART3_Send(d,l)    
#define UART_Send_Byte(b) UART3_Send_Byte(b)
  

#define UART1_TX_ON()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_SET)
#define UART1_TX_OFF() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_RESET)  

#define UART2_TX_ON()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET)
#define UART2_TX_OFF() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET)  
  
#define UART3_TX_ON()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET)
#define UART3_TX_OFF() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET)  
  
#define UART4_TX_ON()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET)
#define UART4_TX_OFF() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET)  

  
#endif