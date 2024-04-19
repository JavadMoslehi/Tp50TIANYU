//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ��������豸�Զ����㷨�ӿ�
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __COMMON_H__
#define __COMMON_H__

#include "LibTypedef.h"
#include "version.h"
#include "Debug.h"

//-----------------------------------------------------------------------------
//�궨��
//-----------------------------------------------------------------------------
//0-ά��ģʽ��1-TMSģʽ��2-��Ӧ��ģʽ
#define USB_WORK_MODE       0
#define TMS_WORK_MODE       1
#define SUBAPP_WORK_MODE    2

#define TY_OK                           (0) /**< ��ȷ */
#define TY_ERR                          (-1) /**< һ����� */
#define TYERR_PARAMETER                 (-2) /**< �������� */
#define TYERR_OUT_OF_MEMORY             (-3) /**< �ڴ治�� */
#define TYERR_TIMEOUT                   (-4) /**< ��ʱ */

/* UI�������ֵ���� */
#define UI_INPUT_ENTER                  (0)
#define UI_PY_INPUT_DONE                (1)
#define UI_RF_ACTIVE_DONE               (2)
#define UI_INPUT_CANCEL                 (-1003)
#define UI_INPUT_CLEAR                  (-1004)
#define UI_INPUT_TIMEOUT                (-1005)
#define UI_INPUT_UP                     (-1006)
#define UI_INPUT_DOWN                   (-1007)
#define UI_INPUT_CANT_DISPLAY           (-1008)
#define UI_INPUT_DIFFERENT_PWD          (-1009)
#define UI_WRONG_PWD                    (-1010)
#define UI_CHANGE_PWD_FAIL              (-1011)
#define UI_PY_NO_MATCH                  (-1012)
#define UI_PY_INPUT_NONE                (-1013)/* û�������κ�ƴ�� */
#define UI_RF_ACTIVE_FAIL               (-1014)
#define UI_RF_ACTIVE_TIMEOUT            (-1015)
#define UI_RF_ACTIVE_CANCEL             (-1016)
#define UI_INPUT_DEFAULT_STR_FMT_ERR    (-1017)/* Ĭ���ַ�����ʽ���� */
#define UI_INPUT_FMT_NOT_SUPPORT        (-1018)
#define UI_CA_PARAM_NULL                (-1019)/* CA����Ϊ�� */
#define UI_AID_PARAM_NULL               (-1020)/* AID����Ϊ�� */
#define UI_POWER_OFF                    (-1021)
#define UI_INPUT_MENU                   (-1022)
#define UI_INPUT_ZM					    (-1023)
#define UI_NO_RECORD				    (-1024)
#define UI_INPUT_FUN				    (-1025)
#define UI_INPUT_ENTER_NULL             (-1035)

#define UI_SWITCH_GPRS                  (-2000)

typedef enum
{
    E_ID_EMPTY = 0,             // 20x20�հ�ͼƬ, �����ͼ����������Ϊ20x20

    E_ID_DEBUG,
    E_ID_USB,

	E_ID_BAT_DIS_C0,        // �ŵ�����
    E_ID_BAT_DIS_C1,        // �ŵ�����
    E_ID_BAT_DIS_C2,        // �ŵ�����
    E_ID_BAT_DIS_C3,        // �ŵ�����
    E_ID_BAT_DIS_C4,        // �ŵ�����

    E_ID_BAT_CHARGING,      // �����
	E_ID_BAT_CHARGE_FULL,   // �ѳ���

	E_ID_GPRS_NOSIM,
	E_ID_GPRS_FAIL,
	E_ID_GPRS_CSQ_1,
    E_ID_GPRS_CSQ_2,
    E_ID_GPRS_CSQ_3,
    E_ID_GPRS_CSQ_4,

	E_ID_WIFI_01,			//���ź�
    E_ID_WIFI_11,			//���źţ�1��
    E_ID_WIFI_12,			//���źţ�2��
    E_ID_WIFI_13,			//���źţ�3��
	E_ID_WIFI_14,			//������

	E_ID_DATA_UP,			// �����ϴ�
	E_ID_DATA_DOWN,			// ��������
	E_ID_DATA_UP_DOWN,		// �����ϴ�����
	E_ID_DATA_NOT_UP_DOWN,	// ����û���ϴ�����

	E_ID_WIFI_CONNECTED,	//WIFI������ͼ��

    E_ID_CONTACT_BAD,		// ���ģ��Ӵ���
    E_ID_CONTACTLESS,       // �ǽ�
	E_ID_CONTACT,			// �Ӵ���

    E_ID_WIFI_CONNECTING_1,           //WIFI������ͼ��
    E_ID_WIFI_CONNECTING_2,           //WIFI������ͼ��
    E_ID_WIFI_CONNECTING_3,           //WIFI������ͼ��
    E_ID_WIFI_CONNECTING_4,           //WIFI������ͼ��
    E_ID_WIFI_CONNECTING_5,           //WIFI������ͼ��
    E_ID_WIFI_CONNECTING_6,           //WIFI������ͼ��
	E_ID_WIFI_CONNECTING_7,           //WIFI������ͼ��
	E_ID_WIFI_CONNECTING_8,           //WIFI������ͼ��

	E_ID_TIME = 150,
	E_ID_GPRS_TYPE,                   // 4G ICON
    E_ID_BEEP_ON,                     //BEEP ON ICON
    E_ID_BEEP_OFF,                    //BEEP OFF ICOn
    E_ID_GPRS_OPERATOR_1,             //SIM Operator
    E_ID_GPRS_OPERATOR_2,
    E_ID_GPRS_OPERATOR_3,
    E_ID_GPRS_OPERATOR_4,

	E_ID_TOTAL,
}WIFI_ICON_TYPE;

typedef struct
{
    void (* CbTopBarTimeFormat)(unsigned char *paucRtcTime, unsigned char *paucRtcTimeStr, unsigned char *ucRtcTimeStrLen);
    unsigned char uc_Switch;//����
}ST_TOPBAR_TIME_PARAM;


#ifndef MAX
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#endif
// ��ǰϵͳʱ���start�Ƿ񳬹�delta
#define IS_TIME_OUT(start, delta)       ((unsigned long)(Lib_SysGetTimer() - (unsigned long)(start)) >= (unsigned long)(delta))
// ����Ԫ�ظ���
#define ITEM_OF(array)                  (sizeof(array)/sizeof(array[0]))






#define TRACE                   ApiLibTrace
#define TRACEBUF                ApiLibTraceBuf
#define FUN_IN				    {TRACE("@TP50--->%s:%d:%s\n", __FILE__, __LINE__, __FUNCTION__);}
#define FUN_IN_ERR			    {TRACE("@TP50--->%s:%d:%s ------------ERR------------\r\n", __FILE__, __LINE__, __FUNCTION__);}
//#define TRACE_LOG(fmt, ...)	    {TRACE("APP@ Line: %d,Func: %s," fmt"\n", __LINE__, __FUNCTION__, ##__VA_ARGS__);}
#define TRACE_LOG(fmt, ...)	    {TRACE("@CoolWatcher, File: %s, Function: %s(), Line: %ld," fmt"\n", __FILE__, __FUNCTION__, __LINE__, ##__VA_ARGS__);}



//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------
short AscToBcd(char *pcAsc, unsigned char *pucBcd, unsigned short usLen);
short BcdToAsc(unsigned char *pucBcd, char *pcAsc, unsigned short usLen);
int BcdToInt(unsigned char *pucBcd, unsigned char ucBcdLen);
int IntToBcd(unsigned long intDat, unsigned char *bcdDat, unsigned short intLen);
signed long long BcdToLongLong(unsigned char *pucBcd, unsigned char ucBcdLen);
unsigned char DateIsLegal(unsigned long year, unsigned char month, unsigned char day);
void BcdSum2AscSum(unsigned char *pucIn, char *pucOut);
short IsLeapYear(unsigned long ulYear);
short DateCheck(unsigned char ucMonth1, unsigned char ucDay1);
int ty_strcspn(const char * string,const char * control);
int iSplitStr(const char *pcStr, int iStr1Len, char *pcStr1, char *pcStr2);
void itoaw (int n,char s[]);
void ApiLibTrace(const char *fmt, ...);
void ApiLibTraceBuf(uint8_t *pBuf, uint16_t len);
void SetTraceLogConfig(unsigned char ucFlag);
unsigned char GetTraceFlag(void);


#endif //__COMMON_H__

