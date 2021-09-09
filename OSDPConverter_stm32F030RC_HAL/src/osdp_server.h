#ifndef __OSDP_SERVER_H__
#define __OSDP_SERVER_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

#include "user_types.h"

#include "stdlib.h"
   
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
  //  BYTE Count;
  unsigned long Count;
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



#ifdef LIFT_MOD
	 #define COUNT_DI 		ICP_CON_COUNT*ICP_CON_OUT_COUNT + 6
#else
	 #define COUNT_DI 		6
#endif

// -----------------------------------------------------------------------------
// Таблица соответствия
// Sens1 = 0 , Ext1 = 1, Door1 = 2  , Sens2 = 3 , Ext2 = 4,  Door2 = 5 
//     PC0        PC4       PC2           PC1        PB0        PC5
//     AI10       AI14      AI12          AI11       AI8        AI15
// -----------------------------------------------------------------------------


// так договорились
#define ISTATR_BUF_IND_SENS1 0
#define ISTATR_BUF_IND_EXIT1 1
#define ISTATR_BUF_IND_DOOR1 2
#define ISTATR_BUF_IND_SENS2 3
#define ISTATR_BUF_IND_EXIT2 4
#define ISTATR_BUF_IND_DOOR2 5


#define ISTATR_BUF_IND_AI10 ISTATR_BUF_IND_SENS1
#define ISTATR_BUF_IND_AI14 ISTATR_BUF_IND_EXIT1
#define ISTATR_BUF_IND_AI12 ISTATR_BUF_IND_DOOR1
#define ISTATR_BUF_IND_AI11 ISTATR_BUF_IND_SENS2
#define ISTATR_BUF_IND_AI8  ISTATR_BUF_IND_EXIT2
#define ISTATR_BUF_IND_AI15 ISTATR_BUF_IND_DOOR2


 // --------------- в ед ацп ----------------------------

// обрыв
#define ADC_SENS_BREAK     ((0.0f*4095.0f)/3.3f)
#define VAL_SENS_BREAK 3
// Линия замкнута
#define ADC_SENS_0         ((1.95f*4095.0f)/3.3f)
#define VAL_SENS_0         0
// Линия разомкнута 
#define ADC_SENS_1         ((2.6f*4095.0f)/3.3f)
#define VAL_SENS_1         1
// КЗ
#define ADC_SENS_SHORTCUT  ((3.3f*4095.0f)/3.3f)
#define VAL_SENS_SHORTCUT 2


// КЗ
#define ADC_EXIT_SHORTCUT (unsigned short)((0.0f*4095.0f)/3.3f)
#define VAL_EXIT_SHORTCUT 2
// Линия замкнута
#define ADC_EXIT_1        (unsigned short)((1.66f*4095.0f)/3.3f)
#define VAL_EXIT_1        1
// Линия разомкнута
#define ADC_EXIT_0        (unsigned short)((2.5f*4095.0f)/3.3f)
#define VAL_EXIT_0        0
// обрыв
#define ADC_EXIT_BREAK    (unsigned short)((3.3f*4095.0f)/3.3f)
#define VAL_EXIT_BREAK    3

// КЗ
#define ADC_DOOR_SHORTCUT (unsigned short)((0.0f*4095.0f)/3.3f)
#define VAL_DOOR_SHORTCUT 2
// Линия замкнута
#define ADC_DOOR_1        (unsigned short)((1.66f*4095.0f)/3.3f)
#define VAL_DOOR_1        1
// Линия разомкнута 
#define ADC_DOOR_0        (unsigned short)((2.5f*4095.0f)/3.3f)  
#define VAL_DOOR_0        0
// обрыв
#define ADC_DOOR_BREAK    (unsigned short)((3.3f*4095.0f)/3.3f)
#define VAL_DOOR_BREAK 3





typedef struct
{
  BYTE di[COUNT_DI];

}TIstatr;
extern TIstatr Istatr;
extern TIstatr back_Istatr;
extern TIstatr toOSDP_Istatr;
extern volatile unsigned long load_partition;
extern unsigned long time_Istatr[COUNT_DI];
#define TIME_INPUTS_POLL_MAX 100UL

extern TDateTime DateTime;

extern TBuzzerSettings BuzzerSettings[READER_CHANNELS];

extern TLEDSettings LEDSettings[READER_CHANNELS];

extern TOUTSettings OUTSettings[RELAY_CHANNELS];
   
extern TOUTPERMSettings OUTPERMSettings[RELAY_CHANNELS];


   
   
   
   
   


void Process_OSDP(BYTE* buf, WORD* buflng);
void Init_Process_OSDP(void);
void delayed_update_function(void);
extern BYTE OSDP_LOCAL_ADDR;  

extern unsigned char executor_flag;
  
extern BYTE* g_OSDPBuf3;
extern WORD  g_OSDPBufCNT3;

extern BYTE* g_OSDPBuf4;
extern WORD  g_OSDPBufCNT4;


extern BYTE need_out[RELAY_CHANNELS];
//extern BYTE need_led;
extern BYTE need_led_temp[READER_CHANNELS];
extern BYTE need_buzzer[READER_CHANNELS];
extern BYTE need_datetime;
extern BYTE need_baudrate;//[RS485CHANNELS]; - смена на обоих портах
extern BYTE need_bootloader;
extern BYTE need_serial;

extern BYTE need_AI;


extern BYTE need_first_AI;
extern BYTE need_first_DI;


#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif