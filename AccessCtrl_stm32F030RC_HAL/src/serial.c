#include "serial.h"
#include <string.h>
#include "osdp_crc16.h"
#include "uart.h"

#include "osdp_server.h"

// -----------------------------------------------------------------------------

unsigned char Address = 0;

// -----------------------------------------------------------------------------
// буфера для приема/отправки пакета
unsigned char RxBuf1[BUFFER_SIZE_RX];
unsigned char RxBuf2[BUFFER_SIZE_RX];
unsigned char RxBuf3[BUFFER_SIZE_RX];
unsigned char RxBuf4[BUFFER_SIZE_RX];

//unsigned char TxBuf[BUFFER_SIZE_TX];
// -----------------------------------------------------------------------------
// указатели на след.байт в пакете
volatile unsigned short RxBufptr1 = 0;
volatile unsigned short RxBufptr2 = 0;
volatile unsigned short RxBufptr3 = 0;
volatile unsigned short RxBufptr4 = 0;

volatile unsigned char TxBufptr = 0;
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
volatile unsigned char gCompletePacket1 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx_last_time1 = 0; // время последнего приема пакета
volatile unsigned char packet_rx_started1 = 0;   // пакет принят 


volatile unsigned char gCompletePacket2 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx_last_time2 = 0; // время последнего приема пакета
volatile unsigned char packet_rx_started2 = 0;   // пакет принят 


volatile unsigned char gCompletePacket3 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx_last_time3 = 0; // время последнего приема пакета
volatile unsigned char packet_rx_started3 = 0;   // пакет принят 


volatile unsigned char gCompletePacket4 = 0;     // пакет готов, можно разбирать - для других - пока не разобрали
         unsigned long long packet_rx_last_time4 = 0; // время последнего приема пакета
volatile unsigned char packet_rx_started4 = 0;   // пакет принят 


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
  if (gCompletePacket1) 
  {
    
    
    /* ------------------ сериальная часть из бутлодера ---------------

     // ----- тут 0xFF - не учитываем, только значимую часть пакета ------------
     buf_ptr_serial = 0;
     g_buf_cnt = RxBufptr;
     
     while ((RxBuf[buf_ptr_serial] == 0xFF) && (g_buf_cnt))
     {
	buf_ptr_serial++;
	g_buf_cnt--;
     }    
     // ------------------------------------------------------------------------   
       
    
     if (   (RxBuf[buf_ptr_serial] == START_OF_MESSAGE)
         && (RxBuf[buf_ptr_serial+1] == ADDR) 
        )
     {
       unsigned short lng;
       unsigned short crc16;
       
       memcpy((void*)&lng,(void*)&RxBuf[buf_ptr_serial+2],2);
       memcpy((void*)&crc16,(void*)&RxBuf[lng-2],2);
       
    
       RxBufptr = 0;
         
       if (crc16 == Calc_CRC16_OSDP(RxBuf,lng-2))
       {  
         memcpy((void*)&RxHeader,(void*)&RxBuf[buf_ptr_serial],sizeof(TRxHeader));
         p_data = &RxBuf[buf_ptr_serial+sizeof(TRxHeader)];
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
     */
    
    
     ///Process_OSDP();
     

     gCompletePacket1=0;

  }//  if (fCompletePacket)


}// void Process_Serial(void)
