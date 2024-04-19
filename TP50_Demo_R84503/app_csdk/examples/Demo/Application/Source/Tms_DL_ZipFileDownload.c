//-----------------------------------------------------------------------------
// ��Ȩ���� (C)2016, �人������Ϣ��ҵ�ɷ����޹�˾��
//
// �ļ����ƣ�����tmsѹ���ļ����̶�Э�飬�Ƕ�̬�ⷽʽ��
// �ļ���ʶ��
// ����ժҪ��
// ����˵������Ϊ���ַ�ʽ����̬�ⷽʽ��Ǯ��Ϊ�������߹̶�Э�鷽ʽ��������Ϊ����
//           ������ģʽ�����������ڣ����ĸ�ʽ��ͬ
// ��ǰ�汾��
// ��    �ߣ� tzh/�人����
// ������ڣ� 2017/1/5
//
// �޸ļ�¼1��
// �޸����ڣ�
// �� �� �ţ�
// �� �� �ˣ�
// �޸����ݣ�
// �޸ļ�¼2����
//-----------------------------------------------------------------------------
#include "Common.h"
#include "Ui.h"
#include "Language.h"
#include "Communication.h"
#include "ParamManage.h"
#include "Tms_DL_ZipFileDownload.h"
#include "Tms_LongDisDownload.h"
#include "Tms_Ryx.h"

#define MAIN_APP_START_ADDR             (0x601C0000)
#define MAIN_APP_LEN                    (0x000E8000)

#define SUB_APP_START_ADDR              (0x601C0000)
#define SUB_APP_LEN                     (0x000E8000)

TMS_PKG_HEAD_APP_INFO_TABLE g_stTmsPkgHeadAppInfoTable;           //TMS��Ӧ���ֽ�ͷ�����Ϣ
TMS_APP_DOWNLOAD_INFO g_stTmsAppDownloadInfo = {0};               //TMS����Դ�ļ������Ӧ�ã���Ϣ��¼
TMS_PRE_PACK_INFO g_stTmsPrePackInfo = {0};                       //TMS��ϰ�����ģʽ - ǰ�ð�512�ֽ����������Ϣ

static unsigned char s_ucNeedUpdata = TRUE;

//�洢TMS�̼����ļ�
static int s_fd_TmsSoft = -1;

//-----------------------------------------------------------------------------
// ���ƣ�ReadTmsSoft
// ���ܣ���ȡTMS�̼��ļ�
// ������   offset     λ�õ�ƫ��ֵ
//       para       �洢��ȡ���ݵ�ַ
//       paraSize   ��ȡ���ݴ�С
// ���أ���������0�����򷵻�<0
// ˵�����ļ�û�д򿪻��Զ��򿪲���ȡ����ȡ�ɹ�����ر��ļ�
//-----------------------------------------------------------------------------
int ReadTmsSoft(int offset, void *para, int paraSize)
{
    if ((para == NULL) || (paraSize <= 0))
    {
        return TYERR_PARAMETER;
    }

    //�ļ�û�д�����Ҫ��
    if (s_fd_TmsSoft < 0)
    {
        s_fd_TmsSoft = Lib_FileOpen(TMS_SOFT_FILE, LFS_O_RDWR | LFS_O_CREAT);
    }

    //��ʧ��
    if (s_fd_TmsSoft < 0)
    {
        s_fd_TmsSoft = -1;
        return TY_ERR;
    }

    //�ļ��Ѿ�������λ��
    if (Lib_FileSeek(s_fd_TmsSoft, offset, LFS_SEEK_SET) < 0)
    {
        Lib_FileClose(s_fd_TmsSoft);
        s_fd_TmsSoft = -1;
        return TY_ERR;
    }

    if (Lib_FileRead(s_fd_TmsSoft, (unsigned char *)para, paraSize) < 0)
    {
        Lib_FileClose(s_fd_TmsSoft);
        s_fd_TmsSoft = -1;
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�WriteTmsSoft
// ���ܣ�д��TMS�̼��ļ�
// ������   offset     λ�õ�ƫ��ֵ
//       para       д�����ݵ�ַ
//       paraSize   д�����ݴ�С
// ���أ���������0�����򷵻�<0
// ˵�����ļ�û�д򿪻��Զ��򿪲�д�룬д��ɹ�����ر��ļ�
//-----------------------------------------------------------------------------
int WriteTmsSoft(int offset, void *para, int paraSize)
{
    if ((para == NULL) || (paraSize <= 0))
    {
        return TYERR_PARAMETER;
    }

    //�ļ�û�д�����Ҫ��
    if (s_fd_TmsSoft < 0)
    {
        s_fd_TmsSoft = Lib_FileOpen(TMS_SOFT_FILE, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
    }

    //��ʧ��
    if (s_fd_TmsSoft < 0)
    {
        s_fd_TmsSoft = -1;
        return TY_ERR;
    }

    if (Lib_FileWrite(s_fd_TmsSoft, (unsigned char *)para, paraSize) < 0)
    {
        Lib_FileClose(s_fd_TmsSoft);
        s_fd_TmsSoft = -1;
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�SaveTmsSoft
// ���ܣ�����TMS�̼��ļ�
// ������void
// ���أ�void
// ˵�����ļ�����ر��ļ�
//-----------------------------------------------------------------------------
void SaveTmsSoft(void)
{
    if (s_fd_TmsSoft > 0)
    {
        Lib_FileClose(s_fd_TmsSoft);
        s_fd_TmsSoft = -1;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�DeleteTmsSoft
// ���ܣ�ɾ��TMS�̼��ļ�
// ������void
// ���أ�void
// ˵�����ļ�����ر��ļ���ɾ��
//-----------------------------------------------------------------------------
void DeleteTmsSoft(void)
{
    if (s_fd_TmsSoft > 0)
    {
        Lib_FileClose(s_fd_TmsSoft);
        s_fd_TmsSoft = -1;
    }

    Lib_FileRemove(TMS_SOFT_FILE);
}

//-----------------------------------------------------------------------------
// ���ƣ�GetExPN
// ���ܣ���ȡ�ⲿPN��
// ������
// ���أ�
// ˵����LMϵ�к�LMSϵ��PN��ͳһ
//-----------------------------------------------------------------------------
void GetExPN(char* outStr, unsigned char* outLen)
{
    unsigned char len;
    char *subAppMid = NULL;

    if (NULL == outStr)
    {
        *outLen = 0;
        return;
    }

    len = strlen(DEV_PN);
    subAppMid = DEV_PN;

    memcpy(outStr, subAppMid, len);
    if (outLen)
    {
        *outLen = len;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�GetFlashTmsAppDownloadInfo
// ���ܣ���ȡ�洢��Ӧ�����������Ϣ
// ������
// ���أ�
// ˵�����鿴��һ�θ����Ƿ����  ֧�ֶϵ�����
//-----------------------------------------------------------------------------
static short GetFlashTmsAppDownloadInfo(void)
{
    //�鿴�Ƿ��жϵ�
    //ʹ��ȫ�ֱ��� �������ص�ʱ��ʹ��
    ReadTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
    if (TRUE == g_stTmsAppDownloadInfo.ucUpdateFlag)
    {
        return TY_OK;
    }
    else
    {
        //��ʼ��g_stTmsAppDownloadInfo
        memset((unsigned char*)&g_stTmsAppDownloadInfo, 0, sizeof(TMS_APP_DOWNLOAD_INFO));
        return TY_ERR;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�GetAppMD5
// ���ܣ���ȡӦ��MD5ֵ
// ������
// ���أ�
// ˵����
//
//-----------------------------------------------------------------------------
short GetAppMD5(unsigned long ulReadaddr, unsigned long ulLen, unsigned char *pucOut)
{
    return TY_OK;
    //return Lib_MD5((unsigned char *)ulReadaddr, ulLen, pucOut);
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsCheckPn
// ���ܣ��Ƚ�PN
// ������
// ���أ�TY_OK-PN�Ƚ�һ��  TY_ERR-PN�Ƚϲ�һ��
// ˵����
//
//-----------------------------------------------------------------------------
static short TmsCheckPn(unsigned char *in, unsigned char *inPn)
{
    //PN�� �ն����ͱȽ�
    if (0 == memcmp(in, inPn, strlen((char*)inPn)))
    {
        //���ֽ�ͷ������ PNΪ8�ֽ� ��9�ֽ�Ϊ�����ַ� ��Ϊ00
        if((0x00 != in[strlen((char*)inPn)]) && (strlen((char*)inPn) != 8))
        {
            return TY_ERR;
        }
    }
    else
    {
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetTmsDownloadAppInfo
// ���ܣ���ȡ��ǰ��Ҫ���ص�APP��Ϣ
// ������
// ���أ�
// ˵����
//
//-----------------------------------------------------------------------------
static short GetTmsDownloadAppInfo(unsigned char *in)
{
    unsigned char i = 0;
    unsigned char ucNum = 0;
    unsigned short offset = 0;
    short ret = 0;

    offset = 8;
    ret = TY_ERR;

    ucNum = in[4];
    for (i=0; i<ucNum; i++)
    {
        if (TY_OK == TmsCheckPn(in+offset, (unsigned char *)DEV_PN))
        {
            offset += 8;
            //�����ΪLMA+�ϲ���ģʽ ƫ�Ƶ�ַ�����LMA�̼�ƫ�ƣ�����LMA�̼�  ulPkgHeadOffset=0��
            g_stTmsPrePackInfo.ulPkgHeadOffset += MAKEDWORD(in[offset+0], in[offset+1], in[offset+2], in[offset+3]);    //4B���
            g_stTmsPrePackInfo.ucPrePackId = 1;
            ret = TY_OK;
            break;
        }

        offset += 20;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�CompareSoftVer
// ���ܣ��Ƚϰ汾
// ������
// ���أ�
// ˵�����汾���磺V3.99.03.R1122����v�����3��R�����1122��Ͻ��бȽ�
//       ���TMS�ϰ汾���ڱ��ذ汾������
//
//       ע��ֻ�б��ذ汾����TMS�汾�Ų������������쳣Ӧ�ö��ܱ�֤����
//           ��������޷�Ԥ�������ʱ�򣬵�����Զ�޷�TMS����
//-----------------------------------------------------------------------------
static short TmsCheckSoftVer(unsigned char *in)
{
    unsigned char len = 0;
    unsigned char temp[40] = {0};
    unsigned char buf[64] = {0};
    unsigned char buf2[64] = {0};
    unsigned char bcd[4] = {0};
    unsigned long ulLoaclVer = 0;
    unsigned long ulTmsVer = 0;

    //��ȡ������Ӧ�ð汾: V1.01.00.R1234
    memset(temp, 0, sizeof(temp));
//    GetFwVersion(temp, &len);
    Lib_GetVersion(temp, sizeof(temp), 5);
    len = strlen(temp);

    if ((len < 11) || (len > 15))
    {
        return TY_OK;
    }

    memset(buf, 0, sizeof(buf));
    buf[0] = temp[1];
    memcpy(buf+1, temp+3,2);
    memcpy(buf+3, temp+6,2);
    memcpy(buf+5, temp+10, len-10);

    memset(bcd, 0, sizeof(bcd));
    if (TY_OK == AscToBcd((char*)buf, bcd, strlen((char*)buf)))
    {
        len = (strlen((char*)buf)/2) + (strlen((char*)buf)%2);
        ulLoaclVer = BcdToInt(bcd, len);
    }
    else
    {
        return TY_OK;
    }

    TRACE_LOG("ulLoaclVer = %d\r\n", ulLoaclVer);

    //��ȡtms�ϵ�Ӧ�ð汾��V01.01.00.R1234
    len = strlen((char*)in);
    TRACE_LOG("len = %d\r\n",len);

    if ((len < 12) || (len > 16))
    {
        return TY_OK;
    }

    memset(buf2, 0, sizeof(buf2));
    buf2[0] = in[2];
    memcpy(buf2+1, in+4, 2);
    memcpy(buf2+3, in+7, 2);
    memcpy(buf2+5, in+11, len-11);

    memset(bcd, 0, sizeof(bcd));
    if (TY_OK == AscToBcd((char*)buf2, bcd, strlen((char*)buf2)))
    {
        len = (strlen((char*)buf2)/2) + (strlen((char*)buf2)%2);
        ulTmsVer = BcdToInt(bcd, len);
    }
    else
    {
        return TY_OK;
    }

    TRACE_LOG("ulTmsVer = %d\r\n", ulTmsVer);

    //�Ƚϰ汾: ������ذ汾 ���� TMS�ϰ汾������
    if (ulLoaclVer >= ulTmsVer)
    {
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsPkgHeadDataDeal
// ���ܣ�TMS���ص���ͨ��512�ֽ�ͷ����
// ������
// ���أ�
// ˵����
//
//-----------------------------------------------------------------------------
static short TmsPkgHeadDataDeal(unsigned char *in)
{
    unsigned char ucLen = 0;
    unsigned char temp[32] = {0};
    unsigned short offset = 0;
    unsigned long ulOffset = 0, ulLen = 0;

    //PN�� �ն����ͱȽ�
    //�뱾�ؽ��бȽ�(��TP30L)�������һ��ֱ�ӶϿ�tcp�������и���
    memset(temp, 0 ,sizeof(temp));
    memcpy(temp, TIP_TMS_CHECK_SOFT, strlen(TIP_TMS_CHECK_SOFT));
    GetExPN((char *)temp+strlen(TIP_TMS_CHECK_SOFT), NULL);
    if (TY_OK != TmsCheckPn(in+offset, (unsigned char *)DEV_PN))
    {
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, (char*)temp);
        s_ucNeedUpdata = false;
        UIWaitKey(1000, 1);
        return TY_OK;
    }

    //Ч�鱾����Ӧ�ð汾��tms�ϵİ汾�����TMS�ϰ汾���ڱ��ذ汾(�Ҷ��Ϸ�)������
    if (TY_OK != TmsCheckSoftVer(in + 0x104))
    {
        s_ucNeedUpdata = false;
        return TY_OK;
    }

    //ǩ����׼ƫ��
    offset += 373;

    TRACE_LOG("app_num = %d\r\n", in[offset+2]);
    if ((in[offset+2] < TMS_APP_MIN_NUM) || (in[offset+2] > TMS_APP_MAX_NUM))
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_FIRM_APP_DATA_ERR);
        return TY_ERR;
    }

    //��ʼ��g_stTmsPkgHeadAppInfoTable
    memset((unsigned char*)&g_stTmsPkgHeadAppInfoTable, 0, sizeof(TMS_PKG_HEAD_APP_INFO_TABLE));

    //ǩ����־
    g_stTmsPkgHeadAppInfoTable.ucSignFlag = in[offset];
    offset += 2;

    //app�����Ϣ
    ucLen = 1 + in[offset]*sizeof(TMS_PKG_HEAD_APP_INFO);
    memcpy((unsigned char*)&g_stTmsPkgHeadAppInfoTable.ucAppNum, in+offset, ucLen);

    //���¹̼�ʵ���ܴ�С
    if (1)
    {
        memset(temp, 0 ,sizeof(temp));

        memcpy(temp, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[g_stTmsPkgHeadAppInfoTable.ucAppNum-1].aucAppZipOffset, 4);
        ulOffset = MAKEDWORD(temp[3], temp[2], temp[1], temp[0]);   //4BС��
        memcpy(temp, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[g_stTmsPkgHeadAppInfoTable.ucAppNum-1].aucAppZipLen, 4);
        ulLen = MAKEDWORD(temp[3], temp[2], temp[1], temp[0]);  //4BС��

        if (ulLen)
        {
            ulOffset = ulOffset+ulLen;

            ReadTmsFile(ID_TMS_VER_INFO, 0, &g_stRyxVer, sizeof(g_stRyxVer));
            g_stRyxVer.ulSoftLen = ulOffset + g_stTmsPrePackInfo.ulPkgHeadOffset;

            //st_RyxVer.ulSoftLen Ӧ��Ϊ��ǰʵ����Ҫ���ذ���ƫ�ƽ�����ַ
            //���������ϰ� g_stTmsPrePackInfo.ulPkgHeadOffset = 0

            //�������°汾��Ϣ
            WriteTmsFile(ID_TMS_VER_INFO, 0, &g_stRyxVer, sizeof(g_stRyxVer));
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetPkgHeadSetTx
// ���ܣ���ȡ�ֽ�ͷ��Ϣ
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������01��1B��
//
//-----------------------------------------------------------------------------
static short GetPkgHeadSetTx(unsigned char *out, unsigned short *outLen)
{
    unsigned char len, bcd[8];
    unsigned short offset = 0;
    unsigned long size = 0;
    short ret = 0;

    //���ĳ���  hex 2
    offset += 2;

    //orderCode ������   String  2��10��
    memcpy(out+offset, "11", 2);
    offset += 2;

    //posCATI   POS�ն˺�    String  8
    ret = RyxGetTerminalNO(out+offset, &len);
    if (TY_OK != ret)
    {
        memset(out+offset, '0', 8);
        len = 8;
    }
    offset += len;

    //posSN POS���к�    String  32
    ret = RyxGetSN(out+offset, &len);
    if (TY_OK != ret)
    {
        return TY_ERR;
    }
    offset += len;

    //�������� ����ǰ512�ֽ�ͷ��Ϣ

    //taskId    ����ID    String  8
    memcpy(out+offset, g_stRyxVer.aucSoftTaskId, 8);
    offset += 8;


    //oldVersion    �ɰ汾��    String  20
    ret = RyxGetSoftVersion(out+offset, &len);
    if (TY_OK != ret)
    {
        return TY_ERR;
    }
    offset += len;

    //newVersion    �°汾��    String  20
    memcpy(out+offset, g_stRyxVer.aucSoftVersion, 20);
    offset += 20;

    //type  ��������    String  1
    out[offset++] = '0';

    //start ��ʼλ(���ؿ�ʼλ�ã��ϵ�����)    String  8
    //��ʼ��ַ��0��ʼ
    //memset(out+offset, '0', 8);
    TRACE_LOG("g_stTmsPrePackInfo.ulPkgHeadOffset = %d", g_stTmsPrePackInfo.ulPkgHeadOffset);
    memset(bcd, 0, sizeof(bcd));
    IntToBcd(g_stTmsPrePackInfo.ulPkgHeadOffset, bcd, 4);
    BcdToAsc(bcd, (char*)out+offset, 4);
    offset += 8;

    //length    ���ȣ������ص���󳤶ȣ�    String  8
    //����512�ֽ���Ϣͷ
    size = 512;
    memset(bcd, 0, sizeof(bcd));
    IntToBcd(size, bcd, 4);
    BcdToAsc(bcd, (char*)out+offset, 4);
    offset += 8;

    //lrc   У��λ   Byte    1   ����
    out[offset] = GetXor(out+2, offset-2);
    offset++;

    //��䱨�ĳ���
    out[0] = (offset-2) >> 8;
    out[1] = (unsigned char)(offset-2);

    *outLen = offset;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetTmsAppDataSize
// ���ܣ���ȡ��ǰ����APP����С
// ������
// ���أ�
// ˵����
//
//-----------------------------------------------------------------------------
static short GetTmsAppDataSize(unsigned char *pucIn, unsigned long *pulOutOffset)
{
    unsigned char ucL = 0;
    unsigned char temp[32] = {0};
    unsigned short offset = 0;
    //short ret = 0;
    unsigned long ulOffset = 0;
    unsigned long ulLen = 0;

    TMS_PKG_HEAD_APP_INFO_TABLE s_stTmsPkgHeadAppInfoTable = {0}; //TMS��Ӧ���ֽ�ͷ�����Ϣ
    //ǩ����׼ƫ��
    offset += 373;

    TRACE("app_num = %d\r\n", pucIn[offset+2]);
    if ((pucIn[offset+2] < TMS_APP_MIN_NUM) || (pucIn[offset+2] > TMS_APP_MAX_NUM))
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_FIRM_APP_DATA_ERR);
        return TY_ERR;
    }

    //��ʼ��g_stTmsPkgHeadAppInfoTable
    memset((unsigned char*)&s_stTmsPkgHeadAppInfoTable, 0, sizeof(TMS_PKG_HEAD_APP_INFO_TABLE));

    //ǩ����־
    s_stTmsPkgHeadAppInfoTable.ucSignFlag = pucIn[offset];
    offset += 2;

    //app�����Ϣ
    ucL = 1 + pucIn[offset]*sizeof(TMS_PKG_HEAD_APP_INFO);
    memcpy((unsigned char*)&s_stTmsPkgHeadAppInfoTable.ucAppNum, pucIn+offset, ucL);
    //TRACESTRBUF("g_stTmsPkgHeadAppInfoTable", (unsigned char*)&s_stTmsPkgHeadAppInfoTable, sizeof(TMS_PKG_HEAD_APP_INFO_TABLE));

    //��ǰ�����̼�������Ϊ512�ֽ�ͷ + ��Ӧ�� + ��Ӧ�� + ��Ӧ��ZIP + ��Ӧ��ZIP
    //��ǰ����Դ�С����ƫ�ƽ�ֹ��ַ = ��Ӧ��ZIP��ʼƫ�� + ��Ӧ��ZIP��С
    if (s_stTmsPkgHeadAppInfoTable.ucAppNum >= 2)
    {
        memcpy(temp, &s_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[s_stTmsPkgHeadAppInfoTable.ucAppNum-1].aucAppZipOffset, 4);
        ulOffset = MAKEDWORD(temp[3], temp[2], temp[1], temp[0]);   //4BС��
        memcpy(temp, &s_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[s_stTmsPkgHeadAppInfoTable.ucAppNum-1].aucAppZipLen, 4);
        ulLen = MAKEDWORD(temp[3], temp[2], temp[1], temp[0]);  //4BС��
        if (ulLen)
        {
            *pulOutOffset = ulOffset+ulLen;
            //TRACE("��ϰ�ulOffset=0x%x\n", *pulOutOffset);
            return TY_OK;
        }
    }

    return TY_ERR;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetPkgHeadDealRx
// ���ܣ���ȡԴ�ļ���Ϣ������Ӧ����
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������01��1B��+������4�ֽ�Դ�ĵ���С��
//-----------------------------------------------------------------------------
static short GetPkgHeadDealRx(unsigned char *in, unsigned short inLen)
{
    unsigned char xor = 0;
    unsigned char bcd[16] = {0};
    unsigned char temp[32] = {0};
    unsigned short offset = 0;
    unsigned short len = 0;
    unsigned long ullen = 0;
    short ret = 0;
    unsigned long ulPackLen = LDDOWNLOAD_MAX_PACK_LEN;
    offset = 0;
    s_ucNeedUpdata = TRUE;

    ulPackLen = TmsGetPackLen();
    if ( inLen > ulPackLen+18)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }

    //���ĳ���
    len = MAKEWORD(in[offset], in[offset+1]);
    if ((len + 2) != inLen)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }
    offset += 2;

    //XORУ��
    xor = GetXor(in+2, inLen-3);
    if(in[inLen - 1] != xor)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_XOR_CHECK_ERR);
        return TY_ERR;
    }

    //responseCode  ��Ӧ��   String  2
    ret = RyxRealRespCode(in+offset);
    if (TY_OK != ret)
    {
        return ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR;
    }
    offset += 2;

    //dataLength    ���ݳ���    String  8
    AscToBcd((char*)in+offset, bcd, 8);
    len = BcdToInt(bcd, 4);
    offset += 8;
    //��Ϣͷ����
    if (len != 512)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_DOWNLOAD_DATA_ERR);
        return TY_ERR;
    }

    //ucPrePackId = 0
    //��ʱ��һ��512�ֽ� �����ǣ�1������������� ��2���Ϲ̼� ��3��LMA��TP20��ǰ�����ϰ�����ϴ�����ʹ�ã�

    //ucPrePackId = 1
    //��ϰ�����ģʽ ��ʱΪȥ���ر�������PN�Ĺ̼�

    //ucPrePackId = 2
    //LMA��TP20��ǰ�����ϰ�  ��ʱȥ������ϰ�ǰ512�ֽ�  ע�⣺�޴����� ����Ҫ��ģʽ

    //ucPrePackId = 0xFF
    //��ϰ�ǰ512�ֽں�������512�ֽ�ͷ ���Ѿ��������  ���Խ�����һ��
    TRACE_LOG("ucPrePackId = %d\r\n", g_stTmsPrePackInfo.ucPrePackId);
    if (0 == g_stTmsPrePackInfo.ucPrePackId)
    {
        if (0 == memcmp(in+offset, TMS_PRE_PACK_HEAD, strlen(TMS_PRE_PACK_HEAD)))
        {
            if (TY_OK != GetTmsDownloadAppInfo(in+offset))
            {
                UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
                UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_NO_SOFT_TO_DOWNLOAD);
                return ONLINE_DOWNLOAD_TERM_TYPE_ERR;//ONLINE_DOWNLOAD_TERM_TYPE_ERR TY_ERR
            }
        }
        else
        {
            if (TY_OK == TmsCheckPn(in+offset, (unsigned char *)DEV_PN))
            {
                ret = TmsPkgHeadDataDeal(in+offset);
                g_stTmsPrePackInfo.ucPrePackId = 0xFF;
                return ret;
            }
            else
            {
                //RYX��TP30LMA��TMSΪ�ϴ���
                //TMS��ϰ�ǰ���и�LMA�İ�
                //�µ�TMS�����⵽��Ϊ�����ն����� ֱ���ж�Ϊ�Ϲ̼�+��ϰ����ط���
                //�����������Բ��ô˴�����
                if (TY_OK != GetTmsAppDataSize((in+offset), &ullen))
                {
                    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
                    UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_FIRM_APP_DATA_ERR);
                    return TY_ERR;
                }

                //�����Ϊ����PN���ն����ͣ�  �������Ϲ̼�+��ϰ����� ��ƫ���Ϲ̼���С ȥ���غ������ϰ�
                //����Ϲ̼���ƫ�ƴ�С ���ڵ��������� �����Ϊ�ù̼���Ϊ�Ҵ����Ϲ̼�
                if (ullen >= g_stRyxVer.ulSoftLen)
                {
                    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
                    memset(temp, 0 ,sizeof(temp));
                    //sprintf((char *)temp, "����̼�Ϊ%s", SUBAPP_MID);
                    memcpy(temp, TIP_TMS_CHECK_SOFT, strlen(TIP_TMS_CHECK_SOFT));
                    GetExPN((char *)temp+strlen(TIP_TMS_CHECK_SOFT), NULL);
                    UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, (char*)temp);
                    s_ucNeedUpdata = false;
                    UIWaitKey(2000, 1);
                    return TY_ERR;
                }

                g_stTmsPrePackInfo.ulPkgHeadOffset = ullen;
                g_stTmsPrePackInfo.ucPrePackId = 2;
            }

        }
    }
    else if (1 == g_stTmsPrePackInfo.ucPrePackId)
    {
        //TRACE("TMS����������� >> ���ر������͵Ĺ̼��� PN = %s\r\n", SUBAPP_MID);
        ret = TmsPkgHeadDataDeal(in+offset);
        g_stTmsPrePackInfo.ucPrePackId = 0xFF;
        return ret;
    }
    else if (2 == g_stTmsPrePackInfo.ucPrePackId)
    {
        //TRACE("ƫ���Ϲ̼� >> ���غ���TMS��ϰ�\r\n");
        if (0 == memcmp(in+offset, TMS_PRE_PACK_HEAD, strlen(TMS_PRE_PACK_HEAD)))
        {
            //TRACE("��ǰΪTMS��ϰ�\r\n");

            if (TY_OK != GetTmsDownloadAppInfo(in+offset))
            {
                UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
                UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_NO_SOFT_TO_DOWNLOAD);
                return ONLINE_DOWNLOAD_TERM_TYPE_ERR;
            }
        }
        else
        {
            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
            UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_NO_SOFT_TO_DOWNLOAD);
            return TY_ERR;
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsGetPkgHead
// ���ܣ���ȡ�ֽ�ͷ��Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsGetPkgHead(int timeout)
{
    short ret = 0;

    //���������
    ret = TmsTxLDDownloadPackOp(GetPkgHeadSetTx, timeout);
    if (TY_OK != ret)
    {
        return ret;
    }

    //����8583��������
    ret = TmsRxLDDownloadPackOp(timeout, 0, GetPkgHeadDealRx);
    if (TY_OK != ret)
    {
        return ret;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsGetPrePack
// ���ܣ���ȡǰ��512�ֽ���Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsGetPrePack(int timeout)
{
    short ret = TY_OK;

    memset((unsigned char*)&g_stTmsPrePackInfo, 0, sizeof(TMS_PRE_PACK_INFO));

    while (0xFF != g_stTmsPrePackInfo.ucPrePackId)
    {
        //��ȡǰ512�ֽ�
        ret = TmsGetPkgHead(timeout);
        if ((TY_OK != ret) || (false == s_ucNeedUpdata))
        {
            //��ȡʧ��or����Ҫ���� �����˳�
            return ret;
        }
    }

    return ret;
}


//-----------------------------------------------------------------------------
// ���ƣ�IsZipFileDownload
// ���ܣ��Ƿ�֧��ѹ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
unsigned char IsZipFileDownload(void)
{
    unsigned char buff[4];
    unsigned long zipSize = 0;

    memcpy(buff, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[0].aucAppZipLen, 4);

    //4BС��
    zipSize = MAKEDWORD(buff[3], buff[2], buff[1], buff[0]);
    //TRACESTRBUF("buff", buff, 4);
    TRACE_LOG("zipSize = %d\r\n", zipSize);

    if (0 != zipSize)
    {
        return TRUE;
    }

    return false;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetOnlineAppFileDownloadInfo
// ���ܣ���ȡӦ�õ�������Ϣ
// ������AppType 0-����Ӧ��  1-ѹ��Ӧ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetOnlineAppFileDownloadInfo(unsigned char ucAppType)
{
    unsigned char i=0, ucUpdateAppOffset;
    unsigned char aucBuf[32], ucAppSizeBuf[4], ucUpdateOffsetBuf[4];
    unsigned long len = 0;

    s_ucNeedUpdata = TRUE;

    //Ĭ�����صĵ�1��Ӧ��Ϊ512�ֽ�ͷ+256ǩ����Ϣ
    ucUpdateAppOffset = 1;

    //�Ƚϸ���Ӧ�õ�MD5 ��TMSһ���������ļ� ���ұ��������+��Ӧ�� ����˳�����Ϊ���� + ��1 + ��2...��
    TRACE_LOG("g_stTmsPkgHeadAppInfoTable.ucAppNum = %d\r\n", g_stTmsPkgHeadAppInfoTable.ucAppNum);
    for (i=0;i<g_stTmsPkgHeadAppInfoTable.ucAppNum;i++)
    {
        memset(aucBuf, 0, sizeof(aucBuf));
        if ((0 == i) && (0 == g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].ucAppId))
        {
            Lib_GetVersion(aucBuf, sizeof(aucBuf), 4);
            len = MAKEDWORD(aucBuf[0], aucBuf[1], aucBuf[2], aucBuf[3]);
            TRACE_LOG("ulLen = %d\r\n", len);

            memset(aucBuf, 0, sizeof(aucBuf));
            GetAppMD5(FW_ADDR, len, aucBuf);
        }
        else if ((1 == i) && (1 == g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].ucAppId))
        {
            Lib_GetVersion(aucBuf, sizeof(aucBuf), 4);
            len = MAKEDWORD(aucBuf[0], aucBuf[1], aucBuf[2], aucBuf[3]);
            TRACE_LOG("len = %d\r\n", len);

            memset(aucBuf, 0, sizeof(aucBuf));
            GetAppMD5(FW_ADDR, len, aucBuf);
        }
        else
        {
            //��ʱ��֧�ֶ�Ӧ�� ֻ֧�֣���+�ӣ�2��Ӧ��
            //�����������Ӧ�� ��Ϊ���쳣���
            
            //  FUN_IN;
            memset((unsigned char*)&g_stTmsAppDownloadInfo, 0, sizeof(TMS_APP_DOWNLOAD_INFO));
            return TY_ERR;
        }

        char test[64] = {0};
        memset(test, 0, sizeof(test));
        BcdToAsc(aucBuf, test, 16);
        TRACE_LOG("%s:%s", "aucBuf", test);
        memset(test, 0, sizeof(test));
        BcdToAsc(g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppmd5, test, 16);
        TRACE_LOG("%s:%s", "AppCmd5", test);
        //����Ӧ��MD5��TMSӦ��MD5�Ƚ�
#if 0
        if (0 != memcmp(aucBuf, g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppmd5, 16))
#endif
        {
            TRACE_LOG("Cur app need upgrade\r\n");

            if (ucAppType)
            {
                //ZIPӦ��
                g_stTmsAppDownloadInfo.ucUpdateZipFlag = TRUE;
                memcpy(ucAppSizeBuf, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppZipLen, 4);
                memcpy(ucUpdateOffsetBuf, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppZipOffset, 4);
            }
            else
            {
                //����Ӧ��
                g_stTmsAppDownloadInfo.ucUpdateZipFlag = false;
                memcpy(ucAppSizeBuf, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppLen, 4);
                memcpy(ucUpdateOffsetBuf, &g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].aucAppOffset, 4);
            }

            //������־ + Ӧ��ID + ��ǰӦ�ô�С + ��Ӧ�ô�С + ��ǰӦ�õ�ַƫ�� + ƫ�ƽ�����ַ +��ǰ��Ҫ����Ӧ����
            g_stTmsAppDownloadInfo.ucUpdateFlag = TRUE;
            g_stTmsAppDownloadInfo.ucAppId[ucUpdateAppOffset] = g_stTmsPkgHeadAppInfoTable.stTmsPkgHeadAppInfo[i].ucAppId;
            g_stTmsAppDownloadInfo.ulUpdateAppSize[ucUpdateAppOffset] = MAKEDWORD(ucAppSizeBuf[3], ucAppSizeBuf[2], ucAppSizeBuf[1], ucAppSizeBuf[0]);  //4BС��
            g_stTmsAppDownloadInfo.ulAppSumSize += g_stTmsAppDownloadInfo.ulUpdateAppSize[ucUpdateAppOffset];
            g_stTmsAppDownloadInfo.ulUpdateOffset[ucUpdateAppOffset] = MAKEDWORD(ucUpdateOffsetBuf[3], ucUpdateOffsetBuf[2], ucUpdateOffsetBuf[1], ucUpdateOffsetBuf[0]);   //4BС��
            g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[ucUpdateAppOffset] = g_stTmsAppDownloadInfo.ulUpdateOffset[ucUpdateAppOffset] + g_stTmsAppDownloadInfo.ulUpdateAppSize[ucUpdateAppOffset];

            TRACE_LOG("ucUpdateAppOffset = %d\r\n", ucUpdateAppOffset);
            TRACE_LOG("ucAppNum = %d\r\n", g_stTmsAppDownloadInfo.ucAppNum);
            TRACE_LOG("ulUpdateAppSize = %d\r\n", g_stTmsAppDownloadInfo.ulUpdateAppSize[ucUpdateAppOffset]);
            TRACE_LOG("ulUpdateOffset  = 0x%x\r\n", g_stTmsAppDownloadInfo.ulUpdateOffset[ucUpdateAppOffset]);
            TRACE_LOG("ulUpdateOffsetEnd  = 0x%x\r\n", g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[ucUpdateAppOffset]);

            g_stTmsAppDownloadInfo.ucAppNum += 1;
            ucUpdateAppOffset += 1;
        }
    }

    //�г�����Ҫ����
    if (TRUE == g_stTmsAppDownloadInfo.ucUpdateFlag)
    {
        if (g_stTmsPkgHeadAppInfoTable.ucSignFlag)
        {
            //��Ҫ����ǩ����Ϣ
            //��512�ֽ�ͷ+256ǩ����Ϣ������1��Ӧ�ý�������
            g_stTmsAppDownloadInfo.ulUpdateAppSize[0] = 512+256;
        }
        else
        {
            //������512�ֽ�ͷ������1��Ӧ�ý�������
            g_stTmsAppDownloadInfo.ulUpdateAppSize[0] = 512;
        }

        g_stTmsAppDownloadInfo.ulAppSumSize += g_stTmsAppDownloadInfo.ulUpdateAppSize[0];
        g_stTmsAppDownloadInfo.ulUpdateOffset[0] = 0;   //�̶�ƫ��
        g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[0] = g_stTmsAppDownloadInfo.ulUpdateAppSize[0]; //ƫ�ƽ�����ַ
        g_stTmsAppDownloadInfo.ucAppNum += 1;
        g_stTmsAppDownloadInfo.ucAppId[0] = 0xFF;       //����Ӧ�� �����ͻ ID=0xFF



        //�������ϰ� ���¼�����Ҫ���ص�Ӧ��ƫ�Ƶ�ַ
        //������ϰ� g_stTmsPrePackInfo.ulPkgHeadOffset = 0;
        for (i=0; i<g_stTmsAppDownloadInfo.ucAppNum; i++)
        {
            g_stTmsAppDownloadInfo.ulUpdateOffset[i] += g_stTmsPrePackInfo.ulPkgHeadOffset; //�̶�ƫ��
            g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[i] += g_stTmsPrePackInfo.ulPkgHeadOffset; //ƫ�ƽ�����ַ
        }
    }
    else
    {
        //��ǰ������Ҫ����
        s_ucNeedUpdata = false;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�DownloadBinSetTx
// ���ܣ�����Ӧ���ļ��������
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������02��1B��+ƫ�Ƶ�ַ��4B��+����Դ�ļ����ȣ�2B��
//-----------------------------------------------------------------------------
static short DownloadAppSetTx(unsigned char *pucOut, unsigned short *pusOutLen)
{
    unsigned char ucLen, aucBcd[8];
    unsigned short usOffset = 0;
    unsigned long usSize, ulTotLen, ulOffset;
    short sRC;
    unsigned long ulTmsPackLen = LDDOWNLOAD_MAX_PACK_LEN;
    //��ǰӦ���ļ���С������ƫ��
    ulTotLen = g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[g_stTmsAppDownloadInfo.ucUpdateAppCnt];
    ulOffset = g_stTmsAppDownloadInfo.ulUpdateOffset[g_stTmsAppDownloadInfo.ucUpdateAppCnt];
    if (ulOffset > ulTotLen)
    {
        //  FUN_IN;
        return TY_ERR;
    }

    //���ĳ���  hex 2
    usOffset += 2;

    //orderCode ������   String  2��10��
    memcpy(pucOut+usOffset, "11", 2);
    usOffset += 2;

    //posCATI   POS�ն˺�    String  8
    sRC = RyxGetTerminalNO(pucOut+usOffset, &ucLen);
    if (TY_OK != sRC)
    {
        memset(pucOut+usOffset, '0', 8);
        ucLen = 8;
    }
    usOffset += ucLen;

    //posSN POS���к�    String  32
    sRC = RyxGetSN(pucOut+usOffset, &ucLen);
    if (TY_OK != sRC)
    {
        return TY_ERR;
    }
    usOffset += ucLen;

    //��������

    //taskId    ����ID    String  8
    memcpy(pucOut+usOffset, g_stRyxVer.aucSoftTaskId, 8);
    usOffset += 8;

    //oldVersion    �ɰ汾��    String  20
    sRC = RyxGetSoftVersion(pucOut+usOffset, &ucLen);
    if (TY_OK != sRC)
    {
        return TY_ERR;
    }
    usOffset += ucLen;

    //newVersion    �°汾��    String  20
    memcpy(pucOut+usOffset, g_stRyxVer.aucSoftVersion, 20);
    usOffset += 20;


    //type  ��������    String  1
    pucOut[usOffset++] = '0';

    //ƫ�Ƶ�ַ
    //start ��ʼλ(���ؿ�ʼλ�ã��ϵ�����)    String  8
    IntToBcd(ulOffset, aucBcd, 4);
    BcdToAsc(aucBcd, (char*)pucOut+usOffset, 4);
    usOffset += 8;

    //����Դ�ļ�����
    //length    ���ȣ������ص���󳤶ȣ�    String  8
    ulTmsPackLen = TmsGetPackLen();
    usSize = ulTotLen - ulOffset;
    usSize = MIN(usSize, ulTmsPackLen);
    IntToBcd(usSize, aucBcd, 4);
    BcdToAsc(aucBcd, (char*)pucOut+usOffset, 4);
    usOffset += 8;

    //lrc   У��λ   Byte    1   ����
    pucOut[usOffset] = GetXor(pucOut+2, usOffset-2);
    usOffset++;


    //��䱨�ĳ���
    pucOut[0] = (usOffset-2) >> 8;
    pucOut[1] = (unsigned char)(usOffset-2);

    *pusOutLen = usOffset;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�DownloadBinDealRx
// ���ܣ�����Դ�ļ�������Ӧ����
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������02��1B��+Դ�ļ�+�ð�Դ�ļ����ֵXor08��1B��
//-----------------------------------------------------------------------------
static short DownloadAppDealRx(unsigned char *pucIn, unsigned short usInLen)
{
    unsigned char ucXOR, aucBcd[16];
    unsigned short usOffset, usLen;
    short sRC;
    unsigned long ulTmsPackLen = LDDOWNLOAD_MAX_PACK_LEN;
    usOffset = 0;

    ulTmsPackLen = TmsGetPackLen();
    if ( usInLen > (ulTmsPackLen + 18))
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }

    //���ĳ���
    usLen = MAKEWORD(pucIn[usOffset], pucIn[usOffset+1]);
    if ((usLen + 2) != usInLen)
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        return TY_ERR;
    }
    usOffset += 2;

    //XORУ��
    ucXOR = GetXor(pucIn+2, usInLen-3);
    if(pucIn[usInLen - 1] != ucXOR)
    {
        // TRACE("XOR = %x\r\n", ucXOR);
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_XOR_CHECK_ERR);
        return TY_ERR;
    }

    //responseCode  ��Ӧ��   String  2
    sRC = RyxRealRespCode(pucIn+usOffset);
    if (TY_OK != sRC)
    {
        //return TY_ERR;
        return ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR;
    }
    usOffset += 2;

    //dataLength    ���ݳ���    String  8
    AscToBcd((char*)pucIn+usOffset, aucBcd, 8);
    usLen = BcdToInt(aucBcd, 4);
    usOffset += 8;

    //����Դ�ļ�
    if ((g_stTmsAppDownloadInfo.ulUpdateOffset[g_stTmsAppDownloadInfo.ucUpdateAppCnt]+usLen) > (g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[g_stTmsAppDownloadInfo.ucUpdateAppCnt]))
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_DOWNLOAD_DATA_ERR);
        return TY_ERR;
    }

    //����ǵ�һ�������Ȳ���Ӧ�ñ����� 512K(APP+����+�ϵ�)
    if (0 == g_stTmsAppDownloadInfo.ulAppSumProgress)
    {
        //��ɾ�����ݹ̼����ļ�
        DeleteTmsSoft();
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
    }

    //�洢���صĹ̼�����ʧ��
    if (TY_OK != WriteTmsSoft(g_stTmsAppDownloadInfo.ulAppSumProgress, pucIn + usOffset, usLen))
    {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_DOWNLOAD_DATA_ERR);
        return TY_ERR;
    }

    TRACE_LOG("sumProgress = %d, write len = %d", g_stTmsAppDownloadInfo.ulAppSumProgress, usLen);

    g_stTmsAppDownloadInfo.ulUpdateOffset[g_stTmsAppDownloadInfo.ucUpdateAppCnt] += usLen;
    g_stTmsAppDownloadInfo.ulAppSumProgress += usLen;

    return TY_OK;
}


//-----------------------------------------------------------------------------
// ���ƣ�TmsGetZipFile
// ���ܣ�TMS����Ӧ���ļ� ֧�ֶϵ�����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsDownloadApp(int timeout)
{
    unsigned char i;
    unsigned long ulLen = 0;
    short ret;
    static unsigned char s_ucTmsAppDownloadCnt = 0;
    unsigned char RetryTime = 0;//���Դ���

    TRACE_LOG("total app size:%d\n", g_stTmsAppDownloadInfo.ulAppSumSize);
    TRACE_LOG("Total number of app:%d\n", g_stTmsAppDownloadInfo.ucAppNum);
    TRACE_LOG("Number of apps downloaded:%d\n", g_stTmsAppDownloadInfo.ucUpdateAppCnt);

    //Ŀǰ���ֻ֧����+�� 2��Ӧ��
    //���ռ��С = ��+��Ӧ������+512��Ϣͷ+ǩ��
    if (g_stTmsAppDownloadInfo.ulAppSumSize > (TMS_APP_MAX_SIZE+512+256))
    {
        return TY_ERR;
    }

    for (i=0;i<g_stTmsAppDownloadInfo.ucAppNum;i++)
    {
        ulLen += g_stTmsAppDownloadInfo.ulUpdateAppSize[i];
    }

    //�ж�Դ�ļ���С�Ƿ�һ�£��ϵ�λ���Ƿ�Խ��
    if ((ulLen != g_stTmsAppDownloadInfo.ulAppSumSize) ||
        (g_stTmsAppDownloadInfo.ulAppSumProgress > g_stTmsAppDownloadInfo.ulAppSumSize))
    {
        //����Զ�������ļ���Ϣ��¼ҳ
        EraseTmsFile(ID_TMS_DOWNLOAD_INFO);
        memset((unsigned char*)&g_stTmsAppDownloadInfo, 0, sizeof(TMS_APP_DOWNLOAD_INFO));
        return TY_ERR;
    }

    TRACE_LOG("Downloaded:%d\n", g_stTmsAppDownloadInfo.ulAppSumProgress);

    //���ض��appӦ��
    for (;g_stTmsAppDownloadInfo.ucUpdateAppCnt<g_stTmsAppDownloadInfo.ucAppNum; g_stTmsAppDownloadInfo.ucUpdateAppCnt++)
    {
        TRACE_LOG("Current downloading %dth app\n", g_stTmsAppDownloadInfo.ucUpdateAppCnt);
        while (g_stTmsAppDownloadInfo.ulUpdateOffset[g_stTmsAppDownloadInfo.ucUpdateAppCnt] < g_stTmsAppDownloadInfo.ulUpdateOffsetEnd[g_stTmsAppDownloadInfo.ucUpdateAppCnt])
        {
            //���������
            ret = TmsTxLDDownloadPackOp(DownloadAppSetTx, NET_MAX_TX_TIME);
            if (TY_OK != ret)
            {
                s_ucTmsAppDownloadCnt = 0;
                WriteTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
                return ret;
            }

            //����8583��������
            ret = TmsRxLDDownloadPackOp(NET_MAX_RX_TIME, 0, DownloadAppDealRx);
            if(ret == UI_INPUT_CANCEL)
            {
                //�û������˳�ȡ��
                SaveTmsSoft();
                WriteTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
                return ret;
            }
            else if (TY_OK != ret)
            {
                if (RetryTime < TMS_DOWNLOAD_MAX_RETRY_TIME)
                {
                    // TRACE("app download retry, RetryTime = %d", RetryTime);
                    RetryTime ++;
                    UIWireNetTcpLink(NET_MAX_TCPLINK_TIME);
                    continue;
                }
                s_ucTmsAppDownloadCnt = 0;
                SaveTmsSoft();
                WriteTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
                return ret;
            }
            RetryTime = 0;

            //Զ�����ؽ�����ʾ
            DownloadPlanDis(g_stTmsAppDownloadInfo.ulAppSumProgress, g_stTmsAppDownloadInfo.ulAppSumSize, MAX_COM_LINES-1);

            //TMSÿ����10�� ����ϵ���Ϣ
            //�ε�غ͹ػ��Ȳ���  Ҳ���Զϵ�����
            s_ucTmsAppDownloadCnt++;
            if (s_ucTmsAppDownloadCnt>=10)
            {
                s_ucTmsAppDownloadCnt = 0;
                SaveTmsSoft();
                WriteTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
            }
        }

    }

    //ȫ��������� �洢�ϵ� ��ֹ�����쳣
    SaveTmsSoft();
    WriteTmsFile(ID_TMS_DOWNLOAD_INFO, 0, &g_stTmsAppDownloadInfo, sizeof(TMS_APP_DOWNLOAD_INFO));
    TRACE_LOG("Downloaded:%d\n", g_stTmsAppDownloadInfo.ulAppSumProgress);
    TRACE_LOG("Total app size:%d\n", g_stTmsAppDownloadInfo.ulAppSumSize);

    s_ucTmsAppDownloadCnt = 0;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsDynamicLibDownload
// ���ܣ�TMS��̬������
// ������
// ���أ�*updateFlag: FLASE �����³���  TRUE ��Ҫ�������³���
// ˵����֧�ֶϵ�����
//-----------------------------------------------------------------------------
short TmsDynamicLibDownload(int timeout, unsigned char *updateFlag)
{
    unsigned char zipFlag = 0;
    short ret = 0;

    *updateFlag = false;

    //1.�ж��Ƿ��жϵ���Ϣ
    if (TY_OK != GetFlashTmsAppDownloadInfo())
    {
        //1.1��ȡ�ֽ�ͷ��Ϣ
        ret = TmsGetPrePack(timeout);
        if ((TY_OK != ret) || (false == s_ucNeedUpdata))
        {
            //��ȡʧ��or����Ҫ���� �����˳�
            TRACE_LOG("read failed, not need upgrade");
            return ret;
        }

        //1.2��ȡӦ�õ�������Ϣ �ж��Ƿ���Ҫ����
        zipFlag = IsZipFileDownload();
        ret = GetOnlineAppFileDownloadInfo(zipFlag);
        if ((TY_OK != ret) || (false == s_ucNeedUpdata))
        {
            TRACE_LOG("s_ucNeedUpdata = %d, ret = %d\n", s_ucNeedUpdata, ret);
            return ret;
        }
    }

    //2.Ӧ������ ֧�ֶϵ�����
    ret = TmsDownloadApp(timeout);
    if (TY_OK != ret)
    {
        return ret;
    }

    //3.д����ر�־ TMS��������Ϣ����4K��

    //4.����ϵ���Ϣ
    //����Զ�������ļ���Ϣ��¼ҳ
    EraseTmsFile(ID_TMS_DOWNLOAD_INFO);
    memset((unsigned char*)&g_stTmsAppDownloadInfo, 0, sizeof(TMS_APP_DOWNLOAD_INFO));

    *updateFlag = TRUE;

    return TY_OK;
}



