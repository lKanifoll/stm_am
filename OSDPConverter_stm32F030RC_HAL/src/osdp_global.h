#ifndef __OSDP_GLOBAL_H__
#define __OSDP_GLOBAL_H__


#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

   
#include "user_types.h"   

   
#define READER_CHANNELS				2

	 
#ifdef LIFT_MOD
	 #define RELAY_CHANNELS			ICP_CON_COUNT*ICP_CON_OUT_COUNT + 2
#else
	 #define RELAY_CHANNELS			2 
#endif

#define DEVICE_REP_COUNT			10	 
#define SYSTEM_IN_COUNT				6
#define SYSTEM_RELAY_COUNT			2
#define ICP_CON_COUNT				3
#define ICP_CON_OUT_COUNT			16
#define ICP_CON_IN_COUNT			16	 
#define ICP_CON1_OUT_COUNT			ICP_CON_OUT_COUNT
#define ICP_CON1_IN_COUNT			ICP_CON_IN_COUNT
#define ICP_CON2_OUT_COUNT			ICP_CON1_OUT_COUNT
#define ICP_CON2_IN_COUNT			ICP_CON1_IN_COUNT
	 
#define MB_IN_START_REG				0x0020	 
#define MB_OUT_START_REG			0x0000	 
#define MB_RX_TIMEOUT				5000
#define MB_TX_TIMEOUT				305

   
#define SOM				0x53 // Start of Message
	 
#define QUANTTIME			100      
#define REPLY_ADDICTION			0x80 

#define CTRL_MASK_SQN			0x03
#define CTRL_MASK_CRC16			0x04
#define CTRL_MASK_SCB			0x08
	 
#define OSDP_BROADCAST_ADDR		0x7F

// ------------ NAK reasons ------------
#define NAK_REASON_BAD_CRC			0x01 // неправильная контрольная сумма в сообщении
#define NAK_REASON_CMD_BAD_LENGTH 		0x02 // неправильная длина команды
#define NAK_REASON_CMD_UNSUPPORTED 	 	0x03 // неизвестный номер команды или команда не поддерживается
#define NAK_REASON_CTRL_BAD_SQN		 	0x04 // неожиданный номер сообщения в управляющем байте
#define NAK_REASON_SEC_BLK_UNSUPPORTED  	0x05 // устройство не поддерживает сообщения с закодированными блоками
#define NAK_REASON_CRYPT_MISSED_START 	 	0x06 // Закодированное общение требует начало процесса общения
#define NAK_REASON_BIO_TYPE_UNSUPPORTED 	0x07 // BIO_TYPE не поддерживается
#define NAK_REASON_BIO_FORMAT_UNSUPPORTED 	0x08 // BIO_FORMAT не поддерживается
#define NAK_REASON_UNABLE_CMD				0x09 // Unable to process command record
// --------------------------------------



// Commands
#define osdp_POLL     0x60
#define osdp_ID       0x61 //  ID Report Request  Id type
#define osdp_CAP      0x62 //  PD Capabilities Request  Reply type
#define osdp_DIAG     0x63 //  Diagnostic Function Command  Request code
#define osdp_LSTAT    0x64 //  Local Status Report Request  None
#define osdp_ISTAT    0x65 //  Input Status Report Request  None
#define osdp_OSTAT    0x66 //  Output Status Report Request  None
#define osdp_RSTAT    0x67 //  Reader Status Report Request  None
#define osdp_OUT      0x68 //  Output Control Command  Output settings
#define osdp_LED      0x69 //  Reader Led Control Command  LED settings
#define osdp_BUZ      0x6A //  Reader Buzzer Control Command  Buzzer settings
#define osdp_TEXT     0x6B //  Text Output Command  Text settings
#define osdp_RMODE    0x6C //  … removed …
#define osdp_TDSET    0x6D //  Time and Date Command  Time and Date
#define osdp_COMSET   0x6E //  PD Communication Configuration Command  Com settings
#define osdp_DATA     0x6F //  Data Transfer Command  Raw Data
#define osdp_XMIT     0x70 //  … removed …
#define osdp_PROMPT   0x71 //  Set Automatic Reader Prompt Strings  Message string
#define osdp_SPE      0x72 //  … removed …
#define osdp_BIOREAD  0x73 //  Scan and Send Biometric Data  Requested Return
#define osdp_BIOMATCH 0x74 //  Scan and Match Biometric Template  Biometric Template
#define osdp_KEYSET   0x75 //  Encryption Key Set Command  Encryption Key
#define osdp_CHLNG    0x76 //  Challenge and Secure Session Initialization Rq.  Challenge Data
#define osdp_SCRYPT   0x77 //  Server Cryptogram  Encryption Data
#define osdp_CONT     0x79 //  Continue Sending Multi-Part Message  None
#define osdp_MFG      0x80 //  Manufacturer Specific Command  Any
#define osdp_SCDONE   0xA0 //  … removed …
#define osdp_XWR      0xA1 //  See appendix  Defined in Appendix E


// Replies
#define osdp_ACK      0x40 //  Command accepted, nothing else to report  None
#define osdp_NAK      0x41 //  Command not processed  Reason for rejecting command
#define osdp_PDID     0x45 //  PD ID Report  Report data
#define osdp_PDCAP    0x46 //  PD Capabilities Report  Report data
#define osdp_LSTATR   0x48 //  Local Status Report  Report data
#define osdp_ISTATR   0x49 //  Input Status Report  Report data
#define osdp_OSTATR   0x4A //  Output Status Report  Report data
#define osdp_RSTATR   0x4B //  Reader Status Report  Report data
#define osdp_RAW      0x50 //  Reader Data – Raw bit image of card data  Card data
#define osdp_FMT      0x51 //  Reader Data – Formatted character stream  Card data
#define osdp_PRES     0x52 //  … removed …
#define osdp_KEYPAD   0x53 //  Keypad Data  Keypad data
#define osdp_COM      0x54 //  PD Communications Configuration Report  Comm data
#define osdp_SCREP    0x55 //  … removed …
#define osdp_SPER     0x56 //  … removed …
#define osdp_BIOREADR 0x57 //  Biometric Data  Biometric data
#define osdp_FPMATCHR 0x58 //  Biometric Match Result  Result
#define osdp_CCRYPT   0x76 //  Client's ID, Random Number, and Cryptogram  Encryption Data
#define osdp_RMAC     0x78 //  Initial R-MAC  Encryption Data
#define osdp_MFGREP   0x90 //  Manufacturer Specific Reply  Any
#define osdp_BUSY     0x79 //  PD is Busy reply
#define osdp_XRD      0xB1 //  See appendix  Defined in Appendix E

   
#define osdp_UPDATE_FW_POINTER  0x09 // Update fw flash pointer
#define osdp_UPDATE_FW_DATA     0x0A
#define osdp_JUMP_TO_APP        0x02
#define osdp_ERASE_SECTION      0x06
#define osdp_VERSION            0x01

#define JUMP_TO_SECTION         0x01   
#define ERASE_SECTION           0x02

// Manufacturer Specific
#define osdp_MFG_Command_ID_Read_KeyCalib  0x01
#define osdp_MFG_Command_ID_Write_KeyCalib 0x02
#define osdp_MFG_Command_ID_GetPollCounter 0x03   
#define osdp_MFG_Command_ID_Read_ConfigAP  0x04
#define osdp_MFG_Command_ID_Write_ConfigAP 0x05


   
// User Defined Commands
#define CUSTOM_osdp_BOOTLOADER     0xEE
#define CUSTOM_osdp_SERIAL         0xED


// SEC_BLK_TYPE Assignment
#define SCS_11			0x11	// Begin new Secure Connection Sequence
#define SCS_12			0x12	// Secure Connection Sequence step 2
#define SCS_13			0x13	// Secure Connection Sequence step 3
#define SCS_14			0x14	// Secure Connection Sequence step 4
#define SCS_15   		0x15	// Secure Session msg. w. MAC, no Data Security (in)
#define SCS_16			0x16	// Secure Session msg. w. MAC, no Data Security	(out)
#define SCS_17   		0x17	// Secure Session msg. with MAC & Data Security	(in)
#define SCS_18			0x18	// Secure Session msg. with MAC & Data Security	(out)
   
// Security defs
#define CBC_MODE 1
#define ECB_MODE 2

	 
   
// -----------------------------------------------------------------------------
// osdp_OUT   
#define CTRL_CODE_NOP                    0x00
// сценарий 1   
#define CTRL_CODE_PERM_OFF_TIME_ABORT    0x01
#define CTRL_CODE_PERM_ON_TIME_ABORT     0x02
// сценарий 2   
#define CTRL_CODE_PERM_OFF_TIME_ALLOW    0x03
#define CTRL_CODE_PERM_ON_TIME_ALLOW     0x04
// сценарий 3   
#define CTRL_CODE_TEMP_ON_RESUME_PERM    0x05
#define CTRL_CODE_TEMP_OFF_RESUME_PERM   0x06   
   
// -------   
   
#define PERM_SETTINGS_OFF  0   
#define PERM_SETTINGS_ON   1   

   
   
// osdp_LED
#define LED_COLOR_OFF   0   
#define LED_COLOR_RED   1
#define LED_COLOR_GREEN 2
#define LED_COLOR_AMBER 3
#define LED_COLOR_BLUE  4   
   
// osdp_LED

#define TEMP_CONTROL_CODE_NOP        0   
#define TEMP_CONTROL_CODE_ONLY_PERM  1   
#define TEMP_CONTROL_CODE_TEMP_TIMER 2   
   
   
// osdp_BUZ
#define BUZ_NO_TONE      0
#define BUZ_OFF          1
#define BUZ_DEFAULT_TONE 2
   
   
typedef struct
{
  BYTE card[READER_CHANNELS];// появилась карта
  BYTE key_sequence[READER_CHANNELS];// 
  
  BYTE ai;
  
  BYTE tamper;
  BYTE tamper_state;

  BYTE relay;
  BYTE relay_onoff[RELAY_CHANNELS];
  
  BYTE power;
  BYTE power_state;
  BYTE power_off_was_send;
  BYTE power_on_was_send;  
  
  
}TPolling_Reason;  

extern TPolling_Reason Polling_Reason;
   
typedef struct
{
	BYTE addr;
	BYTE dev_out_count_end;
	BYTE dev_in_count_end;
	WORD out_status;
	BYTE offline;
} TEXTDEVConfig;
   
extern TEXTDEVConfig icp_con_IO[ICP_CON_COUNT];

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif