#include "Network.h"

// int32_t network_initialize() {
//     // Gprs===============================================================================
//     gprs_moduleInitialize();
//     // 4G APN adaptive registration network
//     // 0: Non mandatory automatic adaptation
//     Lib_NetAutoInit(0);
//     // Gprs===============================================================================
//     // Wifi===============================================================================
//     Lib_WifiNetworkUp();
//     Lib_WifiSetAutoConnectFlag(TRUE);
//     // Wifi===============================================================================
// }
// int32_t network_reset(int32_t timeout) {
//     switch (terminalConfig_netSetting_getConnectionType()) {
//         case TERMINAL_CONFIG_CONNECTION_TYPE_WIFI:
//             Lib_WifiNetworkDown();
//             Lib_WifiNetworkUp();
//             break;
//         case TERMINAL_CONFIG_CONNECTION_TYPE_GPRS:
//         default:
//             gprs_setAirplaneMode(true);
//             gprs_setAirplaneMode(false);
//             gprs_moduleInitialize();
//             break;
//     }
//     return TY_OK;
// }
// int32_t network_status(int32_t socket) {
//     int ret;
//
//     switch (terminalConfig_netSetting_getConnectionType()) {
//         case TERMINAL_CONFIG_CONNECTION_TYPE_WIFI:
//             ret = Lib_WifiGetStatus(true);
//             if (ret != 0) {
//                 return TY_ERR;
//             }
//             break;
//         case TERMINAL_CONFIG_CONNECTION_TYPE_GPRS:
//             if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//                 ret = gprs_getConnectionStatus(socket);
//             } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//                 ret = gprs_getSslConnectionStatus();
//             } else {
//                 return TY_ERR;
//             }
//             if (ret != CFW_SOCKET_CONNECTED) {
//                 return TY_ERR;
//             }
//             break;
//         default:
//             break;
//     }
//     return TY_OK;
// }
// static int32_t network_closeSocket(int32_t* socket) {
//     //=====================================================================================================
//     if (*socket < 0) {
//         return TY_ERR;
//     }
//     //=====================================================================================================
//
//     int32_t ret;
//     switch (terminalConfig_netSetting_getConnectionType()) {
//         case TERMINAL_CONFIG_CONNECTION_TYPE_WIFI:
//             if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//                 ret = Lib_WifiDisTcpConnect();
//             } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//                 Lib_WifiSslDisconnect();
//                 ret = TY_OK;
//             } else {
//                 return TY_ERR;
//             }
//             if (ret != TY_OK) {
//                 debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi disconnect failed, ret: %d", ret);
//                 return -2;
//             }
//             break;
//         case TERMINAL_CONFIG_CONNECTION_TYPE_GPRS:
//
//             if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//                 ret = gprs_closeSocket(*socket);
//             } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//                 gprs_sslDisconnect();
//                 ret = TY_OK;
//             } else {
//                 return TY_ERR;
//             }
//             return ret;
//
//             break;
//         default:
//             return TY_ERR;
//     }
//     //=========================
//     Timer timer;
//     timer_start(timer_timer(&timer, 0, 3000));
//     while (true) {
//         if (network_status(*socket) != TY_OK) {
//             break;
//         }
//         if (timer_isTimeout(&timer)) {
//             return TY_ERR;
//         }
//         timer_createDelay(5);
//     }
//     return 0;
// }
// int32_t network_close(int32_t* socket) {
//     if (*socket > 0) {
//         network_closeSocket(socket);
//         *socket = -1;
//     }
//     return TY_OK;
// }
// short network_closeAndReset(int32_t* socket, int32_t timeout) {
//     network_close(socket);
//     network_reset(timeout);
//     return TY_OK;
// }
//
// static int network_urlIpToAddress(char* server, uint16_t port, struct net_sockaddr* addr) {
//     int32_t ip_1;
//     int32_t ip_2;
//     int32_t ip_3;
//     int32_t ip_4;
//
//     // �����ip��ʽ�� ��112.1.1.102��
//     int32_t ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
//     if (ret == 4) {
//         if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
//             // ��ip
//             goto Label;
//         }
//     }
//
//     // ���������
//     uint8_t ip_buff[48];
//     memset(ip_buff, 0, sizeof(ip_buff));
//     ret = Lib_WlsDnsResolve(server, ip_buff, sizeof(ip_buff));
//     if (ret < 0) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "dns resolve failed, ret = %d", ret);
//         return -1;
//     }
//
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "ip_buff = %s", ip_buff);
//
//     ret = sscanf(ip_buff, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
//     if (ret == 4) {
//         if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
//             // ��ip
//             goto Label;
//         } else {
//             return -2;
//         }
//     } else {
//         return -3;
//     }
//
// Label:
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "ip is %d.%d.%d.%d, port = %d", ip_1, ip_2, ip_3, ip_4, port);
//     addr->sin_port = port;
//     addr->sin_family = AF_INET;
//     addr->sin_addr.s_addr = MAKEDWORD(ip_1, ip_2, ip_3, ip_4);
//
//     return 0;
// }
// static short network_urlToIpString(char* server, char* Ip, char IpLen) {
//     if ((Ip == NULL) || (IpLen <= 0)) {
//         return TY_ERR;
//     }
//     int ip_1;
//     int ip_2;
//     int ip_3;
//     int ip_4;
//     int ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
//     if (ret == 4) {
//         if (IS_IP(ip_1) && IS_IP(ip_2) && IS_IP(ip_3) && IS_IP(ip_4)) {
//             // ��ip
//             // goto Label;
//             memset(Ip, 0, IpLen);
//             memcpy(Ip, server, strlen(server));
//             return TY_OK;
//         }
//     }
//
//     memset(Ip, 0, IpLen);
//     ret = Lib_WlsDnsResolve(server, Ip, IpLen);
//     if (ret < 0) {
//         // TRACE_LOG("Net_UrlIpToAddrEx dns resolve failed, ret = %d", ret);
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "Net_UrlIpToAddrEx dns resolve failed, ret = %d", ret);
//         return TY_ERR;
//     }
//     // TRACE_LOG("Net_UrlIpToAddrEx ip_buff = %s", Ip);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "Net_UrlIpToAddrEx ip_buff = %s", Ip);
//     return TY_OK;
// }
// // int network_open(int timeout, int (*Function)(int timeout, int ct)) {
// //     int iTimeout = timeout;
// //     if (Net_GetWifi2GprsFlag() == TY_OK) {
// //         iTimeout = NET_WIFI2GPRS_TIME;
// //     }
// //
// //     uint8_t ucNetMode = GetNetWorkMode();
// //     int ret;
// //     uint32_t s_time;
// //
// //     if ((ucNetMode == NET_MODE_WIFI) || (ucNetMode == NET_MODE_WIFI_PRIOR)) {
// //         s_time = Lib_SysGetTimer();
// //         while (Lib_WifiGetApStatus() != STA_AP_CONNECTED) {
// //             if (Function != NULL) {
// //                 ret = Function(iTimeout, Lib_SysGetTimer() - s_time);
// //                 if ((ret == WLS_NOSIM) || (ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
// //                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi Function back link ap return %d", ret);
// //                     return ret;
// //                 } else if (ret == UI_SWITCH_GPRS) {
// //                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi switch gprs %d", ret);
// //                     SetNetWorkMode(NET_MODE_GPRS);
// //                     return ret;
// //                 }
// //             } else {
// //                 if (IS_TIME_OUT(s_time, iTimeout)) {
// //                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi ap link timeout");
// //                     if (Net_GetWifi2GprsFlag() == TY_OK) {
// //                         SetNetWorkMode(NET_MODE_GPRS);
// //                         return UI_SWITCH_GPRS;
// //                     }
// //                     return UI_INPUT_TIMEOUT;
// //                 }
// //             }
// //         }
// //         return 1;
// //     } else {
// //         s_time = Lib_SysGetTimer();
// //         while (Lib_WlsGetInitStatus() < 0) {
// //             if (Function != NULL) {
// //                 ret = Call(timeout, Lib_SysGetTimer() - s_time);
// //                 if ((ret == WLS_NOSIM) || (ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
// //                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "gprs init Function return %d %d", ret, Lib_WlsGetInitStatus());
// //                     return ret;
// //                 }
// //             } else {
// //                 if (IS_TIME_OUT(s_time, timeout)) {
// //                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "gprs init timeout");
// //                     return UI_INPUT_TIMEOUT;
// //                 }
// //             }
// //         }
// //
// //         // gprsģʽ
// //         if (s_aucNetSocketMode == NET_MODE_TCP) {
// //             // GPRS����TCP
// //             ret = Lib_WlsSocket(AF_INET, SOCK_STREAM, 0);
// //         } else if (s_aucNetSocketMode == NET_MODE_SSL) {
// //             // GPRS����SSL����ʱ����ʱ����Ҫ���������� 1
// //             return 1;
// //         } else {
// //             return TY_ERR;
// //         }
// //
// //         if (ret < 0) {
// //             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "create socket failed, ret = %d", ret);
// //             return -16;
// //         }
// //         return ret;
// //     }
// // }
// int network_connect(int32_t* socket, char* server, uint16_t port, int timeout, int (*Function)(int timeout, int ct)) {
//     if (*socket < 0) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "socket error, socket= %d", *socket);
//         // TRACE_LOG("socket error, socket= %d", socket);
//         return TY_ERR;
//     }
//
//     int iTimeout = timeout;
//     if (Net_GetWifi2GprsFlag() == TY_OK) {
//         iTimeout = NET_WIFI2GPRS_TIME;
//     }
//
//     int ret;
//     uint32_t s_time;
//     // uint8_t ucNetMode;
//     char ip_buff[48];
//     // ucNetMode = GetNetWorkMode();
//
//     if ((terminalConfig_netSetting_getConnectionType() == TERMINAL_CONFIG_CONNECTION_TYPE_WIFI) /*|| (terminalConfig_netSetting_getConnectionType() == NET_MODE_WIFI_PRIOR)*/) {
//         if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//             // TCP
//             ret = Lib_WifiConnect(*socket, server, port);
//         } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//             // SSL
//             ret = Lib_WifiSslConnect(server, port, NET_MAX_SSLLINK_TIME);
//         } else {
//             return TY_ERR;
//         }
//         if (ret != TY_OK) {
//             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi connect failed, ret = %d", ret);
//             return -11;
//         }
//
//         s_time = Lib_SysGetTimer();
//         while (Lib_WifiGetStatus(0) != 0) {
//             if (Function != NULL) {
//                 ret = Function(iTimeout, Lib_SysGetTimer() - s_time);
//                 if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
//                     return ret;
//                 } else if (ret == UI_SWITCH_GPRS) {
//                     Net_Close(*socket);
//                     network_close(*socket);
//                     SetNetWorkMode(NET_MODE_GPRS);
//                     return ret;
//                 }
//             } else {
//                 if (IS_TIME_OUT(s_time, iTimeout)) {
//                     if (Net_GetWifi2GprsFlag() == TY_OK) {
//                         SetNetWorkMode(NET_MODE_GPRS);
//                         return UI_SWITCH_GPRS;
//                     }
//                     // TRACE_LOG("wifi connect timeout");
//                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "wifi connect timeout");
//                     return UI_INPUT_TIMEOUT;
//                 }
//             }
//         }
//         return 0;
//     } else {
//         struct net_sockaddr addr;
//         ret = network_urlIpToAddress(server, port, &addr);
//         if (ret < 0) {
//             // TRACE_LOG("url/ip to addr failed, ret = %d", ret);
//             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "url/ip to addr failed, ret = %d", ret);
//             return -20;
//         }
//         if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//             // if (s_aucNetSocketMode == NET_MODE_TCP) {
//             //  TCP
//             ret = Lib_WlsConnect(*socket, &addr, sizeof(struct net_sockaddr));
//             //} else if (s_aucNetSocketMode == NET_MODE_SSL) {
//             //} else if (terminalConfig_netSetting_getNetworkMode() == NET_MODE_SSL) {
//         } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//             ret = network_urlToIpString(server, ip_buff, sizeof(ip_buff));
//             if (ret < 0) {
//                 FUN_IN_ERR;
//                 return TY_ERR;
//             }
//
//             ret = Lib_WlsSslConnect(ip_buff, port, NET_MAX_SSLLINK_TIME);
//         } else {
//             return TY_ERR;
//         }
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "gprs connect ret = %d", ret);
//         s_time = Lib_SysGetTimer();
//         // if (s_aucNetSocketMode == NET_MODE_TCP) {
//         if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//             ret = Lib_WlsGetStatus(*socket);
//             //} else if (s_aucNetSocketMode == NET_MODE_SSL) {
//         } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//             ret = Lib_WlsSslGetStatus();
//         } else {
//             return TY_ERR;
//         }
//         while (ret != CFW_SOCKET_CONNECTED) {
//             if (ret == CFW_SOCKET_ERROR) {
//                 return TY_ERR;
//             }
//             if (Function != NULL) {
//                 ret = Function(timeout, Lib_SysGetTimer() - s_time);
//                 if ((ret == UI_INPUT_TIMEOUT) || (ret == UI_INPUT_CANCEL)) {
//                     // TRACE_LOG("gprs connect Function timeout %d", Lib_WlsGetStatus(*socket));
//                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "gprs connect Function timeout %d", Lib_WlsGetStatus(*socket));
//                     return ret;
//                 }
//             } else {
//                 if (IS_TIME_OUT(s_time, timeout)) {
//                     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NETWORK_VALUE, "gprs connect timeout %d", Lib_WlsGetStatus(*socket));
//                     return UI_INPUT_TIMEOUT;
//                 }
//             }
//
//             if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_TCP) {
//                 // if (s_aucNetSocketMode == NET_MODE_TCP) {
//                 ret = Lib_WlsGetStatus(*socket);
//                 //} else if (s_aucNetSocketMode == NET_MODE_SSL) {
//             } else if (terminalConfig_netSetting_getNetworkMode() == TERMINAL_CONFIG_NETWORK_MODE_SSL) {
//                 ret = Lib_WlsSslGetStatus();
//             } else {
//                 return TY_ERR;
//             }
//         }
//         return 0;
//     }
//     return TY_ERR;
// }
// int32_t network_tcpLink(int32_t* socket, uint8_t* ip, uint16_t port, int timeout) {
//     // char acDomainName[256];
//     unsigned char ucReLinkCount = 0;
//     unsigned short usIpPort;
//     int ret;
//
// NET_TRY:
//     if (network_status(*socket) == TY_OK) {
//         return TY_OK;
//     }
//
//     ucReLinkCount = 0;
//     while (true) {
//         ucReLinkCount++;
//         if (ucReLinkCount > 3) {
//             // UIWireNetReset(NET_MAX_INIT_TIME);
//             network_closeAndReset(socket, NET_MAX_INIT_TIME);
//             break;
//         }
//         // up to here
//
//         ret = Net_Open(NET_MAX_INIT_TIME, Net_OpenCb);
//
//         if ((ret == UI_INPUT_CANCEL) || (ret == WLS_NOSIM)) {
//             return ret;
//         } else if (ret == UI_INPUT_TIMEOUT) {  // ��ʼ����ʱ, ���������˳�
//             UIWireNetReset(NET_MAX_INIT_TIME);
//             break;
//         } else if (ret == UI_SWITCH_GPRS) {
//             goto NET_TRY;
//         } else if (ret < 0) {
//             *socket = -1;
//             UIWireNetReset(NET_MAX_INIT_TIME);
//             continue;
//         }
//         *socket = ret;
//         //=========================================================================================
//         // memset(acDomainName, 0, sizeof(acDomainName));
//         // GetServerIpPort(acDomainName, &usIpPort);
//         // ret = Net_Connect(fd, ip, port, timeout, Net_ConnectCb);
//         ret = network_connect(*socket, ip, port, timeout, Net_ConnectCb);
//         //=========================================================================================
//         if (ret == UI_INPUT_CANCEL) {
//             network_closeSocket(socket);
//             *socket = -1;
//             return UI_INPUT_CANCEL;
//         } else if (ret == UI_SWITCH_GPRS) {
//             goto NET_TRY;
//         } else if (ret < 0) {
//             network_closeSocket(socket);
//             *socket = -1;
//             continue;
//         } else {
//             return TY_OK;
//         }
//     }
//
//     network_closeSocket(socket);
//     *socket = -1;
//     return TY_ERR;
// }

//======================================================================================================================================================================================

//=======================================================================================================================================================================================
static int _network_socket;
void network_socket_set(int inputNetworkSocket) {
    _network_socket = inputNetworkSocket;
}
int network_socket_get() {
    return _network_socket;
}

//=======================================================================================================================================================================================

void network_initialize() {
    Net_Init();
}
void network_defaultTips(int8_t *tips) {
    Net_DefaultTips(tips);
}
int16_t network_setSocketMode(uint8_t mode) {
    return Net_SetSocketMode(mode);
}
int16_t network_getSocketMode() {
    return Net_GetSocketMode();
}
int32_t network_open(int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct)) {
    return Net_Open(timeout, Call);
}
int32_t network_openCallBack(int32_t timeout, int32_t ct) {
    return Net_OpenCb(timeout, ct);
}
int32_t network_connect(int32_t fd, int8_t *server, uint16_t port, int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct)) {
    return Net_Connect(fd, server, port, timeout, Call);
}
int32_t network_connectCallBack(int32_t timeout, int32_t ct) {
    return Net_ConnectCb(timeout, ct);
}
int32_t network_status(int32_t fd, uint8_t flag) {
    return Net_Status(fd, flag);
}
int32_t network_read(int32_t fd, uint8_t *outputBuffer, int32_t outputBufferSize, int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct)) {
    //return Net_Read(fd, outputBuffer, outputBufferSize, timeout, Call);
    int32_t result = Net_Read(fd, outputBuffer, outputBufferSize, timeout, Call);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "result: %d", result);
    return result;
}
int32_t network_readCallBack(int32_t timeout, int32_t ct) {
    return Net_ReadCb(timeout, ct);
}
int32_t network_write(int32_t fd, uint8_t *inputBuffer, int32_t inputBufferSize, int32_t (*Call)(void)) {
    return Net_Write(fd, inputBuffer, inputBufferSize, Call);
}
int32_t network_writeCallBack() {
    return Net_WriteCb();
}
int32_t network_getValueOfSocketStatus(int32_t fd, uint8_t flag) {
    return net_getSocketValue(fd, flag);
}
uint8_t *network_valueOfSocketStatus_toString(uint8_t *outputString, size_t outputStringTotalLength) {
    if (!outputString || outputStringTotalLength <= (32 + 1)) return NULL;
    uint8_t *p = NULL;
    int32_t valueOfSocketStatus = network_getValueOfSocketStatus(network_socket_get(), true);
    debug_sendToPort(DEBUG_LEVEL_ON_NETWORK_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "valueOfSocketStatus: %d", valueOfSocketStatus);
    switch (valueOfSocketStatus) {
        case GPRS_SOCKET_STATUS_NONE:
            p = "gprs socket status none";
            break;
        case GPRS_SOCKET_STATUS_CONNECTING:
            p = "gprs socket status connecting";
            break;
        case GPRS_SOCKET_STATUS_CONNECTED:
            p = "gprs socket status connected";
            break;
        case GPRS_SOCKET_STATUS_BEARER_LOSING:
            p = "gprs socket status bearer losing";
            break;
        case GPRS_SOCKET_STATUS_CLOSING:
            p = "gprs socket status closing";
            ;
            break;
        case GPRS_SOCKET_STATUS_CLOSED:
            p = "gprs socket status closed";
            break;
        case GPRS_SOCKET_STATUS_ERROR:
            p = "gprs socket status error";
            break;
        default:
            p = "gprs socket status unknown";
            break;
    }
    if (p && string_length(p) && outputString) {
        strcpy(outputString, p);
    }
    return outputString;
}

int32_t network_close(int fd) {
    // return Net_Close(fd);
    if (fd > 0) {
        Net_Close(fd);
        fd = -1;
    }
    return TY_OK;
}
int32_t network_setTimeout(int32_t fd, int32_t flag, int32_t timeout) {
    return Net_SetTimeout(fd, flag, timeout);
}
int32_t network_closeAndReset(int32_t fd, int32_t timeout) {
    int32_t result = network_close(fd);
    if (result == TY_OK) {
        result = network_reset(timeout);
    }
    return result;
}
//===================================================================================================================================
//========================================================= SSL =====================================================================
//===================================================================================================================================
int32_t network_sslConnect(int8_t *server, uint16_t port, uint32_t timeout) {
    return NetSsl_Connect(server, port, timeout);
}
int32_t network_sslDisconnect() {
    NetSsl_Disconnect();
}
int32_t network_sslWrite(uint8_t *inputBuffer, int32_t inputBufferSize, uint32_t timeout) {
    return NetSsl_Write(inputBuffer, inputBufferSize, timeout);
}
int32_t network_sslRead(uint8_t *outputBuffer, int32_t outputBufferSize, uint32_t timeout) {
    return NetSsl_Read(outputBuffer, outputBufferSize, timeout);
}
int32_t network_reset(uint32_t timeout) {
    return Net_Reset(timeout);
}
//-----------------------------------------------------------------------------
// function name��Net_SetSni
// parameters��ucDoMain:Domain to be set
// note��Depending on the server determines if the SNI needs to be set, and then determines if the function needs to be called before the connection is created.
//       If the server requires sni to be set, this function needs to be called before each connection to set it up.Domain name setup is required.
//-----------------------------------------------------------------------------
int32_t network_setSNI(uint8_t *domain, int32_t timeout) {
    return Net_SetSni(domain, timeout);
}
//===================================================================================================================================
//========================================================= TEST =====================================================================
//===================================================================================================================================
int32_t network_testTcp(void *arg) {
    return Net_TCP_Test(arg);
}
int32_t network_testSsl() {
    return NET_SSL_Test();
}