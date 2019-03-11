// -----------------------------------------------------------------------------
//                          OSDP Server
// -----------------------------------------------------------------------------
#include "osdp_server.h"
#include "osdp_crc16.h"
#include "osdp_checksum.h"
#include "osdp_global.h"
#include "variables.h"

#include "serial.h"
#include "uart.h"


#define UARTx_Send(g_OSDPBuf,g_OSDPBufCNT) UART2_Send(g_OSDPBuf,g_OSDPBufCNT);


// stat
DWORD server_osdp_tx = 0;
DWORD server_osdp_rx = 0;
DWORD server_osdp_err  = 0;


		
// predefinitions		
BYTE server_OSDP_CheckPacket(void);
void ProcessPDU(void);
void ADD_CRC16(BYTE* buf, WORD lng);

void server_osdp_ACK(BYTE* buf, WORD* lng);
void server_osdp_NAK(BYTE reason, BYTE* buf, WORD* lng);
void server_osdp_RAW(BYTE* buf, WORD* lng);
void server_osdp_PDID(BYTE* buf, WORD* lng);
void server_osdp_PDCAP(BYTE* buf, WORD* lng);
void server_osdp_LSTATR(BYTE* buf, WORD* lng);
void server_osdp_ISTATR(BYTE* buf, WORD* lng);
void server_osdp_OSTATR(BYTE* buf, WORD* lng);
void server_osdp_RSTATR(BYTE* buf, WORD* lng);
void server_osdp_COM(BYTE* buf, WORD* lng);

void osdp_Executor(BYTE* buf, WORD lng);


       
	   
	   
BYTE Polling_Reason = 0;

	   



BYTE OSDP_LOCAL_ADDR=1;
BYTE SERVER_SQN=0;

#define OSDP_BUF_SIZE 256

//BYTE   g_OSDPBuf[OSDP_BUF_SIZE];

BYTE*   g_OSDPBuf;
WORD  g_OSDPBufCNT;

BYTE*   g_OSDPBuf1;
BYTE*   g_OSDPBuf2;
BYTE*   g_OSDPBuf3;
BYTE*   g_OSDPBuf4;

WORD  g_OSDPBufCNT1;
WORD  g_OSDPBufCNT2;
WORD  g_OSDPBufCNT3;
WORD  g_OSDPBufCNT4;

BYTE buf_ptr = 0;
//------------------------------------------------------------------------------




// ------------------ FOR EXECUTOR -------------------------------
BYTE need_out = 0;
BYTE need_led = 0;
BYTE need_buzzer = 0;
BYTE need_datetime = 0;
BYTE need_baudrate = 0;
BYTE need_bootloader = 0;
// -----------------------

DWORD New_BaudRate = 0;


typedef struct 
{
  WORD Year;
  BYTE Month;
  BYTE Day;
  BYTE Hour;
  BYTE Minute;
  BYTE Second;  
} TDateTime;
TDateTime DateTime;


typedef struct 
{
  BYTE Reader_Number;	
  BYTE Tone;
  BYTE Time_ON;
  BYTE Time_OFF;
  BYTE Count;
} TBuzzerSettings; 
TBuzzerSettings BuzzerSettings;

typedef struct
{
	BYTE Reader_Number;
	BYTE LED_Number;
	BYTE Temp_Mode;
	BYTE Temp_Time_ON;
        BYTE Temp_Time_OFF;
        BYTE Temp_Color_ON;
        BYTE Temp_Color_OFF;
        WORD Temp_Timer;
	BYTE Perm_Mode;
	BYTE Perm_Time_ON;
	BYTE Perm_Time_OFF;
	BYTE Perm_Color_ON;
	BYTE Perm_Color_OFF;	
} TLEDSettings;
TLEDSettings LEDSettings;

typedef struct
{
	BYTE som;
	BYTE addr;
	WORD lng;
	BYTE ctrl;
	BYTE cmd;
} THeaderRX;
THeaderRX HeaderRX;


//------------------------------------------------------------------------------
void Process_OSDP(void)
{
  WORD crc16;

  
  
//  if ( /*(Wait_MB_packet(0))*/ (RX_Data.rx_last_time < xTaskGetTickCount()) &&  (RX_Data.rx_counter > 7) )             // считаем пакет пойманным
//  if (Mb_SRV_RX(250))
  {
      
      ////USART_ITConfig(USART1, USART_IT_RXNE, DISABLE);             // запрещаем прерывание
     
      //memcpy((void *)g_OSDPBuf, (void *)RX_Data.rx_buffer, RX_Data.rx_counter);
      //g_OSDPCnt = RX_Data.rx_counter;
      
      //RX_Data.rx_counter = 0;

      //RX_Data.rx_last_time = 0;
      
	  //memset((void*)&RX_Data, 0, sizeof(rx_data_drv_t));
      
      ////USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);              // разрешаем прерывание
      
	  
	  // по стандарту 
	  //The transmitting device shall drive the line to a marking state for a minimum of 1 character time 
      // before starting to send the first character of a message. (This can be achieved by sending a character 
      // with all bits set to '1'.)
    buf_ptr = 0;
    while ((g_OSDPBuf[buf_ptr] == 0xFF))
    {
      if (buf_ptr == 0xFF) break;
      buf_ptr++;
    }  
	  
      if (server_OSDP_CheckPacket())                                          // Если CRC16 совпало - обрабатываем
      {
          if ((HeaderRX.addr != OSDP_LOCAL_ADDR) || (HeaderRX.addr == OSDP_BROADCAST_ADDR))
             g_OSDPBufCNT = 0;                                     // ничего не отвечаем
          else
          {
            server_osdp_rx++;                                         // получили пакет
            
	    g_OSDPBufCNT = HeaderRX.lng;
			
			// Header уже заполнен
            ProcessPDU();     // обработка запроса и формирование ответа //  Process an incoming request, report or notification PDU
          }
            
      }
      else                                                        // не прошло проверку
      {
          server_osdp_err++;                                          // статистика
          g_OSDPBufCNT = 0;
		  // ответим osdp_NAK а возможно и не нак, а просто не ответим
		  
		  //mbexc_ILLEGAL_FUNCTION;
      }
      
      
      if (g_OSDPBufCNT)     
      {
        server_osdp_tx++;                                             // статистика    
        
        crc16 = Calc_CRC16_OSDP(g_OSDPBuf, g_OSDPBufCNT-2);
	    g_OSDPBuf[g_OSDPBufCNT-2] = LOBYTE(crc16);
	    g_OSDPBuf[g_OSDPBufCNT-1] = HIBYTE(crc16);
        
        // *********************************************************************
        // ЖЕЛЕЗЯЧНАЯ ЧАСТЬ - не протокольная    
        //Send_TX_packet(g_OSDPBuf, g_OSDPBufCNT); // ответить клиенту
        RxBufptr1 = 0;    
        UARTx_Send(g_OSDPBuf1,g_OSDPBufCNT1);
            
        // *********************************************************************    
      }
  }// если пришло
  
//  if (TX_Data.tx_counter == 0) //если передать нечего то ногу на передачу опускаем
//  {
//    vTaskDelay(10);
//    GPIO_ResetBits(GPIOA, GPIO_Pin_12);         // опускаем ногу на передачу
//  }
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
BYTE server_OSDP_CheckPacket(void)
{
	WORD crc;
	if (g_OSDPBufCNT< 7) {server_osdp_err++;return 0;}	//STAT недостаточная длина для нормального пакета
	if (g_OSDPBuf[buf_ptr] != SOM) {server_osdp_err++;return 0;} // не OSDP-посылка
	
	crc = Calc_CRC16_OSDP(&g_OSDPBuf[buf_ptr], (WORD)(g_OSDPBufCNT-2-buf_ptr));
	
	if ((LOBYTE(crc)!=g_OSDPBuf[g_OSDPBufCNT-2]) || (HIBYTE(crc)!=g_OSDPBuf[g_OSDPBufCNT-1]))
	{
            server_osdp_err++;
            return 0; //плохая CRC
	}
	
	HeaderRX.som  = g_OSDPBuf[buf_ptr];
	HeaderRX.addr = g_OSDPBuf[buf_ptr + 1];
	HeaderRX.lng  = g_OSDPBuf[buf_ptr + 2] + (g_OSDPBuf[buf_ptr + 3] << 8);
	HeaderRX.ctrl = g_OSDPBuf[buf_ptr + 4];
	HeaderRX.cmd  = g_OSDPBuf[buf_ptr + 5];
	
	
	g_OSDPBufCNT -= (2+buf_ptr); //CRC для обработки не нужна
	return 1;
}
//------------------------------------------------------------------------------



//- Обработка запроса и формирование ответа  -----------------------------------
void ProcessPDU(void)
{
  switch(HeaderRX.cmd)
  {
    case osdp_POLL:  
	        switch (Polling_Reason)// причину выставляют устройства приема
			{
			  case osdp_RAW: server_osdp_RAW(g_OSDPBuf, &g_OSDPBufCNT);Polling_Reason = 0;break;
			  default:server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);break;
	        }
			
        break;
    case osdp_ID:     server_osdp_PDID(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_CAP:    server_osdp_PDCAP(g_OSDPBuf, &g_OSDPBufCNT);
        break;
//    case osdp_DIAG: server_osdp_(g_OSDPBuf, &g_OSDPBufCNT);
//        break;
    case osdp_LSTAT:  server_osdp_LSTATR(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_ISTAT:  server_osdp_ISTATR(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_OSTAT:  server_osdp_OSTATR(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_RSTAT:  server_osdp_RSTATR(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_OUT:    osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT); server_osdp_OSTATR(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_LED:    osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT); server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_BUZ:    osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT); server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_TDSET:  osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT); server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_COMSET: osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT); server_osdp_COM(g_OSDPBuf, &g_OSDPBufCNT);
        break;
    case osdp_BOOTLOADER:osdp_Executor(&g_OSDPBuf[buf_ptr],g_OSDPBufCNT);server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);
	    break;
  default: server_osdp_NAK(NAK_REASON_CMD_UNSUPPORTED,g_OSDPBuf, &g_OSDPBufCNT);
		break;
  }
  
  ADD_CRC16(g_OSDPBuf, g_OSDPBufCNT);
}
//------------------------------------------------------------------------------



// ---------------------------- ADDCRC -------------
void ADD_CRC16(BYTE* buf, WORD lng)
{
  WORD crc16; 
	
  crc16 = Calc_CRC16_OSDP(buf, lng - 2);
	
  buf[lng - 2] = LOBYTE(crc16);
  buf[lng - 1] = HIBYTE(crc16);
	
}
// -------------------------------------------------



// ----------------------------------
//              ACK
// ----------------------------------
void server_osdp_ACK(BYTE* buf, WORD* lng)
{
    
	*lng = 0x08;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_ACK;
	
}
// ----------------------------------


// ----------------------------------
//              NAK
// ----------------------------------
void server_osdp_NAK(BYTE reason, BYTE* buf, WORD* lng)
{
    
	*lng = 0x09;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_NAK;
	buf[6] = reason;
	
}
// ----------------------------------

// ----------------------------------
//              RAW
// ----------------------------------
void server_osdp_RAW(BYTE* buf, WORD* lng)
{

	*lng = 0x08 + *lng;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_RAW;
	
}
// ----------------------------------

// ----------------------------------
//              PDID
// ----------------------------------
void server_osdp_PDID(BYTE* buf, WORD* lng)
{

	*lng = 0x14;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_PDID;
	buf[6] = VENDOR & 0x000000FF;
	buf[7] = (VENDOR & 0x0000FF00) >> 8;
	buf[8] = (VENDOR & 0x00FF0000) >> 16;
	buf[9] = LOBYTE(MODEL_NUMBER);
	buf[10] = HIBYTE(MODEL_NUMBER);
	buf[11] = (SERIAL_NUMBER & 0x000000FF);
	buf[12] = (SERIAL_NUMBER & 0x0000FF00) >> 8;
	buf[13] = (SERIAL_NUMBER & 0x00FF0000) >> 16;
	buf[14] = (SERIAL_NUMBER & 0xFF000000) >> 24;
	buf[15] = PROGRAM_VERSION_MAJOR;
	buf[16] = PROGRAM_VERSION_MINOR;
	buf[17] = PROGRAM_VERSION_BUILD;
	
}
// ----------------------------------

// ----------------------------------
//              PDCAP
// ----------------------------------
void server_osdp_PDCAP(BYTE* buf, WORD* lng)
{

/*
	*lng = 0x;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_PDCAP;
*/
  server_osdp_ACK(buf,lng);	
	
}
// ----------------------------------


// ----------------------------------
//              LSTATR
// ----------------------------------
void server_osdp_LSTATR(BYTE* buf, WORD* lng)
{
/*
	*lng = 0x;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_;
*/
  server_osdp_ACK(buf,lng);	

	
}
// ----------------------------------

// ----------------------------------
//              ISTATR
// ----------------------------------
void server_osdp_ISTATR(BYTE* buf, WORD* lng)
{
/*
	*lng = 0x;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_;
*/

  server_osdp_ACK(buf,lng);	
	
}
// ----------------------------------

// ----------------------------------
//              OSTATR
// ----------------------------------
void server_osdp_OSTATR(BYTE* buf, WORD* lng)
{
/*
	*lng = 0x;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_;
	
*/	
  server_osdp_ACK(buf,lng);	

}
// ----------------------------------


// ----------------------------------
//              RSTATR
// ----------------------------------
void server_osdp_RSTATR(BYTE* buf, WORD* lng)
{
/*
	*lng = 0x;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_;
*/

  server_osdp_ACK(buf,lng);	
	
}
// ----------------------------------

// ----------------------------------
//              COM
// ----------------------------------
void server_osdp_COM(BYTE* buf, WORD* lng)
{

	*lng = 0x08 + 0x05;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_COM;
    buf[6] = OSDP_LOCAL_ADDR; // к этому моменту уже поменяли адрес	
	buf[7] =  (New_BaudRate & 0x000000FF); 
	buf[8] =  (New_BaudRate & 0x0000FF00) >> 8;
	buf[9] =  (New_BaudRate & 0x00FF0000) >> 16;
	buf[10] = (New_BaudRate & 0xFF000000) >> 24; 
	
	
}
// ----------------------------------






// ----------------------------------
//         Исполнение команд
// ----------------------------------
void osdp_Executor(BYTE* buf, WORD lng)
{
  switch (HeaderRX.cmd)
  {
	case osdp_OUT:   need_out = 1;
                     break;
	case osdp_LED:   need_led = 1;
	
					 LEDSettings.Reader_Number = buf[buf_ptr+6];	
					 LEDSettings.LED_Number = buf[buf_ptr+7];
					 
					 LEDSettings.Temp_Mode = buf[buf_ptr+8];
					 LEDSettings.Temp_Time_ON = buf[buf_ptr+9];
					 LEDSettings.Temp_Time_OFF = buf[buf_ptr+10];
					 LEDSettings.Temp_Color_ON = buf[buf_ptr+11];
					 LEDSettings.Temp_Color_OFF = buf[buf_ptr+12];
					 LEDSettings.Temp_Timer = (WORD)buf[buf_ptr+13] +((WORD)buf[buf_ptr+14] << 8);
                     
					 LEDSettings.Perm_Mode = buf[buf_ptr+15];
					 LEDSettings.Perm_Color_ON = buf[buf_ptr+16];
					 LEDSettings.Perm_Color_OFF = buf[buf_ptr+17];
					 LEDSettings.Perm_Time_ON = buf[buf_ptr+18];
					 LEDSettings.Perm_Color_OFF = buf[buf_ptr+19];
					 
					 break;
	case osdp_BUZ:   need_buzzer = 1;
	
					 BuzzerSettings.Reader_Number 	= buf[buf_ptr+6];	
					 BuzzerSettings.Tone 			= buf[buf_ptr+7];
					 BuzzerSettings.Time_ON 		= buf[buf_ptr+8];
					 BuzzerSettings.Time_OFF 		= buf[buf_ptr+9];
					 BuzzerSettings.Count 			= buf[buf_ptr+10];
                     break;
	case osdp_TDSET: need_datetime = 1;
					 DateTime.Year 	 = (WORD)buf[buf_ptr+6] + ((WORD)buf[buf_ptr+7] << 8);
					 DateTime.Month  = buf[buf_ptr+9];
					 DateTime.Day 	 = buf[buf_ptr+10];
					 DateTime.Hour 	 = buf[buf_ptr+11];
					 DateTime.Minute = buf[buf_ptr+12];
					 DateTime.Second = buf[buf_ptr+13];
					 break;
	case osdp_COMSET:
                     need_baudrate = 1;	
	                 OSDP_LOCAL_ADDR = buf[buf_ptr+6]; 
					 New_BaudRate = (DWORD)buf[buf_ptr+7] + ((DWORD)buf[buf_ptr+8] << 8) + ((DWORD)buf[buf_ptr+9] << 16) + ((DWORD)buf[buf_ptr+10] << 24);
					 break;

        case osdp_BOOTLOADER:
	                 need_bootloader = 1; 
	                 break;
					 
  }  
	
}
// ----------------------------------


