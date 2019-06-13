// --------------------------------------------------------------
//                          serial.h   
// --------------------------------------------------------------
#ifndef __SERIAL_H__
#define __SERIAL_H__


#define BUFFER_SIZE 256
#define BUFFER_SIZE_RX BUFFER_SIZE
#define BUFFER_SIZE_TX BUFFER_SIZE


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

extern volatile unsigned char Rx3Bufptr;
//extern volatile unsigned char TxBufptr;
extern volatile unsigned char Rx4Bufptr;


extern volatile unsigned char gCompletePacket;   
extern          unsigned long packet_rx_last_time;
extern volatile unsigned char packet_rx_started;

extern unsigned short g_pcktcnt; 
extern unsigned char* p_data;


extern unsigned char Address;
#define ADDR Address


void Process_Serial(void);

#endif