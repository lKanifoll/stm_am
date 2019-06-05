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

#define DEFAULT_BAUDRATE BAUDRATE115200


/* // ms
#define TIME_BETWEEN_OSDP_FRAMES_9600   5  
#define TIME_BETWEEN_OSDP_FRAMES_19200  5  
#define TIME_BETWEEN_OSDP_FRAMES_38400  5  
#define TIME_BETWEEN_OSDP_FRAMES_57600  5  
#define TIME_BETWEEN_OSDP_FRAMES_115200 2  
*/


// 2 SYMBOLS  =>  115200 /(8+STOP+START) = 11520 / 1000 = 11.52 => 86.8us / 1 symbol
// 10us
#define TIME_BETWEEN_OSDP_FRAMES_9600   209  
#define TIME_BETWEEN_OSDP_FRAMES_19200  105  
#define TIME_BETWEEN_OSDP_FRAMES_38400  53  
#define TIME_BETWEEN_OSDP_FRAMES_57600  35  
#define TIME_BETWEEN_OSDP_FRAMES_115200 18  




#define RS485CHANNELS 2




extern unsigned long Time_Between_OSDP_Frames_UART3;
extern unsigned long Time_Between_OSDP_Frames_UART4;

// ms   
//#define TIME_BETWEEN_OSDP_FRAMES_ 2  

// 100us
//#define TIME_BETWEEN_OSDP_FRAMES_100us 5     




extern volatile unsigned char Responce;

extern unsigned long New_BaudRate;

  void Init_UART3(void);
  void Init_UART4(void);
  //void DeInit_UART(void);

  unsigned char UART3_Transmission_Complete(void);
  void UART3_Send_Byte(unsigned char b);
  void UART3_Send(const unsigned char* d, unsigned short l); 

  void ReInit_UART3(unsigned long br);
  
  unsigned char UART4_Transmission_Complete(void);
  void UART4_Send_Byte(unsigned char b);
  void UART4_Send(const unsigned char* d, unsigned short l); 

  void ReInit_UART4(unsigned long br);
  
  
#define UART_Transmission_Complete() UART3_Transmission_Complete()
#define UART_Send(d,l) UART3_Send(d,l)    
#define UART_Send_Byte(b) UART3_Send_Byte(b)
  
  
#define UART3_TX_ON() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET)
#define UART3_TX_OFF() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET)  

#define UART4_TX_ON() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET)
#define UART4_TX_OFF() HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET)  
  
  
#endif