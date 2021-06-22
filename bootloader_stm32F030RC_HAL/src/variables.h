#ifndef __VARIABLES_H__
#define __VARIABLES_H__


#define CPU_F               48000000

// RUBEZH https://regauth.standards.ieee.org/standards-ra-web/pub/view.html
//#define VENDOR 0x0040F413 
#define VENDOR 0x0013F440

#define MODEL_NUMBER  0x65

// Version 1 - test version
// Version 2 - old worked version with updating via bootloader
// Version 3 - add updating via main app (in progress)

#define MODEL_VERSION 0x03 // версия платы

//#define SERIAL_NUMBER 0x00000001


#define PROGRAM_VERSION_MAJOR 0x00
#define PROGRAM_VERSION_MINOR 0x0B
#define PROGRAM_VERSION_BUILD 0x01


#define PROTOCOL_VERSION 0x00000001


#endif