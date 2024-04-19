#ifndef __LIB_PRINT_H__
#define __LIB_PRINT_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"

// Maximum printing density level
#define PT_PRINT_GRADE_MAX              5

extern int Lib_PrnParaDefaultInit(void);
extern void Lib_PrnSetSpace(unsigned char ucSpace);
extern int Lib_PrnSetFont(unsigned char ucFont , unsigned char ucZoomH, unsigned char ucZoomZ);
extern int Lib_PrnGetFont(unsigned char *pucFont , unsigned char *pucZoomH, unsigned char *pucZoomZ);
extern int Lib_PrnStr(unsigned char *fmt, ...);
extern int Lib_PrnStrEx(unsigned char mode, char *prnBuf, unsigned short prnLen);
extern int Lib_PrnBmp(unsigned char *pucLogo);
extern int Lib_PrnEsig(unsigned char *pucEsig);
extern int Lib_PrnOpen (void);
extern int Lib_PrnClose(void);
extern int Lib_PrnCheckStatus(void);
extern void Lib_PrnSetGrade(unsigned char ucGrade);
extern int Lib_PrnBmpEx(unsigned short usStartX, unsigned char *pucLogo);
extern int Lib_PrnXCode(unsigned short usStartX, char *prnBuf, unsigned short usXSize, unsigned short usYSize, unsigned char *pucLogo);
extern int Lib_PrnGetStrWidth(char *prnBuf, unsigned short prnLen, unsigned char ucFont , unsigned char ucZoomH);
extern void Lib_PrnSetForwardDistance(unsigned short usPaperLen);


#endif
