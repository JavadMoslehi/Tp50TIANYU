#ifndef __LIB_COM_H__
#define __LIB_COM_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


extern int Lib_ComOpen(unsigned char ucPort, char *pscComPara);
extern int Lib_ComClose(unsigned char ucPort);
extern int Lib_ComReset(unsigned char ucPort);
extern int Lib_ComSend(unsigned char ucPort, unsigned char *pucSendData, unsigned long ulSendLen);
extern int Lib_ComRecv(unsigned char ucPort, unsigned char *pucRecvData, unsigned long ulMaxLen, unsigned long *pulRecvLen, unsigned long ulWaitMs);

#endif
