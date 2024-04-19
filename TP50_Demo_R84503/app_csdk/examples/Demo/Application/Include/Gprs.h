#ifndef GPRS_H
#define GPRS_H

#include <stdbool.h>
#include <stdint.h>

#include "Communication.h"
#include "Debug.h"
#include "LibGprs.h"
#include "LibString.h"
#include "net_if.h"
//====================================================================================================
#define GPRS_MAXIMUM_USERNAME_LENGTH 60
#define GPRS_MAXIMUM_PASSWORD_LENGTH 60
#define GPRS_MAXIMUM_APN_LENGTH 60
#define GPRS_MAXIMUM_IP_LENGTH 15
//====================================================================================================
typedef GPRS_NET_SYS_TYPE GprsNetSystemType;
typedef struct net_sockaddr GprsSocket;
typedef enum {
    GPRS_SOCKET_STATUS_NONE = CFW_SOCKET_NONE,
    GPRS_SOCKET_STATUS_CONNECTING = CFW_SOCKET_CONNECTING,
    GPRS_SOCKET_STATUS_CONNECTED = CFW_SOCKET_CONNECTED,
    GPRS_SOCKET_STATUS_BEARER_LOSING = CFW_SOCKET_BEARER_LOSING,
    GPRS_SOCKET_STATUS_CLOSING = CFW_SOCKET_CLOSING,
    GPRS_SOCKET_STATUS_CLOSED = CFW_SOCKET_COLSED,
    GPRS_SOCKET_STATUS_ERROR = CFW_SOCKET_ERROR,
} GprsSocketStatus;
//====================================================================================================
typedef struct {
    uint8_t userName[GPRS_MAXIMUM_USERNAME_LENGTH + 1];
    uint8_t passWord[GPRS_MAXIMUM_PASSWORD_LENGTH + 1];
    int8_t apn[GPRS_MAXIMUM_APN_LENGTH + 1];
    //================================================================
    int8_t ip[GPRS_MAXIMUM_IP_LENGTH + 1];
    uint16_t port;
    //================================================================
    uint16_t localIp[16 + 1];
    uint16_t localPort;
    //================================================================
    uint8_t dns[GPRS_MAXIMUM_IP_LENGTH + 1];
    //================================================================
} Gprs;

//=============================================================================================================================================================
Gprs* const gprs_reset(Gprs* const thisGprs);
void gprs_setUserName(Gprs* const thisGprs, const uint8_t* const userName);
const uint8_t* const gprs_getUserName(const Gprs* const thisGprs);
void gprs_setPassWord(Gprs* const thisGprs, const uint8_t* const passWord);
const uint8_t* const gprs_getPassWord(const Gprs* const thisGprs);
void gprs_setApn(Gprs* const thisGprs, const uint8_t* const apn);
const uint8_t* const gprs_getApn(const Gprs* const thisGprs);
void gprs_setIp(Gprs* const thisGprs, const uint8_t* const ip);
const uint8_t* const gprs_getIp(const Gprs* const thisGprs);
void gprs_setLocalIp(Gprs* const thisGprs, const uint8_t* const localIp);
const uint8_t* const gprs_getLocalIp(const Gprs* const thisGprs);
void gprs_setPort(Gprs* const thisGprs, const uint16_t port);
const uint8_t* const gprs_getPort(const Gprs* const thisGprs);
void gprs_setLocalPort(Gprs* const thisGprs, const uint16_t localPort);
const uint8_t* const gprs_getLocalPort(const Gprs* const thisGprs);
void gprs_setDns(Gprs* const thisGprs, const uint8_t* const dns);
const uint8_t* const gprs_getDns(const Gprs* const thisGprs);
//=============================================================================================================================================================
Gprs* gprs_gprs(Gprs* thisGprs, const uint8_t* const userName, const uint8_t* const passWord, const uint8_t* const apn, const uint8_t* const ip, const uint16_t port, const uint8_t* const localIp, const uint16_t localPort, const uint8_t* const dns);
//=============================================================================================================================================================
uint8_t* gprs_toString(const Gprs* const thisGprs, uint8_t* outputString, size_t outputStringTotalCapacity);
//=============================================================================================================================================================
bool gprs_moduleInitialize();
bool gprs_getModuleInitializeStatus();
int32_t gprs_getModuleSignalLevel();
bool gprs_checkSimCardIsOkToUse();
int32_t gprs_setModuleApn(Gprs* thisGprs);
int32_t gprs_getModuleApn(uint8_t* outputApn, unsigned long outputApnTotalCapacity);
int32_t gprs_setModuleDns(int8_t* mainDns, unsigned long mainDnsTotalCapacity, int8_t* backDns, unsigned long backDnsTotalCapacity);
int32_t gprs_createSocket();
int32_t gprs_bindSocket(int32_t socket, GprsSocket* gprsSocket, socklen_t addressLength);
int32_t gprs_tcpConnect(int32_t socket, GprsSocket* gprsSocket);
int32_t gprs_sendDataByTcp(int socket, void* buffer, int32_t bufferSize);
int32_t gprs_recieveDataByUdp1(int socket, void* buffer, int32_t bufferSize);
int32_t gprs_sendDataByUdp(int32_t socket, void* buffer, int32_t bufferSize, struct net_sockaddr* address, socklen_t* addressLength);
int32_t gprs_recieveDataByUdp2(int32_t socket, void* buffer, int32_t bufferSize, int32_t flag, struct net_sockaddr* address, socklen_t* addressLength);
int32_t gprs_closeSocket(int32_t socket);
int32_t gprs_resolveDns(char* dnsOrIpAddress, char* outputStringParsed, int32_t outputStringParsedToalCapacity);
int32_t gprs_ping(char* ipAddress, long timeout, int dataLength);
int32_t gprs_sslConnect(int socket, struct net_sockaddr* serverAddress, socklen_t serverAddressLength);
int32_t gprs_sslSend(void* sendingDataBuffer, int32_t sendingDataBufferLength, uint32_t timeoutMilliSeconds);
int32_t gprs_sslRecieve(void* recievingDataBuffer, int32_t recievingDataBufferLength, uint32_t timeoutMilliSeconds);
int32_t gprs_setNetworkTimeoutParameters(int socket, int level, int optionName, const void* timeoutTimeObject, int timeoutTimeObjectSize);
int32_t gprs_getConnectionStatus(int socket);
int32_t gprs_getNetworkMode();
int32_t gprs_setNetworkMode();
int32_t gprs_setAirplaneMode(bool status);
int32_t gprs_getOperatorsList(char* outputOperatorList, uint32_t outputOperatorListTotalCapacity);
void gprs_sslDisconnect();
GprsSocketStatus gprs_getSslConnectionStatus();
int gprs_getNtworkOperator(char* outputOperator, uint32_t outputOperatorTotalCapacity);
//=============================================================================================================================================================
int32_t gprs_createSocket2(bool sslStatus);
int32_t gprs_connect(int32_t socket, uint8_t* ip, uint16_t port, bool sslStatus);
int32_t gprs_connection_getStatus(int socket, bool sslStatus);
//=============================================================================================================================================================

//=============================================================================================================================================================

//=============================================================================================================================================================

//=============================================================================================================================================================

//=============================================================================================================================================================

//=============================================================================================================================================================
#endif