// --------------------------------------------------------------
//                          serial.h   
// --------------------------------------------------------------
#ifndef __SERIAL_H__
#define __SERIAL_H__


#define BUFFER_SIZE 1500
#define BUFFER_SIZE_RX BUFFER_SIZE
#define BUFFER_SIZE_TX BUFFER_SIZE


#define RS485_CHANNELS 2

typedef struct 
{
  unsigned char  som;
  unsigned char  addr;
  unsigned short length;
  unsigned char  ctrl;
  unsigned char  cmd;
} TRxHeader;

extern TRxHeader RxHeader;

extern unsigned char Rx3Buf[BUFFER_SIZE_RX];
extern unsigned char Tx3Buf[BUFFER_SIZE_TX];

extern unsigned char Rx4Buf[BUFFER_SIZE_RX];
extern unsigned char Tx4Buf[BUFFER_SIZE_TX];


extern volatile unsigned short Rx3Bufptr;
extern volatile unsigned short Tx3Bufptr;

extern volatile unsigned short Rx4Bufptr;
extern volatile unsigned short Tx4Bufptr;


extern volatile unsigned char gCompletePacket3;   
extern          unsigned long long packet_rx3_last_time_us;
extern volatile unsigned char packet_rx3_started;

extern volatile unsigned char gCompletePacket4;   
extern          unsigned long long packet_rx4_last_time_us;
extern volatile unsigned char packet_rx4_started;


extern volatile unsigned long packet_rx3_last_time;
extern volatile unsigned long packet_rx4_last_time;

extern volatile unsigned long good_packet_rx3_last_time;
extern volatile unsigned long good_packet_rx4_last_time;

extern volatile unsigned long reinit_rx3_last_time;
extern volatile unsigned long reinit_rx4_last_time;

extern volatile unsigned char gCompleteParsePacket4;



extern unsigned short g_pcktcnt; 
extern unsigned char* p_data;


extern unsigned char Address;
#define ADDR Address


void Process_Serial(void);

#endif