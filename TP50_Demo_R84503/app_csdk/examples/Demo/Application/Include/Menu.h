//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������menu.h
// ����˵�����˵�����ʵ��
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __MENU_H__
#define __MENU_H__

#include "BarcodeTrade.h"
#include "Battery.h"
#include "CardTrade.h"
#include "Common.h"
#include "Communication.h"
#include "Crypto.h"
#include "CryptoTest.h"
#include "DateTime.h"
#include "DevTime.h"
#include "Drv.h"
#include "Esig.h"
#include "Input.h"
#include "Key.h"
#include "Keyboard.h"
#include "Language.h"
#include "LanguageEN.h"
#include "LanguageProcess.h"
#include "LanguageResource.h"
#include "LibApi.h"
#include "LibArray.h"
#include "LibHardwareDiagnosis.h"
#include "LibSysApi.h"
#include "Logon.h"
#include "MessageBox.h"
#include "Network.h"
#include "OnlineTest.h"
#include "Operator.h"
#include "ParamManage.h"
#include "Power.h"
#include "Print.h"
#include "Reciept.h"
#include "SystemLanguage.h"
#include "Tms_Moudle.h"
#include "Tms_Ryx.h"
#include "Trade.h"
#include "TradeRecord.h"
#include "Ui.h"
#include "UserInterface.h"
#include "WiFiConfig.h"
#include "net_if.h"
#include "TransactionsReports.h"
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

//=================================================================================================================================================================================================================
Menu *menu_reset(Menu *__this__);
void menu_setTitle(Menu *__this__, uint8_t *title);
uint8_t *menu_getTitle(Menu *__this__);
void menu_setMenuFunction(Menu *__this__, MenuFunction menuFunction);
MenuFunction menu_getMenuFunction(Menu *__this__);
void menu_setMenuFunctionParameter(Menu *__this__, int32_t parameter);
int32_t menu_getMenuFunctionParameter(Menu *__this__);
Menu *menu_menu(Menu *__this__, uint8_t *title, MenuFunction menuFunction, int32_t parameter);
//=================================================================================================================================================================================================================
Menu *menuArray_reset(Menu __thisArray__[], size_t __thisArrayLength__);
Menu *menuArray_menuArray(Menu __thisMenuArray__[], size_t __thisMenuArrayLength__, uint8_t *titleStringArray[], size_t titleStringArrayLength, MenuFunction menuFunctionArray[], size_t menuFunctionArrayLength, int32_t parameterArray[], size_t parameterArrayLength);
//=================================================================================================================================================================================================================
#endif /*__ONLINE_QRCODE_TRADE_H__*/
