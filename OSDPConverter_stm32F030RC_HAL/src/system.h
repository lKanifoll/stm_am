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


#define LED_ERROR_ON() HAL_GPIO_WritePin(LED_ERROR_PORT, LED_ERROR_PIN, GPIO_PIN_SET) 
#define LED_ERROR_OFF() HAL_GPIO_WritePin(LED_ERROR_PORT, LED_ERROR_PIN, GPIO_PIN_RESET)

#define LED_LINK1_ON() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK1_PIN, GPIO_PIN_SET)
#define LED_LINK1_OFF() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK1_PIN, GPIO_PIN_RESET)

#define LED_LINK2_ON() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK2_PIN, GPIO_PIN_SET)
#define LED_LINK2_OFF() HAL_GPIO_WritePin(LED_LINK_PORT, LED_LINK2_PIN, GPIO_PIN_RESET)
   
   
   
#define TAMPER_PORT GPIOB   
#define TAMPER_PIN  GPIO_PIN_2
   
// в RESET = отжат    
//#define TAMPER() (HAL_GPIO_ReadPin(TAMPER_PORT, TAMPER_PIN) == GPIO_PIN_RESET)
// v.29
#define TAMPER() (HAL_GPIO_ReadPin(TAMPER_PORT, TAMPER_PIN) == GPIO_PIN_SET)   
   
   
#define TAMPER_STATE_OFF 0
#define TAMPER_STATE_ON  1   
   
   
   
   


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



   
#define RELAY_PORT GPIOB
#define RELAY1_PIN GPIO_PIN_12  
#define RELAY2_PIN GPIO_PIN_13  

   
/* //new   
#define RELAY_PORT GPIOB
#define RELAY1_PIN GPIO_PIN_12  
#define RELAY2_PIN GPIO_PIN_13  
*/

   
#define RED_LED_PORT GPIOA
#define RED_LED1_PIN GPIO_PIN_8  
#define RED_LED2_PIN GPIO_PIN_12  

#define GREEN_LED_PORT GPIOC
#define GREEN_LED1_PIN GPIO_PIN_8  
#define GREEN_LED2_PIN GPIO_PIN_9  

#define BEEP_PORT GPIOC
#define BEEP1_PIN GPIO_PIN_14  
#define BEEP2_PIN GPIO_PIN_15  


#define RELAY1_ON()      HAL_GPIO_WritePin(RELAY_PORT, RELAY1_PIN, GPIO_PIN_SET)
#define RELAY1_OFF()     HAL_GPIO_WritePin(RELAY_PORT, RELAY1_PIN, GPIO_PIN_RESET)
   
#define RELAY2_ON()      HAL_GPIO_WritePin(RELAY_PORT, RELAY2_PIN, GPIO_PIN_SET)
#define RELAY2_OFF()     HAL_GPIO_WritePin(RELAY_PORT, RELAY2_PIN, GPIO_PIN_RESET)
   
   
#define RED_LED1_ON()    HAL_GPIO_WritePin(RED_LED_PORT, RED_LED1_PIN, GPIO_PIN_SET)
#define RED_LED1_OFF()   HAL_GPIO_WritePin(RED_LED_PORT, RED_LED1_PIN, GPIO_PIN_RESET)  
   
#define RED_LED2_ON()    HAL_GPIO_WritePin(RED_LED_PORT, RED_LED2_PIN, GPIO_PIN_SET)
#define RED_LED2_OFF()   HAL_GPIO_WritePin(RED_LED_PORT, RED_LED2_PIN, GPIO_PIN_RESET)   
   
#define GREEN_LED1_ON()  HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED1_PIN, GPIO_PIN_SET)
#define GREEN_LED1_OFF() HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED1_PIN, GPIO_PIN_RESET)  

#define GREEN_LED2_ON()  HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED2_PIN, GPIO_PIN_SET)
#define GREEN_LED2_OFF() HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED2_PIN, GPIO_PIN_RESET)  
   
#define BEEP1_ON()       HAL_GPIO_WritePin(BEEP_PORT, BEEP1_PIN, GPIO_PIN_SET)
#define BEEP1_OFF()      HAL_GPIO_WritePin(BEEP_PORT, BEEP1_PIN, GPIO_PIN_RESET)
   
#define BEEP2_ON()       HAL_GPIO_WritePin(BEEP_PORT, BEEP2_PIN, GPIO_PIN_SET)
#define BEEP2_OFF()      HAL_GPIO_WritePin(BEEP_PORT, BEEP2_PIN, GPIO_PIN_RESET)
   



#define ACT_PORT GPIOC
#define ACT_LED_PIN  GPIO_PIN_10  
#define ACT_BEEP_PIN GPIO_PIN_11  
   
   
   
#define ACT_LED()  (HAL_GPIO_ReadPin(ACT_PORT, ACT_LED_PIN) == GPIO_PIN_SET)
#define ACT_BEEP() (HAL_GPIO_ReadPin(ACT_PORT, ACT_BEEP_PIN) == GPIO_PIN_SET)  


#define SYSTEM_LED_COLOR_RED   1   
#define SYSTEM_LED_COLOR_GREEN 2  
   
#define SYSTEM_LED_CHANNEL1    0   
#define SYSTEM_LED_CHANNEL2    1   

#define SYSTEM_LED_OFF         0   
#define SYSTEM_LED_ON          1   




#define SYSTEM_BEEP_CHANNEL1    0   
#define SYSTEM_BEEP_CHANNEL2    1   

#define SYSTEM_BEEP_OFF         0   
#define SYSTEM_BEEP_ON          1   


   
#define SYSTEM_RELAY_CHANNEL1    0   
#define SYSTEM_RELAY_CHANNEL2    1   

#define SYSTEM_RELAY_OFF         0   
#define SYSTEM_RELAY_ON          1   
   

   
#define LOBYTE(x) ((x&0x00FF))
#define HIBYTE(x) ((x&0xFF00) >> 8)
   

extern unsigned long serial_number;   
   
   
#define SERIAL_NUMBER serial_number
   

   
   
extern volatile unsigned long GlobalTime;   
extern volatile unsigned long long GlobalTime10us;   
   

extern unsigned long Time_Error_LED;
extern unsigned long Time_RS485_LED1;
extern unsigned long Time_RS485_LED2;

extern unsigned char Need_Stop_Error_LED;
extern unsigned char Need_Stop_RS485_LED1;
extern unsigned char Need_Stop_RS485_LED2;

#define TIME_ON_LED_ERROR 50UL
#define TIME_ON_LED_LINK  50UL
   




#define POWER_STATE_NORMAL  0x00
#define POWER_STATE_FAILURE 0x01





void init_icp_cons(uint8_t icp_con_count);
void Process_IN_OUT(void);

   
void SystemClock_Config(void);
void GPIO_Init(void);
unsigned long GetTickCount();
unsigned long long GetGlobalCount();

void SwitchOnLEDs();
void SwitchOffLEDs();


void LED_CONTROL(unsigned char color, unsigned char num, unsigned char onoff);
void BEEP_CONTROL(unsigned char num, unsigned char onoff);

void RELAY_CONTROL(unsigned char num, unsigned char onoff, unsigned char supress_reason);


void Delay(unsigned long ms);


void Process_Tamper(void);


unsigned char LowPower(void);

#ifdef __cplusplus
}
#endif







#endif 

