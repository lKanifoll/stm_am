// --------------------------------------------------------------
//                          bootloader_app.h   
// --------------------------------------------------------------
#ifndef __BOOTLOADER_APP_H__
#define __BOOTLOADER_APP_H__

// ------------------ MODES ------------------------
#define MODE_NORMAL                             0x00
#define MODE_FORCIBLY                           0x01
#define MODE_BOOTLOADER_WORK                    0x02
#define MODE_WAITING_UPDATE_BOOTLOADER          0x03
#define MODE_WAITING_UPDATE_FIRMWARE            0x04
// -------------------------------------------------


#define START_OF_MESSAGE                0x53

#define NACK_REASON_CRC                 0x01
#define NACK_REASON_UNKNOWN_CMD         0x03

#define LOAD_SECTION_ADDR               0x08030000
#define BOOTLOADER_START_ADDRESS        0x08000000

extern volatile unsigned long load_partition;

extern unsigned char bootloader_mode;

extern unsigned char g_bootloader_error;

extern unsigned long Flash_Addr_Offset;

void Jump_To_App(void);

void Process_Bootloader(unsigned char* buf, unsigned short* buflng);
void Jump5sec(void);

void Ack(unsigned char* buf, unsigned short* buflng, unsigned char addr);
void Nack(unsigned char* buf, unsigned short* buflng, unsigned char addr, unsigned char reason);

#endif