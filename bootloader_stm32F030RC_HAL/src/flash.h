// --------------------------------------------------------------
//                          flash.h   
// --------------------------------------------------------------
#ifndef __FLASH_H__
#define __FLASH_H__


#include "bootloader_app.h"



// ----------------- stm32F030xC -----------------------------------------------
#define PAGES_COUNT              (128UL)
#define PAGE_SIZE              (2UL*1024UL)
#define FLASH_SIZE        (PAGES_COUNT*PAGE_SIZE)
// -----------------------------------------------------------------------------

// Зарезервируем полфлешки подо что-нибудь  :) 
#define ALLOW_PAGES_COUNT              (64UL)


#define PAGE_SETTINGS             ALLOW_PAGES_COUNT
#define ADR_SETTINGS              (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SETTINGS)

#define PAGE_SERIAL             (PAGE_SETTINGS+1)
#define ADR_SERIAL             (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SERIAL)


/*
// ----------------- stm32F072 -----------------------------------------------
#define PAGES_COUNT              (64UL)
#define PAGE_SIZE              (2UL*1024UL)
#define FLASH_SIZE        (PAGES_COUNT*PAGE_SIZE)
// -----------------------------------------------------------------------------
*/


#define FLASH_BUF_SIZE_MAX 256
extern unsigned char FlashBuf[FLASH_BUF_SIZE_MAX];



  void Flash_Wait_Busy(void); 
  void Flash_Unlock(void);
  void Flash_Lock(void);
  void Flash_Erase_Page(unsigned long addr);
  void Flash_Mass_Erase(void); 
  void Flash_Write(unsigned long addr, unsigned char* data, unsigned short dataLen);
  void Flash_Read(unsigned long addr, unsigned char* data, unsigned short dataLen);
    
  
  
  void Save_Settings(void);
  void Load_Settings(void);  
  
  
  void Save_Serial(unsigned long sn);
  unsigned long Load_Serial(void);  
  
#endif