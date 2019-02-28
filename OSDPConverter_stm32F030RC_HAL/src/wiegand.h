#ifndef __WIEGAND_H__
#define __WIEGAND_H__


#define TIME_WIEGAND_BETWEEN_FRAMES 250
#define MAX_WIGAND_ARRAY_SIZE 128


extern unsigned char complete_card_1;
extern unsigned char complete_card_2;

extern unsigned long time_start_card_1;
extern unsigned long time_start_card_2;

extern unsigned char card_array_channel_1[MAX_WIGAND_ARRAY_SIZE];
extern unsigned char card_array_channel_2[MAX_WIGAND_ARRAY_SIZE];

extern unsigned char back_card_array_channel_1[MAX_WIGAND_ARRAY_SIZE];
extern unsigned char back_card_array_channel_2[MAX_WIGAND_ARRAY_SIZE];


extern unsigned short card_array_length_1;
extern unsigned short card_array_length_2;

void Process_Wiegand(void);

#endif 
