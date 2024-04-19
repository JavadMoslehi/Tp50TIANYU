#ifndef __LIB_CAMERA_H__
#define __LIB_CAMERA_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"

#define CAM_LED_ENABLE                  (1)
#define CAM_LED_DISABLE                 (0)

extern int Lib_CamInit(void);
extern int Lib_CamOpen(void);
extern int Lib_CamClose(void);
extern int Lib_CamGetResult(unsigned char *pucBuf, unsigned short usMaxLen);
extern void Lib_CamDisp(unsigned char enable);
extern void Lib_CamLed(unsigned char ucMode);

#endif
