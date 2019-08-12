#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"


extern BYTE need_baudrate[2]; 
   
   



extern BYTE OSDP_LOCAL_ADDR;  



//extern BYTE* g_OSDPBuf;
//extern WORD  g_OSDPBufCNT;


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



#define COUNT_DI 2

// -----------------------------------------------------------------------------
// “аблица соответстви€
// Sens1 = 0 , Sens2 = 1
//     PA4        PA5   
//     AI4        AI5   
// -----------------------------------------------------------------------------


// так договорились
#define ISTATR_BUF_IND_SENS1 0
#define ISTATR_BUF_IND_SENS2 1


#define ISTATR_BUF_IND_AI4 ISTATR_BUF_IND_SENS1
#define ISTATR_BUF_IND_AI5 ISTATR_BUF_IND_SENS2





typedef struct
{
  BYTE di[COUNT_DI];

}TIstatr;
extern TIstatr Istatr;

extern TIstatr back_Istatr;
extern TIstatr toOSDP_Istatr;

extern unsigned long time_Istatr[COUNT_DI];
#define TIME_INPUTS_POLL_MAX 100UL


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif