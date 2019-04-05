#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"


   
#define TIME_BETWEEN_OSDP_FRAMES 2  

#define TIME_BETWEEN_OSDP_FRAMES_RPi_100us 5
#define TIME_BETWEEN_OSDP_FRAMES_RS485_100us 20
   
   
void Process_OSDP(void);


extern BYTE OSDP_LOCAL_ADDR;  



extern BYTE* g_OSDPBuf;
extern WORD  g_OSDPBufCNT;


extern BYTE* g_OSDPBuf1;
extern WORD  g_OSDPBufCNT1;

extern BYTE* g_OSDPBuf2;
extern WORD  g_OSDPBufCNT2;

extern BYTE* g_OSDPBuf3;
extern WORD  g_OSDPBufCNT3;

extern BYTE* g_OSDPBuf4;
extern WORD  g_OSDPBufCNT4;


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif