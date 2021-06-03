#ifndef __OSDP_CRC16_H__
#define __OSDP_CRC16_H__



#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */


#include "user_types.h"   
   
  

  uint16 Calc_CRC16_OSDP(uint08 *pData, uint16 nLength); 

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif