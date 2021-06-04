#ifndef __VARIABLES_H__
#define __VARIABLES_H__

#define STR__(x) #x
#define STR(x) STR__(x)

#define CPU_F               48000000

// RUBEZH https://regauth.standards.ieee.org/standards-ra-web/pub/view.html
//#define VENDOR 0x0040F413
#define VENDOR 0x0013F440

#define MODEL_NUMBER  1
#define MODEL_VERSION 2 // версия платы


#define PROGRAM_VERSION_MAJOR 0
#define PROGRAM_VERSION_MINOR 36 // 36
#define PROGRAM_VERSION_BUILD 4


#define PROGRAM_STRING "MODEL_NUMBER=" STR(MODEL_NUMBER) "; MODEL_VERSION=" STR(MODEL_VERSION) "; SW_VER=" STR(PROGRAM_VERSION_MAJOR) "." STR(PROGRAM_VERSION_MINOR) "." STR(PROGRAM_VERSION_BUILD) ";"

#define PROTOCOL_VERSION 0x00000001






#endif
