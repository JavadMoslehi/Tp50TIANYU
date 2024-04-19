//------------------------------------------------------------------------------------------------------------------------------ 
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ���������Ƭ����  
// ����˵����  
// ��ǰ�汾��   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __CARD_TRADE_H__
#define __CARD_TRADE_H__

#include "LibApi.h"
#include "Transaction.h"
#include "Timer.h"
//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

short UIOnlineTrade(int iTimeout, unsigned long ulOpCode);
short OnlineTradeDealRecvData(unsigned char *pucIn, unsigned short usInLen);
short OnlineTradeSetSendData(unsigned char *pucOut, unsigned short *pucOutLen);

#endif /*__CARD_TRADE_H__*/

