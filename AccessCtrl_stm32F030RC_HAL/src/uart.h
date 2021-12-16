// --------------------------------------------------------------
//                          uart.h   
// --------------------------------------------------------------
#ifndef __UART_H__
#define __UART_H__


#define BAUDRATE9600   9600
#define BAUDRATE19200  19200
#define BAUDRATE38400  38400
#define BAUDRATE57600  57600
#define BAUDRATE115200 115200
#define BAUDRATE230400 230400
#define BAUDRATE460800 460800
#define BAUDRATE921600 921600

#define DEFAULT_BAUDRATE_Rpi   BAUDRATE921600
#define DEFAULT_BAUDRATE_RS485 BAUDRATE115200


extern unsigned long Time_Between_OSDP_Frames_UART1;
extern unsigned long Time_Between_OSDP_Frames_UART2;
extern unsigned long Time_Between_OSDP_Frames_UART3;
extern unsigned long Time_Between_OSDP_Frames_UART4;


extern unsigned long Baudrate_UART2;
extern unsigned long Baudrate_UART3;

extern unsigned long time_reinit_uart2;
extern unsigned long time_reinit_uart3;
#define TIME_REINIT_UART_MAX 30UL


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

  
  
  
  //void ReInit_UART1(unsigned long br);
  void ReInit_UART2(unsigned long br);
  void ReInit_UART3(unsigned long br);
  //void ReInit_UART4(unsigned long br);

  
  
  
  
  
  
#endif