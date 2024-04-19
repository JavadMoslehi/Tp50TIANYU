//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ʵ��ͨѶ��ع���
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Communication.h"

#include "Common.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "M_NetInterface.h"
#include "MessageBox.h"
#include "ParamManage.h"
#include "net_if.h"

// ͨѶ��У��
static int fd = -1;
// ����ģʽ��Ĭ��gprs
unsigned char g_ucNetMode = NET_MODE_WIFI;

//-----------------------------------------------------------------------------
// ���ƣ�UIWireNetInit
// ���ܣ�ͨ�Ź���ģ���ϵ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWireNetInit(void) {
    Net_Init();
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWireNetNetReset
// ���ܣ�ͨ�Ź�������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWireNetReset(int iTimeout) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
    UIWireNetClose();
    Net_Reset(iTimeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
    return TY_OK;
}

short UIWireNetTcpLink(int timeout) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
    char acDomainName[256];
    unsigned char ucReLinkCount = 0;
    unsigned short usIpPort;
    int ret;



NET_TRY:
    if (Net_Status(fd, 1) == TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
        return TY_OK;
    }

    ucReLinkCount = 0;
    while (true) {
        ucReLinkCount++;
        // �������ʧ��������ģ��, Ȼ���˳�
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
        if (ucReLinkCount > 3) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
            UIWireNetReset(NET_MAX_INIT_TIME);
            break;
        }

        ret = Net_Open(NET_MAX_INIT_TIME, Net_OpenCb);
        // �޿�����ȡ��, ֱ���˳�
        if ((ret == UI_INPUT_CANCEL) || (ret == WLS_NOSIM)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            return ret;
        } else if (ret == UI_INPUT_TIMEOUT) {  // ��ʼ����ʱ, ���������˳�
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            UIWireNetReset(NET_MAX_INIT_TIME);
            break;
        } else if (ret == UI_SWITCH_GPRS) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            goto NET_TRY;
        } else if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            fd = -1;
            UIWireNetReset(NET_MAX_INIT_TIME);
            continue;
        }
        fd = ret;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);

        // ��ȡ��������Ϣ
        memset(acDomainName, 0, sizeof(acDomainName));
        GetServerIpPort(acDomainName, &usIpPort);
        strcpy(acDomainName, terminalConfig_netSetting_gprs_getIp());
        usIpPort = terminalConfig_netSetting_gprs_getPort();
        //debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "domainName: %s, port: %hu", acDomainName, usIpPort);
        ret = Net_Connect(fd, acDomainName, usIpPort, timeout, Net_ConnectCb);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Connect: %d", fd, ret);


        if (ret == UI_INPUT_CANCEL) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            Net_Close(fd);
            fd = -1;
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            return UI_INPUT_CANCEL;
        } else if (ret == UI_SWITCH_GPRS) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            goto NET_TRY;
        } else if (ret < 0) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            Net_Close(fd);
            fd = -1;
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            continue;
        } else {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            return TY_OK;
        }
    }

     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);

    Net_Close(fd);
    fd = -1;
     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
    return TY_ERR;
}

short UIWireNetTcpLinkWithIpAndPort(uint8_t*domainName, uint16_t port,  int timeout) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
    unsigned char ucReLinkCount = 0;

    int ret;



NET_TRY:
    if (Net_Status(fd, 1) == TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
        return TY_OK;
    }

    ucReLinkCount = 0;
    while (true) {
        ucReLinkCount++;
        // �������ʧ��������ģ��, Ȼ���˳�
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
        if (ucReLinkCount > 3) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d", fd);
            UIWireNetReset(NET_MAX_INIT_TIME);
            break;
        }

        ret = Net_Open(NET_MAX_INIT_TIME, Net_OpenCb);
        // �޿�����ȡ��, ֱ���˳�
        if ((ret == UI_INPUT_CANCEL) || (ret == WLS_NOSIM)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            return ret;
        } else if (ret == UI_INPUT_TIMEOUT) {  // ��ʼ����ʱ, ���������˳�
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            UIWireNetReset(NET_MAX_INIT_TIME);
            break;
        } else if (ret == UI_SWITCH_GPRS) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            goto NET_TRY;
        } else if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Open: %d", fd, ret);
            fd = -1;
            UIWireNetReset(NET_MAX_INIT_TIME);
            continue;
        }
        fd = ret;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);

        ret = Net_Connect(fd, domainName, port, timeout, Net_ConnectCb);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, Net_Connect: %d", fd, ret);


        if (ret == UI_INPUT_CANCEL) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            Net_Close(fd);
            fd = -1;
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            return UI_INPUT_CANCEL;
        } else if (ret == UI_SWITCH_GPRS) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            goto NET_TRY;
        } else if (ret < 0) {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            Net_Close(fd);
            fd = -1;
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            continue;
        } else {
             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
            return TY_OK;
        }
    }

     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);

    Net_Close(fd);
    fd = -1;
     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "fd: %d, ret: %d", fd, ret);
    return TY_ERR;
}

short UIWireNetTcpTx(uint8_t *data, uint16_t data_len, int timeout) {
    int ret = Net_Write(fd, data, data_len, Net_WriteCb);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
    if (ret < 0) {
        Net_Close(fd);
        fd = -1;
        return TY_ERR;
    }
    return TY_OK;
}

short UIWireNetTcpRx(uint8_t *recv, uint16_t *recv_size, int timeout, uint8_t close_flag) {
    int ret;
    int len;
    int total_num;
    ret = Net_Read(fd, recv, *recv_size, timeout, Net_ReadCb);
    if (ret < 2) {
        if ((ret != UI_INPUT_CANCEL) && (ret != UI_INPUT_TIMEOUT)) {
            ret = TY_ERR;
        }
        close_flag = 1;  // �쳣��������ر�fd
        goto Label;
    }
    len = ret;

    total_num = MAKEWORD(recv[0], recv[1]);
    total_num += 2;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "Total Need  recv:%d data, total_num  = %d\n", len, total_num);

    while (total_num > len) {
        ret = Net_Read(fd, recv + len, *recv_size - len, timeout, Net_ReadCb);
        if (ret < 0) {
            close_flag = 1;  // �쳣��������ر�fd
            goto Label;
        }
        len += ret;
    }
    *recv_size = len;
    ret = TY_OK;

Label:
    if (close_flag == 1) {
        Net_Close(fd);
        fd = -1;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWireNetTcpRxEx
// ���ܣ������������
// ������recv:������ݵ�BUF; recv_size:buff����󳤶ȣ����ؽ������ݵĳ���
// ���أ�0:���ճɹ����Ѿ����������ݣ������Ѿ����յ�buff��󳤶�
// ˵����
//-----------------------------------------------------------------------------
short UIWireNetTcpRxEx(uint8_t *recv, uint16_t *recv_size, int timeout, uint8_t close_flag) {
    int ret = TY_ERR;
    uint16_t recvLen = 0;  // �Ѿ����յ������ݳ���
    int buffLen = *recv_size;

    // ѭ����������
    while (1) {
        if (buffLen < SINGLE_RECV_LEN) {
            ret = Net_Read(fd, recv + recvLen, buffLen, timeout, Net_ReadCb);
        } else {
            ret = Net_Read(fd, recv + recvLen, SINGLE_RECV_LEN, timeout, Net_ReadCb);
        }
        if (ret < 0) {
            close_flag = 1;  // �쳣��������ر�fd
            goto RecvError;
        }

        recvLen += ret;

        if (ret < SINGLE_RECV_LEN) {
            // FUN_IN;
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"ret = %d", ret);
            // ��ȡ�ɹ������Ƕ�ȡ�����ݳ���С��   SINGLE_RECV_LEN�ֽ�
            break;
        }

        buffLen -= SINGLE_RECV_LEN;

        if (buffLen == 0) {
            break;
        }
    }
    *recv_size = recvLen;
    ret = TY_OK;

RecvError:
    if (close_flag == 1) {
        Net_Close(fd);
        fd = -1;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWireNetClose
// ���ܣ��ر�����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWireNetClose(void) {
    if (fd > 0) {
        Net_Close(fd);
        fd = -1;
    }
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetNetWorkMode
// ���ܣ��������繤��ģʽ
// ������
// ���أ�
// ˵��������ʱ�����Ӧ�õ��������ã������ص���Ӧ����
//-----------------------------------------------------------------------------
unsigned char GetNetWorkMode(void) {
    return g_ucNetMode;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetNetWorkMode
// ���ܣ��������繤��ģʽ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short SetNetWorkMode(unsigned char ucMode) {
    if (TY_OK == TerminalParamSet(NET_WORK_MODE_BIT, &ucMode, 1)) {
        // FUN_IN;
        g_ucNetMode = ucMode;
        // ���õ�SDK���к���������ͨѶ����
        Lib_SetInfo(E_NET_MODE, &g_ucNetMode, sizeof(g_ucNetMode));
        return TY_OK;
    }
    return TY_ERR;
}

#define update_check_offset(off, total, len)                                                   \
    {                                                                                          \
        (off) += (len);                                                                        \
        if ((off) >= (total)) {                                                                \
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "buffer overflow!\n"); \
            return TY_ERR;                                                                     \
        }                                                                                      \
    }

#define block_recv_left_data()                                                                            \
    {                                                                                                     \
        unsigned int ulTimeout;                                                                           \
        unsigned short sRC, usLen;                                                                        \
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "try to receive left data\n");        \
        ulTimeout = Lib_SysGetTimer();                                                                    \
        do {                                                                                              \
            usLen = sizeof(aucPackBuffer) - usRecvDataLen - 1;                                            \
            sRC = UIWireNetTcpRxEx(aucPackBuffer + usRecvDataLen, &usLen, NET_MAX_RX_TIME, 0);            \
        } while (sRC < TY_OK && !IS_TIME_OUT(ulTimeout, 3000));                                           \
        if (sRC != TY_OK) {                                                                               \
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "failed to receive left data\n"); \
            return TY_ERR;                                                                                \
        }                                                                                                 \
        usRecvDataLen += usLen;                                                                           \
        goto reparse;                                                                                     \
    }
//-----------------------------------------------------------------------------
// ���ƣ�UIWireHttpSend
// ���ܣ�HTTP��������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWireHttpSend(char *pUrl, unsigned char *pucBuf, unsigned short usLen, char *pucExtHeader) {
    short sRC;
    unsigned int offset;
    unsigned char *pucPoint, *pucOut;
    unsigned char domainName[128];
    char *pcTmp = NULL, *pcTmp2 = NULL;
    unsigned short usDomainLen = 0;
    unsigned char aucPackBuffer[3200] = {0};  // �����������Ϊ1500
    unsigned short usPackLen;
    const char *pucMethod;

    if (pUrl == NULL) {
        return TYERR_PARAMETER;
    }

    pcTmp = strstr((char *)pUrl, "http://");
    if (pcTmp) {
        if (0 != Net_GetSocketMode()) {
            return TYERR_PARAMETER;
        }

        pcTmp += strlen("http://");
    } else if (NULL != (pcTmp = strstr((char *)pUrl, "https://"))) {
        if (1 != Net_GetSocketMode()) {
            return TYERR_PARAMETER;
        }

        pcTmp += strlen("https://");
    } else {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"no http:// nor https:// found in pUrl=%s\n", pUrl);
        return TY_ERR;
    }
    pcTmp2 = strstr((char *)pcTmp, "/");
    if (pcTmp2) {
        usDomainLen = (unsigned short)(pcTmp2 - pcTmp);
    } else {
        usDomainLen = strlen(pUrl) - (unsigned short)(pcTmp - pUrl);
    }

    if (usDomainLen > sizeof(domainName) - 1) {
        return TY_ERR;
    }
    memset(domainName, 0x00, sizeof(domainName));
    memcpy(domainName, pcTmp, usDomainLen);

    if (pucBuf == NULL) {
        // GET
        pucMethod = "GET ";
    } else {
        // POST
        pucMethod = "POST ";
    }
    pucPoint = aucPackBuffer;
    offset = 1;  // strncat n plus a null chr

    strcpy((char *)pucPoint, pucMethod);
    offset += strlen(pucMethod);
    if (pcTmp2) {
        strncat((char *)pucPoint, (char *)(pcTmp2), sizeof(aucPackBuffer) - offset);
        update_check_offset(offset, sizeof(aucPackBuffer), strlen(pcTmp2));
    } else {
        strncat((char *)pucPoint, (char *)"/", sizeof(aucPackBuffer) - offset);
        update_check_offset(offset, sizeof(aucPackBuffer), 1);
    }
    strncat((char *)pucPoint, " HTTP/1.1\r\n", sizeof(aucPackBuffer) - offset);
    update_check_offset(offset, sizeof(aucPackBuffer), 10);

    strncat((char *)pucPoint, "Host: ", sizeof(aucPackBuffer) - offset);
    update_check_offset(offset, sizeof(aucPackBuffer), 6);
    strncat((char *)pucPoint, (char *)(domainName), sizeof(aucPackBuffer) - offset);
    update_check_offset(offset, sizeof(aucPackBuffer), strlen((const char *)domainName));
    strncat((char *)pucPoint, "\r\n", sizeof(aucPackBuffer) - offset);
    update_check_offset(offset, sizeof(aucPackBuffer), 2);

    if (pucBuf) {
        // POST
        sprintf((char *)domainName, "Content-Length:%d\r\n", usLen);
        strncat((char *)pucPoint, (char *)domainName, sizeof(aucPackBuffer) - offset);
        update_check_offset(offset, sizeof(aucPackBuffer), strlen((const char *)domainName));
        pcTmp = "Connection: Keep-Alive\r\n";
        strncat((char *)pucPoint, pcTmp, sizeof(aucPackBuffer) - offset);
        update_check_offset(offset, sizeof(aucPackBuffer), strlen(pcTmp));
        if (NULL == strstr(pucExtHeader, "User-Agent") && (!pucExtHeader)) {
            pcTmp = "User-Agent: Esp8266_wroom02\r\n";
            strncat((char *)pucPoint, pcTmp, sizeof(aucPackBuffer) - offset);
            update_check_offset(offset, sizeof(aucPackBuffer), strlen(pcTmp));
        }
        if (!pucExtHeader) {
            pcTmp = "Content-Type: application/x-www-form-urlencoded\r\n";
            strncat((char *)pucPoint, pcTmp, sizeof(aucPackBuffer) - offset);
            update_check_offset(offset, sizeof(aucPackBuffer), strlen(pcTmp));
        }
    }

    if (pucExtHeader) {
        strncat((char *)pucPoint, (char *)pucExtHeader, sizeof(aucPackBuffer) - offset);
        update_check_offset(offset, sizeof(aucPackBuffer), strlen(pucExtHeader));
    }

    strncat((char *)pucPoint, "\r\n", sizeof(aucPackBuffer) - offset);
    update_check_offset(offset, sizeof(aucPackBuffer), 2);

    offset = strlen((char *)pucPoint);

    if (pucBuf) {
        // POST
        if (offset + usLen > sizeof(aucPackBuffer)) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer, offset=%d, usLen = %d\n", offset, usLen);
            return TY_ERR;
        }
        memcpy(aucPackBuffer + offset, pucBuf, usLen);
        offset += usLen;
    }

    usPackLen = offset;

    pucOut = aucPackBuffer;

    sRC = UIWireNetTcpTx(pucOut, usPackLen, NET_MAX_TX_TIME);

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWireHttpRecv
// ���ܣ�TCP��������
// ������pucBuf         - out - ���յ�������
//       pusLen         - in/out - ����ʱΪ���յ������ݳ���
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWireHttpRecv(unsigned char *pucBuf, unsigned short *pusLen) {
    unsigned char aucPackBuffer[3500] = {0};  // �����������ֵΪ3500
    unsigned short usRecvDataLen;
    char *pcEntityStart, *pcHeaderEnd, *pcPtr, *pcTmp;
    unsigned short usStatus;
    const char *pcTag1 = "Content-Length:";
    const char *pcTag2 = "Transfer-Encoding:";
    unsigned short usEntityLen = 0;
    unsigned char ucChunked = 0;

    unsigned short aucPackBufferSize = sizeof(aucPackBuffer) - 1;
    if ((NULL == pucBuf) || (0 == *pusLen)) {
        return TYERR_PARAMETER;
    }

    usRecvDataLen = sizeof(aucPackBuffer) - 1;
    if (0 > UIWireNetTcpRxEx(aucPackBuffer, &usRecvDataLen, NET_MAX_RX_TIME, 0)) {
        FUN_IN_ERR;
        return TY_ERR;
    }
    aucPackBufferSize -= usRecvDataLen;

reparse:
    aucPackBuffer[usRecvDataLen] = 0x00;  // �ַ�����β
    pcPtr = (char *)aucPackBuffer;
    pcHeaderEnd = strstr(pcPtr, "\r\n\r\n");
    if (pcHeaderEnd == NULL) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"header end not found!\n");
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"pcPtr is:\n\n%s\n\n", pcPtr);
        if (usRecvDataLen >= sizeof(aucPackBuffer) - 1) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer!\n");
            return TY_ERR;
        }
        block_recv_left_data();
    }
    pcEntityStart = pcHeaderEnd + 4;

    pcTmp = strstr(pcPtr, " ");
    usStatus = strtol(pcTmp + 1, NULL, 10);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"usStatus is %d\n", usStatus);
    if (usStatus < 200 || usStatus >= 300) {
        // http��Ӧ����4xx, 5xx��������,3xx�����ض���1xx������Ϣ��ֻ��2xx��ʾ�ɹ�
        // ֻ����2xx�ɹ�����Ӧʵ��

        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"server returns error status:%d\n", usStatus);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"pcPtr is:\n\n%s\n\n", pcPtr);
        return TY_ERR;
    }

    // 2xx OK
    pcPtr = strstr(pcPtr, "\r\n");
    pcPtr += 2;
    while (pcPtr < pcHeaderEnd) {
        pcTmp = pcPtr;
        while (*pcTmp == ' ')
            pcTmp++;
        if (strncasecmp((char *)pcTmp, pcTag1, strlen(pcTag1)) == 0) {
            pcTmp += strlen(pcTag1);
            usEntityLen = strtol(pcTmp, NULL, 0);
        }
        if (strncasecmp((char *)pcTmp, pcTag2, strlen(pcTag2)) == 0) {
            pcTmp += strlen(pcTag2);
            while (*pcTmp == ' ')
                pcTmp++;
            if (strncasecmp((char *)pcTmp, "chunked", strlen("chunked")) == 0) {
                // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"chunked encoding\n");
                ucChunked = 1;
            }
        }
        pcPtr = strstr(pcPtr, "\r\n");
        pcPtr += 2;
    }
    if (ucChunked == 0) {
        // û��chunked encoding,����content-length
        if (usEntityLen > 0) {
            if ((usRecvDataLen - (unsigned short)((unsigned char *)pcEntityStart - aucPackBuffer)) != usEntityLen) {
                // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"content-length is %d, actually %d received\n", usEntityLen,
                //(usRecvDataLen - ((unsigned int)pcEntityStart - (unsigned int)aucPackBuffer)));
                if (usRecvDataLen >= sizeof(aucPackBuffer) - 1) {
                    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer error!\n");
                    return TY_ERR;
                }
                block_recv_left_data();
            }

            if (usEntityLen > *pusLen) {
                // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer error, %d needed, %d provided\n", usEntityLen, *pusLen);
                return TY_ERR;
            }
            memcpy(pucBuf, pcEntityStart, usEntityLen);
            *pusLen = usEntityLen;
            pucBuf[*pusLen] = 0;
            return TY_OK;
        } else {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"ucChunked ==  0 and usEntityLen == 0!\n");
            usEntityLen = usRecvDataLen - (unsigned short)((unsigned char *)pcEntityStart - aucPackBuffer);
            if (usEntityLen > *pusLen) {
                // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer error, %d needed, %d provided\n", usEntityLen, *pusLen);
                return TY_ERR;
            }
            memcpy(pucBuf, pcEntityStart, usEntityLen);
            *pusLen = usEntityLen;
            pucBuf[*pusLen] = 0;
            return TY_OK;
        }
    } else {
        usEntityLen = usRecvDataLen - (unsigned short)((unsigned char *)pcEntityStart - aucPackBuffer);
        if (usEntityLen > *pusLen) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"short buffer error, %d needed, %d provided\n", usEntityLen, *pusLen);
            return TY_ERR;
        }
        memcpy(pucBuf, pcEntityStart, usEntityLen);
        *pusLen = usEntityLen;
        pucBuf[*pusLen] = 0;
        return TY_OK;
    }
}
