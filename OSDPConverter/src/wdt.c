#include "wdt.h"
#include "system.h"


#define ENABLE_WDT           0x0000CCCC
#define WRITE_ACCESS_REG_WDT 0x00005555
#define RESET_WDT            0x0000AAAA

void InitWDT(void)
{
  // тактирование 
  __HAL_RCC_WWDG_CLK_ENABLE();
  
  // Enable watchdog
  IWDG->KR = ENABLE_WDT;
  
  // Key to enable access to the IWDG_PR, IWDG_RLR, IWDG_WINR
  IWDG->KR = WRITE_ACCESS_REG_WDT;
  
  // Prescaler divider feeding the counter clock = 16
  // 48MHz / 16  = 3 MHz        => 4096 / 3 MHz = 1,365 ms
  IWDG->PR = IWDG_PR_PR_1;
  
  // 0FFF = 4095 = 2^12
  IWDG->RLR = IWDG_RLR_RL;
  
  // wait wdt settings enabling 
  while (IWDG->SR)
  {
   // add time out here for a robust application 
  }
  
  
}


void StopWDT(void)
{

}


void StartWDT(void)
{
 
}


void WDT(void)
{
  // Обновление таймера выполняется командой 
  IWDG->KR = RESET_WDT;
}






