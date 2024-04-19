//-----------------------------------------------------------------------------
// 版权所有 (C)2016, 武汉天喻信息产业股份有限公司。
//
// 文件名称：瑞银信tms下载：非联迪和新大陆的tms下载，自己私定义的流程
// 文件标识：
// 内容摘要：
// 其它说明：
// 当前版本：
// 作    者： tzh/武汉天喻
// 完成日期： 2017/8/5
//
// 修改记录1：
// 修改日期：
// 版 本 号：
// 修 改 人：
// 修改内容：
// 修改记录2：…
//-----------------------------------------------------------------------------
#ifndef __TMS_RYX_H__
#define __TMS_RYX_H__

#define LDDOWNLOAD_MAX_PACK_LEN            1024
#define LDDOWNLOAD_MAX_WIFI_PACK_LEN       8192 //优化wifi环境下进行TMS下载

#define TMS_DOWNLOAD_MAX_RETRY_TIME        3//TMS下载时，接收数据失败重试最大次数

#define FUNCTION_TMS_ENABLE                (1)

/* 参数下载模块错误值定义 */
#define ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR (-20007)
#define ONLINE_DOWNLOAD_TERM_TYPE_ERR            (-20041)
#define ONLINE_DOWNLOAD_KEY_TYPE_ERR             (-20042)

//-----------------------------------------------------------------------------
//变量申明
//-----------------------------------------------------------------------------
//新软件+新参数版本管理
typedef struct
{
    unsigned char aucSoftTaskId[8];        //软件任务ID    String  8   不足，左边补0
    unsigned char aucSoftVersion[20];      //新软件版本号    String  20  不足，右边补空格
    unsigned long ulSoftLen;               //软件长度
    unsigned char aucParamTaskId[8];       //参数任务ID    String  8   不足，左边补0
    unsigned char aucParamVersion[20];     //新参数版本号    String  20  不足，右边补空格
    unsigned long ulParamLen;              //参数长度
    unsigned char ucParamUpdateFlag;       //参数更新标识
}ST_RYX_VER, *PST_RYX_VER;

//tms缓冲区信息列表
typedef struct _TMS_APP_INFO
{
    unsigned char aucT[4];                  //标志区，第一个字节为ZIP标识, 第二个字节APP标识(0-主+子, 1-主，2-子)，第三个字节为签名标识
    unsigned long ulMappOfs;                //主应用偏移地址
    unsigned long ulMappLen;                //主应用大小
    unsigned long ulSappOfs;                //子应用偏移地址
    unsigned long ulSappLen;                //子应用大小
}TMS_APP_INFO, *PST_TMS_APP_INFO;

extern ST_RYX_VER g_stRyxVer;

unsigned char GetXor(unsigned char *buff, unsigned long buffLen);
short RyxGetTerminalNO(unsigned char *data, unsigned char *dataLen);
short RyxGetSN(unsigned char *data, unsigned char *dataLen);
short RyxGetSoftVersion(unsigned char *verData, unsigned char *verLen);
short RyxGetParamVersion(unsigned char *out, unsigned char *outLen);
short RyxRealRespCode(unsigned char *in);
short TmsRyxDownload(int timeout);
short TmsRyxParaUpdata(int timeout);

#endif

