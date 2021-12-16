// -----------------------------------------------------------------------------
//                          OSDP Server
// -----------------------------------------------------------------------------
#include "osdp_server.h"
#include "osdp_crc16.h"
#include "osdp_checksum.h"
#include "osdp_global.h"
#include "variables.h"

#include "system.h"
#include "serial.h"
#include "uart.h"


#define UARTx_Send(g_OSDPBuf,g_OSDPBufCNT) UART2_Send(g_OSDPBuf,g_OSDPBufCNT);



#define SYMBOL_0xFF 0xFF

unsigned char presymbol = SYMBOL_0xFF;

// stat
////DWORD server_osdp_tx = 0;
////DWORD server_osdp_rx = 0;
////DWORD server_osdp_err  = 0;


		
// predefinitions		
BYTE server_OSDP_CheckPacket(unsigned char* buf, unsigned short* buflng);
void ProcessPDU(unsigned char* buf, unsigned short* buflng);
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


       
	   
	   
	   

#define ZERO_OSDP_ADR 0
#define NONZERO_OSDP_ADR 0x7E



BYTE OSDP_LOCAL_ADDR=NONZERO_OSDP_ADR;
BYTE SERVER_SQN=0;

#define OSDP_BUF_SIZE 256

//BYTE   g_OSDPBuf[OSDP_BUF_SIZE];

//BYTE*   g_OSDPBuf;
//WORD  g_OSDPBufCNT;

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


TIstatr Istatr;
TIstatr back_Istatr;
TIstatr toOSDP_Istatr;

unsigned long time_Istatr[COUNT_DI] = {0,0};


TPolling_Reason Polling_Reason;   

// ------------------ FOR EXECUTOR -------------------------------
BYTE need_baudrate[2] = {0,0};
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


void Init_Process_OSDP(void)
{
  Polling_Reason.ai = 0;
  Polling_Reason.power = 0;
  
  
  Polling_Reason.power_state = POWER_STATE_NORMAL;
  
  Polling_Reason.power_off_was_send = 0;
  Polling_Reason.power_on_was_send = 1;  // чтобы вначале не посылал в POLL 
  
}



unsigned char detect_buf =0;
// -----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
void Process_OSDP(BYTE* buf, WORD* buflng, BYTE* nonZeroAdr)
{
  WORD crc16;
  unsigned short limitlng;

           
    *nonZeroAdr = 0;  
	  
    
    
        if (buf == RxBuf1){detect_buf = 0;}           
        if (buf == RxBuf4){detect_buf = 1;}  
    
	  // по стандарту 
	  //The transmitting device shall drive the line to a marking state for a minimum of 1 character time 
      // before starting to send the first character of a message. (This can be achieved by sending a character 
      // with all bits set to '1'.)
    limitlng = *buflng;
    buf_ptr = 0;
    while ((buf[buf_ptr] == SYMBOL_0xFF)&&(limitlng))
    {
      if (buf_ptr == SYMBOL_0xFF) break;
      buf_ptr++;
      limitlng--;
    }  
	  
      if (server_OSDP_CheckPacket(buf, buflng))                                          // Если CRC16 совпало - обрабатываем
      {
          if ((HeaderRX.addr != OSDP_LOCAL_ADDR) || (HeaderRX.addr == OSDP_BROADCAST_ADDR))
             *nonZeroAdr = 1;                                     // ничего не отвечаем
          else
          {
            ////server_osdp_rx++;                                         // получили пакет
            
	    *buflng = HeaderRX.lng;
			
			// Header уже заполнен
            ProcessPDU(buf,buflng);     // обработка запроса и формирование ответа //  Process an incoming request, report or notification PDU
          }
            
      }
      else                                                        // не прошло проверку
      {
          ////server_osdp_err++;                                          // статистика
          
        
         /* // 0.19.1
          // -------------------------- Implementing different protocols -----------
         // 1FEB2020 - если плохой пакет - то ретранслируем
         // *buflng = 0;
         *nonZeroAdr = 1;
         // -----------------------------------------------------------------------
         */ 
        
        // 0.20.1
        *buflng = 0;
        
		  // ответим osdp_NAK а возможно и не нак, а просто не ответим
		  
		  //mbexc_ILLEGAL_FUNCTION;
      }
      
      
      if (!(*nonZeroAdr))     
      if(*buflng)  
      {
        
        
        ////server_osdp_tx++;                                             // статистика    
        
        crc16 = Calc_CRC16_OSDP(buf, *buflng-2);
	    buf[*buflng-2] = LOBYTE(crc16);
	    buf[*buflng-1] = HIBYTE(crc16);
        
        // *********************************************************************
        // ЖЕЛЕЗЯЧНАЯ ЧАСТЬ - не протокольная    
        //Send_TX_packet(g_OSDPBuf, g_OSDPBufCNT); // ответить клиенту
            if (buf == RxBuf1){RxBufptr1 = 0;UART1_Send(&presymbol,1);UART1_Send(buf,*buflng);}           
        if (buf == RxBuf4){RxBufptr4 = 0;UART4_Send(&presymbol,1);UART4_Send(buf,*buflng);}           
                
        
            
        // *********************************************************************    
      }
  
  
//  if (TX_Data.tx_counter == 0) //если передать нечего то ногу на передачу опускаем
//  {
//    vTaskDelay(10);
//    GPIO_ResetBits(GPIOA, GPIO_Pin_12);         // опускаем ногу на передачу
//  }
}
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
BYTE server_OSDP_CheckPacket(BYTE* buf, WORD* buflng)
{
	WORD crc;
	if (*buflng< 7) 
        {
          ////server_osdp_err++;
          return 0;	//STAT недостаточная длина для нормального пакета
	}
        
        
        if (buf[buf_ptr] != SOM) 
        {
          ////server_osdp_err++;
          return 0; // не OSDP-посылка
	}
	
    HeaderRX.som  = buf[buf_ptr];
	HeaderRX.addr = buf[buf_ptr + 1]; 
	
	if ((HeaderRX.addr == OSDP_LOCAL_ADDR) || (HeaderRX.addr != OSDP_BROADCAST_ADDR))
	{         
		crc = Calc_CRC16_OSDP(&buf[buf_ptr], (WORD)(*buflng-2-buf_ptr));
		if ((LOBYTE(crc)!=buf[*buflng-2]) || (HIBYTE(crc)!=buf[*buflng-1]))
		{
				////server_osdp_err++;
				return 0; //плохая CRC
		}
	}

	

	HeaderRX.lng  = buf[buf_ptr + 2] + (buf[buf_ptr + 3] << 8);
	HeaderRX.ctrl = buf[buf_ptr + 4];
	HeaderRX.cmd  = buf[buf_ptr + 5];
	
	// оставим CRC 
	///////////////////*buflng -= (2+buf_ptr); //CRC для обработки не нужна
	return 1;
}
//------------------------------------------------------------------------------



//- Обработка запроса и формирование ответа  -----------------------------------
void ProcessPDU(BYTE* buf, WORD* buflng)
{
  switch(HeaderRX.cmd)
  {
    case osdp_POLL:  

              if (buf == RxBuf1)// Функциональными ответами  - делаем Reply только по первому порту 27.07.2020
              {  
                if (Polling_Reason.power) {server_osdp_LSTATR(buf, buflng);Polling_Reason.power=0;break;}
      
                if (Polling_Reason.ai) {server_osdp_ISTATR(buf, buflng);Polling_Reason.ai=0;break;}
              }
      
              server_osdp_ACK(buf, buflng);
              
              
              break;
      
      
			

    case osdp_ID:     server_osdp_PDID(buf, buflng);
        break;
    case osdp_CAP:    server_osdp_PDCAP(buf, buflng);
        break;
//    case osdp_DIAG: server_osdp_(buf, &g_OSDPBufCNT);
//        break;
    case osdp_LSTAT:  server_osdp_LSTATR(buf, buflng);
        break;
    case osdp_ISTAT:  server_osdp_ISTATR(buf, buflng);
        break;
    case osdp_OSTAT:  server_osdp_OSTATR(buf, buflng);
        break;
    case osdp_RSTAT:  server_osdp_RSTATR(buf, buflng);
        break;
    case osdp_OUT:    osdp_Executor(&buf[buf_ptr],*buflng); server_osdp_OSTATR(buf, buflng);
        break;
    case osdp_LED:    osdp_Executor(&buf[buf_ptr],*buflng); server_osdp_ACK(buf, buflng);
        break;
    case osdp_BUZ:    osdp_Executor(&buf[buf_ptr],*buflng); server_osdp_ACK(buf, buflng);
        break;
    case osdp_TDSET:  osdp_Executor(&buf[buf_ptr],*buflng); server_osdp_ACK(buf, buflng);
        break;
    case osdp_COMSET: osdp_Executor(&buf[buf_ptr],*buflng); server_osdp_COM(buf, buflng);
        break;
    case osdp_BOOTLOADER:osdp_Executor(&buf[buf_ptr],*buflng);server_osdp_ACK(buf, buflng);
	    break;
  default: server_osdp_NAK(NAK_REASON_CMD_UNSUPPORTED,buf, buflng);
		break;
  }
  
  ADD_CRC16(buf, *buflng);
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
	
	buf[0]  = SOM;
	buf[1]  = HeaderRX.addr + REPLY_ADDICTION;
	buf[2]  = LOBYTE(*lng);	
	buf[3]  = HIBYTE(*lng);	
	buf[4]  = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5]  = osdp_PDID;
	buf[6]  = VENDOR & 0x000000FF;
	buf[7]  = (VENDOR & 0x0000FF00) >> 8;
	buf[8]  = (VENDOR & 0x00FF0000) >> 16;
	buf[9]  = MODEL_NUMBER;
	buf[10] = MODEL_VERSION;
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

/*
// ----------------------------------
//              LSTATR
// ----------------------------------
void server_osdp_LSTATR(BYTE* buf, WORD* lng)
{
  server_osdp_ACK(buf,lng);	

	
}
// ----------------------------------
*/

// ----------------------------------
//              LSTATR
// ----------------------------------
void server_osdp_LSTATR(BYTE* buf, WORD* lng)
{

        unsigned char tmp_power_state;
        // если вошли по условию, что tamper включился
        if (Polling_Reason.power)
        {
          tmp_power_state = Polling_Reason.power_state; 
          Polling_Reason.power = 0; // если была 1 - то правильно , что сбросили
        }  
        else tmp_power_state = LowPower();// иначе просто тампер прочитаем оперативно
  
        
  
	*lng = 0x08 + 2;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_LSTATR;

        //if (tmp_tamper_state) buf[6] = 0x01;
        //else                  buf[6] = 0x00;    
        buf[6] = 0x00;
        
        if (tmp_power_state == POWER_STATE_FAILURE) buf[7] = POWER_STATE_FAILURE;  
        else                                        buf[7] = POWER_STATE_NORMAL; 
        
        
        
        
        
  // server_osdp_ACK(buf,lng);	

	
}
// ----------------------------------




// ----------------------------------
//              ISTATR
// ----------------------------------
void server_osdp_ISTATR(BYTE* buf, WORD* lng)
{

          TIstatr* tmp;
  
        if (Polling_Reason.ai) {tmp = &toOSDP_Istatr;} else {tmp = &Istatr;}
  
  
	*lng = 0x08 + COUNT_DI;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_ISTATR;
        
        for (unsigned char iii = 0; iii<COUNT_DI; iii++)        
        {
          buf[6 + iii] = tmp->di[iii];
        }  


//  server_osdp_ACK(buf,lng);	
	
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
	case osdp_COMSET:
        { 
                     unsigned long br;
                     //unsigned char port;
	             //OSDP_LOCAL_ADDR = buf[6]; // запрещаем редактировать адрес - у нас есть DIP-переключатели
                     //port = buf[6];
                     br= (DWORD)buf[7] + ((DWORD)buf[8] << 8) + ((DWORD)buf[9] << 16) + ((DWORD)buf[10] << 24);
                     New_BaudRate = br;
                     if (!(
                           (BAUDRATE9600   == br) ||
                           (BAUDRATE19200  == br) ||
                           (BAUDRATE38400  == br) ||
                           (BAUDRATE57600  == br) ||
                           (BAUDRATE115200 == br) ||
                           (BAUDRATE230400  == br) ||
                           (BAUDRATE460800  == br) ||
                           (BAUDRATE921600 == br)
                         ))
                         return;
                     
                     if (!detect_buf) {Baudrate_UART2 = br; time_reinit_uart2=GetTickCount(); need_baudrate[detect_buf] = 1;}
                     else             {Baudrate_UART3 = br; time_reinit_uart3=GetTickCount(); need_baudrate[detect_buf] = 1;}
	                    

		     break;
        }
        default:break;
       
					 
  }  
	
}
// ----------------------------------


