#ifndef _NETWORK_H
#define _NETWORK_H




#include "Communication.h"
#include "Gprs.h"
#include "TerminalConfig.h"
#include"net_if.h"
#include "Timer.h"
#include"M_NetInterface.h"


#define NETWORK_MODE_TCP                    NET_MODE_TCP
#define NETWORK_MODE_SSL                    NET_MODE_SSL

#define NETWORK_FLAG_TIMEOUT_CONNECT    0
#define NETWORK_FLAG_TIMEOUT_SEND    1
#define NETWORK_FLAG_TIMEOUT_RECIEVE    2

//====================================================================================================================================================================================
void network_socket_set(int inputNetworkSocket);
 int network_socket_get();
//====================================================================================================================================================================================


void network_initialize();
void network_defaultTips(int8_t *tips);
int16_t network_setSocketMode(uint8_t mode);
int16_t network_getSocketMode();
int32_t network_open(int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct));
int32_t network_openCallBack(int32_t timeout, int32_t ct);
int32_t network_connect(int32_t fd, int8_t *server, uint16_t port, int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct));
int32_t network_connectCallBack(int32_t timeout, int32_t ct);
int32_t network_status(int32_t fd, uint8_t flag);
int32_t network_read(int32_t fd, uint8_t *outputBuffer, int32_t outputBufferSize, int32_t timeout, int32_t (*Call)(int32_t timeout, int32_t ct));
int32_t network_readCallBack(int32_t timeout, int32_t ct);
int32_t network_write(int32_t fd, uint8_t *inputBuffer, int32_t inputBufferSize, int32_t (*Call)(void)) ;
int32_t network_writeCallBack();
uint8_t *network_valueOfSocketStatus_toString(uint8_t *outputString, size_t outputStringTotalLength);
int32_t network_close(int fd);
int32_t network_setTimeout(int32_t fd, int32_t flag, int32_t timeout);
int32_t network_closeAndReset(int32_t fd,int32_t timeout);
int32_t network_sslConnect(int8_t *server, uint16_t port, uint32_t timeout) ;
int32_t network_sslDisconnect() ;
int32_t network_sslWrite(uint8_t *inputBuffer, int32_t inputBufferSize, uint32_t timeout);
int32_t network_sslRead(uint8_t *outputBuffer, int32_t outputBufferSize, uint32_t timeout);
int32_t network_reset(uint32_t timeout);
int32_t network_setSNI(uint8_t *domain, int32_t timeout);
int32_t network_testTcp(void *arg);
int32_t network_testSsl();





#endif