//-----------------------------------------------------------------------------
// 版权所有 (C)2016, 武汉天喻信息产业股份有限公司。
//
// 文件名称：动态库_远程下载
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
#ifndef __TMS_LONGDIS_DOWNLOAD_H__
#define __TMS_LONGDIS_DOWNLOAD_H__

//TMS远程下载源文件信息记录
typedef struct {

    //源应用大小
    unsigned long ulSubappSize;

    //源文件更新偏移
    unsigned long ulUpdateOffset;

    //源文件更新标识
    unsigned char ucUpdateFlag;
}LDDOWNLOAD_INFO;

short RyxTmsParaDownload(int iTimeout);
short TmsDynamicLibDownload(int timeout, unsigned char *updateFlag);
short TmsTxLDDownloadPackOp(short (*CallBack)(unsigned char *out, unsigned short *outLen), int timeout);
short TmsRxLDDownloadPackOp(int timeout, unsigned long opCode, short (*CallBack)(unsigned char *in, unsigned short inLen));
void DownloadPlanDis(unsigned long ulOffset, unsigned long ulTotLen, unsigned char ucY);
short TmsLDDownload(int timeout, unsigned char *updateFlag);
short TmsSetPackLen (unsigned long ucPackLen);
unsigned long TmsGetPackLen(void);

#endif

