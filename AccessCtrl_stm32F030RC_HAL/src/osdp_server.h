#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"


   
#define TIME_BETWEEN_OSDP_FRAMES 5  
   
   
void Process_OSDP(void);


extern BYTE OSDP_LOCAL_ADDR;  
  
extern BYTE* g_OSDPBuf;
extern WORD  g_OSDPBufCNT;

extern BYTE* g_OSDPBuf2;
extern WORD  g_OSDPBufCNT2;


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif