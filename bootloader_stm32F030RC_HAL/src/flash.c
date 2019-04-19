#include "flash.h"
#include "stm32f0xx.h"



unsigned char FlashBuf[FLASH_BUF_SIZE_MAX];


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


/*
void Flash_Write(unsigned long addr, unsigned long* data, unsigned short dataLen) 
{
    Flash_Wait_Busy();
    FLASH->CR |= FLASH_CR_PG; // programming
    Flash_Wait_Busy();

    for(unsigned short iii = 0; iii < dataLen; iii++) 
    {
        unsigned long v = *data;
        *(volatile unsigned short*)addr = (unsigned short)v;
        Flash_Wait_Busy();

        if (FLASH->SR & FLASH_SR_EOP)
        {
          FLASH->SR = FLASH_SR_EOP;
        }
      
        addr += 2;
        v >>= 16;

        *(volatile unsigned short*)addr = (unsigned short)v;
        Flash_Wait_Busy();

        if (FLASH->SR & FLASH_SR_EOP)
        {
          FLASH->SR = FLASH_SR_EOP;
        }

        data++; 
        addr += 2;
    }

    FLASH->CR &= ~FLASH_CR_PG;
}
// -----------------------------------------------------------------------------
*/
    
    
    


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
