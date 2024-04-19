#ifndef __LIB_TOUCH_H__
#define __LIB_TOUCH_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


extern int Lib_TsOpen (void);
extern int Lib_TsClose (void);
extern int Lib_TsScrCheck (unsigned short *pusX, unsigned short *pusY);
extern int Lib_TsGetESignData(unsigned char *pucOut, char *pscFeatureCode, int iTimeout);
extern int Lib_TsCalibrate(void);





#endif
