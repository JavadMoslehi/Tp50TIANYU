//------------------------------------------------------------------------------------------------------------------------------ 
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Trade.h
// ����˵����������ع���
// ��ǰ�汾��   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __TRADE_H__
#define __TRADE_H__

#include "LibApi.h"
#include "Debug.h"

//---------------------------------------------------------------------------
//�궨��
//---------------------------------------------------------------------------
#define TT_CONSUMPTION                           0x01102101 // ����
#define TT_LOGIN                                 0x04005101 // ǩ��
#define TT_LOGOUT                                0x04005102 // ǩ��
#define TT_ZH_CONTACT_CONSUMPTION		         0x01109001 // �忨����
#define TT_ZH_NFC_CONTACT_CONSUMPTION		     0x01109002 // �忨�ͷǽ�
#define TT_QR_CONSUMPTION                        0x05000000 // ɨ������
#define TT_NULL									 0xFFFFFFFF // �ս���������


//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

short CupTradeInit(int iTimeout, unsigned long ulOpCode);
short CupOpSum(int iTimeout, unsigned char ucOpSumFlag, unsigned char *pucMaxSum, unsigned char bNeedEnterSum);
short CupOpCardDeal(unsigned long ulOpCode, unsigned char ucInputCardIdEnable, int iTimeout);
short CupOpInputPinProcess(int iTimeout, unsigned long ulOpCode);
short CupOpTx8583Pack(short (*CallBack)(unsigned char *pucOut, unsigned short *pucOutLen), int iTimeout);
short CupOpRx8583Pack(int iTimeout, unsigned long ulOpCode, short (*CallBack)(unsigned char *pucIn, unsigned short usInLen));
void CupOpResultDeal(unsigned long ulOpCode, int iTimeout);
void IsFastRevert(int iTimeout, unsigned long ulOpCode);
void DisplayDisEnbleIC(void);

#endif /*__TRADE_H__*/

