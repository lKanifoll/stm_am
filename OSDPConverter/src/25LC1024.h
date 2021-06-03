#ifndef __25LC1024_H__
#define __25LC1024_H__

#ifdef __cplusplus
extern "C" {
#endif
	
	
  
  
// ----------------- 25LC1024 functions ----------------------------------------

void ReadData(unsigned long adr, unsigned char* buf, unsigned long lng); 
void WriteData(unsigned long adr, unsigned char* buf, unsigned long lng);
void WREN(void);
void WRDIS(void);
unsigned char ReadStatusReg(void);
unsigned char Busy(void);
void WriteStatusReg(unsigned char sr);
void PageErase(unsigned long adr);
void SectorErase(unsigned long adr);
void ChipErase(void);
  

unsigned char Release_From_Deep_Power_Down_And_Electronic_Signature(void);
unsigned char Read_Status_Register(void);  
	
	
#ifdef __cplusplus
}
#endif


#endif
