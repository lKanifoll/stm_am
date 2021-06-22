#include "main.h"
#include "system.h"
#include "uart.h"
#include "flash.h"
#include "bootloader_app.h"
#include "serial.h"    

#include "variables.h"    
#include "wdt.h"    

#define TIME_LED_DELAY 333UL
#define TIME_LED_ERROR_DELAY 200UL

unsigned char user_state_fase = 0;
unsigned long TimeLedChange = 0;
  
unsigned char reset_counter = 0;
  


volatile unsigned long load_partition;
  
  
 

void Start_LED_Indication(void)
{
  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);
}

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


void GetAddress(void)
{

  Address = 1*A0() + 2*A1() + 4*A2() + 8*A3() + 16*A4();

}


void Process_User_Button_Action(void)
{
  //unsigned long buf[5];
/*
  
   if (USER_BUTTON())
    {
      HAL_Delay(100);
      if (USER_BUTTON())
      {
        
          

       TimeLedChange = GetTickCount();
      }  
    }  
*/
}




void Process_LED(void)
{
     switch (user_state_fase)
     {
       
     case 0:
            if ((GetTickCount()-TimeLedChange)>TIME_LED_DELAY)
            {
              LED_ERROR_ON();
              LED_LINK1_OFF();
              LED_LINK2_OFF();
              user_state_fase++;
              if (g_bootloader_error) user_state_fase=10;
              
              TimeLedChange = GetTickCount();
            } break;
     case 1:
            if ((GetTickCount()-TimeLedChange)>TIME_LED_DELAY)
            {
              LED_ERROR_OFF();
              LED_LINK1_ON();
              LED_LINK2_OFF();
              user_state_fase++;
              TimeLedChange = GetTickCount();
              if (g_bootloader_error) user_state_fase=10;
              
              
                  
              
              /*
              UART3_TX_ON();
              HAL_Delay(1);
              UART3_Send_Byte(0x31);
              HAL_Delay(1);
              UART3_TX_OFF(); 
              */
              
              
            } break;  
     case 2:
            if ((GetTickCount()-TimeLedChange)>TIME_LED_DELAY)
            {
              LED_ERROR_OFF();
              LED_LINK1_OFF();
              LED_LINK2_ON();
              user_state_fase=0;
              if (g_bootloader_error) user_state_fase=10;
              
              TimeLedChange = GetTickCount();
            } break;
            
            
            
            
            
            
            
            
     // ВЕТКА ДЛЯ ОШИБОК
     case 10:
            if ((GetTickCount()-TimeLedChange)>TIME_LED_ERROR_DELAY)
            {
              LED_ERROR_ON();
              LED_LINK1_ON();
              LED_LINK2_ON();
              user_state_fase++;
              if (!g_bootloader_error) user_state_fase = 0;
              
              TimeLedChange = GetTickCount();
            } break;
     case 11:
            if ((GetTickCount()-TimeLedChange)>TIME_LED_ERROR_DELAY)
            {
              LED_ERROR_OFF();
              LED_LINK1_OFF();
              LED_LINK2_OFF();
              user_state_fase = 10;
              if (!g_bootloader_error) user_state_fase = 0;
              
              TimeLedChange = GetTickCount();
            } break;
            
     }//switch  

}




void main(void)
{
  
  //__HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF
  
  
   /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  GPIO_Init();

  Load_Settings();  
  
  Init_UART3();
  Init_UART4();
  
  //////////////////// SwitchOnLEDs(); // on debug
  
  SERIAL_NUMBER = Load_Serial();
  
  
  InitWDT();
  
  __enable_irq();
  
  
  Start_LED_Indication();
  
  ///////////////////////////////////////////////////////////////////////////////Start_Configuration();
  
  GetAddress();
  
  //-------------------------- Read section number for start app
  Flash_Unlock();  
  Flash_Read(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);
  if(load_partition == 0xFFFFFFFF)
  {
    load_partition = 1;
  }
  Flash_Lock();  
  //--------------------------
  while (1)
  {
    
    
    WDT();// implementating robust system
    
    /*
    if (Responce)
    {
      UART_Send_Byte(Responce);
      Responce = 0;
    }  
    */
    
    Process_User_Button_Action();
    
    Process_LED();
    
    
    
    if (gCompletePacket3) 
    {
      gCompletePacket3 = 0; 
      Process_Serial(Rx3Buf,&Rx3BufCnt); 
      Process_Bootloader(Tx3Buf,(unsigned short*)&Tx3Bufptr);
    }
    if (gCompletePacket4) 
    {
      gCompletePacket4 = 0; 
      Process_Serial(Rx4Buf,&Rx4BufCnt); 
      Process_Bootloader(Tx4Buf,(unsigned short*)&Tx4Bufptr);
    }
    
    Jump5sec();
    
    

  }// while

}// main
