// ************************************** ****************** //
//             		ћодуль дл¤ работы с EEPROM-пам¤тью   //
//                  		25L—1024                     //
//                  	      –убеж (—аратов)                //
//                 	      kirillovalex             	     //
// ********************************************************  //
#include "25LC1024.h"
#include "spi.h"
#include "stm32f0xx_hal.h"

#include "bits.h"

#include "system.h"

#define PAGE_SIZE (256L)
#define SECTOR_SIZE (16L*PAGE_SIZE)		// 4096L
#define CHIP_SIZE (8198L*SECTOR_SIZE)		// (8L*1024L*1024L)	



///#define CHIP_BUFFER_SIZE PAGE_SIZE





//#define DELAYFM for(unsigned short i=0;i<0x0FFF;i++);
//#define DELAYFM for(unsigned short i=0;i<0x0F;i++);

//#define DELAY_6ms()   Delay(6)

#define DELAY_25LC()  //{for (unsigned short iii = 0; iii <100; iii++){__NOP();}}





  // OP-codes дл¤ работы с пам¤тью 25LC1024
#define EEPROM_READ  0x03
#define EEPROM_WRITE 0x02
#define EEPROM_WREN  0x06
#define EEPROM_WRDI  0x04
#define EEPROM_RDSR  0x05
#define EEPROM_WRSR  0x01
#define EEPROM_PE    0x42
#define EEPROM_SE    0xD8
#define EEPROM_CE    0xC7
#define EEPROM_RDID  0xAB	// JEDEC
#define EEPROM_DPD   0xB9



#define WIP BIT0



// -----------------------------------------------------------------------------
// Read data from memory array beginning at selected address
// -----------------------------------------------------------------------------
void ReadData(unsigned long adr, unsigned char* buf, unsigned long lng)
{
   // 0. CS on
   CS_ON(); 
   
   DELAY_25LC();
   
   // 1. send EEPROM_READ
   SPI1_Write(EEPROM_READ);
   // 2. send 24-bit adr
   SPI1_Write((adr&0x00FF0000)>>16);
   SPI1_Write((adr&0x0000FF00)>>8);
   SPI1_Write((adr&0x000000FF));
   // 3. собственно сам read - бесконечно по кругу, если надо
   for (unsigned long iii = 0; iii<lng; iii++)
   {
     buf[iii] = SPI1_Read();
   }  
   
   DELAY_25LC();
   
   // 4. CS off
   CS_OFF(); 
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Write data to memory array beginning at selected address
// -----------------------------------------------------------------------------
void WriteData(unsigned long adr, unsigned char* buf, unsigned long lng)
{
  // 0. WREN();
  WREN();

  DELAY_25LC();
  
  // 1. CS on
  CS_ON(); 
  
  DELAY_25LC();
  
  // 2. send EEPROM_WRITE
  SPI1_Write(EEPROM_WRITE);
  // 3. send adr
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  // 4. write array
  for (unsigned long iii = 0; iii<lng; iii++ )
  {
    SPI1_Write(buf[iii]);
  }  

  DELAY_25LC();
  
  // 5. CS off
  CS_OFF();
  
  DELAY_25LC();
  
  // 6. WRDIS();
  WRDIS();
  

}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Set the write enable latch (enable write operations)
// -----------------------------------------------------------------------------
void WREN(void)
{
  // CS
  CS_ON(); 
  
  DELAY_25LC();
  
  // send EEPROM_WREN
  SPI1_Write(EEPROM_WREN);
  
  DELAY_25LC();
  
  // CS
  CS_OFF(); 
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Reset the write enable latch (disable write operations)
// -----------------------------------------------------------------------------
void WRDIS(void)
{ 
  // CS 
  CS_ON(); 

  DELAY_25LC();
  
  // send EEPROM_WRDI
  SPI1_Write(EEPROM_WRDI);
  
  DELAY_25LC();
  
  // CS
  CS_OFF(); 
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Read STATUS register
// -----------------------------------------------------------------------------
unsigned char Read_Status_Register(void)
{
  unsigned char sr = 0;
  
  CS_ON();
  
  DELAY_25LC();
  
  SPI1_Write(EEPROM_RDSR);
  sr = SPI1_Read();
  
  DELAY_25LC();
  
  CS_OFF();
    
  return sr;
  
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// 25LC1024 is busy
// -----------------------------------------------------------------------------
unsigned char Busy(void)
{

  unsigned char res = 0;
  
  if (Read_Status_Register() & WIP) res = 1;
  
  return res;

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Write STATUS register 
// -----------------------------------------------------------------------------
void WriteStatusReg(unsigned char sr)
{
 
  
// send WREN
  WREN();

  DELAY_25LC();
    
  
  
  CS_ON();

  DELAY_25LC();
  
  // send EEPROM_WRSR
  SPI1_Write(EEPROM_WRSR);
  
  // send REGISTER
  SPI1_Write(sr);
  
  DELAY_25LC();
  
  CS_OFF();
  
  return;
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Page Erase Ц erase one page in memory array
// -----------------------------------------------------------------------------
void PageErase(unsigned long adr)
{

  // send WREN
  WREN();

  DELAY_25LC();
  
  // CS on
  CS_ON();
  
  DELAY_25LC();
  
  // send EEPROM_PE
  SPI1_Write(EEPROM_PE);
  // send adr 24-bit
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  
  DELAY_25LC();
  
  // CS off
  CS_OFF();
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Sector Erase Ц erase one sector in memory array
// -----------------------------------------------------------------------------
void SectorErase(unsigned long adr)
{
  // send WREN
  WREN();  

  DELAY_25LC();
  
  // CS on
  CS_ON();
  
  DELAY_25LC();
  
  // send EEPROM_SE
  SPI1_Write(EEPROM_SE);
  // send adr 24-bit
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  // wait 10 ms
  
  DELAY_25LC();
  
  // CS off
  CS_OFF();

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Chip Erase Ц erase all sectors in memory array
// -----------------------------------------------------------------------------
void ChipErase(void)
{

  // send WREN
  WREN();  

  DELAY_25LC();

  // CS on
  CS_ON();
  
  DELAY_25LC();
  
  // send EEPROM_CE
  SPI1_Write(EEPROM_CE);

  DELAY_25LC();
  
  // CS off
  CS_OFF();

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
unsigned char Release_From_Deep_Power_Down_And_Electronic_Signature(void)
{
  unsigned char signid = 0;
  //unsigned long dummyadr = 0;
  
  CS_ON();
  
  DELAY_25LC();
  
  SPI1_Write(EEPROM_RDID);
    
  //SPI1_Write((dummyadr&0x00FF0000)>>16);
  //SPI1_Write((dummyadr&0x0000FF00)>>8);
  //SPI1_Write((dummyadr&0x000000FF));
  
  SPI1_Write(0);
  SPI1_Write(0);
  SPI1_Write(0);
  
  signid = SPI1_Read();
  
  DELAY_25LC();
  
  CS_OFF();
    
  return signid;
  
}
// -----------------------------------------------------------------------------








