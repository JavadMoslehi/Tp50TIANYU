#ifndef __LIB_USB_H__
#define __LIB_USB_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


extern int SDK_UsbDeviceOpen(unsigned char ucPort);
extern int SDK_UsbDeviceClose(unsigned char ucPort);
extern int SDK_UsbDeviceReset(unsigned char ucPort);
extern int SDK_UsbDeviceSend(unsigned char ucPort, unsigned char *pucSendData, unsigned long ulSendLen);
extern int SDK_UsbDeviceRecv(unsigned char ucPort, unsigned char *pucRecvData, unsigned long ulMaxLen, unsigned long *pulRecvLen, unsigned long ulWaitMs);

#endif
