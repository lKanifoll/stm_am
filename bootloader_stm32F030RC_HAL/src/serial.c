#include "serial.h"
#include "bootloader_app.h"
#include <string.h>
#include "crc16.h"
#include "uart.h"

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

// указатели на след.байт в пакете
volatile unsigned short Rx4Bufptr = 0;
volatile unsigned short Tx4Bufptr = 0;

// -----------------------------------------------------------------------------

unsigned short Rx3BufCnt = 0;
unsigned short Rx4BufCnt = 0;



// -----------------------------------------------------------------------------
volatile unsigned char gCompletePacket3 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long packet_rx3_last_time = 0; // время последнего приема пакета
volatile unsigned char packet_rx3_started = 0;   // пакет принят 

volatile unsigned char gCompletePacket4 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long packet_rx4_last_time = 0; // время последнего приема пакета
volatile unsigned char packet_rx4_started = 0;   // пакет принят 



unsigned short g_pcktcnt;              // размер 
// -----------------------------------------------------------------------------

unsigned char buf_ptr;
unsigned char g_buf_cnt;

// -----------------------------------------------------------------------------
TRxHeader RxHeader;
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
unsigned char* p_data;
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
// обработка пакета 
void Process_Serial(unsigned char* buf, unsigned short* buflng)
{
  //////if (gCompletePacket) //проверяем Комплитпакет при вызове с укзателем на буфер
  {
    
     // ----- тут 0xFF - не учитываем, только значимую часть пакета ------------
     buf_ptr = 0;
     
     while (buf[buf_ptr] == 0xFF)
     {
        if (buf_ptr == 0xFF) break;
	buf_ptr++;
     }    
     // ------------------------------------------------------------------------   
       
    
     if ((buf[buf_ptr] == START_OF_MESSAGE) && (buf[buf_ptr+1] == ADDR))
     {
       unsigned short lng;
       unsigned short crc16;
       
       memcpy((void*)&lng,(void*)&buf[buf_ptr+2],2);
       memcpy((void*)&crc16,(void*)&buf[lng-2+buf_ptr],2);
       
       /////////////// RxBufptr = 0; // уже в прерывании
         
       memcpy((void*)&RxHeader,(void*)&buf[buf_ptr],sizeof(TRxHeader));
       
       if (crc16 == Calc_CRC16(&buf[buf_ptr],lng-2))
       {  
         //memcpy((void*)&RxHeader,(void*)&Rx3Buf[buf_ptr],sizeof(TRxHeader));
         p_data = &buf[buf_ptr+sizeof(TRxHeader)];
         *buflng = RxHeader.length;
       }
       else
       {  
         if (buf == Rx3Buf){Nack(Tx3Buf, (unsigned short*)&Tx3Bufptr, ADDR, NACK_REASON_CRC); UART3_Send(Tx3Buf,Tx3Bufptr);}           
         if (buf == Rx4Buf){Nack(Tx4Buf, (unsigned short*)&Tx4Bufptr, ADDR, NACK_REASON_CRC); UART4_Send(Tx4Buf,Tx4Bufptr);}       
       }
       
       if ((RxHeader.ctrl & 0x08) == 0x08)
       {
         if (buf == Rx3Buf){Nack(Tx3Buf, (unsigned short*)&Tx3Bufptr, ADDR, NACK_REASON_UNKNOWN_CMD); UART3_Send(Tx3Buf,Tx3Bufptr);}           
         if (buf == Rx4Buf){Nack(Tx4Buf, (unsigned short*)&Tx4Bufptr, ADDR, NACK_REASON_UNKNOWN_CMD); UART4_Send(Tx4Buf,Tx4Bufptr);}    
         RxHeader.cmd = 0;
       }
     } 
     else
     *buflng = 0;  

  }//  if (fCompletePacket)


}// void Process_Serial(void)
