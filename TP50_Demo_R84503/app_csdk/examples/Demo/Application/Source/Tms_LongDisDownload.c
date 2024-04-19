//-----------------------------------------------------------------------------
// ��Ȩ���� (C)2016, �人������Ϣ��ҵ�ɷ����޹�˾��
//
// �ļ����ƣ���̬��_Զ������
// �ļ���ʶ��
// ����ժҪ��
// ����˵����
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
#include "M_NetInterface.h"
#include "Communication.h"
#include "Ui.h"
#include "MessageBox.h"
#include "Language.h"
#include "Tms_DL_ZipFileDownload.h"
#include "Tms_LongDisDownload.h"
#include "Tms_Ryx.h"

static unsigned long g_ulTMSPackLen = LDDOWNLOAD_MAX_PACK_LEN;

//-----------------------------------------------------------------------------
// ���ƣ�TmsTxLDDownloadPackOp
// ���ܣ�Զ�����ط�������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsTxLDDownloadPackOp(short (*CallBack)(unsigned char *out, unsigned short *outLen), int timeout)
{
    unsigned char packBuff[1200] = {0};
    unsigned short packLen = 0;
    short ret = 0;

    //����
    packLen = sizeof(packBuff);
    ret = CallBack(packBuff, &packLen);

    if (TY_OK != ret)
    {
        UIWireNetClose();
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_DATA_ERR);
        UIWaitKey(3000, 1);
        return TY_ERR;
    }

    //��������
    return UIWireNetTcpTx(packBuff, packLen, timeout);
}


unsigned char *g_ucPackBuff = NULL;
//-----------------------------------------------------------------------------
// ���ƣ�TmsRxLDDownloadPackOp
// ���ܣ�Զ�����ؽ���
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TmsRxLDDownloadPackOp(int timeout, unsigned long opCode, short (*CallBack)(unsigned char *in, unsigned short inLen))
{
    //unsigned char packBuff[9216] = {0}; //1200
    unsigned short packLen = LDDOWNLOAD_MAX_WIFI_PACK_LEN + 1024;
    short ret = TY_OK;

    if(g_ucPackBuff == NULL)
    {
        g_ucPackBuff = (unsigned char *)Lib_malloc(packLen);
        if(g_ucPackBuff == NULL)
        {
             FUN_IN_ERR;
            TRACE_LOG("malloc %d fail.", packLen);
            return TY_ERR;
        }
    }
    memset(g_ucPackBuff, 0 , packLen);

    ret = UIWireNetTcpRx(g_ucPackBuff, &packLen, timeout, 0);
    if (TY_OK != ret)
    {
        return ret;
    }

    //��Ӧ���ݴ���
    ret = CallBack(g_ucPackBuff, packLen);
    TRACE_LOG("CallBack() = %d\r\n", ret);

    if (TY_OK != ret)
    {
        UIWireNetClose();
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_RECV_FAIL);
        UIWaitKey(3000, 1);
        return ret;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�DownloadPlanDis
// ���ܣ�Զ�����ؽ�����ʾ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void DownloadPlanDis(unsigned long ulOffset, unsigned long ulTotLen, unsigned char ucY)
{
    unsigned char aucDisp[40] = {0}, ucLen = 0;
    unsigned char aucAsc[10], aucBcd[5];
    unsigned short usX;
    unsigned long ulPro = 0;

    if(ulOffset < ulTotLen)
    {
        ulPro = (ulOffset>>8)*10000;
        ulPro = ulPro/(ulTotLen>>8);

        if (ulPro >= 10000)
        {
            sprintf((char *)aucDisp, "%s 100.00%%", TIP_TMS_DOWNLOAD_PROGRESS);
            ucLen = strlen((char *)aucDisp) + 1;
        }
        else
        {
            //ulPro = ((u64)(ulOffset*10000))/ulTotLen;
            IntToBcd(ulPro, aucBcd, 2);
            BcdToAsc(aucBcd, (char*)aucAsc, 2);
            memmove(aucAsc + 3, aucAsc + 2, 2);
            aucAsc[2] = '.';
            if ('0' == aucAsc[0])
            {
                aucAsc[0] = ' ';
            }

            TRACE_LOG("ulOffset=0x%x, ulTotLen=0x%x\n", ulOffset, ulTotLen);
            TRACE_LOG("x=%d\n", ulPro);

            ucLen = strlen(TIP_TMS_DOWNLOAD_PROGRESS);
            memset(aucDisp, 0, sizeof(aucDisp));
            memcpy(aucDisp, TIP_TMS_DOWNLOAD_PROGRESS, ucLen);
            memcpy(aucDisp + ucLen, aucAsc, 5);
            ucLen += 5;
            aucDisp[ucLen++] = '%';
            aucDisp[ucLen++] = '%';
            aucDisp[ucLen++] = 0;
        }
    }
    else
    {
        UIClearRect(0, ucY, LCD_MAX_SEG, 1);
        ucLen = strlen((char*)TIP_TMS_DOWNLOAD_DONE);
        memcpy(aucDisp, TIP_TMS_DOWNLOAD_DONE, ucLen);
        aucDisp[ucLen++] = 0;
    }

    //UITextAlign(ALIGN_M, ucY, DISP_MODE_NORMAL, (char*)aucDisp);
    //ʹ��UIText ����Ҫ������ ���������µ�TMS�����ٶȣ�����ˢ�½�����
    ucLen--;
    if (LCD_MAX_SEG>=(ucLen*FONT_ASCII_WIDTH))
    {
        usX = (LCD_MAX_SEG-(ucLen*FONT_ASCII_WIDTH))/2;
    }
    else
    {
        usX = 0;
    }
    //UIText(LCD_MAX_SEG-FONT_ASCII_WIDTH*3, ucY, DISP_MODE_NORMAL, "   ");   //���½ǻ��з��ͽ��յ���ʱ��Ҫ���
    UIText(usX, ucY, DISP_MODE_NORMAL, (char*)aucDisp);

    //MessageBox(aucDisp, MB_CENTER|MB_ICONINFORMATION|MB_COLOR_YELLOW|MB_NOKEY, 0);
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsLDDownload
// ���ܣ�Զ������
// ������
// ���أ�
// ˵����֧�ֶϵ�����
//-----------------------------------------------------------------------------
short TmsLDDownload(int timeout, unsigned char *updateFlag)
{
    unsigned char update = false;
    short ret = 0;

    //��ʾ����
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TMS_SOFT_DOWNLOAD);

    *updateFlag = false;

    //��TMSͨ�Ŷ�̬��ͨ�ţ�����bin�ļ�����һ����Ϊ��Ӧ�ã��ڶ�����Ϊ��Ӧ�ò����ļ�

    //�ж��Ƿ���Ҫ���ع̼�
    if (!g_stRyxVer.ulSoftLen)
    {
        update = false;
    }
    else
    {
        //1.����Ӧ�ó���
        ret = TmsDynamicLibDownload(timeout, &update);
        if ((TY_OK != ret) && (ONLINE_DOWNLOAD_TERM_TYPE_ERR != ret))
        {
            return ret;
        }
    }

    if (TRUE != update)
    {
        UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, TIP_TMS_SOFT_UP_TO_DATE);
        UIWaitKey(500, 1);
    }

    *updateFlag = update;

    return ret;
}

short TmsSetPackLen (unsigned long ucPackLen)
{
    if((ucPackLen != LDDOWNLOAD_MAX_PACK_LEN) && (ucPackLen != LDDOWNLOAD_MAX_WIFI_PACK_LEN))
    {
         FUN_IN_ERR;
        return TY_ERR;
    }

    g_ulTMSPackLen = ucPackLen;

    return TY_OK;
}

unsigned long TmsGetPackLen(void)
{
    return g_ulTMSPackLen;
}


