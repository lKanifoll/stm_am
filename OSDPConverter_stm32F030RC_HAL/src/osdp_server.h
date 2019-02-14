#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"


   
void Process_OSDP(void);


extern BYTE OSDP_LOCAL_ADDR;  
  
extern BYTE* g_OSDPBuf;
extern WORD  g_OSDPBufCNT;


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif