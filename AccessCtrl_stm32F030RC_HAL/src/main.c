#include "main.h"
#include "system.h"
#include "uart.h"
#include "flash.h"
#include "serial.h"    
#include "osdp_server.h"    
#include "adc.h"   
#include "osdp_executor.h"
#include "wdt.h"   
#include "variables.h"   
#include "osdp_global.h"


#define TIME_USER_DELAY 500UL

  unsigned char user_state_fase = 0;
  unsigned long TimeLedChange = 0;
  
  unsigned char reset_counter = 0;
  


 

void Start_LED_Indication(void)
{
  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);

  SwitchOffLEDs();  Delay(200);  SwitchOnLEDs();  Delay(200);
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

  
  RASPBERRY_GPIO11_RESET();
  RASPBERRY_GPIO27_RESET();
  
  
  Start_LED_Indication();
  
  Init_ADC();
  
  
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
  
  
  Load_Settings();
  
  ReInit_UART2(Baudrate_UART2);
  ReInit_UART3(Baudrate_UART3);
  
  //////////////////////////Init_ADC();  
  
  //////////////////// SwitchOnLEDs(); // on debug
  
  
  g_OSDPBuf1 = RxBuf1;
  g_OSDPBuf2 = RxBuf2;
  g_OSDPBuf3 = RxBuf3;
  g_OSDPBuf4 = RxBuf4;
  
  
  Init_Process_OSDP();
  
  InitWDT();
  //StartWDT();
    
  __enable_irq();
  
  
  
  //////Start_LED_Indication();
 
    


  while (1)
  {
    
   WDT();// implementing robust system

   
 		 Process_ADC();
    
    /*

    if (Responce)
    {
      UART4_Send_Byte(Responce);
      Responce = 0;
    }  

    */
    
    
   // Если нет питания - сигнализируем Малинке
				
    if (LowPower() == POWER_STATE_FAILURE) 
    {
      RASPBERRY_GPIO11_SET(); 
      Polling_Reason.power_on_was_send = 0;
      
      if (!Polling_Reason.power_off_was_send)
      {Polling_Reason.power = 1;Polling_Reason.power_state = POWER_STATE_FAILURE; Polling_Reason.power_off_was_send = 1;}
    } 
    else 
    {
      RASPBERRY_GPIO11_RESET();
      Polling_Reason.power_off_was_send = 0;
      
      if (!Polling_Reason.power_on_was_send)
      {Polling_Reason.power = 1;Polling_Reason.power_state = POWER_STATE_NORMAL; Polling_Reason.power_on_was_send = 1;}
      
    } 
   // --------
    
    
   Process_LED();
    
   // -------- //Process_Serial();

   Process_Executor();

  
   
   
   
   
  if (gCompletePacket1) // пакет из UART1
  {
    gCompletePacket1 = 0;
   
    unsigned char retranslator = 1;
    
    // если OSDP-пакет и адрес 0 то
    Process_OSDP(g_OSDPBuf1,&g_OSDPBufCNT1,&retranslator);
    // иначе
    if (retranslator) UART2_Send(g_OSDPBuf1,g_OSDPBufCNT1);
      //if (!time_reinit_uart2)  UART2_Send(g_OSDPBuf1,g_OSDPBufCNT1); else {if ((GetTickCount()-time_reinit_uart2)>TIME_REINIT_UART_MAX) time_reinit_uart2=0;}
    
  } 

  if (gCompletePacket2) // пакет из UART2
  {
    gCompletePacket2 = 0;
    UART1_Send(g_OSDPBuf2,g_OSDPBufCNT2);
    
  } 

  if (gCompletePacket3) // пакет из UART3
  {
    gCompletePacket3 = 0;
    UART4_Send(g_OSDPBuf3,g_OSDPBufCNT3);
    
  } 
  
  
  
  if (gCompletePacket4) // пакет из UART4
  {
    gCompletePacket4 = 0;

    unsigned char retranslator = 1;
    
    // если OSDP-пакет и адрес 0 то
    Process_OSDP(g_OSDPBuf4,&g_OSDPBufCNT4,&retranslator);
    // иначе
    if (retranslator) UART3_Send(g_OSDPBuf4,g_OSDPBufCNT4);
          //if (!time_reinit_uart3)  UART3_Send(g_OSDPBuf4,g_OSDPBufCNT4); else {if ((GetTickCount()-time_reinit_uart3)>TIME_REINIT_UART_MAX) time_reinit_uart3=0;}

  } 
  
  
  
  
  
  }// while

}// main
