#ifndef __LIB_WIFI_H__
#define __LIB_WIFI_H__

#include "LibGprs.h"
#include "LibTypedef.h"


#define STA_AP_CONNECTING    0
#define STA_AP_CONNECTED     1
#define STA_AP_DISCONNECTED  2

#define STA_TCP_CONNECTING    0
#define STA_TCP_CONNECTED     1
#define STA_TCP_DISCONNECTED   2

#define WIFI_SEND_UNKNOW     0
#define WIFI_SEND_OK         1
#define WIFI_SEND_FAIL       2

typedef struct WIFI_INF
{
    unsigned char  m_ausSSID[50];//ap名称
	unsigned char  m_aucMode[8];//模式：有“Managed”，“auto”
	unsigned char  m_aucEncryptType;//加密类型，“on”有加密，“off”无加密
	unsigned char  m_aucPass[50] ;	//连接AP使用的密码
	signed long  m_aucSignalLevel;//信号强度
}WIFI_INF;




typedef enum
{
    WIFI_PARA_SSID,
    WIFI_PARA_PWD,
    WIFI_PARA_REMOTE_IP,
    WIFI_PARA_REMOTE_PORT,
    WIFI_PARA_LOCAL_PORT,
    WIFI_PARA_TCP_MODE,
    WIFI_PARA_LOCAL_IP,
    WIFI_PARA_NET_GATE,
    WIFI_PARA_NET_MASK,
    WIFI_PARA_LOCAL_MAC,
    WIFI_PARA_SSID_MAC,
    WIFI_PARA_SSL_FLAG,
    WIFI_PARA_FWVER,
    WIFI_PARA_DEL_SSID,
    WIFI_PARA_NET_DNS1,
    WIFI_PARA_NET_DNS2,
} WIFI_PARA_TYPE;


// 网络模块信息
typedef enum
{
    NET_WIFI_INFO_VER = 19,             // 固件版本
    NET_WIFI_INFO_MAC,                  // MAC地址
    NET_WIFI_INFO_CSQ,                  // 信号强度
    NET_WIFI_LOCAL_IP,                  // 本地IP地址
    NET_WIFI_PARA_SSID,                 // WIFI已连接的SSID名称
    NET_WIFI_PARA_PWD,                  // WIFI已连接的SSID密码
    NET_WIFI_CONNECT_STATUS,
    NET_WIFI_SERVER_CH,
    NET_WIFI_CLIENT_CH,
    NET_WIFI_UDP_LPORT,
    NET_WIFI_QUERY_SSID,
    NET_WIFI_DNS_CLEAR,
    NET_WIFI_IP_CONFIG,


	NET_WIFI_CLEAR_AP_INFO = 100,       // 清除WIFI保存的AP信息
    NET_WIFI_SETTING_DEL_SSID,          // 删除SSID记录
    NET_WIFI_SETTING_STATIC_IP,         // WIFI静态IP设置
    NET_WIFI_SETTING_STATIC_DNS,        // WIFI静态DNS
} NET_INFO;


extern int Lib_WifiNetworkUp(void);
extern int Lib_WifiSetMacAddr(unsigned char *pucPara);
extern int Lib_WifiSetGateway(unsigned char *pucPara);
extern int Lib_WifiSetNetMask(unsigned char *pucPara);
extern int Lib_WifiSetLocalIP(unsigned char *pucPara);
extern int Lib_WifiNetworkScan(void);
extern int Lib_WifiGetApStatus(void);
extern int Lib_WifiGetAP(WIFI_INF *pstWifiInf, unsigned short *pusNum, unsigned short usMax);
extern int Lib_WifiConnectAp(unsigned char *pucNetworkType, unsigned char  *pucAuthMode, unsigned char *pucEncryptType, char *pscSSID, unsigned char *pucPwd);
extern int Lib_WifiDisAp(void);
extern int Lib_WifiCheckSignal(int * pSignalLevel);
extern int Lib_WifiSetAutoConnectFlag(unsigned char flag);
extern int Lib_WifiNetworkDown(void);
extern int Lib_WifiGetVersion(char *ver, unsigned short *len);
extern int Lib_WifiGetLinkAp(unsigned char* paraData, unsigned short *paraLen, WIFI_PARA_TYPE paraType);

extern int Lib_WifiConnect(int socket, char *server, unsigned short port);
extern int Lib_WifiSend(int socket, void *data, int dataLen, int flags);
extern int Lib_WifiRecv(int socket, void *buff, int buffSize, int flags);
extern int Lib_WifiDisTcpConnect(void);
extern int Lib_WifiSetOpt(int socket, int level, int optName, const void *optVal, int optLen);
extern int Lib_WifiGetStatus(unsigned char flag);

extern int Lib_WifiSslConnect(char *server, unsigned short port, unsigned long timeout);
extern int Lib_WifiSslSend(void *data, int dataLen, unsigned long timeout);
extern int Lib_WifiSslRecv(void *buff, int buffSize, unsigned long timeout);
extern void Lib_WifiSslDisconnect(void);
extern int Lib_WifiGetInfo(NET_INFO eType, unsigned char *pucStr, unsigned short *pusLen);
extern int Lib_WifiSetInfo(NET_INFO eType, unsigned char *pucStr, unsigned short usLen);

extern int Lib_WifiDNS(unsigned char *ucDoMain, unsigned char *ucIp, unsigned char *usIpLen);

extern short Lib_WifiSetSni(unsigned char *ucDoMain,int timeout);
#endif

