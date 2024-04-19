//-----------------------------------------------------------------------------
// 版权所有 (C)2016, 武汉天喻信息产业股份有限公司。
//
// 文件名称：瑞银信tms下载：非联迪和新大陆的tms下载，自己私定义的流程，不带动态库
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

#include "Common.h"
#include "Ui.h"
#include "Language.h"
#include "Communication.h"
#include "ParamManage.h"
#include "Tms_DL_ZipFileDownload.h"
#include "Tms_LongDisDownload.h"
#include "Tms_Ryx.h"
#include "M_NetInterface.h"

//新软件+新参数版本管理
ST_RYX_VER g_stRyxVer = {0};

//-----------------------------------------------------------------------------
// 名称：GetXor
// 功能：获取异或值（1B）
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
unsigned char GetXor(unsigned char *buff, unsigned long buffLen)
{
    unsigned char xor = 0;
    unsigned long i = 0;

    xor = 0;
    for (i = 0; i < buffLen; i++)
    {
        xor ^= buff[i];
    }

    return xor;
}

//-----------------------------------------------------------------------------
// 名称：GetTerminalNO
// 功能：获取终端号（8 asc）
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short RyxGetTerminalNO(unsigned char *data, unsigned char *dataLen)
{
    unsigned char tempLen = 0;

    //获取终端号
    tempLen = TERMINAL_NO_SIZE;
    if(TY_OK != TerminalParamGet(TERMINAL_NO_BIT, data, &tempLen))
    {
        memcpy(data,"00000000",TERMINAL_NO_SIZE);
        tempLen = TERMINAL_NO_SIZE;
        //return TY_ERR;
    }

    if (TERMINAL_NO_SIZE != tempLen)
    {
        return TY_ERR;
    }

    *dataLen = TERMINAL_NO_SIZE;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxGetSN
// 功能：获取SN号（32 asc）
// 参数：
// 返回：
// 说明：不足，右边补空格
//-----------------------------------------------------------------------------
short RyxGetSN(unsigned char *data, unsigned char *dataLen)
{
    short ret = 0;

    memset(data, ' ', 32);

    //终端硬件序列号SN
    ret = Lib_ReadSn(data, 32);
    TRACE_LOG("ret = %d", ret);
    if ((ret < 0) || (ret > 32))
    {
        return TY_ERR;
    }

    *dataLen = 32;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxGetSoftVersion
// 功能：获取软件版本号（20 asc）
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short RyxGetSoftVersion(unsigned char *verData, unsigned char *verLen)
{
    memset(verData, ' ', 20);
    Lib_GetVersion(verData, 20, 5);
    *verLen = 20;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxGetParamVersion
// 功能：获取参数版本号（20 asc）
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short RyxGetParamVersion(unsigned char *out, unsigned char *outLen)
{
#if 1
    unsigned char len = 0;
    unsigned char buff[TMS_PARA_VER_SIZE+12] = {0};

    memset(out, ' ', TMS_PARA_VER_SIZE);
    out[0] = 'V';

    *outLen = 20;

    len = TMS_PARA_VER_SIZE;
    if (TY_OK ==  TerminalParamGet(TMS_PARA_VER_BIT, (unsigned char*)buff, &len))
    {
        if (('V' == buff[0]) && (TMS_PARA_VER_SIZE == len))
        {
            memcpy(out, buff, 20);
        }
    }

    return TY_OK;
#else

    //从参数文件中获取参数版本号
    ApiFlashRead(ID_SPIFLASH1, ADDR_LDDOWNLOAD_SUBAPP_PARA+SIZE_LDDOWNLOAD_SUBAPP_PARA-24, out, 20);

    *outLen = 20;
    return TY_OK;
#endif
}

//-----------------------------------------------------------------------------
// 名称：RyxRealRespCode
// 功能：处理响应码
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short RyxRealRespCode(unsigned char *in)
{
    unsigned char code = 0;
    unsigned char asc[3] = {0};

    //不能转成bcd码的响应码
    if (TY_OK != AscToBcd((char*)in, &code, 2))
    {
        memcpy(asc, in, 2);
        asc[2] = 0;

        //未知错误码
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UIText(0, 3, DISP_MODE_NORMAL, (char*)"%s:%s", TIP_UNKNOWN, asc);
        return TY_ERR;
    }

    if (code)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
    }

    switch (code)
    {
    case 0x00://00  成功
        return TY_OK;
        //break;

    case 0x01://01 未知终端号
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "01 Unknown term No.");
        break;

    case 0x02://02 软件为最新版本，不需要更新
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "02 Latest version firmware");
        break;

    case 0x03://03 参数为最新版本，不需要更新
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "03 Latest version params");
        break;

    case 0x04://04 服务器拒绝更新
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "04 Server refuse update");
        break;

    case 0x05://05 系统忙
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "05 System busy");
        break;

    case 0x06://06 找不到下载版本
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "06 Download ver not find");
        UITextAlign(ALIGN_M, LCD_OP_Y_S+2, DISP_MODE_NORMAL, "Server No latest version");
        break;

    case 0x07://07 未知通知类型
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "07 Unknown notice type");
        break;

    case 0x08://08 Lrc校验位错误
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "08 Lrc check error");
        break;

    case 0x09://09 不需要更新
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "09 No update required");
        break;

    case 0x10://10 请求版本不一致，重新下载
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "10 Request ver not same");
        break;

    default://其他错误
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "Other error");
        break;
    }

    UIWaitKey(3000, 1);
    return TY_ERR;
}

//-----------------------------------------------------------------------------
// 更新接口
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// 名称：RyxTmsUpdataSetTx
// 功能：3.3.1 更新接口 请求报文
// 参数：
// 返回：
// 说明：详情见文档
//-----------------------------------------------------------------------------
static short RyxTmsUpdataSetTx(unsigned char *out, unsigned short *outLen)
{
    unsigned char len = 0;//, bcd[8];
    unsigned short offset = 0;
    short ret;

    //报文长度  hex 2
    offset += 2;

    //orderCode 命令码   String  2（10）
    memcpy(out+offset, "10", 2);
    offset += 2;

    //posCATI   POS终端号    String  8
    ret = RyxGetTerminalNO(out+offset, &len);
    if (TY_OK != ret)
    {
        memset(out+offset, '0', 8);
    }
    offset += 8;

    //posSN POS序列号    String  32
    ret = RyxGetSN(out+offset, &len);
    if (TY_OK != ret)
    {
        return TY_ERR;
    }
    offset += len;

    //softVersion   软件版本号 String  20  不足，右边补空格
    ret = RyxGetSoftVersion(out+offset, &len);
    if (TY_OK != ret)
    {
        return TY_ERR;
    }
    offset += len;

    //paramVersion  参数版本号 String  20  不足，右边补空格
    ret = RyxGetParamVersion(out+offset, &len);
    if (TY_OK != ret)
    {
        return TY_ERR;
    }
    offset += len;

    //lrc   校验位   Byte    1   必填
    out[offset] = GetXor(out+2, offset-2);
    offset++;

    //填充报文长度
    out[0] = (offset-2) >> 8;
    out[1] = (unsigned char)(offset-2);

    *outLen = offset;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxTmsUpdataDealRx
// 功能：3.3.2 更新接口 响应报文
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short RyxTmsUpdataDealRx(unsigned char *in, unsigned short inLen)
{
    unsigned char xor = 0;
    unsigned char bcd[16] = {0};
    unsigned short offset = 0;
    unsigned short len = 0;
    short ret = 0;

    //报文长度
    len = MAKEWORD(in[offset], in[offset+1]);
    if ((len + 2) != inLen)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }
    offset += 2;


    //XOR校验
    xor = GetXor(in+2, inLen-3);
    if(in[inLen - 1] != xor)
    {
        TRACE_LOG("XOR = %x\r\n", xor);
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_XOR_CHECK_ERR);
        return TY_ERR;
    }

    //responseCode  响应码   String  2
    ret = RyxRealRespCode(in+offset);
    if (TY_OK != ret)
    {
        //return TY_ERR;
        return ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR;
    }
    offset += 2;

    //softTaskId    软件任务ID  String  8
    memcpy(g_stRyxVer.aucSoftTaskId, in+offset, 8);
    offset += 8;

    //softVersion   新软件版本号  String  20
    memcpy(g_stRyxVer.aucSoftVersion, in+offset, 20);
    offset += 20;

    //softLenght    软件长度    String  8
    if (0 != memcmp(in+offset, "\x20\x20\x20\x20\x20\x20\x20\x20", 8))
    {
        AscToBcd((char*)in+offset, bcd, 8);
        g_stRyxVer.ulSoftLen = BcdToInt(bcd, 4);
    }
    else
    {
        g_stRyxVer.ulSoftLen = 0;
    }

    offset += 8;
    //paramTaskId   参数任务ID  String  8
    memcpy(g_stRyxVer.aucParamTaskId, in+offset, 8);
    offset += 8;

    //paramVersion  新参数版本号  String  20
    memcpy(g_stRyxVer.aucParamVersion, in+offset, 20);
    offset += 20;

    //paramLength   参数长度    String  8
    if (0 != memcmp(in+offset, "\x20\x20\x20\x20\x20\x20\x20\x20", 8))
    {
        AscToBcd((char*)in+offset, bcd, 8);
        g_stRyxVer.ulParamLen = BcdToInt(bcd, 4);
        if ( g_stRyxVer.ulParamLen > 4000 )
        {
            TRACE_LOG("parameter file size overflow\r\n");
            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
            UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "Param file size overflow");
            return TY_ERR;
        }
    }
    else
    {
        g_stRyxVer.ulParamLen = 0;
    }

    offset += 8;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxTmsUpdata
// 功能：3.2更新接口
// 参数：
// 返回：
// 说明：首先请求TMS上最新版本信息，再判断本地是否保存未完成下载的版本信息
//-----------------------------------------------------------------------------
static short RyxTmsUpdata(int timeout)
{
    short ret = 0;
    ST_RYX_VER stRyxVerTmp = {0};

    //请求TMS上最新版本信息
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TMS_TASK_REQUEST);

    //初始化g_stRyxVer
    memset((unsigned char*)&g_stRyxVer, 0, sizeof(g_stRyxVer));
    memset((unsigned char*)&stRyxVerTmp, 0, sizeof(stRyxVerTmp));

    ret = UIWireNetTcpLink(timeout);
    if (TY_OK != ret)
    {
        return ret;
    }

    //发送请求包
    ret = TmsTxLDDownloadPackOp(RyxTmsUpdataSetTx, timeout);
    if (TY_OK != ret)
    {
        return ret;
    }

    //接收8583包并处理
    ret = TmsRxLDDownloadPackOp(timeout, 0, RyxTmsUpdataDealRx);
    if (TY_OK != ret)
    {
        memset((unsigned char*)&g_stRyxVer, 0, sizeof(g_stRyxVer));
        return ret;
    }

    ReadTmsFile(ID_TMS_VER_INFO, 0, &stRyxVerTmp, sizeof(stRyxVerTmp));
    //与存储的版本信息比较
    //用于断点下载过程中，服务器的版本有变更
    if (0 != memcmp((unsigned char*)&g_stRyxVer.aucSoftVersion, (unsigned char*)&stRyxVerTmp.aucSoftVersion, sizeof(g_stRyxVer.aucSoftVersion)))
    {
        //参数断点下载用标准 参数下载完成擦除
        g_stRyxVer.ucParamUpdateFlag = TRUE;

        //保存最新版本信息
        WriteTmsFile(ID_TMS_VER_INFO, 0, &g_stRyxVer, sizeof(g_stRyxVer));

        //擦除远程下载文件信息记录页
        EraseTmsFile(ID_TMS_DOWNLOAD_INFO);
    }
    else if (0 != memcmp((unsigned char*)&g_stRyxVer.aucParamVersion, (unsigned char*)&stRyxVerTmp.aucParamVersion, sizeof(g_stRyxVer.aucParamVersion)))
    {
        //参数断点下载用标准 参数下载完成擦除
        g_stRyxVer.ucParamUpdateFlag = TRUE;

        //保存最新版本信息
        WriteTmsFile(ID_TMS_VER_INFO, 0, &g_stRyxVer, sizeof(g_stRyxVer));
    }

    //使用存储的数据  更新固件实际长度
    ReadTmsFile(ID_TMS_VER_INFO, 0, &g_stRyxVer, sizeof(g_stRyxVer));

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：TmsRyxVerUpdata
// 功能：下发的TMS版本号进行更新
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short TmsRyxVerUpdata(int timeout)
{
    short ret;
    ST_RYX_VER stRyxVer;

    //查询版本信息是否已经存在
    ReadTmsFile(ID_TMS_VER_INFO, 0, &stRyxVer, sizeof(stRyxVer));
    if ('V' == stRyxVer.aucSoftVersion[0])
    {
        ret = TerminalParamSet(TMS_APP_VER_BIT, stRyxVer.aucSoftVersion, TMS_APP_VER_SIZE);
        if (TY_OK != ret)
        {
            return ret;
        }
    }

    if ('V' == stRyxVer.aucParamVersion[0])
    {
        ret = TerminalParamSet(TMS_PARA_VER_BIT, stRyxVer.aucParamVersion, TMS_PARA_VER_SIZE);
        if (TY_OK != ret)
        {
            return ret;
        }
    }

    EraseTmsFile(ID_TMS_VER_INFO);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 下载确认
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// 名称：RyxTmsAffirmSetTx
// 功能：3.4.1 下载确认 请求报文格式
// 参数：
// 返回：
// 说明：详情见文档
//-----------------------------------------------------------------------------
static short RyxTmsAffirmSetTx(unsigned char *pucOut, unsigned short *pusOutLen)
{
    unsigned char ucLen;
    unsigned short usOffset = 0;
    short sRC;

    //报文长度  hex 2
    usOffset += 2;

    //orderCode 命令码   String  2（10）
    memcpy(pucOut+usOffset, "12", 2);
    usOffset += 2;

    //posCATI   POS终端号    String  8
    sRC = RyxGetTerminalNO(pucOut+usOffset, &ucLen);
    if (TY_OK != sRC)
    {
        return TY_ERR;
    }
    usOffset += ucLen;

    //posSN POS序列号    String  32
    sRC = RyxGetSN(pucOut+usOffset, &ucLen);
    if (TY_OK != sRC)
    {
        return TY_ERR;
    }
    usOffset += ucLen;

    //taskId    任务ID    String  8
    memcpy(pucOut+usOffset, g_stRyxVer.aucSoftTaskId, 8);
    usOffset += 8;

    //newVersion    新版本号    String  20
    memcpy(pucOut+usOffset, g_stRyxVer.aucSoftVersion, 20);
    usOffset += 20;

    //taskId    任务ID    String  8
    memcpy(pucOut+usOffset, g_stRyxVer.aucParamTaskId, 8);
    usOffset += 8;

    //newVersion    新版本号    String  20
    memcpy(pucOut+usOffset, g_stRyxVer.aucParamVersion, 20);
    usOffset += 20;

    //lrc   校验位   Byte    1   必填
    pucOut[usOffset] = GetXor(pucOut+2, usOffset-2);
    usOffset++;

    //填充报文长度
    pucOut[0] = (usOffset-2) >> 8;
    pucOut[1] = (unsigned char)(usOffset-2);

    *pusOutLen = usOffset;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxTmsAffirmDealRx
// 功能：3.4.2 下载确认 响应报文格式
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short RyxTmsAffirmDealRx(unsigned char *pucIn, unsigned short usInLen)
{
    unsigned char ucXOR;
    unsigned short usOffset, usLen;
    short sRC;
    unsigned long ulTmsPackLen = LDDOWNLOAD_MAX_PACK_LEN;

    usOffset = 0;
    ulTmsPackLen = TmsGetPackLen();
    if ( usInLen > ulTmsPackLen + 18)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }


    //报文长度
    usLen = MAKEWORD(pucIn[usOffset], pucIn[usOffset+1]);
    if ((usLen + 2) != usInLen)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }
    usOffset += 2;


    //XOR校验
    ucXOR = GetXor(pucIn+2, usInLen-3);
    if(pucIn[usInLen - 1] != ucXOR)
    {
        //TRACE("异或校验错误XOR = %x\r\n", ucXOR);
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_XOR_CHECK_ERR);
        return TY_ERR;
    }


    //responseCode  响应码   String  2
    sRC = RyxRealRespCode(pucIn+usOffset);
    if (TY_OK != sRC)
    {
        //return TY_ERR;
        return ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR;
    }
    usOffset += 2;

    return TY_OK;
}


//-----------------------------------------------------------------------------
// 名称：RyxTmsAffirm
// 功能：下载确认
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short RyxTmsAffirm(int timeout)
{
    short ret;

    //软件和参数都不需要更新，直接返回
    if ((!g_stRyxVer.ulSoftLen)&&(!g_stRyxVer.ulParamLen))
    {
        //TRACE("软件和参数都不需要更新，直接返回\n");
        return TY_OK;
    }


    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TMS_DOWNLOAD_CONFIRM);

    //发送请求包
    ret = TmsTxLDDownloadPackOp(RyxTmsAffirmSetTx, timeout);
    if (TY_OK != ret)
    {
        return ret;
    }

    //接收8583包并处理
    ret = TmsRxLDDownloadPackOp(timeout, 0, RyxTmsAffirmDealRx);
    if (TY_OK != ret)
    {
        return ret;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：RyxTmsInstall
// 功能：tms软件安装
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short RyxTmsInstall(int iTimeout)
{
    int ret = TY_OK;

    //调用主应用进行程序搬移
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
    UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_UPGRADING);

    ret = Lib_TmsVerify(0, TMS_SOFT_FILE);
    //验签失败
    if (TY_OK != ret)
    {
        TRACE_LOG("Lib_TmsVerify error");
        goto Error;
    }

    ret = Lib_LoadApplicationFile(TMS_SOFT_FILE, UPGRADE_TYPE_APP);
    //升级失败
    if (TY_OK != ret)
    {
        TRACE_LOG("Upgrade app error");
        goto Error;
    }

    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
    UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, UPGRADE_SUCCESS);
    UIWaitKey(3000, 1);
    Lib_Reboot();

    return TY_OK;

Error:
    //更新失败，擦除源文件备份区
    DeleteTmsSoft();
    //更新失败，擦除软件和参数版本号，避免上送版本号太高清除任务
    EraseTmsFile(ID_TMS_VER_RECORD);
    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
    UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_UPGRADE_FAIL);
    UIWaitKey(iTimeout, 1);
    return TY_ERR;
}

//-----------------------------------------------------------------------------
// 名称：TmsRyxDownload
// 功能：远程下载源文件流程
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short TmsRyxDownload(int timeout)
{
    unsigned char updateFlag = 0;
    short ret = 0;

    UIWireNetClose();
    SetServerOpt(SERVER_OPT_TMS_MAIN);

    if(GetNetWorkMode() != NET_MODE_GPRS)
    {
        TmsSetPackLen(LDDOWNLOAD_MAX_WIFI_PACK_LEN);
    }

    //1. 检查是否存在交易记录 （签到时的TMS下载完成后再批结算）

    //2. TMS握手 更新接口
    ret = RyxTmsUpdata(timeout);
    if (TY_OK != ret)
    {
        UIWireNetClose();
        TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
        return ret;
    }

    //3. 文件下载：软件 + 参数
    ret = TmsLDDownload(timeout, &updateFlag);
    if (TY_OK != ret)
    {
        //服务器异常应答 退出下载
        if ((ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR == ret) || (ONLINE_DOWNLOAD_KEY_TYPE_ERR == ret))
        {
            //擦除tms版本信息
            EraseTmsFile(ID_TMS_VER_INFO);
            EraseTmsFile(ID_TMS_DOWNLOAD_INFO);
        }

        UIWireNetClose();
        TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
        return ret;
    }


    if (TRUE == updateFlag)
    {
    //4. 软件和参数版本号更新 下载确认需上送新的版本号
        TmsRyxVerUpdata(timeout);

    //5. 下载确认 （瑞银信先上送下载确认 再重启更新固件）
        ret = RyxTmsAffirm(timeout);

    //6. 检查是否存在交易记录 （签到时的TMS下载完成后再批结算）

    //7. 安装下载

        RyxTmsInstall(timeout);
    }

    UIWireNetClose();
    TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
    return TY_OK;
}

