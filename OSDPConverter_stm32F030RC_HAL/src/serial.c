#include "serial.h"
#include "bootloader_app.h"
#include <string.h>
#include "osdp_crc16.h"
#include "uart.h"
#include "mmodbus.h"
#include "osdp_server.h"

// -----------------------------------------------------------------------------

unsigned char Address = 1;

// -----------------------------------------------------------------------------
// буфера для приема/отправки пакета
unsigned char Rx3Buf[BUFFER_SIZE_RX];
unsigned char Tx3Buf[BUFFER_SIZE_TX];

unsigned char Rx4Buf[BUFFER_SIZE_RX];
unsigned char Tx4Buf[BUFFER_SIZE_TX];
// -----------------------------------------------------------------------------
// указатели на след.байт в пакете
volatile unsigned short Rx3Bufptr = 0;
volatile unsigned short Tx3Bufptr = 0;

volatile unsigned short Rx4Bufptr = 0;
volatile unsigned short Tx4Bufptr = 0;

// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
volatile unsigned char gCompletePacket3 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx3_last_time_us = 0; // время последнего приема пакета
volatile unsigned char packet_rx3_started = 0;   // пакет принят 


volatile unsigned char gCompletePacket4 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx4_last_time_us = 0; // время последнего приема пакета
volatile unsigned char packet_rx4_started = 0;   // пакет принят 


volatile unsigned long packet_rx3_last_time = 0;
volatile unsigned long packet_rx4_last_time = 0;

volatile unsigned long good_packet_rx3_last_time = 0;
volatile unsigned long good_packet_rx4_last_time = 0;

volatile unsigned long reinit_rx3_last_time = 0;
volatile unsigned long reinit_rx4_last_time = 0;

volatile unsigned char gCompleteParsePacket4		= 1;


unsigned short g_pcktcnt;              // размер 
// -----------------------------------------------------------------------------

unsigned char buf_ptr_serial;
unsigned char g_buf_cnt;

// -----------------------------------------------------------------------------
TRxHeader RxHeader;
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
unsigned char* p_data;
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
// обработка пакета 
void Process_Serial(void)
{
  if (gCompletePacket3) 
  {
     Process_OSDP(g_OSDPBuf3,&g_OSDPBufCNT3);
     gCompletePacket3=0;
  }//  if (fCompletePacket3)

  if (gCompletePacket4) 
  {
	  
#ifdef LIFT_MOD
	 Process_MODBUS(g_OSDPBuf4,&g_OSDPBufCNT4);
#else
	 Process_OSDP(g_OSDPBuf4,&g_OSDPBufCNT4);
#endif

     gCompletePacket4 = false;
	 
  }//  if (fCompletePacket4)
}// void Process_Serial(void)
