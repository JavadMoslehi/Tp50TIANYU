//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ʵ��ͨѶ��ع���
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __COMMUNICATION_H__
#define __COMMUNICATION_H__

#include "LibApi.h"
#include "Drv.h"

//---------------------------------------------------------------------------
//�궨��
//---------------------------------------------------------------------------

// ͨѶĬ�ϳ�ʱʱ��
#define NET_MAX_INIT_TIME          (180*1000)      // ģ������ʼ��ʱ�䣨���룩
#define NET_MAX_TCPLINK_TIME       (15*1000)       // TCP���ӳ�ʱʱ�䣨���룩
#define NET_MAX_TX_TIME            (20*1000)       // ���ݷ��ͳ�ʱʱ�䣨���룩
#define NET_MAX_RX_TIME            (15*1000)       // ���ݽ��ճ�ʱʱ�䣨���룩
#define NET_WIFI2GPRS_TIME         (10*1000)       // WiFi�쳣�л�GPRSʱ�䣨���룩
#define NET_MAX_SSLLINK_TIME       (15*1000)       // SSL���ӳ�ʱʱ�䣨���룩


#define SINGLE_RECV_LEN             1024

//---------------------------------------------------------------------------
//��������
//---------------------------------------------------------------------------

short UIWireNetInit(void);
short UIWireNetReset(int iTimeout);
short UIWireNetTcpLink(int timeout);
short UIWireNetTcpTx(uint8_t *data, uint16_t data_len, int timeout);
short UIWireNetTcpLinkWithIpAndPort(uint8_t*domainName, uint16_t port,  int timeout);
short UIWireNetTcpRx(uint8_t *recv, uint16_t *recv_size, int timeout, uint8_t close_flag);
short UIWireNetClose(void);
unsigned char GetNetWorkMode(void);
short SetNetWorkMode(unsigned char ucMode);
short UIWireNetTcpRxEx(uint8_t *recv, uint16_t *recv_size, int timeout, uint8_t close_flag);
short UIWireHttpRecv(unsigned char *pucBuf, unsigned short *pusLen);
short UIWireHttpSend(char *pUrl, unsigned char *pucBuf, unsigned short usLen, char *pucExtHeader);


#endif //__COMMUNICATION_H__

