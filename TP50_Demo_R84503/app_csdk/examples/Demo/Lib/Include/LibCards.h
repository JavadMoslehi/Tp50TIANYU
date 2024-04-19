#ifndef __LIB_CARDS_H__
#define __LIB_CARDS_H__

#include <sys/_stdint.h>
#include <sys/_types.h>

#include "LibTypedef.h"

typedef enum {
    ICC_SLOT_EMV_IC = 0x00,
    ICC_SLOT_SAM1,
    ICC_SLOT_SAM2,
    ICC_SLOT_NON_EMV_IC = 0x80,
} ICC_SLOT;

typedef enum {
#if defined(TRACK1_EN)
    SDK_TRACK1,  //
#endif
    SDK_TRACK2,     //
    SDK_TRACK3,     //
    SDK_TRACK_NUM,  //
} SDK_ST_TRACK_NUM;

typedef struct MSC_TRACK {
    unsigned char *pucTrackBuf;     // �ŵ���Ϣbuffer
    unsigned char *pucTrackTmpBuf;  // �ŵ���������ʱbuffer
    unsigned char ucTrackLen;       // �ŵ���Ϣ����
    unsigned char ucTrackValid;     // �ŵ���Ϣ��Ч��ʶ
} ST_MSC_TRACK, *PST_MSC_TRACK;

// IC��
extern int Lib_IccOpen(unsigned char ucSlot);
extern int Lib_IccInquiry(unsigned char ucSlot, unsigned char *pucAtr, unsigned char *pucAtrLen, unsigned char *pucUid, unsigned char *pucUidLen);
extern int Lib_IccClose(unsigned char ucSlot);
extern int Lib_IccCommand(unsigned char ucSlot, unsigned char *pucSend, unsigned short uSendLen, unsigned char *pucRecv, unsigned short *puRecvLen);
extern int Lib_IccIsPresent(unsigned char ucSlot);

// �ſ�
extern int Lib_McrOpen(void);
extern int Lib_McrClose(void);
extern int Lib_McrRead(PST_MSC_TRACK pstMscTrack1, PST_MSC_TRACK pstMscTrack2, PST_MSC_TRACK pstMscTrack3);

// �ǽӿ�
extern int Lib_PiccOpen(void);
extern int Lib_PiccClose(void);
extern int Lib_PiccInquiry(unsigned char *pucAtr, unsigned char *pucAtrLen, unsigned char *pucUid, unsigned char *pucUidLen);
extern int Lib_PiccCommand(unsigned char *pucSend, unsigned short uSendLen, unsigned char *pucRecv, unsigned short *puRecvLen);
extern int Lib_PiccRemove(void);

#endif
