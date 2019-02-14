#ifndef __OSDP_CLIENT_H__
#define __OSDP_CLIENT_H__

#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */



#include "user_types.h"






	    WORD client_osdp_POLL(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_ID(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_CAP(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_LSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_ISTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_OSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_RSTAT(BYTE Addr, BYTE CTRL, BYTE* anRegValues);
	    WORD client_osdp_LED(BYTE Addr, BYTE CTRL, BYTE Reader_Num, BYTE LED_Num, BYTE  Temp_mode, BYTE Temp_ON_time, BYTE Temp_OFF_time, BYTE Temp_ON_color, BYTE Temp_OFF_color, WORD Temp_timer, BYTE Perm_mode, BYTE Perm_ON_time, BYTE Perm_OFF_time, BYTE Perm_ON_color, BYTE Perm_OFF_color, BYTE* anRegValues);
            WORD client_osdp_BUZ(BYTE Addr, BYTE CTRL, BYTE Reader_Num, BYTE Tone, BYTE ON_time, BYTE OFF_time, BYTE count, BYTE* anRegValues);
	    WORD client_osdp_TDSET(BYTE Addr, BYTE CTRL, WORD year, BYTE month, BYTE day, BYTE hour, BYTE minute, BYTE second, BYTE* anRegValues);
	    WORD client_osdp_COMSET(BYTE Addr, BYTE CTRL, BYTE new_Addr, DWORD new_baudrate, BYTE* anRegValues);

   

#ifdef __cplusplus
}
#endif /* __cplusplus */


#endif