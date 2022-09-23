#ifndef __WIEGAND_H__
#define __WIEGAND_H__

#include "stdlib.h"
#include "osdp_global.h"

#define TIME_WIEGAND_BETWEEN_FRAMES 250

#define TIME_WIEGAND_LAST_BIT 10

#define MAX_WIGAND_ARRAY_SIZE 128

#define MAX_WIGAND_KEYBOARD_ARRAY_SIZE 128


// ----------------------- KEYS ------------------------------------------------

#define LIMIT_KEYBOARD_DETECTING_LO_4 4
#define LIMIT_KEYBOARD_DETECTING_LO_6 6
#define LIMIT_KEYBOARD_DETECTING_LO_8 8


#define KEY_COUNT 12


// binary-coded decimal

#define BCD_KEY_0      0x00
#define BCD_KEY_1      0x01
#define BCD_KEY_2      0x02
#define BCD_KEY_3      0x03
#define BCD_KEY_4      0x04
#define BCD_KEY_5      0x05
#define BCD_KEY_6      0x06
#define BCD_KEY_7      0x07
#define BCD_KEY_8      0x08
#define BCD_KEY_9      0x09
#define BCD_KEY_ESCAPE 0x0A
#define BCD_KEY_ENTER  0x0B
// -----------------------------------------------------------------------------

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




extern unsigned char wiegand_keyboard_digits_count[READER_CHANNELS];

extern unsigned char wiegand_keyboard_sequence_data[READER_CHANNELS][MAX_WIGAND_KEYBOARD_ARRAY_SIZE];



extern unsigned char calib_restore_succesful[READER_CHANNELS];


extern unsigned long time_card_present[READER_CHANNELS];
extern unsigned char Any_Card_Connect[READER_CHANNELS];// приложили карту - проверили, что норм по четности 


void Process_Wiegand(void);

void Process_KEY_Calib(void);

void init_card_vault(unsigned long addr);

unsigned char add_card_to_vault(unsigned char* data, unsigned short length);

unsigned char check_vault();

#endif 
