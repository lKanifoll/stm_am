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
#include "system.h"
#include "osdp_executor.h"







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

	   



BYTE OSDP_LOCAL_ADDR=0;
BYTE SERVER_SQN=0;

#define OSDP_BUF_SIZE 256

//BYTE   g_OSDPBuf[OSDP_BUF_SIZE];
BYTE*   g_OSDPBuf;

WORD  g_OSDPBufCNT;
BYTE buf_ptr = 0;
//------------------------------------------------------------------------------




// ------------------ FOR EXECUTOR -------------------------------
BYTE need_out = 0;
//BYTE need_led = 0;
BYTE need_led_temp[2] = {0,0};
BYTE need_buzzer = 0;
BYTE need_datetime = 0;
BYTE need_baudrate = 0;
BYTE need_bootloader = 0;
// -----------------------

DWORD New_BaudRate = 0;





TDateTime DateTime;

TBuzzerSettings BuzzerSettings[READER_CHANNELS];

TLEDSettings LEDSettings[READER_CHANNELS];

TOUTSettings OUTSettings[READER_CHANNELS];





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
            LED_LINK_ON(); Time_RS485_LED = GetTickCount();
            server_osdp_rx++;                                         // получили пакет
            
	    g_OSDPBufCNT = HeaderRX.lng;
			
			// Header уже заполнен
            ProcessPDU();     // обработка запроса и формирование ответа //  Process an incoming request, report or notification PDU
          }
            
      }
      else                                                        // не прошло проверку
      {
          LED_ERROR_ON(); Time_Error_LED = GetTickCount();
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
        RxBufptr = 0;    
        UART3_Send(g_OSDPBuf,g_OSDPBufCNT);
            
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
	if (g_OSDPBufCNT< 7) {;return 0;}	//STAT недостаточная длина для нормального пакета
	if (g_OSDPBuf[buf_ptr] != SOM) {return 0;} // не OSDP-посылка
	
	crc = Calc_CRC16_OSDP(&g_OSDPBuf[buf_ptr], (WORD)(g_OSDPBufCNT-2-buf_ptr));
	
	if ((LOBYTE(crc)!=g_OSDPBuf[g_OSDPBufCNT-2]) || (HIBYTE(crc)!=g_OSDPBuf[g_OSDPBufCNT-1]))
	{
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
//	        switch (Polling_Reason)// причину выставляют устройства приема
//			{
//			  case osdp_RAW: server_osdp_RAW(g_OSDPBuf, &g_OSDPBufCNT);Polling_Reason = 0;break;
//			  default:server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);break;
//	        }
                if (Card_present[0] || Card_present[1])
                {  
                  server_osdp_RAW(g_OSDPBuf, &g_OSDPBufCNT);
                }  
		else	  
                  server_osdp_ACK(g_OSDPBuf, &g_OSDPBufCNT);
                
			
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
  unsigned short addlen = 0;
  unsigned char Frmt = 0;
  unsigned char tmp = 0;
  unsigned char jjj = 0;
  
        for (unsigned char idx = 0; idx < READER_CHANNELS; idx++)
        if (Card_present[idx])
        {
          //if (Be_Raw[idx]) 
          {Frmt = 1;addlen = back_card_array_length[idx];} 
          //else             {Frmt = 0;addlen = back_card_array_length[idx]-ODD_BITS_COUNT;}
          
         
          
          buf[6] = idx;// reader number          
          buf[7] = Frmt;// RAW / Wiegand
  	  buf[8] = LOBYTE(addlen);	
	  buf[9] = HIBYTE(addlen);
          
          //if (Be_Raw[idx])
          { 
            addlen = back_card_array_length[idx]/8+ ((back_card_array_length[idx] % 8)?1:0);
            tmp = 0; jjj = 10;
            for (unsigned char iii = 0; iii < back_card_array_length[idx]; iii++)
            { 
              if ((iii)&&(!(iii%8))) {buf[jjj] = tmp; tmp = 0; jjj++; }
              if (back_card_array_channel[idx][iii]) tmp|=(1 << (7-(iii%8)));
              
            }
            if (back_card_array_length[idx]%8) buf[jjj] = tmp;
          }
          /*
          else// не сыро
          {
            addlen = back_card_array_length[idx]/8;
            
            for (unsigned char iii = 0; iii < addlen; iii++)
              buf[10+iii] = Card[idx][iii];// забираем из распознанного массива
          
          }  
          */
          Card_present[idx] = 0;
          break;// если есть по одному из каналов, то другой потом (приоритет у первого , ну по коду :) ) 
        }  
        

	*lng = 0x08 + 4 + addlen;	
	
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

	*lng = 0x08 + 2;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_LSTATR;

        if (TAMPER()) buf[6] = 0x01;
        else          buf[6] = 0x00;    
        
        if (LowPower()) buf[7] = 0x01;  
        else            buf[7] = 0x00; 
        
        
        
        
        
  // server_osdp_ACK(buf,lng);	

	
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
	*lng = 0x09;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
        buf[5] = osdp_RSTATR;
        
        
        if (TAMPER()) buf[5] = 0x00;
        else          buf[5] = 0x02;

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
  unsigned char rnum=0;
  
  switch (HeaderRX.cmd)
  {
	case osdp_OUT:   
                         rnum = buf[6];
                         if (rnum < READER_CHANNELS)
                         {  
                           OUTSettings[rnum].Output_Number = buf[6];
                           OUTSettings[rnum].Control_Code  = buf[7];
                           OUTSettings[rnum].Timer = (WORD)buf[8] +((WORD)buf[9] << 8);
                           
                           need_out = rnum + 1;
                         }  
        
                         
                         break;
	case osdp_LED:   
	                 rnum = buf[6];
                         if (rnum < READER_CHANNELS)
                         {  
			   LEDSettings[rnum].Reader_Number = buf[6];	
			   LEDSettings[rnum].LED_Number = buf[7];
					 
			   LEDSettings[rnum].Temp_Control_Code = buf[8];
                           if (LEDSettings[rnum].Temp_Control_Code)// если не NOP то меняем
                           {  
                             LEDSettings[rnum].Temp_Time_ON = buf[9];
			     LEDSettings[rnum].Temp_Time_OFF = buf[10];
			     LEDSettings[rnum].Temp_Color_ON = buf[11];
			     LEDSettings[rnum].Temp_Color_OFF = buf[12];
			     LEDSettings[rnum].Temp_Timer = (WORD)buf[13] +((WORD)buf[14] << 8);
                             if (LEDSettings[rnum].Temp_Control_Code == TEMP_CONTROL_CODE_ONLY_PERM)   need_led_temp[rnum] = 0;
                             if (LEDSettings[rnum].Temp_Control_Code == TEMP_CONTROL_CODE_TEMP_TIMER) 
                             {
                               need_led_temp[rnum] = 1;
                               led_temp_time[rnum] = GetTickCount();
                               led_time[rnum] = GetTickCount();
                               led_fase[rnum] = 0;
                               led_time_limit[rnum] = 1;
                               
                             }
                             
                           }
			   LEDSettings[rnum].Perm_Control_Code = buf[15];
                           if (LEDSettings[rnum].Perm_Control_Code)// если не NOP то меняем
                           {  
			     LEDSettings[rnum].Perm_Time_ON = buf[16];
			     LEDSettings[rnum].Perm_Time_OFF = buf[17];
			     LEDSettings[rnum].Perm_Color_ON = buf[18];
			     LEDSettings[rnum].Perm_Color_OFF = buf[19];
                             
                             led_time[rnum] = GetTickCount();
                             led_fase[rnum] = 0;
                             led_time_limit[rnum] = 1;
                             
                           }
                           
                           //need_led = rnum + 1;
                           
                           
                           
                         }
			 		 
			 break;
	case osdp_BUZ:   
	                 rnum = buf[6];
                         if (rnum < READER_CHANNELS)
                         {  
			   BuzzerSettings[rnum].Reader_Number 	= buf[6];	
			   BuzzerSettings[rnum].Tone 		= buf[7];
			   BuzzerSettings[rnum].Time_ON 	= buf[8];
			   BuzzerSettings[rnum].Time_OFF	= buf[9];
			   BuzzerSettings[rnum].Count 		= buf[10];
                         
                           need_buzzer = rnum + 1;
                         }
                         
                         break;
                         
	case osdp_TDSET: need_datetime = 1;
					 DateTime.Year 	 = (WORD)buf[6] + ((WORD)buf[7] << 8);
					 DateTime.Month  = buf[9];
					 DateTime.Day 	 = buf[10];
					 DateTime.Hour 	 = buf[11];
					 DateTime.Minute = buf[12];
					 DateTime.Second = buf[13];
					 break;
	case osdp_COMSET:
                     need_baudrate = 1;	
	             //OSDP_LOCAL_ADDR = buf[6]; // запрещаем редактировать адрес - у нас есть DIP-переключатели
		     New_BaudRate = (DWORD)buf[7] + ((DWORD)buf[8] << 8) + ((DWORD)buf[9] << 16) + ((DWORD)buf[10] << 24);
					 break;

        case osdp_BOOTLOADER:
	                 need_bootloader = 1; 
                         
	                 break;
					 
  }  
	
}
// ----------------------------------


