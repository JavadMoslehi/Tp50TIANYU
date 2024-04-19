//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������M_NetInterface.h
// ����˵����������ز�������
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __M_NET_INTERFACE__
#define __M_NET_INTERFACE__

//-----------------------------------------------------------------------------
// �궨��
//-----------------------------------------------------------------------------

// �ź���Сֵ����Ӧδ����APʱ���ź�ֵ
#define WIFI_RSSI_MIN_VAL (-65536)

// ���繤��ģʽ
typedef enum {
    NET_MODE_GPRS = 0,    // GPRSģʽ
    NET_MODE_WIFI,        // WIFIģʽ
    NET_MODE_WIFI_PRIOR,  // WIFI����ģʽ
} NET_MODE;

// ����ģ������ִ��״̬״̬
typedef enum {
    NET_EXEC_OK = 0,   // ִ�гɹ�
    NET_EXEC_FAIL,     // ִ��ʧ��
    NET_EXEC_TIMEOUT,  // ִ�г�ʱ
    NET_EXEC_WAIT,     // �ȴ���һ����ִ�����
    NET_EXEC_PENDING,  // �ȴ���ǰ����ִ�н��
} NET_EXEC_STATE;

typedef enum  // WIFI��ǰ״̬
{
    WifiInitSta,       // ��ʼ��״̬
    WifiIdleSta,       // ����״̬
    WifiLinkApSta,     // AP����״̬
    WifiLinkTcpSta,    // TCP����״̬
    WifiLinkTcpUtSta,  // TCP͸��״̬
    WifiSmartConfig,   // SMARTCONFIG״̬
    WifiFailure,       // ģ�����״̬
} WIFI_STATUS;

#endif
