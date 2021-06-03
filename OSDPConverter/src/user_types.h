#ifndef __USER_TYPES_H__ 
#define __USER_TYPES_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */



typedef unsigned long  DWORD;
typedef unsigned short WORD;
typedef unsigned char  BYTE;


typedef unsigned int uint16;
typedef unsigned char uint08;


#define LOBYTE(x) ((x&0x00FF))
#define HIBYTE(x) ((x&0xFF00) >> 8)

#define BYTES2WORD(LOx,HIx) ((unsigned short)(LOx) +(((unsigned short)(HIx)<<8)&0xFF00))


#ifdef __cplusplus
}
#endif /* __cplusplus */



#endif