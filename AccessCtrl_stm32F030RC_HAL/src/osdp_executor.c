#include "osdp_executor.h"

#include "osdp_server.h"
#include "uart.h"
#include "flash.h"
#include "osdp_global.h"
#include "adc.h"

#include "system.h"

void Process_Executor(void)
{
 
  // ---------------------------------------------------------------------------
  if (need_baudrate[0])
  {
    need_baudrate[0] = 0;
    
    ReInit_UART2(Baudrate_UART2);
    Save_Settings();
  }
  // ---------------------------------------------------------------------------  
  
  
  // ---------------------------------------------------------------------------
  if (need_baudrate[1])
  {
    need_baudrate[1] = 0;
    
    ReInit_UART3(Baudrate_UART3);    
    Save_Settings();
  }
  // ---------------------------------------------------------------------------  
  
  
  
  
  
  
  
  
  
  
  
  
  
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
     
        for (unsigned char jjj = 0; jjj<COUNT_DI; jjj++)
        toOSDP_Istatr.di[jjj] = Istatr.di[jjj];   

        ///break;
        
      }  
      // ------------------
    }// for    
    
    
  
  }

  
  for (unsigned char iii = 0; iii<COUNT_DI; iii++)
    back_Istatr.di[iii] = Istatr.di[iii];   
  
  
  
  
  
  
  
  
  
}// Process