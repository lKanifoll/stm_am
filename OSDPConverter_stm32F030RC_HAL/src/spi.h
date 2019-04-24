#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif
  


void Init_SPI_FRAM_keyb(void);
void ReInit_SPI_FRAM(void);
void ReInit_SPI_keyb(void);
void SPI_Write(unsigned char bb);
unsigned char SPI_Read(void);

unsigned char SPI_Read_Empty(void);// пустое чтение

#ifdef __cplusplus
}
#endif


#endif


