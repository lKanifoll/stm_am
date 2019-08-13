#ifndef __SYSTEM_H__
#define __SYSTEM_H__


#ifdef __cplusplus
 extern "C" {
#endif



#include "stm32f0xx_hal.h"



#define LED_LINK_PORT  GPIOC
#define LED_LINK1_PIN   GPIO_PIN_6  
#define LED_LINK2_PIN   GPIO_PIN_12  

   
#define LED_ERROR_PORT GPIOC   
#define LED_ERROR_PIN  GPIO_PIN_7


#define LED_ERROR_ON()  HAL_GPIO_WritePin(LED_ERROR_PORT, LED_ERROR_PIN, GPIO_PIN_SET) 
#define LED_ERROR_OFF() HAL_GPIO_WritePin(LED_ERROR_PORT, LED_ERROR_PIN, GPIO_PIN_RESET)

#define LED_LINK1_ON()  HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK1_PIN, GPIO_PIN_SET)
#define LED_LINK1_OFF() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK1_PIN, GPIO_PIN_RESET)

#define LED_LINK2_ON()  HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK2_PIN, GPIO_PIN_SET)
#define LED_LINK2_OFF() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK2_PIN, GPIO_PIN_RESET)

   
   
   
#define TAMPER_PORT GPIOB   
#define TAMPER_PIN  GPIO_PIN_2
   
#define TAMPER() (HAL_GPIO_ReadPin(TAMPER_PORT, TAMPER_PIN) == GPIO_PIN_SET)



#define A0_PIN GPIO_PIN_3
#define A1_PIN GPIO_PIN_4
#define A2_PIN GPIO_PIN_5
#define A3_PIN GPIO_PIN_6
#define A4_PIN GPIO_PIN_7
#define A01234_PORT GPIOB
   
#define A0() (HAL_GPIO_ReadPin(A01234_PORT, A0_PIN) == GPIO_PIN_SET)
#define A1() (HAL_GPIO_ReadPin(A01234_PORT, A1_PIN) == GPIO_PIN_SET)
#define A2() (HAL_GPIO_ReadPin(A01234_PORT, A2_PIN) == GPIO_PIN_SET)
#define A3() (HAL_GPIO_ReadPin(A01234_PORT, A3_PIN) == GPIO_PIN_SET)
#define A4() (HAL_GPIO_ReadPin(A01234_PORT, A4_PIN) == GPIO_PIN_SET)






   
   
#define LOBYTE(x) ((x&0x00FF))
#define HIBYTE(x) ((x&0xFF00) >> 8)
   
   
   
   
extern unsigned long serial_number;   
#define SERIAL_NUMBER serial_number
      
   
extern volatile unsigned long GlobalTime;   
extern volatile unsigned long long GlobalTime10us;  
   



   
   
   
void SystemClock_Config(void);
void GPIO_Init(void);
unsigned long GetTickCount();
void Delay(unsigned long ms);

void SwitchOnLEDs();
void SwitchOffLEDs();

#ifdef __cplusplus
}
#endif







#endif 

