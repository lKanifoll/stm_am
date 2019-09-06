#ifndef __SYSTEM_H__
#define __SYSTEM_H__


#ifdef __cplusplus
 extern "C" {
#endif



#include "stm32f0xx_hal.h"



   
#define RASPBERRY_GPIO_PORT   GPIOB
#define RASPBERRY_GPIO11_PIN  GPIO_PIN_0   
#define RASPBERRY_GPIO27_PIN  GPIO_PIN_4 

#define RASPBERRY_GPIO11_SET()      HAL_GPIO_WritePin(RASPBERRY_GPIO_PORT, RASPBERRY_GPIO11_PIN, GPIO_PIN_SET)
#define RASPBERRY_GPIO11_RESET()      HAL_GPIO_WritePin(RASPBERRY_GPIO_PORT, RASPBERRY_GPIO11_PIN, GPIO_PIN_RESET)

#define RASPBERRY_GPIO27_SET()      HAL_GPIO_WritePin(RASPBERRY_GPIO_PORT, RASPBERRY_GPIO27_PIN, GPIO_PIN_SET)
#define RASPBERRY_GPIO27_RESET()      HAL_GPIO_WritePin(RASPBERRY_GPIO_PORT, RASPBERRY_GPIO27_PIN, GPIO_PIN_RESET)

   
   
   

   
   
   
#define LOBYTE(x) ((x&0x00FF))
#define HIBYTE(x) ((x&0xFF00) >> 8)
   

#define POWER_STATE_NORMAL  0x00
#define POWER_STATE_FAILURE 0x01
   
   
extern volatile unsigned long GlobalTime;   
extern volatile unsigned long long GlobalTime10us;   
   



   
   
   
void SystemClock_Config(void);
void GPIO_Init(void);
unsigned long GetTickCount();


void SwitchOnLEDs();
void SwitchOffLEDs();


void Delay(unsigned long ms);


unsigned char LowPower(void);



#ifdef __cplusplus
}
#endif







#endif 

