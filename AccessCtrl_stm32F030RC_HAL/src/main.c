#include "main.h"
#include "system.h"
#include "uart.h"
#include "flash.h"
#include "bootloader_app.h"
#include "serial.h"    
#include "osdp_server.h"    
#include "adc.h"   

#define TIME_USER_DELAY 500UL

  unsigned char user_state_fase = 0;
  unsigned long TimeLedChange = 0;
  
  unsigned char reset_counter = 0;
  


  
  
  
 

void Start_LED_Indication(void)
{
  SwitchOffLEDs();  HAL_Delay(200);  SwitchOnLEDs();  HAL_Delay(200);

  SwitchOffLEDs();  HAL_Delay(200);  SwitchOnLEDs();  HAL_Delay(200);

  SwitchOffLEDs();  HAL_Delay(200);  SwitchOnLEDs();  HAL_Delay(200);
}









void Process_LED(void)
{
     
     switch (user_state_fase)
     {
     case 0:
            if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
            {
              //UART2_TX_ON();
              //UART3_TX_OFF();
              user_state_fase++;
              TimeLedChange = GetTickCount();
            } break;
     case 1:
            if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
            {
              //UART2_TX_OFF();
              //UART3_TX_ON();
              user_state_fase=0;
              TimeLedChange = GetTickCount();
              
             
              //UART1_TX_ON();
              //HAL_Delay(1);
              //UART1_Send_Byte(0x31);
              //HAL_Delay(1);
              //UART1_TX_OFF(); 

              
              
              
            } break;  
     
     }//switch  

}




void main(void)
{
   /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  GPIO_Init();

  
  Start_LED_Indication();
  
  ////Init_ADC();
  
  
  // ---------------------------------------------------------------------------
  //Init_UART1_To_Console();// все ножки на вход
  // ---------------------------------------------------------------------------
  
  
  // ---------------------------------------------------------------------------
  Init_UART1();
  Init_UART2();
  Init_UART3();
  Init_UART4();
  // ---------------------------------------------------------------------------

  
  UART2_TX_OFF();
  UART3_TX_OFF();
  
  
  //////////////////////////Init_ADC();  
  
  //////////////////// SwitchOnLEDs(); // on debug
  
  
  g_OSDPBuf1 = RxBuf1;
  g_OSDPBuf2 = RxBuf2;
  g_OSDPBuf3 = RxBuf3;
  g_OSDPBuf4 = RxBuf4;
  
  
  __enable_irq();
  
  
  
  //////Start_LED_Indication();
 
    


  while (1)
  {
    
    
    /*

    if (Responce)
    {
      UART4_Send_Byte(Responce);
      Responce = 0;
    }  

    */
    
    
   Process_LED();
    
   //Process_Serial();

   
   
  if (gCompletePacket1) // пакет из UART1
  {
    gCompletePacket1 = 0;
    UART2_Send(g_OSDPBuf1,g_OSDPBufCNT1);
    
  } 

  if (gCompletePacket2) // пакет из UART1
  {
    gCompletePacket2 = 0;
    UART1_Send(g_OSDPBuf2,g_OSDPBufCNT2);
    
  } 

  if (gCompletePacket3) // пакет из UART1
  {
    gCompletePacket3 = 0;
    UART4_Send(g_OSDPBuf3,g_OSDPBufCNT3);
    
  } 
  
  
  
  if (gCompletePacket4) // пакет из UART4
  {
    gCompletePacket4 = 0;
    UART3_Send(g_OSDPBuf4,g_OSDPBufCNT4);
    
  } 
  
  
  
  
  
  }// while

}// main
