#include "flash.h"
#include "stm32f0xx.h"

#include "aes.h"
#include "osdp_crc16.h"
#include "uart.h"
#include "autonomous.h"
#include "string.h"



unsigned char FlashBuf[FLASH_BUF_SIZE_MAX];




#pragma pack(push,1) 
typedef struct 
{
  unsigned long baudrate;
  unsigned short crc16;
}TSettings;
#pragma pack(pop)


#pragma pack(push,1) 
typedef struct 
{
  unsigned long num;
  unsigned short crc16;
}TSerialNumberFlash;
#pragma pack(pop)

#pragma pack(push,1) 
typedef struct 
{
	unsigned char data[16];
	unsigned short crc16;
}TosdpSCBK;
#pragma pack(pop)



TosdpSCBK OSDP_key;
TSettings Settings;
TSerialNumberFlash SerialNumberFlash;
TKeyPadCalib KeyPadCalib[READER_CHANNELS];
////////////////////////////////////////////////////////////////////////////////TConfigAP ConfigAP;

// -----------------------------------------------------------------------------
void Save_Settings(void)
{

   Settings.baudrate = New_BaudRate;
   
   Settings.crc16 = Calc_CRC16_OSDP((uint08*)&Settings,sizeof(TSettings)-sizeof(unsigned short));
   
   Flash_Unlock();
   
   Flash_Erase_Page(ADR_SETTINGS);
   
   Flash_Wait_Busy();
   
   Flash_Write(ADR_SETTINGS,(unsigned char*)&Settings,sizeof(TSettings));
   
   Flash_Lock(); 
}

void Load_Settings(void)
{
  unsigned short crc;
  Flash_Read(ADR_SETTINGS,(unsigned char*)&Settings,sizeof(TSettings));
  crc =Calc_CRC16_OSDP((uint08*)&Settings,sizeof(TSettings)-sizeof(unsigned short)); 
  if (crc == Settings.crc16)
  {
     if (!(
       (BAUDRATE9600   == Settings.baudrate) ||
       (BAUDRATE19200  == Settings.baudrate) ||
       (BAUDRATE38400  == Settings.baudrate) ||
       (BAUDRATE57600  == Settings.baudrate) ||
       (BAUDRATE115200 == Settings.baudrate)
      ))
     New_BaudRate = DEFAULT_BAUDRATE; 
     else
     New_BaudRate = Settings.baudrate;

  }  
  else 
  {
     New_BaudRate = DEFAULT_BAUDRATE;
  } 
}

// -----------------------------------------------------------------------------

void Save_SCBK(void)
{

	Settings.baudrate = New_BaudRate;
   
	Settings.crc16 = Calc_CRC16_OSDP((uint08*)&OSDP_key, sizeof(OSDP_key) - sizeof(unsigned short));
   
	Flash_Unlock();
   
	Flash_Erase_Page(ADR_SCBK);
   
	Flash_Wait_Busy();
   
	Flash_Write(ADR_SCBK, (unsigned char*)&OSDP_key, sizeof(OSDP_key));
   
	Flash_Lock(); 
	 
}

void Load_SCBK(void)
{
/*
	unsigned short crc;
	Flash_Read(ADR_SCBK, (unsigned char*)&OSDP_key, sizeof(OSDP_key));
	crc = Calc_CRC16_OSDP((uint08*)&OSDP_key, sizeof(OSDP_key) - sizeof(unsigned short)); 
	if (crc == OSDP_key.crc16)
	{
		memcpy((void*)SCBK, OSDP_key.data, 16);
	}  
	else 
	{
		strncpy((char *)SCBK, "0123456789:;<=>?", 16);
	} 	
	*/
}
// -----------------------------------------------------------------------------
void Save_Serial(unsigned long sn)
{

   SerialNumberFlash.num = sn;
   
   SerialNumberFlash.crc16 = Calc_CRC16_OSDP((uint08*)&SerialNumberFlash,sizeof(TSerialNumberFlash)-sizeof(unsigned short));
   
   Flash_Unlock();
   
   Flash_Erase_Page(ADR_SERIAL);
   
   Flash_Wait_Busy();
   
   Flash_Write(ADR_SERIAL,(unsigned char*)&SerialNumberFlash,sizeof(TSerialNumberFlash));
   
   Flash_Lock(); 
}

unsigned long Load_Serial(void)
{
  unsigned short crc;
  unsigned long res = 0;
    
  Flash_Read(ADR_SERIAL,(unsigned char*)&SerialNumberFlash,sizeof(TSerialNumberFlash));
  crc =Calc_CRC16_OSDP((uint08*)&SerialNumberFlash,sizeof(TSerialNumberFlash)-sizeof(unsigned short)); 
  if (crc == SerialNumberFlash.crc16)
  {
    res = SerialNumberFlash.num; 
  }  
  
  return res;
}

// -----------------------------------------------------------------------------









// -----------------------------------------------------------------------------
void Save_KeyPad_Calib(unsigned char idx)
{
  unsigned long adr;
  
  
  if (idx >= READER_CHANNELS) {return;}
  if (0 == idx) adr = ADR_KEYPAD_CALIB1;
  if (1 == idx) adr = ADR_KEYPAD_CALIB2;  
  // KeyPadCalib - должен уже быть заполнен к этому моменту
  
  KeyPadCalib[idx].crc16 = Calc_CRC16_OSDP((uint08*)&KeyPadCalib[idx],sizeof(TKeyPadCalib)-sizeof(unsigned short));
   
  Flash_Unlock();
   
  Flash_Erase_Page(adr);
   
  Flash_Wait_Busy();
   
  Flash_Write(adr,(unsigned char*)&KeyPadCalib[idx],sizeof(TKeyPadCalib));
   
  Flash_Lock(); 
}

void Load_KeyPad_Calib(unsigned char idx)
{
  unsigned short crc;
  unsigned long adr;  

  
  if (idx >= READER_CHANNELS) {return;}
  if (0 == idx) adr = ADR_KEYPAD_CALIB1;
  if (1 == idx) adr = ADR_KEYPAD_CALIB2;
  
  Flash_Read(adr,(unsigned char*)&KeyPadCalib[idx],sizeof(TKeyPadCalib));
  crc =Calc_CRC16_OSDP((uint08*)&KeyPadCalib[idx],sizeof(TKeyPadCalib)-sizeof(unsigned short)); 
  if (crc == KeyPadCalib[idx].crc16)
  {
       calib_restore_succesful[idx] = 1;
    
  }  
  else calib_restore_succesful[idx] = 0;
  
  
  
}

// -----------------------------------------------------------------------------








// -----------------------------------------------------------------------------
void Save_ConfigAP(void)
{
  // ConfigAP - должен уже быть заполнен к этому моменту
  
  ConfigAP.crc16 = Calc_CRC16_OSDP((uint08*)&ConfigAP,sizeof(TConfigAP)-sizeof(unsigned short));
   
  Flash_Unlock();
   
  Flash_Erase_Page(ADR_CONFIG_AP);
   
  Flash_Wait_Busy();
   
  Flash_Write(ADR_CONFIG_AP,(unsigned char*)&ConfigAP,sizeof(TConfigAP));
   
  Flash_Lock(); 
}

void Load_ConfigAP(void)
{
  unsigned short crc;
  
  Flash_Read(ADR_CONFIG_AP,(unsigned char*)&ConfigAP,sizeof(TConfigAP));
  crc = Calc_CRC16_OSDP((uint08*)&ConfigAP,sizeof(TConfigAP)-sizeof(unsigned short)); 
  if (crc != ConfigAP.crc16)
  {
    
    for (unsigned char iii = 0; iii < TARGETS_COUNT; iii++)
    {
      ConfigAP.Group[iii].Enable = 0;
      ConfigAP.Group[iii].Target = 0;
      ConfigAP.Group[iii].Relay  = 0;
      ConfigAP.Group[iii].Time   = 0;
    }  
  }  
}

// -----------------------------------------------------------------------------













// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
void Flash_Wait_Busy(void) 
{
    while (FLASH->SR & FLASH_SR_BSY) {}
}
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
void Flash_Unlock(void) 
{
    Flash_Wait_Busy();

    if (FLASH ->CR & FLASH_CR_LOCK)  
    {
      FLASH->KEYR = FLASH_KEY1;
      FLASH->KEYR = FLASH_KEY2;
    }

    if (FLASH ->CR & FLASH_CR_OPTWRE)
    {
      FLASH ->OPTKEYR = FLASH_OPTKEY1;
      FLASH ->OPTKEYR = FLASH_OPTKEY2;
    }  
      
      
    Flash_Wait_Busy();
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
void Flash_Lock(void) 
{
    Flash_Wait_Busy();
    FLASH->CR |= FLASH_CR_LOCK;
    Flash_Wait_Busy();
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
// addr may be any one for the page to erase
void Flash_Erase_Page(unsigned long addr) 
{
    Flash_Wait_Busy();

    FLASH->CR |= FLASH_CR_PER; // one page
    FLASH->AR = addr;
    FLASH->CR |= FLASH_CR_STRT; // start

    __NOP();
    __NOP();

    Flash_Wait_Busy();

    if (FLASH->SR & FLASH_SR_EOP)
    {
      FLASH->SR = FLASH_SR_EOP;
    }



    FLASH->CR &= ~FLASH_CR_PER;
}
// -----------------------------------------------------------------------------




// -----------------------------------------------------------------------------
void Flash_Mass_Erase(void) 
{
    Flash_Wait_Busy();

    FLASH->CR |= FLASH_CR_MER; // mass erase

    FLASH->CR |= FLASH_CR_STRT; // start

    __NOP();
    __NOP();

    Flash_Wait_Busy();

    if (FLASH->SR & FLASH_SR_EOP)
    {
      FLASH->SR = FLASH_SR_EOP;
    }



    FLASH->CR &= ~FLASH_CR_MER;
}
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
//  количество записываемых байт, должно быть кратно 2
// -----------------------------------------------------------------------------
void Flash_Write(unsigned long addr, unsigned char* data, unsigned short dataLen) 
{
    Flash_Wait_Busy();
    FLASH->CR |= FLASH_CR_PG; // programming
    Flash_Wait_Busy();

    for(unsigned short iii = 0; iii < dataLen; iii +=2) 
    {
        
        *(volatile unsigned short*)(addr + iii) = (((unsigned short)data[iii + 1]) << 8) + data[iii];        
        
        Flash_Wait_Busy();

        
        if (FLASH->SR & FLASH_SR_EOP)
        {
          FLASH->SR = FLASH_SR_EOP;
        }
      

    }

    FLASH->CR &= ~FLASH_CR_PG;
}
// -----------------------------------------------------------------------------

    
    

// -----------------------------------------------------------------------------
//
// -----------------------------------------------------------------------------
void Flash_Read(unsigned long addr, unsigned char* data, unsigned short dataLen) 
{
  
    for(unsigned short iii = 0; iii < dataLen; iii+=2) 
    {
        *((unsigned short*)&data[iii]) = *(volatile unsigned short*)(addr+iii) ;
    }
    
}
// -----------------------------------------------------------------------------
