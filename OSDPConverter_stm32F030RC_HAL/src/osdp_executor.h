#ifndef __OSDP_EXECUTOR_H__
#define __OSDP_EXECUTOR_H__


#include "osdp_global.h"

extern unsigned long led_time[READER_CHANNELS]; 
extern unsigned long led_temp_time[READER_CHANNELS];
extern unsigned long led_time_limit[READER_CHANNELS]; 
extern unsigned long led_fase[READER_CHANNELS]; 



extern unsigned long buz_time[READER_CHANNELS]; 
extern unsigned long buz_fase[READER_CHANNELS];
extern unsigned long buz_time_limit[READER_CHANNELS];

extern unsigned long out_temp_time[READER_CHANNELS];

void Process_Executor(void);




#endif