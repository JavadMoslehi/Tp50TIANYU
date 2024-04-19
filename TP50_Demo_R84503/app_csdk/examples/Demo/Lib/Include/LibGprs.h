#ifndef __LIB_GPRS_H__
#define __LIB_GPRS_H__

#include <sys/_stdint.h>
#include <sys/_types.h>

#include "LibTypedef.h"

#define AF_INET 2

/* Socket protocol types (TCP/UDP/RAW) */
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3

#define WLS_OK 0                      // �����ɹ�
#define WLS_ERR -5501                 // ���ִ���
#define WLS_NORSP -5502               // ģ��δ��Ӧ����
#define WLS_RSPERR -5503              // ģ�鷵�ء�ERROR��
#define WLS_NOSIM -5504               // û��SIM/UIM��
#define WLS_NEEDPIN -5505             // SIM/UIM����ҪPIN��
#define WLS_NEEDPUK -5506             // SIM/UIM����ҪPUK��
#define WLS_SIMBLOCKED -5507          // SIM/UIM���ѱ���
#define WLS_SIMERR -5508              // SIM/UIM�������ڻ���ҪPIN��
#define WLS_PINERR -5509              // PIN�����
#define WLS_NOTALLOWED -5510          // �˲���������
#define WLS_PARAMERR -5511            // ��������
#define WLS_USERORPWDERR -5512        // �û������������
#define WLS_SNLTOOWEAK -5513          // �ź�̫�����������ߵ�
#define WLS_LINKCLOSED -5514          // ģ��δ���ӵ�����
#define WLS_LINKOPENED -5515          // ģ���Ѿ�����������
#define WLS_LINKOPENING -5516         // ģ�����ڽ�����������
#define WLS_TCPCLOSED -5517           // TCP SocketΪ�ر�״̬
#define WLS_TCPOPENED -5518           // TCP SocketΪ��״̬
#define WLS_TCPOPENING -5519          // ģ�������Դ�һ��TCP Socket
#define WLS_ATTACHED -5520            // ģ���Ѹ���������
#define WLS_DETTACHED -5521           // ģ��δ���������磬����
#define WLS_ATTACHING -5522           // ģ������Ѱ�һ�վ
#define WLS_NOBOARD -5523             // ��ͨ��ģ���
#define WLS_UNKNOWNTYPE -5524         // ��Чģ������
#define WLS_DIALERR -5525             // �û���������ע�ᱻ�����ܾ�������APN���󣬿�Ƿ�ѵ�
#define WLS_TCPSENDERR -5526          // TCP socket ��������ʧ��
#define WLS_TCPCONNECTOVERTIME -5527  // TCP socket���ӳ�ʱ
#define WLS_DIALING -5528             // ���ڲ���
#define WLS_PORTERR -5529             // ���ڴ���
#define WLS_PORTINUSE -5530           // ���ڱ�ռ��
#define WLS_DETECTERR -5531           // ��ѯ����ģ�����
#define WLS_SOCKETOVERRUN -5532       // �����socket��ų���
#define WLS_OTHERR -5533              // ��������

#define CACERT "TP50_CaCert.cer"
#define CLIENTCERT "TP50_ClientCert.cer"
#define CLIENTKEY "TP50_ClientKey.key"
#define CERT_TYPE_CA 0
#define CERT_TYPE_CLIENT 1  // �����ͻ���֤�����Կ��������Ҫͬ�����¡�ɾ��
#define CERT_TYPE_CLIENTKEY 2

// ������ֶε���󳤶�
#define ELE_MAX_LEN 1024  //
#define MCC_MAX_LEN 3     // MCC  3λ (mcc="204")
#define MNC_MAX_LEN 3     // MNC 2λ����3λ (mnc="04")
#define APN_MAX_LEN 127   // APN (apn="live.vodafone.com")
#define USER_MAX_LEN 63   // User (user="vodafone")
#define PWD_MAX_LEN 63    // password (password="vodafone")
#define PROT_MAX_LEN 6    // protocol (protocol="IPV4V6")
#define AUTH_MAX_LEN 1    // auth type (authtype="1")

// socket
#ifndef __SOCKET__
#define __SOCKET__

typedef int SOCKET;
typedef uint32_t in_addr_t;
typedef int socklen_t;

struct in_addr {
    in_addr_t s_addr;
};

typedef struct in_addr in_addr;

typedef struct _CFW_TCPIP_SOCKET_ADDR {
    uint8_t sin_len;
    uint8_t sin_family;
    uint16_t sin_port;
    in_addr sin_addr;
    int8_t sin_zero[8];
} CFW_TCPIP_SOCKET_ADDR;

typedef enum {
    CFW_SIM_0 = 0x00,
    CFW_SIM_1 = 0x01,
    CFW_SIM_END = 0xFF,
    CFW_SIM_ENUM_FILL = 0x7FFFFFFF
} CFW_SIM_ID;

/** This is the aligned version of ip4_addr_t,
   used as local variable, on the stack, etc. */
struct ip4_addr {
    uint32_t addr;
};

typedef struct ip4_addr ip_addr_t;

// add for DNS
typedef enum e_resolv_result {
    RESOLV_QUERY_INVALID,
    RESOLV_QUERY_QUEUED,
    RESOLV_COMPLETE,
    RESOLV_ENUM_FILL = 0x7fffffff
} RESOLV_RESULT;

#endif

struct net_sockaddr {
#if 1
    uint8_t sin_len;
    uint8_t sin_family;
    uint16_t sin_port;
    in_addr sin_addr;
    int8_t sin_zero[8];
#else
    signed short sin_family; /* Address family */
    unsigned short sin_port; /* Port number */
    BYTE sin_addr[16];       /* Internet address */
#endif
};

typedef enum {
    CFW_SOCKET_NONE,
    CFW_SOCKET_CONNECTING,
    CFW_SOCKET_CONNECTED,
    CFW_SOCKET_BEARER_LOSING,
    CFW_SOCKET_CLOSING,
    CFW_SOCKET_COLSED,
    CFW_SOCKET_ERROR,
} socket_status_t;

typedef enum {
    ID_GPRS_IMEI,  // IMEI��
    ID_LOCAL_IP,
    ID_GPRS_IMSI,  // IMSI��
} E_WLS_INFO_ID;

// MCC: 3λ����, ����
// MNC: 2λ����3λ����, ������
// ����TyPosXML�ڵ�(�ڵ�==XML�ļ��е�Ԫ��)
typedef struct tagXmlNode {
    signed char m_ascMCC[MCC_MAX_LEN + 1];    // �ƶ��źŹ�����(Mobile Country Code)
    signed char m_ascMNC[MNC_MAX_LEN + 1];    // �ƶ�������(Mobile NetworkCode)
    signed char m_ascApn[APN_MAX_LEN + 1];    // APN�����
    signed char m_ascUser[USER_MAX_LEN + 1];  // APN������û���
    signed char m_ascPwd[PWD_MAX_LEN + 1];    // APN������û���
    unsigned char m_ucAuth;                   // ��Ȩ��ʽ
    unsigned char m_ucProtocol;               // Э��
    unsigned char m_ucMncLenType;             // �ù��Ҷ�Ӧ��MNC�������� bit0-2λ, bit1-3λ
    unsigned char m_ucApnValidFlag;           // ��Ч��־
    signed char m_ascReservedFields[128];     // Ԥ���ֶ�
} XML_APN_NODE_ST;

typedef enum {
    NET_SYS_2G = 2,
    NET_SYS_3G = 3,
    NET_SYS_4G = 4,
    NET_SYS_5G = 5,
    NET_SYS_NA = 0xFF,
} GPRS_NET_SYS_TYPE;

extern int Lib_WlsInit(void);
extern int Lib_WlsGetInitStatus(void);
extern int Lib_WlsCheckSignal(int *pSignalLevel);
extern int Lib_WlsCheckSim(void);
extern int Lib_WlsGetInfo(E_WLS_INFO_ID id, void *buff, int buffSize);
extern int Lib_WlsGetBSinfo(unsigned char *bsInfo, unsigned long len);
extern int Lib_WlsSetApn(char *pscApn, char *pscUsename, char *pscPassword);
extern int Lib_WlsGetApn(char *pscApn, unsigned long ulApnLen);
extern int Lib_WlsSetDns(unsigned char *pucMainDns, unsigned char *pucBackDns);
extern int Lib_WlsGetDns(char *pscMainDnsBuf, unsigned long ulMainDnsBufLen, char *pscBackDnsBuf, unsigned long ulBackDnsBufLen);

extern int Lib_WlsDnsResolve(char *name, char *result, int len);
extern int Lib_WlsPing(char *dstIpStr, long timeout, int size);
extern int Lib_Wlsioctl(int socket, int cmd, void *arg);

extern int Lib_WlsSocket(int domain, int type, int protocol);
extern int Lib_WlsConnect(int socket, struct net_sockaddr *addr, socklen_t addrLen);
extern int Lib_WlsSend(int socket, void *buf, int size, int flags);
extern int Lib_WlsRecv(int socket, void *buf, int size, int flags);
extern int Lib_WlsSendto(int socket, void *buf, int size, int flags, struct net_sockaddr *addr, socklen_t addrLen);
extern int Lib_WlsRecvfrom(int socket, void *buf, int size, int flags, struct net_sockaddr *addr, socklen_t *addrLen);
extern int Lib_WlsCloseSocket(int socket);
extern int Lib_WlsSetOpt(SOCKET nSocket, int level, int optName, const void *optVal, int optLen);
extern int Lib_WlsGetStatus(SOCKET nSocket);

extern int Lib_SslSaveCerPrivkey(unsigned char *cer, unsigned short cerLen, unsigned char *key, unsigned short keyLen, unsigned char CerType);
extern int Lib_SslDelCerPrivkey(char CerType);
extern int Lib_WlsSslConnect(const char *host, unsigned short port, unsigned int timeoutMs);
extern void Lib_WlsSslDisconnect(void);
extern int Lib_WlsSslSend(void *data, int dataLen, unsigned int timeoutMs);
extern int Lib_WlsSslRecv(void *buff, int buffSize, unsigned int timeoutMs);
extern int Lib_WlsGetNetMode(void);
extern int Lib_WlsSetNetMode(unsigned char netMode);
extern int Lib_WlsSetCFUN(unsigned char value);
extern int Lib_WlsGetOperatorList(char *operatorList, unsigned int length);
extern int Lib_WlsSetOperator(unsigned char mode, char *operator, unsigned int act);
extern int Lib_WlsGetOperator(char *operator, unsigned int length);

extern void Lib_SslGetCert(unsigned char *CaCert, unsigned short *CaCertLen, unsigned char *ClientCert, unsigned short *ClientCertLen);
extern void Lib_SetSslSwitch(unsigned char mode);
extern unsigned char Lib_GetsslSwitch(void);
extern void Lib_SslGetCert(unsigned char *CaCert, unsigned short *CaCertLen, unsigned char *ClientCert, unsigned short *ClientCertLen);
extern short SetSslCert(unsigned char *cer, unsigned short cerLen, unsigned char CerType, unsigned char mode);
extern unsigned char GetSslCertFlag(void);
extern int Lib_WlsSslGetStatus(void);

// APN Network adaptive registration network
extern int Lib_NetAutoInit(unsigned char ucInitType);
// Query APN node information
extern XML_APN_NODE_ST *Lib_WlsGetAPNList(unsigned long *ptrApnNum);

extern int Lib_WlsGetApnAuth(unsigned char *pucType, unsigned char *pucAuthProt);
extern int Lib_WlsSetApnExt(char *pscApn, char *pscUsename, char *pscPassword, unsigned char ucType, unsigned char ucAuthProt);

extern void Lib_WlsNetActRefresh(unsigned char *pucNetAct);
extern int Lib_WlsSetSni(unsigned char *ucDoMain, int timeout);

#endif
