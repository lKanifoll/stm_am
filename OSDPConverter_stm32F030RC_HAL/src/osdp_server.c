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
#include <string.h>
#include "flash.h"
#include "autonomous.h"
#include "wdt.h"
// -- Security --
#define CBC 1
#define CTR 0
#define ECB 1
#include "aes.h"

#define AES128_BLOCK    16 
#define OSDP_AES128_MAX_LEN  128
struct AES_ctx ctx;
void osdp_encrypt_data(BYTE* buf, WORD *buflng, BYTE type_encrypt);
void osdp_decrypt_data(BYTE* buf, WORD *buflng, BYTE type_decrypt);

BYTE R_MAC[16];
BYTE SecureChannelActive = 0;
BYTE S_ENC[16];
BYTE S_MAC1[16];
BYTE S_MAC2[16];
BYTE C_MAC[16];
BYTE D_MAC[16];

#define DEF_HEADER_LEN 6
#define SEC_HEADER_LEN 8
#define SEC_MAC_LEN    4
#define CRC16_LEN      2

#define SECTION_SIZE_OFFSET             0x10000
#define SECTION_1_ADDRESS               0x08003000
#define SECTION_2_ADDRESS               0x08013000
#define BOOTLOADER_START_ADDRESS        0x08000000
#define LOAD_SECTION_ADDR               0x08030000
#define RAM_START_ADDRESS               0x20000000
#define COUNT_INTERRUPTS                48
// stat
//DWORD server_osdp_tx = 0;
//DWORD server_osdp_rx = 0;
//DWORD server_osdp_err  = 0;


		
// predefinitions		
BYTE server_OSDP_CheckPacket(BYTE* buf, WORD* buflng);
void ProcessPDU(BYTE* buf, WORD* buflng);
void ADD_CRC16(BYTE* buf, WORD lng);
void make_cUID(BYTE* buf);
void get_RndB(BYTE* buf);
void server_osdp_GET_VERSION(BYTE* buf, WORD* lng);
void server_osdp_ACK(BYTE* buf, WORD* lng);
void server_osdp_ACK_LONG(BYTE* buf, WORD* lng);
void server_osdp_NAK(BYTE reason, BYTE* buf, WORD* lng);
void server_osdp_RAW(BYTE* buf, WORD* lng);
void server_osdp_KEYPAD(BYTE* buf, WORD* lng);
void server_osdp_PDID(BYTE* buf, WORD* lng);
void server_osdp_PDCAP(BYTE* buf, WORD* lng);
void server_osdp_LSTATR(BYTE* buf, WORD* lng);
void server_osdp_ISTATR(BYTE* buf, WORD* lng);
void server_osdp_OSTATR(BYTE* buf, WORD* lng);
void server_osdp_RSTATR(BYTE* buf, WORD* lng);
void server_osdp_COM(BYTE* buf, WORD* lng);
void Jump_To_App();
// Update part
void server_osdp_UPDPTR(BYTE* buf, WORD* lng);
void server_osdp_UPDDATA(BYTE* buf, WORD* lng);
BYTE server_osdp_JUMP_TO_APP(void);
void server_osdp_ERASE_SECTION(void);
// Secure part
void server_osdp_CHLNGR(BYTE* buf, WORD* lng);
void server_osdp_SCRYPTR(BYTE* buf, WORD* lng);
//
void osdp_Executor(BYTE* buf, WORD lng);

BYTE server_osdp_MFG(BYTE* buf, WORD lng);
void server_osdp_MFGREP(BYTE* buf, WORD* lng);       
       
void Stop_UARTS(void);
void ReInit_UARTS(void);   
	   
uint32_t calcCrc32(uint8_t* data, uint32_t len);
TPolling_Reason Polling_Reason;

	   

TIstatr Istatr;// буфер di  
TIstatr back_Istatr;// back буфер di  


TIstatr toOSDP_Istatr;// back буфер di  
unsigned long time_Istatr[COUNT_DI] = {0,0,0,0,0,0};

volatile unsigned long load_partition;
unsigned char section_was_loaded = 0;
unsigned char delayed_operation = 0;
unsigned char fw_page_buffer[2048];
unsigned char executor_flag = 0;


uint32_t calculated_crc;


BYTE OSDP_LOCAL_ADDR=0;
BYTE SERVER_SQN=0;

#define OSDP_BUF_SIZE 256

//BYTE   g_OSDPBuf[OSDP_BUF_SIZE];
BYTE*   g_OSDPBuf3;
BYTE*   g_OSDPBuf4;


WORD  g_OSDPBufCNT3;
WORD  g_OSDPBufCNT4;

BYTE buf_ptr = 0;
//------------------------------------------------------------------------------



unsigned long Poll_Counter[RS485_CHANNELS] = {0,0};
unsigned long Flash_Addr_Offset = 0UL; 



// ------------------ FOR EXECUTOR -------------------------------
BYTE need_out[READER_CHANNELS] = {0,0}; // не используем по сути
//BYTE need_led = 0;
BYTE need_led_temp[READER_CHANNELS] = {0,0};
BYTE need_buzzer[READER_CHANNELS] = {0,0};// не используем по сути
BYTE need_datetime = 0;
BYTE need_baudrate = 0;
//[RS485CHANNELS] = {0,0};
BYTE need_bootloader = 0;
BYTE need_serial = 0; 

BYTE need_AI = 0;

BYTE need_first_AI = 0;
BYTE need_first_DI = 0;

// -----------------------






TDateTime DateTime;

TBuzzerSettings BuzzerSettings[READER_CHANNELS];

TLEDSettings LEDSettings[READER_CHANNELS];

TOUTSettings OUTSettings[READER_CHANNELS];


TOUTPERMSettings OUTPERMSettings[READER_CHANNELS] = {PERM_SETTINGS_OFF, PERM_SETTINGS_OFF};


unsigned char detect_buf = 0; 

#pragma pack(push,1) 
typedef struct
{
	BYTE som;
	BYTE addr;
	WORD lng;
	BYTE ctrl;
	BYTE sec_len;
	BYTE sec_data_len;
	BYTE sec_type;
	BYTE cmd;
	BYTE cmd_req;
	BYTE sec_data[32];
} THeaderRX;
#pragma pack(pop)

THeaderRX HeaderRX;


#define OSDP_BASE_NUM_CODE   0x30
#define OSDP_ENTER_NUM_CODE  0x0D
#define OSDP_ESCAPE_NUM_CODE 0x7F







unsigned char Wiegand2OSDP_Key_Converter(unsigned char key)
{
  unsigned char res = 0;
  



  switch (key)
  {
    case BCD_KEY_0: case BCD_KEY_1: case BCD_KEY_2: 
    case BCD_KEY_3: case BCD_KEY_4: case BCD_KEY_5: 
    case BCD_KEY_6: case BCD_KEY_7: case BCD_KEY_8: 
    case BCD_KEY_9: res = OSDP_BASE_NUM_CODE + key;  break;
    case BCD_KEY_ESCAPE : res = OSDP_ESCAPE_NUM_CODE;break;
    case BCD_KEY_ENTER  : res = OSDP_ENTER_NUM_CODE; break;
    
    /*
    case KEY_A    : res = 0x41; break;
    case KEY_F1   : res = 0x41; break;
    case KEY_B    : res = 0x42; break;
    case KEY_F2   : res = 0x42; break;
    case KEY_C    : res = 0x43; break;
    case KEY_F3   : res = 0x43; break;
    case KEY_D    : res = 0x44; break;
    case KEY_F4   : res = 0x44; break;
    case KEY_F1F2 : res = 0x45; break;
    case KEY_F2F3 : res = 0x46; break;
    case KEY_F3F4 : res = 0x47; break;
    case KEY_F1F4 : res = 0x48; break;
    */
    
    default: break;
  }// switch

  return res;

}

void Init_Process_OSDP(void)
{
  for (unsigned char iii=0; iii<READER_CHANNELS; iii++)
  { 
    Polling_Reason.card[iii] = 0;
    Polling_Reason.key_sequence[iii] = 0;
    
    Polling_Reason.relay_onoff[iii] = 0;
    
  }
  
  Polling_Reason.ai = 0;

  Polling_Reason.tamper = 0;
  Polling_Reason.tamper_state = TAMPER_STATE_OFF;
  
  Polling_Reason.relay = 0;
  
  
  
  
  
  Polling_Reason.power = 0;

  Polling_Reason.power_state = POWER_STATE_NORMAL;
  
  Polling_Reason.power_off_was_send = 0;
  Polling_Reason.power_on_was_send = 1;  // чтобы вначале не посылал в POLL 
  
  
}
BYTE buf_tmp[20];
BYTE error_msg = 0;
//------------------------------------------------------------------------------
void Process_OSDP(BYTE* buf, WORD* buflng)
{
  WORD crc16;
  unsigned short limitlng;
	
  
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
    
    
    if (buf == Rx3Buf){detect_buf = 0;}           
    if (buf == Rx4Buf){detect_buf = 1;}  
    
    
    limitlng = *buflng;
    buf_ptr = 0;
    while ((buf[buf_ptr] == 0xFF) && (limitlng))
    {
      if (buf_ptr == 0xFF) break;
      buf_ptr++;
      limitlng--;
    }
	
	if(buf[buf_ptr + 1] == OSDP_LOCAL_ADDR)
	{
	
      error_msg = server_OSDP_CheckPacket(buf, buflng);
      if (error_msg == 0)     // Если нет первичных ошибок
      {
          if ((HeaderRX.addr != OSDP_LOCAL_ADDR) || (HeaderRX.addr == OSDP_BROADCAST_ADDR))
             *buflng = 0;                                     // ничего не отвечаем
          else
          {
                        
            if (buf == Rx3Buf){LED_LINK1_ON(); Time_RS485_LED1 = good_packet_rx3_last_time = GetTickCount();}
            if (buf == Rx4Buf){LED_LINK2_ON(); Time_RS485_LED2 = good_packet_rx4_last_time = GetTickCount();}
            
            ////server_osdp_rx++;                                         // получили пакет
            
	        *buflng = HeaderRX.lng;
			
			// Header уже заполнен
            
            ProcessPDU(buf,buflng);     // обработка запроса и формирование ответа //  Process an incoming request, report or notification PDU
          }
      }
      else       // не прошло проверку
      {
          switch (error_msg)
          {
          case NAK_REASON_BAD_CRC:
                  server_osdp_NAK(NAK_REASON_BAD_CRC, buf, buflng);
                  break;
          case NAK_REASON_CMD_BAD_LENGTH:
                  server_osdp_NAK(NAK_REASON_CMD_BAD_LENGTH, buf, buflng);
                  break;
          case NAK_REASON_CRYPT_MISSED_START:
                  server_osdp_NAK(NAK_REASON_CRYPT_MISSED_START, buf, buflng);
                  break;
          case NAK_REASON_SEC_BLK_UNSUPPORTED:
                  server_osdp_NAK(NAK_REASON_SEC_BLK_UNSUPPORTED, buf, buflng);
                  break;
		  default:
				  *buflng = 0; 
				  break;
          }
              // ответим osdp_NAK а возможно и не нак, а просто не ответим		  
              //mbexc_ILLEGAL_FUNCTION;
		  
      }

      if (*buflng)     
      {
        ////server_osdp_tx++;                                             // статистика    
        
        crc16 = Calc_CRC16_OSDP(buf, *buflng-2);
	    buf[*buflng-2] = LOBYTE(crc16);
	    buf[*buflng-1] = HIBYTE(crc16);
        
        // *********************************************************************
        // ЖЕЛЕЗЯЧНАЯ ЧАСТЬ - не протокольная    
        //Send_TX_packet(g_OSDPBuf, g_OSDPBufCNT); // ответить клиенту
        
        ///RxBufptr = 0;    
        ///UART3_Send(buf,*buflng);
       
	    // Send osdp request
	
        if (buf == Rx3Buf){Rx3Bufptr = 0;UART3_Send(buf,*buflng);}           
        if (buf == Rx4Buf){Rx4Bufptr = 0;UART4_Send(buf,*buflng);}   

        
        
// --------------------------------------------------------------------- delayed functions
        switch(delayed_operation)
        {
          case JUMP_TO_SECTION:
            //server_osdp_JUMP_TO_APP();
            if(load_partition == 2)// shift vector table addresses and recalc crc32 for second partition
            {
                Flash_Unlock(); 
                
                Flash_Erase_Page(SECTION_2_ADDRESS);
                Flash_Write(SECTION_2_ADDRESS,(unsigned char*)fw_page_buffer,2048);
                
                calculated_crc = calcCrc32((uint8_t*)SECTION_2_ADDRESS,(SECTION_SIZE_OFFSET - 4));
                unsigned long *last_fw_page = (unsigned long *)(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
                memcpy(fw_page_buffer, last_fw_page, 2048);
                memcpy(&fw_page_buffer[2044], (unsigned char*)&calculated_crc, 4);
                Flash_Erase_Page(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
                Flash_Write((SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048),(unsigned char*)fw_page_buffer,2048);
                Flash_Lock();
             }            
            NVIC_SystemReset();
            break;
          case ERASE_SECTION:
            server_osdp_ERASE_SECTION();
            break;
        }
        delayed_operation = 0; // reset operation     
// --------------------------------------------------------------------------------------------------
        
        
        
        // *********************************************************************    
      }
      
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
BYTE server_OSDP_CheckPacket(BYTE* buf, unsigned short* buflng)
{
	WORD crc;
	if (*buflng < 7)//STAT недостаточная длина для нормального пакета
    {             
        LED_ERROR_ON();                 // включим ОШИБКУ  
        Time_Error_LED = GetTickCount();// время зафиксируем
        ////server_osdp_err++;              // статистика
        return 2;
    }  
          
	if (buf[buf_ptr] != SOM) // не OSDP-посылка
    {             
        LED_ERROR_ON();                 // включим ОШИБКУ  
        Time_Error_LED = GetTickCount();// время зафиксируем
        ////server_osdp_err++;              // статистика
        return 3;
    }  
	
	crc = Calc_CRC16_OSDP(&buf[buf_ptr], (WORD)(*buflng - 2 - buf_ptr));
        
	if ((LOBYTE(crc) != buf[*buflng - 2]) || (HIBYTE(crc) != buf[*buflng - 1])) // плохая CRC
    {       
        if (buf[buf_ptr + 1] == OSDP_LOCAL_ADDR) // предполагаемое место адреса
        {  
          LED_ERROR_ON();                     // включим ОШИБКУ
          Time_Error_LED = GetTickCount();    // время зафиксируем
          ////server_osdp_err++;              // статистика
        }
        return 1;
    }  	

	// if receive general secure msg and not in secure channel session = error 6
	if (((buf[buf_ptr + 4] & CTRL_MASK_SCB) == CTRL_MASK_SCB) && (buf[buf_ptr + 6] >= 0x15) && (SecureChannelActive == 0) && (buf[buf_ptr + 1] == OSDP_LOCAL_ADDR))
	{
		if (buf[buf_ptr + 1] == OSDP_LOCAL_ADDR) // предполагаемое место адреса
			{  
				LED_ERROR_ON();                      // включим ОШИБКУ  
				Time_Error_LED = GetTickCount();     // время зафиксируем
				////server_osdp_err++;              // статистика
			}
		return 6;
	}
	
	// if receive general non_secure msg and work in secure channel session = error 6
	if (((buf[buf_ptr + 4] & CTRL_MASK_SCB) != CTRL_MASK_SCB)  && (SecureChannelActive == 1) && ((buf[buf_ptr + 1] == OSDP_LOCAL_ADDR)))
	{
		if (buf[buf_ptr + 1] == OSDP_LOCAL_ADDR) // предполагаемое место адреса
			{  
				LED_ERROR_ON();                      // включим ОШИБКУ  
				Time_Error_LED = GetTickCount();     // время зафиксируем
				////server_osdp_err++;              // статистика
			}
		return 6;
	}

	HeaderRX.som  = buf[buf_ptr];
	HeaderRX.addr = buf[buf_ptr + 1];
	HeaderRX.lng  = buf[buf_ptr + 2] + (buf[buf_ptr + 3] << 8);
	HeaderRX.ctrl = buf[buf_ptr + 4];
	
	if ((HeaderRX.ctrl & CTRL_MASK_SCB) == CTRL_MASK_SCB) // secure data msg
	{
		HeaderRX.sec_len  = buf[buf_ptr + 5]; 
		HeaderRX.sec_type = buf[buf_ptr + 6];
		if (HeaderRX.sec_len > 2)
		{
			HeaderRX.sec_data_len = HeaderRX.sec_len - 2;
			memcpy(HeaderRX.sec_data, &buf[buf_ptr + 7], HeaderRX.sec_data_len);
		}
		HeaderRX.cmd = buf[buf_ptr + 5 + HeaderRX.sec_len];
	
		// check MAC
		if(HeaderRX.sec_type >= SCS_15) // if we already in secure session 
		{
			BYTE msg_int_num = (*buflng - 1) / 16;
			BYTE msg_mod_num = (*buflng - 1) % 16;
			BYTE check_MAC_buf[OSDP_AES128_MAX_LEN];
			
			memset(check_MAC_buf, 0, OSDP_AES128_MAX_LEN);
			memcpy(check_MAC_buf, &buf[buf_ptr], (*buflng - 1) - 6); 
			check_MAC_buf[(*buflng - 1) - 6] = 0x80;
			
			if ((msg_int_num >= 1) && (msg_mod_num > 0))
			{
				AES_init_ctx_iv(&ctx, S_MAC1, R_MAC);
				AES_CBC_encrypt_buffer(&ctx, check_MAC_buf, msg_int_num * 16);
				memcpy(R_MAC, ctx.Iv, 16);
				AES_init_ctx_iv(&ctx, S_MAC2, R_MAC);
				AES_CBC_encrypt_buffer(&ctx, &check_MAC_buf[msg_int_num * 16], 16);
				memcpy(C_MAC, ctx.Iv, 16);
			}
			else
			{
				AES_init_ctx_iv(&ctx, S_MAC2, R_MAC);
				AES_CBC_encrypt_buffer(&ctx, check_MAC_buf, 16);		
				memcpy(C_MAC, ctx.Iv, 16);
			}
				
			if (memcmp(C_MAC, &buf[HeaderRX.lng - 5], 4) != 0)
			{
				return 5;
			}
		}
	}
	else                                                 // non-secure
	{
		HeaderRX.cmd  = buf[buf_ptr + 5];
	}
	
	*buflng -= (2+buf_ptr); //CRC для обработки не нужна
	return 0;
}
//------------------------------------------------------------------------------



//- Обработка запроса и формирование ответа  -----------------------------------
void ProcessPDU(BYTE* buf, WORD* buflng)
{
    if (SecureChannelActive)
    {
        osdp_decrypt_data(&buf[buf_ptr], buflng, CBC_MODE);
    }
	
    switch(HeaderRX.cmd)
    {
	  
    case osdp_CHLNG:
	    server_osdp_CHLNGR(buf, buflng);
	    break;
    case osdp_SCRYPT: 
	    server_osdp_SCRYPTR(buf, buflng);
	    break;
	 	  
    case osdp_POLL:  
      
                Poll_Counter[detect_buf]++;

                if (Polling_Reason.power) {server_osdp_LSTATR(buf, buflng);Polling_Reason.power=0;break;}
      
                if (Polling_Reason.card[0]) {server_osdp_RAW(buf, buflng);Polling_Reason.card[0]=0;break;}
              
                if (Polling_Reason.card[1]) {server_osdp_RAW(buf, buflng);Polling_Reason.card[1]=0;break;}

                if (Polling_Reason.key_sequence[0]) {server_osdp_KEYPAD(buf, buflng);Polling_Reason.key_sequence[0]=0;break;}
              
                if (Polling_Reason.key_sequence[1]) {server_osdp_KEYPAD(buf, buflng);Polling_Reason.key_sequence[1]=0;break;}
              
                if (Polling_Reason.ai) {server_osdp_ISTATR(buf, buflng);Polling_Reason.ai=0;break;}
              
                if (Polling_Reason.tamper) {server_osdp_LSTATR(buf, buflng);Polling_Reason.tamper=0;break;}
              
                if (Polling_Reason.relay) {server_osdp_OSTATR(buf, buflng);Polling_Reason.relay=0;break;}

              
                // если до этого ничего не сделали - то отвечаем ACK 
                             
                server_osdp_ACK(buf, buflng);
              
                break;

             
                
    case osdp_ID:     server_osdp_PDID(buf, buflng);
        break;
    case osdp_CAP:    server_osdp_PDCAP(buf, buflng);
        break;
    //    case osdp_DIAG: server_osdp_(g_OSDPBuf, &g_OSDPBufCNT);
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
    case osdp_KEYSET: osdp_Executor(&buf[buf_ptr], *buflng);
	    break;
    case osdp_MFG:    if (server_osdp_MFG(&buf[buf_ptr], *buflng)) server_osdp_MFGREP(buf, buflng);else server_osdp_NAK(NAK_REASON_CMD_UNSUPPORTED,buf, buflng);
        break;
        
    case CUSTOM_osdp_BOOTLOADER:osdp_Executor(&buf[buf_ptr],*buflng);server_osdp_ACK(buf, buflng);
	    break;
            
    case CUSTOM_osdp_SERIAL:osdp_Executor(&buf[buf_ptr],*buflng);server_osdp_ACK(buf, buflng);
	    break;
            
    //case osdp_MFG:break; 
    
    case osdp_VERSION:
      server_osdp_GET_VERSION(buf, buflng);
      section_was_loaded = 0;
        break;
    case osdp_UPDATE_FW_POINTER: 
      server_osdp_UPDPTR(buf, buflng);
        break;
    case osdp_UPDATE_FW_DATA: 
      server_osdp_UPDDATA(buf, buflng);
        break;
    case osdp_JUMP_TO_APP:
      //server_osdp_ACK(buf, buflng);
      //delayed_operation = JUMP_TO_SECTION;
        if(section_was_loaded)
        {
          if(server_osdp_JUMP_TO_APP())
          {
            server_osdp_ACK(buf, buflng);
            delayed_operation = JUMP_TO_SECTION;
          }
          else
          {
            server_osdp_NAK(NAK_REASON_BAD_CRC,buf, buflng);
          }
        }
        else
        {
          server_osdp_ACK(buf, buflng);
        }
        break;
    case osdp_ERASE_SECTION:
      server_osdp_ACK(buf, buflng);
      delayed_operation = ERASE_SECTION;
        break;
        
    default: 
      server_osdp_NAK(NAK_REASON_CMD_UNSUPPORTED,buf, buflng);
        break;
    }
	
    if (SecureChannelActive && (HeaderRX.cmd != osdp_SCRYPT))
    {	
        osdp_encrypt_data(buf, buflng, CBC_MODE);
    }
	
	
    ADD_CRC16(buf, *buflng);
}
//------------------------------------------------------------------------------

// ---------------------------- Get version --------
void server_osdp_GET_VERSION(BYTE* buf, WORD* lng)
{
  *lng = 0x0C;
  
  buf[0]  = SOM;
  buf[1]  = HeaderRX.addr + REPLY_ADDICTION;
  buf[2]  = LOBYTE(*lng);	
  buf[3]  = HIBYTE(*lng);	
  buf[4]  = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
  buf[5]  = osdp_VERSION;
  
  buf[6] = PROGRAM_VERSION_MAJOR;
  buf[7] = PROGRAM_VERSION_MINOR;
  buf[8] = PROGRAM_VERSION_BUILD;
  buf[9] = MODEL_NUMBER;
}

//---------------------------------------------------


// ---------------------------- ADDCRC -------------
void ADD_CRC16(BYTE* buf, WORD lng)
{
  WORD crc16; 
	
  crc16 = Calc_CRC16_OSDP(buf, lng - 2);
	
  buf[lng - 2] = LOBYTE(crc16);
  buf[lng - 1] = HIBYTE(crc16);
}
// -------------------------------------------------

// ---------------------------- Get cUID -----------
void make_cUID(BYTE* buf)
{
	buf[0] = MODEL_NUMBER;
	buf[1] = (SERIAL_NUMBER & 0x000000FF);
	buf[2] = (SERIAL_NUMBER & 0x0000FF00) >> 8;
	buf[3] = (SERIAL_NUMBER & 0x00FF0000) >> 16;
	buf[4] = (SERIAL_NUMBER & 0xFF000000) >> 24;
	buf[5] = VENDOR & 0x000000FF;
	buf[6] = (VENDOR & 0x0000FF00) >> 8;
	buf[7] = (VENDOR & 0x00FF0000) >> 16;	
}
// -------------------------------------------------

// --------------------------- make RndB -----------
void get_RndB(BYTE* buf)
{
	unsigned long long rnd_var = GetTickCount();
	
	buf[0] = (rnd_var & 0x000000FF);
	buf[1] = (rnd_var & 0x0000FF00) >> 8;
	buf[2] = (rnd_var & 0x00FF0000) >> 16;
	buf[3] = (rnd_var & 0xFF000000) >> 24;
	
	unsigned long long rnd_var1 = GetGlobalCount();	

	buf[4] = (rnd_var1 & 0xFF000000) >> 24;
	buf[5] = (rnd_var1 & 0x00FF0000) >> 16;
	buf[6] = (rnd_var1 & 0x0000FF00) >> 8;
	buf[7] = (rnd_var1 & 0x000000FF);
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
  unsigned char if_less_8;// длина данных
  
  
        for (unsigned char idx = 0; idx < READER_CHANNELS; idx++)
        if (Polling_Reason.card[idx])
        {
          //if (Be_Raw[idx]) 
          {Frmt = 1;addlen = back_card_array_length[idx];} 
          //else             {Frmt = 0;addlen = back_card_array_length[idx]-ODD_BITS_COUNT;}
          
         
          
          buf[6] = idx;// reader number          
          buf[7] = Frmt;// RAW / Wiegand
  	  buf[8] = LOBYTE(addlen);	
	  buf[9] = HIBYTE(addlen);
          
          
          if (back_card_array_length[idx]>=8) if_less_8 = 8-1; else  if_less_8 = back_card_array_length[idx]-1;
          //if (Be_Raw[idx])
          { 
            addlen = back_card_array_length[idx]/8+ ((back_card_array_length[idx] % 8)?1:0);
            tmp = 0; jjj = 10;
            for (unsigned char iii = 0; iii < back_card_array_length[idx]; iii++)
            { 
              if ((iii)&&(!(iii%8))) {buf[jjj] = tmp; tmp = 0; jjj++; }
              if (back_card_array_channel[idx][iii]) tmp|=(1 << (if_less_8-(iii%8)));
              
            }
            // тут надо безусловно присвоить байт!!!!! 17.10.2019
            //if (back_card_array_length[idx]%8) 
            buf[jjj] = tmp;
          }
          /*
          else// не сыро
          {
            addlen = back_card_array_length[idx]/8;
            
            for (unsigned char iii = 0; iii < addlen; iii++)
              buf[10+iii] = Card[idx][iii];// забираем из распознанного массива
          
          }  
          */
          //////////////Polling_Reason.card[idx] = 0;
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
//              KEYPAD
// ----------------------------------
void server_osdp_KEYPAD(BYTE* buf, WORD* lng)
{
  unsigned short addlen = 0;
  
  
       
  
        for (unsigned char idx = 0; idx < READER_CHANNELS; idx++)
        if (Polling_Reason.key_sequence[idx])
        {
          
          addlen =  wiegand_keyboard_digits_count[idx];
          
          buf[6] = idx;// reader number          
          buf[7] = addlen;
          for (unsigned char jjj = 0; jjj < wiegand_keyboard_digits_count[idx]; jjj++)  
          buf[8+jjj] =  Wiegand2OSDP_Key_Converter(wiegand_keyboard_sequence_data[idx][jjj]);
          
          
          
          // обнуляем тут чтобы не накапливать
          wiegand_keyboard_digits_count[idx] = 0;
          
        }  

	*lng = 0x08 + 2 + addlen;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_KEYPAD;

	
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
#define FUNCTION_PDCAP_INPUTS  1
#define FUNCTION_PDCAP_OUTPUTS 2
#define FUNCTION_PDCAP_READERS 13  

#define LEVEL_OF_COMPLIANCE_INPUTS  1 
#define LEVEL_OF_COMPLIANCE_OUTPUTS 1 
#define LEVEL_OF_COMPLIANCE_READERS 1   
  
#define COUNT_OF_INPUTS  6
#define COUNT_OF_OUTPUTS RELAY_CHANNELS
#define COUNT_OF_READERS READER_CHANNELS
 
  
  

	*lng = 0x08 + 3*3;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_PDCAP;

        buf[6] = FUNCTION_PDCAP_INPUTS;
        buf[7] = LEVEL_OF_COMPLIANCE_INPUTS;
        buf[8] = COUNT_OF_INPUTS;
        
        buf[9]  = FUNCTION_PDCAP_OUTPUTS;
        buf[10] = LEVEL_OF_COMPLIANCE_OUTPUTS;
        buf[11] = COUNT_OF_OUTPUTS;

        buf[12] = FUNCTION_PDCAP_READERS;
        buf[13] = LEVEL_OF_COMPLIANCE_READERS;
        buf[14] = COUNT_OF_READERS;
        
        
  /////server_osdp_ACK(buf,lng);	
	
}
// ----------------------------------

// ----------------------------------
//              LSTATR
// ----------------------------------
void server_osdp_LSTATR(BYTE* buf, WORD* lng)
{

        unsigned char tmp_tamper_state;
        unsigned char tmp_power_state;
        
        // если вошли по условию, что tamper включился
        if (Polling_Reason.tamper)
        {
          tmp_tamper_state = Polling_Reason.tamper_state; 
          Polling_Reason.tamper = 0; // если была 1 - то правильно , что сбросили
        }  
        else tmp_tamper_state = TAMPER();// иначе просто тампер прочитаем оперативно
  
        // если вошли по условию, что power включился
        if (Polling_Reason.power)
        {
          tmp_power_state = Polling_Reason.power_state; 
          Polling_Reason.power = 0; // если была 1 - то правильно , что сбросили
        }  
        else tmp_power_state = LowPower();// иначе просто power прочитаем оперативно
        
        
        
  
	*lng = 0x08 + 2;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_LSTATR;

        if (tmp_tamper_state) buf[6] = 0x01;
        else                  buf[6] = 0x00;    
        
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
        


  //server_osdp_ACK(buf,lng);	
	
}
// ----------------------------------

// ----------------------------------
//              OSTATR
// ----------------------------------
void server_osdp_OSTATR(BYTE* buf, WORD* lng)
{
	*lng = 0x0A;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_OSTATR;
         
    buf[6] = Polling_Reason.relay_onoff[0];
    buf[7] = Polling_Reason.relay_onoff[1];
}
// ----------------------------------

// ----------------------------------
//              RSTATR
// ----------------------------------
void server_osdp_RSTATR(BYTE* buf, WORD* lng)
{
#define READER_TAMPER_NOT_CONNECTED 0x01
  
	*lng = 0x0A;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
    buf[5] = osdp_RSTATR;
    buf[6] = READER_TAMPER_NOT_CONNECTED;
    buf[7] = READER_TAMPER_NOT_CONNECTED;
}
// ----------------------------------

// ----------------------------------
//              COM
// ----------------------------------
void server_osdp_COM(BYTE* buf, WORD* lng)
{
    unsigned long tmpBr;
    unsigned char tmpAdr;
   
    tmpBr = New_BaudRate; tmpAdr =OSDP_LOCAL_ADDR;
        
	*lng = 0x08 + 0x05;	
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);	
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5] = osdp_COM;
        buf[6] = tmpAdr ; // адрес не меняем - это канал
	buf[7] =  (tmpBr & 0x000000FF); 
	buf[8] =  (tmpBr & 0x0000FF00) >> 8;
	buf[9] =  (tmpBr & 0x00FF0000) >> 16;
	buf[10] = (tmpBr & 0xFF000000) >> 24; 
}
// ----------------------------------

// ----------------------------------
//             CHLNGR  
// ----------------------------------
void server_osdp_CHLNGR(BYTE* buf, WORD* lng) // Protocol name osdp_CCRYPT = 0x76 (same)
{
	*lng = 43; // len of osdp_CCRYPT request
	BYTE buf_ptr_chlngr = 9;  // header offset
	BYTE device_cUID[8];
	BYTE RND[16];
	BYTE RNDB[8];
	
	// ------------------- get RndA from ACU
	BYTE RNDA[8];
	memcpy(RNDA, &buf[buf_ptr_chlngr + 1], 8); // 0xFF exeption
	// -------------------------------------
	SecureChannelActive = 0; // if received this cmd, restart security handshake
	
	// make request header
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);		
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_SCB + CTRL_MASK_CRC16;
	buf[5] = HeaderRX.sec_len;
	buf[6] = SCS_12;
	buf[7] = 0;                                                                         // Need rewrite for data use
	buf[8] = osdp_CCRYPT;	
	// add cUID
	make_cUID(device_cUID);    
	memcpy(&buf[buf_ptr_chlngr], device_cUID, sizeof(device_cUID));
	buf_ptr_chlngr += sizeof(device_cUID);
	// add RndB
	get_RndB(RNDB);
	memcpy(&buf[buf_ptr_chlngr], RNDB, sizeof(RNDB));
	buf_ptr_chlngr +=  sizeof(RNDB);
	// add Crypto
	memcpy(RND, RNDA, sizeof(RNDA));
	memcpy(&RND[8], RNDB, sizeof(RNDB));
    // make S-ENC S-MAC1 S-MAC2
	memset(S_ENC, 0, sizeof(S_ENC));
	S_ENC[0] = 0x01;
	S_ENC[1] = 0x82;
	memcpy(&S_ENC[2], RNDA, 6);	
	AES_init_ctx(&ctx, SCBK_D);
	AES_ECB_encrypt(&ctx, S_ENC);

	memset(S_MAC1, 0, sizeof(S_MAC1));
	S_MAC1[0] = 0x01;
	S_MAC1[1] = 0x01;
	memcpy(&S_MAC1[2], RNDA, 6);
	AES_ECB_encrypt(&ctx, S_MAC1);

	memset(S_MAC2, 0, sizeof(S_MAC1));
	S_MAC2[0] = 0x01;
	S_MAC2[1] = 0x02;
	memcpy(&S_MAC2[2], RNDA, 6);
	AES_ECB_encrypt(&ctx, S_MAC2);	
    // make ClientCrypto	
	AES_init_ctx(&ctx, S_ENC);
	AES_ECB_encrypt(&ctx, RND);  
	// add ClientCrypto
	memcpy(&buf[buf_ptr_chlngr], RND, sizeof(RND));
}
// ----------------------------------

// ----------------- SCRYPTR -------
void server_osdp_SCRYPTR(BYTE* buf, WORD* lng) // Protocol name osdp_RMAC = 0x78 
{
	*lng = 27;
	
	BYTE buf_ptr_chlngr = 9;  // header offset
	
	BYTE ServCrypt[16];
	memcpy(ServCrypt, &buf[buf_ptr_chlngr+1], 16);
	
	buf[0] = SOM;
	buf[1] = HeaderRX.addr + REPLY_ADDICTION;
	buf[2] = LOBYTE(*lng);	
	buf[3] = HIBYTE(*lng);		
	buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_SCB + CTRL_MASK_CRC16;
	buf[5] = HeaderRX.sec_len;
	buf[6] = SCS_14;
	buf[7] = 0;              // Need rewrite for data use
	buf[8] = osdp_RMAC;	
	// make R-MAC
	AES_init_ctx(&ctx, S_MAC1);
	AES_ECB_encrypt(&ctx, ServCrypt);	
	AES_init_ctx(&ctx, S_MAC2);
	AES_ECB_encrypt(&ctx, ServCrypt);
	// save C_MAC for next use
	memcpy(R_MAC, ServCrypt, 16);
	// add R-MAC
	memcpy(&buf[buf_ptr_chlngr], ServCrypt, sizeof(ServCrypt));	
	
	SecureChannelActive = 1;
}
// ----------------------------------

// ----------------------------------
//         Исполнение команд
// ----------------------------------
void osdp_Executor(BYTE* buf, WORD lng)
{
  unsigned char rnum=0;
  unsigned char mode = 0;
  unsigned short timer = 0;
    
  switch (HeaderRX.cmd)
  {
	case osdp_OUT:   
          
                         rnum = buf[6];
                         if (rnum < RELAY_CHANNELS)
                         {  
                           OUTSettings[rnum].Output_Number = rnum;
                           mode  = buf[7];
                           timer = (WORD)buf[8] +((WORD)buf[9] << 8);
                           
                                                    
                           
                           //сценарий 1 (включаем постоянное управление выходами)
                           // время обнуляем
                           if (CTRL_CODE_PERM_OFF_TIME_ABORT  == mode) 
                              {OUTPERMSettings[rnum].State = PERM_SETTINGS_OFF;RELAY_CONTROL(rnum,SYSTEM_RELAY_OFF, 1);out_temp_time[rnum] = 0;} 
                           if (CTRL_CODE_PERM_ON_TIME_ABORT   == mode) 
                              {OUTPERMSettings[rnum].State = PERM_SETTINGS_ON; RELAY_CONTROL(rnum,SYSTEM_RELAY_ON, 1); out_temp_time[rnum] = 0;}
                           
                           // сценарий 2 (Изменяем PERM состояние в памяти, но РЕЛЕ включаем/отключаем только если timer не 0 , иначе ждем - скорее всего отрабатывает сценарий 3)            
                           // время не трогаем
                           if (CTRL_CODE_PERM_OFF_TIME_ALLOW  == mode)
                              {OUTPERMSettings[rnum].State = PERM_SETTINGS_OFF; if (!out_temp_time[rnum]){OUTSettings[rnum].Control_Code = mode;RELAY_CONTROL(rnum,SYSTEM_RELAY_OFF, 1);}} 
                           if (CTRL_CODE_PERM_ON_TIME_ALLOW == mode)  
                              {OUTPERMSettings[rnum].State = PERM_SETTINGS_ON; if (!out_temp_time[rnum]){OUTSettings[rnum].Control_Code = mode;RELAY_CONTROL(rnum,SYSTEM_RELAY_ON, 1);}}

                           // сценарий 3 (включаем временное управление выходами, после переходим в EXECUTOR на запомненное состояние PERM)
                           // время устанавливаем
                           if (CTRL_CODE_TEMP_ON_RESUME_PERM  == mode)  
                              {RELAY_CONTROL(rnum,SYSTEM_RELAY_ON, 1); out_temp_time[rnum] = GetTickCount();}
                           if (CTRL_CODE_TEMP_OFF_RESUME_PERM == mode)  
                              {RELAY_CONTROL(rnum,SYSTEM_RELAY_OFF, 1);out_temp_time[rnum] = GetTickCount();}

                           
                           
                           // кроме второго сценария все 
                           if (!(
                                 (CTRL_CODE_PERM_OFF_TIME_ALLOW  == mode)||     
                                 (CTRL_CODE_PERM_ON_TIME_ALLOW == mode)
                              ) )  
                           {  
                             OUTSettings[rnum].Control_Code = mode;
                             OUTSettings[rnum].Timer = timer;
                           }  
                           
                           
                           
                          
                           
                             
                           need_out[rnum] = 1;
                           
                         }// READER_CHANNELS  
        
                         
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
                         
                           
                           if (!BuzzerSettings[rnum].Count) BuzzerSettings[rnum].Count = 0xFFFFFFFF;
                           
                           
                           need_buzzer[rnum] = 1;
                           buz_time[rnum] = GetTickCount();
                           buz_fase[rnum] = 0;
                           buz_time_limit[rnum] = 0;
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
        { 
                     unsigned long br;
                     //unsigned char ch;
	             //OSDP_LOCAL_ADDR = buf[6]; // запрещаем редактировать адрес - у нас есть DIP-переключатели
                     //ch = buf[6];
                     
                     br= (DWORD)buf[7] + ((DWORD)buf[8] << 8) + ((DWORD)buf[9] << 16) + ((DWORD)buf[10] << 24);
                     
                     if (!(
                           (BAUDRATE9600   == br) ||
                           (BAUDRATE19200  == br) ||
                           (BAUDRATE38400  == br) ||
                           (BAUDRATE57600  == br) ||
                           (BAUDRATE115200 == br)
                         ))
                         return;
                     
                     // при смене скорости  - меняем скорость на обоих портах
                     ///if (ch<RS485CHANNELS)
                     {
                       //need_baudrate[ch] = 1;	                    
                       need_baudrate = 1;	                    
		       New_BaudRate  = br;
                     }
		     break;
        }
        
        
        case CUSTOM_osdp_BOOTLOADER:
#ifdef MODEL2
                        need_bootloader = 1; 
#endif
	                 break;
                         
        case CUSTOM_osdp_SERIAL:
	                 need_serial = 1; 
                         
                         unsigned long tmp;
                         
                         memcpy((void*)&tmp,(void*)&buf[6],sizeof(unsigned long));
                         
                         SERIAL_NUMBER = tmp;
                         
	                 break;
                         
                         
  }  
	
}
// ----------------------------------


unsigned char mfg_Command_ID = 0; // для мануфактурер специваед   
unsigned char mfg_rnum = 0;
unsigned long mfg_vendor_id = 0;


void server_osdp_MFGREP(BYTE* buf, WORD* lng)
{
    unsigned short addlen = 0;
         
          
    switch (mfg_Command_ID)// Command_ID уже подготовили в запросе и VENDOR проверили
    {
      case osdp_MFG_Command_ID_Read_KeyCalib:
      {  
        unsigned char offs = 11; 
    
        addlen = 1 + KEY_COUNT + 1;// num + 12calibkey + bits_length
        buf[10] = mfg_rnum; // reader num
        if (mfg_rnum < READER_CHANNELS)
        {  
          // 123456789*0#     
          
          
          if (calib_restore_succesful[mfg_rnum])
          {  
            buf[offs+0] = KeyPadCalib[mfg_rnum].key[1];
            buf[offs+1] = KeyPadCalib[mfg_rnum].key[2];
            buf[offs+2] = KeyPadCalib[mfg_rnum].key[3];
            buf[offs+3] = KeyPadCalib[mfg_rnum].key[4];
            buf[offs+4] = KeyPadCalib[mfg_rnum].key[5];
            buf[offs+5] = KeyPadCalib[mfg_rnum].key[6];
            buf[offs+6] = KeyPadCalib[mfg_rnum].key[7];
            buf[offs+7] = KeyPadCalib[mfg_rnum].key[8];
            buf[offs+8] = KeyPadCalib[mfg_rnum].key[9];
    
            buf[offs+9] = KeyPadCalib[mfg_rnum].key[10];      // "*"
            buf[offs+10] = KeyPadCalib[mfg_rnum].key[0];     // "0"
            buf[offs+11] = KeyPadCalib[mfg_rnum].key[11];     // "#" 

            buf[offs+12] = KeyPadCalib[mfg_rnum].bits_length;

          }// calib_restore_succesful
          else
          {
            buf[offs+0] = BCD_KEY_1;
            buf[offs+1] = BCD_KEY_2;
            buf[offs+2] = BCD_KEY_3;
            buf[offs+3] = BCD_KEY_4;
            buf[offs+4] = BCD_KEY_5;
            buf[offs+5] = BCD_KEY_6;
            buf[offs+6] = BCD_KEY_7;
            buf[offs+7] = BCD_KEY_8;
            buf[offs+8] = BCD_KEY_9;
    
            buf[offs+9]  = BCD_KEY_ESCAPE;    // "*"
            buf[offs+10] = BCD_KEY_0;         // "0"
            buf[offs+11] = BCD_KEY_ENTER;     // "#" 

            buf[offs+12] = LIMIT_KEYBOARD_DETECTING_LO_8;
          }//  
          
           
        }// if rnum
        // else - тут else не будет - мы на прошлом шаге в NACK ушли если >2
        
      }  
      break;
      case osdp_MFG_Command_ID_Write_KeyCalib:
      {  
  
          // решили отвечать односложно
          server_osdp_ACK(buf, lng);
          return;
        
        
      }  
      break;
      case osdp_MFG_Command_ID_GetPollCounter:
      {
         addlen =RS485_CHANNELS * 4;
         memcpy((void*)&buf[10],(void*)&Poll_Counter[0],4);
         memcpy((void*)&buf[14],(void*)&Poll_Counter[1],4);
      }   
      break;  
      
      
      
      case osdp_MFG_Command_ID_Read_ConfigAP:
      {     
          
//          с &buf[10] начать &addlen
         unsigned char offs = 10; 
        
         addlen = 0; 
         
         for (unsigned char iii = 0; iii <TARGETS_COUNT; iii++)
         {
           if (ConfigAP.Group[iii].Enable)
           {
             
             buf[offs + addlen++] = ConfigAP.Group[iii].Target;
             buf[offs + addlen++] = ConfigAP.Group[iii].Relay;
             buf[offs + addlen++] = ConfigAP.Group[iii].Time;
           } // if
         }// for 
           
        
 
      }
      break;

      case osdp_MFG_Command_ID_Write_ConfigAP:
      {     
          server_osdp_ACK(buf, lng);
          return;
 
      }
      break;
      
      
      default:break;
    }  
  
  

	*lng = (0x06+2) + (3+1) + addlen;	// (header + crc) + (vendor+subcmd) + add
	
	buf[0]  = SOM;
	buf[1]  = HeaderRX.addr + REPLY_ADDICTION;
	buf[2]  = LOBYTE(*lng);	
	buf[3]  = HIBYTE(*lng);	
	buf[4]  = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5]  = osdp_MFGREP;
        
	buf[6]  = VENDOR & 0x000000FF;
	buf[7]  = (VENDOR & 0x0000FF00) >> 8;
	buf[8]  = (VENDOR & 0x00FF0000) >> 16;
        buf[9]  = mfg_Command_ID; 
  
        
  
}


// bad = 0  good = 1
BYTE server_osdp_MFG(BYTE* buf, WORD lng)
{
  
    BYTE res = 0;
    
    //buf[6] // VendorCode1St  IEEE assigned OUI, "first octet"  
    //buf[7] // VendorCode2Nd  IEEE assigned OUI, "second octet" 
    //buf[8] // VendorCode3Rd  IEEE assigned OUI, "third octet" 
      
    mfg_vendor_id = (unsigned long)(buf[6])  + ((unsigned long)buf[7] << 8) + ((unsigned long)buf[8] << 16);
      
    // тут можно проверку
    if (mfg_vendor_id != VENDOR) return res;
        
    
    mfg_Command_ID = buf[9];// Command_ID  Command ID specifically defined for this Vendor      
      
      
    switch (mfg_Command_ID)
    {
      case osdp_MFG_Command_ID_Read_KeyCalib:

          mfg_rnum = buf[10]; // reader num
          if (mfg_rnum >= READER_CHANNELS) return res;
          res = 1;

      break;
      case osdp_MFG_Command_ID_Write_KeyCalib:
      {  
        unsigned char offs = 11; 
          
          mfg_rnum = buf[10]; // reader num
          if (mfg_rnum >= READER_CHANNELS) return res;
          res = 1;
    
        
          // 123456789*0#     
          KeyPadCalib[mfg_rnum].key[1] = buf[offs+0];
          KeyPadCalib[mfg_rnum].key[2] = buf[offs+1];
          KeyPadCalib[mfg_rnum].key[3] = buf[offs+2];
          KeyPadCalib[mfg_rnum].key[4] = buf[offs+3];
          KeyPadCalib[mfg_rnum].key[5] = buf[offs+4];
          KeyPadCalib[mfg_rnum].key[6] = buf[offs+5];
          KeyPadCalib[mfg_rnum].key[7] = buf[offs+6];
          KeyPadCalib[mfg_rnum].key[8] = buf[offs+7];
          KeyPadCalib[mfg_rnum].key[9] = buf[offs+8];
    
          KeyPadCalib[mfg_rnum].key[10] = buf[offs+9];      // "*"
          KeyPadCalib[mfg_rnum].key[0]  = buf[offs+10];     // "0"
          KeyPadCalib[mfg_rnum].key[11] = buf[offs+11];     // "#" 
   
          KeyPadCalib[mfg_rnum].bits_length = buf[offs+12];

          Save_KeyPad_Calib(mfg_rnum);
          calib_restore_succesful[mfg_rnum] = 1; // теперь можно пользоваться калибровками 
      }  
      break;
      case osdp_MFG_Command_ID_GetPollCounter:
          res = 1;
      break;  


      case osdp_MFG_Command_ID_Read_ConfigAP:
      {
           
           res = 1;
 
      }  
      break;  
      
      
      case osdp_MFG_Command_ID_Write_ConfigAP:
      {
         unsigned char iii = 0;
         unsigned short tmplng = 0;
         unsigned char tmptarget = 0;
         unsigned char tmprelay = 0;
         unsigned char tmptime = 0;
         unsigned char tmpbufindex;
         
          for (unsigned char iii = 0; iii < TARGETS_COUNT; iii++)
          {
            ConfigAP.Group[iii].Enable = 0;
            ConfigAP.Group[iii].Target = 0;
            ConfigAP.Group[iii].Relay  = 0;
            ConfigAP.Group[iii].Time   = 0;
          }  
         
         
           #define SIZE_HEADER_AND_VENDOR_AND_CMDID_AND_CRC (sizeof(THeaderRX) + 4+2)
           // по размеру определим и число записей и вообще их наличие
           tmplng = BYTES2WORD(buf[2],buf[3]);
           
           tmpbufindex = SIZE_HEADER_AND_VENDOR_AND_CMDID_AND_CRC - 2;
           
           if (tmplng > SIZE_HEADER_AND_VENDOR_AND_CMDID_AND_CRC) // 10 - это пустой пакет server_osdp_MFG с хедером и VendorID с CMD_ID
           {  
             while ((tmplng > (SIZE_HEADER_AND_VENDOR_AND_CMDID_AND_CRC + 3*iii)) && (iii < TARGETS_COUNT)) // 
             {
               tmptarget = buf[tmpbufindex + iii*3]; //
               tmprelay  = buf[tmpbufindex + iii*3 + 1]; // 
               tmptime   = buf[tmpbufindex + iii*3 + 2]; // 
             
               
               /// ПРОВЕРКИ 
               ///1
               if ( // >5 && <32       ||  >33
                    (
                     (tmptarget>TARGET_DOOR2)&&
                     (tmptarget<(READER_TARGET_NUMBER_ADD + TARGET_READER1))
                   ) ||
                     (tmptarget>READER_TARGET_NUMBER_ADD + TARGET_READER2)
                   )  
               {iii ++; continue;}
               ///2
               // >=2
               if (tmprelay >= RELAY_CHANNELS) {iii++;continue;}
             
               ///3

               ///if (tmptime > AP_MAX_TIME_PROTECT) {tmptime = AP_MAX_TIME_PROTECT;}
             
               
               switch (tmptarget)
               {
               case TARGET_SENS1: case TARGET_EXIT1: case TARGET_DOOR1:
               case TARGET_SENS2: case TARGET_EXIT2: case TARGET_DOOR2:
                 { 
                   ConfigAP.Group[tmptarget].Enable = 1;
                   ConfigAP.Group[tmptarget].Target = tmptarget;
                   ConfigAP.Group[tmptarget].Relay  = tmprelay;
                   ConfigAP.Group[tmptarget].Time   = tmptime;
                 }
               break;  
               case (TARGET_READER1+READER_TARGET_NUMBER_ADD): case (TARGET_READER2+READER_TARGET_NUMBER_ADD):
                 {
                   ConfigAP.Group[tmptarget-READER_TARGET_NUMBER_ADD].Enable = 1;
                   ConfigAP.Group[tmptarget-READER_TARGET_NUMBER_ADD].Target = tmptarget;
                   ConfigAP.Group[tmptarget-READER_TARGET_NUMBER_ADD].Relay  = tmprelay;
                   ConfigAP.Group[tmptarget-READER_TARGET_NUMBER_ADD].Time   = tmptime;
                 
                 }
               break;
               default:break;
               }// switch  
             
               iii++;
             }// while
           } // if  
           else // команда на сброс настроек
           {
             for (iii = 0 ; iii < TARGETS_COUNT; iii++)
             {
               ConfigAP.Group[iii].Enable = 0;
               ConfigAP.Group[iii].Target = 0;
               ConfigAP.Group[iii].Relay  = 0;
               ConfigAP.Group[iii].Time   = 0;
             }  
             
           }  
             
           // -------------------- SAVE ----------------------------------------
           Save_ConfigAP();           
           // ------------------------------------------------------------------
           
           res = 1;
 
      }  
      break;  
        
      
      
      default: res = 0; break;
    }  
    
    return res;

}// server_osdp_MFG

// ------------------------------------

// ------------ AES128 ----------------
void osdp_encrypt_data(BYTE* buf, WORD *buflng, BYTE type_encrypt)
{
	switch (type_encrypt) 
	{
	case CBC_MODE:
		
		HeaderRX.cmd_req = buf[5]; // save reply cmd
		
		if(*buflng < 9) // for messeges w/o encrypted data
		{
			*buflng = SEC_HEADER_LEN + (HeaderRX.sec_len - 2) + SEC_MAC_LEN + CRC16_LEN;
			
			buf[0] = SOM;
			buf[1] = HeaderRX.addr + REPLY_ADDICTION;
			buf[2] = LOBYTE(*buflng);
			buf[3] = HIBYTE(*buflng);	
			buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16 + CTRL_MASK_SCB; // add SCB bit 
			buf[5] = HeaderRX.sec_len; 
			buf[6] = SCS_16;
			
			if (HeaderRX.sec_len > 2)
			{
				memcpy(&buf[7], HeaderRX.sec_data, HeaderRX.sec_data_len); // (HeaderRX.sec_len - 2) - length of SEC_BLK_DATA
			}
			buf[7 + (HeaderRX.sec_len - 2)] = HeaderRX.cmd_req;						
			buf[8 + (HeaderRX.sec_len - 2)] = 0x80;	
			
			BYTE calc_mac[16];
			memset(calc_mac, 0, 16);
			memcpy(calc_mac, buf, 9); 
		
			AES_init_ctx_iv(&ctx, S_MAC2, C_MAC);
			AES_CBC_encrypt_buffer(&ctx, calc_mac, 16);		
			memcpy(R_MAC, ctx.Iv, 16);
	
			// inverse MAC for next decrypt
			for(BYTE i = 0 ; i < 16 ; i++) 
			{
				D_MAC[i] = ctx.Iv[i] ^ 0xFF;
			}
				
			memcpy(&buf[8 + (HeaderRX.sec_len - 2)], calc_mac, 4);		// rewrite 0x80, from buf [8....] 	
		}
		else
		{
			//------------------------ encrypt payload
			BYTE encrypted_payload[OSDP_AES128_MAX_LEN];
			BYTE encrypt_data_len = *buflng - DEF_HEADER_LEN - CRC16_LEN; // calc payloan len of non-encrypted data
			if(encrypt_data_len) 
			{
				BYTE msg_int_num = encrypt_data_len / 16;
				BYTE msg_mod_num = (*buflng - 1) % 16;
				memset(encrypted_payload, 0, OSDP_AES128_MAX_LEN);
				memcpy(encrypted_payload, &buf[DEF_HEADER_LEN], encrypt_data_len); 
				encrypted_payload[encrypt_data_len] = 0x80;
				BYTE payload_encrypted_len = (msg_int_num + 1) * 16;
				// Inverse MAC (but in datasheet there is no info about that)
				BYTE I_MAC[16];
				for (BYTE i = 0; i < 16; i++) 
				{
					I_MAC[i] = C_MAC[i] ^ 0xFF;
				}
				//-------------------
				AES_init_ctx_iv(&ctx, S_ENC, I_MAC);
				AES_CBC_encrypt_buffer(&ctx, encrypted_payload, (msg_int_num + 1) * 16);
				// ------------------------
				*buflng = SEC_HEADER_LEN + (HeaderRX.sec_len - 2) + ((msg_int_num + 1) * 16)  + SEC_MAC_LEN + CRC16_LEN;
				buf[0] = SOM;
				buf[1] = HeaderRX.addr + REPLY_ADDICTION;
				buf[2] = LOBYTE(*buflng);
				buf[3] = HIBYTE(*buflng);	
				buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16 + CTRL_MASK_SCB;    // add SCB bit 
				buf[5] = HeaderRX.sec_len; 
				buf[6] = SCS_18;				
				buf[7] = HeaderRX.cmd_req;
				memcpy(&buf[8], encrypted_payload, (msg_int_num + 1) * 16);
				
				// calc MAC
				encrypt_data_len = SEC_HEADER_LEN + (HeaderRX.sec_len - 2) + ((msg_int_num + 1) * 16);
			
				msg_int_num = (encrypt_data_len - 1) / 16;
				msg_mod_num = (encrypt_data_len - 1) % 16;
				BYTE calc_MAC[OSDP_AES128_MAX_LEN];
				
				memset(calc_MAC, 0, OSDP_AES128_MAX_LEN);
				memcpy(calc_MAC, buf, encrypt_data_len);  // with 0x80
				calc_MAC[encrypt_data_len] = 0x80;
				
				if ((msg_int_num >= 1) && (msg_mod_num > 0))
				{
					AES_init_ctx_iv(&ctx, S_MAC1, C_MAC);
					AES_CBC_encrypt_buffer(&ctx, calc_MAC, msg_int_num * 16);
					memcpy(C_MAC, ctx.Iv, 16);
					AES_init_ctx_iv(&ctx, S_MAC2, C_MAC);
					AES_CBC_encrypt_buffer(&ctx, &calc_MAC[msg_int_num * 16], 16);
					memcpy(R_MAC, ctx.Iv, 16);
				}
				else
				{
					AES_init_ctx_iv(&ctx, S_MAC2, C_MAC);
					AES_CBC_encrypt_buffer(&ctx, calc_MAC, 16);		
					memcpy(R_MAC, ctx.Iv, 16);
				}			
			    
				memcpy(&buf[8 + payload_encrypted_len], R_MAC, 4);
			}
			else
			{
				*buflng = SEC_HEADER_LEN + (HeaderRX.sec_len - 2) + SEC_MAC_LEN + CRC16_LEN;
			
				buf[0] = SOM;
				buf[1] = HeaderRX.addr + REPLY_ADDICTION;
				buf[2] = LOBYTE(*buflng);
				buf[3] = HIBYTE(*buflng);	
				buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16 + CTRL_MASK_SCB;  // add SCB bit 
				buf[5] = HeaderRX.sec_len; 
				buf[6] = SCS_18;
			
				if (HeaderRX.sec_len > 2)
				{
					memcpy(&buf[7], HeaderRX.sec_data, HeaderRX.sec_data_len);  // (HeaderRX.sec_len - 2) - length of SEC_BLK_DATA
				}
                                
				buf[7 + (HeaderRX.sec_len - 2)] = HeaderRX.cmd_req;						
				buf[8 + (HeaderRX.sec_len - 2)] = 0x80;	
			
				BYTE calc_mac[16];
				memset(calc_mac, 0, 16);
				memcpy(calc_mac, buf, 9); 
		
				AES_init_ctx_iv(&ctx, S_MAC2, C_MAC);
				AES_CBC_encrypt_buffer(&ctx, calc_mac, 16);		
				memcpy(R_MAC, ctx.Iv, 16);			
				
				memcpy(&buf[8 + (HeaderRX.sec_len - 2)], calc_mac, 4); 		// rewrite 0x80, from buf [8....] 	
			}
			
			for (BYTE i = 0; i < 16; i++) 
			{
				D_MAC[i] = ctx.Iv[i] ^ 0xFF;
			}

		}
		break;
	case ECB_MODE:

		break;		
	}
}


BYTE payload_len;
BYTE decrypted_payload[OSDP_AES128_MAX_LEN];
void osdp_decrypt_data(BYTE* buf, WORD *buflng, BYTE type_decrypt)
{
	
	switch (type_decrypt) 
	{
	case CBC_MODE:
		if (HeaderRX.sec_type == SCS_15)
		{
			// not needed
		}
		else if (HeaderRX.sec_type == SCS_17)
		{
			BYTE decrypt_data_len = *buflng - SEC_HEADER_LEN - CRC16_LEN - SEC_MAC_LEN - (HeaderRX.sec_len - 2);    // calc payloan len of encrypted data						
                        BYTE msg_int_num = decrypt_data_len / 16;
			
			memset(decrypted_payload, 0, OSDP_AES128_MAX_LEN);
			memcpy(decrypted_payload, &buf[SEC_HEADER_LEN], decrypt_data_len);      // with 0x80
                        			
			
			AES_init_ctx_iv(&ctx, S_ENC, D_MAC);
			AES_CBC_decrypt_buffer(&ctx, decrypted_payload, (msg_int_num + 1) * 16);

			// find padding
			payload_len = (msg_int_num + 1) * 16 - 1;
			for (; payload_len > 0; payload_len--)
			{
				if (decrypted_payload[payload_len] == 0x80) break;
			}
			//payload_len -= 1;
			*buflng = DEF_HEADER_LEN + payload_len + CRC16_LEN;
			buf[0] = SOM;
			buf[1] = HeaderRX.addr;
			buf[2] = LOBYTE(*buflng);
			buf[3] = HIBYTE(*buflng);
			buf[4] = (HeaderRX.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;  // discard SCB bit 
			buf[5] = HeaderRX.cmd;
			memcpy(&buf[6], decrypted_payload, payload_len);
		}
		break;
	case ECB_MODE:
		
		break;		
	}	
	
}


uint32_t calcCrc32(uint8_t* data, uint32_t len)
{
   uint32_t* pBuffer = (uint32_t*) data;
   uint32_t BufferLength = len/4;
   uint32_t index = 0;
   uint32_t res = 0;

   RCC->AHBENR  |= RCC_AHBENR_CRCEN;  
   
   CRC->CR |= CRC_CR_RESET; 

   for(index = 0; index < BufferLength; index++)
   {
     CRC->DR = pBuffer[index];
   }

   res = CRC->DR;
   RCC->AHBENR  &= ~RCC_AHBENR_CRCEN;  
   
   return res;
}

 
void Jump_To_App()
{
/*
    __disable_irq();

    
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;
*/

    HAL_RCC_DeInit();
    HAL_DeInit();
  
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;
    
    
    uint32_t  JumpAddress = 0;
    typedef void (*pFunction)(void);
    if(load_partition == 1)
    {
      JumpAddress = *(__IO uint32_t*)(SECTION_1_ADDRESS+4);
    }
    if(load_partition == 2)
    {
      JumpAddress = *(__IO uint32_t*)(SECTION_2_ADDRESS+4);
    }
    
    pFunction pJump_To_Application = (pFunction)JumpAddress;
    

    //__disable_irq();
    
    //---------------------------- remap vector table
    if(load_partition == 1)
       memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_1_ADDRESS, (COUNT_INTERRUPTS*4UL));
    if(load_partition == 2)
       memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_2_ADDRESS, (COUNT_INTERRUPTS*4UL));
    
   __HAL_RCC_WWDG_CLK_DISABLE();
   __HAL_RCC_SYSCFG_CLK_ENABLE();
   __HAL_SYSCFG_REMAPMEMORY_SRAM();
   //----------------------------- 
    if(load_partition == 1)
    {
      __set_MSP(*(__IO uint32_t*)(SECTION_1_ADDRESS));
    }
    if(load_partition == 2)
    {
      __set_MSP(*(__IO uint32_t*)(SECTION_2_ADDRESS));
    }

    pJump_To_Application();    
}



unsigned short fw_page_ptr = 0;
uint32_t vector_t_buf[4];

unsigned char isCorrectApp(unsigned char from_server) 
{
  
  uint32_t* read_crc;
   
  if(load_partition == 2)
  {
      read_crc =(uint32_t*)(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 4); 
      
      __NOP();
      
      calculated_crc = calcCrc32((uint8_t*)SECTION_2_ADDRESS,(SECTION_SIZE_OFFSET - 4));
      
      if(calculated_crc == *read_crc)
      {
        /*
        if(from_server)
        {
          Flash_Unlock(); 
          
          Flash_Erase_Page(SECTION_2_ADDRESS);
          Flash_Write(SECTION_2_ADDRESS,(unsigned char*)fw_page_buffer,2048);
          
          calculated_crc = calcCrc32((uint8_t*)SECTION_2_ADDRESS,(SECTION_SIZE_OFFSET - 4));
          unsigned long *last_fw_page = (unsigned long *)(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
          memcpy(fw_page_buffer, last_fw_page, 2048);
          memcpy(&fw_page_buffer[2044], (unsigned char*)&calculated_crc, 4);
          Flash_Erase_Page(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
          Flash_Write((SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048),(unsigned char*)fw_page_buffer,2048);
          Flash_Lock();
        }*/
        return 1;
      }
  }
    
  
  if(load_partition == 1)
  {
      read_crc =(uint32_t*)(SECTION_1_ADDRESS + SECTION_SIZE_OFFSET - 4); 
      
      __NOP();
      
      calculated_crc = calcCrc32((uint8_t*)SECTION_1_ADDRESS,(SECTION_SIZE_OFFSET - 4)); //    
      if(calculated_crc == *read_crc)
      {
        return 1;
      }
  }
    
  
  return 0;
  
  //////return 1;
}



void server_osdp_UPDPTR(BYTE* buf, WORD* buflng)
{
    unsigned short offs;
    
    memcpy((void*)&offs, (void*)&buf[buf_ptr + DEF_HEADER_LEN], 2); // DEF_LEN + "0xFF"
    Flash_Addr_Offset = ((unsigned long)offs) << 16;//0x08000000;
   
    server_osdp_ACK(buf, buflng);

    if (Flash_Addr_Offset < BOOTLOADER_START_ADDRESS)
    {
      Flash_Addr_Offset = BOOTLOADER_START_ADDRESS; 
    }  
    
    //------------------------------
    if(load_partition == 1)
    {
      Flash_Addr_Offset += SECTION_SIZE_OFFSET;
    }
    //------------------------------

}



void server_osdp_UPDDATA(BYTE* buf, WORD* buflng)
{
  
    unsigned short lng;
    unsigned short adr;
    
    memcpy((void*)&adr,(void*)&buf[buf_ptr + DEF_HEADER_LEN],2);
    memcpy((void*)&lng,(void*)&buf[buf_ptr + DEF_HEADER_LEN + 2],2);
    memcpy((void*)FlashBuf,(void*)&buf[buf_ptr + DEF_HEADER_LEN + 4],lng);

    __NOP();
    
    server_osdp_ACK(buf, buflng);
    


    if(load_partition == 1)
    {
     if(Flash_Addr_Offset+adr < 0x08013800)
     {
       if(adr < 0x30C0) // save vector table with shifting in buf
       {
           memcpy((void*)vector_t_buf, FlashBuf, 16);
           
           for(uint8_t i = 0; i < 4; i++)
           {
             if((vector_t_buf[i] != 0) && ((vector_t_buf[i] & 0xFF000000) != 0x20000000))
             {
               vector_t_buf[i] += SECTION_SIZE_OFFSET;
             }
           }
           memcpy(&fw_page_buffer[fw_page_ptr], (unsigned char*)vector_t_buf, 16);
           fw_page_ptr += 16;
       }
       else
       {
          memcpy(&fw_page_buffer[fw_page_ptr], FlashBuf, 16);
          fw_page_ptr += 16;
       }
       
       
       if ((Flash_Addr_Offset+adr)>=(SECTION_2_ADDRESS))
       {  
         Flash_Unlock(); 
         Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
         Flash_Lock();
       }              

     }
     else
     {
       if ((Flash_Addr_Offset+adr)>=(SECTION_2_ADDRESS))
       {  
         Flash_Unlock(); 
         Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
         Flash_Lock();
         section_was_loaded = 1;
       }
     }           
    }
    else
    if ((Flash_Addr_Offset+adr)>=(SECTION_1_ADDRESS))
    {  
     Flash_Unlock(); 
     Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
     Flash_Lock();
     section_was_loaded = 1;
    }
    //Flash_Addr_Offset +=lng;
    
    

}

BYTE server_osdp_JUMP_TO_APP()
{
    
    if(load_partition == 2)
    {
      load_partition = 1;
    }
    else if(load_partition == 1)
    {
      load_partition = 2;
    } 
    
    
    
    if (isCorrectApp(section_was_loaded)) 
    {
      Flash_Unlock(); 
      
      Flash_Erase_Page(LOAD_SECTION_ADDR);
      Flash_Write(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);

      Flash_Lock();
      
      //Jump_To_App();
      section_was_loaded = 0;
      return 1;
    }
    else
    {
      section_was_loaded = 0;
      return 0;
    }
}

void server_osdp_ERASE_SECTION()
{
    // ------------------------------------------------------------------
   // __disable_irq();
    __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF
    Stop_UARTS();
    // ------------------------------------------------------------------
    
    if(load_partition == 2)
    {
     Flash_Unlock(); 
     for (unsigned char pages=0; pages < 32; pages++)
     {
       Flash_Erase_Page(SECTION_1_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)pages);
     }       
     Flash_Lock();
    }
    if(load_partition == 1)
    {
     Flash_Unlock();
     for (unsigned char pages=0; pages < 32; pages++)
     {
       Flash_Erase_Page(SECTION_2_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)pages);
     }       
     Flash_Lock();            
    } 

    // ------------------------------------------------------------------
    InitWDT();
    ReInit_UARTS();
    //__enable_irq();
    // ------------------------------------------------------------------
}


void Stop_UARTS()
{
  USART3->CR1 = 0;
  USART4->CR1 = 0;

}

void ReInit_UARTS()
{
  ReInit_UART3(New_BaudRate);
  ReInit_UART4(New_BaudRate);
}   