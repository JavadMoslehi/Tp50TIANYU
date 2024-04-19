//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������menu.h
// ����˵�����˵�����ʵ��
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __MENU_H__
#define __MENU_H__

#include "DateTime.h"
#include "LanguageEN.h"
#include "LibApi.h"
#include "LibArray.h"
#include "Network.h"
#include "SystemLanguage.h"
#include "UserInterface.h"
#include "Crypto.h"
#include "CryptoTest.h"
#include"Reciept.h"
#include "OnlineTest.h"
#include "Keyboard.h"


#include "Operator.h"





#include "BarcodeTrade.h"
#include "Battery.h"
#include "CardTrade.h"
#include "Common.h"
#include "Communication.h"
#include "DevTime.h"
#include "Drv.h"
#include "Esig.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "LanguageProcess.h"
#include "LanguageResource.h"
#include "LibHardwareDiagnosis.h"
#include "LibSysApi.h"
#include "Logon.h"
#include "MessageBox.h"
#include "OnlineTest.h"
#include "ParamManage.h"
#include "Power.h"
#include "Print.h"
#include "Tms_Moudle.h"
#include "Tms_Ryx.h"
#include "Trade.h"
#include "TradeRecord.h"
#include "Ui.h"
#include "WiFiConfig.h"
#include "net_if.h"
//-----------------------------------------------------------------------------
// ���Ͷ���
//-----------------------------------------------------------------------------

typedef struct tagOperator {
    int status;
    int mode;
    char plmn[8];
    char shortname[16];
    char longname[64];
    char view[32];
} t_OperatorTable;

//-----------------------------------------------------------------------------
// ��������
//-----------------------------------------------------------------------------

extern t_OperatorTable s_OperatorList[16];

//-----------------------------------------------------------------------------
// ��������
//-----------------------------------------------------------------------------

short UICommParamSet(int iTimeout);
short UIICCardPayMenu(int iTimeout);
void UIShowStatusBar(unsigned char ucY);
unsigned int Lib_GetCharPosFromStr(unsigned char ucChar, unsigned char *pucData, unsigned int uiDataLen);
short UIOperatorList(int iTimeout);
short UISetHostAddr(char *pInT, unsigned char ucBitMap, int iTimeout);
short UIManageMenu(int timeout);

#endif /*__ONLINE_QRCODE_TRADE_H__*/
