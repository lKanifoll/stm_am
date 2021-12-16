// --------------------------------------------------------------
//                          serial.h   
// --------------------------------------------------------------
#ifndef __SERIAL_H__
#define __SERIAL_H__


#define BUFFER_SIZE 1440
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

extern unsigned char RxBuf1[BUFFER_SIZE_RX];
extern unsigned char RxBuf2[BUFFER_SIZE_RX];
extern unsigned char RxBuf3[BUFFER_SIZE_RX];
extern unsigned char RxBuf4[BUFFER_SIZE_RX];

extern unsigned char TxBuf[BUFFER_SIZE_TX];

extern volatile unsigned short RxBufptr1;
extern volatile unsigned short RxBufptr2;
extern volatile unsigned short RxBufptr3;
extern volatile unsigned short RxBufptr4;

extern volatile unsigned char TxBufptr;



extern volatile unsigned char gCompletePacket1;   
extern          unsigned long long packet_rx_last_time1;
extern volatile unsigned char packet_rx_started1;

extern volatile unsigned char gCompletePacket2;   
extern          unsigned long long packet_rx_last_time2;
extern volatile unsigned char packet_rx_started2;

extern volatile unsigned char gCompletePacket3;   
extern          unsigned long long packet_rx_last_time3;
extern volatile unsigned char packet_rx_started3;

extern volatile unsigned char gCompletePacket4;   
extern          unsigned long long packet_rx_last_time4;
extern volatile unsigned char packet_rx_started4;


extern unsigned short g_pcktcnt; 
extern unsigned char* p_data;


extern unsigned char Address;
#define ADDR Address


void Process_Serial(void);

#endif