// -----------------------------------------------------------------------------
//
//               Кусок для перехода в бутлодер
//
// -----------------------------------------------------------------------------

#include "stm32f0xx.h"
#include "bootloader_app.h"
#include <string.h>



// -----------------------------------------------------------------------------
#define BOOTLOADER_START_ADDRESS   0x08000000
//#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS + 0x00003000)
#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS)

// -----------------------------------------------------------------------------
#define RAM_START_ADDR 0x20000000
// -----------------------------------------------------------------------------
#define COUNT_INTERRUPTS 48
// -----------------------------------------------------------------------------


////////////////////////////////// CHECKSUM ////////////////////////////////////







unsigned char g_bootloader_error = 0;// глобальные ошибки бутлодера [отдаем при запросе] 

unsigned long Flash_Addr_Offset = 0UL; // Глобальный оффсет

unsigned char bootloader_mode = 0;// режим работы бутлодера 


void Remap_Table(void)
{
  
  // Copy interrupt vector table to the RAM.
  // копируем таблицу векторов прерываний в начало оперативной памяти 
  memcpy((void*)RAM_START_ADDR, (const void*)MAIN_PROGRAM_START_ADDRESS, (COUNT_INTERRUPTS*4UL));
  
  
  /* // работает и без HAL 
  __enable_irq();
  SYSCFG->CFGR1 |= SYSCFG_CFGR1_MEM_MODE;  
  RCC->APB2ENR |= RCC_APB2ENR_SYSCFGCOMPEN;
  __disable_irq();
  */ 
  /*
 __enable_irq();
  __HAL_RCC_AHB_FORCE_RESET();

  //  Enable SYSCFG peripheral clock
  __HAL_RCC_SYSCFG_CLK_ENABLE();

  __HAL_RCC_AHB_RELEASE_RESET();

  
  __HAL_SYSCFG_REMAPMEMORY_SRAM();
  __disable_irq();
  */
}// void Remap_Table(void)
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Переход из бутлодера в пользовательское приложение
void Jump_To_Bootloader(void)
{
  
  /*
  unsigned long Jump_Address;
  typedef void (*pFunction)(void);
  pFunction pJump_To_Application;// определим функцию
  
  
  // этим кусочком заменим, для отладки, чтобы видно было в debugger
  //uint32_t *pMem = (uint32_t *)MAIN_PROGRAM_START_ADDRESS;
  //  __set_MSP(*pMem);
  //  pMem++;
  //  void (*pJump_To_Application)(void) = (void (*)(void))(*pMem);

  
  // выключил все прерывания  
  __disable_irq();
  NVIC_DisableIRQ(SysTick_IRQn);
  NVIC_DisableIRQ(USART3_6_IRQn);
  NVIC_DisableIRQ(FLASH_IRQn);
  NVIC_DisableIRQ(ADC1_IRQn);
  NVIC_DisableIRQ(TIM15_IRQn);
  NVIC_DisableIRQ(TIM1_CC_IRQn);
 
  
  
  
  // важно ! ---------------------------------
   SysTick->CTRL  = SysTick_CTRL_CLKSOURCE_Msk;
  // -----------------------------------------
  
  Remap_Table();
  
  
  
  
  Jump_Address = *(__IO uint32_t*) (MAIN_PROGRAM_START_ADDRESS + 4UL);// +4 байта = указатель на reset handler
  
  pJump_To_Application = (pFunction) Jump_Address;
  
  // Initialize user application's Stack Pointer 
  __set_MSP(*(__IO unsigned long*) MAIN_PROGRAM_START_ADDRESS);
  
  pJump_To_Application();// Yahhooo мы свободны!
  
*/
    typedef void (*pFunction)(void);
  
    uint32_t  JumpAddress = *(__IO uint32_t*)(MAIN_PROGRAM_START_ADDRESS + 4);
    pFunction Jump = (pFunction)JumpAddress;
    
    HAL_RCC_DeInit();
    HAL_DeInit();
    
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;
    
    Remap_Table();
    
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_SYSCFG_REMAPMEMORY_SRAM();
    
    __set_MSP(*(__IO uint32_t*)MAIN_PROGRAM_START_ADDRESS);
    Jump();
  

}
// -----------------------------------------------------------------------------
  


