#ifndef __SYSTEM_H__
#define __SYSTEM_H__


#ifdef __cplusplus
 extern "C" {
#endif



#include "stm32f0xx_hal.h"



   

   
   
#define LOBYTE(x) ((x&0x00FF))
#define HIBYTE(x) ((x&0xFF00) >> 8)
   
   
   
extern volatile unsigned long GlobalTime;   
extern volatile unsigned long long GlobalTime100us;   
   



   
   
   
void SystemClock_Config(void);
void GPIO_Init(void);
unsigned long GetTickCount();


void SwitchOnLEDs();
void SwitchOffLEDs();


void Delay(unsigned long ms);






#ifdef __cplusplus
}
#endif







#endif 

