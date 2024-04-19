//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Logon.c
// ����˵����POSǩ��
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Logon.h"

#include "Common.h"
#include "Input.h"
#include "Language.h"
#include "MessageBox.h"
#include "Trade.h"
#include "Ui.h"

char *g_logonbuf = "\x00\x3C\x60\x00\x06\x00\x00\x60\x31\x00\x31\x01\x00\x08\x00\x00\x20\x00\x00\x00\xC0\x00\x12\x00\x02\x00\x33\x30\x30\x31\x32\x33\x31\x30\x31\x31\x37\x35\x33\x39\x39\x31\x36\x39\x35\x33\x30\x31\x30\x00\x11\x00\x00\x00\x36\x00\x40\x00\x03\x30\x31\x20";
short OnlineLogonSetSendData(unsigned char *pucOut, unsigned short *pucOutLen) {
    *pucOutLen = 62;
    memcpy(pucOut, g_logonbuf, *pucOutLen);
    return TY_OK;
}

short OnlineLogonDealRecvData(unsigned char *pucIn, unsigned short usInLen) {
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineLogon
// ���ܣ�posǩ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIOnlineLogon(int iTimeout) {
    short sRC;

    //unsigned long TradeTime = 0;
    unsigned long ulOpCode = TT_LOGIN;

    // ���׳�ʼ��
    sRC = CupTradeInit(iTimeout, ulOpCode);
    if (TY_OK != sRC) {
        return sRC;
    }

    //    TradeTime = Lib_SysGetTimer();
    // 4.����8583��
    sRC = CupOpTx8583Pack(OnlineLogonSetSendData, iTimeout);
    if (TY_OK != sRC) {
        return sRC;
    }

    // 5.����8583��������
    sRC = CupOpRx8583Pack(iTimeout, ulOpCode, OnlineLogonDealRecvData);
    if (TY_OK != sRC) {
        // �Ƿ����̳���
        IsFastRevert(iTimeout, ulOpCode);
        return sRC;
    }

    // 6.���׳ɹ���������
    CupOpResultDeal(ulOpCode, iTimeout);

    //    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
    //    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "LOGON SUC");
    MessageBox(TIP_LOG_IN_SUCC, MB_CENTER | MB_COLOR_GREEN, 0);
    // �����˳�
    while (1) {
        sRC = UIWaitKey(10000, 1);

        if ((UI_INPUT_CANCEL == sRC) || (UI_INPUT_TIMEOUT == sRC) || (UI_INPUT_ENTER == sRC)) {
            return TY_OK;
        }
    }

    return sRC;
}
