//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ���������Ƭ����
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Card.h"

#include "Common.h"
#include "Drv.h"
#include "Idle.h"
#include "Trade.h"

#define CONTACT 0
#define CONTACTLESS 1
#define QPBOC_CONTACTLESS 2
#define MAGNETIC 3

// static unsigned char s_ucCardMode = 0x00;                //��Ƭ���ͣ�����1���Ӵ���2���ǽӿ�3�����俨��5������Ҫ�ÿ�6

ST_MSC_TRACK astCiTrack[TRACK_NUM];
unsigned char aucCiTrackBuf[TRACK_NUM][MSC_TRACK_BUFSIZE];  // ����ŵ�����
unsigned char g_ucCardType = 0xFF;

void CardInitForTrade(void) {
    // ��ʼ����Ƭ��ز���
    //  TRACE("Lib_IccOpen START  IC");

    Lib_IccOpen(ICC_SLOT_EMV_IC);
    Lib_PiccOpen();

    astCiTrack[TRACK1].pucTrackBuf = aucCiTrackBuf[TRACK1];
    astCiTrack[TRACK1].ucTrackValid = 0;
    astCiTrack[TRACK1].ucTrackLen = 0;

    astCiTrack[TRACK2].pucTrackBuf = aucCiTrackBuf[TRACK2];
    astCiTrack[TRACK2].ucTrackValid = 0;
    astCiTrack[TRACK2].ucTrackLen = 0;

    astCiTrack[TRACK3].pucTrackBuf = aucCiTrackBuf[TRACK3];
    astCiTrack[TRACK3].ucTrackValid = 0;
    astCiTrack[TRACK3].ucTrackLen = 0;

    memset(aucCiTrackBuf[TRACK1], 0, MSC_TRACK_BUFSIZE);
    memset(aucCiTrackBuf[TRACK2], 0, MSC_TRACK_BUFSIZE);
    memset(aucCiTrackBuf[TRACK3], 0, MSC_TRACK_BUFSIZE);
    Lib_McrOpen();
}

//-----------------------------------------------------------------------------
// ���ƣ�CheckCardForTradeInDefaultUI
// ���ܣ�Ѱ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short CheckCardForTradeInDefaultUI(void) {
    unsigned char ucTemp = 0;
    int ret = 0;

    if (1 == Lib_IccIsPresent(ICC_SLOT_EMV_IC)) {
        if (CARD_NONE < Lib_IccInquiry(ICC_SLOT_EMV_IC, NULL, NULL, NULL, NULL)) {
            // TRACE("Lib_IccInquiry OK");
            BeepOn();
            ucTemp = SCI_DETECETED;
        }
    }

    if (CARD_NONE < Lib_PiccInquiry(NULL, NULL, NULL, NULL)) {
        // TRACE("Lib_PiccInquiry OK");
        BeepOn();
        ucTemp = NFC_DETECETED;
    }

#if defined(TRACK1_EN)
    ret = Lib_McrRead(&astCiTrack[SDK_TRACK1], &astCiTrack[SDK_TRACK2], &astCiTrack[SDK_TRACK3]);
#else
    ret = Lib_McrRead(NULL, &astCiTrack[SDK_TRACK2], &astCiTrack[SDK_TRACK3]);
#endif
    if (MSC_DETECETED == ret) {
        // TRACE("Lib_McrRead OK");
        BeepOn();
        ucTemp = MSC_DETECETED;
    }
#if 0
    if (ucTemp > 0)
    {
        Lib_IccClose(ICC_SLOT_EMV_IC);
        Lib_PiccClose();
        Lib_McrClose();
        return ucTemp ;
    }
#endif
    return ucTemp;
}
