#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"


extern BYTE need_baudrate[2]; 
   
   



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


void Process_OSDP(unsigned char* buf, unsigned short* buflng, unsigned char* nonZeroAdr);
void Init_Process_OSDP(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif