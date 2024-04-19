//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ParamManage.h
// ����˵����������������
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __PARAM_MANAGE_H__
#define __PARAM_MANAGE_H__

#include "LibApi.h"
#include "LibSysapi.h"
#include"Debug.h"


//---------------------------------------------------------------------------
//�궨��
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//�ն˲���bitmap����:
//---------------------------------------------------------------------------

//�ն˱�ţ�8λ���֣�
#define TERMINAL_NO_BIT                 1
#define TERMINAL_NO_SIZE                8


// ���繤��ģʽ
#define NET_WORK_MODE_BIT               2
#define NET_WORK_MODE_SIZE              1 // ���繤��ģʽ��������

 //��������
#define BRIGHT_LEVEL_BIT                3
#define BRIGHT_LEVEL_SIZE               1
#define BRIGHT_LEVEL_MIN                0
#define BRIGHT_LEVEL_MAX                8
#define BRIGHT_LEVEL_DEF                5

//beep
#define BEEP_BIT                        4

//ssid
#define WIFI_SSID_BIT                   5

#define WIFI_PASS_BIT                   6

#define TIME_ZONE_MIN                   (-48)
#define TIME_ZONE_MAX                   (48)
#define TIME_ZONE_BIT                   7

#define NTP_SERVER_BIT                  8

#define NTP_SYNC_SWITCH_BIT             9

#define NTP_SYNC_INTER_HOUR_MIN         (1)
#define NTP_SYNC_INTER_HOUR_MAX         (24 * 10)
#define NTP_SYNC_INTER_BIT              10

// tms 1IP
#define TMS1IP_BIT                      18
// tms 1�˿�
#define TMS1PORT_BIT                    19
// tms 2IP
#define TMS2IP_BIT                      20
// tms 2�˿�
#define TMS2PORT_BIT                    21
//
 // ����1IP
#define HOST1IP_BIT                     40
 // ����1�˿�
#define HOST1PORT_BIT                   41
 // ����2IP
#define HOST2IP_BIT                     42
 // ����2�˿�
#define HOST2PORT_BIT                   43

 //TMS�·��������汾��
#define TMS_APP_VER_BIT                 76
 //TMS�·��Ĳ����汾��
#define TMS_PARA_VER_BIT                77

 // POSP������ �˿�
#define NET_NAME_POSP_BIT               86
#define NET_NAME_POSP_PORT_BIT          87
 // POSP������ �˿�
#define NET_NAME_POSP_2_BIT             88
#define NET_NAME_POSP_PORT_2_BIT        89

 // TMS������ �˿�
#define NET_NAME_TMS_BIT                91
#define NET_NAME_TMS_PORT_BIT           92
 // TMS������ �˿�
#define NET_NAME_TMS_2_BIT              93
#define NET_NAME_TMS_PORT_2_BIT         94
  // TMSģ�������� �˿�
#define NET_NAME_MODULE_BIT             96
#define NET_NAME_MODULE_PORT_BIT        97


 //POSP���������ʷ�ʽ '1'Ϊ�������ʣ���0��Ϊip����
#define POSP_SERVER_MODE_BIT            90
 //TMS���������ʷ�ʽ '1'Ϊ�������ʣ���0��Ϊip����
#define TMS_SERVER_MODE_BIT             95

 //����˿� CHAR��
#define SERVER_MODE_SIZE                1
#define NETWORK_PORT_SIZE               5
#define NETWORK_ADDR_SIZE               32
//TMS�·��������汾��
#define TMS_APP_VER_SIZE                20
//TMS�·��Ĳ����汾��
#define TMS_PARA_VER_SIZE               20


//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------
//���׼�¼
typedef struct
{
    unsigned char aucTerminalNo[TERMINAL_NO_SIZE];      //�ն˱��
    unsigned char ucNetWorkMode;                        //����ģʽ
    unsigned char ucBrightLevel;                        //���ȼ���
    unsigned char ssid[14];                             //WiFi SSID
    unsigned char pass[32];                             //WiFi PWD
    unsigned char beep_en;                              //�Ƿ���beep
    int timeZone;                                       //ʱ��
    unsigned char ntpDomain[NETWORK_ADDR_SIZE];         //NTP����������
    unsigned char timeSyncSwitch;                       //ʱ���Զ�ͬ������,0��ʾ�ر�,1��ʾ����
    unsigned char SyncInterHour;                        //ʱ���Զ�ͬ���ļ��,��λDay,1-240day������
}ST_TEMINAL_PARAM;

typedef struct
{
    unsigned char ucUseDomainNameEn;                    //�Ƿ�ʹ������ '0'��'1'
    unsigned char aucIP1[15];                           //����1IP
    unsigned char aucIP2[15];                           //����2IP
    unsigned char aucPort1[NETWORK_PORT_SIZE+1];        //����1�˿�, ����'\0'
    unsigned char aucPort2[NETWORK_PORT_SIZE+1];        //����2�˿�
    unsigned char aucDomain1[NETWORK_ADDR_SIZE];        //����1
    unsigned char aucDomain2[NETWORK_ADDR_SIZE];        //����2
    unsigned char aucDomainPort1[NETWORK_PORT_SIZE+1];  //����1�˿�
    unsigned char aucDomainPort2[NETWORK_PORT_SIZE+1];  //����2�˿�
    //unsigned char reserved;                             //Ԥ���ֽ�
}ST_SERVER_PARAM;

typedef struct
{
    unsigned char aucDomain1[NETWORK_ADDR_SIZE];        //����1
    unsigned char aucDomainPort1[NETWORK_PORT_SIZE+1];  //����1�˿�
}ST_MODULE_SERVER_PARAM;

typedef struct
{
    unsigned char newAppVer[TMS_APP_VER_SIZE];
    unsigned char newParaVer[TMS_PARA_VER_SIZE];
}ST_TMS_VER_RECORD;

typedef enum
{
    MAIN_FORE_COLOR_ID,
    MAIN_BACK_COLOR_ID,
    MENU1_FORE_COLOR_ID,
    MENU1_BACK_COLOR_ID,
    MENU2_FORE_COLOR_ID,
    MENU2_BACK_COLOR_ID,
    TIPS_FORE_COLOR_ID,
    TIPS_BACK_COLOR_ID,
}E_ID_COLOR;

typedef enum
{
    ID_TMS_VER_RECORD,
    ID_TMS_VER_INFO,
    ID_TMS_DOWNLOAD_INFO,
    ID_TMS_MODULE_VER_INFO,
    ID_TMS_MODULE_DOWNLOAD_INFO,
    ID_TMS_MODULE_SREVER_INFO,
}E_ID_TMS_FILE;

typedef struct
{
    unsigned short mainForeColor;                //������ǰ��ɫ
    unsigned short mainBackColor;                //�����ڱ���ɫ
    unsigned short menu1ForeColor;               //�˵�1ǰ��ɫ
    unsigned short menu1BackColor;               //�˵�1����ɫ
    unsigned short menu2ForeColor;               //�˵�2ǰ��ɫ
    unsigned short menu2BackColor;               //�˵�2����ɫ
    unsigned short tipsForeColor;                //�ı�ǰ��ɫ
    unsigned short tipsBackColor;                //�ı�����ɫ
}ST_COLOR_PARAM;

typedef enum
{
    SERVER_OPT_POSP_MAIN,                        //POSP ��������
    SERVER_OPT_POSP_BACKUP,                      //POSP ���÷�����
    SERVER_OPT_TMS_MAIN,                         //TMS  ��������
    SERVER_OPT_TMS_BACKUP,                       //TMS  ���÷�����
    SERVER_OPT_TMS_MODULE,                       //TMS  ģ�������
    // 100 ~ MAX Reserved by SDK
    SERVER_OPT_RESERVE_BY_SDK = 100,             //SDK  Ԥ��������
}EN_SERVER_OPT;

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

extern ST_TEMINAL_PARAM g_teminal_param;

//��ȡ�ṹ��ĳ��Ԫ�ص�ƫ��λ��
#if defined ( __CC_ARM )
#define GET_STRUCT_OFFSET(stName, stMem)     ((unsigned int)&(((stName *)0)->##stMem))
#define GET_STRUCT_SIZE(stName, stMem)       (sizeof(((stName *)0)->##stMem))
#else
#define GET_STRUCT_OFFSET(stName, stMem)     ((unsigned int)&(((stName *)0)->stMem))
#define GET_STRUCT_SIZE(stName, stMem)       (sizeof(((stName *)0)->stMem))
#endif

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

short TerminalParamGet(unsigned char ucParamId, void *para, unsigned char *paraSize);
short TerminalParamSet(unsigned char ucParamId, void *para, unsigned char paraSize);
short ServerParamGet(unsigned char ucParamId, unsigned char *pucParam, unsigned char *pucParamLen);
short ServerParamSet(unsigned char ucParamId, unsigned char *pucParam, unsigned char ucParamLen);
short SetColorParam(ST_COLOR_PARAM *param, int paramSize);
short GetColorParam(ST_COLOR_PARAM *param, int paramSize);
unsigned short GetColorParamEx(E_ID_COLOR paramId);

void DeviceParaInit(void);
short GetServerIpPort(char *pucOutIp, unsigned short *pusOutPort);

short SetLanguageParam(unsigned char *param, int paramSize);
short GetLanguageParam(unsigned char *param, int paramSize);

void SetServerOpt(EN_SERVER_OPT serverOpt);
EN_SERVER_OPT GetServerOpt(void);

int ReadTmsFile(E_ID_TMS_FILE tmsId, int offset, void *para, int paraSize);
int WriteTmsFile(E_ID_TMS_FILE tmsId, int offset, void *para, int paraSize);
int EraseTmsFile(E_ID_TMS_FILE tmsId);

//int UpdateTmsSoft(E_ID_TMS_SOFT_OPT tmsSoftOptId, int offset, void *para, int paraSize);
//���ڲ�������Դ�ļ��е��ļ�
int AppendFile(char *fileName, void *para, int paraSize);
int WriteFile(char *fileName, int offset, void *para, int paraSize);
int ReadFile(char *fileName, int offset, void *para, int paraSize);
int InitFilePara(char *fileName, unsigned long fileSize, void (*DefaultInit)(void *para, unsigned long paraSize));
extern unsigned char GetPwrParam(E_INFO ucId);

#endif //__PARAM_MANAGE_H__

