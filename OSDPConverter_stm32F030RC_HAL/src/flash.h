// --------------------------------------------------------------
//                          flash.h   
// --------------------------------------------------------------
#ifndef __FLASH_H__
#define __FLASH_H__


#include "bootloader_app.h"
#include "wiegand.h"


// ----------------- stm32F030xC -----------------------------------------------
#define PAGES_COUNT              (128UL)
#define PAGE_SIZE              (2UL*1024UL)
#define FLASH_SIZE        (PAGES_COUNT*PAGE_SIZE)
// -----------------------------------------------------------------------------

#define ALLOW_PAGES_COUNT              (64UL)


#define PAGE_SETTINGS                 (ALLOW_PAGES_COUNT)
#define ADR_SETTINGS                  (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SETTINGS)

#define PAGE_SERIAL                   (PAGE_SETTINGS+1)
#define ADR_SERIAL                    (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SERIAL)

#define PAGE_KEYPAD_CALIB1            (PAGE_SERIAL+1)
#define ADR_KEYPAD_CALIB1             (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_KEYPAD_CALIB1)

#define PAGE_KEYPAD_CALIB2            (PAGE_SERIAL+2)
#define ADR_KEYPAD_CALIB2             (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_KEYPAD_CALIB2)

/*
// ----------------- stm32F072 -----------------------------------------------
#define PAGES_COUNT              (64UL)
#define PAGE_SIZE              (2UL*1024UL)
#define FLASH_SIZE        (PAGES_COUNT*PAGE_SIZE)
// -----------------------------------------------------------------------------
*/


#pragma pack(push,1) 
typedef struct 
{
  unsigned char key[KEY_COUNT];
  unsigned short crc16;
}TKeyPadCalib;
#pragma pack(pop)


extern TKeyPadCalib KeyPadCalib[READER_CHANNELS];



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
    
  
  void Save_KeyPad_Calib(unsigned char idx);
  void Load_KeyPad_Calib(unsigned char idx);
  
    
#endif