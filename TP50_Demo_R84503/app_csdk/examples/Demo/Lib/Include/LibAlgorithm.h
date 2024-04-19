#ifndef __LIB_ALGORITHM_H__
#define __LIB_ALGORITHM_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "LibTypedef.h"

// 加密参数定义
#define SINGLE_KEY		0x00
#define DOUBLE_KEY		0x01
#define TRIPLE_KEY		0x02

#define ENCRYPTION		0x00
#define DECRYPTION		0x04

#define MODE_ECB		0x00
#define MODE_CBC		0x08

//-----------------------------------------------------------------------------
// 名称：Lib_Des
// 功能：计算8字节的des加解密运算
// 参数：pucInput[in]	8字节的输入数据
//		 pucOutput[out]	8字节的输出数据
//		 pucDeskey[in]	8字节des密钥
//		 ucMode[in]	0     加密
//		 				非零  解密
// 返回：
// 说明：
//-----------------------------------------------------------------------------
extern void Lib_Des(unsigned char *pucInput, unsigned char *pucOutput, unsigned char *pucDeskey, unsigned char ucMode);

//-----------------------------------------------------------------------------
// 名称：Lib_Hash
// 功能：对任一长度的输入数据，输出20字节的hash结果
// 参数：pucDataIn[in]	输入数据缓冲区指针
// 		 ulDataInLen[in]	输入数据长度（以字节为单位）
// 		 pucDataOut[out]	输出数据缓冲区指针
// 返回：
// 说明：
//-----------------------------------------------------------------------------
extern void Lib_Hash(unsigned char *pucDataIn, unsigned long ulDataInLen, unsigned char *pucDataOut);

//-----------------------------------------------------------------------------
// 名称：Lib_Rsa
// 功能：进行RSA加解密运算
// 参数：pucKey[in]			秘钥缓冲区指针。
// 		ulKeyLen[in]		秘钥长度（以BYTE为单位）。
// 		usProtoKeyBit[in]	存放RSA运算的指数缓冲区指针。
// 		ulExpLen[in]		指数长度（以BYTE为单位）
// 		ulExpLen[in]		输入数据缓冲区指针，长度与模长度同
// 		pucDataOut[out]		输出数据缓冲区指针，长度与模长度同
//      ucMode[in]          0     加密
//                          非零  解密
// 返回：
// 说明：
//-----------------------------------------------------------------------------
extern int Lib_Rsa(unsigned char *pucKey, unsigned long ulKeyLen, unsigned short usProtoKeyBit, unsigned char *pucDataIn,
                   unsigned char *pucDataOut, unsigned char ucMode);

//-----------------------------------------------------------------------------
// 名称：Lib_RsaKeyPairGen
// 功能：生成公私钥对
// 参数：pucRsaPk[out]	存放公钥缓冲区指针。
// 		pucRsaSk[out]	存放私钥缓冲区指针。
// 		usProtoKeyBit[int]	模量的长度，512、1024年或2048。
// 		ucPubEType[int]	指数类型：
// 		0: 0x00, 0x00, 0x00, 0x03
// 		1: 0x00, 0x01, 0x00, 0x01
// 返回：
// 说明：
//-----------------------------------------------------------------------------
extern int Lib_RsaKeyPairGen(unsigned char *pucRsaPk, unsigned char *pucRsaSk, unsigned short usProtoKeyBit);

//-----------------------------------------------------------------------------
// 名称：Lib_RsaKeyPairVerify
// 功能：验证公私钥对
// 参数：pucRsaPk[in]		存放公钥缓冲区指针。
// 		 pucRsaSk[in]	存放私钥缓冲区指针。
// 返回：
// 说明：
//-----------------------------------------------------------------------------
extern int Lib_RsaKeyPairVerify(unsigned char *pucRsaPk, unsigned char *pucRsaSk);

//随机数
extern void Lib_GetRandomNumber(unsigned char *pucOut, unsigned long ulLen);



//-----------------------------------------------------------------------------
// 名称：Lib_AlgDes
// 功能：验证公私钥对
// 参数：pucVector		初始向量
//       pucKey     密钥
//       pucData    加解密数据
//       dwSize     数据长度
//       ucMode     模式，见下表
// 返回：
// 说明：
//-----------------------------------------------------------------------------
//=============================================================================
//------+------+------+------+------+------+------+------+------+-----------+
//Mode:	|Bit7  |Bit6  |Bit5  |Bit4  |Bit3  |Bit2  |Bit1  |Bit0  |描述       |
//------+------+------+------+------+------+------+------+------+-----------+
//Mode:	|Bit7  |Bit6  |Bit5  |Bit4  |Bit3  |Bit2  |Bit1  |Bit0  |描述       |
//------+------+------+------+------+------+------+------+------+-----------+
//		|      |      |      |      |      |      |0     |0     |DES        |
//		|      |      |      |      |      |      |0     |1     |3DES 2KEY  |
//		|      |      |      |      |      |      |1     |0     |3DES 3KEY  |
//------+------+------+------+------+------+------+------+------+-----------+
//		|      |      |      |      |      |0     |      |      |加密模式	|
//		|      |      |      |      |      |1     |      |      |解密模式  |
//------+------+------+------+------+------+------+------+------+-----------+
//		|      |      |      |      |0     |	  |      |      |ECB模式    |
//		|      |      |      |      |1     |	  |      |      |CBC模式    |
//------+------+------+------+------+------+------+------+------+-----------+
//=============================================================================
extern unsigned char Lib_AlgDes(unsigned char *pucVector, unsigned char *pucKey, unsigned char *pucData, unsigned long dwSize, unsigned char ucMode);
extern unsigned char Lib_AlgAes(unsigned char *pucVector, unsigned char *pucKey, unsigned char *pucData, unsigned long dwSize, unsigned char ucMode);
extern void Lib_Hash256(unsigned char *pucDataIn, unsigned long ulDataInLen, unsigned char *pucDataOut);
extern int Lib_MD5(unsigned char *pucDataIn, unsigned long ulDataInLen, unsigned char *pucDataOut);

#endif
