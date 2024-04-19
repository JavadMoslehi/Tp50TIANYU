#ifndef _LIB_SYS_API_H
#define _LIB_SYS_API_H
#include "LibTypedef.h"

#define _FAPPEND 0x0008 /* append (writes guaranteed at the end) */
#define _FCREAT 0x0200  /* open with file create */
#define _FTRUNC 0x0400  /* open with truncation */

#define O_RDONLY 0 /* +1 == FREAD */
#define O_WRONLY 1 /* +1 == FWRITE */
#define O_RDWR 2   /* +1 == FREAD|FWRITE */
#define O_APPEND _FAPPEND
#define O_CREAT _FCREAT
#define O_TRUNC _FTRUNC

#define FILE_SEEK_SET 0
#define FILE_SEEK_CUR 1
#define FILE_SEEK_END 2

#define TERMINAL_AID 0
#define TERMINAL_CAPK 1

#define TOPBAR_DISP_TIME_ENABLE 1
#define TOPBAR_DISP_TIME_DISENABLE 0

// ����ԭ��
typedef enum {
    POWERON_CAUSE_UNKNOWN = 0,        // δ֪
    POWERON_CAUSE_PWRKEY = (1 << 0),  // ���ڱ�ʾͨ����Դ������ԭ��
    POWERON_CAUSE_RESET = (1 << 15),  // ���ڱ�ʾAPP��λ����ԭ��

} E_POWERON_CAUSE;

typedef enum {
    ID_DEV_IS_ENTER_APP,      // ��������Ӧ��
    ID_DEV_IS_SE_PROTECT,     // ���SE�Ƿ���
    ID_DEV_IS_NEW,            // ���SE���豸
    ID_DEV_IS_KEY_TRIG,       // �������-�Ƿ񴥷�
    ID_DEV_IS_WIFI_DOWNLOAD,  // ����豸WIFI�Ƿ�����
    ID_DEV_IS_AGING_TEST,     // ����豸�ϻ����Ա�ʶ
} E_DEV_STATE_TYPE;

typedef enum {
    E_FONT_NAME = 0,            // �ֿ��ļ���
    E_FONT_SIZE,                // �ֿ��ļ���С
    E_LANG_TYPE,                // ��������
    E_MENU_XML_NAME,            // XML�˵��ļ���
    E_CHARACTER_ENCODING_TYPE,  // �ַ��������� ��ֵ��ο�����: E_CHARACTER_ENCODING_COLLECTION
    E_TIME_ZONE,                // ʱ��
    E_NTP_SERVER,               // NTP������
    E_NET_MODE,                 // ����ģʽ
    E_APP_VERSION,              // APP�汾
    E_EMV_LIB_VERSION,          // EMV��汾
    E_SELFCHECK_LIB_VERSION,    // �Լ��汾
    E_TIME_DISPLAY,             // ״̬��ʱ����ʾ��ʽ
    E_TMS_LIB_VERSION,          // tms��汾
    E_BATTERY_LIB_VERSION,      // ��ع�����汾
    E_POWER_OFF_TIME,           // �ػ�ʱ��
    E_SLEEP_TIME,               // ����ʱ��
    E_BLACKLIGHT_TIME,          // ����ʱ��
    E_BATTERY_CURV,             // ��� ����
} E_INFO;

// AID
typedef struct
{
    unsigned char AppName[33];      // ����Ӧ��������'\x00'��β���ַ���
    unsigned char AID[17];          // Ӧ�ñ�־
    unsigned char AidLen;           // AID�ĳ���
    unsigned char SelFlag;          // ѡ���־(PART_MATCH ����ƥ��  FULL_MATCH ȫƥ��)
    unsigned char Priority;         // ���ȼ���־
    unsigned char TargetPer;        // Ŀ��ٷֱ���
    unsigned char MaxTargetPer;     // ���Ŀ��ٷֱ���
    unsigned char FloorLimitCheck;  // �Ƿ�������޶�
    unsigned char RandTransSel;     // �Ƿ�����������ѡ��
    unsigned char VelocityCheck;    // �Ƿ����Ƶ�ȼ��
    unsigned long FloorLimit;       // ����޶�
    unsigned long Threshold;        // ��ֵ
    unsigned char TACDenial[6];     // �ն���Ϊ����(�ܾ�)
    unsigned char TACOnline[6];     // �ն���Ϊ����(����)
    unsigned char TACDefault[6];    // �ն���Ϊ����(ȱʡ)
    unsigned char AcquierId[6];     // �յ��б�־
    unsigned char dDOL[256];        // �ն�ȱʡDDOL
    unsigned char tDOL[256];        // �ն�ȱʡTDOL
    unsigned char Version[3];       // Ӧ�ð汾
    unsigned char RiskManData[10];  // ���չ�������
} EMV_APPLIST;

// CAPK
typedef struct
{
    unsigned char RID[5];        // Ӧ��ע�������ID
    unsigned char KeyID;         // ��Կ����
    unsigned char HashInd;       // HASH�㷨��־
    unsigned char ArithInd;      // RSA�㷨��־
    unsigned char ModulLen;      // ģ����
    unsigned char Modul[248];    // ģ
    unsigned char ExponentLen;   // ָ������
    unsigned char Exponent[3];   // ָ��
    unsigned char ExpDate[3];    // ��Ч��(YYMMDD)
    unsigned char CheckSum[20];  // ��ԿУ���
} EMV_CAPK;

extern int Lib_AppInit(void);
extern unsigned char Lib_GetDevState(E_DEV_STATE_TYPE devStateType);
extern void Lib_DelayMs(unsigned long ulMs);
extern int Lib_RtcToUtcSec(unsigned char *pucTimeBuf, unsigned char ucTimeBufSize, unsigned long *pulUtc);
extern int Lib_UtcSecToRtc(unsigned long ulUtc, unsigned char *pucTimeBuf, unsigned char ucTimeBufSize);
extern int Lib_SetDateTime(unsigned char *pucBuf);
extern int Lib_GetDateTime(unsigned char *pucBuf);
extern int Lib_SyncDateTime(char *sntp, int timeZone, int timeoutMs);
extern unsigned long Lib_SysGetTimer(void);
extern int Lib_ReadSn(unsigned char *snBuf, unsigned long bufSize);
extern int Lib_WriteSn(unsigned char *snBuf, unsigned long snLen);
extern int Lib_GetVersion(unsigned char *pucBuf, int buf_size, unsigned char flag);
extern int Lib_GetTermInfo(unsigned char *pucBuf);
extern void Lib_Reboot(void);
extern void Lib_ShutDown(void);
extern void Lib_SysSleep(void);
extern unsigned long Lib_GetBatVoltage(void);
extern int Lib_GetBatChargeState(void);
extern int Lib_ExtPower(void);
extern void *Lib_malloc(unsigned long ulSize);
extern void Lib_free(void *ptr);
extern unsigned char Lib_KbGetKey(void);
extern void Lib_WDGReloadCounter(void);
extern void Lib_Trace(const char *fmt, ...);
extern void Lib_TraceBuf(uint8_t *pBuf, uint16_t len);
extern unsigned char Lib_UsbGetMode(void);
extern void Lib_UsbSetMode(uint8_t mode);
extern unsigned char Lib_GetPwrKeyStatus(void);
extern void Lib_OsApiInit(void *os_api);
extern void Lib_MaintenanceMode(void);
extern unsigned long Lib_GetHardState(void);
extern unsigned long Lib_GetPowerOnCause(void);
extern unsigned char Lib_CheckUpgradeFlag(void);
extern int Lib_TraceLogConfig(unsigned char ucFlag);
extern int Lib_SetInfo(E_INFO ucId, void *pvInfoBuf, unsigned long ulInfoLen);
extern int Lib_GetInfo(E_INFO ucId, void *pvInfoBuf, unsigned long *pulInfoLen);
extern const char *Lib_XmlCvtIdToStr(unsigned short usId);
extern short Lib_GetTerminalAID(unsigned int uiAidIndex, unsigned char *pucTerAid, unsigned int uiSize, unsigned int *puiTerAidLen);
extern short Lib_GetTerminalCapk(const unsigned char pucRid[5], unsigned char ucCapkIndex, unsigned char *pucCapk, unsigned short *pusCapkLen, unsigned char *pucExp, unsigned char *pucExpLen);
extern short Lib_EarseTerminalAIDandCapk(unsigned char ucType);
extern short Lib_SetTerminalAIDAndCapk(unsigned char *pData, unsigned short DataLen, unsigned char ucType);
extern unsigned char Lib_GetAIDandCapkTotal(unsigned char ucTypes);

extern short Lib_GetTerminalCapkEx(EMV_CAPK *pEmv_Capk);
extern short Lib_GetTerminalAidEx(EMV_APPLIST *pEMV_APPLIST, unsigned int uiAidIndex);
extern short Lib_SetTerminalAidEx(EMV_APPLIST *pEmvAppList);
extern short Lib_SetTerminalCapkEx(EMV_CAPK *pEMV_CAPK);

extern void Lib_PowerChargingCtrl(void);

extern short Lib_GetServerIpPortBySDK(char *pucOutIp, unsigned short *pusOutPort);

#endif

// ����������
#ifndef CvtIdToStr
#define CvtIdToStr Lib_XmlCvtIdToStr
#endif
