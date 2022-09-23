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

#ifdef MODEL2
#define ALLOW_PAGES_COUNT              (64UL) 
#endif

#ifdef MODEL3
#define ALLOW_PAGES_COUNT              (97UL) 
#endif


/*
#ifdef MODEL3
#define ALLOW_PAGES_COUNT              (122UL) // 0x0803D000

#define card_start 					   (70UL)  // 0x08023000

#endif 
*/



#define PAGE_SETTINGS                 (ALLOW_PAGES_COUNT)
#define ADR_SETTINGS                  (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SETTINGS)

#define PAGE_SERIAL                   (PAGE_SETTINGS+1)
#define ADR_SERIAL                    (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SERIAL)

#define PAGE_SCBK                     (PAGE_SERIAL+1)
#define ADR_SCBK                      (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_SCBK)

#define PAGE_KEYPAD_CALIB1            (PAGE_SCBK+1)
#define ADR_KEYPAD_CALIB1             (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_KEYPAD_CALIB1)

#define PAGE_KEYPAD_CALIB2            (PAGE_SERIAL+2)
#define ADR_KEYPAD_CALIB2             (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_KEYPAD_CALIB2)

#define PAGE_CONFIG_AP                (PAGE_KEYPAD_CALIB2+1)
#define ADR_CONFIG_AP                 (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_CONFIG_AP)

#define PAGE_START_CARDS              (PAGE_CONFIG_AP+1)
#define ADR_START_CARDS               (BOOTLOADER_START_ADDRESS+PAGE_SIZE*PAGE_START_CARDS)



#pragma pack(push,1) 
typedef struct 
{
  unsigned char  key[KEY_COUNT];
  unsigned short bits_length; 
  unsigned short crc16;
}TKeyPadCalib;
#pragma pack(pop)


extern TKeyPadCalib KeyPadCalib[READER_CHANNELS];



/*
#pragma pack(push,1) 
typedef struct 
{
  unsigned char  Enable;   // разрешен ли режим точки прохода (двусторонней), где я буду выпускать людей по карте
  unsigned char  R_Entry;  // номер считывателя для входа 
  unsigned short T_Act;    // максимальная задержка открытия замка (по ней решаем разрешили ли входить карте)
  unsigned char  R_Exit;   // номер считывателя для выхода
  unsigned char  Lock;     // номер реле активации 
  unsigned short T_Lock;   // время активации реле
  unsigned char  B_Exit;   // номер кнопки аварийного выхода
  
  unsigned short crc16;
}TConfigAP; 
#pragma pack(pop)


extern TConfigAP ConfigAP;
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
    
  
  
  void Save_ConfigAP(void);
  void Load_ConfigAP(void);
  
  void Save_Settings(void);
  void Load_Settings(void);
  void Save_SCBK(void);
  void Load_SCBK(void);  
  void Save_Serial(unsigned long sn);
  unsigned long Load_Serial(void);
    
  
  void Save_KeyPad_Calib(unsigned char idx);
  void Load_KeyPad_Calib(unsigned char idx);
  
  
    
#endif