#include "main.h"
#include "system.h"
#include "uart.h"
#include "flash.h"
#include "bootloader_app.h"
#include "serial.h"    
#include "osdp_server.h"    
#include "adc.h"  
#include "timers.h"
#include "wiegand.h"
#include "osdp_executor.h"
//#include <string.h>
#include "spi.h"  
#include "variables.h"  


#define TIME_RESET_UART (10UL*60UL*1000UL)


#define TIME_USER_DELAY 500UL

  unsigned char user_state_fase = 0;
  unsigned long TimeLedChange = 0;
  
  unsigned char reset_counter = 0;
  


  
  
  
 

void Start_LED_Indication(void)
{
  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200); SwitchOffLEDs();
}

/*
void Start_Configuration(void)
{

    // ---------------------- ПРИНУДИТЕЛЬНО --------------------------------------
  // Если отжат  тампер - начинаем работу в режиме ожидания загрузки прошивки
  if (!TAMPER())
  {
    HAL_Delay(100);// подавим дребезг
    if (!TAMPER())
    {
      bootloader_mode = MODE_FORCIBLY;
    }  
  }
  // ---------------------------------------------------------------------------
}
*/


void GetAddress(void)
{

  Address = 1*A0() + 2*A1() + 4*A2() + 8*A3() + 16*A4();

  
  OSDP_LOCAL_ADDR = Address;
}


/*
void Process_User_Button_Action(void)
{
  //unsigned long buf[5];

  
   if (USER_BUTTON())
    {
      HAL_Delay(100);
      if (USER_BUTTON())
      {
        
          

       TimeLedChange = GetTickCount();
      }  
    }  

}
*/



void Process_LED(void)
{
     
     switch (user_state_fase)
     {
     case 0:
            if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
            {
              LED_LINK1_ON();;
              LED_LINK2_OFF();
              user_state_fase++;
              TimeLedChange = GetTickCount();
            } break;
     case 1:
            if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
            {
              LED_LINK1_OFF();
              LED_LINK2_ON();
              user_state_fase=0;
              TimeLedChange = GetTickCount();
              
              /*
              UART3_TX_ON();
              HAL_Delay(1);
              UART3_Send_Byte(0x31);
              HAL_Delay(1);
              UART3_TX_OFF(); 
              */
              
              
            } break;  
     
     }//switch  

}



void Process_OFF_LEDS(void)
{
  if (Need_Stop_Error_LED)
  {
    Need_Stop_Error_LED = 0;
    LED_ERROR_OFF();
  }  
  
  if (Need_Stop_RS485_LED1)
  {
    Need_Stop_RS485_LED1 = 0;
    LED_LINK1_OFF();
  }  
  if (Need_Stop_RS485_LED2)
  {
    Need_Stop_RS485_LED2 = 0;
    LED_LINK2_OFF();
  }  


  
}


  unsigned char need_b_1=0;
  unsigned char need_b_0=0;


  
 ////// const char logo[] = PROGRAM_STRING;

void main(void)
{

  // memcpy((void*)0x20000000, (const void*)0x08003000, (48UL*4UL)); 

/* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */

  GPIO_Init();

  CS_OFF();
  
  Load_Settings();
  
  Init_UART3();
  Init_UART4();
  
  Init_Timers();
  
  
  Init_ADC();

  Init_SPI();
  
  
  //ReInit_UART3(New_BaudRate[0]);
  //ReInit_UART4(New_BaudRate[1]);
  //////////////////// SwitchOnLEDs(); // on debug

  
  
  
  g_OSDPBuf3 = Rx3Buf;
  g_OSDPBuf4 = Rx4Buf;
  
  
  Init_Process_OSDP();
  
  
  SERIAL_NUMBER = Load_Serial();
  
  __enable_irq();
  
  
  
  LED_CONTROL(SYSTEM_LED_COLOR_RED,SYSTEM_LED_CHANNEL1,SYSTEM_LED_OFF);
  LED_CONTROL(SYSTEM_LED_COLOR_RED,SYSTEM_LED_CHANNEL2,SYSTEM_LED_OFF);
  LED_CONTROL(SYSTEM_LED_COLOR_GREEN,SYSTEM_LED_CHANNEL1,SYSTEM_LED_OFF);
  LED_CONTROL(SYSTEM_LED_COLOR_GREEN,SYSTEM_LED_CHANNEL2,SYSTEM_LED_OFF);
    
    
  BEEP_CONTROL(SYSTEM_BEEP_CHANNEL1,SYSTEM_BEEP_OFF);
  BEEP_CONTROL(SYSTEM_BEEP_CHANNEL1,SYSTEM_BEEP_OFF);
  
  Start_LED_Indication();
  
//  Start_Configuration();
  
  GetAddress();
  

  while (1)
  {
    
    if (need_b_1)
    {
    need_b_1 = 0;
    BEEP_CONTROL(SYSTEM_BEEP_CHANNEL1,SYSTEM_BEEP_ON);
    }  
    
    if (need_b_0)
    {
    need_b_0 = 0;
    BEEP_CONTROL(SYSTEM_BEEP_CHANNEL1,SYSTEM_BEEP_OFF);
    }  
    
    /*
    if (Responce)
    {
      UART_Send_Byte(Responce);
      Responce = 0;
    }  
    */
    
    // -------------------------------------------------------------------------
    // защита выживаемости
    if ((GetTickCount() - (packet_rx3_last_time)) > TIME_RESET_UART)
    {ReInit_UART3(New_BaudRate);}
    
    if ((GetTickCount() - (packet_rx4_last_time)) > TIME_RESET_UART)
    {ReInit_UART4(New_BaudRate);}
    // -------------------------------------------------------------------------
   
    
    
    
///////////////////////////////////////////////    Process_User_Button_Action();
    
    // ------- Управление светодиодной индикацией ------------------------------
    ///////////////////////Process_LED(); // на первых порах использовал
    // -------------------------------------------------------------------------

    // -------- Коммуникационная процедура -------------------------------------
    Process_Serial();
    // -------------------------------------------------------------------------
    
    // -------- Опрос брелоков доступа и карт ----------------------------------
    Process_Wiegand();
    // -------------------------------------------------------------------------
    
    // -------- Работа с выполнением задач -------------------------------------
    Process_Executor();
    // -------------------------------------------------------------------------
    
    // -------------------------------------------------------------------------
    Process_OFF_LEDS();
    // -------------------------------------------------------------------------
    
    
    // -------------------------------------------------------------------------
    Process_Tamper(); // наблюдение за тампером
    // -------------------------------------------------------------------------


    // -------------------------------------------------------------------------
    Process_SPI();
    // -------------------------------------------------------------------------
    
    
    // -------------------------------------------------------------------------
    Process_ADC();
    // -------------------------------------------------------------------------
    
    
///////////////////////////////////////////////////////    Process_Bootloader();

  }// while

}// main
