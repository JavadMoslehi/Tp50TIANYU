//-----------------------------------------------------------------------------
// 版权所有 (C)2016, 武汉天喻信息产业股份有限公司。
//
// 文件名称：动态库_下载tms压缩文件
// 文件标识：
// 内容摘要：
// 其它说明：
// 当前版本：
// 作    者： tzh/武汉天喻
// 完成日期： 2017/1/5
//
// 修改记录1：
// 修改日期：
// 版 本 号：
// 修 改 人：
// 修改内容：
// 修改记录2：…
//-----------------------------------------------------------------------------
#ifndef __TMS_DL_ZIP_FILE_DOWNLOAD_H__
#define __TMS_DL_ZIP_FILE_DOWNLOAD_H__

//TMS整包下载 前置512字节头 判断标识 68 65 61 64（hex）
#define TMS_PRE_PACK_HEAD               "head"
#define FW_ADDR                         (0x601C0000)
#define FW_SIZE_MAX                     (0x000E8000)
//---------------------------------------------------------------------------
//宏定义
//---------------------------------------------------------------------------
//TMS上应用最大和最小数
//应用个数>=2，<=3，至少有主应用和1个子应用
#define TMS_APP_MAX_NUM 3
#define TMS_APP_MIN_NUM 1

#define TMS_MAX_CACHE_BYTE      (20)

// Maximum size of TMS download package 928KB
#define TMS_APP_MAX_SIZE            (928*1024)

//TMS 固件文件
#define TMS_SOFT_FILE               "tms_soft_file.bin"

//-----------------------------------------------------------------------------
//变量申明
//-----------------------------------------------------------------------------
#ifdef __CC_ARM
typedef __packed struct
#else
typedef struct
#endif
{
    unsigned char ucAppId;              //应用ID=0（0-主应用，1-子应用1，2-子应用2）
    unsigned char aucAppReserve[3];     //对齐保留字节
    unsigned char aucAppOffset[4];      //应用偏移地址
    unsigned char aucAppLen[4];         //应用长度,0表示没有
    unsigned char aucAppmd5[16];        //应用的MD5值
    unsigned char aucAppZipOffset[4];   //应用Zip偏移地址
    unsigned char aucAppZipLen[4];      //应用Zip长度,0表示没有

#ifdef __CC_ARM
}TMS_PKG_HEAD_APP_INFO;
#else
}__attribute__ ((packed)) TMS_PKG_HEAD_APP_INFO;
#endif

#ifdef __CC_ARM
typedef __packed struct
#else
typedef struct
#endif
{
    unsigned char ucSignFlag;
    unsigned char ucAppNum;
    TMS_PKG_HEAD_APP_INFO stTmsPkgHeadAppInfo[TMS_APP_MAX_NUM];

#ifdef __CC_ARM
}TMS_PKG_HEAD_APP_INFO_TABLE;
#else
}__attribute__ ((packed)) TMS_PKG_HEAD_APP_INFO_TABLE;
#endif


//TMS远程下载源文件（多个应用）信息记录
typedef struct
{
    //所有应用大小和（进度条显示使用）
    unsigned long ulAppSumSize;

    //所有应用下载的进度
    unsigned long ulAppSumProgress;

    //单个应用大小 按照 （512字节信息头 + 签名） + 主 + 子 + 其他应用顺序
    unsigned long ulUpdateAppSize[TMS_APP_MAX_NUM+1];

    //单个文件更新偏移（不同应用的起始地址不一样 偏移也不一样）
    unsigned long ulUpdateOffset[TMS_APP_MAX_NUM+1];

    //单个文件偏移结束地址 = 起始地址 + 文件大小
    unsigned long ulUpdateOffsetEnd[TMS_APP_MAX_NUM+1];

    //当前应用的ID （0xFF = 512字节信息头 + 签名）（0-主应用，1-子应用1，2-子应用2）
    unsigned char ucAppId[TMS_APP_MAX_NUM+1];

    //待升级应用总数
    unsigned char ucAppNum;

    //当前app升级个数
    unsigned char ucUpdateAppCnt;

    //当前下载应用是否为ZIP 1-Yes
    unsigned char ucUpdateZipFlag;

    //源文件更新标识
    unsigned char ucUpdateFlag;
}TMS_APP_DOWNLOAD_INFO;


//ucPrePackId = 0
//此时第一包512字节 可以是（1）组合整包数据 （2）老固件 （3）LMA或TP20在前面的老固件+组合包（配合存量机使用）

//ucPrePackId = 1
//组合包下载模式 此时为去下载本机类型PN的固件

//ucPrePackId = 2
//LMA或TP20在前面的组合包  此时去下载组合包前512字节  注意：无存量机 不需要此模式

//ucPrePackId = 0xFF
//组合包前512字节和正常包512字节头 均已经下载完成  可以进入下一步
typedef struct
{
    unsigned char ucPrePackId;          //前512字节下载模式
    unsigned long ulPkgHeadOffset;                //下载偏移地址
}TMS_PRE_PACK_INFO;

void GetExPN(char* outStr, unsigned char* outLen);
short TmsDynamicLibDownload(int timeout, unsigned char *updateFlag);
int ReadTmsSoft(int offset, void *para, int paraSize);
int WriteTmsSoft(int offset, void *para, int paraSize);
void SaveTmsSoft(void);
void DeleteTmsSoft(void);

#endif

