//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������net_if.h
// ����˵������GPRS��WiFiͳһ��װ
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef _NET_IF_H
#define _NET_IF_H


#include "LibTypedef.h"
#include "SystemLanguage.h"
#include "StringResource.h"

//-----------------------------------------------------------------------------
//�궨��
//-----------------------------------------------------------------------------

//socket ����
#define  SOL_SOCKET  	0xfff    /* options for socket level */

#define SO_DEBUG        0x0001 /* Unimplemented: turn on debugging info recording */
#define SO_ACCEPTCONN   0x0002 /* socket has had listen() */
#define SO_DONTROUTE    0x0010 /* Unimplemented: just use interface addresses */
#define SO_USELOOPBACK  0x0040 /* Unimplemented: bypass hardware when possible */
#define SO_LINGER       0x0080 /* linger on close if data present */
#define SO_DONTLINGER   ((int)(~SO_LINGER))
#define SO_OOBINLINE    0x0100 /* Unimplemented: leave received OOB data in line */
#define SO_REUSEPORT    0x0200 /* Unimplemented: allow local address & port reuse */
#define SO_SNDBUF       0x1001 /* Unimplemented: send buffer size */
#define SO_RCVBUF       0x1002 /* receive buffer size */
#define SO_SNDLOWAT     0x1003 /* Unimplemented: send low-water mark */
#define SO_RCVLOWAT     0x1004 /* Unimplemented: receive low-water mark */
#define SO_SNDTIMEO     0x1005 /* send timeout */
#define SO_RCVTIMEO     0x1006 /* receive timeout */
#define SO_ERROR        0x1007 /* get error status and clear */
#define SO_TYPE         0x1008 /* get socket type */
#define SO_CONTIMEO     0x1009 /* Unimplemented: connect timeout */
#define SO_NO_CHECK     0x100a /* don't create UDP checksum */
#define SO_BINDTODEVICE 0x100b /* bind to device */

#define NET_MODE_TCP    0   //����TCP����
#define NET_MODE_SSL    1   //����SSL����

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

void Net_Init(void);
int Net_Open(int timeout, int (*Call)(int timeout, int ct));
int Net_OpenCb(int timeout, int ct);
int Net_Connect(int fd, char *server,  uint16_t port, int timeout, int (*Call)(int timeout, int ct));
int Net_ConnectCb(int timeout, int ct);
int Net_Read(int fd, uint8_t *buff, int buff_size, int timeout, int (*Call)(int timeout, int ct));
int Net_ReadCb(int timeout, int ct);
int Net_Write(int fd, uint8_t *buff, int len, int (*Call)(void));
int Net_WriteCb(void);
int Net_Close(int fd);
int Net_SetTimeout(int fd, int flag, int timeout);
int Net_Status(int fd, uint8_t flag);

int net_getSocketValue(int fd, uint8_t flag) ;

int NetSsl_Connect(char *server, uint16_t port, unsigned int timeout);
void NetSsl_Disconnect(void);
int NetSsl_Write(uint8_t *data, int data_len, unsigned int timeout);
int NetSsl_Read(uint8_t *buff, int buff_size, unsigned int timeout);
int Net_Reset(int timeout);
short Net_GetSocketMode(void);
short Net_SetSocketMode(unsigned char mode);
int Net_SetSni(unsigned char *ucDoMain, int timeout);

#endif

