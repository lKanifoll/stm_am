#include "osdp_checksum.h"
 
 
 
// ----------------------------------------------------------------------
uint08 Calc_Checksum_OSDP(uint08 *pData, uint16 nLength) 
{  uint16 cs = 0;
 
  int iii; 
  
  for ( iii = 0; iii < nLength; iii++ ) { 
    cs += pData[iii];
  } 
  
  return (((~cs)+1)&0x00FF); 
} 
// ---------------------------------------------------------------------- 

 
 