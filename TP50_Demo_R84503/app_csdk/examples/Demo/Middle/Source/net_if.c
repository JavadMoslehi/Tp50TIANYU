//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������net_if.c
// ����˵������GPRS��WiFiͳһ��װ
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "net_if.h"

#include "Common.h"
#include "Communication.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "LibApi.h"
#include "LibGprs.h"
#include "M_NetInterface.h"
#include "MessageBox.h"
static int Net_UrlIpToAddr(char *server, uint16_t port, struct net_sockaddr *addr);
static short Net_UrlToIpStr(char *server, char *Ip, char IpLen);

#define CERT_TYPE_CA 0                                   // CA֤��
#define CERT_TYPE_CLIENT 1                               // �ͻ���֤��͹�Կ
static unsigned char s_aucNetSocketMode = NET_MODE_TCP;  // ȫ�ֱ�����0:ʹ��TCP; 1:ʹ��SSL����

void Net_Init(void) {
    // GPRSģ���ѳ�ʼ��;
    Lib_WlsInit();

    // 4G APN adaptive registration network
    // 0: Non mandatory automatic adaptation
    Lib_NetAutoInit(0);

    // WiFiģ���ʼ��
    Lib_WifiNetworkUp();
    Lib_WifiSetAutoConnectFlag(TRUE);
}

static int Net_GetWifi2GprsFlag(void) {
    if ((GetNetWorkMode() == NET_MODE_WIFI_PRIOR) && (Lib_WlsGetInitStatus() == TY_OK)) {
        return TY_OK;
    }
    return TY_ERR;
}

void Net_DefaultTips(char *tips) {
    EN_SERVER_OPT serverOpt = GetServerOpt();
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    if ((serverOpt != SERVER_OPT_TMS_MAIN) && (serverOpt != SERVER_OPT_TMS_BACKUP) && (serverOpt != SERVER_OPT_TMS_MODULE)) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        MessageBox(tips, MB_CENTER | MB_COLOR_YELLOW, 0);
    } else {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, tips);
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
}

short Net_SetSocketMode(unsigned char mode) {
    if (mode > NET_MODE_SSL) {
        return TY_ERR;
    } else {
        s_aucNetSocketMode = mode;
    }
    return TY_OK;
}

short Net_GetSocketMode(void) {
    return s_aucNetSocketMode;
}

/*
brief:
        socket��ʽ�� ����socket��
        gprs ��ʽ��  Ҫפ������
        wifi ��ʽ�� Ҫ������ap��
        ��������ʽ
para:

return:	>= 0 socket��


˵���� ���wifi֧�ֶ��socket �ţ� wifiģʽ�£����صľ���wifi��socket��

*/

int Net_Open(int timeout, int (*Call)(int timeout, int ct)) {
    int ret;
    uint32_t s_time;
    unsigned char ucNetMode;
    int iTimeout = timeout;

    // ���GPRS��������, WiFi����ģʽ�³�ʱʱ��Ϊ10s, 10s���л�ΪGPRSģʽ
    if (Net_GetWifi2GprsFlag() == TY_OK) {
        iTimeout = NET_WIFI2GPRS_TIME;
    }

    ucNetMode = GetNetWorkMode();
    // WiFi��WiFi��������ͬ����
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        s_time = Lib_SysGetTimer();
        while (Lib_WifiGetApStatus() != STA_AP_CONNECTED) {
            if (Call != NULL) {
                ret = Call(iTimeout, Lib_SysGetTimer() - s_time);
                if ((ret == WLS_NOSIM) || (ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi call back link ap return %d", ret);
                    return ret;
                } else if (ret == UI_SWITCH_GPRS) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi switch gprs %d", ret);
                    SetNetWorkMode(NET_MODE_GPRS);
                    return ret;
                }
            } else {
                if (IS_TIME_OUT(s_time, iTimeout)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi ap link timeout");
                    if (Net_GetWifi2GprsFlag() == TY_OK) {
                        SetNetWorkMode(NET_MODE_GPRS);
                        return UI_SWITCH_GPRS;
                    }
                    return UI_INPUT_TIMEOUT;
                }
            }
        }
        return 1;
    } else {
        s_time = Lib_SysGetTimer();
        while (Lib_WlsGetInitStatus() < 0) {
            if (Call != NULL) {
                ret = Call(timeout, Lib_SysGetTimer() - s_time);
                if ((ret == WLS_NOSIM) || (ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "gprs init call return %d %d", ret, Lib_WlsGetInitStatus());
                    return ret;
                }
            } else {
                if (IS_TIME_OUT(s_time, timeout)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "gprs init timeout");
                    return UI_INPUT_TIMEOUT;
                }
            }
        }

        // gprsģʽ
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            // GPRS����TCP
            ret = Lib_WlsSocket(AF_INET, SOCK_STREAM, 0);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            // GPRS����SSL����ʱ����ʱ����Ҫ���������� 1
            return 1;
        } else {
            return TY_ERR;
        }

        if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "create socket failed, ret = %d", ret);
            return -16;
        }
        return ret;
    }
}

// brief: net open callback
int Net_OpenCb(int timeout, int ct) {
    int ret;
    char buff[128];

    if (GetNetWorkMode() == NET_MODE_GPRS) {
        ret = Lib_WlsCheckSim();
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);
        if (ret == WLS_NOSIM) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "no sim card");
            MessageBox(TIP_NO_SIM_CARD, MB_CENTER | MB_COLOR_RED, 0);
            UITextAlign(ALIGN_M, 5, 0, TIP_ANY_TO_EXIT);
            UIWaitKey(60000, 1);
            return WLS_NOSIM;
        }
    }

    memset(buff, 0, sizeof(buff));
    uint8_t *p = STRING_RESOURCE_NETWORK_INITIALIZING;
    // sprintf(buff, "%s  %02d", TIP_NET_INIT, (timeout - ct) / 1000);
    sprintf(buff, "%s  %02d", p, (timeout - ct) / 1000);
    MessageBox(buff, MB_CENTER | MB_COLOR_YELLOW, 0);
    if (ct - timeout > 0) {
        if (Net_GetWifi2GprsFlag() == TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
            memset(buff, 0, sizeof(buff));
            sprintf(buff, "%s\n %s", TIP_NET_WIFI_ABNORMAL, TIP_NET_SWITCH_GPRS);
            MessageBox(buff, MB_CENTER | MB_COLOR_YELLOW, 0);
            KbWaitingKey(NULL, 1500);
            return UI_SWITCH_GPRS;
        } else {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
            MessageBox(TIP_NET_INIT_TIMEOUT, MB_CENTER | MB_COLOR_YELLOW, 0);
            KbWaitingKey(NULL, 1500);
            return UI_INPUT_TIMEOUT;
        }
    }
    if (KbReadKey() == KB_CANCEL) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        return UI_INPUT_CANCEL;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    return TY_ERR;
}

// brief: ����һ����������, �����ӳ�ʱ
int Net_Connect(int fd, char *server, uint16_t port, int timeout, int (*Call)(int timeout, int ct)) {
    int ret;
    uint32_t s_time;
    uint8_t ucNetMode;
    int iTimeout = timeout;
    char ip_buff[48];

    if (fd < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "fd error, fd= %d", fd);
        return TY_ERR;
    }

    // ���GPRS��������, WiFi����ģʽ�³�ʱʱ��Ϊ10s, 10s���л�ΪGPRSģʽ
    if (Net_GetWifi2GprsFlag() == TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        iTimeout = NET_WIFI2GPRS_TIME;
    }

    ucNetMode = GetNetWorkMode();
    // WiFi��WiFi��������ͬ����
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            // TCP
            ret = Lib_WifiConnect(fd, server, port);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            // SSL
            ret = Lib_WifiSslConnect(server, port, NET_MAX_SSLLINK_TIME);
        } else {
            return TY_ERR;
        }
        if (ret != TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi connect failed, ret = %d", ret);
            return -11;
        }

        s_time = Lib_SysGetTimer();
        while (Lib_WifiGetStatus(0) != 0) {
            if (Call != NULL) {
                ret = Call(iTimeout, Lib_SysGetTimer() - s_time);
                if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    return ret;
                } else if (ret == UI_SWITCH_GPRS) {
                    Net_Close(fd);
                    SetNetWorkMode(NET_MODE_GPRS);
                    return ret;
                }
            } else {
                if (IS_TIME_OUT(s_time, iTimeout)) {
                    if (Net_GetWifi2GprsFlag() == TY_OK) {
                        SetNetWorkMode(NET_MODE_GPRS);
                        return UI_SWITCH_GPRS;
                    }
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi connect timeout");
                    return UI_INPUT_TIMEOUT;
                }
            }
        }
        return TY_OK;
    } else {
        struct net_sockaddr addr;
        ret = Net_UrlIpToAddr(server, port, &addr);

        if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "url/ip to addr failed, ret = %d", ret);
            return -20;
        }
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsConnect(fd, &addr, sizeof(struct net_sockaddr));
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "tcp connection result: %d", ret);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Net_UrlToIpStr(server, ip_buff, sizeof(ip_buff));
            if (ret < 0) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "error");
                return TY_ERR;
            }
            ret = Lib_WlsSslConnect(ip_buff, port, NET_MAX_SSLLINK_TIME);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl connection result: %d", ret);
        } else {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "error");
            return TY_ERR;
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "gprs connect ret = %d", ret);
        s_time = Lib_SysGetTimer();
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsGetStatus(fd);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Lib_WlsSslGetStatus();
        } else {
            return TY_ERR;
        }
        while (ret != CFW_SOCKET_CONNECTED) {
            if (ret == CFW_SOCKET_ERROR) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "socket error, ret: %d", ret);
                return TY_ERR;
            }
            if (Call != NULL) {
                ret = Call(timeout, Lib_SysGetTimer() - s_time);
                // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Calling function ret: %d", ret);
                if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
                    return ret;
                }
            } else {
                if (IS_TIME_OUT(s_time, timeout)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
                    return UI_INPUT_TIMEOUT;
                }
            }

            if (s_aucNetSocketMode == NET_MODE_TCP) {
                ret = Lib_WlsGetStatus(fd);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "tcp connection status ret: %d", ret);
            } else if (s_aucNetSocketMode == NET_MODE_SSL) {
                ret = Lib_WlsSslGetStatus();
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl connection status ret: %d", ret);
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Ooops");
                return TY_ERR;
            }
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "socket connected ret: %d", ret);
        return TY_OK;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "connection failed: %d", ret);
    return TY_ERR;
}
// this is ok and there is no need to change body
int Net_ConnectCb(int timeout, int ct) {
    char buff[128];

    memset(buff, 0, sizeof(buff));
    sprintf(buff, "%s %02d", TIP_NET_CONNECT, (timeout - ct) / 1000);
    Net_DefaultTips(buff);
    if (ct - timeout > 0) {
        // WiFi����ģʽ����ʾ��ʱ
        if (Net_GetWifi2GprsFlag() == TY_OK) {
            memset(buff, 0, sizeof(buff));
            sprintf(buff, "%s\n %s", TIP_NET_WIFI_ABNORMAL, TIP_NET_SWITCH_GPRS);
            Net_DefaultTips(buff);
            KbWaitingKey(NULL, 1000);
            return UI_SWITCH_GPRS;
        } else {
            Net_DefaultTips(TIP_NET_CONNECT_TIMEOUT);
            KbWaitingKey(NULL, 1000);
            return UI_INPUT_TIMEOUT;
        }
    }
    if (KbReadKey() == KB_CANCEL) {
        return UI_INPUT_CANCEL;
    }
    return TY_ERR;
}

// brief: ����socket ״̬
int Net_Status(int fd, uint8_t flag) {
    uint8_t ucNetMode = GetNetWorkMode();
    int ret;
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        ret = Lib_WifiGetStatus(flag);
        if (ret != 0) {
            return TY_ERR;
        }
    } else {
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsGetStatus(fd);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Lib_WlsSslGetStatus();
        } else {
            return TY_ERR;
        }
        if (ret != CFW_SOCKET_CONNECTED) {
            return TY_ERR;
        }
    }
    return TY_OK;
}

int net_getSocketValue(int fd, uint8_t flag) {
    uint8_t ucNetMode = GetNetWorkMode();
    int ret = -9999;
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        ret = Lib_WifiGetStatus(flag);
    } else {
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsGetStatus(fd);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Lib_WlsSslGetStatus();
        }
    }
    return ret;
}

// brief: �������ݣ�
// para:  @timeout,  ��ʱʱ�䣬  timout = 0,   ������,   > 0, ��ʱʱ�䣬
//		 @Call  �ص������� �ڵ�timeout�������У����ã���call ���� = 0�� ���� return;   �μ� Net_ReadCb
// return:
int Net_Read(int fd, uint8_t *buff, int buff_size, int timeout, int (*Call)(int timeout, int ct)) {
    if (fd < 0) {
        return TY_ERR;
    }
    uint32_t s_time;
    int32_t ret;
    uint8_t ucNetMode = GetNetWorkMode();
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        s_time = Lib_SysGetTimer();
        while (true) {
            if (s_aucNetSocketMode == NET_MODE_TCP) {
                ret = Lib_WifiRecv(fd, buff, buff_size, 0);
            } else if (s_aucNetSocketMode == NET_MODE_SSL) {
                ret = Lib_WifiSslRecv(buff, buff_size, NET_MAX_RX_TIME);
            } else {
                return TY_ERR;
            }

            if (ret > 0) {
                return ret;
            }
            if (Call != NULL) {
                ret = Call(timeout, Lib_SysGetTimer() - s_time);
                if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    return ret;
                }
            } else {
                if (IS_TIME_OUT(s_time, timeout)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi read timeout");
                    return UI_INPUT_TIMEOUT;
                }
            }
        }
    } else {
        s_time = Lib_SysGetTimer();
        while (true) {
        //while (Net_Status(fd, 1) == TY_OK) {//this condition is for while socket is connected this function can be continued
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d, fd: %d, netStatus: %d", ret, fd, Net_Status(fd, 1));
            if (s_aucNetSocketMode == NET_MODE_TCP) {
                ret = Lib_WlsRecv(fd, buff, buff_size, 0);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);
            } else if (s_aucNetSocketMode == NET_MODE_SSL) {
                ret = Lib_WlsSslRecv(buff, buff_size, NET_MAX_RX_TIME);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);
                return TY_ERR;
            }
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
            if (ret > 0) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "OKKKKKKK ret: %d", ret);
                return ret;
            }
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
            if (Call != NULL) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
                ret = Call(timeout, Lib_SysGetTimer() - s_time);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
                if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "gprs read timeout or user cancel, ret: %d", ret);
                    return ret;
                }
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
                if (IS_TIME_OUT(s_time, timeout)) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "gprs read timeout, ret: %d", ret);
                    return UI_INPUT_TIMEOUT;
                }
            }
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);  // delete
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret: %d", ret);
    return TY_ERR;
}

// brief: �ṩ��Ĭ�ϵ� Net_Read�Ļص�
int Net_ReadCb(int timeout, int ct) {
    char buff[128];
    memset(buff, 0, sizeof(buff));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    sprintf(buff, "%s %02d...",STRING_RESOURCE_RECEIVING/*TIP_NET_READ_DATA*/, (timeout - ct) / 1000);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    Net_DefaultTips(buff);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    if (ct - timeout > 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        Net_DefaultTips(STRING_RESOURCE_TIMEOUT/*TIP_NET_READ_TIMEOUT*/);
        KbWaitingKey(NULL, 1000);
        return UI_INPUT_TIMEOUT;
    }
    if (KbReadKey() == KB_CANCEL) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        return UI_INPUT_CANCEL;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
    return TY_ERR;
}

// brief: ����
int Net_Write(int fd, uint8_t *buff, int len, int (*Call)(void)) {
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "fd = %d", fd);
    if (fd < 0) {
        return TY_ERR;
    }

    uint8_t ucNetMode = GetNetWorkMode();
    int ret = 0;
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        if (Call != NULL) {
            ret = Call();
        }
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WifiSend(fd, buff, len, 0);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Lib_WifiSslSend(buff, len, NET_MAX_TX_TIME);
        } else {
            return TY_ERR;
        }
        if (ret < 0) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi tcp send failed, ret = %d", ret);
            return -2;
        }
    } else {
        if (Call != NULL) {
            ret = Call();
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
        }
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsSend(fd, buff, len, 0);
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            ret = Lib_WlsSslSend(buff, len, NET_MAX_TX_TIME);
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
        } else {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
            return TY_ERR;
        }
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
    return ret;
}

int Net_WriteCb(void) {
    Net_DefaultTips(STRING_RESOURCE_SENDING/*TIP_NET_SEND_DATA*/);
    return 0;
}

int Net_Close(int fd) {
    int ret;
    unsigned char ucNetMode;
    unsigned long ulStartTime = 0;

    if (fd < 0) {
        return TY_ERR;
    }

    ucNetMode = GetNetWorkMode();
    if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WifiDisTcpConnect();
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            Lib_WifiSslDisconnect();
            ret = TY_OK;
        } else {
            return TY_ERR;
        }
        if (ret != TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "wifi disconnect failed, ret = %d", ret);
            return -2;
        }
    } else {
        if (s_aucNetSocketMode == NET_MODE_TCP) {
            ret = Lib_WlsCloseSocket(fd);
        } else if (s_aucNetSocketMode == NET_MODE_SSL) {
            Lib_WlsSslDisconnect();
            ret = TY_OK;
        } else {
            return TY_ERR;
        }
        return ret;
    }

    ulStartTime = Lib_SysGetTimer();
    while (1) {
        if (Net_Status(fd, 1) != TY_OK) {
            break;
        }

        if (IS_TIME_OUT(ulStartTime, 3000)) {
            return TY_ERR;
        }
        Lib_DelayMs(5);
    }

    return 0;
}

// udp todo
int Net_Sendto(int fd, ...) {
    return -1;
}

// udp todo
int Net_Recvfrom(int fd, ...) {
    return -1;
}

// brief: ����ͨѶ����
// para: @flag = 0,  connect timeout,
//			  = 1,  send timeout
//			  = 2,  recv timeout
//		@timeout:  ms
// return:  ��= 0�� ʧ��
int Net_SetTimeout(int fd, int flag, int timeout) {
    int ret;
    int optname = -1;

    if (NET_MODE_WIFI == GetNetWorkMode()) {
        int time;
        time = timeout;
        ret = Lib_WifiSetOpt(fd, 0, optname, &time, sizeof(time));
        return ret;
    } else {
        struct timeval t;
        t.tv_sec = timeout / 1000;
        t.tv_usec = (timeout % 1000) * 1000;

        switch (flag) {
            case 1:
                optname = SO_SNDTIMEO;
                break;
            case 2:
                optname = SO_RCVTIMEO;
                break;
            default:
                return -1;
        }

        ret = Lib_WlsSetOpt(fd, SOL_SOCKET, optname, &t, sizeof( struct timeval));
        return ret;
    }
}

#define IS_IP(ip) ((ip >= 0) && (ip <= 255) ? 1 : 0)
// brief: ��url / ip תΪ sockaddr
static int Net_UrlIpToAddr(char *server, uint16_t port, struct net_sockaddr *addr) {
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "server: %s, port: %hu", server, port);
    //================================================================================================================================================================================
    int32_t ip_1;
    int32_t ip_2;
    int32_t ip_3;
    int32_t ip_4;
    //================================================================================================================================================================================
    int32_t ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    if (ret == 4) {
        if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "validation ip result: %s, goto Label", string_boolalpha(IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)));
            goto Label;
        }
    }
    //================================================================================================================================================================================
    uint8_t ipBuffer[48];
    memset(ipBuffer, 0, sizeof(ipBuffer));
    ret = Lib_WlsDnsResolve(server, ipBuffer, sizeof(ipBuffer));
    if (ret < 0) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "dns resolve failed, ret = %d", ret);
        return -1;
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "dns resolve success, ipBuffer = %s", ipBuffer);
    ret = sscanf(ipBuffer, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);
    if (ret == 4) {
        if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "validation ip result: %s, goto Label", string_boolalpha(IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)));
            goto Label;
        } else {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
            return -2;
        }
    } else {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "");
        return -3;
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "out of lable, ip is %d.%d.%d.%d, port = %d", ip_1, ip_2, ip_3, ip_4, port);
Label:
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "in to lable, ip is %d.%d.%d.%d, port = %d", ip_1, ip_2, ip_3, ip_4, port);
    addr->sin_port = port;
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = MAKEDWORD(ip_1, ip_2, ip_3, ip_4);

    return 0;
}

static short Net_UrlToIpStr(char *server, char *Ip, char IpLen) {
    int ip_1, ip_2, ip_3, ip_4;
    int ret = -1;

    if ((Ip == NULL) || (IpLen <= 0)) {
        return TY_ERR;
    }

    // �����ip��ʽ�� ��112.1.1.102��
    ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    if (ret == 4) {
        if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
            // ��ip
            // goto Label;
            memset(Ip, 0, IpLen);
            memcpy(Ip, server, strlen(server));
            return TY_OK;
        }
    }

    memset(Ip, 0, IpLen);
    ret = Lib_WlsDnsResolve(server, Ip, IpLen);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Net_UrlIpToAddrEx dns resolve failed, ret = %d", ret);

        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Net_UrlIpToAddrEx ip_buff = %s", Ip);
    return TY_OK;
}

//===================================================================================================================================
//========================================================= SSL =====================================================================
//===================================================================================================================================
int NetSsl_Connect(char *server, uint16_t port, unsigned int timeout) {
    int ret;

    if (GetNetWorkMode() == NET_MODE_WIFI) {
        ret = Lib_WifiSslConnect(server, port, timeout);
    } else {
        ret = Lib_WlsSslConnect(server, port, timeout);
    }
    return ret;
}

void NetSsl_Disconnect(void) {
    if (GetNetWorkMode() == NET_MODE_WIFI) {
        Lib_WifiSslDisconnect();
    } else {
        Lib_WlsSslDisconnect();
    }
}

int NetSsl_Write(uint8_t *data, int data_len, unsigned int timeout) {
    int ret;

    if (GetNetWorkMode() == NET_MODE_WIFI) {
        ret = Lib_WifiSslSend(data, data_len, timeout);
    } else {
        ret = Lib_WlsSslSend(data, data_len, timeout);
    }
    return ret;
}

int NetSsl_Read(uint8_t *buff, int buff_size, unsigned int timeout) {
    int ret;

    if (GetNetWorkMode() == NET_MODE_WIFI) {
        ret = Lib_WifiSslRecv(buff, buff_size, timeout);
    } else {
        ret = Lib_WlsSslRecv(buff, buff_size, timeout);
    }
    return ret;
}

// brief: net reset
int Net_Reset(int timeout) {
    if (GetNetWorkMode() == NET_MODE_WIFI) {
        Lib_WifiNetworkDown();
        Lib_WifiNetworkUp();
        return TY_OK;
    } else {
        Lib_WlsSetCFUN(0);
        Lib_WlsSetCFUN(1);

        Lib_WlsInit();

        return TY_OK;
    }
}

//-----------------------------------------------------------------------------
// function name��Net_SetSni
// parameters��ucDoMain:Domain to be set
// note��Depending on the server determines if the SNI needs to be set, and then determines if the function needs to be called before the connection is created.
//       If the server requires sni to be set, this function needs to be called before each connection to set it up.Domain name setup is required.
//-----------------------------------------------------------------------------
int Net_SetSni(unsigned char *ucDoMain, int timeout) {
    int ret = TY_ERR;

    if (GetNetWorkMode() == NET_MODE_GPRS) {
        ret = Lib_WlsSetSni(ucDoMain, timeout);
    } else {
        ret = Lib_WifiSetSni(ucDoMain, timeout);
    }

    if (ret == TY_OK) {
        return TY_OK;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ret = %d", ret);

    return TY_ERR;
}

//===================================================================================================================================
//========================================================= TEST =====================================================================
//===================================================================================================================================

#if 1

int Net_TCP_Test(void *arg) {
    int fd;
    int ret;

    short key;

    uint8_t buff[256];

    fd = -1;

    extern unsigned char g_ucNetMode;

    g_ucNetMode = 1;  // 0 GPRS,  1 WIFI
    Net_SetSocketMode(NET_MODE_TCP);

    while (1) {
        key = UIWaitKey(100000, 0);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "key = %c, start tick = %d", key, Lib_SysGetTimer());
        switch (key) {
            case '0':
                fd = Net_Open(15000, Net_OpenCb);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net open, fd = %d", fd);
                break;

            case '1':
                ret = Net_Connect(fd, "www.baidu.com", 80, 20000, Net_ConnectCb);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net connect, ret = %d", ret);
                break;

            case '2':
                ret = Net_Connect(fd, "120.55.38.45", 29998, 20000, Net_ConnectCb);  // �������
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net connect, ret = %d", ret);
                break;

            case '3': {
                // ������Ϣ���
                char *data = "0034600006000060310031010008200000000000C0001030303030343837343331313830303130303030343837340011000000013010";
                int len = strlen(data);
                memset(buff, 0, sizeof(buff));
                AscToBcd(data, buff, len);
                len = len / 2;
                ret = Net_Write(fd, buff, len, Net_WriteCb);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net write ret = %d", ret);
                break;
            }

            case '4': {
                memset(buff, 0, sizeof(buff));
                ret = Net_Read(fd, buff, sizeof(buff), 10000, Net_ReadCb);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net read ret = %d", ret);
                break;
            }

            case '5': {
                ret = Net_Close(fd);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net close ret = %d", ret);
                break;
            }

            case '6': {
                // ssl connect
                char *server = "www.baidu.com";
                uint16_t port = 443;

                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl connect %s:%d", server, port);
                ret = NetSsl_Connect(server, port, 3000);
                if (ret < 0) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl connect failed, ret = %d", ret);
                    break;
                }
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl connect successed");
                break;
            }

            case '7': {
                // ssl write
                char *testssl = "POST /api/articles/ HTTP/1.1\r\nContent-Type: text/html\r\nReferer: gsctest.top\r\nHost: gsctest.top:80\r\nUser-Agent: http client\r\nConnection: keep-alive\r\nContent-Length: 196\r\n\r\n{\"title\": \"First article\",\"author\": \"Roctey\",\"describe\": \"The people in the module testing department are very handsome\",\"content\": \"The people in the module testing department are very handsome\"}";
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl write");

                ret = NetSsl_Write((uint8_t *)testssl, strlen(testssl), 15000);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl write ret = %d", ret);
                break;
            }

            case '8': {
                // ssl read
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "SSL read");
                memset(buff, 0, sizeof(buff));
                ret = NetSsl_Read(buff, sizeof(buff), 15000);
                if (ret < 0) {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl read failed, ret = %d, ret", ret);
                    break;
                }
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl recv: %s", buff);
                break;
            }
            case '9': {
                // ssl disconnect
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "ssl disconnect");
                NetSsl_Disconnect();
                break;
            }

            case UI_INPUT_FUN:
                g_ucNetMode = 1 - g_ucNetMode;
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net mode: %s", ((g_ucNetMode == 0) ? "gprs" : "wifi"));
                break;

            case UI_INPUT_CANCEL:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "break out!!!");
                return 0;
        }

        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "key = %c, end tick = %d", key, Lib_SysGetTimer());
    }
}

int NET_SSL_Test(void) {
    int fd;
    int ret;
    int cert;
    unsigned short certSize;
    unsigned char tempbuf[2048] = {0};
    int buflen = 0;
    unsigned char tempkey[2048] = {0};
    int keylen = 0;
    uint8_t buff[256];

    Net_SetSocketMode(NET_MODE_SSL);  // ������������ģʽΪSSLģʽ
    Lib_SetSslSwitch(1);              // ����SSLģʽ���Ƿ�ʹ��֤����֤

    ret = Lib_SslDelCerPrivkey(CERT_TYPE_CA);  // ��ɾ������֤�飬�������
    if (ret != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Lib_SslDelCerPrivkey, ret: %d", ret);
        return TY_ERR;
    }
    ret = Lib_SslDelCerPrivkey(CERT_TYPE_CLIENT);
    if (ret != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Lib_SslDelCerPrivkey, ret: %d", ret);
        return TY_ERR;
    }

    cert = Lib_FileOpen("ca.crt", LFS_O_RDONLY);
    if (cert < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "open file, cert = %d", cert);
        return TY_ERR;
    }
    certSize = Lib_FileSize("ca.crt");
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file size, certSize = %d", certSize);
    ret = Lib_FileSeek(cert, 0, SEEK_SET);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file seek, ret = %d", ret);
        return TY_ERR;
    }
    ret = Lib_FileRead(cert, tempbuf, certSize);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "read file, ret = %d", ret);
        return TY_ERR;
    }
    buflen = ret;
    ret = Lib_FileClose(cert);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "close file  fail, ret = %d", ret);
        return TY_ERR;
    }
    // �Ѿ���ȡ��֤���ˣ�����tembuf��

    // ����CA֤�鵽�豸��
    ret = Lib_SslSaveCerPrivkey(tempbuf, buflen, NULL, 0, CERT_TYPE_CA);
    if (ret != 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Lib_SslSaveCerPrivkey error,ret = %d", ret);
    }

    memset(tempbuf, 0, sizeof(tempbuf));
    buflen = 0;

    // ���ؿͻ��˹�Կ
    cert = Lib_FileOpen("client.key", LFS_O_RDONLY);
    if (cert < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "open file, cert = %d", cert);
        return TY_ERR;
    }

    certSize = Lib_FileSize("client.key");
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file size, certSize = %d", certSize);
    ret = Lib_FileSeek(cert, 0, SEEK_SET);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file ret, ret = %d", ret);
        return TY_ERR;
    }

    ret = Lib_FileRead(cert, tempkey, certSize);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "read file, ret = %d", ret);
        return TY_ERR;
    }

    keylen = ret;
    ret = Lib_FileClose(cert);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "close file fail, ret = %d", ret);
        return TY_ERR;
    }

    // ���ؿͻ���֤��
    cert = Lib_FileOpen("client.crt", LFS_O_RDONLY);
    if (cert < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "open file, cert = %d", cert);
        return TY_ERR;
    }
    certSize = Lib_FileSize("client.crt");
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file size, certSize = %d", certSize);
    ret = Lib_FileSeek(cert, 0, SEEK_SET);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "file ret, ret = %d", ret);
        return TY_ERR;
    }
    ret = Lib_FileRead(cert, tempbuf, certSize);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "read file, ret = %d", ret);
        return TY_ERR;
    }
    buflen = ret;
    ret = Lib_FileClose(cert);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "close file fail, ret = %d", ret);
        return TY_ERR;
    }

    // ����ͻ���֤��͹�Կ���豸��
    ret = Lib_SslSaveCerPrivkey(tempbuf, buflen, tempkey, keylen, CERT_TYPE_CLIENT);
    if (ret != 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "Lib_SslSaveCerPrivkey error,ret = %d", ret);
    }

    // ����
    fd = Net_Open(15000, Net_OpenCb);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net open, fd = %d", fd);
    if (fd < 0) {
        return TY_ERR;
    }

    ret = Net_Connect(fd, "124.221.201.140", 23761, 20000, Net_ConnectCb);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net connect, ret = %d", ret);
    if (ret < 0) {
        return TY_ERR;
    }

    char *data = "0034600006000060310031010008200000000000C0001030303030343837343331313830303130303030343837340011000000013010";
    int len = strlen(data);
    memset(buff, 0, sizeof(buff));
    AscToBcd(data, buff, len);
    len = len / 2;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "len = %d", len);
    // TRACEBUF(buff, len);
    ret = Net_Write(fd, buff, len, Net_WriteCb);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net write ret = %d", ret);
    if (ret < 0) {
        return TY_ERR;
    }

    memset(buff, 0, sizeof(buff));
    ret = Net_Read(fd, buff, sizeof(buff), 10000, Net_ReadCb);
    if (ret < 0) {
        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "read");
    // TRACEBUF(buff, ret);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net read ret = %d", ret);

    ret = Net_Close(fd);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "net close ret = %d", ret);
    if (ret < 0) {
        return TY_ERR;
    }
    return TY_OK;
}
#endif
