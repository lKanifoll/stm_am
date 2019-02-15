#include "crc32.h"

unsigned long revU32(unsigned long d) 
{
    unsigned long r = 0;
    for(unsigned char i = 0; i < 32; ++i) {
        r <<= 1;
        r |= (d & 0x01);
        d >>= 1;
    }
    return r;
}

unsigned long CRC_Init() 
{
    return 0xFFFFFFFF;
}

unsigned long CRC_Add_Byte(unsigned long crc, unsigned char b) 
{
    for(unsigned char pos = 0x01; pos; pos <<= 1) {
        unsigned long msb = crc & 0x80000000;
        if(b & pos) msb ^= 0x80000000;

        if(msb) crc = (crc << 1) ^ 0x4C11DB7;
        else    crc = (crc << 1);
    }
    return crc;
}

unsigned long CRC_Add(unsigned long crc, unsigned char const* data, unsigned short dataLen) 
{
    for(; dataLen > 0; ++data, --dataLen) {
        crc = CRC_Add_Byte(crc, *data);
    }
    return crc;
}

unsigned long CRC_Result(unsigned long crc) 
{
    return (revU32(crc) ^ 0xFFFFFFFF);
}
