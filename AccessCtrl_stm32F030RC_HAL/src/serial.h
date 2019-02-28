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

extern unsigned char RxBuf[BUFFER_SIZE_RX];
extern unsigned char RxBuf2[BUFFER_SIZE_RX];

extern unsigned char TxBuf[BUFFER_SIZE_TX];

extern volatile unsigned char RxBufptr;
extern volatile unsigned char RxBufptr2;

extern volatile unsigned char TxBufptr;



extern volatile unsigned char gCompletePacket;   
extern          unsigned long packet_rx_last_time;
extern volatile unsigned char packet_rx_started;

extern volatile unsigned char gCompletePacket2;   
extern          unsigned long packet_rx_last_time2;
extern volatile unsigned char packet_rx_started2;



extern unsigned short g_pcktcnt; 
extern unsigned char* p_data;


extern unsigned char Address;
#define ADDR Address


void Process_Serial(void);

#endif