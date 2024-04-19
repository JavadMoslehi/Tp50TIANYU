//------------------------------------------------------------------------------------------------------------------------------ 
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ɨ�뽻��  
// ����˵����  
// ��ǰ�汾��   
//------------------------------------------------------------------------------------------------------------------------------

#include "BarcodeTrade.h"
#include "Language.h"
#include "Common.h"
#include "Drv.h"
#include "WifiConfig.h"
#include "TradeRecord.h"
#include "MessageBox.h"
#include "ParamManage.h"
#include "Key.h"
#include "Idle.h"
#include "Power.h"
#include "Trade.h"
#include "Menu.h"
#include "Print.h"

unsigned long g_ulQrCamSLedStartTime = 0; // ɨ��ɹ�LED����ʼʱ��

//-----------------------------------------------------------------------------
// ���ƣ�QrCamOpen
// ���ܣ�������ͷ
// ������
// ���أ��ɹ�����TY_OK
// ˵����Ӧ�ýӿ�
//-----------------------------------------------------------------------------
short QrCamOpen(void)
{
    Lib_CamLed(CAM_LED_ENABLE);
	Lib_CamInit();
	Lib_CamOpen();
	Lib_CamDisp(TRUE);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�QrCamClose
// ���ܣ��ر�����ͷ
// ������
// ���أ��ɹ�����TY_OK
// ˵����Ӧ�ýӿ�
//-----------------------------------------------------------------------------
short QrCamClose(void)
{
    Lib_CamLed(CAM_LED_DISABLE);
    Lib_CamClose();
	Lib_CamDisp(false);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�QrCamScanSuccessLedCtrl
// ���ܣ�����ͷɨ��ɹ���ʾLED����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void QrCamScanSuccessLedCtrl(unsigned char ucStatus)
{
    if (ucStatus == 0)
    {
        g_ulQrCamSLedStartTime = 0;
        Lib_CamLed(CAM_LED_DISABLE);
    }
    else
    {
        Lib_CamLed(CAM_LED_ENABLE);
        g_ulQrCamSLedStartTime = Lib_SysGetTimer();
    }
}

static unsigned char prvCheckQrRlt(const char *data, char *qrCode, unsigned long uiDatalen, unsigned long *OutLen)
{
    unsigned long uiOffset;//���Ӷ�buff���ȴ������������ change by gx 20201203
    if (data == NULL || qrCode == NULL)
    {
        return false;
    }

    // ɨ������ʽ"+QCAMPRES: 0,18,8,XXXXXXXX"
    // +QCAMPRES: 0Ϊ�̶���ʽ��18Ϊɨ���ʽ��8Ϊɨ�������ȣ�XXXXXXXXΪʵ��ɨ����
    uiOffset = 0;
    char *qrhead = "+QCAMPRES: 0,";
    char *qrPre = strstr(data, qrhead);
    if (qrPre == NULL)
    {
        return false;
    }

    char *qrStart = qrPre + strlen(qrhead);
    uiOffset += strlen(qrhead);
    // ��ʣ�µĵ�һ���̺�
    char *firstSeq = strstr(qrStart, ",");
    if (firstSeq == NULL)
    {
         TRACE("QR data %s", data);
        return false;
    }
    uiOffset += firstSeq - qrStart+1;
    // ��ʣ�µĵڶ����̺�
    char *secSeq = strstr(firstSeq + 1, ",");
    if (secSeq == NULL)
    {
        return false;
    }
    uint32_t len = secSeq - firstSeq;
    char lenText[8] = {0};
    if (len > 8)
    {
        return false;
    }

    memcpy(lenText, firstSeq + 1, len);
    uint32_t copyLen = atoi(lenText);

    uiOffset += secSeq - firstSeq;
    // TRACE("uiOffset = %d",uiOffset);
    // TRACE("copyLen = %d",copyLen);
    // TRACE("qrCodeLen = %d",qrCodeLen);
    if(copyLen > uiDatalen-uiOffset)
    {
        FUN_IN_ERR;
        return false;
    }

    *OutLen = copyLen;
    memmove(qrCode, secSeq + 1, copyLen);
    qrCode[copyLen] = 0;
    return TRUE;
}

short QrCamScan(unsigned char *buf, unsigned short *plen, int iTimeout)
{
    short ret = TY_ERR;
    short sRc;
    unsigned long ulTick = Lib_SysGetTimer() + iTimeout;
    unsigned long uiCodeLen = 0;

    if ((NULL == buf) || (NULL == plen) || (0 == (*plen)) || (19 > *plen))
    {
        //���뻺�泤��Ϊ0
        return TY_ERR;
    }

    while (1)
    {
        sRc = Lib_CamGetResult(buf, *plen);
        // TRACE("QrCamScan = %d", sRc);
        if (sRc > 0)
        {
            if (FALSE == prvCheckQrRlt((char*)buf, (char*)buf, sRc, &uiCodeLen))
            {
                // ɨ������쳣,���¿���ɨ��
                Lib_CamOpen();
                continue;
            }

            // *plen = strlen(buf);
            *plen = uiCodeLen;

            // TRACE("*plen = %d", *plen);
            ret = TY_OK;
            QrCamScanSuccessLedCtrl(1);

            BeepOn();
            break;
        }
        //ȡ�����˳�
//        if (UI_INPUT_CANCEL == UIWaitKey(100, 0))
        if (KB_CANCEL == Lib_KbGetKey())
        {
            BeepOn();
            return UI_INPUT_CANCEL;
        }

        if (ulTick < Lib_SysGetTimer())
        {
            return TYERR_TIMEOUT;
        }

        Lib_DelayMs(1); //TP30N����ɨ�費��Delay,�����Ӱ���ǩ����
    }
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�BarCodeScan
// ���ܣ�����ɨ��
// ������ucMode =1 ������ʶ����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short BarCodeScan(int iTimeout)
{
	unsigned char aucTemp[255];
	unsigned short wLen;

	Lib_LcdRefresh();

//	UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, "Please Show QR");
//	DisTradeAmt(ALIGN_M, 2, 1);
    
	//AudioPlay(AUDIO_USR_STR, "���ʾ������");
	
	if(TY_OK != QrCamOpen())
    {
       QrCamClose();
       return TY_ERR;
    }
    Lib_LcdDrowArea(0xffff, 0, 0, 320, 240);
    Lib_LcdRefresh();
	Lib_LcdSetBrightLevel(8);

	//Lib_LcdSetBackLight(2);
    wLen = sizeof(aucTemp);
    if(TY_OK == QrCamScan(aucTemp, &wLen, iTimeout))
    {        
        BeepOn();
        aucTemp[wLen] = 0;
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
        //TlvSetTagValueToTlv(g_aucTradeDataSpace, TAG_FFF201, aucTemp, wLen);
        QrCamClose();
		extern ST_TEMINAL_PARAM g_teminal_param;
		Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);

        return TY_OK;
    }
    else
    {
       QrCamClose();
	   Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
       return TY_ERR;
    }
}

short OnlineBSQrTradeSetSendData(unsigned char *pucOut, unsigned short *pucOutLen)
{
	extern unsigned char payBuffer[271];
	*pucOutLen = sizeof(payBuffer);
	// TRACE( "!!! tcp prepare buff size = %d\r\n", *pucOutLen);
	memcpy(pucOut, payBuffer, *pucOutLen);
	return TY_OK;
}

//----------------------------------------------------------------------------- 
// ���ƣ�OnlineTradeDealRecvData
// ���ܣ���ά�����ѱ��Ĵ���
// ��������������Ϊ2�ֽڳ���+8583���ݰ�
// ���أ� 
// ˵����
//-----------------------------------------------------------------------------
short OnlineBSQrTradeDealRecvData(unsigned char *pucIn, unsigned short usInLen)
{
	// TRACE("OnlineBSQrTradeDealRecvData");

	if (usInLen <= 0)
		return TY_ERR;

	for (int i=0; i<usInLen; i++)
	{
		// TRACE("0x%02x", pucIn[i]);
	}
	return TY_OK;
}

short UIOnlineBSQrcodeTrade(int iTimeout, unsigned long ulOpCode)
{
	short sRC;

	//���׳�ʼ��
	sRC = CupTradeInit(iTimeout, ulOpCode);
	if (TY_OK != sRC)
	{
		return sRC;
	}

	//1.��ȡ������
	sRC = CupOpSum(iTimeout, 1, NULL, FALSE);
	if (TY_OK != sRC)
	{
		return sRC;
	}
	
#if 1	
	//2.//ɨ���ά�룬���ö�ά������΢�ţ�֧����
	sRC =BarCodeScan(iTimeout);
	if (TY_OK != sRC)
	{
		//AudioPlay(AUDIO_USR_STR, "����ȡ��");
		return sRC;
	}
#endif	
    Lib_LcdClrScreen();
	//2.����8583��
	sRC = CupOpTx8583Pack(OnlineBSQrTradeSetSendData, iTimeout);
	if (TY_OK != sRC)
	{
		return sRC;
	}

	//3.����8583��������
	sRC = CupOpRx8583Pack(iTimeout, ulOpCode, OnlineBSQrTradeDealRecvData);
	if (TY_OK != sRC)
	{
		return sRC;
	}

    //Lib_LcdDispMemset(DEFAULT_BACK_COLOR, 0, 30, 320, 210);
	UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
	UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
	UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, TIP_TRADE_OK);
	
	char aucTemp[40],aucBuf[128];
	
	// ��ʾ���׽��
	memset(aucTemp, 0, sizeof(aucTemp));
	memset(aucBuf, 0, sizeof(aucBuf));
	memcpy(aucBuf, globalTradeRecord.aucSum,  6);
	BcdSum2AscSum((unsigned char *)aucBuf, (char*)aucTemp);
	memset(aucBuf, 0, sizeof(aucBuf));
    sprintf(aucBuf, "%s\n%s%s\n%s", TIP_QR_TRADE_SUCC, TIP_AMOUNT, aucTemp, TIP_PRINTING);

    MessageBox(aucBuf, MB_CENTER|MB_COLOR_GREEN, 0);

	//���ӽ��׼�¼
	ApiAddRec(&globalTradeRecord);

	//AudioPlay(AUDIO_STR_AND_AMOUNT, (unsigned char *)aucTemp);
	// �����˳�
    PrintReceipt();

	return sRC;
}


unsigned char Flg_NeedCamer = 0;
void CamEnableControl(unsigned char Flg)
{
    if( Flg == 1) //
    {
        Flg_NeedCamer = 1;
    }
    else if( Flg == 0)
    {
        QrCamClose(); //�ر�����ͷ
        Flg_NeedCamer = 0; //������ϵ��־
    }
}

unsigned char GetCamEnableStatus()
{
    return Flg_NeedCamer;
}

