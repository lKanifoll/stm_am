#include "osdp_executor.h"

#include "osdp_server.h"

#include "system.h"



unsigned long led_time[READER_CHANNELS] = {0,0}; 
unsigned long led_time_limit[READER_CHANNELS] = {0,0}; 
unsigned long led_fase[READER_CHANNELS] = {0,0}; 



//TBuzzerSettings BuzzerSettings[2];

//TLEDSettings LEDSettings[2];

//TOUTSettings OUTSettings[2];


/*
RELAY1_ON()
RELAY1_OFF()

RELAY2_ON()
RELAY2_OFF()

RED_LED1_ON()
RED_LED1_OFF()

RED_LED2_ON() 
RED_LED2_OFF()

GREEN_LED1_ON()
GREEN_LED1_OFF()

GREEN_LED2_ON()
GREEN_LED2_OFF()

BEEP1_ON()
BEEP1_OFF()

BEEP2_ON()
BEEP2_OFF()
*/



//#define LED_COLOR_RED   1
//#define LED_COLOR_GREEN 2


void Process_Executor(void)
{
  unsigned char ch;

  for (unsigned char iii = 0; iii < READER_CHANNELS; iii++)  
  if (led_time[iii])
  if ((GetTickCount()-led_time[iii])>led_time_limit[iii])
  {
    if (LEDSettings[iii].Reader_Number == 0) ch = SYSTEM_LED_CHANNEL1;
    if (LEDSettings[iii].Reader_Number == 1) ch = SYSTEM_LED_CHANNEL2;
    
    switch (led_fase[iii])
    {  
    case 0:// ON
      if (LED_COLOR_RED == LEDSettings[iii].Perm_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
      if (LED_COLOR_GREEN == LEDSettings[iii].Perm_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}
        
      led_time_limit[iii] = LEDSettings[iii].Perm_Time_OFF * 100UL;
      led_time[iii] = GetTickCount();
      led_fase[iii]++;
    break;
    
    case 1:// OFF
      if (LED_COLOR_RED == LEDSettings[iii].Perm_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
      if (LED_COLOR_GREEN == LEDSettings[iii].Perm_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}


      led_time_limit[iii] = LEDSettings[iii].Perm_Time_ON * 100UL;
      led_time[iii] = GetTickCount();
      led_fase[iii] = 0;
    break;
    }
  }  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  // ------------ LED ----------------------------------------------------------
  if (need_led)  
  {
    need_led = 0;
  }
  // ---------------------------------------------------------------------------
  
  
  // ------------ BUZ ----------------------------------------------------------
  if (need_buzzer)
  { 
    
    
    
    need_buzzer = 0;
  }  
  // --------------------------------------------------------------------------- 

    
  // ------------ OUT ----------------------------------------------------------
  if (need_out)
  {
    switch (need_out) 
    {
      case 1:
             if (OUTSettings[0].Control_Code == CTRL_CODE_PERM_OFF_TIME_ABORT)
             {RELAY1_OFF();}  
             if (OUTSettings[0].Control_Code == CTRL_CODE_PERM_ON_TIME_ABORT)
             {RELAY1_ON();}  

             break;
      case 2:
        
             if (OUTSettings[1].Control_Code == CTRL_CODE_PERM_OFF_TIME_ABORT)
             {RELAY2_OFF();}  
             if (OUTSettings[1].Control_Code == CTRL_CODE_PERM_ON_TIME_ABORT)
             {RELAY2_ON();}  
             
             break;
             
        
    }// switch
    
    
    
    
    need_out = 0;
  }  
  // --------------------------------------------------------------------------- 
  
}