#ifndef __SDK_CHARCONVERT_H__
#define __SDK_CHARCONVERT_H__

//-----------------------------------------------------------------------------
//CharConvert API Define
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// method: SdkAsc2Bcd
// brief:      	Asc2Bcd
// param[in]: pcAsc      :ASC string Buffer
// param[in]: pucBcd      :BCD Buffer
// param[in]:  usLen,  the ASC string  length
// param[out]: pucBcd      :Output BCD
// retval:  :  >0 success, the result;   <0  fail
// remarks:
//-----------------------------------------------------------------------------
short Lib_Asc2Bcd(char *pcAsc, unsigned char *pucBcd, unsigned short usLen);


//-----------------------------------------------------------------------------
// method: SdkBcd2Asc
// brief:      	Bcd2Asc
// param[in]: pucBcd      :BCD Buffer
// param[in]: pcAsc      :ASC string Buffer
// param[in]:  usLen,  the BCD length
// param[out]: pcAsc      :Output ASC string
// retval:  :  >0 success, the result;   <0  fail
// remarks:
//-----------------------------------------------------------------------------
short Lib_Bcd2Asc(unsigned char *pucBcd, char *pcAsc, unsigned short usLen);


//-----------------------------------------------------------------------------
// method: SdkBcd2Int
// brief:      	Bcd2Int
// param[in]: pucBcd      :BCD Buffer
// param[in]:  ucBcdLen,  the BCD length
// retval:  :  >0 success, the result;   <0  fail
// remarks:
//-----------------------------------------------------------------------------
int Lib_Bcd2Int(unsigned char *pucBcd, unsigned char ucBcdLen);


//-----------------------------------------------------------------------------
// method: SdkInt2Bcd
// brief:      	Int2Bcd
// param[in]: uiNum ,input int number
// param[in]: pucBcd      :BCD Buffer
// param[in]:  ucBcdLen,  the BCD length
// param[out]: pucBcd      :output BCD
// retval:  : 0 : success,< 0 : fail
// remarks:
//-----------------------------------------------------------------------------
short Lib_Int2Bcd(unsigned int uiNum, unsigned char *pucBcd, unsigned char ucBcdLen);


//-----------------------------------------------------------------------------
// method: SdkHextoStr
// brief:      	HextoStr
// param[in]: src ,input source string
// param[in]: dst      :the destination string
// param[in]:  Src_Len,  the source string length
// param[out]:  dst   :ouput destination string
// retval:  : void
// remarks:
//-----------------------------------------------------------------------------
void Lib_HextoStr(unsigned char *src, unsigned char *dst, unsigned char Src_Len);


//-----------------------------------------------------------------------------
// method: SdkAscNum2bcd
// brief:      	AscNum2bcdl
// param[in]: pucHex ,input hex buffer
// param[in]: pucBcd      :bcd data Buffer
// param[in]:  ucHexLen, hex Length
// param[in]:  pucBcdLen, bcd data  Length buffer
// param[in]:  ucAdd, fill data
// param[out]: pucBcd      :bcd data
// param[out]:  pucBcdLen, bcd data  Length
// retval:  :void
// remarks:
//-----------------------------------------------------------------------------
void Lib_AscNum2bcd(unsigned char *pucHex, unsigned char *pucBcd, unsigned char ucHexLen, unsigned char *pucBcdLen, unsigned char ucAdd);


//-----------------------------------------------------------------------------
// method: SdkGetCrc16
// brief:      	GetCrc16
// param[in]: pucBuf ,input buffer
// param[in]: ulLen      :the length of  data Buffer
// retval:  : crc16
// remarks:
//-----------------------------------------------------------------------------
unsigned short Lib_GetCrc16(unsigned char *pucBuf, unsigned long ulLen);

int Lib_GetStrSignOffset(unsigned char *pText, unsigned short TextLen , unsigned short MaxWidth, unsigned short FontTextEn, unsigned char ucZoomH);

#endif

