#include "eeprom.h"
#include "25LC1024.h"
#include "spi.h"
#include "osdp_crc16.h"

// 6 - Wiegand-48 и ниже
#define MAX_CARD_NUMBER_BYTES_COUNT 6

#define MAX_CARD_COUNT 1000UL

#pragma pack(push,1) 
typedef struct 
{
  unsigned char card[MAX_CARD_NUMBER_BYTES_COUNT];
  unsigned short crc16;
}TEEPROM_CARD_RECORD;
#pragma pack(pop)



/////////////////////////TEEPROM_CARD_RECORD EEPROM_Card_Record[MAX_CARD_COUNT];






















