#include "osdp_executor.h"
#include "osdp_server.h"
#include "system.h"
#include "bootloader_app.h"
#include "uart.h"
#include "flash.h"
#include "adc.h"
#include "autonomous.h"

unsigned long led_time[READER_CHANNELS] = {0,0}; 
unsigned long led_temp_time[READER_CHANNELS] = {0,0}; 
unsigned long led_time_limit[READER_CHANNELS] = {0,0}; 
unsigned long led_fase[READER_CHANNELS] = {0,0}; 


unsigned long buz_time[READER_CHANNELS] = {0,0}; 
unsigned long buz_time_limit[READER_CHANNELS] = {0,0}; 
unsigned long buz_fase[READER_CHANNELS] = {0,0}; 



unsigned long out_temp_time[READER_CHANNELS] = {0,0};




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







void AI_to_osdp_array(void);



void Process_Executor(void)
{
  unsigned char ch;

  if ( MODE_AUTONOMOUS == MODE_AUTONOMOUS_ON) return;
  
  
  // ---------------------------------------------------------------------------
  for (unsigned char iii = 0; iii < READER_CHANNELS; iii++) // для каждого канала из READER_CHANNELS
  //////////////////////////////////////// TEMP ////////////////////////////////  
  if (need_led_temp[iii])// проверка на отработку или TEMP- или PERM-секции 
  {
    
    // принятие решения о выходе из TEMP-секции
    if ((GetTickCount()-led_temp_time[iii])>(LEDSettings[iii].Temp_Timer * 100UL))
    {
      need_led_temp[iii] = 0;

      // если не NOP 
      if (LEDSettings[iii].Perm_Control_Code)
      {
        led_time[iii] = GetTickCount();
        led_fase[iii] = 0;
        led_time_limit[iii] = 1;     
        
        
        continue;
      }  
    }
    // ---  
      
      
    if (led_time[iii])
    if ((GetTickCount()-led_time[iii])>led_time_limit[iii])
    {
      
      if (0 == LEDSettings[iii].Reader_Number) ch = SYSTEM_LED_CHANNEL1;
      if (1 == LEDSettings[iii].Reader_Number) ch = SYSTEM_LED_CHANNEL2;
      
      switch (led_fase[iii])
      {  
      case 0:// ON
        if (LED_COLOR_RED   == LEDSettings[iii].Temp_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_GREEN == LEDSettings[iii].Temp_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_OFF   == LEDSettings[iii].Temp_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);}
        
        led_time_limit[iii] = LEDSettings[iii].Temp_Time_ON * 100UL;
        led_time[iii] = GetTickCount();
        led_fase[iii]++;
      break;
    
      case 1:// OFF
        if (LED_COLOR_RED   == LEDSettings[iii].Temp_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_GREEN == LEDSettings[iii].Temp_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_OFF   == LEDSettings[iii].Temp_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);}

        led_time_limit[iii] = LEDSettings[iii].Temp_Time_OFF * 100UL;
        led_time[iii] = GetTickCount();
        led_fase[iii] = 0;
      break;
  
    }// switch    
    }// if  
    
  }// if  
  //////////////////////////////////////////////////////////////////////////////
  
  /////////////////////////////// PERM /////////////////////////////////////////
  else // perm   
  {  
    if (led_time[iii])
    if ((GetTickCount()-led_time[iii])>led_time_limit[iii])
    {
      if (0 == LEDSettings[iii].Reader_Number) ch = SYSTEM_LED_CHANNEL1;
      if (1 == LEDSettings[iii].Reader_Number) ch = SYSTEM_LED_CHANNEL2;
    
      switch (led_fase[iii])
      {  
      case 0:// ON
        if (LED_COLOR_RED   == LEDSettings[iii].Perm_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_GREEN == LEDSettings[iii].Perm_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_OFF   == LEDSettings[iii].Perm_Color_ON){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);}
        
        led_time_limit[iii] = LEDSettings[iii].Perm_Time_ON * 100UL;
        led_time[iii] = GetTickCount();
        led_fase[iii]++;
      break;
    
      case 1:// OFF
        if (LED_COLOR_RED   == LEDSettings[iii].Perm_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_GREEN == LEDSettings[iii].Perm_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);}
        if (LED_COLOR_OFF   == LEDSettings[iii].Perm_Color_OFF){LED_CONTROL(SYSTEM_LED_COLOR_RED, ch, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_OFF);}

        led_time_limit[iii] = LEDSettings[iii].Perm_Time_OFF * 100UL;
        led_time[iii] = GetTickCount();
        led_fase[iii] = 0;
      break;
      }
    }  
  }// else  
  //////////////////////////////////////////////////////////////////////////////
  // ---------------------------------------------------------------------------
  
  
  
  
  
  // ---------------------------------------------------------------------------
  for (unsigned char iii = 0; iii < READER_CHANNELS; iii++)  
  if (buz_time[iii])
  if ((GetTickCount()-buz_time[iii])>buz_time_limit[iii])
  {
    if (0 == BuzzerSettings[iii].Reader_Number) ch = SYSTEM_BEEP_CHANNEL1;
    if (1 == BuzzerSettings[iii].Reader_Number) ch = SYSTEM_BEEP_CHANNEL2;

    switch (buz_fase[iii])
    {  
    case 0:// ON
      
      if (BUZ_NO_TONE == BuzzerSettings[iii].Tone){BEEP_CONTROL(ch, SYSTEM_BEEP_OFF);}
      if (BUZ_OFF     == BuzzerSettings[iii].Tone){BEEP_CONTROL(ch, SYSTEM_BEEP_OFF);}
      if (BuzzerSettings[iii].Tone >= BUZ_DEFAULT_TONE) {if (BuzzerSettings[iii].Time_ON) BEEP_CONTROL(ch, SYSTEM_BEEP_ON);}

      if (BuzzerSettings[iii].Count)
      {
          BuzzerSettings[iii].Count--;
      }
      
      buz_time_limit[iii] = BuzzerSettings[iii].Time_ON * 100UL;
      buz_time[iii] = GetTickCount();
      buz_fase[iii]++;
    break;
    
    case 1:// OFF
     
      ////if (BuzzerSettings[iii].Time_OFF) 
      BEEP_CONTROL(ch, SYSTEM_BEEP_OFF);

      
      if (!BuzzerSettings[iii].Count) {
                                            BuzzerSettings[iii].Tone = BUZ_NO_TONE;
                                            buz_time[iii] = 0;
                                            
                                            break;
                                      } 
       
      
      
      
      buz_time_limit[iii] = BuzzerSettings[iii].Time_OFF * 100UL;
      buz_time[iii] = GetTickCount();
      buz_fase[iii] = 0;
    break;
    }// switch
  }  
  // ---------------------------------------------------------------------------
  
  
  
  
  
  
  
  // ------------ LED ----------------------------------------------------------
//  if (need_led)  
//  {
//    need_led = 0;
//  }
  // ---------------------------------------------------------------------------
  
  
  // ------------ BUZ ----------------------------------------------------------
  if (need_buzzer[0]){ need_buzzer[0] = 0;}
  if (need_buzzer[1]){ need_buzzer[1] = 0;}
  
  // --------------------------------------------------------------------------- 

  
  
  
  
  // ---------------- OUT ------------------------------------------------------  
  if (need_out[0]){ need_out[0] = 0;}
  if (need_out[1]){ need_out[1] = 0;}
  
  
// osdp_OUT   
//#define CTRL_CODE_NOP                    0x00
// сценарий 1  
//#define CTRL_CODE_PERM_OFF_TIME_ABORT    0x01
//#define CTRL_CODE_PERM_ON_TIME_ABORT     0x02
// сценарий 2  
//#define CTRL_CODE_PERM_OFF_TIME_ALLOW    0x03
//#define CTRL_CODE_PERM_ON_TIME_ALLOW     0x04
// сценарий 3  
//#define CTRL_CODE_TEMP_ON_RESUME_PERM    0x05
//#define CTRL_CODE_TEMP_OFF_RESUME_PERM   0x06    
  // ------------ OUT ----------------------------------------------------------
  // по сути обрабатываем тут только 3-й сценарий
  for (unsigned char iii = 0; iii < RELAY_CHANNELS; iii++)
  if (out_temp_time[iii])
  if ((GetTickCount()-out_temp_time[iii])>(OUTSettings[iii].Timer*100UL))
  {
    out_temp_time[iii] = 0;
    
    if (PERM_SETTINGS_ON  == OUTPERMSettings[iii].State) RELAY_CONTROL(iii,SYSTEM_RELAY_ON, 0);  
    if (PERM_SETTINGS_OFF == OUTPERMSettings[iii].State) RELAY_CONTROL(iii,SYSTEM_RELAY_OFF,0);
    
  }  
  
  
  // --------------------------------------------------------------------------- 
 
  
  // --------------------------------------------------------------------------- 
   if (need_bootloader)
  {
    need_bootloader = 0;
    Jump_To_Bootloader();
  }    
  // --------------------------------------------------------------------------- 
 
  /*
  if (need_baudrate[0])
  {
    need_baudrate[0] = 0;
    
    ReInit_UART3(New_BaudRate); 
    Save_Settings();   
    
  }  

  if (need_baudrate[1])
  {
    need_baudrate[1] = 0;
    
    ReInit_UART4(New_BaudRate); 
    Save_Settings();   
    
  }  
  */

  if (need_baudrate)
  {
    need_baudrate = 0;
    
    ReInit_UART3(New_BaudRate); 
    ReInit_UART4(New_BaudRate); 
    Save_Settings();   
    
  }  


  // ---------------------------------------------------------------------------
  if (need_serial)
  {
    need_serial = 0;
    Save_Serial(SERIAL_NUMBER);
  }  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  
  

  
  
  // ---------------------------------------------------------------------------
  // --------------------- INPUTS ----------------------------------------------
  
  if (success_measurement>=2)
  {
    
    for (unsigned char iii = 0; iii<COUNT_DI; iii++)
    {
      // ------------------
      if (Istatr.di[iii] != back_Istatr.di[iii])
      {
        if (!time_Istatr[iii]) time_Istatr[iii] = GetTickCount();
        
      }
      // ------------------
      // ------------------
      if (time_Istatr[iii])
      if ((GetTickCount() - time_Istatr[iii]) > TIME_INPUTS_POLL_MAX)  
      {
        time_Istatr[iii] = 0;
      
        Polling_Reason.ai = 1;
     
        AI_to_osdp_array();
        ///break;
        
      }
      
      
      
      // ------------------
    }// for    
    
    

    // обработаем первоначальный старт
    if (need_first_AI)
    {
      need_first_AI = 0;
      
      Polling_Reason.ai = 1;
      
      AI_to_osdp_array();
    
    }  
    
  
  }// meas

  for (unsigned char iii = 0; iii<COUNT_DI; iii++)
    back_Istatr.di[iii] = Istatr.di[iii];   
  
  
  
 
  
  
  // 
  
  if (need_first_DI)
  {
    need_first_DI = 0;
    // по сути у нас нет обратной связи, и мы сами храним положение реле.
    // изначально оно нулевое, выкл.
    Polling_Reason.relay = 1;
  }  
  
  
  
  
  
  
  
  
 // ---------------------------------------------------------------------------- 
}



void AI_to_osdp_array(void)
{
   for (unsigned char jjj = 0; jjj<COUNT_DI; jjj++)
     toOSDP_Istatr.di[jjj] = Istatr.di[jjj];   
}