#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"

   
   
#include "wiegand.h"   
   
#include "uart.h"   
   
   
typedef struct 
{
  WORD Year;
  BYTE Month;
  BYTE Day;
  BYTE Hour;
  BYTE Minute;
  BYTE Second;  
} TDateTime;



typedef struct 
{
  BYTE Reader_Number;	
  BYTE Tone;
  BYTE Time_ON;
  BYTE Time_OFF;
  BYTE Count;
} TBuzzerSettings; 



typedef struct
{
	BYTE Reader_Number;
	BYTE LED_Number;
	BYTE Temp_Control_Code;
	BYTE Temp_Time_ON;
        BYTE Temp_Time_OFF;
        BYTE Temp_Color_ON;
        BYTE Temp_Color_OFF;
        WORD Temp_Timer;
	BYTE Perm_Control_Code;
	BYTE Perm_Time_ON;
	BYTE Perm_Time_OFF;
	BYTE Perm_Color_ON;
	BYTE Perm_Color_OFF;	
} TLEDSettings;



typedef struct
{
	BYTE Output_Number;
	BYTE Control_Code;
	WORD Timer;
} TOUTSettings;
   
typedef struct
{
	BYTE State;
} TOUTPERMSettings;

   
   
extern TDateTime DateTime;

extern TBuzzerSettings BuzzerSettings[READER_CHANNELS];

extern TLEDSettings LEDSettings[READER_CHANNELS];

extern TOUTSettings OUTSettings[READER_CHANNELS];
   
extern TOUTPERMSettings OUTPERMSettings[READER_CHANNELS];


   
   
   
   
   


void Process_OSDP(BYTE* buf, WORD* buflng);
void Init_Process_OSDP(void);

extern BYTE OSDP_LOCAL_ADDR;  
  
extern BYTE* g_OSDPBuf3;
extern WORD  g_OSDPBufCNT3;

extern BYTE* g_OSDPBuf4;
extern WORD  g_OSDPBufCNT4;


extern BYTE need_out[READER_CHANNELS];
//extern BYTE need_led;
extern BYTE need_led_temp[READER_CHANNELS];
extern BYTE need_buzzer[READER_CHANNELS];
extern BYTE need_datetime;
extern BYTE need_baudrate[RS485CHANNELS];
extern BYTE need_bootloader;
extern BYTE need_serial;


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif