// --------------------------------------------------------------------------------
//                          OSDP Client
// ------------------------------------------------------------------------------
#include "osdp_client.h"
#include "osdp_crc16.h"
#include "osdp_global.h"

#include "system.h"


#define	ERR_OK        0   // OK
#define	ERR_TIMEOUT   1   // TIMEOUT
#define	ERR_INV_RESP  2   // Invalid Response
#define	ERR_CRC       3   // CRC Error
#define	ERR_WR_PORT   8   // Write Comm Error
#define	ERR_RD_PORT   9   // Read Comm Error
#define	ERR_NOT_INT   10  // Open Comm error






#define COUNT_OF_REPEAT 1// повторять не будем


// stat
DWORD client_osdp_tx  = 0;
DWORD client_osdp_rx  = 0;


#define MAX_QUERY_ARRAY_SIZE 256
BYTE abyQuery[MAX_QUERY_ARRAY_SIZE];

		
// predefinitions		
        WORD SendGetPack(BYTE* buf,WORD* lng);// послать бинарную область и получить ответ

		WORD client_osdp_simple_concept_command(BYTE cmd, BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	   




BYTE OSDP_ADDR=0;
BYTE SQN=0;




// -------------------------------------------------------------------------------
//                           SENDGETPACK
// -------------------------------------------------------------------------------
WORD SendGetPack(BYTE* buf,WORD* lng)  // послать бинарную область и получить ответ
{
WORD crc16;
DWORD dw;
WORD result = ERR_NOT_INT;    
BYTE buf_ptr = 0;


        // формирование контрольной суммы
        crc16 = Calc_CRC16_OSDP(buf,*lng-2);
        buf[*lng-2] = LOBYTE(crc16);
        buf[*lng-1] = HIBYTE(crc16);
      
        client_osdp_tx++;
        
        // Запись в порт
		/////   // Запись буфера в порт

 		// по стандарту 
  	    //The transmitting device shall drive the line to a marking state for a minimum of 1 character time 
        // before starting to send the first character of a message. (This can be achieved by sending a character 
        // with all bits set to '1'.)
		
		// UDR = 0xFF;// пошлем в порт все 11111111
		for (WORD iii = 0; iii < *lng; iii++)
        {
	    //  UDR =buf[iii];
        }
        // подготовка ответа
        *lng = 0;
        // Ожидание начала ответа
        result = ERR_TIMEOUT;
        dw = GetTickCount();

		//SetCommTimeouts(m_com.fhandle,cto_rx);
        /*  
		  while (m_com.InQueCount()=0) and (not m_terminated) and ((GetTickCount()-dw)<m_lTimeOut) do sleep(1);
                if (m_com.InQueCount()<>0)
                then begin
                     // чтение пакета - конец пакета определяет драйвер по времени между байтами
                     lng:=m_com.Read(buf,512);// обычно так делать нельзя, но зачем тогда ReadIntervalTimeout
                     end;
        */

          if (*lng>=7)
	  {
            result = ERR_CRC;

	    buf_ptr = 0;
	    while (buf[buf_ptr] == 0xFF)
            {
              if (buf_ptr == 0xFF) break;
              buf_ptr++;
          }


		  
          crc16 = (buf[*lng-1] << 8) || buf[*lng-2];
         
          if (crc16 == Calc_CRC16_OSDP(&buf[buf_ptr],*lng-2))
          {
            *lng = *lng-2;
            result = ERR_OK;
            client_osdp_rx++;
		  }
		}// if lng
		
		return result;
		
}// end func
// -------------------------------------------------------------------------------



// -------------------------------------------------------------------------------
//                                 simple concept
// -------------------------------------------------------------------------------
WORD client_osdp_simple_concept_command(BYTE cmd, BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
WORD nReplyLength;
BYTE iRetry = 0;
WORD QUERY_LENGHT;
WORD iii;
WORD result;

        QUERY_LENGHT = 0x08;

        result = ERR_INV_RESP;
 
        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = cmd;

          result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
		    if ((abyQuery[0] != SOM) ||(abyQuery[1] != (Addr+REPLY_ADDICTION)))
            { result = ERR_INV_RESP;  return result;}
			else
			{	
	          nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

              for (iii = 0; iii < nReplyLength; iii++)
	          {
                anRegValues[iii] = abyQuery[iii];
			  }

			}// else          
		  }// if (result=ERR_OK)
	       iRetry++;
	    }// while
	return result;	
}
// -----------------------------------------------------------------------------






// -------------------------------------------------------------------------------
//                                 POLL
// -------------------------------------------------------------------------------
WORD client_osdp_POLL(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
BYTE CMD;
WORD result;

    CMD = osdp_POLL;

	result = client_osdp_simple_concept_command(CMD, Addr, CTRL, anRegValues);
 
	return result;	
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                           ID
// -----------------------------------------------------------------------------
WORD client_osdp_ID(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
WORD  nReplyLength;
DWORD iRetry = 0;
WORD  QUERY_LENGHT;
BYTE  CMD;
WORD  iii;
WORD result;

		QUERY_LENGHT = 0x09;
        CMD = osdp_ID;

        result = ERR_INV_RESP;


        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

            //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = CMD;
            abyQuery[6] = 0;

            result = SendGetPack(abyQuery,&QUERY_LENGHT);

            if (result == ERR_OK) 
			{	
			  if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
              { result = ERR_INV_RESP; return result;}
			  else 
			  {
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii = 0; iii < nReplyLength; iii++)
	            {
                     anRegValues[iii] = abyQuery[iii];
				}

			  }// else
	   	    }// if (result=ERR_OK)
	     	iRetry++;
	    }// while
		 
	return result;	 
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                              CAP
// -----------------------------------------------------------------------------
WORD client_osdp_CAP(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
WORD nReplyLength;
DWORD iRetry = 0;
WORD QUERY_LENGHT;
BYTE CMD;
WORD iii;
WORD result;

        QUERY_LENGHT = 9;
        CMD = osdp_CAP;

        result = ERR_INV_RESP;

        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = CMD;
	        abyQuery[6] = 0;

            result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
			if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
            {result = ERR_INV_RESP; return result;}
			else
		    {
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii= 0; iii < nReplyLength; iii++)
	            {
                    anRegValues[iii] = abyQuery[iii];
				}

			}// else
		  }// if (result=ERR_OK)
	     	 iRetry++;
	    }// while
        
        return result;
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                                   LSTAT
// -----------------------------------------------------------------------------
WORD client_osdp_LSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
BYTE CMD;
WORD result;

    CMD = osdp_LSTAT;
		
	result = client_osdp_simple_concept_command(CMD, Addr, CTRL, anRegValues);
 
	return result;	
}

// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                              ISTAT
// -----------------------------------------------------------------------------
WORD client_osdp_ISTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
BYTE CMD;
WORD result;

    CMD = osdp_ISTAT;

	result = client_osdp_simple_concept_command(CMD, Addr, CTRL, anRegValues);
 
	return result;	
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                                 OSTAT
// -----------------------------------------------------------------------------
WORD client_osdp_OSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
BYTE CMD;
WORD result;

    CMD = osdp_OSTAT;

    result = client_osdp_simple_concept_command(CMD, Addr, CTRL, anRegValues);
 
    return result;		
    
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
//                                     RSTAT
// -----------------------------------------------------------------------------
WORD client_osdp_RSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues)
{
BYTE CMD;
WORD result;

    CMD = osdp_RSTAT;

	result = client_osdp_simple_concept_command(CMD, Addr, CTRL, anRegValues);
 
	return result;		
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
//                                  LED
// -----------------------------------------------------------------------------
WORD client_osdp_LED(BYTE Addr, BYTE CTRL, BYTE Reader_Num, BYTE LED_Num, BYTE Temp_mode, BYTE Temp_ON_time, BYTE Temp_OFF_time, BYTE Temp_ON_color, BYTE Temp_OFF_color, WORD Temp_timer, BYTE Perm_mode, BYTE Perm_ON_time, BYTE Perm_OFF_time, BYTE Perm_ON_color, BYTE Perm_OFF_color, BYTE* anRegValues)
{
WORD nReplyLength;
DWORD iRetry = 0;
WORD QUERY_LENGHT;
BYTE CMD;
WORD iii;	
WORD result;

        QUERY_LENGHT = 0x16;
        CMD = osdp_LED;

        result = ERR_INV_RESP;

        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	      abyQuery[0] = SOM;
	      abyQuery[1] = Addr;
	      abyQuery[2] = LOBYTE(QUERY_LENGHT);
	      abyQuery[3] = HIBYTE(QUERY_LENGHT);
	      abyQuery[4] = CTRL;
	      abyQuery[5] = CMD;
          abyQuery[6] = Reader_Num;
          abyQuery[7] = LED_Num;
          abyQuery[8] = Temp_mode;
          abyQuery[9] = Temp_ON_time;
          abyQuery[10] = Temp_OFF_time;
          abyQuery[11] = Temp_ON_color;
          abyQuery[12] = Temp_OFF_color;
          abyQuery[13] = LOBYTE(Temp_timer);
          abyQuery[14] = HIBYTE(Temp_timer);
          abyQuery[15] = Perm_mode;
          abyQuery[16] = Perm_ON_time;
          abyQuery[17] = Perm_OFF_time;
          abyQuery[18] = Perm_ON_color;
          abyQuery[19] = Perm_OFF_color;




          result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
		    if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
		    {result = ERR_INV_RESP; return result;}
			else 
			{	
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii = 0; iii<nReplyLength; iii++)
	            {
                     anRegValues[iii] = abyQuery[iii];
				}

			}// else          
		  }// if (result=ERR_OK)
	       iRetry++;
	    }// while
        
	return result;	
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                                  BUZ
// -----------------------------------------------------------------------------
WORD client_osdp_BUZ(BYTE Addr, BYTE CTRL, BYTE Reader_Num, BYTE Tone, BYTE ON_time, BYTE OFF_time, BYTE count, BYTE* anRegValues)
{
WORD nReplyLength;
DWORD iRetry = 0;
WORD QUERY_LENGHT;
BYTE CMD;
WORD iii;	
WORD result;

        QUERY_LENGHT = 0x0D;
        CMD = osdp_BUZ;

        result = ERR_INV_RESP;
        
        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = CMD;
	        abyQuery[6] = Reader_Num;
	        abyQuery[7] = Tone;
	        abyQuery[8] = ON_time;
	        abyQuery[9] = OFF_time;
	        abyQuery[10] = count;

          result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
		    if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
		    {result = ERR_INV_RESP; return result;}
			else 
			{	
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii = 0; iii<nReplyLength; iii++)
	            {
                     anRegValues[iii] = abyQuery[iii];
				}

			}// else          
		  }// if (result=ERR_OK)
	       iRetry++;
	    }// while
	return result;	
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                               TDSET 
// -----------------------------------------------------------------------------
WORD client_osdp_TDSET(BYTE Addr, BYTE CTRL, WORD year, BYTE month, BYTE day, BYTE hour, BYTE minute, BYTE second, BYTE* anRegValues)
{
WORD nReplyLength;
DWORD iRetry = 0;
WORD QUERY_LENGHT;
BYTE CMD;
WORD iii;	
WORD result;

        QUERY_LENGHT = 0x0F;
        CMD = osdp_TDSET;

        result = ERR_INV_RESP;

        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = CMD;
	        abyQuery[6] = LOBYTE(year);
	        abyQuery[7] = HIBYTE(year);
	        abyQuery[8] = month;
	        abyQuery[9] = day;
	        abyQuery[10] = hour;
	        abyQuery[11] = minute;
	        abyQuery[12] = second;

          result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
		    if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
		    {result = ERR_INV_RESP; return result;}
			else 
			{	
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii = 0; iii<nReplyLength; iii++)
	            {
                     anRegValues[iii] = abyQuery[iii];
				}

			}// else          
		  }// if (result=ERR_OK)
	       iRetry++;
	    }// while
	return result;	
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
//                               COMSET
// -----------------------------------------------------------------------------
WORD client_osdp_COMSET(BYTE Addr, BYTE CTRL, BYTE new_Addr, DWORD new_baudrate, BYTE* anRegValues)
{
WORD nReplyLength;
DWORD iRetry = 0;
WORD QUERY_LENGHT;
BYTE CMD;
WORD iii;	
WORD result;

        QUERY_LENGHT = 0x0D;
        CMD = osdp_COMSET;

        result = ERR_INV_RESP;

        while ((iRetry < COUNT_OF_REPEAT) && (ERR_OK != result))
        {

          //osdp message
	        abyQuery[0] = SOM;
	        abyQuery[1] = Addr;
	        abyQuery[2] = LOBYTE(QUERY_LENGHT);
	        abyQuery[3] = HIBYTE(QUERY_LENGHT);
	        abyQuery[4] = CTRL;
	        abyQuery[5] = CMD;
	        abyQuery[6] = new_Addr;
	        abyQuery[7] =  (new_baudrate & 0x000000FF);
	        abyQuery[8] =  (new_baudrate & 0x0000FF00) >> 8;
	        abyQuery[9] =  (new_baudrate & 0x00FF0000) >> 16;
	        abyQuery[10] = (new_baudrate & 0xFF000000) >> 24 ;

          result = SendGetPack(abyQuery,&QUERY_LENGHT);

          if (result == ERR_OK)
          {
		    if ((abyQuery[0] != SOM) || (abyQuery[1] != (Addr+REPLY_ADDICTION)))
		    {result = ERR_INV_RESP; return result;}
			else 
			{	
	            nReplyLength = ((abyQuery[3] << 8) + abyQuery[2]);

                for (iii = 0; iii<nReplyLength; iii++)
	            {
                     anRegValues[iii] = abyQuery[iii];
				}

			}// else          
		  }// if (result=ERR_OK)
	       iRetry++;
	    }// while
	return result;	
}
// -----------------------------------------------------------------------------



