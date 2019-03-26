#ifndef __WIEGAND_H__
#define __WIEGAND_H__


#include "osdp_global.h"

#define TIME_WIEGAND_BETWEEN_FRAMES 250

#define TIME_WIEGAND_LAST_BIT 10

#define MAX_WIGAND_ARRAY_SIZE 128




// количество бит четности (при упаковке - вычитаем, т.к. их проверили и не взяли)
#define ODD_BITS_COUNT 2


extern unsigned char complete_card[READER_CHANNELS];// измерение закончено

extern unsigned long time_start_card[READER_CHANNELS];// время начала измерения
extern unsigned long time_last_card[READER_CHANNELS];// время последнего бита

extern unsigned char card_array_channel[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE];// массив с битами

extern unsigned char back_card_array_channel[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE];// держим архив запасной


extern unsigned short card_array_length[READER_CHANNELS]; // длина архива реальная

extern unsigned short back_card_array_length[READER_CHANNELS];// запасная длина


extern unsigned char Card[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE/8]; // распознанная карта

extern unsigned char Card_Error[READER_CHANNELS];// ошибка бита четности/нечетности

extern unsigned char Be_Raw[READER_CHANNELS]; // пусть хоть RAW-дата отдаст

extern unsigned char Card_present[READER_CHANNELS];











void Process_Wiegand(void);

#endif 
