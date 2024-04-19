//-----------------------------------------------------------------------------
// 版权所有 (C)2016, 武汉天喻信息产业股份有限公司。
//
// 文件名称：
// 文件标识：
// 内容摘要：
// 其它说明：
// 当前版本：
// 作    者： Jma/武汉天喻
// 完成日期： 2020/4/22
//
// 修改记录1：
// 修改日期：
// 版 本 号：
// 修 改 人：
// 修改内容：
// 修改记录2：…
//-----------------------------------------------------------------------------
#ifndef __TMS_MOUDLE_H__
#define __TMS_MOUDLE_H__

//TMS 模块文件
#define TMS_MODULE_FILE             "tms_module_file.bin"

//模块信息头大小
#define MOUDLE_HEADER_INFO_SIZE     512


//模块型号标识
#define MOUDLE_MID_GPRS             "GPRSDIF"   //GPRS差分包
#define MOUDLE_MID_WIFI             "WIFIDIF"   //WIFI差分包
#define MOUDLE_MID_SCHIP            "ACCSHIP"   //从芯片升级包
#define MOUDLE_MID_FILE             "FSDIF"   //文件系统差分包
//#define MOUDLE_MID_FONT           "FONTDIF"   //字库差分包

#define MOUDLE_DOWN_SIZE_MAX        (0x4F000)
#define ADDR_LDDOWNLOAD_APP         (0)
//模块升级MD5加密校验密钥 跟服务端约定好 使用固定值
#define TMS_MOUDLE_MD5_ENCRYPT_KEY 	"\xB8\xEB\x0C\xDB\x11\x8A\xDD\x9B\xDE\x02\x9C\x53\xF7\x44\x63\xC8"


//需要TMS升级的模块
typedef enum
{
    DL_GPRS = 0,                //GPRS模块
    DL_WIFI,                    //WIFI模块
    DL_SCHIP,                   //从芯片
    DL_FILE,                   //文件系统
    //DL_FONT,                    //字库
} DOWNLOAD_MOUDLE;

//-----------------------------------------------------------------------------
// modle 辅助模块操作：包括gprs模块差分升级，生僻字服务，从芯片升级等
//-----------------------------------------------------------------------------
//typedef enum {
//    ID_MODLE_GPRS_DIFF,     // gprs差分包
//    //ID_MODLE_FONT_SPZ_GET,  // 获取生僻字内码
//    //ID_MODLE_FONT_SPZ_SET,  // 设置生僻字点阵
//    //ID_MODLE_FONT_ERASE,    // 擦除生僻字内码和点阵
//    ID_MODLE_ACC_CHIP,      // 从芯片
//    ID_MODLE_WIFI_DIFF,     // wifi差分包
//} ID_MODLE;


//TMS远程下载源文件（多个应用）信息记录
typedef struct
{
    //下载模块的大小（进度条显示使用）
    unsigned long ulMoudleSize;

    //下载的进度
    unsigned long ulMoudleProgress;

    //当前更新偏移
    unsigned long ulUpdateOffset;

    //
    unsigned char ucPkgHeadFlag;

    unsigned char ucSignFlag;

    //源文件更新标识
    unsigned char ucUpdateFlag;
}TMS_MOUDLE_DOWNLOAD_INFO;

//模块相关信息  用于TY TMS下载使用
typedef struct
{
    // 待下载模块PN号
    unsigned char aucPn[8];

    // 模块当前版本号
    unsigned char aucPnVer[44];

    // 下发的服务器上模块终止版本号
    unsigned char aucPnEndVer[44];

    // 下发的任务ID
    unsigned char aucTaskId[10];

    //模块版本号匹配方式
    //00h - 全量匹配：收到的请求版本与待匹配版本必须完全一样;
    //01h - 向后匹配：收到的请求版本 < 待匹配版本;
    unsigned char ucVerMatchMode;

    // 模块是否有PKG 512字节头
    unsigned char ucPkgHeadFlag;

    // 模块包是否有签名
    unsigned char ucSignFlag;

    // 下发的模块包大小
    unsigned long ulMoudleSize;
}ST_TMS_MOUDLE_INFO;

short UITmsGprsMoudleDownOnline(int timeout);
short UITmsWifiMoudleDownOnline(int timeout);
short UITmsSeMoudleDownOnline(int timeout);
short UITmsFsMoudleDownOnline(int timeout);

#endif
