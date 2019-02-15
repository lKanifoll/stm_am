#include "serial.h"
#include "bootloader_app.h"
#include <string.h>
#include "crc16.h"
#include "uart.h"

// -----------------------------------------------------------------------------

unsigned char Address = 1;

// -----------------------------------------------------------------------------
// буфера для приема/отправки пакета
unsigned char RxBuf[BUFFER_SIZE_RX];
unsigned char TxBuf[BUFFER_SIZE_TX];
// -----------------------------------------------------------------------------
// указатели на след.байт в пакете
volatile unsigned char RxBufptr = 0;
volatile unsigned char TxBufptr = 0;
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
volatile unsigned char gCompletePacket = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long packet_rx_last_time = 0; // время последнего приема пакета
volatile unsigned char packet_rx_started = 0;   // пакет принят 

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
void Process_Serial(void)
{
  if (gCompletePacket) 
  {
    
     // ----- тут 0xFF - не учитываем, только значимую часть пакета ------------
     buf_ptr = 0;
     
     while (RxBuf[buf_ptr] == 0xFF)
     {
        if (buf_ptr == 0xFF) break;
	buf_ptr++;
     }    
     // ------------------------------------------------------------------------   
       
    
     if (   (RxBuf[buf_ptr] == START_OF_MESSAGE)
         && (RxBuf[buf_ptr+1] == ADDR) 
        )
     {
       unsigned short lng;
       unsigned short crc16;
       
       memcpy((void*)&lng,(void*)&RxBuf[buf_ptr+2],2);
       memcpy((void*)&crc16,(void*)&RxBuf[lng-2],2);
       
    
       /////////////// RxBufptr = 0; // уже в прерывании
         
       if (crc16 == Calc_CRC16(RxBuf,lng-2))
       {  
         memcpy((void*)&RxHeader,(void*)&RxBuf[buf_ptr],sizeof(TRxHeader));
         p_data = &RxBuf[buf_ptr+sizeof(TRxHeader)];
         g_pcktcnt = RxHeader.length;
       }
       else
       {  
         Nack(RxHeader.addr + 0x80, NACK_REASON_CRC);
         UART_Send(RxBuf,g_pcktcnt);
         while(!UART_Transmission_Complete()) {}  
       }
     } 
     else
     g_pcktcnt = 0;  



     gCompletePacket=0;

  }//  if (fCompletePacket)


}// void Process_Serial(void)
