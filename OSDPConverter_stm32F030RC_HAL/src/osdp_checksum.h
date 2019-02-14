#ifndef __OSDP_CHECKSUM_H__
#define __OSDP_CHECKSUM_H__



#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */


#include "user_types.h"


  uint08 Calc_Checksum_OSDP(uint08 *pData, uint16 nLength);


#ifdef __cplusplus
}
#endif /* __cplusplus */



#endif