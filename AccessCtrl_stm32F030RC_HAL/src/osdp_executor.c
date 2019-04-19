#include "osdp_executor.h"

#include "osdp_server.h"
#include "uart.h"
#include "flash.h"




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
}// Process