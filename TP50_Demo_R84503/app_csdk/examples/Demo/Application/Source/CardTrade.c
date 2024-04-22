//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ���������Ƭ����
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "CardTrade.h"

#include "Card.h"
#include "Common.h"
#include "Drv.h"
#include "Language.h"
#include "LibApi.h"
#include "Lib_emv.h"
#include "Menu.h"
#include "MessageBox.h"
#include "Power.h"
#include "Print.h"
#include "Trade.h"
#include "TradeRecord.h"

unsigned char payBuffer[271] = {
    0x01,
    0x0D,  // ����
    0x60,
    0x00,
    0x06,
    0x00,
    0x00,
    0x60,
    0x31,
    0x00,
    0x31,
    0x01,
    0x00,
    0x02,
    0x00,  // ��[00]��,����[004]:[0200]
    0x70,
    0x24,
    0x06,
    0xC0,
    0x20,
    0xC0,
    0x8A,
    0x11,
    0x19,
    0x62,
    0x17,
    0x00,
    0x28,
    0x70,
    0x03,
    0x94,
    0x60,
    0x23,
    0x10,
    0x00,  // ��[02]��,����[019]:[6217002870039460231] ����
    0x00,
    0x00,
    0x00,  // ��[03]��,����[006]:[000000]
    0x00,
    0x00,
    0x00,
    0x00,
    0x11,  // ��[04]��,����[012]:[000000000011] ���
    0x00,
    0x02,
    0x01,  // ��[11]��,����[006]:[000201]
    0x24,
    0x04,
    0x07,
    0x20,
    0x00,
    0x01,
    0x00,
    0x12,
    0x37,
    0x62,
    0x17,
    0x00,
    0x28,
    0x70,
    0x03,
    0x94,
    0x60,
    0x23,
    0x1D,
    0x85,
    0x46,
    0xA1,
    0x70,
    0x1C,
    0xF9,
    0xCB,
    0xAB,
    0x00,
    0x33,
    0x30,
    0x30,
    0x31,
    0x32,
    0x33,
    0x31,
    0x30,
    0x31,
    0x31,
    0x37,
    0x35,
    0x33,
    0x39,
    0x39,
    0x31,
    0x36,
    0x39,
    0x35,
    0x33,
    0x30,
    0x31,
    0x30,
    0x31,
    0x35,
    0x36,
    0x06,
    0x10,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x01,
    0x45,
    0x9F,
    0x26,
    0x08,
    0xC5,
    0x29,
    0xE3,
    0xC5,
    0x8E,
    0xA0,
    0x60,
    0x8C,
    0x9F,
    0x27,
    0x01,
    0x80,
    0x9F,
    0x10,
    0x13,
    0x07,
    0x01,
    0x01,
    0x03,
    0xA0,
    0x00,
    0x00,
    0x01,
    0x0A,
    0x01,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0xF0,
    0xA1,
    0xB8,
    0x3F,
    0x9F,
    0x37,
    0x04,
    0x7E,
    0x9D,
    0xEE,
    0x3A,
    0x9F,
    0x36,
    0x02,
    0x00,
    0x5F,
    0x95,
    0x05,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x9A,
    0x03,
    0x21,
    0x11,
    0x25,
    0x9C,
    0x01,
    0x00,
    0x9F,
    0x02,
    0x06,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x11,
    0x5F,
    0x2A,
    0x02,
    0x01,
    0x56,
    0x82,
    0x02,
    0x7C,
    0x00,
    0x9F,
    0x1A,
    0x02,
    0x01,
    0x56,
    0x9F,
    0x03,
    0x06,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x9F,
    0x33,
    0x03,
    0x60,
    0xE9,
    0xC8,
    0x9F,
    0x34,
    0x03,
    0x00,
    0x00,
    0x00,
    0x9F,
    0x35,
    0x01,
    0x22,
    0x9F,
    0x1E,
    0x08,
    0x31,
    0x32,
    0x33,
    0x34,
    0x35,
    0x36,
    0x37,
    0x38,
    0x84,
    0x08,
    0xA0,
    0x00,
    0x00,
    0x03,
    0x33,
    0x01,
    0x01,
    0x01,
    0x9F,
    0x09,
    0x02,
    0x00,
    0x30,
    0x9F,
    0x41,
    0x04,
    0x00,
    0x00,
    0x00,
    0x06,
    0x00,
    0x12,
    0x22,
    0x00,
    0x00,
    0x36,
    0x00,
    0x06,
    0x45,
    0x44,
    0x36,
    0x32,
    0x33,
    0x38,
    0x30,
    0x46,
};

//-----------------------------------------------------------------------------
// ���ƣ�OnlineTradeSetSendData
// ���ܣ����ѱ������
// ������������ݣ�2�ֽڳ���+8583����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short OnlineTradeSetSendData(unsigned char *pucOut, unsigned short *pucOutLen) {
    *pucOutLen = sizeof(payBuffer);
    // TRACE("!!! tcp prepare buff size = %d\r\n", *pucOutLen);
    memcpy(pucOut, payBuffer, *pucOutLen);

    memcpy(globalTradeRecord.aucCardNo, "01234567890", 11);

    unsigned char aucTimeBcd[7];
    Lib_GetDateTime(aucTimeBcd);
    unsigned char aucTimeStr[12];
    BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);
    unsigned char aucBuf[20];
    memset(aucBuf, 0, sizeof(aucBuf));
    memcpy(aucBuf, "2020-01-01 00:00:00", strlen("2020-01-01 00:00:00"));
    aucBuf[2] = aucTimeStr[0];
    aucBuf[3] = aucTimeStr[1];
    aucBuf[5] = aucTimeStr[2];
    aucBuf[6] = aucTimeStr[3];
    aucBuf[8] = aucTimeStr[4];
    aucBuf[9] = aucTimeStr[5];
    aucBuf[11] = aucTimeStr[6];
    aucBuf[12] = aucTimeStr[7];
    aucBuf[14] = aucTimeStr[8];
    aucBuf[15] = aucTimeStr[9];
    aucBuf[17] = aucTimeStr[10];
    aucBuf[18] = aucTimeStr[11];
    memcpy(globalTradeRecord.aucDateH, aucBuf, 20);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�OnlineTradeDealRecvData
// ���ܣ����ѱ��Ĵ���
// ��������������Ϊ2�ֽڳ���+8583���ݰ�
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short OnlineTradeDealRecvData(unsigned char *pucIn, unsigned short usInLen) {
    // TRACE("OnlineTradeDealRecvData");

    if (usInLen <= 0) {
        // ����ʧ�ܷ����нű�����
        Lib_EmvAfterOnlineProcess(0, pucIn, usInLen);
        return TY_ERR;
    }
    for (int i = 0; i < usInLen; i++) {
        // TRACE("0x%02x", pucIn[i]);
    }
    // �����ɹ������нű�����
    Lib_EmvAfterOnlineProcess(1, pucIn, usInLen);
#if 0
    // �������Ĵ���
	{
	    short sRC;
	    unsigned char aucBuf[]=
	    {
	        0x89, 0x06, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 
	        0x8A, 0x02, 0x30, 0x30, 0x91, 0x0A, 0x1A, 0x1B, 
	        0x1C, 0x1D, 0x1E, 0x1F, 0x2A, 0x2B, 0x30, 0x30,
	    }
        sRC = Lib_EmvAfterOnlineProcess(1, aucBuf, sizeof(aucBuf));
        TRACE("sRC=%d\r\n", sRC);
    }
#endif
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineTrade
// ���ܣ���������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------

short UIOnlineTrade_1(int iTimeout, unsigned long ulOpCode) {
    //     MessageBox("UIOnlineTrade() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)

    //====================================================================================================================
    // unsigned long TradeTime = 0;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "iTimeout: %d, ulOpCode: %ld", iTimeout, ulOpCode);
    if ((TT_CONSUMPTION != ulOpCode) && (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) && (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "");
        return TY_ERR;
    }
    //====================================================================================================================
    short sRC = CupTradeInit(iTimeout, ulOpCode);
    if (sRC != TY_OK) {
        return sRC;
    }
    Transaction transaction;
    //====================================================================================================================
    // sRC = CupOpSum(iTimeout, 1, NULL, false);
    // if (TY_OK != sRC) {
    //     return sRC;
    // }
    uint8_t amount[12 + 1] = {0};
    sRC = userInterface_getAmountFromUser(amount, ARRAY_LENGTH(amount));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "sRC: %hd", sRC);
    if (sRC != TY_OK || string_isEmpty(amount)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "amount: %s", amount);
        return sRC;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "amount: %s", amount);
    transaction_setAmountTransaction(&transaction, amount);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "transaction_getAmountTransaction(&transaction): %s", transaction_getAmountTransaction(&transaction));
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    // TRACE("Start card detect!!!\r\n");
    // MessageBox("Start card detect!!!", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    //====================================================================================================================
    sRC = CupOpCardDeal(ulOpCode, false, iTimeout);
    if (sRC != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    uint8_t pin1[4 + 1] = {0};
    sRC = userInterface_getPin1FromUser(pin1, ARRAY_LENGTH(pin1));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "sRC: %hd", sRC);
    if (sRC != TY_OK || string_isEmpty(pin1)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "pin1: %s", pin1);
        return sRC;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "pin1: %s", pin1);
    transaction_setEncryptedPin1(&transaction, pin1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "transaction_getEncryptedPin1(&transaction): %s", transaction_getEncryptedPin1(&transaction));
    //====================================================================================================================
    sRC = CupOpTx8583Pack(OnlineTradeSetSendData, iTimeout);
    if (sRC != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    sRC = CupOpRx8583Pack(iTimeout, ulOpCode, OnlineTradeDealRecvData);
    if (sRC != TY_OK) {
        IsFastRevert(iTimeout, ulOpCode);
        return sRC;
    }
    //====================================================================================================================
    CupOpResultDeal(ulOpCode, iTimeout);
    //====================================================================================================================
    uint8_t aucTemp[40];
    uint8_t aucBuf[128];
    //====================================================================================================================
    memset(aucTemp, 0, sizeof(aucTemp));
    memset(aucBuf, 0, sizeof(aucBuf));
    memcpy(aucBuf, globalTradeRecord.aucSum, 6);
    BcdSum2AscSum(aucBuf, (char *)aucTemp);
    memset(aucBuf, 0, sizeof(aucBuf));
    sprintf((char *)aucBuf, "%s\n%s%s $\n%s", TIP_TRADE_OK, TIP_AMOUNT, aucTemp, TIP_PRINTING);

    MessageBox((char *)aucBuf, MB_CENTER | MB_COLOR_GREEN, 0);

    // ���ӽ��׼�¼
    ApiAddRec(&globalTradeRecord);

    // AudioPlay(AUDIO_STR_AND_AMOUNT, (unsigned char *)aucTemp);
    //  �����˳�

    PrintReceipt();

    return sRC;
}


short UIOnlineTrade(int iTimeout, unsigned long ulOpCode) {
    //     MessageBox("UIOnlineTrade() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)

    //====================================================================================================================
    // unsigned long TradeTime = 0;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "iTimeout: %d, ulOpCode: %d", iTimeout, ulOpCode);
    if ((TT_CONSUMPTION != ulOpCode) && (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) && (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "");
        return TY_ERR;
    }
    //====================================================================================================================
    short sRC = CupTradeInit(iTimeout, ulOpCode);
    if (sRC != TY_OK) {
        return sRC;
    }
    Transaction transaction;
    transaction_init(&transaction, isoPurchaseFinancial);
    //====================================================================================================================
    // sRC = CupOpSum(iTimeout, 1, NULL, false);
    // if (TY_OK != sRC) {
    //     return sRC;
    // }
    uint8_t amount[12 + 1] = {0};
    sRC = userInterface_getAmountFromUser(amount, ARRAY_LENGTH(amount));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "sRC: %hd", sRC);
    if (sRC != TY_OK || string_isEmpty(amount)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "amount: %s", amount);
        return sRC;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "amount: %s", amount);
    transaction_setAmountTransaction(&transaction, amount);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "transaction_getAmountTransaction(&transaction): %s", transaction_getAmountTransaction(&transaction));
    //====================================================================================================================

    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    // TRACE("Start card detect!!!\r\n");
    // MessageBox("Start card detect!!!", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    //====================================================================================================================
    sRC = CupOpCardDeal(ulOpCode, false, iTimeout);
    if (sRC != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    uint8_t pin1[4 + 1] = {0};
    sRC = userInterface_getPin1FromUser(pin1, ARRAY_LENGTH(pin1));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "sRC: %hd", sRC);
    if (sRC != TY_OK || string_isEmpty(pin1)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "pin1: %s", pin1);
        return sRC;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "pin1: %s", pin1);
    transaction_setEncryptedPin1(&transaction, pin1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, "transaction_getEncryptedPin1(&transaction): %s", transaction_getEncryptedPin1(&transaction));
    //====================================================================================================================
    sRC = CupOpTx8583Pack(OnlineTradeSetSendData, iTimeout);
    if (sRC != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    sRC = CupOpRx8583Pack(iTimeout, ulOpCode, OnlineTradeDealRecvData);
    if (sRC != TY_OK) {
        IsFastRevert(iTimeout, ulOpCode);
        return sRC;
    }
    //====================================================================================================================
    CupOpResultDeal(ulOpCode, iTimeout);
    //====================================================================================================================
    uint8_t aucTemp[40];
    uint8_t aucBuf[128];
    //====================================================================================================================
    memset(aucTemp, 0, sizeof(aucTemp));
    memset(aucBuf, 0, sizeof(aucBuf));
    memcpy(aucBuf, globalTradeRecord.aucSum, 6);
    BcdSum2AscSum(aucBuf, (char *)aucTemp);
    memset(aucBuf, 0, sizeof(aucBuf));
    sprintf((char *)aucBuf, "%s\n%s%s $\n%s", TIP_TRADE_OK, TIP_AMOUNT, aucTemp, TIP_PRINTING);

    MessageBox((char *)aucBuf, MB_CENTER | MB_COLOR_GREEN, 0);

    // ���ӽ��׼�¼
    ApiAddRec(&globalTradeRecord);

    // AudioPlay(AUDIO_STR_AND_AMOUNT, (unsigned char *)aucTemp);
    //  �����˳�

    PrintReceipt();

    return sRC;
}


