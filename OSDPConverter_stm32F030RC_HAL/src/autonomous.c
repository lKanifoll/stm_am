#include "autonomous.h"
#include "serial.h"
#include "osdp_server.h"
#include "system.h"

#define MAX_TIME_NOT_CONNECTION (2UL *1000UL)
#define NOT_CONNECTION() ( ((GetTickCount()-tmp_ulong3)>MAX_TIME_NOT_CONNECTION) && ((GetTickCount()-tmp_ulong4)>MAX_TIME_NOT_CONNECTION))


#define MAX_TIME_FOR_OPEN_DOOR (3UL*1000UL)
unsigned long time_open_door0 = 0UL;
unsigned long time_open_door1 = 0UL;

#define MAX_TIME_RATTLING (50UL)
unsigned long time_rattling0 = 0UL;
unsigned long time_rattling1 = 0UL;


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
