#ifndef __LIB_VOICE_H__
#define __LIB_VOICE_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


extern int Lib_VoiceInit(void);
extern int Lib_VoicePlay(unsigned char ucIndex);
extern int Lib_VoiceAmount(unsigned char *pucbuf);



#endif
