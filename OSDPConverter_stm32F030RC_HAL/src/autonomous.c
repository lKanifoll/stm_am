#include "autonomous.h"
#include "serial.h"
#include "osdp_server.h"
#include "system.h"
#include "wiegand.h"

#define MAX_TIME_NOT_CONNECTION (8UL *1000UL)

#define MAX_TIME_RATTLING (50UL)


TConfigAP ConfigAP;


unsigned char mode_autonomous = MODE_AUTONOMOUS_OFF;


unsigned long time_rattling[TARGETS_COUNT] = {0,0,0,0,0,0,0,0};
unsigned long time_open_door[RELAY_CHANNELS] = {0,0};
unsigned long max_time_open_door[RELAY_CHANNELS] = {0,0};


#define MAX_TIME_BEEP 100UL
#define MAX_TIME_GREEN_LED 3000UL
#define MAX_TIME_BLACK_LED 500UL


unsigned char Need_Green3000_Black500[READER_CHANNELS] = {0,0};
unsigned char Fase_Green3000_Black500 = 0;
unsigned long Time_Green3000_Black500 = 0;

unsigned char first_time_in_connection_mode = 0;


void Process_Green3000_Black500(void)
{
     
   // Выясним . какие ридеры есть в конфиге   
   Need_Green3000_Black500[0] = 0;
   Need_Green3000_Black500[1] = 0;
   
   for (unsigned char iii = 0; iii < TARGETS_COUNT; iii++)
   {
     if (ConfigAP.Group[iii].Target == (TARGET_READER1 + READER_TARGET_NUMBER_ADD))  
       Need_Green3000_Black500[0] = 1;   

     if (ConfigAP.Group[iii].Target == (TARGET_READER2 + READER_TARGET_NUMBER_ADD))  
       Need_Green3000_Black500[1] = 1;   

   }   
      
   // ---------------------------------------------------------------------
      //////// Алгоритм  GREEN3000-BLACK500(BEEP100)
  if (Need_Green3000_Black500[0] + Need_Green3000_Black500[1]) 
  switch (Fase_Green3000_Black500)
  {
  case 0:
  {
    if (Need_Green3000_Black500[0]) {LED_CONTROL(SYSTEM_LED_COLOR_GREEN, 0, SYSTEM_LED_ON);LED_CONTROL(SYSTEM_LED_COLOR_RED, 0, SYSTEM_LED_OFF);}
    if (Need_Green3000_Black500[1]) {LED_CONTROL(SYSTEM_LED_COLOR_GREEN, 1, SYSTEM_LED_ON);LED_CONTROL(SYSTEM_LED_COLOR_RED, 1, SYSTEM_LED_OFF);}
    
    Fase_Green3000_Black500++;
    Time_Green3000_Black500  = GetTickCount();
  } 
  break;
  case 1:
  {
    if ((GetTickCount() - Time_Green3000_Black500)>MAX_TIME_GREEN_LED)
    {
      if (Need_Green3000_Black500[0]) {LED_CONTROL(SYSTEM_LED_COLOR_GREEN, 0, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, 0, SYSTEM_LED_OFF);BEEP_CONTROL(0, SYSTEM_BEEP_ON);}
      if (Need_Green3000_Black500[1]) {LED_CONTROL(SYSTEM_LED_COLOR_GREEN, 1, SYSTEM_LED_OFF);LED_CONTROL(SYSTEM_LED_COLOR_RED, 1, SYSTEM_LED_OFF);BEEP_CONTROL(1, SYSTEM_BEEP_ON);}    
       
       Fase_Green3000_Black500++;
       Time_Green3000_Black500  = GetTickCount();

    }  
  } 
  break;
  case 2:
  {
    if ((GetTickCount() - Time_Green3000_Black500)>MAX_TIME_BEEP)
    {
       if (Need_Green3000_Black500[0]) BEEP_CONTROL(0, SYSTEM_BEEP_OFF);
       if (Need_Green3000_Black500[1]) BEEP_CONTROL(1, SYSTEM_BEEP_OFF);    
       
       Fase_Green3000_Black500++;
       Time_Green3000_Black500  = GetTickCount();

    }  
  }
  break;  
  case 3:
  {
    if ((GetTickCount() - Time_Green3000_Black500)>(MAX_TIME_BLACK_LED-MAX_TIME_BEEP))
    {
       Fase_Green3000_Black500 = 0;
       Time_Green3000_Black500  = GetTickCount();

    }  
  } 
  break;
  default:Fase_Green3000_Black500 = 0;break;
  }// switch Fase_Green3000_Black500 
 
}




void Process_Autonomous(void)
{
unsigned char ch;

unsigned long tmp_ulong3;
unsigned long tmp_ulong4;

unsigned char val;

    tmp_ulong3 = good_packet_rx3_last_time;
    tmp_ulong4 = good_packet_rx4_last_time;
    #define NOT_CONNECTION() ( ((GetTickCount()-tmp_ulong3)>MAX_TIME_NOT_CONNECTION) && ((GetTickCount()-tmp_ulong4)>MAX_TIME_NOT_CONNECTION))

    
    if (NOT_CONNECTION()) MODE_AUTONOMOUS = MODE_AUTONOMOUS_ON; else MODE_AUTONOMOUS = MODE_AUTONOMOUS_OFF;
    
    if (MODE_AUTONOMOUS == MODE_AUTONOMOUS_ON)  
    {  
      // ---------------------- 0 ----------------------------------------------

      if (ConfigAP.Group[TARGET_SENS1].Enable)
      {
        if (!time_rattling[TARGET_SENS1])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_SENS1]; 
          if ((val == VAL_SENS_1)||(val == VAL_SENS_SHORTCUT)) time_rattling[TARGET_SENS1] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_SENS1]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_SENS1] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_SENS1];
            if ((val == VAL_SENS_1) || (val == VAL_SENS_SHORTCUT))
            {  
              
              ch = ConfigAP.Group[TARGET_SENS1].Relay;
              
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_SENS1].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
      }// .Enable  
      
      // -----------------------------------------------------------------------
      // ---------------------- 1 ----------------------------------------------
      if (ConfigAP.Group[TARGET_EXIT1].Enable)
      {

        if (!time_rattling[TARGET_EXIT1])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_EXIT1];
          if ((val == VAL_EXIT_1)||(val == VAL_EXIT_SHORTCUT)) time_rattling[TARGET_EXIT1] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_EXIT1]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_EXIT1] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_EXIT1];
            if ((val == VAL_EXIT_1)||(val == VAL_EXIT_SHORTCUT))
            {  
              
              ch = ConfigAP.Group[TARGET_EXIT1].Relay;
              
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_EXIT1].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
      
      }// .Enable   
      // -----------------------------------------------------------------------
      // ---------------------- 2 ----------------------------------------------
      if (ConfigAP.Group[TARGET_DOOR1].Enable)
      {

        if (!time_rattling[TARGET_DOOR1])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_DOOR1];
          if ((val == VAL_DOOR_1)||(val == VAL_DOOR_SHORTCUT)) time_rattling[TARGET_DOOR1] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_DOOR1]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_DOOR1] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_DOOR1];
            if ((val == VAL_DOOR_1)||(val == VAL_DOOR_SHORTCUT))
            {  
              
              ch = ConfigAP.Group[TARGET_DOOR1].Relay;
              
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_DOOR1].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
        
      
      }// .Enable   
      // -----------------------------------------------------------------------

      // ---------------------- 3 ----------------------------------------------
      if (ConfigAP.Group[TARGET_SENS2].Enable)
      {

        if (!time_rattling[TARGET_SENS2])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_SENS2];
          if ((val == VAL_SENS_1)||(val == VAL_SENS_SHORTCUT)) time_rattling[TARGET_SENS2] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_SENS2]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_SENS2] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_SENS2];
            if ((val == VAL_SENS_1)||(val == VAL_SENS_SHORTCUT))
            {  
                           
              ch =  ConfigAP.Group[TARGET_SENS2].Relay;
                
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_SENS2].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
        
      
      }// .Enable   
      // -----------------------------------------------------------------------
      // ---------------------- 4 ----------------------------------------------
      if (ConfigAP.Group[TARGET_EXIT2].Enable)
      {
        
        if (!time_rattling[TARGET_EXIT2])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_EXIT2];
          if ((val == VAL_EXIT_1)||(val == VAL_EXIT_SHORTCUT)) time_rattling[TARGET_EXIT2] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_EXIT2]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_EXIT2] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_EXIT2];
            if ((val == VAL_EXIT_1)||(val == VAL_EXIT_SHORTCUT))
            {  
                           
              ch = ConfigAP.Group[TARGET_EXIT2].Relay;
                
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_EXIT2].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
      
      
      }// .Enable   
      // -----------------------------------------------------------------------
      // ---------------------- 5 ----------------------------------------------
      if (ConfigAP.Group[TARGET_DOOR2].Enable)
      {
      
        if (!time_rattling[TARGET_DOOR2])// чтобы второй раз не войти - а дребезг распознать
        {
          // нажата кнопка
          val = Istatr.di[ISTATR_BUF_IND_DOOR2];
          if ((val == VAL_DOOR_1)||(val == VAL_DOOR_SHORTCUT)) time_rattling[TARGET_DOOR2] = GetTickCount();
        }
        else
        {  
          if ((GetTickCount() - time_rattling[TARGET_DOOR2]) > MAX_TIME_RATTLING)// дребезг
          {
            time_rattling[TARGET_DOOR2] = 0;// обнулим безусловно
            val = Istatr.di[ISTATR_BUF_IND_DOOR2];
            if ((val == VAL_DOOR_1)||(val == VAL_DOOR_SHORTCUT))
            {  
                           
              ch = ConfigAP.Group[TARGET_DOOR2].Relay;
              
              if (ch < RELAY_CHANNELS)
              {
                time_open_door[ch] = GetTickCount();
                max_time_open_door[ch] =ConfigAP.Group[TARGET_DOOR2].Time*1000UL;
                RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
              } 
            }// VAL_xxxx_1
          }// дребезг
        }// else   
      
      }// .Enable   
      // -----------------------------------------------------------------------


      // ---------------------- 6 ----------------------------------------------
      if (ConfigAP.Group[TARGET_READER1].Enable)
      {
        if (Any_Card_Connect[0])
        {
          unsigned char ch;
          
          Any_Card_Connect[0]    = 0;
          time_card_present[0]   = 0;
          Polling_Reason.card[0] = 0;

          ch = ConfigAP.Group[TARGET_READER1].Relay; 
          
          if (ch < RELAY_CHANNELS)
          {
            time_open_door[ch] = GetTickCount();
            max_time_open_door[ch] =ConfigAP.Group[TARGET_READER1].Time*1000UL;
            RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
            
            //LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);
            //time_start_green_led[ch] = GetTickCount();
            
          } 
          
          
        }  
        
      
      }// .Enable   
      // -----------------------------------------------------------------------
      // ---------------------- 7 ----------------------------------------------
      if (ConfigAP.Group[TARGET_READER2].Enable)
      {
        if (Any_Card_Connect[1])
        {
          unsigned char ch;
          
          Any_Card_Connect[1]    = 0;
          time_card_present[1]   = 0;
          Polling_Reason.card[1] = 0;

          ch = ConfigAP.Group[TARGET_READER2].Relay;
            
          if (ch < RELAY_CHANNELS)
          {
            time_open_door[ch] = GetTickCount();
            max_time_open_door[ch] =ConfigAP.Group[TARGET_READER2].Time*1000UL;
            RELAY_CONTROL(ch,SYSTEM_RELAY_ON,0);
            
            //LED_CONTROL(SYSTEM_LED_COLOR_GREEN, ch, SYSTEM_LED_ON);
            //time_start_green_led[ch] = GetTickCount();
            
          } 
          
          
        }  
      
      }// .Enable   
      // -----------------------------------------------------------------------
 
     
   
     Process_Green3000_Black500();   
      
      
     first_time_in_connection_mode = 1; 
      
      
    }// Автономус
    else 
    { // если появилась связь, то время обнулим - если реле включено - выключится само - потом уже не будет 
      max_time_open_door[RELAY_NUMBER_ONE] = 0;
      max_time_open_door[RELAY_NUMBER_TWO] = 0;
      
      Fase_Green3000_Black500 = 0;
      
      
      if (first_time_in_connection_mode)
      {
        first_time_in_connection_mode = 0;
        
        for (unsigned char iii = 0; iii < READER_CHANNELS; iii++)   
        {
          LED_CONTROL(SYSTEM_LED_COLOR_GREEN, iii, SYSTEM_LED_OFF);
          LED_CONTROL(SYSTEM_LED_COLOR_RED, iii, SYSTEM_LED_OFF);
          BEEP_CONTROL(iii, SYSTEM_BEEP_OFF);     
        }  
        
      }
      
    }  
    
    
    
    
    // --------------- ВЫКЛЮЧЕНИЕ РЕЛЕ -----------------------------------------
    // каждое из устройств продляет время (или устанавливает)
    // 
    
      // RELAY OFF
      // надо выключить реле   
      for (unsigned char iii = 0; iii < RELAY_CHANNELS; iii++)   
      if (time_open_door[iii])
      if ((GetTickCount()-time_open_door[iii])>max_time_open_door[iii])
      {
        time_open_door[iii] = 0;
        RELAY_CONTROL(iii,SYSTEM_RELAY_OFF,0);       
      } // for RELAY_CHANNELS
    // ---------------------------------------------------------------------
    
    
    
} 













/* 26.03.2020 - убираем 
#define MAX_TIME_NOT_CONNECTION (2UL *1000UL)
#define NOT_CONNECTION() ( ((GetTickCount()-tmp_ulong3)>MAX_TIME_NOT_CONNECTION) && ((GetTickCount()-tmp_ulong4)>MAX_TIME_NOT_CONNECTION))

#define MAX_TIME_FOR_OPEN_DOOR (3UL*1000UL)
unsigned long time_open_door0 = 0UL;
unsigned long time_open_door1 = 0UL;

#define MAX_TIME_RATTLING (50UL)
unsigned long time_rattling0 = 0UL;
unsigned long time_rattling1 = 0UL;

// И так, сейчас работаем следующим образом:
// 1) Определяем, что нет связи с верхним уровнем (2 секунды оставил).
//    Учитываем трафик и на другие адреса.
//    Т.е. Если нет активности по UART - ставим флаг отсутствия связи 
// 
// 2) Выпускаем людей по кнопке (первая кнопка - первое Реле) (вторая кнопка - второе Реле) - что нажмут. 
//  Включаем на 3 секунды реле. Потом выключаем.

   
//Все. Остальные работы указано заморозить.
// прошивку выложил в git. 

void Process_Autonomous(void)
{
unsigned long tmp_ulong3;
unsigned long tmp_ulong4;

    tmp_ulong3 = packet_rx3_last_time;
    tmp_ulong4 = packet_rx4_last_time;
    
    if (NOT_CONNECTION())
    {
      // RELAY 1  ON    
      if (!time_rattling0)// чтобы второй раз не войти - а дребезг распознать
      {
        // нажата кнопка 0 - включаю реле 0 на 3 сек    
        if (Istatr.di[ISTATR_BUF_IND_EXIT1] == VAL_EXIT_1) time_rattling0 = GetTickCount();
      }
      else
      {  
        if ((GetTickCount() - time_rattling0) > MAX_TIME_RATTLING)// дребезг
        {
          time_rattling0 = 0;// обнулим безусловно
          if (Istatr.di[ISTATR_BUF_IND_EXIT1] == VAL_EXIT_1)
          {  
            time_open_door0 = GetTickCount();
            RELAY_CONTROL(0,SYSTEM_RELAY_ON,0);
         }
        }// дребезг
      }// else   
        
      
      // RELAY 2 ON
      if (!time_rattling1)// чтобы второй раз не войти - а дребезг распознать
      {
        // нажата кнопка 0 - включаю реле 0 на 3 сек    
        if (Istatr.di[ISTATR_BUF_IND_EXIT2] == VAL_EXIT_1) time_rattling1 = GetTickCount();
      }
      else
      {  
        if ((GetTickCount() - time_rattling1) > MAX_TIME_RATTLING)// дребезг
        {
          time_rattling1 = 0;// обнулим безусловно
          if (Istatr.di[ISTATR_BUF_IND_EXIT2] == VAL_EXIT_1)
          {  
            time_open_door1 = GetTickCount();
            RELAY_CONTROL(1,SYSTEM_RELAY_ON,0);
         }
        }// дребезг
      }// else   
      
      
      
      
      
      
      
      // RELAY 1 OFF
      // надо выключить реле 0      
      if (time_open_door0)
      if ((GetTickCount()-time_open_door0)>MAX_TIME_FOR_OPEN_DOOR)
      {
        time_open_door0 = 0;
        RELAY_CONTROL(0,SYSTEM_RELAY_OFF,0);
      }  
      
      // RELAY 2 OFF
      // надо выключить реле 1
      if (time_open_door1)
      if ((GetTickCount()-time_open_door1)>MAX_TIME_FOR_OPEN_DOOR)
      {
        time_open_door1 = 0;
        RELAY_CONTROL(1,SYSTEM_RELAY_OFF,0);
      }  
        
    }// NOT CONNECTION
    
    
}// Process
*/