//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Trade.c
// ����˵����������ع���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Trade.h"

#include "Card.h"
#include "Common.h"
#include "Communication.h"
#include "Drv.h"
#include "EmvDemo.h"
#include "Idle.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "Menu.h"
#include "MessageBox.h"
#include "Trade.h"
#include "TradeRecord.h"

// �Ƿ����̳���
void IsFastRevert(int iTimeout, unsigned long ulOpCode) {
}

//-----------------------------------------------------------------------------
// ���ƣ�CupRecordPrepare
// ���ܣ�ҵ���׼�¼׼��
// ������ulOpCode��ҵ�����
// ���أ�
// ˵����__attribute__((unused))��ʾ�������û�б�����,ȥ���þ���
//-----------------------------------------------------------------------------
__attribute__((unused)) static short CupRecordPrepare(unsigned long ulOpCode) {
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�IsCupOpNeedPin
// ���ܣ�����ҵ�������ն˲��������ж��Ƿ���Ҫ������
// ������ulOpCode,ҵ�����
// ���أ�TRUE-��Ҫ���ܣ�FALSE-����Ҫ
// ˵����__attribute__((unused))��ʾ�������û�б�����,ȥ���þ���
//-----------------------------------------------------------------------------
__attribute__((unused)) static unsigned char IsCupOpNeedPin(unsigned long ulOpCode) {
    return false;
}

//-----------------------------------------------------------------------------
// ���ƣ�IsCupOpNeedMasterPin
// ���ܣ�����ҵ�������ն˲��������ж��Ƿ���Ҫ����������
// ������ulOpCode,ҵ�����
// ���أ�TRUE-��Ҫ���ܣ�FALSE-����Ҫ
// ˵����
//-----------------------------------------------------------------------------
__attribute__((unused)) static unsigned char IsCupOpNeedMasterPin(unsigned long ulOpCode) {
    return false;
}

//-----------------------------------------------------------------------------
// ���ƣ�CupTradeInit
// ���ܣ����׳�ʼ��
// ������ulOpCode��ҵ�����
// ���أ�
// ˵�����ò���Ϊ����ҵ��ĵ�һ������Ҫ������������ʾ������TLV�����ʼ��,
//       ����׼������ѯ�Ƿ���Ҫ���潻�׼�¼�������ý������͵ȵȣ�
//-----------------------------------------------------------------------------
short CupTradeInit(int iTimeout, unsigned long ulOpCode) {
    globalTradeRecord.ulOpCode = ulOpCode;
    SetServerOpt(SERVER_OPT_POSP_MAIN);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetCash
// ���ܣ�ʵ�ֽ������Ľ�ת�����Ҷ���Ľ���߲���
// ������
// ���أ�
// ˵�������6�ֽڽ��(bcd)����߲�0
//-----------------------------------------------------------------------------
void SetCash(unsigned char *pcIN, unsigned char pucLen, unsigned char *pcOut) {
    unsigned char aucTemp[12];

    if (pucLen > 12) {
        return;
    }

    memcpy(aucTemp, pcIN, pucLen);

    // ON_TRACE("pucLen1 = %x\r\n",pucLen );
    // TRACE("aucTemp[pucLen-1] = %x\r\n", aucTemp[pucLen - 1]);

    // ����ȡ�Ľ��ת��Ϊbcd��
    if (pucLen < 12) {
        memmove(aucTemp + 12 - pucLen, aucTemp, pucLen);
        memset(aucTemp, '0', 12 - pucLen);  // pad from left
    }
    pucLen = 12;
    AscToBcd((char *)aucTemp, pcOut, 12);
}

//-----------------------------------------------------------------------------
// ���ƣ�CupOpSum
// ���ܣ�����������ʾ�����������
// ������iTimeout
//       ucOpSumFlag��0-��ʾ��1-������
//       pucSum��ucOpSumFlag=0��ʾ����ʾ�Ľ�
//               ucOpSumFlag=1��ʾ���������6BCD (û��������ΪNULL)
//       bNeedEnterSum���Ƿ���Ҫȷ�Ͻ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short CupOpSum(int iTimeout, unsigned char ucOpSumFlag, unsigned char *pucSum, unsigned char bNeedEnterSum) {
      debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "iTimeout: %d, ucOpSumFlag: %hhd, pucSum: %s, bNeedEnterSum: %hhd", iTimeout, ucOpSumFlag, pucSum, bNeedEnterSum);
    //==================================================================
    if (ucOpSumFlag == 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
    }
    //==================================================================
    uint64_t ullMaxSum;
    if (pucSum != NULL) {
        ullMaxSum = BcdToLongLong(pucSum, 6);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
    }
    //==================================================================
    uint8_t ucCashLen;
    uint8_t ucSumArray[12];
    int16_t sRC;
    int8_t acCodeBuff[64];
    uint64_t ullSum;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");

    //==================================================================
    while (true) {
        DispMainTimeSet(true);
        sRC = UIInputSum(ALIGN_L, ucSumArray, &ucCashLen, iTimeout);
        DispMainTimeSet(false);
        // TRACE("@CoolWatcher ucSumArray:");
        // TRACEBUF(ucSumArray, ucCashLen);

        if (UI_INPUT_ENTER != sRC) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
            return sRC;
        }

        if (UI_INPUT_MENU == sRC) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
            return sRC;
        }

        // ������Ϊ�գ���ʾ��������
        if (0 == ucCashLen) {
            // UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
            // UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "Money is NULL");
            // UITextAlign(ALIGN_M, LCD_OP_Y_S+2, DISP_MODE_NORMAL, "Please Repeat Input");
            // UIWaitKey(1000, 1);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
            return UI_INPUT_ENTER_NULL;
            //          continue;
        }

        // ����Ҷ�����6�ֽ�BCD
        SetCash(ucSumArray, ucCashLen, (uint8_t *)acCodeBuff);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "ucSumArray: %s", ucSumArray);

        memcpy(globalTradeRecord.aucSum, acCodeBuff, 6);

        // �ж��������Ƿ񳬹�������ƽ��
        if (NULL != pucSum) {
            ullSum = BcdToLongLong((unsigned char *)acCodeBuff, 6);
            // TRACE("ullSum = %lld\n", ullSum);

            if (ullSum > ullMaxSum) {
                UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
                UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, TIP_AMOUNT_OVER);
                UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_ANY_TO_CONTINUE);
                UIWaitKey(iTimeout, 1);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
                return TY_ERR;
            }
        }
        //==========================================================================================================================================================================
        memset(acCodeBuff, 0, sizeof(acCodeBuff));
        if (ucCashLen < 3) {
            memcpy(acCodeBuff, "0.00", 4);
            memcpy(acCodeBuff + 4 - ucCashLen, ucSumArray, ucCashLen);
            ucCashLen = 4;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
        } else {
            memcpy(acCodeBuff, ucSumArray, ucCashLen - 2);
            acCodeBuff[ucCashLen - 2] = '.';
            memcpy(acCodeBuff + ucCashLen - 1, ucSumArray + ucCashLen - 2, 2);
            ucCashLen = ucCashLen + 1;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
        }
        //==========================================================================================================================================================================

        // ��ʾ������ʾˢ��
        //      strcat((char *)acCodeBuff, "Ԫ");//�ַ���ƴ�ӣ�ƴ��"Ԫ"
        //      UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
        //      UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, acCodeBuff);

        if (bNeedEnterSum) {
            // ȷ�Ͻ��
            UITextAlign(ALIGN_L, LCD_OP_Y_S, DISP_MODE_NORMAL, TIP_CONFIRM_AMOUNT);
            UITextAlign(ALIGN_L, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_ANY_TO_EXIT);

            while (true) {
                // �ȴ��û�ȷ��
                sRC = UIWaitKey(iTimeout, 1);
                if (sRC == UI_INPUT_CANCEL) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
                    break;
                } else if (sRC == UI_INPUT_ENTER) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
                    return TY_OK;
                }
            }
        } else {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
            return TY_OK;
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRADE_VALUE, "");
}

//-----------------------------------------------------------------------------
// ���ƣ�CupOpCardDeal
// ���ܣ���Ƭ����
// ������ulOpCode,ҵ�����
//       ucTradeType,�������ͣ�pboc��Ҫ
//       ucInputCardIdEnable:�Ƿ�֧�����俨��
// ���أ�
// ˵�����������������Ҫ�ÿ������俨�ţ�����ҵ�񣩣�����Ҫ�ÿ�������ҵ��
//-----------------------------------------------------------------------------
short CupOpCardDeal(unsigned long ulOpCode, unsigned char ucInputCardIdEnable, int iTimeout) {
    int16_t sRC;
    uint8_t ucKey;
    //=====================================================================================================================================
#if defined(EMV_KERNEL)
    short sRet = 0;
#endif
    //=====================================================================================================================================
    Lib_IccClose(ICC_SLOT_EMV_IC);
    Lib_PiccClose();

    //=====================================================================================================================================
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UILabelNFC(TIP_PAY_BY_CARD);

    Lib_LcdRefresh();
    CardInitForTrade();

    while (true) {
        // ˢ��rtc
        UIShowStatusBar(MAX_COM_LINES - 1);
        ucKey = KbReadKey();
        if (KB_NULL != ucKey) {
            if (KB_CANCEL == ucKey) {
                sRC = UI_INPUT_CANCEL;
                goto QUIT;
            }// else if(KB_ENTER == ucKey) {
            //   sRC = TY_OK;
            //   goto QUIT;
            // }
            else {
                continue;
            }
        }

        //====================================================================================================================================
        sRC = CheckCardForTradeInDefaultUI();
        // TRACE("sRC=%d\n", sRC);
        if (sRC < 0) {
            continue;
        } else if ((MSC_DETECETED != sRC) && (SCI_DETECETED != sRC) && (NFC_DETECETED != sRC)) {
            continue;
        }
        //====================================================================================================================================
        Lib_McrClose();

#if defined(EMV_KERNEL)
        BeepOn();
        sRet = CardDemo(sRC);
        if (sRet == 0) {
            TRACE("Emv Test OK.\n");
            MessageBox("test ok", MB_CENTER | MB_COLOR_GREEN, 0);
        } else {
            TRACE("Emv Test Failed.\n");
            MessageBox("test failed", MB_CENTER | MB_COLOR_RED, 0);
        }
        // UIWaitKey(5000, 1);
#endif
        sRC = TY_OK;
        break;
    }
QUIT:
    //====================================================================================================================================
    Lib_McrClose();
    Lib_IccClose(ICC_SLOT_EMV_IC);
    Lib_PiccClose();
    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�CupOpTx8583Pack
// ���ܣ�����8583��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short CupOpTx8583Pack(short (*CallBack)(unsigned char *pucOut, unsigned short *pucOutLen), int iTimeout) {
    unsigned char aucPackBuffer[1000];  // 8583��������
    unsigned short usPackLen;           // 8583�������ݳ���
    short sRC;

    // FUN_IN;

    // �ж���������״̬�� ��Щ������Ҫ��ȡ��վ��Ϣ�ȣ�������뱣֤����״̬ok
    sRC = UIWireNetTcpLink(NET_MAX_TCPLINK_TIME);
    if (UI_INPUT_CANCEL == sRC) {
        MessageBox(TIP_USER_CANCEL, MB_CENTER | MB_COLOR_YELLOW, 2000);
        return sRC;
    } else if (TY_OK != sRC) {
        MessageBox(TIP_LINK_FAIL, MB_CENTER | MB_COLOR_YELLOW, 2000);
        return TY_ERR;
    }

    // TCP���ӳɹ����������ݰ�
    MessageBox(TIP_NET_SEND_DATA, MB_CENTER | MB_COLOR_YELLOW, 0);

    Lib_DelayMs(10);

    // 8583���ѱ���
    memset(aucPackBuffer, 0, sizeof(aucPackBuffer));
    usPackLen = sizeof(aucPackBuffer);

    sRC = CallBack(aucPackBuffer, &usPackLen);
    // TRACE("CupOpTx8583Pack() = %d\r\n", sRC);

    // TRACE("!!! tcp prepare11 buff size = %d\r\n", usPackLen);

    Lib_DelayMs(100);

    // ��������
    sRC = UIWireNetTcpTx(aucPackBuffer, usPackLen, NET_MAX_TX_TIME);
    // TRACE("UIWireNetTcpTx ret:%d", sRC);
    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�CupOpRx8583Pack
// ���ܣ�����8583��������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short CupOpRx8583Pack(int iTimeout, unsigned long ulOpCode, short (*CallBack)(unsigned char *pucIn, unsigned short usInLen)) {
    unsigned char aucPackBuffer[1200];
    unsigned short usPackLen;
    short sRC;

    // FUN_IN;

    // ���ݰ�����
    //  UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);
    //  UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, "���ݽ����С�");
    //  UITextAlign(ALIGN_M, LCD_OP_Y_S+1, DISP_MODE_NORMAL, "���Ժ�");
    MessageBox(TIP_NET_RECV_DATA, MB_CENTER | MB_COLOR_YELLOW, 0);

    // DelayMs(1000);

    usPackLen = sizeof(aucPackBuffer);
    sRC = UIWireNetTcpRx(aucPackBuffer, &usPackLen, NET_MAX_RX_TIME, 1);
    if (TY_OK != sRC) {
        // TRACE("CupOpRx8583Pack err");
        return sRC;
    }

    // ��Ӧ���ݴ���
    sRC = CallBack(aucPackBuffer, usPackLen);
    // TRACE("CupOpRx8583Pack() = %d\r\n", sRC);

    if (TY_OK != sRC) {
        // �ȴ��û�ȷ�ϴ�����Ϣ
        UIWaitKey(6000, 1);

        // ����Ƿ��нӴ���û�аγ�
        DisplayDisEnbleIC();
    }
    return sRC;
}

void DisplayDisEnbleIC(void) {
    // ��ʾ�û��ο�
    if ((1 == Lib_IccIsPresent(ICC_SLOT_EMV_IC))) {
        // IC��
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, TIP_PULL_OUT_CARD);
        while (Lib_IccIsPresent(ICC_SLOT_EMV_IC)) {
            //          BuzzerBeep();
            UIWaitKey(1000, 1);
        }

        // IC���Ӵ���
        Lib_IccClose(ICC_SLOT_EMV_IC);
    }
    // TRACE("DisplayDisEnbleIC\r\n");
}

//-----------------------------------------------------------------------------
// ���ƣ�CupOpResultDeal
// ���ܣ�����ҵ����봦���ɹ���ҵ����
// ������ulOpCode��ҵ�����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void CupOpResultDeal(unsigned long ulOpCode, int iTimeout) {
    return;
}
