//-----------------------------------------------------------------------------
// ��Ȩ���� (C)2016, �人������Ϣ��ҵ�ɷ����޹�˾��
//
// �ļ����ƣ�����ģ��tms��������
// �ļ���ʶ��
// ����ժҪ��
// ����˵����
// ��ǰ�汾��
// ��    �ߣ� Jma/�人����
// ������ڣ� 2020/4/22
//
// �޸ļ�¼1��
// �޸����ڣ�
// �� �� �ţ�
// �� �� �ˣ�
// �޸����ݣ�
// �޸ļ�¼2
//-----------------------------------------------------------------------------

#include "Tms_Moudle.h"

#include "Common.h"
#include "Communication.h"
#include "Language.h"
#include "M_NetInterface.h"
#include "ParamManage.h"
#include "Tms_DL_ZipFileDownload.h"
#include "Tms_LongDisDownload.h"
#include "Tms_Ryx.h"
#include "Ui.h"

// ģ�鵥����Ϣ��Ԫ512�ֽں���ͨ��512�ֽ�ͷ ���Ѿ��������  ���Խ�����һ��
TMS_PRE_PACK_INFO g_stTmsMoudlePrePackInfo = {0};

// ģ�������Ϣ  ����TMS ģ��̼�����ʹ��
ST_TMS_MOUDLE_INFO g_stTmsMoudleInfo = {0};

// TY TMSԶ��������Ϣ��¼���ϵ���Ϣ
TMS_MOUDLE_DOWNLOAD_INFO g_stMoudleDownloadInfo = {0};

static unsigned char s_ucNeedUpdata = TRUE;

// �洢ģ��̼����ļ�
static int s_fd_ModuleSoft = -1;
//-----------------------------------------------------------------------------
// ���ƣ�ReadModuleSoft
// ���ܣ���ȡģ��̼��ļ�
// ������   offset     λ�õ�ƫ��ֵ
//       para       �洢��ȡ���ݵ�ַ
//       paraSize   ��ȡ���ݴ�С
// ���أ���������0�����򷵻�<0
// ˵�����ļ�û�д򿪻��Զ��򿪲���ȡ����ȡ�ɹ�����ر��ļ�
//-----------------------------------------------------------------------------
int ReadModuleSoft(int offset, void *para, int paraSize) {
    if ((para == NULL) || (paraSize <= 0)) {
        return TYERR_PARAMETER;
    }

    // �ļ�û�д�����Ҫ��
    if (s_fd_ModuleSoft < 0) {
        s_fd_ModuleSoft = Lib_FileOpen(TMS_MODULE_FILE, LFS_O_RDWR | LFS_O_CREAT);
    }

    // ��ʧ��
    if (s_fd_ModuleSoft < 0) {
        s_fd_ModuleSoft = -1;
        return TY_ERR;
    }

    // �ļ��Ѿ�������λ��
    if (Lib_FileSeek(s_fd_ModuleSoft, offset, LFS_SEEK_SET) < 0) {
        Lib_FileClose(s_fd_ModuleSoft);
        s_fd_ModuleSoft = -1;
        return TY_ERR;
    }

    if (Lib_FileRead(s_fd_ModuleSoft, (unsigned char *)para, paraSize) < 0) {
        Lib_FileClose(s_fd_ModuleSoft);
        s_fd_ModuleSoft = -1;
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�WriteModuleSoft
// ���ܣ�д��ģ��̼��ļ�
// ������   offset     λ�õ�ƫ��ֵ
//       para       д�����ݵ�ַ
//       paraSize   д�����ݴ�С
// ���أ���������0�����򷵻�<0
// ˵�����ļ�û�д򿪻��Զ��򿪲�д�룬д��ɹ�����ر��ļ�
//-----------------------------------------------------------------------------
int WriteModuleSoft(int offset, void *para, int paraSize) {
    if ((para == NULL) || (paraSize <= 0)) {
        return TYERR_PARAMETER;
    }

    // �ļ�û�д�����Ҫ��
    if (s_fd_ModuleSoft < 0) {
        s_fd_ModuleSoft = Lib_FileOpen(TMS_MODULE_FILE, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
    }

    // ��ʧ��
    if (s_fd_ModuleSoft < 0) {
        s_fd_ModuleSoft = -1;
        return TY_ERR;
    }

    if (Lib_FileWrite(s_fd_ModuleSoft, (unsigned char *)para, paraSize) < 0) {
        Lib_FileClose(s_fd_ModuleSoft);
        s_fd_ModuleSoft = -1;
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�SaveModuleSoft
// ���ܣ�����ģ��̼��ļ�
// ������void
// ���أ�void
// ˵�����ļ�����ر��ļ�
//-----------------------------------------------------------------------------
void SaveModuleSoft(void) {
    if (s_fd_ModuleSoft > 0) {
        Lib_FileClose(s_fd_ModuleSoft);
        s_fd_ModuleSoft = -1;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�DeleteModuleSoft
// ���ܣ�ɾ��ģ��̼��ļ�
// ������void
// ���أ�void
// ˵�����ļ�����ر��ļ���ɾ��
//-----------------------------------------------------------------------------
void DeleteModuleSoft(void) {
    if (s_fd_ModuleSoft > 0) {
        Lib_FileClose(s_fd_ModuleSoft);
        s_fd_ModuleSoft = -1;
    }

    Lib_FileRemove(TMS_MODULE_FILE);
}

static short TmsMoudleDisSta(unsigned char *pucIn) {
    short ret = 0;

    // FixBug, ���⴦��,ģ������ʱ����01��ʾ����������
    if (pucIn[0] == '0' && pucIn[1] == '1') {
        s_ucNeedUpdata = false;
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, "01 No Download Task.");
        UIWaitKey(3000, 1);
        return TY_OK;
    } else if (pucIn[0] == '0' && pucIn[1] == '2') {
        s_ucNeedUpdata = false;
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, "02 Latest version firmware");
        UIWaitKey(3000, 1);
        return TY_OK;
    }

    ret = RyxRealRespCode(pucIn);
    if (ret == TY_OK) {
        s_ucNeedUpdata = TRUE;
    } else {
        s_ucNeedUpdata = false;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�MD5EncryptLrc
// ���ܣ����հ�У����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short MD5EncryptLrc(unsigned char *pucIn, unsigned short usInLen, unsigned char *pucOut) {
    unsigned char aucMD5[32] = {0};
    unsigned char vector[8] = {0};

    if ((NULL == pucIn) || (0 == usInLen) || (NULL == pucOut)) {
        return TY_ERR;
    }

    memset(aucMD5, 0, sizeof(aucMD5));
    if (TY_OK != Lib_MD5(pucIn, usInLen, aucMD5)) {
        return TY_ERR;
    }

    Lib_AlgDes(vector, (unsigned char *)TMS_MOUDLE_MD5_ENCRYPT_KEY, aucMD5, 16, MODE_ECB | ENCRYPTION | DOUBLE_KEY);

    memcpy(pucOut, aucMD5, 4);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleRxPackVerify
// ���ܣ����հ�У����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsMoudleRxPackVerify(unsigned char *pucIn, unsigned short usInLen) {
    unsigned char aucMD5[32] = {0};
    unsigned short usLen;
    short sRc;
    unsigned long ulTmsPackLen = LDDOWNLOAD_MAX_PACK_LEN;

    ulTmsPackLen = TmsGetPackLen();
    if (usInLen > (ulTmsPackLen + 10)) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        TRACE_LOG("recv len error");
        return TY_ERR;
    }

    // ���ĳ��� HEX  2   ��ˣ�������������
    usLen = MAKEWORD(pucIn[0], pucIn[1]);
    if ((usLen + 2) != usInLen) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
        TRACE_LOG("payload len error");
        return TY_ERR;
    }

    // lrc   У������    HEX 4   ǰ���������ݵ�MD5ֵ��������ȡǰ4�ֽ�
    memset(aucMD5, 0, sizeof(aucMD5));
    if (TY_OK != MD5EncryptLrc(pucIn + 2, usLen - 4, aucMD5)) {
        TRACE_LOG("md5 encryptlrc error");
        return TY_ERR;
    }

    if (0 != memcmp(pucIn + usLen + 2 - 4, aucMD5, 4)) {
        // TRACESTRBUF("Rx md5", pucIn+usLen+2-4, 4);
        // TRACESTRBUF("aucMD5", aucMD5, 16);
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_XOR_CHECK_ERR);
        TRACE_LOG("xor check error");
        return TY_ERR;
    }

    // ��Ӧ��
    sRc = TmsMoudleDisSta(pucIn + 2);
    if (TY_OK != sRc) {
        TRACE_LOG("dis sta error");
    }

    return sRc;
}

//-----------------------------------------------------------------------------
// ���ƣ�PackMoudleTxInfo
// ���ܣ�ģ����Ϣ���
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short PackMoudleTxInfo(unsigned char module) {
    unsigned char ver[128] = {0};
    unsigned short len = 0;
    short ret = 0;

    memset((unsigned char *)&g_stTmsMoudleInfo, 0, sizeof(g_stTmsMoudleInfo));

    switch (module) {
        case DL_GPRS:
            memcpy((unsigned char *)&g_stTmsMoudleInfo.aucPn, MOUDLE_MID_GPRS, strlen(MOUDLE_MID_GPRS));
            len = sizeof(g_stTmsMoudleInfo.aucPnVer);
            ret = Lib_GetVersion((unsigned char *)&g_stTmsMoudleInfo.aucPnVer, len, 0);
            if (ret <= 0) {
                TRACE_LOG("module = %d, ret = %d, len = %d", module, ret, len);
                return TY_ERR;
            }
            break;

        case DL_WIFI:
            memcpy((unsigned char *)&g_stTmsMoudleInfo.aucPn, MOUDLE_MID_WIFI, strlen(MOUDLE_MID_WIFI));
            len = sizeof(ver);
            ret = Lib_WifiGetVersion((char *)ver, &len);
            if ((TY_OK != ret) || (0 == len)) {
                TRACE_LOG("module = %d, ret = %d, len = %d", module, ret, len);
                return TY_ERR;
            }

            // ������󳤶�ֻȡ�������ĳ���
            if (len > sizeof(g_stTmsMoudleInfo.aucPnVer)) {
                len = sizeof(g_stTmsMoudleInfo.aucPnVer);
            }

            memcpy(g_stTmsMoudleInfo.aucPnVer, ver, len);
            break;

        case DL_SCHIP:
            memcpy((unsigned char *)&g_stTmsMoudleInfo.aucPn, MOUDLE_MID_SCHIP, strlen(MOUDLE_MID_SCHIP));
            len = sizeof(g_stTmsMoudleInfo.aucPnVer);
            ret = Lib_GetVersion((unsigned char *)&g_stTmsMoudleInfo.aucPnVer, len, 2);
            if (ret <= 0) {
                TRACE_LOG("module = %d, ret = %d, len = %d", module, ret, len);
                return TY_ERR;
            }
            // ��оƬ��512�ֽ�ͷ
            g_stTmsMoudleInfo.ucPkgHeadFlag = 1;
            // ��оƬ�汾ƥ�䷽ʽ Ϊ���ƥ��
            g_stTmsMoudleInfo.ucVerMatchMode = 1;
            break;

        case DL_FILE:
            memcpy((unsigned char *)&g_stTmsMoudleInfo.aucPn, MOUDLE_MID_FILE, strlen(MOUDLE_MID_FILE));
            len = sizeof(g_stTmsMoudleInfo.aucPnVer);
            ret = Lib_GetVersion((unsigned char *)&g_stTmsMoudleInfo.aucPnVer, len, 4);
            if (ret <= 0) {
                TRACE_LOG("get version is : %s", (unsigned char *)&g_stTmsMoudleInfo.aucPnVer);
                TRACE_LOG("module = %d, ret = %d, len = %d", module, ret, len);
                return TY_ERR;
            }
            break;

        default:
            return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleInfoSetTx
// ���ܣ�ģ����Ϣ��ȡָ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsMoudleInfoSetTx(unsigned char *pucOut, unsigned short *pusOutLen) {
    unsigned char ucLen = 0;
    unsigned char aucTmp[64] = {0};
    unsigned short usOffset = 0;

    usOffset = 2;

    // ������
    memset(pucOut + usOffset, '0', 2);
    usOffset += 2;

    // sn�� String  32   �����Ҳ�0
    memset(pucOut + usOffset, 0, 32);
    ucLen = Lib_ReadSn(aucTmp, sizeof(aucTmp));
    if (ucLen > 0) {
        if (ucLen > 32) {
            return TY_ERR;
        }
        memcpy(pucOut + usOffset, aucTmp, ucLen);
    }
    usOffset += 32;

    // posPn ģ��PN�� String  8   ��������Ҳ�0
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucPn, 8);
    usOffset += 8;

    // ����汾��   String  44  ��������Ҳ�0
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucPnVer, 44);
    usOffset += 44;

    // ���ĳ���  HEX 2 ���
    pucOut[0] = (unsigned char)((usOffset - 2 + 4) >> 8);
    pucOut[1] = (unsigned char)(usOffset - 2 + 4);

    TRACE_LOG("usOffset = %d, pucOut[0] = %02X, pucOut[1] = %02X\r\n", usOffset, pucOut[0], pucOut[1]);

    // lrc   У������    HEX 4   ǰ���������ݵ�MD5ֵ��������ȡǰ4�ֽ�
    if (TY_OK != MD5EncryptLrc(pucOut + 2, usOffset - 2, pucOut + usOffset)) {
        return TY_ERR;
    }
    usOffset += 4;

    *pusOutLen = usOffset;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleInfoDealRx
// ���ܣ�ģ����Ϣ��ȡָ����ս���
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsMoudleInfoDealRx(unsigned char *pucIn, unsigned short usInLen) {
    // unsigned char aucRtc[12];
    unsigned short usOffset = 0;
    short sRC;

    // ���ձ��ĺϷ���У��

    sRC = TmsMoudleRxPackVerify(pucIn, usInLen);
#if 0  //"ǩ���ɹ�������ݣ�ǩ��ʧ�ܸ���ʱ��"
    //��ݻ�ȡ�������
    if (usInLen > 66)
    {
        usYear = MAKEWORD(pucIn[usOffset+62], pucIn[usOffset+62+1]);
        if ((usYear>=0x2020) && (usYear < 0x2037))
        {
            //��ȡRTC��ǰʱ�䣬�������������
            aucRtc[0] = 0x20;
            GetRTCTim(aucRtc+1);
            if (g_ucTmsMoudleTimesUpdateSign == 1)
            {
                //ǩ��ʧ�ܸ���ʱ��
                // FUN_IN;
                memcpy(aucRtc, pucIn+usOffset+62, 7);
                SetRtcTim(aucRtc);
            }
            else
            {
                //ǩ���ɹ��������
                //�Ƚ�������
                if (0 != memcmp(aucRtc, pucIn+usOffset+62, 2))
                {
                    // FUN_IN;
                    memcpy(aucRtc, pucIn+usOffset+62, 2);
                    SetRtcTim(aucRtc);
                }
            }
        }
    }
    TRACESTRBUF("YEAR------", pucIn+usOffset+62, 7);
#endif
    if ((TY_OK != sRC) || (FALSE == s_ucNeedUpdata)) {
        return sRC;
    }
    usOffset += 4;

    // ��ֹ�汾��   String  44  �����Ҳ�0
    memcpy((unsigned char *)&g_stTmsMoudleInfo.aucPnEndVer, pucIn + usOffset, sizeof(g_stTmsMoudleInfo.aucPnEndVer));
    usOffset += 44;
    // TRACESTRBUF("aucPnEndVer", (unsigned char *)&g_stTmsMoudleInfo.aucPnEndVer, sizeof(g_stTmsMoudleInfo.aucPnEndVer));

    // ����ID  String  10  ���㣬��߲�00h
    memcpy((unsigned char *)&g_stTmsMoudleInfo.aucTaskId, pucIn + usOffset, sizeof(g_stTmsMoudleInfo.aucTaskId));
    usOffset += 10;
    // TRACESTRBUF("aucTaskId", (unsigned char *)&g_stTmsMoudleInfo.aucTaskId, sizeof(g_stTmsMoudleInfo.aucTaskId));

    // ģ�������   HEX 4   ���
    g_stTmsMoudleInfo.ulMoudleSize = MAKEDWORD(pucIn[usOffset], pucIn[usOffset + 1], pucIn[usOffset + 2], pucIn[usOffset + 3]);
    usOffset += 4;
    TRACE_LOG("g_stTmsMoudleInfo.ulMoudleSize = %d\r\n", g_stTmsMoudleInfo.ulMoudleSize);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleDevInfo
// ���ܣ�ģ����Ϣ��ȡ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsMoudleDevInfo(int timeout, unsigned char *updateFlag) {
    short ret = 0;
    ST_TMS_MOUDLE_INFO stTmsMoudleInfoTemp = {0};

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TMS_GET_MODULE_INFO);

    s_ucNeedUpdata = false;
    *updateFlag = false;

    // ��������
    ret = TmsTxLDDownloadPackOp(TmsMoudleInfoSetTx, timeout);
    if (TY_OK != ret) {
        return ret;
    }

    // ��Ӧ����
    ret = TmsRxLDDownloadPackOp(timeout, 0, TmsMoudleInfoDealRx);
    if ((TY_OK != ret) || (TRUE != s_ucNeedUpdata)) {
        *updateFlag = false;
        return ret;
    }
    *updateFlag = s_ucNeedUpdata;

    ReadTmsFile(ID_TMS_MODULE_VER_INFO, 0, &stTmsMoudleInfoTemp, sizeof(stTmsMoudleInfoTemp));
    // TRACESTRBUF("g_stTmsMoudleInfo", (unsigned char*)&g_stTmsMoudleInfo, sizeof(g_stTmsMoudleInfo));
    // TRACESTRBUF("stTmsMoudleInfoTemp", (unsigned char*)&stTmsMoudleInfoTemp, sizeof(stTmsMoudleInfoTemp));

    // ��洢�İ汾��Ϣ�Ƚ�
    // ���ڶϵ����ع����У��������İ汾�б��
    if ((0 != memcmp((unsigned char *)&g_stTmsMoudleInfo.aucPnEndVer, (unsigned char *)&stTmsMoudleInfoTemp.aucPnEndVer, sizeof(stTmsMoudleInfoTemp.aucPnEndVer))) || (0 != memcmp((unsigned char *)&g_stTmsMoudleInfo.aucTaskId, (unsigned char *)&stTmsMoudleInfoTemp.aucTaskId, sizeof(stTmsMoudleInfoTemp.aucTaskId))) || (g_stTmsMoudleInfo.ulMoudleSize != stTmsMoudleInfoTemp.ulMoudleSize)) {
        // �������°汾��Ϣ
        WriteTmsFile(ID_TMS_MODULE_VER_INFO, 0, &g_stTmsMoudleInfo, sizeof(g_stTmsMoudleInfo));
        // ����Զ�������ļ���Ϣ��¼ҳ
        EraseTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO);
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetFlashTmsMoudleDownloadInfo
// ���ܣ���ȡ�洢��Ӧ�����������Ϣ
// ������
// ���أ�
// ˵�����鿴��һ�θ����Ƿ����  ֧�ֶϵ�����
//-----------------------------------------------------------------------------
short GetFlashTmsMoudleDownloadInfo(void) {
    // �鿴�Ƿ��жϵ�
    // ʹ��ȫ�ֱ��� �������ص�ʱ��ʹ��
    memset((unsigned char *)&g_stMoudleDownloadInfo, 0, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
    ReadTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));

    if (TRUE == g_stMoudleDownloadInfo.ucUpdateFlag) {
        return TY_OK;
    } else {
        // ��ʼ��g_stMoudleDownloadInfo
        memset((unsigned char *)&g_stMoudleDownloadInfo, 0, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
        return TY_ERR;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�GetMoudleHeadSetTx
// ���ܣ���ȡ�ֽ�ͷ��Ϣ
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������01��1B��
//
//-----------------------------------------------------------------------------
static short GetMoudleHeadSetTx(unsigned char *pucOut, unsigned short *pusOutLen) {
    unsigned char ucLen;
    unsigned short usOffset = 0, usSize;

    // ���ĳ���  hex 2  ��� ������������
    usOffset = 2;

    // ������ String  2��01��
    memcpy(pucOut + usOffset, "01", 2);
    usOffset += 2;

    // posSn sn��   String  32  �����Ҳ�0
    memset(pucOut + usOffset, 0, 32);
    // �ն�Ӳ�����к�SN
    ucLen = Lib_ReadSn(pucOut + usOffset, 32);
    if (ucLen > 0) {
        if (ucLen > 32) {
            return TY_ERR;
        }
    }

    usOffset += 32;

    // posPn ģ��PN�� String  8   ��������Ҳ�0
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucPn, 8);
    usOffset += 8;

    // ����ID
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucTaskId, 10);
    usOffset += 10;

    // ģ������ ����ǰ512�ֽ�ͷ��Ϣ
    // start ��ʼλ(���ؿ�ʼλ�ã��ϵ�����)    hex 4  ���
    pucOut[usOffset] = (unsigned char)((g_stTmsMoudlePrePackInfo.ulPkgHeadOffset) >> 24);
    pucOut[usOffset + 1] = (unsigned char)((g_stTmsMoudlePrePackInfo.ulPkgHeadOffset) >> 16);
    pucOut[usOffset + 2] = (unsigned char)((g_stTmsMoudlePrePackInfo.ulPkgHeadOffset) >> 8);
    pucOut[usOffset + 3] = (unsigned char)(g_stTmsMoudlePrePackInfo.ulPkgHeadOffset);
    TRACE_LOG("\nulPkgHeadOffset = 0x%X\n", g_stTmsMoudlePrePackInfo.ulPkgHeadOffset);
    usOffset += 4;

    // length    ���ȣ������ص���󳤶ȣ� HEX  2  ���
    // ����512�ֽ���Ϣͷ
    usSize = 512;
    pucOut[usOffset] = (unsigned char)(usSize >> 8);
    pucOut[usOffset + 1] = (unsigned char)(usSize);
    usOffset += 2;

    // ���ĳ���  HEX 2 ���
    pucOut[0] = (unsigned char)((usOffset - 2 + 4) >> 8);
    pucOut[1] = (unsigned char)(usOffset - 2 + 4);

    // lrc   У������    HEX 4   ǰ���������ݵ�MD5ֵ��������ȡǰ4�ֽ�
    if (TY_OK != MD5EncryptLrc(pucOut + 2, usOffset - 2, pucOut + usOffset)) {
        return TY_ERR;
    }
    usOffset += 4;

    *pusOutLen = usOffset;

    return TY_OK;
}

// �汾��ת��������
short Ver2Int(unsigned char *pucIn, unsigned char ucInLen, unsigned long *pucOutVer) {
    unsigned char aucTemp[16], aucBcd[16];
    unsigned char i, ucTempLen, ucOffset, ucOffset2;
    unsigned long ulVer;

    if ((ucInLen < 12) || (ucInLen > 17)) {
        return TY_ERR;
    }

    ucOffset = 0;
    ucOffset2 = 0;
    memset(aucTemp, 0, sizeof(aucTemp));
    if ('.' == pucIn[2]) {
        // V5.00.00.R4074
        memcpy(aucTemp, pucIn + 1, 1);
        ucOffset2 += 1;
        ucOffset += 3;
    } else if ('.' == pucIn[3]) {
        // V05.00.00.R4074
        memcpy(aucTemp, pucIn + 1, 2);
        ucOffset2 += 2;
        ucOffset += 4;
    } else {
        return TY_ERR;
    }

    ucOffset += 7;

    // ���˰汾�ź����M X��ĸ
    for (i = 0; i < ucInLen; i++) {
        if (pucIn[ucInLen - 1 - i] <= 0x39) {
            break;
        }
    }
    if (ucOffset > (ucInLen - i)) {
        return TY_ERR;
    }

    memcpy(aucTemp + ucOffset2, pucIn + ucOffset, ucInLen - i - ucOffset);
    ucOffset2 += (ucInLen - i - ucOffset);
    // TRACESTRBUF("aucTemp", aucTemp, ucOffset2);

    memset(aucBcd, 0, sizeof(aucBcd));
    if (TY_OK == AscToBcd((char *)aucTemp, aucBcd, ucOffset2)) {
        ucTempLen = (ucOffset2 / 2) + (ucOffset2 % 2);
        ulVer = BcdToInt(aucBcd, ucTempLen);
    } else {
        return TY_ERR;
    }

    // TRACESTRBUF("aucBcd", aucBcd, ucTempLen);
    TRACE_LOG("ulVer = %d\r\n", ulVer);

    if (NULL != pucOutVer) {
        *pucOutVer = ulVer;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�MoudleCheckSoftVer
// ���ܣ�ģ��汾�űȽ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short MoudleCheckSoftVer(unsigned char *pucIn) {
    unsigned long ulLoaclVer, ulTmsVer;

    if (g_stTmsMoudleInfo.ucVerMatchMode) {
        TRACE_LOG("01h - Backward matching: received request version < version to be matched\r\n");
        // �˴��İ汾�Ź��� ���붼����V1.01.00.R1234

        if (TY_OK != Ver2Int((unsigned char *)&g_stTmsMoudleInfo.aucPnVer, strlen((char *)g_stTmsMoudleInfo.aucPnVer), &ulLoaclVer)) {
            // FUN_IN;
            return TY_OK;
        }

        if (TY_OK != Ver2Int(pucIn, strlen((char *)pucIn), &ulTmsVer)) {
            // FUN_IN;
            return TY_OK;
        }

        // Ч�鱾����Ӧ�ð汾��tms�ϵİ汾�����TMS�ϰ汾���ڱ��ذ汾(�Ҷ��Ϸ�)������
        if (ulLoaclVer > ulTmsVer) {
            s_ucNeedUpdata = false;
            return TY_OK;
        }

    } else {
        TRACE_LOG("00h - Full matching: The received request version must be exactly the same as the version to be matched\r\n");

        if (0 != memcmp(pucIn, (unsigned char *)&g_stTmsMoudleInfo.aucPnVer, strlen((char *)pucIn))) {
            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_VER_NO_MATCH);
            s_ucNeedUpdata = false;
            TRACE_LOG("pucIn:%s,%s", pucIn, g_stTmsMoudleInfo.aucPnVer);
            UIWaitKey(3000, 1);
            return TY_ERR;
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetMoudleHeadDealRx
// ���ܣ���ȡԴ�ļ���Ϣ������Ӧ����
// ������
// ���أ�
// ˵�������ĳ��ȣ�2B��+��������01��1B��+������4�ֽ�Դ�ĵ���С��
//-----------------------------------------------------------------------------
static short GetMoudleHeadDealRx(unsigned char *pucIn, unsigned short usInLen) {
    unsigned short usOffset, usLen;
    short sRC;

    usOffset = 0;
    s_ucNeedUpdata = TRUE;

    // ���ձ��ĺϷ���У��
    sRC = TmsMoudleRxPackVerify(pucIn, usInLen);
    if ((TY_OK != sRC) || (false == s_ucNeedUpdata)) {
        return sRC;
    }
    usOffset += 4;

    // ���ݳ���  HEX  2  ���
    usLen = MAKEWORD(pucIn[usOffset], pucIn[usOffset + 1]);
    usOffset += 2;
    TRACE_LOG("usLen = %d\r\n", usLen);

    // ��Ϣͷ����
    if (usLen != 512) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_DATA_ERR);
        return TY_ERR;
    }

    // ucPrePackId = 0
    // ��ʱ��һ��512�ֽ� ģ�鵥����Ϣ��Ԫ(�°�)  ���а���������

    // ucPrePackId = 1
    // ģ�������512�ֽ�ͷ���ɰ��� ���ݲ�ͬģ����п��� ���оƬ�У�GPRS��ְ���

    // ucPrePackId = 0xFF
    // ģ�鵥����Ϣ��Ԫ512�ֽں���ͨ��512�ֽ�ͷ ���Ѿ��������  ���Խ�����һ��

    // TRACE("ucPrePackId = %d\r\n", g_stTmsMoudlePrePackInfo.ucPrePackId);
    if (0 == g_stTmsMoudlePrePackInfo.ucPrePackId) {
        // ���кϷ����ж� ģ��PN
        if (0 != memcmp(pucIn + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucPn, 8)) {
            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_DATA_ERR);
            s_ucNeedUpdata = false;
            return TY_ERR;
        }
        usOffset += 8;

        // ��ƥ��汾��
        // TRACESTRBUF("��ƥ��汾��", pucIn+usOffset, 44);
        sRC = MoudleCheckSoftVer(pucIn + usOffset);
        if ((TY_OK != sRC) || (false == s_ucNeedUpdata)) {
            return sRC;
        }
        usOffset += 44;

        // ��ֹ�汾��
        // TRACESTRBUF("��ֹ�汾��", pucIn+usOffset, 44);
        usOffset += 44;

        // ����  + 512�ֽ�ͷ
        g_stMoudleDownloadInfo.ulMoudleSize = MAKEDWORD(pucIn[usOffset], pucIn[usOffset + 1], pucIn[usOffset + 2], pucIn[usOffset + 3]) + 512;
        usOffset += 4;
        TRACE_LOG("ulMoudleSize = %d\r\n", g_stMoudleDownloadInfo.ulMoudleSize);

        // ���ص���ʼ��ַ ƫ��ģ����Ϣͷ512�ֽ�
        g_stMoudleDownloadInfo.ulUpdateOffset = MOUDLE_HEADER_INFO_SIZE;

        // ������־
        g_stMoudleDownloadInfo.ucUpdateFlag = TRUE;

        // ƥ�䷽ʽ
        TRACE_LOG("match type = 0x%X\r\n", pucIn[usOffset]);
        usOffset += 1;

        s_ucNeedUpdata = TRUE;

        // �ж��Ƿ���512 pkg�ֽ�ͷ
        // if (TRUE == GetMoudlePkgHeadStatus((u8*)&g_stTmsMoudleInfo.aucPn))
        if (g_stTmsMoudleInfo.ucPkgHeadFlag) {
            // ��512�ֽ�ͷ��Ϊ���ж��Ƿ���ǩ�� ����ֽ�ͷ���̼�Ҫ�ֿ��洢 ����Ҫ���ж��Ƿ���ǩ�� ����֪���ֽ�ͷ���ش�С
            // g_stTmsMoudlePrePackInfo.ucPrePackId = 1;
            // g_stTmsMoudlePrePackInfo.ulPkgHeadOffset = 512;
            // Ŀǰ��ȥ����512�ֽ�ͷ�ж�
            g_stTmsMoudlePrePackInfo.ucPrePackId = 0xFF;
        } else {
            g_stTmsMoudlePrePackInfo.ucPrePackId = 0xFF;
        }
    } else if (1 == g_stTmsMoudlePrePackInfo.ucPrePackId) {
        g_stTmsMoudlePrePackInfo.ucPrePackId = 0xFF;
        // ģ�鵥����Ϣ��Ԫ512�ֽں���ͨ��512�ֽ�ͷ
        // ������ش��� ���ݰ���С �Ƿ���ǩ�� �Ƿ�ѹ���ȵ�
        // ǩ����׼ƫ��
        usOffset += 373;
        g_stTmsMoudleInfo.ucSignFlag = pucIn[usOffset];
        TRACE_LOG("ucSignFlag = %d\r\n", g_stTmsMoudleInfo.ucSignFlag);
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsGetMoudleHead
// ���ܣ���ȡ�ֽ�ͷ��Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsGetMoudleHead(int iTimeout) {
    short sRC;

    // ���������
    sRC = TmsTxLDDownloadPackOp(GetMoudleHeadSetTx, iTimeout);
    if (TY_OK != sRC) {
        return sRC;
    }

    // ����8583��������
    sRC = TmsRxLDDownloadPackOp(iTimeout, 0, GetMoudleHeadDealRx);
    if (TY_OK != sRC) {
        return sRC;
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsGetMoudlePrePack
// ���ܣ���ȡǰ��512�ֽ���Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsGetMoudlePrePack(int iTimeout) {
    short sRC;

    memset((unsigned char *)&g_stTmsMoudlePrePackInfo, 0, sizeof(TMS_PRE_PACK_INFO));

    while (0xFF != g_stTmsMoudlePrePackInfo.ucPrePackId) {
        // ��ȡǰ512�ֽ�
        sRC = TmsGetMoudleHead(iTimeout);
        if ((TY_OK != sRC) || (false == s_ucNeedUpdata)) {
            // ��ȡʧ��or����Ҫ���� �����˳�
            return sRC;
        }
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�DownloadMoudleSetTx
// ���ܣ�����ģ��̼��������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short DownloadMoudleSetTx(unsigned char *pucOut, unsigned short *pusOutLen) {
    unsigned char ucLen;
    unsigned short usOffset = 0;
    unsigned long ulSize, ulTotLen, ulOffset;
    unsigned long ulTmsPackLen = LDDOWNLOAD_MAX_PACK_LEN;

    // ��ǰӦ���ļ���С������ƫ��
    ulTotLen = g_stMoudleDownloadInfo.ulMoudleSize;
    ulOffset = g_stMoudleDownloadInfo.ulUpdateOffset;
    if (ulOffset > ulTotLen) {
        // FUN_IN;
        return TY_ERR;
    }

    // ���ĳ���  hex 2  ��� ������������
    usOffset = 2;

    // ������ String  2��01��
    memcpy(pucOut + usOffset, "01", 2);
    usOffset += 2;

    // posSn sn��   String  32  �����Ҳ�0
    memset(pucOut + usOffset, 0, 32);

    // �ն�Ӳ�����к�SN
    ucLen = Lib_ReadSn(pucOut + usOffset, 32);
    if (ucLen > 0) {
        if (ucLen > 32) {
            return TY_ERR;
        }
    }
    usOffset += 32;

    // posPn ģ��PN�� String  8   ��������Ҳ�0
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucPn, 8);
    usOffset += 8;

    // ����ID
    memcpy(pucOut + usOffset, (unsigned char *)&g_stTmsMoudleInfo.aucTaskId, 10);
    usOffset += 10;

    // ģ������ ����ǰ512�ֽ�ͷ��Ϣ
    // start ��ʼλ(���ؿ�ʼλ�ã��ϵ�����)    hex 4  ���
    pucOut[usOffset] = (unsigned char)(ulOffset >> 24);
    pucOut[usOffset + 1] = (unsigned char)(ulOffset >> 16);
    pucOut[usOffset + 2] = (unsigned char)(ulOffset >> 8);
    pucOut[usOffset + 3] = (unsigned char)(ulOffset);
    // TRACESTRBUF("startOffset", pucOut+usOffset, 4);
    usOffset += 4;

    // length    ���ȣ������ص���󳤶ȣ� HEX  2  ���
    ulTmsPackLen = TmsGetPackLen();
    ulSize = ulTotLen - ulOffset;
    ulSize = MIN(ulSize, ulTmsPackLen);
    pucOut[usOffset] = (unsigned char)(ulSize >> 8);
    pucOut[usOffset + 1] = (unsigned char)(ulSize);
    usOffset += 2;

    // ���ĳ���  HEX 2 ���
    pucOut[0] = (unsigned char)((usOffset - 2 + 4) >> 8);
    pucOut[1] = (unsigned char)(usOffset - 2 + 4);

    // lrc   У������    HEX 4   ǰ���������ݵ�MD5ֵ��������ȡǰ4�ֽ�
    if (TY_OK != MD5EncryptLrc(pucOut + 2, usOffset - 2, pucOut + usOffset)) {
        return TY_ERR;
    }
    usOffset += 4;

    *pusOutLen = usOffset;
    // TRACESTRBUF("�̼��������", pucOut, *pusOutLen);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�DownloadMoudleDealRx
// ���ܣ�����ģ��̼��ļ�������Ӧ����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short DownloadMoudleDealRx(unsigned char *pucIn, unsigned short usInLen) {
    unsigned short usOffset, usLen;
    short sRC;

    usOffset = 0;

    // ���ձ��ĺϷ���У��
    sRC = TmsMoudleRxPackVerify(pucIn, usInLen);
    if ((TY_OK != sRC) || (false == s_ucNeedUpdata)) {
        return sRC;
    }
    usOffset += 4;

    // ���ݳ���  HEX  2  ���
    usLen = MAKEWORD(pucIn[usOffset], pucIn[usOffset + 1]);
    usOffset += 2;

    // ����Դ�ļ�
    if ((g_stMoudleDownloadInfo.ulUpdateOffset + usLen) > (g_stMoudleDownloadInfo.ulMoudleSize)) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_DATA_ERR);
        return TY_ERR;
    }

    if (0 == g_stMoudleDownloadInfo.ulMoudleProgress) {
        // ����ǵ�һ�������Ȳ���
        DeleteModuleSoft();
    }

    if (TY_OK != WriteModuleSoft(g_stMoudleDownloadInfo.ulMoudleProgress, pucIn + usOffset, usLen)) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_DATA_ERR);
        return TY_ERR;
    }

    g_stMoudleDownloadInfo.ulUpdateOffset += usLen;
    g_stMoudleDownloadInfo.ulMoudleProgress += usLen;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsDownloadMoudle
// ���ܣ�TMS����ģ��̼� ֧�ֶϵ�����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsDownloadMoudle(int iTimeout) {
    short sRC;
    static unsigned char s_ucTmsAppDownloadCnt = 0;
    unsigned char RetryTime = 0;  // ���Դ���

    TRACE_LOG("need download module size:%d\n", g_stMoudleDownloadInfo.ulMoudleSize);
    TRACE_LOG("offset:%d\n", g_stMoudleDownloadInfo.ulUpdateOffset);
    TRACE_LOG("progress:%d\n", g_stMoudleDownloadInfo.ulMoudleProgress);

    // ���ռ��С
    if (g_stMoudleDownloadInfo.ulMoudleSize > MOUDLE_DOWN_SIZE_MAX) {
        // FUN_IN;
        if (0 == memcmp(g_stTmsMoudleInfo.aucPn, MOUDLE_MID_GPRS, strlen(MOUDLE_MID_GPRS))) {
            return TY_ERR;
        }
    }

    // �ж�Դ�ļ���С�Ƿ�һ�£��ϵ�λ���Ƿ�Խ��
    if ((g_stMoudleDownloadInfo.ulUpdateOffset != g_stMoudleDownloadInfo.ulMoudleProgress + 512) ||
        (g_stMoudleDownloadInfo.ulMoudleProgress > g_stMoudleDownloadInfo.ulMoudleSize)) {
        // ����Զ�������ļ���Ϣ��¼ҳ
        EraseTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO);
        memset((unsigned char *)&g_stMoudleDownloadInfo, 0, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
        return TY_ERR;
    }

    TRACE_LOG("Download:%d\n", g_stMoudleDownloadInfo.ulMoudleProgress);

    while (g_stMoudleDownloadInfo.ulMoudleProgress < (g_stMoudleDownloadInfo.ulMoudleSize - MOUDLE_HEADER_INFO_SIZE)) {
        // ���������
        sRC = TmsTxLDDownloadPackOp(DownloadMoudleSetTx, NET_MAX_TX_TIME);
        if (TY_OK != sRC) {
            // ͨ���쳣��������Ϣҳ
            // if (g_stMoudleDownloadInfo.ulAppSumProgress)
            {
                s_ucTmsAppDownloadCnt = 0;
                WriteTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
            }
            return sRC;
        }

        // ����8583��������
        sRC = TmsRxLDDownloadPackOp(NET_MAX_RX_TIME, 0, DownloadMoudleDealRx);
        if (UI_INPUT_CANCEL == sRC) {
            // �û������˳�
            s_ucTmsAppDownloadCnt = 0;
            SaveModuleSoft();
            WriteTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
            return sRC;
        } else if (TY_OK != sRC) {
            if (RetryTime < TMS_DOWNLOAD_MAX_RETRY_TIME) {
                // ���ݳ�ʱ�󣬳����ط����������ش˰�����
                //  TRACE("Modele download retry, RetryTime = %d", RetryTime);
                RetryTime++;
                UIWireNetTcpLink(NET_MAX_TCPLINK_TIME);
                continue;
            }
            // ͨ���쳣��������Ϣҳ
            // if (g_stTmsAppDownloadInfo.ulAppSumProgress)
            {
                s_ucTmsAppDownloadCnt = 0;
                SaveModuleSoft();
                WriteTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
            }
            return sRC;
        }

        RetryTime = 0;
        // Զ�����ؽ�����ʾ
        DownloadPlanDis(g_stMoudleDownloadInfo.ulMoudleProgress, g_stMoudleDownloadInfo.ulMoudleSize - MOUDLE_HEADER_INFO_SIZE, MAX_COM_LINES - 1);

        // TMSÿ����10�� ����ϵ���Ϣ
        // �ε�غ͹ػ��Ȳ���  Ҳ���Զϵ�����
        s_ucTmsAppDownloadCnt++;
        if (s_ucTmsAppDownloadCnt >= 10) {
            s_ucTmsAppDownloadCnt = 0;
            SaveModuleSoft();
            WriteTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
        }
    }

    // ȫ��������� �洢�ϵ� ��ֹ�����쳣
    SaveModuleSoft();
    WriteTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO, 0, &g_stMoudleDownloadInfo, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));

    TRACE_LOG("Download:%d\n", g_stMoudleDownloadInfo.ulMoudleProgress);
    TRACE_LOG("Module total size:%d\n", g_stMoudleDownloadInfo.ulMoudleSize);

    s_ucTmsAppDownloadCnt = 0;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleDownInfoSet
// ���ܣ�����ģ����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsMoudleDownInfoSet(void) {
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsModuleAppDownOp
// ���ܣ�TMSģ��̼�����
// ������
// ���أ�*pucUpdateFlag: FLASE �����³���  TRUE ��Ҫ�������³���
// ˵����֧�ֶϵ�����
//-----------------------------------------------------------------------------
short TmsModuleAppDownOp(int iTimeout, unsigned char *pucUpdateFlag) {
    short sRC;

    *pucUpdateFlag = false;

    // 1.�ж��Ƿ��жϵ���Ϣ
    if (TY_OK != GetFlashTmsMoudleDownloadInfo()) {
        // 1.1��ȡ�ֽ�ͷ��Ϣ
        sRC = TmsGetMoudlePrePack(iTimeout);
        if ((TY_OK != sRC) || (false == s_ucNeedUpdata)) {
            // ��ȡʧ��or����Ҫ���� �����˳�
            return sRC;
        }

        // �ֽ�ͷ�ж���Ϣ Ŀǰ���Բ���
    }

    // 2.Ӧ������ ֧�ֶϵ�����
    sRC = TmsDownloadMoudle(iTimeout);
    if (TY_OK != sRC) {
        return sRC;
    }

    // 3.����ģ����Ϣ
    TmsMoudleDownInfoSet();

    // 4.����ϵ���Ϣ
    // ����Զ�������ļ���Ϣ��¼ҳ
    memset((unsigned char *)&g_stMoudleDownloadInfo, 0, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
    EraseTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO);

    // �����汾��Ϣҳ
    EraseTmsFile(ID_TMS_MODULE_VER_INFO);

    *pucUpdateFlag = TRUE;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsModuleAppDownload
// ���ܣ�Զ������
// ������
// ���أ�
// ˵����֧�ֶϵ�����
//-----------------------------------------------------------------------------
short TmsModuleAppDownload(int iTimeout, unsigned char *pucUpdateFlag) {
    unsigned char ucUpdateFlag = 0;
    short sRC = 0;

    // ��ʾ����
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_DOWNLOAD);

    *pucUpdateFlag = false;

    // ����bin�ļ�

    // �ж��Ƿ���Ҫ����ģ��̼�
    if (!g_stTmsMoudleInfo.ulMoudleSize) {
        ucUpdateFlag = false;
        return ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR;
    } else {
        // 1.����Ӧ�ó���
        sRC = TmsModuleAppDownOp(iTimeout, &ucUpdateFlag);
        if (TY_OK != sRC) {
            return sRC;
        }
    }

    if (TRUE != ucUpdateFlag) {
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_MODULE_UP_TO_DATE);
        UIWaitKey(500, 1);
    }

    *pucUpdateFlag = ucUpdateFlag;

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleDownOp
// ���ܣ�TMSģ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsMoudleDownOp(unsigned char module, int timeout, unsigned char *updateFlag) {
    unsigned char updateEn = 0;
    short ret = 0;

    // 1.����������ģ����Ϣ
    ret = PackMoudleTxInfo(module);
    if (TY_OK != ret) {
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_TMS_NONE_MODULE_INFO);
        UIWaitKey(500, 1);
        return ret;
    }

    // 2.ģ����Ϣ��ȡ
    ret = TmsMoudleDevInfo(timeout, &updateEn);
    *updateFlag = updateEn;
    if ((TY_OK != ret) || (TRUE != updateEn)) {
        return ret;
    }

    // 3.����ģ��
    ret = TmsModuleAppDownload(timeout, &updateEn);
    *updateFlag = updateEn;
    if (TY_OK != ret) {
        // �������쳣Ӧ�� �˳�����
        if (ONLINE_DOWNLOAD_TERM_PARAM_DEAL_CODE_ERR == ret) {
            // FUN_IN;
            // ����tms�汾��Ϣ
            EraseTmsFile(ID_TMS_MODULE_VER_INFO);
            // ApiFlashErasePage(ID_SPIFLASH1, ADDR_SF_RYX_VER, SIZE_SF_RYX_VER);
            // ����Զ�������ļ���Ϣ��¼ҳ
            EraseTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO);
            // ApiFlashErasePage(ID_SPIFLASH_TMS, ADDR_LDDOWNLOAD_INFO, SIZE_LDDOWNLOAD_INFO);
        }
        return ret;
    }

    if (TRUE != updateEn) {
        // ��ǰӦ�ò���Ҫ����������ϵ������Ϣ
        // �����жϵ���Ϣ �´��޷�������������
        memset((unsigned char *)&g_stMoudleDownloadInfo, 0, sizeof(TMS_MOUDLE_DOWNLOAD_INFO));
        // ApiFlashErasePage(ID_SPIFLASH_TMS, ADDR_LDDOWNLOAD_INFO, SIZE_LDDOWNLOAD_INFO);
        EraseTmsFile(ID_TMS_MODULE_DOWNLOAD_INFO);

        // �����汾��Ϣҳ
        // ApiFlashErasePage(ID_SPIFLASH1, ADDR_SF_RYX_VER, SIZE_SF_RYX_VER);
        EraseTmsFile(ID_TMS_MODULE_VER_INFO);
        return ret;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsGprsMoudleVerify
// ���ܣ����GPRSģ��Ĺ̼�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsGprsModuleVerify(void) {
    unsigned char headInfo[40] = {0};
    int fileSize = 0;
    unsigned long osSize = 0;

    if (TY_OK != ReadModuleSoft(0, headInfo, sizeof(headInfo))) {
        TRACE_LOG("read os head failed");
        return TY_ERR;
    }
    SaveModuleSoft();

    // ���tag
    if (0x55AA55AA != MAKEDWORD(headInfo[0], headInfo[1], headInfo[2], headInfo[3])) {
        TRACE_LOG("tag err");
        return TY_ERR;
    }

    // ����ְ�����
    fileSize = Lib_FileSize(TMS_MODULE_FILE);
    if (fileSize <= 0) {
        TRACE_LOG("read os file size err");
        return TY_ERR;
    }
    osSize = MAKEDWORD(headInfo[4], headInfo[5], headInfo[6], headInfo[7]);
    if (fileSize != osSize + sizeof(headInfo)) {
        TRACE_LOG("check os packet len err");
        return TY_ERR;
    }

    if (TY_OK != Lib_LoadApplicationFile(TMS_MODULE_FILE, UPGRADE_TYPE_OS)) {
        TRACE_LOG("load err");
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsFsMoudleVerify
// ���ܣ�����ļ�ϵͳ�Ĺ̼�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsFsMoudleVerify(void) {
    unsigned char headInfo[40] = {0};
    int fileSize = 0;
    unsigned long osSize = 0;
    // FUN_IN;
    TRACE_LOG("fuzhi bao");
    if (TY_OK != ReadModuleSoft(0, headInfo, sizeof(headInfo))) {
        TRACE_LOG("read os head failed");
        return TY_ERR;
    }
    SaveModuleSoft();

    // ���tag
    if (0x55AA55AA != MAKEDWORD(headInfo[0], headInfo[1], headInfo[2], headInfo[3])) {
        TRACE_LOG("tag err");
        return TY_ERR;
    }

    // ����ְ�����
    fileSize = Lib_FileSize(TMS_MODULE_FILE);
    if (fileSize <= 0) {
        TRACE_LOG("read os file size err");
        return TY_ERR;
    }
    osSize = MAKEDWORD(headInfo[4], headInfo[5], headInfo[6], headInfo[7]);
    if (fileSize != osSize + sizeof(headInfo)) {
        TRACE_LOG("check os packet len err");
        return TY_ERR;
    }

    /*    if (TY_OK != BakeupFile(TMS_MODULE_FILE, 40, "filesystem"))
        {
            TRACE_LOG("BakeupFile err");
            return TY_ERR;
        }
    */
    if (TY_OK != Lib_LoadApplicationFile(TMS_MODULE_FILE, UPGRADE_TYPE_FILE)) {
        TRACE_LOG("load osfota err");
        return TY_ERR;
    }

    return TY_OK;
}
//-----------------------------------------------------------------------------
// ���ƣ�TmsSEMoudleVerify
// ���ܣ�����ļ�ϵͳ�Ĺ̼�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsSEMoudleVerify(void) {
    unsigned char headInfo[40] = {0};
    int fileSize = 0;
    unsigned long osSize = 0;

    if (TY_OK != ReadModuleSoft(0, headInfo, sizeof(headInfo))) {
        TRACE_LOG("read se head failed");
        return TY_ERR;
    }
    SaveModuleSoft();

    // ���tag
    if (0x55AA55AA != MAKEDWORD(headInfo[0], headInfo[1], headInfo[2], headInfo[3])) {
        TRACE_LOG("tag err");
        return TY_ERR;
    }

    // ����ְ�����
    fileSize = Lib_FileSize(TMS_MODULE_FILE);
    if (fileSize <= 0) {
        TRACE_LOG("read se file size err");
        return TY_ERR;
    }
    osSize = MAKEDWORD(headInfo[4], headInfo[5], headInfo[6], headInfo[7]);
    if (fileSize != osSize + sizeof(headInfo)) {
        TRACE_LOG("check se packet len err");
        return TY_ERR;
    }

    if (TY_OK != Lib_LoadApplicationFile(TMS_MODULE_FILE, UPGRADE_TYPE_SE)) {
        TRACE_LOG("load sefota err");
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsWifiMoudleVerify
// ���ܣ����GPRSģ��Ĺ̼�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsWifiModuleVerify(void) {
    SaveModuleSoft();

    if (TY_OK != Lib_LoadApplicationFile(TMS_MODULE_FILE, UPGRADE_TYPE_WIFI)) {
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleVerify
// ���ܣ����ģ��Ĺ̼�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsMoudleVerify(unsigned char module) {
    short ret = TY_ERR;

    switch (module) {
        case DL_GPRS:
            ret = TmsGprsModuleVerify();
            break;
        case DL_WIFI:
            ret = TmsWifiModuleVerify();
            break;
        case DL_SCHIP:
            ret = TmsSEMoudleVerify();
            break;
        case DL_FILE:
            ret = TmsFsMoudleVerify();
            break;
        default:
            break;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsMoudleDownOnline
// ���ܣ�TMSģ��̼�����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsMoudleDownOnline(unsigned char module, int timeout) {
    unsigned char updateEn = false;
    short ret = TY_OK;

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

    // ģ������ʱ���÷���������
    UIWireNetClose();
    SetServerOpt(SERVER_OPT_TMS_MODULE);

    if (GetNetWorkMode() != NET_MODE_GPRS) {
        TmsSetPackLen(LDDOWNLOAD_MAX_WIFI_PACK_LEN);
    }

    ret = UIWireNetTcpLink(timeout);
    if (TY_OK != ret) {
        UIWireNetClose();
        TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
        return ret;
    }

    // ģ������
    ret = TmsMoudleDownOp(module, timeout, &updateEn);

    // �Ͽ�TCP����ΪԶ������û�жϿ�tcp
    UIWireNetClose();

    if ((TY_OK == ret) && (TRUE == updateEn)) {
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_UPGRADING);

        ret = TmsMoudleVerify(module);
        if (ret != TY_OK) {
            UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_UPGRADE_FAIL);
            UIWaitKey(3000, 1);
            TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
            return ret;
        }

        // �����ɹ���ʾ
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, UPGRADE_SUCCESS);
        UIWaitKey(3000, 1);
        // �����ɹ�֮������
        if (module == DL_GPRS || module == DL_WIFI || module == DL_FILE) {
            Lib_Reboot();
        }
    }
    TmsSetPackLen(LDDOWNLOAD_MAX_PACK_LEN);
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�UITmsGprsMoudleDownOnline
// ���ܣ�GPRSģ���������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UITmsGprsMoudleDownOnline(int timeout) {
    return TmsMoudleDownOnline(DL_GPRS, timeout);
}

//-----------------------------------------------------------------------------
// ���ƣ�UITmsWifiMoudleDownOnline
// ���ܣ�WiFiģ���������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UITmsWifiMoudleDownOnline(int timeout) {
    return TmsMoudleDownOnline(DL_WIFI, timeout);
}

//-----------------------------------------------------------------------------
// ���ƣ�UITmsSeMoudleDownOnline
// ���ܣ�SEģ���������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UITmsSeMoudleDownOnline(int timeout) {
    return TmsMoudleDownOnline(DL_SCHIP, timeout);
}

//-----------------------------------------------------------------------------
// ���ƣ�UITmsFsMoudleDownOnline
// ���ܣ��ļ�ϵͳģ���������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UITmsFsMoudleDownOnline(int timeout) {
    return TmsMoudleDownOnline(DL_FILE, timeout);
}
