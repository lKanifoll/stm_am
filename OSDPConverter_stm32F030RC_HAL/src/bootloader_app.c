// -----------------------------------------------------------------------------
//
//                усок дл¤ перехода в бутлодер
//
// -----------------------------------------------------------------------------

#include "stm32f0xx.h"
#include "bootloader_app.h"
#include <string.h>



// -----------------------------------------------------------------------------

//#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS + 0x00003000)
#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS)

// -----------------------------------------------------------------------------
#define RAM_START_ADDR 0x20000000
// -----------------------------------------------------------------------------
#define COUNT_INTERRUPTS 48
// -----------------------------------------------------------------------------


////////////////////////////////// CHECKSUM ////////////////////////////////////


unsigned char g_bootloader_error = 0;// глобальные ошибки бутлодера [отдаем при запросе] 



unsigned char bootloader_mode = 0;// режим работы бутлодера 


void Remap_Table(void)
{
  memcpy((void*)RAM_START_ADDR, (const void*)MAIN_PROGRAM_START_ADDRESS, (COUNT_INTERRUPTS*4UL));
}// void Remap_Table(void)
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// ѕереход из бутлодера в пользовательское приложение
void Jump_To_Bootloader(void)
{
	typedef void (*pFunction)(void);
	
	uint32_t  JumpAddress = *(__IO uint32_t*)(MAIN_PROGRAM_START_ADDRESS + 4);
	pFunction Jump = (pFunction)JumpAddress;
	
	HAL_RCC_DeInit();
	HAL_DeInit();
	
	SysTick->CTRL = 0;
	SysTick->LOAD = 0;
	SysTick->VAL  = 0;
	
	Remap_Table();
	
	__HAL_RCC_WWDG_CLK_DISABLE();
	__HAL_RCC_SYSCFG_CLK_ENABLE();
	__HAL_SYSCFG_REMAPMEMORY_SRAM();
	
	__set_MSP(*(__IO uint32_t*)MAIN_PROGRAM_START_ADDRESS);
	Jump();
}
// -----------------------------------------------------------------------------
  


