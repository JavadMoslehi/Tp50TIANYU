#ifndef __LIB_PINPAD_H__
#define __LIB_PINPAD_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"


extern int Lib_PciWriteKey(unsigned char ucKeyId, unsigned char ucKeyLen, unsigned char *pucKey, unsigned char ucMKeyId, unsigned char* pucCheckValue);
extern int Lib_PciGetPin(unsigned char ucPinKeyId, unsigned char ucMinLen, unsigned char ucMaxLen, unsigned char *pucCardNo, unsigned char ucMode, unsigned char *pucPinBlock, unsigned char ucMark, unsigned char *pucMoney);
extern int Lib_PciGetMac(unsigned char ucMacKeyId, unsigned short usInLen, unsigned char *pucInData, unsigned char *pucMacOut, unsigned char ucMode);
extern int Lib_PciGetDes(unsigned char ucDesKeyId, unsigned short usInLen, unsigned char *pucInData, unsigned char *pucOutData, unsigned char ucMode);
extern int Lib_PciAlgDes(unsigned char ucKeyId, unsigned char* pucIv, unsigned char *pucInData, unsigned short usInLen, unsigned char *pucOutData, unsigned char ucMode);
extern int Lib_PciAlgAes(unsigned char ucKeyId, unsigned char* pucIv, unsigned char *pucInData, unsigned short usInLen, unsigned char *pucOutData, unsigned char ucMode);
extern int Lib_PciWriteKeyExt(unsigned char ucKeyId, unsigned char ucKeyLen, unsigned char *pucKey, unsigned char ucMKeyId, unsigned char* pucCheckValue, unsigned char ucCVLen);


#endif
