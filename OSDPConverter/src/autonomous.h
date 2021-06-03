#ifndef __AUTONOMOUS_H__
#define __AUTONOMOUS_H__


#define TARGETS_COUNT 8

#define TARGET_SENS1   0 
#define TARGET_EXIT1   1
#define TARGET_DOOR1   2
#define TARGET_SENS2   3 
#define TARGET_EXIT2   4
#define TARGET_DOOR2   5
#define TARGET_READER1 6
#define TARGET_READER2 7

#define RELAY_NUMBER_ONE 0
#define RELAY_NUMBER_TWO 1

#define READER_TARGET_NUMBER_ADD 26 // ( = 32 - 6) // ридеры начнем с 32 



#define MODE_AUTONOMOUS_OFF 0
#define MODE_AUTONOMOUS_ON  1

extern unsigned char mode_autonomous;

#define MODE_AUTONOMOUS mode_autonomous


//#define AP_MAX_TIME_PROTECT 10


#pragma pack(push,1) 
typedef struct 
{
  unsigned char Enable;
  unsigned char Target;
  unsigned char Relay;
  unsigned char Time; 
}TConfigGroup; 
#pragma pack(pop)

#pragma pack(push,1) 
typedef struct 
{
  TConfigGroup Group[TARGETS_COUNT];   
  
  unsigned short crc16;
}TConfigAP; 
#pragma pack(pop)


extern TConfigAP ConfigAP;



void Process_Autonomous(void);



#endif