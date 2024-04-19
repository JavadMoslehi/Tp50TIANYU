#ifndef __DUKPT_API_H__
#define	__DUKPT_API_H__
//#include "my_typedef.h"



/*
设置密钥算法
algMode -- 0 = 3DES；1 = 国密算法；2 = DUKPT算法
返回：TURE-成功，FALSE-失败
*/
extern unsigned char Lib_SetAlgorithmMode(unsigned char algMode);

//-----------------------------------------------------------------------------
// 名称：Lib_UpdateTransferKey
// 功能：设置传输密钥
// 参数：
//       transferKeyIndex   :传输密钥组别
//       pucTransKey        :传输密钥明文
//       uTransKey          :传输密钥长度
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_UpdateTransferKey(unsigned char transferKeyIndex, unsigned char *pucTransKey, unsigned short uTransKeyLen);

//-----------------------------------------------------------------------------
// 名称：Lib_SetCipherMode
// 功能：设置ecb或者cbc模式
// 参数：
//       cipherMode   :加解密模式
//                     0: ecb模式
//                     1: cbc模式
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_SetCipherMode(unsigned char cipherMode);

//-----------------------------------------------------------------------------
// 名称：Lib_DukptKeyInject
// 功能：下载 BDK或IPEK 和KSN
// 参数：
//       tranfserKeyIndex   : 传输密钥组别
//       dukptIndex          : DUKPT组别
//       pucKsn             : 初始ksn
//       keyType            : 下载的类型 0：BDK； 1：IPEK
//       puckeyData         : BDK或者IPEK数据
//       uKeyDataLen        : BDK或者IPEK的长度
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_DukptKeyInject(unsigned char tranfserKeyIndex,unsigned char ksnIndex,unsigned char * pucKsn, unsigned char keyType,unsigned char *puckeyData, unsigned short uKeyDataLen);

//-----------------------------------------------------------------------------
// 名称：Lib_SetCipherInitializationVector
// 功能：设置初始向量
// 参数：
//       puciv   :初始向量指针，，数据长度为八
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_SetCipherInitializationVector(unsigned char * puciv);

//-----------------------------------------------------------------------------
// 名称：Lib_DukptKsnIncrease
// 功能：KSN自增
// 参数：
//       mKeyIdx   :Dukpt组别
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_DukptKsnIncrease (unsigned char mKeyIdx);

//-----------------------------------------------------------------------------
// 名称：Lib_DukptCurrenKsn
// 功能：获取KSN
// 参数：
//       mKeyIdx   : Dukpt组别
//       pucKsn    : 获取的Ksn，长度为10
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_DukptCurrenKsn(unsigned char mKeyIdx, unsigned char *pucKsn);

//-----------------------------------------------------------------------------
// 名称：Lib_DukptEncryptOrDecrypt
// 功能：对数据使用DUKPT密钥进行加解密
// 参数：
//       keyId      : 密钥组别
//       calMode    : 加解密模式        0:加密 1：解密
//       data       : 加解密数据,加解密后通过data返回数据
//       dataLen    : 加解密数据长度
// 返回：TURE-成功，FALSE-失败
// 说明：
//-----------------------------------------------------------------------------
extern unsigned char Lib_DukptEncryptOrDecrypt(unsigned char keyGroudId,unsigned char keyId, unsigned char calMode, unsigned char *data, unsigned short *dataLen);




#endif

