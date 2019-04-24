#ifndef __25LC1024_H__
#define __25LC1024_H__

#ifdef __cplusplus
extern "C" {
#endif
	
	
#define FLASHSELECT_25LC1024    FIO3CLR_bit.P3_19=1
#define FLASHDESELECT_25LC1024  FIO3SET_bit.P3_19=1
	
	
#define FLASHSELECT_MX25L256(x)     (((NORFLASH_1)==(x))?(FLASHSELECT_MX25L256_1):(FLASHSELECT_MX25L256_2))
#define FLASHDESELECT_MX25L256(x)   (((NORFLASH_1)==(x))?(FLASHDESELECT_MX25L256_1):(FLASHDESELECT_MX25L256_2))
	
	
	// public  :)
#define NORFLASHSELECT(x) FLASHSELECT_MX25L256(x)
#define NORFLASHDESELECT(x) FLASHDESELECT_MX25L256(x)
	
	
	// подготовить буфер для записи
	// записываем чанками по CHIP_BUFFER_SIZE (256b)
	void ChunkBufferWrite(unsigned long adr,unsigned char* buf, unsigned long lng);
	// сквозное чтение из 2 микросхем как из единого пространства
	void ThroughRead(unsigned long adr,unsigned char* buf, unsigned long lng, unsigned long maxsize);
	// вычисляем требуемые сектора для форматирования и форматируем
	unsigned long CalcFormat(unsigned long adr,unsigned long lng);
	
	//void Chip_Erase(unsigned char FlashNum);
	//void Sector_Erase(unsigned char FlashNum,unsigned long adr);
	//unsigned long GetFullSize(void);
	
	unsigned long GetMX25L256SectorSize(void);
	
	
#ifdef __cplusplus
}
#endif


#endif
