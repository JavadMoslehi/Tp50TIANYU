#include "Gprs.h"
//=============================================================================================================================================================
Gprs* const gprs_reset(Gprs* const thisGprs) {
    memset(thisGprs, 0, sizeof(Gprs));
    return thisGprs;
}
void gprs_setUserName(Gprs* const thisGprs, const uint8_t* const userName) {
    if (!thisGprs || string_isEmpty(userName)) {
        return;
    }
    memset(thisGprs->userName, 0, sizeof(thisGprs->userName));
    strncpy(thisGprs->userName, userName, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->userName, userName));
}
const uint8_t* const gprs_getUserName(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->userName;
}
void gprs_setPassWord(Gprs* const thisGprs, const uint8_t* const passWord) {
    if (!thisGprs || string_isEmpty(passWord)) {
        return;
    }
    memset(thisGprs->passWord, 0, sizeof(thisGprs->passWord));
    strncpy(thisGprs->passWord, passWord, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->passWord, passWord));
}
const uint8_t* const gprs_getPassWord(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->passWord;
}
void gprs_setApn(Gprs* const thisGprs, const uint8_t* const apn) {
    if (!thisGprs || string_isEmpty(apn)) {
        return;
    }
    memset(thisGprs->apn, 0, sizeof(thisGprs->apn));
    strncpy(thisGprs->apn, apn, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->apn, apn));
}
const uint8_t* const gprs_getApn(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->apn;
}
void gprs_setIp(Gprs* const thisGprs, const uint8_t* const ip) {
    if (!thisGprs || string_isEmpty(ip)) {
        return;
    }
    memset(thisGprs->ip, 0, sizeof(thisGprs->ip));
    strncpy(thisGprs->ip, ip, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->ip, ip));
}
const uint8_t* const gprs_getIp(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->ip;
}
void gprs_setLocalIp(Gprs* const thisGprs, const uint8_t* const localIp) {
    if (!thisGprs || string_isEmpty(localIp)) {
        return;
    }
    memset(thisGprs->localIp, 0, sizeof(thisGprs->localIp));
    strncpy(thisGprs->localIp, localIp, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->localIp, localIp));
}
const uint8_t* const gprs_getLocalIp(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->localIp;
}

void gprs_setPort(Gprs* const thisGprs, const uint16_t port) {
    if (!thisGprs || port <= 0) {
        return;
    }
    thisGprs->port = port;
}
const uint8_t* const gprs_getPort(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return thisGprs->port;
}
void gprs_setLocalPort(Gprs* const thisGprs, const uint16_t localPort) {
    if (!thisGprs || localPort <= 0) {
        return;
    }
    thisGprs->localPort = localPort;
}
const uint8_t* const gprs_getLocalPort(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return thisGprs->localPort;
}
void gprs_setDns(Gprs* const thisGprs, const uint8_t* const dns) {
    if (!thisGprs || string_isEmpty(dns)) {
        return;
    }
    memset(thisGprs->dns, 0, sizeof(thisGprs->dns));
    strncpy(thisGprs->dns, dns, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisGprs->dns, dns));
}
const uint8_t* const gprs_getDns(const Gprs* const thisGprs) {
    if (!thisGprs) {
        return NULL;
    }
    return (const uint8_t* const)thisGprs->dns;
}
//=============================================================================================================================================================
Gprs* gprs_gprs(Gprs* thisGprs, const uint8_t* const userName, const uint8_t* const passWord, const uint8_t* const apn, const uint8_t* const ip, const uint16_t port, const uint8_t* const localIp, const uint16_t localPort, const uint8_t* const dns) {
    if (!thisGprs) return;
    gprs_setUserName(thisGprs, userName);
    gprs_setPassWord(thisGprs, passWord);
    gprs_setApn(thisGprs, apn);
    gprs_setIp(thisGprs, ip);
    gprs_setPort(thisGprs, port);
    gprs_setLocalIp(thisGprs, localIp);
    gprs_setLocalPort(thisGprs, localPort);
    gprs_setDns(thisGprs, dns);
    return thisGprs;
}
//=============================================================================================================================================================
uint8_t* gprs_toString(const Gprs* const thisGprs, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!thisGprs) return NULL;
    if (!outputString) return NULL;
    if ((int64_t)outputStringTotalCapacity <= 0) return outputString;
    sprintf(outputString,
            "Gprs[[username: %s], [password: %s], [apn: %s], [ip: %s], [port: %hu], [localIp: %s], [localPort: %hu], [dns: %s]]",
            gprs_getUserName(thisGprs),
            gprs_getPassWord(thisGprs),
            gprs_getApn(thisGprs),
            gprs_getIp(thisGprs),
            gprs_getPort(thisGprs),
            gprs_getLocalIp(thisGprs),
            gprs_getLocalPort(thisGprs),
            gprs_getDns(thisGprs));
    return outputString;
}
//=============================================================================================================================================================

//=============================================================================================================================================================
bool gprs_moduleInitialize() {
    return (Lib_WlsInit() == TY_OK);
}
bool gprs_getModuleInitializeStatus() {
    int32_t result = Lib_WlsGetInitStatus();
    return (result == 0) || (result == 1);
}
int32_t gprs_getModuleSignalLevel() {
    int32_t signalLevel;
    return (Lib_WlsCheckSignal(&signalLevel) == TY_OK) ? signalLevel : TY_ERR;
}
// bool gprs_checkModuleSimCardExistance() {
bool gprs_checkSimCardIsOkToUse() {
    return (Lib_WlsCheckSim() == WLS_OK);
}
int32_t gprs_setModuleApn(Gprs* thisGprs) {
    return Lib_WlsSetApn(thisGprs->apn, thisGprs->userName, thisGprs->passWord);
}
int32_t gprs_getModuleApn(uint8_t* outputApn, unsigned long outputApnTotalCapacity) {
    if (!outputApn || outputApnTotalCapacity <= 0) return -1;
    return Lib_WlsGetApn(outputApn, outputApnTotalCapacity);
}
int32_t gprs_setModuleDns(int8_t* mainDns, unsigned long mainDnsTotalCapacity, int8_t* backDns, unsigned long backDnsTotalCapacity) {
    return Lib_WlsGetDns(mainDns, mainDnsTotalCapacity, backDns, backDnsTotalCapacity);
}
int32_t gprs_createSocket() {
    return Lib_WlsSocket(AF_INET, SOCK_STREAM, 0);
}
int32_t gprs_bindSocket(int32_t socket, GprsSocket* gprsSocket, socklen_t addressLength) {
    return Lib_WlsBind(socket, gprsSocket, addressLength);
}
int32_t gprs_tcpConnect(int32_t socket, GprsSocket* gprsSocket) {
    return Lib_WlsConnect(socket, gprsSocket, sizeof(GprsSocket));
}
int32_t gprs_sendDataByTcp(int socket, void* buffer, int32_t bufferSize) {
    return Lib_WlsSend(socket, buffer, bufferSize, false);
}
int32_t gprs_recieveDataByUdp1(int socket, void* buffer, int32_t bufferSize) {
    return Lib_WlsRecv(socket, buffer, bufferSize, false);
}
int32_t gprs_sendDataByUdp(int32_t socket, void* buffer, int32_t bufferSize, struct net_sockaddr* address, socklen_t* addressLength) {
    return Lib_WlsRecvfrom(socket, buffer, bufferSize, false, address, addressLength);
}
int32_t gprs_recieveDataByUdp2(int32_t socket, void* buffer, int32_t bufferSize, int32_t flag, struct net_sockaddr* address, socklen_t* addressLength) {
    return Lib_WlsRecvfrom(socket, buffer, bufferSize, false, address, addressLength);
}
int32_t gprs_closeSocket(int32_t socket) {
    return Lib_WlsCloseSocket(socket);
}
int32_t gprs_resolveDns(char* dnsOrIpAddress, char* outputStringParsed, int32_t outputStringParsedToalCapacity) {
    return Lib_WlsDnsResolve(dnsOrIpAddress, outputStringParsed, outputStringParsedToalCapacity);
}
int32_t gprs_ping(char* ipAddress, long timeout, int dataLength) {
    int32_t connectionTime = Lib_WlsPing(ipAddress, timeout, dataLength);
    return connectionTime;
}
int32_t gprs_sslConnect(int socket, struct net_sockaddr* serverAddress, socklen_t serverAddressLength) {
    return Lib_WlsSslConnect(socket, serverAddress, serverAddressLength);
}
int32_t gprs_sslSend(void* sendingDataBuffer, int32_t sendingDataBufferLength, uint32_t timeoutMilliSeconds) {
    return Lib_WlsSslSend(sendingDataBuffer, sendingDataBufferLength, timeoutMilliSeconds);
}
int32_t gprs_sslRecieve(void* recievingDataBuffer, int32_t recievingDataBufferLength, uint32_t timeoutMilliSeconds) {
    return Lib_WlsSslRecv(recievingDataBuffer, recievingDataBufferLength, timeoutMilliSeconds);
}
int32_t gprs_setNetworkTimeoutParameters(int socket, int level, int optionName, const void* timeoutTimeObject, int timeoutTimeObjectSize) {
    return Lib_WlsSetOpt(socket, level, optionName, timeoutTimeObject, timeoutTimeObjectSize);
}
int32_t gprs_getConnectionStatus(int socket) {
    return Lib_WlsGetStatus(socket);
}
int32_t gprs_getNetworkMode() {
    return Lib_WlsGetNetMode();
}
int32_t gprs_setNetworkMode() {
    return Lib_WlsSetNetMode(0);  // 0 means automatic 2G and 4G
}
int32_t gprs_setAirplaneMode(bool status) {
    return Lib_WlsSetCFUN(status == true ? 0 : 1);
}
int32_t gprs_getOperatorsList(char* outputOperatorList, uint32_t outputOperatorListTotalCapacity) {
    return Lib_WlsGetOperatorList(outputOperatorList, outputOperatorListTotalCapacity);
}
void gprs_sslDisconnect() {
    Lib_WlsSslDisconnect();
}
GprsSocketStatus gprs_getSslConnectionStatus() {
    return Lib_WlsSslGetStatus();
}
int gprs_getNtworkOperator(char* outputOperator, uint32_t outputOperatorTotalCapacity) {
    return Lib_WlsGetOperator(outputOperator, outputOperatorTotalCapacity);
}
//============================================================================================

#define OCTET_IP_IS_VALID(ip) ((ip >= 0) && (ip <= 255) ? true : false)
int32_t gprs_urlIpToSocktAddress(uint8_t* server, uint16_t port, struct net_sockaddr* socketAddress) {
    //================================================================================================================================================================================
    int32_t ip_1;
    int32_t ip_2;
    int32_t ip_3;
    int32_t ip_4;
    //================================================================================================================================================================================
    int32_t ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    if (ret == 4) {
        if (OCTET_IP_IS_VALID(ip_1) && OCTET_IP_IS_VALID(ip_2) && OCTET_IP_IS_VALID(ip_3) && OCTET_IP_IS_VALID(ip_4)) {
            goto Label;
        }
    }
    //================================================================================================================================================================================
    uint8_t ipBuffer[48];
    memset(ipBuffer, 0, sizeof(ipBuffer));
    ret = Lib_WlsDnsResolve(server, ipBuffer, sizeof(ipBuffer));
    if (ret < 0) {
        return -1;
    }
    ret = sscanf(ipBuffer, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    if (ret == 4) {
        if (OCTET_IP_IS_VALID(ip_1) && OCTET_IP_IS_VALID(ip_2) && OCTET_IP_IS_VALID(ip_3) && OCTET_IP_IS_VALID(ip_4)) {
            goto Label;
        } else {
            return -2;
        }
    } else {
        return -3;
    }
Label:
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_NET_IF_VALUE, "in to lable, ip is %d.%d.%d.%d, port = %d", ip_1, ip_2, ip_3, ip_4, port);
    socketAddress->sin_port = port;
    socketAddress->sin_family = AF_INET;
    socketAddress->sin_addr.s_addr = MAKEDWORD(ip_1, ip_2, ip_3, ip_4);
    return TY_OK;
}
int32_t gprs_urlIpToIpString(uint8_t* server, uint8_t* outputIpString, size_t outputIpStringTotalLength) {
    if ((outputIpString == NULL) || ((int64_t)outputIpStringTotalLength <= 0)) {
        return TY_ERR;
    }
    memset(outputIpString, 0, outputIpStringTotalLength);
    int32_t ip_1;
    int32_t ip_2;
    int32_t ip_3;
    int32_t ip_4;
    int32_t ret = sscanf(server, "%d.%d.%d.%d", &ip_1, &ip_2, &ip_3, &ip_4);
    if (ret == 4) {
        if (OCTET_IP_IS_VALID(ip_1) && OCTET_IP_IS_VALID(ip_2) && OCTET_IP_IS_VALID(ip_3) && OCTET_IP_IS_VALID(ip_4)) {
            memcpy(outputIpString, server, strlen(server));
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "ip is true, outputIpString: %s", outputIpString);
            return TY_OK;
        }
    }

    ret = Lib_WlsDnsResolve(server, outputIpString, (int32_t)outputIpStringTotalLength);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "dns resolve failed, ret = %d", ret);
        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "dns resolve success, outputIpString: %s", outputIpString);
    return TY_OK;
}

int32_t gprs_createSocket2(bool sslStatus) {
    int32_t result = -1;
    switch (sslStatus) {
        case true:
            result = 1;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
            break;
        case false:
            result = Lib_WlsSocket(AF_INET, SOCK_STREAM, 0);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
            break;
    }
    return result;
}
int32_t gprs_connect(int32_t socket, uint8_t* ip, uint16_t port, bool sslStatus) {
    int32_t result = -1;
    if (socket < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
        return result;
    }
    switch (sslStatus) {
        case true: {
            uint8_t bufferIp[48] = {0};
            if ((result = gprs_urlIpToIpString(ip, bufferIp, sizeof(bufferIp))) < 0) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
                return result;
            }
            result = Lib_WlsSslConnect(bufferIp, port, NET_MAX_SSLLINK_TIME);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
        } break;
        case false: {
            struct net_sockaddr socketAddress;
            if ((result = gprs_urlIpToSocktAddress(ip, port, &socketAddress)) < 0) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);
                return result;
            }
            result = Lib_WlsConnect(socket, &socketAddress, sizeof(socketAddress));
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_GPRS_VALUE, "result: %d", result);

        } break;
    }
    return result;
}
int32_t gprs_connection_getStatus(int socket, bool sslStatus) {
    int32_t status;
    switch (sslStatus) {
        case true:
            status = Lib_WlsSslGetStatus();
            break;
        case false:
            status = Lib_WlsGetStatus(socket);
            break;
    }
    return status;
}