//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������OnlineTest.c
// ����˵������������ͨ�Ź���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "OnlineTest.h"

#include "Common.h"
#include "Communication.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "LibSysApi.h"
#include "M_NetInterface.h"
#include "Menu.h"
#include "Print.h"
#include "UI.h"
#include "WiFiConfig.h"
#include "net_if.h"

#define TEST_WIFI_AP_RESULT_FILE "TestWiFiApResultFile.bin"

#define NETWORK_OPERATOR_MAX_SIZE (64)
#define TEST_PACK_MAX_SIZE (2000)

typedef struct
{
    unsigned char data[TEST_PACK_MAX_SIZE];
    unsigned short len;
} STTestPack;

typedef struct
{
    unsigned long connTime;   // ����ʱ��
    unsigned long sendTime;   // ����ʱ��
    unsigned long recvTime;   // ����ʱ��
    unsigned long totalTime;  // ��ʱ��
} STApTestInfo;

typedef struct
{
    unsigned char operator[NETWORK_OPERATOR_MAX_SIZE];  // ������Ӫ��
    unsigned char startTimeBcd[7];                      // ��ʼ����ʱ��BCDʱ��
    unsigned char endTimeBcd[7];                        // ��������ʱ��BCDʱ��
    unsigned short varMaxLen;                           // �ɱ�����󳤶�
    unsigned short varMinLen;                           // �ɱ�����С����
    unsigned short totalCnt;                            // �ܲ��Դ���
    unsigned short passCnt;                             // ͨ������
    unsigned short initFailCnt;                         // ��ʼ��ʧ�ܴ���
    unsigned short linkFailCnt;                         // ����ʧ�ܴ���
    unsigned short sendFailCnt;                         // ����ʧ�ܴ���
    unsigned short recvFailCnt;                         // ����ʧ�ܴ���
    unsigned short compFailCnt;                         // ����ʧ�ܴ���
    int maxSignal;                                      // ����ź�ǿ��
    int minSignal;                                      // ��С�ź�ǿ��
} STNetTestInfo;

const unsigned char caucTestInitBuffer[] =
    {
        0x00, 0x34,                                                              // ����                                                        //2
        0x60, 0x00, 0x06, 0x00, 0x00, 0x60, 0x31, 0x00, 0x31, 0x01, 0x00,        // 11
        0x08, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC4, 0x00, 0x10,              // 10
        0x33, 0x30, 0x30, 0x31, 0x32, 0x33, 0x31, 0x30, 0x31, 0x31, 0x37, 0x35,  // 12
        0x33, 0x39, 0x39, 0x31, 0x36, 0x39, 0x35, 0x33, 0x30, 0x31, 0x30,        // 11

        0x00, 0x11, 0x00, 0x00, 0x00, 0x36, 0x30, 0x10,  // 8
};

STTestPack s_sendPack = {0};
STTestPack s_recvPack = {0};

//-----------------------------------------------------------------------------
// ���ƣ�UINetGetSignal
// ���ܣ���ȡ�����ź�
// ������
// ���أ�0,        ���ճɹ�
// ˵����
//-----------------------------------------------------------------------------
static short UINetGetSignal(int *signalLevel) {
    int ret = 0;

    if (GetNetWorkMode() == NET_MODE_WIFI) {
        ret = Lib_WifiCheckSignal(signalLevel);
    } else {
        ret = Lib_WlsCheckSignal(signalLevel);
        if ((*signalLevel > 31) || (*signalLevel <= 0)) {
            // �ź�δ֪
            *signalLevel = -255;
        } else {
            *signalLevel = -113 + 2 * (*signalLevel);
        }
    }

    if (ret != 0) {
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineComTestSingle
// ���ܣ���ӡ���Խ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short OnlinePrintNetTest(unsigned char *title, unsigned char ucTitleLen, STNetTestInfo *pstNetTestInfo) {
    unsigned char ucLen = 0;
    unsigned char aucTimeStr[12] = {0};
    unsigned char aucPrintBuf[128] = {0};  // ��ӡ������
    unsigned short usMin = 0;
    unsigned short usHour = 0;
    unsigned long ulSec = 0;
    unsigned long ulStartSec = 0;
    unsigned long ulEndSec = 0;
    int iRet = 0;

    Lib_PrnOpen();
    // ���ô�ӡ�м��
    Lib_PrnSetSpace(2);
    // ���ô�ӡ����ͷŴ����
    Lib_PrnSetFont(FONT24, 2, 2);
    // ��ӡ����
    iRet = Lib_PrintStr(1, title, ucTitleLen);
    if (iRet != TY_OK) {
        return TY_ERR;
    }

    Lib_PrnSetFont(FONT24, 1, 1);

    // �豸PN
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %s", TIP_DEVICE_PN, DEV_PN);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // OS�汾
    ucLen = strlen(TIP_OS_VER);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, TIP_OS_VER, ucLen);
    aucPrintBuf[ucLen++] = ' ';
    Lib_GetVersion(aucPrintBuf + ucLen, sizeof(aucPrintBuf) - ucLen, 0);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // SDK
    ucLen = strlen(TIP_SDK_VER);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, TIP_SDK_VER, ucLen);
    aucPrintBuf[ucLen++] = ' ';
    Lib_GetVersion(aucPrintBuf + ucLen, sizeof(aucPrintBuf) - ucLen, 1);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // APP
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s: ", TIP_APP_VER);
    ucLen = strlen((char *)aucPrintBuf);
    Lib_GetVersion(aucPrintBuf + ucLen, sizeof(aucPrintBuf) - ucLen, 5);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // SE
    ucLen = strlen(TIP_SE_VER);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, TIP_SE_VER, ucLen);
    aucPrintBuf[ucLen++] = ' ';
    Lib_GetVersion(aucPrintBuf + ucLen, sizeof(aucPrintBuf) - ucLen, 2);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ��ʼʱ��
    BcdToAsc(pstNetTestInfo->startTimeBcd, (char *)aucTimeStr, 6);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s2020-01-01 00:00:00", TIP_START_TIME);
    ucLen = strlen(TIP_START_TIME);
    aucPrintBuf[2 + ucLen] = aucTimeStr[0];
    aucPrintBuf[3 + ucLen] = aucTimeStr[1];
    aucPrintBuf[5 + ucLen] = aucTimeStr[2];
    aucPrintBuf[6 + ucLen] = aucTimeStr[3];
    aucPrintBuf[8 + ucLen] = aucTimeStr[4];
    aucPrintBuf[9 + ucLen] = aucTimeStr[5];
    aucPrintBuf[11 + ucLen] = aucTimeStr[6];
    aucPrintBuf[12 + ucLen] = aucTimeStr[7];
    aucPrintBuf[14 + ucLen] = aucTimeStr[8];
    aucPrintBuf[15 + ucLen] = aucTimeStr[9];
    aucPrintBuf[17 + ucLen] = aucTimeStr[10];
    aucPrintBuf[18 + ucLen] = aucTimeStr[11];
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ����ʱ��
    BcdToAsc(pstNetTestInfo->endTimeBcd, (char *)aucTimeStr, 6);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s2020-01-01 00:00:00", TIP_END_TIME);
    ucLen = strlen(TIP_END_TIME);
    aucPrintBuf[2 + ucLen] = aucTimeStr[0];
    aucPrintBuf[3 + ucLen] = aucTimeStr[1];
    aucPrintBuf[5 + ucLen] = aucTimeStr[2];
    aucPrintBuf[6 + ucLen] = aucTimeStr[3];
    aucPrintBuf[8 + ucLen] = aucTimeStr[4];
    aucPrintBuf[9 + ucLen] = aucTimeStr[5];
    aucPrintBuf[11 + ucLen] = aucTimeStr[6];
    aucPrintBuf[12 + ucLen] = aucTimeStr[7];
    aucPrintBuf[14 + ucLen] = aucTimeStr[8];
    aucPrintBuf[15 + ucLen] = aucTimeStr[9];
    aucPrintBuf[17 + ucLen] = aucTimeStr[10];
    aucPrintBuf[18 + ucLen] = aucTimeStr[11];
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ��ȡ��Ӫ��
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    if (pstNetTestInfo->operator[0] != 0) {
        sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_OPERATOR, pstNetTestInfo->operator);
    } else {
        sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_OPERATOR, TIP_UNKNOWN);
    }
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ��ȡ����ģʽ
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    if (GetNetWorkMode() == NET_MODE_GPRS) {
        iRet = Lib_WlsGetNetMode();
        if (iRet == 0) {
            sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_MODE, TIP_NET_MODE_AUTO);
        } else if (iRet == 2) {
            sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_MODE, TIP_NET_MODE_2G);
        } else if (iRet == 4) {
            sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_MODE, TIP_NET_MODE_4G);
        } else {
            sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_MODE, TIP_UNKNOWN);
        }
    } else {
        sprintf((char *)aucPrintBuf, "%s %s", TIP_NET_MODE, TIP_WIFI);
    }
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ��������
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    if (Net_GetSocketMode() == NET_MODE_TCP) {
        sprintf((char *)aucPrintBuf, "%s: %s", MENU_CONNECTION_MODE, MENU_TCP);
    } else if (Net_GetSocketMode() == NET_MODE_SSL) {
        sprintf((char *)aucPrintBuf, "%s: %s", MENU_CONNECTION_MODE, MENU_SSL);
    } else {
        sprintf((char *)aucPrintBuf, "%s %s %d", MENU_CONNECTION_MODE, "Type Error,Type:", Net_GetSocketMode());
    }
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ���Դ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_TEST, pstNetTestInfo->totalCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // �����ֽڷ�Χ
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    if (pstNetTestInfo->varMinLen != pstNetTestInfo->varMaxLen) {
        sprintf((char *)aucPrintBuf, "%s [%d ~ %d]", TIP_VARIABLE_LEN, pstNetTestInfo->varMinLen, pstNetTestInfo->varMaxLen);
    } else {
        sprintf((char *)aucPrintBuf, "%s %d", TIP_VARIABLE_RANGE, pstNetTestInfo->varMaxLen);
    }
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // �ź�ǿ�ȷ�Χ
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    if (pstNetTestInfo->maxSignal != pstNetTestInfo->minSignal) {
        sprintf((char *)aucPrintBuf, "%s [%d ~ %d]", TIP_SIGNAL_RANGE, pstNetTestInfo->minSignal, pstNetTestInfo->maxSignal);
    } else {
        sprintf((char *)aucPrintBuf, "%s %d", TIP_SIGNAL_STRENGTH, pstNetTestInfo->maxSignal);
    }
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ͨ������
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_PASS, pstNetTestInfo->passCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ��ʼʧ�ܴ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_INIT_FAIL, pstNetTestInfo->initFailCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ����ʧ�ܴ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_LINK_FAIL, pstNetTestInfo->linkFailCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ����ʧ�ܴ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_SEND_FAIL, pstNetTestInfo->sendFailCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ����ʧ�ܴ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_RECV_FAIL, pstNetTestInfo->recvFailCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // �Ա�ʧ�ܴ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %d", TIP_NUM_OF_COMP_FAIL, pstNetTestInfo->compFailCnt);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ����ͨѶʱ��
    ulStartSec = 3600 * BcdToInt(pstNetTestInfo->startTimeBcd + 3, 1);
    ulStartSec += 60 * BcdToInt(pstNetTestInfo->startTimeBcd + 4, 1);
    ulStartSec += BcdToInt(pstNetTestInfo->startTimeBcd + 5, 1);

    ulEndSec = 3600 * BcdToInt(pstNetTestInfo->endTimeBcd + 3, 1);
    ulEndSec += 60 * BcdToInt(pstNetTestInfo->endTimeBcd + 4, 1);
    ulEndSec += BcdToInt(pstNetTestInfo->endTimeBcd + 5, 1);

    // ����
    if (ulEndSec < ulStartSec) {
        ulEndSec += 3600 * 24;
    }

    // ����ʱ��  ,�ȼ���s
    ulSec = ulEndSec - ulStartSec;
    usMin = ulSec / 60;   // 1min = 60s
    usHour = usMin / 60;  // 1hour = 60min
    ulSec %= 60;
    usMin %= 60;

    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %dh %dm %ds", TIP_TEST_DURATION, usHour, usMin, (short)ulSec);
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));

    // ���к͵���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, TIP_TEST_CITY, strlen(TIP_TEST_CITY));
    Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));
    // Ԥ���հ���
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, " ", strlen(" "));
    for (unsigned char i = 0; i < 10; i++) {
        Lib_PrintStr(0, aucPrintBuf, strlen((char *)aucPrintBuf));
    }

    Lib_PrnClose();

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�OnlineGetSendPack
// ���ܣ���ȡ���԰����ݺͳ���
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short OnlineGetSendPack(unsigned short usPackLen, STTestPack *pstTestPack) {
    unsigned short usLen = 0;
    unsigned short usInx = 0;

    if (usPackLen == 0) {
        return TY_ERR;
    }

    usLen = sizeof(caucTestInitBuffer);
    // ���˸��̶��ֽ��Ȳ����
    memcpy(pstTestPack->data, caucTestInitBuffer, usLen - 8);

    // ������Ч���ݵ��ֽڴ�С ������Ҫ���͵�46��2�ֽڳ���-Ĭ��2�ֽڳ���
    usLen = usLen + usPackLen;
    pstTestPack->data[0] = usLen >> 8;
    pstTestPack->data[1] = (unsigned char)usLen;
    pstTestPack->data[46] = usPackLen >> 8;
    pstTestPack->data[47] = (unsigned char)usPackLen;

    for (usInx = 0; usInx < usPackLen; usInx++) {
        pstTestPack->data[48 + usInx] = usInx % 256;
    }

    // �������İ˸��ֽ�
    memcpy(pstTestPack->data + 48 + usInx, caucTestInitBuffer + 46, 8);
    pstTestPack->len = usLen + 2;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineComTestSingle
// ���ܣ��������
// ������0 ����������
//       1 TCP�����ӻ������
//       2 TCP�����ӻ������
//       3 TCP�����������
//       4 ���TCP���ԣ�������  , ������, �������ԣ�
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIOnlineComTestTcp(int iTimeout, unsigned char ucMode) {
    short sRC = TY_OK;
    unsigned char aucTemp[4] = {0};
    unsigned char ucInputLen = 0;
    unsigned char ucOpenNetEn = 0;
    unsigned char ucRestartEn = 0;
    unsigned char ucCombiatEn = 0;
    unsigned short usShortLinkTimes = 0;  // �����ӵĲ��Դ���
    unsigned short usLongLinkTimes = 0;   // �����ӵĲ��Դ���
    unsigned short usRestartTimes = 0;    // ��λ���ӵĲ��Դ���
    unsigned short usAutoTimes = 0;
    unsigned short usBytesLen = 0;
    unsigned short usCnt = 0;
    unsigned short usPassCnt = 0;
    unsigned short usFailCnt = 0;
    unsigned long ulPassRate = 0;
    char acDisplayBuff[32] = {0};
    int iSignalLevel = 0;
    STNetTestInfo stTestInfo = {0};
    char *pacTitle[] = {
        TIP_ONCE_LINK,
        TIP_SHORT_LINK,
        TIP_LONG_LINK,
        TIP_RESTART_LINK,
        TIP_COMBINATION_TEST,
    };

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    // ��֧�ֵ�ģʽֱ���˳�
    if (ucMode > 4) {
        return TY_ERR;
    } else if (ucMode == 4) {
        ucCombiatEn = 1;  // ʹ����ϲ���
    }

    if (ucCombiatEn == 1) {
        ucMode = 1;  // ģʽ��1��ʼ
    } else {
        // ����ʾ��ǰ������ı���ҳ��
        UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, pacTitle[ucMode]);
    }

    // Ĭ�ϲ���һ��,��Ϊ���������Բ���ȥ���ò��Դ���
    usAutoTimes = 1;
#if 0  // ������Ӫ��ѡ��
    if (GetNetWorkMode() == NET_MODE_GPRS)
    {

        // ��ʼ����Ӫ����Ϣ
        UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_SEARCH_NET_OPER);
        Lib_DelayMs(1000);
        // ������Ӫ��
        UIOperatorList(iTimeout);
        Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
    }
    else
#else
    if (GetNetWorkMode() != NET_MODE_GPRS)
#endif
    {
        if (Lib_WifiGetApStatus() != STA_AP_CONNECTED) {
            // ��������
            UIWifiNetList(iTimeout);
        }
        if (Lib_WifiGetApStatus() != STA_AP_CONNECTED) {
            return TY_ERR;
        }
        Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
    }

    // �ǵ��������Ҫ���ò��Դ���
    while (ucMode) {
        // ���ģʽ��Ҫ����ˢ�±���
        if (ucCombiatEn == 1) {
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, pacTitle[ucMode]);
        }
        UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, TIP_SET_TIMES);
        UIText(ALIGN_L, 4, DISP_MODE_NORMAL, "%s[%d - %d]", TIP_PLEASE_INPUT, 1, 9999);
        ucInputLen = 4;
        memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
        sRC = UIInput(0, 5, "", (unsigned char *)acDisplayBuff, &ucInputLen, INPUT_DIGIT_MODE, iTimeout, 1);
        if (UI_INPUT_ENTER != sRC) {
            if (ucMode == 3) {
                usAutoTimes = 100;
            } else {
                usAutoTimes = 3000;
            }
            goto INPUT_SET;
        }

        if (!ucInputLen) {
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);
            UIWaitKey(3000, 1);
            continue;
        }

        AscToBcd(acDisplayBuff, (unsigned char *)aucTemp, ucInputLen);
        usAutoTimes = BcdToInt((unsigned char *)aucTemp, (ucInputLen / 2) + (ucInputLen % 2));
        if (usAutoTimes <= 0) {
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_ZERO);
            UIWaitKey(3000, 1);
            continue;
        }
    INPUT_SET:
        // ��������ģʽ��Ҫ���ö��
        if (ucCombiatEn == 1) {
            if (ucMode == 1)  // ������ģʽ
            {
                usShortLinkTimes = usAutoTimes;
            } else if (ucMode == 2)  // ������ģʽ
            {
                usLongLinkTimes = usAutoTimes;
            } else if (ucMode == 3)  // ��������ģʽ
            {
                usRestartTimes = usAutoTimes;
            }
            ucMode++;
            if (ucMode >= 4)  // ��ʾ�Ѿ��������ģʽ��ֱ���˳�
            {
                break;
            }
            continue;  // ���������һ��ģʽ���Դ���������
        }
        break;
    }

    // ʹ�������ģʽ ��ģʽ1��ʼѭ��ִ��
    if (ucCombiatEn == 1) {
        ucMode = 1;
    }

    while (1) {
        do {
            // ���ģʽ�»�ԭ���ԵĴ���
            if (ucCombiatEn == 1) {
                if (ucMode == 1) {
                    usAutoTimes = usShortLinkTimes;
                } else if (ucMode == 2) {
                    usAutoTimes = usLongLinkTimes;
                } else if (ucMode == 3) {
                    usAutoTimes = usRestartTimes;
                }
            }

            // 0��ʾ��ʼ����  ÿ�����²�����Ҫ���ɱ����������Ϊ1
            if (usCnt == 0) {
                memset(&stTestInfo, 0, sizeof(stTestInfo));
                Lib_GetDateTime(stTestInfo.startTimeBcd);
                stTestInfo.varMinLen = 1;
                stTestInfo.varMaxLen = 1;
            }
            // ����+1��,Ĭ�Ͻ�����쳣��
            usCnt++;

            if (ucMode == 0) {
                // ����ģʽ�����ֽڳ���1��
                usBytesLen = 1;
            } else {
                usBytesLen = (usCnt - 1) % 1800 + 1;
            }

            // ��¼�ɱ��������󳤶Ⱥ���С����
            if (usBytesLen < stTestInfo.varMinLen) {
                stTestInfo.varMinLen = usBytesLen;
            }
            if (usBytesLen > stTestInfo.varMaxLen) {
                stTestInfo.varMaxLen = usBytesLen;
            }

            // ����ģʽ
            if (ucMode == 3) {
                ucRestartEn = 1;
            }

            // ����ģ��ʹ��
            if (ucRestartEn == 1) {
                sRC = UIWireNetReset(NET_MAX_INIT_TIME);
                if (sRC == TY_ERR) {
                    // ��ʼ��ʧ��
                    memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                    memcpy(acDisplayBuff, TIP_RESTART_FAIL, strlen(TIP_RESTART_FAIL));
                    stTestInfo.initFailCnt++;
                    // TRACE("###L%d: Reset err\r\n", __LINE__);
                    continue;
                }
                if (sRC == TYERR_TIMEOUT) {
                    // ��ʼ��ʧ��
                    memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                    memcpy(acDisplayBuff, TIP_INIT_FAIL, strlen(TIP_INIT_FAIL));
                    stTestInfo.initFailCnt++;
                    // TRACE("###L%d: Reset timeout\r\n", __LINE__);
                    continue;
                }
                ucRestartEn = 0;
            }

            // ����δ����
            if (ucOpenNetEn == 0) {
                // ��������
                SetServerOpt(SERVER_OPT_POSP_MAIN);
                sRC = UIWireNetTcpLink(NET_MAX_TCPLINK_TIME);
                if (sRC != TY_OK) {
                    // ��������ʧ��
                    memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                    memcpy(acDisplayBuff, TIP_CONNECT_FAIL, strlen(TIP_CONNECT_FAIL));
                    ucOpenNetEn = 0;
                    stTestInfo.linkFailCnt++;
                    // TRACE("###L%d: Connection Fail\r\n", __LINE__);
                    continue;
                }
                ucOpenNetEn = 1;  // ����������
            }
            // ������Ҫ���͵Ŀ�ѡ�ֽڳ��Ȼ�ȡ���Ͱ�
            OnlineGetSendPack(usBytesLen, &s_sendPack);
            sRC = UIWireNetTcpTx(s_sendPack.data, s_sendPack.len, NET_MAX_TX_TIME);
            if (sRC != TY_OK) {
                // ���緢��ʧ��
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_SEND_FAIL, strlen(TIP_SEND_FAIL));
                ucOpenNetEn = 0;
                stTestInfo.sendFailCnt++;
                // TRACE("###L%d: Send Fail\r\n", __LINE__);
                continue;
            }

            // ���ý��յ���󳤶�
            s_recvPack.len = TEST_PACK_MAX_SIZE;
            sRC = UIWireNetTcpRx(s_recvPack.data, &s_recvPack.len, NET_MAX_RX_TIME, 0);
            if (sRC != TY_OK) {
                // �������ʧ��
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_RECV_FAIL, strlen(TIP_RECV_FAIL));
                stTestInfo.recvFailCnt++;
                ucOpenNetEn = 0;
                // TRACE("###L%d: Recv Fail\r\n", __LINE__);
                continue;
            }

            UINetGetSignal(&iSignalLevel);
            if (usCnt == 1) {
                stTestInfo.maxSignal = iSignalLevel;
                stTestInfo.minSignal = iSignalLevel;
            } else {
                if (iSignalLevel < stTestInfo.minSignal) {
                    stTestInfo.minSignal = iSignalLevel;
                }
                if (iSignalLevel > stTestInfo.maxSignal) {
                    stTestInfo.maxSignal = iSignalLevel;
                }
            }
            // �ȽϷ��ͺͽ��յĽ��ʧ��
            if ((s_sendPack.len != s_recvPack.len) || (0 != memcmp(s_sendPack.data, s_recvPack.data, usBytesLen))) {
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_ECHO_FAIL, strlen(TIP_ECHO_FAIL));
                stTestInfo.compFailCnt++;
                continue;
            }

            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            memcpy(acDisplayBuff, TIP_ECHO_SUCC, strlen(TIP_ECHO_SUCC));

            stTestInfo.passCnt++;
        } while (0);

        // �ǳ�����ģʽ�ر�����
        if (ucMode != 2) {
            UIWireNetClose();
            ucOpenNetEn = 0;
        }

        usPassCnt = stTestInfo.passCnt;
        usFailCnt = stTestInfo.initFailCnt + stTestInfo.linkFailCnt +
                    stTestInfo.sendFailCnt + stTestInfo.recvFailCnt + stTestInfo.compFailCnt;

        Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
        UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, pacTitle[ucMode]);
        UIText(0, 3, DISP_MODE_NORMAL, TIP_TIMES_AND_LEN, usCnt, usAutoTimes, usBytesLen);
        UIText(0, 4, DISP_MODE_NORMAL, TIP_PASS_AND_FAIL, usPassCnt, usFailCnt);
        UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, acDisplayBuff);
        UITextAlign(ALIGN_L, 6, DISP_MODE_NORMAL, TIP_X_TO_EXIT_OTHERS_CONTINUE);

        sRC = UIWaitKey(1000, 1);
        if (sRC == UI_INPUT_CANCEL) {
            UIWireNetClose();
            if (ucMode != 0) {
                Lib_GetDateTime(stTestInfo.endTimeBcd);
                stTestInfo.totalCnt = usAutoTimes;
                // ��ȡ��ǰ������Ӫ��, ֮ǰ�ǰ�plmn���õ�, ���Ի�ȡ����Ҳ��plmn
                if (GetNetWorkMode() == NET_MODE_GPRS) {
                    if (TY_OK != Lib_WlsGetOperator((char *)stTestInfo.operator, sizeof(stTestInfo.operator))) {
                        stTestInfo.operator[0] = 0;
                    } else {
                        int i;
                        for (i = 0; i < ITEM_OF(s_OperatorList); i++) {
                            if (0 == memcmp(s_OperatorList[i].plmn, stTestInfo.operator, strlen((char *)stTestInfo.operator))) {
                                strcat((char *)stTestInfo.operator, s_OperatorList[i].longname);
                                break;
                            }
                        }
                    }
                } else {
                    unsigned short len = NETWORK_OPERATOR_MAX_SIZE - 1;
                    if (TY_OK != Lib_WifiGetLinkAp(stTestInfo.operator, & len, WIFI_PARA_SSID)) {
                        stTestInfo.operator[0] = 0;
                    } else {
                        stTestInfo.operator[len] = 0;
                    }
                }
                OnlinePrintNetTest((unsigned char *)pacTitle[ucMode], strlen(pacTitle[ucMode]), &stTestInfo);
            }
            return sRC;
        }

        if (usCnt >= usAutoTimes) {
            ulPassRate = usPassCnt;
            ulPassRate *= 10000;
            ulPassRate /= usAutoTimes;

            UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d.%d%%", TIP_PASS, ulPassRate / 100, ulPassRate % 100);
            UITextAlign(ALIGN_L, 6, DISP_MODE_NORMAL, TIP_ANY_TO_END_TEST);

            UIWireNetClose();
            ucOpenNetEn = 0;
            if (ucMode != 0) {
                Lib_GetDateTime(stTestInfo.endTimeBcd);
                stTestInfo.totalCnt = usAutoTimes;
                // ��ȡ��ǰ������Ӫ��, ֮ǰ�ǰ�plmn���õ�, ���Ի�ȡ����Ҳ��plmn
                if (GetNetWorkMode() == NET_MODE_GPRS) {
                    if (TY_OK != Lib_WlsGetOperator((char *)stTestInfo.operator, sizeof(stTestInfo.operator))) {
                        stTestInfo.operator[0] = 0;
                    } else {
                        int i;
                        for (i = 0; i < ITEM_OF(s_OperatorList); i++) {
                            if (0 == memcmp(s_OperatorList[i].plmn, stTestInfo.operator, strlen((char *)stTestInfo.operator))) {
                                strcat((char *)stTestInfo.operator, s_OperatorList[i].longname);
                                break;
                            }
                        }
                    }
                } else {
                    unsigned short len = NETWORK_OPERATOR_MAX_SIZE - 1;
                    if (TY_OK != Lib_WifiGetLinkAp(stTestInfo.operator, & len, WIFI_PARA_SSID)) {
                        stTestInfo.operator[0] = 0;
                    } else {
                        stTestInfo.operator[len] = 0;
                    }
                }
                OnlinePrintNetTest((unsigned char *)pacTitle[ucMode], strlen(pacTitle[ucMode]), &stTestInfo);
            }

            if (ucCombiatEn == 1) {
                // ��һ��ģʽ �������ģʽ�˳�
                ucMode++;
                if (ucMode >= 4) {
                    UIWaitKey(iTimeout, 1);
                    return TY_OK;
                }
                usFailCnt = 0;
                usPassCnt = 0;
                usCnt = 0;
                UIWaitKey(3000, 1);
            } else {
                UIWaitKey(iTimeout, 1);
                return TY_OK;
            }
        }
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineComTestMode
// ���ܣ�����������
// ������0 ����������
//       1 TCP�����ӻ������
//       2 TCP�����ӻ������
//       3 TCP�����������
//       4 ���TCP���ԣ�������  , ������, �������ԣ�
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIOnlineComTestMode(int mode) {
    int timeout = 60000;
    unsigned char ucMode = 0;

    ucMode = (unsigned char)mode;

    return UIOnlineComTestTcp(timeout, ucMode);
}

//-----------------------------------------------------------------------------
// ���ƣ�UISetTestTimes
// ���ܣ����ò��Դ����ӿ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UISetTestTimes(char *title, unsigned long timeout, unsigned short *times, unsigned short minTimes, unsigned short maxTimes) {
    unsigned char inputLen = 0;
    unsigned short inputTimes = 0;
    char disp[64] = {0};
    char temp[12] = {0};

    // �������
    if (minTimes > maxTimes) {
        return TYERR_PARAMETER;
    }

    // ��ʾ��������ı�����ʾ��
    if (title != NULL) {
        UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, title);
    }

    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, TIP_SET_TIMES);
    UIText(ALIGN_L, 4, DISP_MODE_NORMAL, "%s[%d - %d]", TIP_PLEASE_INPUT, minTimes, maxTimes);

    while (true) {
        // �������Ƶ��������ֵ�����ж���
        memset(temp, 0, sizeof(temp));
        memset(disp, 0, sizeof(disp));

        sprintf(temp, "%d", maxTimes);
        inputLen = strlen(temp);

        if (UI_INPUT_ENTER != UIInput(0, 5, "", (unsigned char *)disp, &inputLen, INPUT_DIGIT_MODE, timeout, 1)) {
            inputTimes = maxTimes;
            break;
        }

        if (!inputLen) {
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);
            UIWaitKey(3000, 1);
            continue;
        }

        memset(temp, 0, sizeof(temp));
        AscToBcd(disp, (unsigned char *)temp, inputLen);
        inputTimes = BcdToInt((unsigned char *)temp, (inputLen / 2) + (inputLen % 2));
        if (inputTimes < minTimes || inputTimes > maxTimes) {
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_INPUT_ERR);
            UIWaitKey(3000, 1);
            continue;
        }

        break;
    }

    *times = inputTimes;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�InitWifiTestRecord
// ���ܣ���ʼ��Wifi�����ļ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void InitWifiTestRecord(unsigned char ucStartApId, unsigned char ucEndApId, unsigned long *pulTest1Num, unsigned char *pucTestParaNum) {
    unsigned char buff[128] = {0};
    unsigned long offset = 0;

    // ɾ���ļ�, ���³�ʼ��
    Lib_FileRemove(TEST_WIFI_AP_RESULT_FILE);
    InitFilePara(TEST_WIFI_AP_RESULT_FILE, 0x1000, NULL);

    // ����AP��ʼ�ͽ���ID
    buff[offset] = ucStartApId;
    offset += 1;
    buff[offset] = ucEndApId;
    offset += 1;
    // ���԰�������
    memcpy(buff + offset, (unsigned char *)&pulTest1Num[0], 4);
    offset += 4;
    memcpy(buff + offset, (unsigned char *)&pulTest1Num[1], 4);
    offset += 4;
    memcpy(buff + offset, (unsigned char *)&pulTest1Num[2], 4);
    offset += 4;
    memcpy(buff + offset, (unsigned char *)&pulTest1Num[3], 4);
    offset += 4;
    // �����Բ�������
    memcpy(buff + offset, pucTestParaNum, 4);
    offset += 4;

    // ���Կ�ʼʱ��
    buff[offset] = 0x20;
    offset += 1;
    Lib_GetDateTime(buff + offset);
    offset += 6;

    WriteFile(TEST_WIFI_AP_RESULT_FILE, 0, buff, offset);
}

//-----------------------------------------------------------------------------
// ���ƣ�SaveWifiTestRecord
// ���ܣ�������Խ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void SaveWifiTestRecord(void *buff, unsigned char buffSize) {
    // ����10�ֽڽ��
    unsigned char bcdTime[6] = {0};
    unsigned char result[32] = {0};
    unsigned short sec = 0;

    // ����������д�������˳�
    if (buffSize > sizeof(result) - 2) {
        return;
    }

    // ��ȡ��ǰʱ��
    Lib_GetDateTime(bcdTime);
    // FUN_IN;
    // TRACEBUF(bcdTime, 6);
    sec = 3600 * (BcdToInt(bcdTime + 3, 1) % 12) + 60 * (BcdToInt(bcdTime + 4, 1)) + Lib_Bcd2Int(bcdTime + 5, 1);  // 19 06 17 16 13 50
    // ǰ���ֽ�
    memcpy(result, &sec, 2);
    // �������apTest��ͳ�ƽ��
    memcpy(result + 2, (unsigned char *)buff, buffSize);

    AppendFile(TEST_WIFI_AP_RESULT_FILE, result, buffSize + 2);
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineResultDisplay
// ���ܣ���ʾ���Խ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static void UIOnlineResultDisplay(char *testTitle, char *tipInfo, unsigned short curTimes, unsigned short totalTimes,
                                  unsigned short testByteLen, unsigned short passCnt, unsigned short failCnt) {
    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, testTitle);
    UIText(0, 3, DISP_MODE_NORMAL, TIP_TIMES_AND_LEN, curTimes, totalTimes, testByteLen);
    UIText(0, 4, DISP_MODE_NORMAL, TIP_PASS_AND_FAIL, passCnt, failCnt);
    UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, tipInfo);
    UITextAlign(ALIGN_L, 6, DISP_MODE_NORMAL, TIP_X_TO_EXIT_OTHERS_CONTINUE);
}

//-----------------------------------------------------------------------------
// ���ƣ�UICloseApLink
// ���ܣ��Ͽ�AP����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UICloseApLink(unsigned char apId, unsigned char tryTimes) {
    unsigned char i = 0;
    unsigned long startTime = 0;
    char disp[128] = {0};
    int apSta = 0;

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    // AP�ѶϿ���ֱ�ӷ���
    if (Lib_WifiGetApStatus() == STA_TCP_DISCONNECTED) {
        return TY_OK;
    }

    // ���Զ������
    for (i = 0; i < tryTimes; i++) {
        Lib_WifiDisAp();

        startTime = Lib_SysGetTimer();
        sprintf(disp, "%s_%d %s...[%d]", TIP_WIFI, apId, TIP_OFF, i + 1);
        UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, disp);
        while (1) {
            // ��ȡAP״̬
            apSta = Lib_WifiGetApStatus();
            if (apSta == STA_TCP_DISCONNECTED) {
                // �رճɹ�
                return TY_OK;
            }

            // �����˳�
            if (KB_CANCEL == KbReadKey()) {
                return TY_ERR;
            }

            if (IS_TIME_OUT(startTime, WIFI_SET_NET_TIMEOUT)) {
                // ���һ�γ��ԶϿ�AP��ʱ
                if (i + 1 >= tryTimes) {
                    return TYERR_TIMEOUT;
                }
                break;
            }
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UISetUpApLink
// ���ܣ�����AP����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UISetUpApLink(unsigned char apId, char *apName, unsigned char *pass, unsigned char tryTimes) {
    unsigned char i = 0;
    unsigned long startTime = 0;
    char disp[128] = {0};
    int apSta = 0;

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    // AP��������ֱ�ӷ���
    if (Lib_WifiGetApStatus() == STA_TCP_CONNECTED) {
        return TY_OK;
    }

    // ���Զ������
    for (i = 0; i < tryTimes; i++) {
        if (apName != NULL && pass != NULL) {
            Lib_WifiConnectAp((unsigned char *)"Infra", (unsigned char *)"WPA", (unsigned char *)"NONE", apName, pass);
        }

        startTime = Lib_SysGetTimer();
        sprintf(disp, "%s_%d %s...[%d]", TIP_WIFI, apId, TIP_ON, i + 1);
        UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, disp);
        while (1) {
            // ��ȡAP״̬
            apSta = Lib_WifiGetApStatus();
            if (apSta == STA_TCP_CONNECTED) {
                // ���ӳɹ�
                return TY_OK;
            }

            // �����˳�
            if (KB_CANCEL == KbReadKey()) {
                return TY_ERR;
            }

            if (IS_TIME_OUT(startTime, WIFI_SET_NET_TIMEOUT)) {
                // ���һ�γ�������AP��ʱ
                if (i + 1 >= tryTimes) {
                    return TYERR_TIMEOUT;
                }
                break;
            }
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineWifiApLinkTest
// ���ܣ�AP��������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIOnlineWifiApLinkTest(char *testTitle, unsigned char apId, unsigned long testTimes) {
    unsigned short failCnt = 0;
    unsigned short passCnt = 0;
    unsigned long passRate = 0;
    unsigned long i = 0;
    unsigned long connectTime = 65006;
    unsigned long disConnectTime = 65006;
    char *tipInfo = NULL;

    if (testTimes <= 0) {
        return TY_OK;
    }

    // ��һ�ν����ȶ���AP
    UICloseApLink(apId, 1);

    for (i = 0; i < testTimes; i++) {
        // Ĭ��ָ��ʧ��
        tipInfo = TIP_ECHO_FAIL;

        // AP��������
        connectTime = Lib_SysGetTimer();
        // ����APʧ��
        if (TY_OK != UISetUpApLink(apId, NULL, NULL, 1)) {
            failCnt++;
            connectTime = 65006;
            goto SaveResult;
        }

        connectTime = Lib_SysGetTimer() - connectTime;
        if (connectTime > 65000) {
            connectTime = 65004;
        }

        // �Ͽ�AP
        disConnectTime = Lib_SysGetTimer();
        // �Ͽ�APʧ��
        if (TY_OK != UICloseApLink(apId, 1)) {
            failCnt++;
            disConnectTime = 65006;
            goto SaveResult;
        }
        disConnectTime = Lib_SysGetTimer() - disConnectTime;
        if (disConnectTime > 65000) {
            disConnectTime = 65004;
        }

        passCnt++;
        tipInfo = TIP_ECHO_SUCC;

    SaveResult:
        UIOnlineResultDisplay(testTitle, tipInfo, i + 1, testTimes, 0, passCnt, failCnt);
        // AP���ӵ�ʱ���AP�Ͽ���ʱ��
        unsigned char result[4] = {0};
        memcpy(result + 0, &connectTime, 2);
        memcpy(result + 2, &disConnectTime, 2);
        SaveWifiTestRecord(result, sizeof(result));

        if (UI_INPUT_CANCEL == UIWaitKey(500, 1)) {
            return TY_ERR;
        }
    }

    passRate = passCnt;
    passRate *= 10000;
    passRate /= testTimes;

    UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d.%d%%", TIP_PASS, passRate / 100, passRate % 100);
    UITextAlign(ALIGN_L, 6, DISP_MODE_NORMAL, TIP_ANY_TO_END_TEST);

    UIWaitKey(1000, 1);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineWifiTest
// ���ܣ�WIFI��AP����
// ������
//       0 AP��������
//       1 TCP�����ӻ������
//       2 TCP�����ӻ������
//       3 TCP�����������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIOnlineWifiTest(char *testTitle, unsigned char apId, unsigned long testTimes, unsigned char ucMode) {
    short sRC = TY_OK;
    unsigned char result[16] = {0};
    unsigned char ucOpenNetEn = 0;
    unsigned short usBytesLen = 0;
    unsigned short usPassCnt = 0;
    unsigned short usFailCnt = 0;
    unsigned long ulPassRate = 0;
    unsigned long ulStartTime = 0;
    unsigned long ulEndTime = 0;
    unsigned long i = 0;
    char acDisplayBuff[32] = {0};
    STApTestInfo stApInfo = {0};

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    if (ucMode > 3) {
        return TYERR_PARAMETER;
    }

    if (testTimes <= 0) {
        return TY_OK;
    }

    // ����ʾ��ǰ������ı���ҳ��
    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, testTitle);

    // AP����ģʽ��������
    if (ucMode == 0) {
        UIOnlineWifiApLinkTest(testTitle, apId, testTimes);
        return TY_OK;
    }

    // ѭ������testTimes��
    for (i = 0; i < testTimes; i++) {
        memset(&stApInfo, 0xFF, sizeof(stApInfo));
        stApInfo.connTime = 65001;
        stApInfo.sendTime = 65001;
        stApInfo.recvTime = 65001;
        stApInfo.totalTime = Lib_SysGetTimer();
        usBytesLen = i % 1800 + 1;

        ulStartTime = Lib_SysGetTimer();
        // ����ģ��ʹ��
        if (ucMode == 3) {
            sRC = UIWireNetReset(NET_MAX_INIT_TIME);
            if (sRC == TY_ERR) {
                // ��ʼ��ʧ��
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_RESTART_FAIL, strlen(TIP_RESTART_FAIL));
                usFailCnt++;
                TRACE_LOG("Reset err");
                stApInfo.totalTime = 65001;
                sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
                goto DISPLAY;
            }
            if (sRC == TYERR_TIMEOUT) {
                // ��ʼ��ʧ��
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_INIT_FAIL, strlen(TIP_INIT_FAIL));
                usFailCnt++;
                TRACE_LOG("Reset timeout\r\n");
                stApInfo.totalTime = 65001;
                sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
                goto DISPLAY;
            }
        }

        // ����δ����
        if (ucOpenNetEn == 0) {
            // ��������
            SetServerOpt(SERVER_OPT_POSP_MAIN);
            sRC = UIWireNetTcpLink(NET_MAX_TCPLINK_TIME);
            if (sRC != TY_OK) {
                stApInfo.connTime = 65001;
                // ��������ʧ��
                memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
                memcpy(acDisplayBuff, TIP_CONNECT_FAIL, strlen(TIP_CONNECT_FAIL));
                ucOpenNetEn = 0;
                usFailCnt++;
                TRACE_LOG("Connection Fail\r\n");
                sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
                stApInfo.totalTime = 65001;
                goto DISPLAY;
            }
            ucOpenNetEn = 1;  // ����������
        }
        ulEndTime = Lib_SysGetTimer();
        stApInfo.connTime = ulEndTime - ulStartTime;
        if (stApInfo.connTime > 65000) {
            stApInfo.connTime = 65004;
        }

        // ������Ҫ���͵Ŀ�ѡ�ֽڳ��Ȼ�ȡ���Ͱ�
        OnlineGetSendPack(usBytesLen, &s_sendPack);
        ulStartTime = Lib_SysGetTimer();
        sRC = UIWireNetTcpTx(s_sendPack.data, s_sendPack.len, NET_MAX_TX_TIME);
        ulEndTime = Lib_SysGetTimer();
        if (sRC != TY_OK) {
            stApInfo.sendTime = 65001;
            // ���緢��ʧ��
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            memcpy(acDisplayBuff, TIP_SEND_FAIL, strlen(TIP_SEND_FAIL));
            ucOpenNetEn = 0;
            usFailCnt++;
            TRACE_LOG("Send Fail");
            stApInfo.totalTime = 65001;
            sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
            goto DISPLAY;
        }
        stApInfo.sendTime = ulEndTime - ulStartTime;
        if (stApInfo.sendTime > 65000) {
            stApInfo.sendTime = 65004;
        }

        // ���ý��յ���󳤶�
        s_recvPack.len = TEST_PACK_MAX_SIZE;
        ulStartTime = Lib_SysGetTimer();
        sRC = UIWireNetTcpRx(s_recvPack.data, &s_recvPack.len, NET_MAX_RX_TIME, 0);
        ulEndTime = Lib_SysGetTimer();
        if (sRC != TY_OK) {
            stApInfo.recvTime = 65001;
            // �������ʧ��
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            memcpy(acDisplayBuff, TIP_RECV_FAIL, strlen(TIP_RECV_FAIL));
            usFailCnt++;
            ucOpenNetEn = 0;
            TRACE_LOG("Recv Fail\r\n");
            stApInfo.totalTime = 65002;
            sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
            goto DISPLAY;
        }
        stApInfo.recvTime = ulEndTime - ulStartTime;
        if (stApInfo.recvTime > 65000) {
            stApInfo.recvTime = 65004;
        }

        // �ȽϷ��ͺͽ��յĽ��ʧ��
        if ((s_sendPack.len != s_recvPack.len) || (0 != memcmp(s_sendPack.data, s_recvPack.data, usBytesLen))) {
            stApInfo.recvTime = 65004;
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            memcpy(acDisplayBuff, TIP_ECHO_FAIL, strlen(TIP_ECHO_FAIL));
            usFailCnt++;
            stApInfo.totalTime = 65002;
            sprintf(acDisplayBuff, "%s", TIP_ECHO_FAIL);
            goto DISPLAY;
        }

        memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
        memcpy(acDisplayBuff, TIP_ECHO_SUCC, strlen(TIP_ECHO_SUCC));

        usPassCnt++;

        // TCP�ǳ�����
        if (ucMode != 2) {
            UIWireNetClose();
            ucOpenNetEn = 0;
        }

        // ������ʱ��
        stApInfo.totalTime = Lib_SysGetTimer() - stApInfo.totalTime;
        if (stApInfo.totalTime > 65000) {
            stApInfo.totalTime = 65004;
        }

    DISPLAY:
        UIOnlineResultDisplay(testTitle, acDisplayBuff, i + 1, testTimes, usBytesLen, usPassCnt, usFailCnt);

        // ��¼���Խ��
        if (ucMode == 1 || ucMode == 2) {
            memcpy(result + 0, &stApInfo.connTime, 2);
            memcpy(result + 2, &stApInfo.sendTime, 2);
            memcpy(result + 4, &stApInfo.recvTime, 2);
            memcpy(result + 6, &stApInfo.totalTime, 2);
            SaveWifiTestRecord(result, 8);
            // FUN_IN;

            // TRACEBUF(result, 8);
        } else if (ucMode == 3) {
            // ��������ֻ������ʱ��
            memcpy(result + 0, &stApInfo.totalTime, 2);
            SaveWifiTestRecord(result, 2);
            // FUN_IN;
            // TRACEBUF(result, 2);
        }

        sRC = UIWaitKey(500, 1);
        if (sRC == UI_INPUT_CANCEL) {
            UIWireNetClose();
            return sRC;
        }
    }

    ulPassRate = usPassCnt;
    ulPassRate *= 10000;
    ulPassRate /= testTimes;

    UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d.%d%%", TIP_PASS, ulPassRate / 100, ulPassRate % 100);
    UITextAlign(ALIGN_L, 6, DISP_MODE_NORMAL, TIP_ANY_TO_END_TEST);
    UIWireNetClose();

    UIWaitKey(1000, 1);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineCombinationAPTest
// ���ܣ�AP�������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIOnlineCombinationAPTest(int timeout) {
    unsigned char TEST_PATA_NUMS[4] = {4, 4, 1, 2};
    unsigned short disConnectTimes = 0;    // ��������
    unsigned short noDisConnectTimes = 0;  // ����������
    unsigned short restartTimes = 0;
    unsigned short apTestTimes = 0;
    unsigned short startApId = 0;
    unsigned short endApId = 0;
    unsigned short curApId = 0;
    unsigned long testTimes[4] = {0};
    char apName[128] = {0};
    char apPass[64] = {0};
    short ret = 0;

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    // ���ö������Դ���
    UISetTestTimes(TIP_SHORT_LINK, timeout, &disConnectTimes, 0, 2000);
    // ���ò��������Դ���
    UISetTestTimes(TIP_LONG_LINK, timeout, &noDisConnectTimes, 0, 2000);
    // �����������Դ���
    UISetTestTimes(TIP_RESTART_LINK, timeout, &restartTimes, 0, 2000);
    // ����AP�������Դ���
    UISetTestTimes("Ap Test", timeout, &apTestTimes, 0, 200);

    if (Net_GetSocketMode() != NET_MODE_SSL) {
        // ������ʼAp����
        UISetTestTimes("Start Ap ID", timeout, &startApId, 1, 254);
        // ������ֹAP����
        UISetTestTimes("End Ap ID", timeout, &endApId, startApId, MIN(startApId + 24, 254));
    }

    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
    UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, TIP_PLEASE_WAIT);
    Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);

    // ���Դ���
    testTimes[0] = disConnectTimes;
    testTimes[1] = noDisConnectTimes;
    testTimes[2] = restartTimes;
    testTimes[3] = apTestTimes;

    InitWifiTestRecord(startApId, endApId, testTimes, TEST_PATA_NUMS);

    for (curApId = startApId; curApId <= endApId; curApId++) {
        // �Ͽ�AP����
        ret = UICloseApLink(curApId, 5);
        if (TY_OK != ret) {
            // ����ȡ������
            if (ret == TY_ERR) {
                return TY_ERR;
            }
            // ������һ��AP
            continue;
        }

        // ���AP��Ϣ
        Lib_WifiSetInfo(NET_WIFI_CLEAR_AP_INFO, NULL, 0);

        if (Net_GetSocketMode() == NET_MODE_SSL) {
            sprintf(apName, "ZhC_W");
            sprintf(apPass, "12344321");
        } else {
            sprintf(apName, "TY_CS_AP_%d", curApId);
            sprintf(apPass, "999999a%03d", curApId);
        }

        // TCP�������� ��������AP���5��,����ȡ��ֱ���˳�,���Ӳ���������һ��AP
        ret = UISetUpApLink(curApId, apName, (unsigned char *)apPass, 5);
        if (TY_OK != ret) {
            // ����ȡ������
            if (ret == TY_ERR) {
                return TY_ERR;
            }
            // ���Ӳ��ϲ�����һ��AP
            continue;
        }

        // ֻ�п��������ϵĲż�¼��ǰAP���
        WriteFile(TEST_WIFI_AP_RESULT_FILE, 0x400 + curApId - startApId, &curApId, 1);

        // TCP�������� ��Ҫ��4�����ݣ�1.����ʱ�䣻2.����ʱ�䣻3.����ʱ�䣻4.��ʱ��
        UIOnlineWifiTest(TIP_SHORT_LINK, curApId, disConnectTimes, 1);

        // TCP����������
        UIOnlineWifiTest(TIP_LONG_LINK, curApId, noDisConnectTimes, 2);

        // TCP��������
        UIOnlineWifiTest(TIP_RESTART_LINK, curApId, restartTimes, 3);

        // AP��������
        UIOnlineWifiTest("Ap Test", curApId, apTestTimes, 0);
    }

    // �������ģʽ
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIOnlineCombinationTest
// ���ܣ���ϲ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIOnlineCombinationTest(int timeout) {
    // �������ģʽ
    if (NET_MODE_GPRS == GetNetWorkMode()) {
        // GPRS��ϲ���
        return UIOnlineComTestMode(4);
    }

    // WIFI AP����
    return UIOnlineCombinationAPTest(timeout);
}

//-----------------------------------------------------------------------------
// ���ܣ��������
// ������iTimeout�����泬ʱ����λ�����롣ȡֵ��Χ��-1 ~ 655350
// ���أ�
//       >0����ʱ�󷵻أ�
//       ==0���������أ�
//       <0����Զ�ȴ�������ֱ��CANCEL������
// ˵����
//-----------------------------------------------------------------------------
short UIOnlineComTest(int iTimeout) {
#if 0
    short ret = TY_OK;
    unsigned char updateEn = 0;
    unsigned char digInx = 0;
    unsigned char i = 0;
    unsigned char curPageInx = 0;
    unsigned char curTitleCnt = 0;
    unsigned char totalPage = 0;
    unsigned char totalItemCnt = 0;

    const char *apcMenu[] = {
        MENU_SINGLE_ECHO,
        MENU_SHORT_LINK,
        MENU_LONG_LINK,
        MENU_RESTART_LINK,
        MENU_COMBINATION,
    };

    iTimeout = 60000;
    //�õ��Ĳ˵�����������һ������Ϊ�ܵ�ҳ��
    totalItemCnt = sizeof(apcMenu) / sizeof(char *);
    totalPage = (totalItemCnt - 1) / 6 + 1;

    updateEn = 1;

    while(1)
    {
        if(updateEn != 0)
        {
            //����
            Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 30, 320, 210);
            UIText(0, 0, DISP_MODE_NORMAL, MENU_NETWORK_TEST, curPageInx + 1, totalPage);

            //�����ǰҳΪ���һҳ����ǰ���������
            if(curPageInx == totalPage - 1)
            {
                curTitleCnt = totalItemCnt - ((totalPage - 1) * 6);
            }
            else
            {
                curTitleCnt = 6;
            }

            //��ʾ��ǰҳ�����еı���
            for(i = 0; i < curTitleCnt; i++)
            {
                UITextAlign(0, i + 1, DISP_MODE_NORMAL, apcMenu[curPageInx * 6 + i]);
            }

            updateEn = 0;
        }

        ret = UIWaitKey(iTimeout, 1);

        if(ret > '0' && ret <= '6')
        {
            digInx = ret - '0';                               //��ʾѡ�е�����
            digInx += curPageInx * 6;                     //����ɵڶ��ٸ�ѡ��
        }
        else if((ret == UI_INPUT_CANCEL) || (ret == UI_INPUT_TIMEOUT))
        {
            break;
        }
        else if(ret == UI_INPUT_UP)
        {
            curPageInx = ((curPageInx > 0) ? (curPageInx - 1) : (totalPage - 1));
            updateEn = 1;
            continue;
        }
        else if(ret == UI_INPUT_DOWN)
        {
            curPageInx = (curPageInx + 1) % totalPage;
            updateEn = 1;
            continue;
        }
        else
        {
            continue;
        }

        //���в���ģʽ
        ret = UIOnlineComTestTcp(iTimeout, digInx - 1);

        digInx = 0;
        updateEn = 1;
    }

    return ret;
#else
    int timeout = 60000;
    STMenu menuList[] =
        {
            // �����ַ�ǰ�����ַ���Ҫ��Ϊ�˼�����ǰ�����豸
            {MENU_SINGLE_ECHO + 2, UIOnlineComTestMode, 0},
            {MENU_SHORT_LINK + 2, UIOnlineComTestMode, 1},
            {MENU_LONG_LINK + 2, UIOnlineComTestMode, 2},
            {MENU_RESTART_LINK + 2, UIOnlineComTestMode, 3},
            {MENU_COMBINATION + 2, UIOnlineCombinationTest, timeout},
        };

    return UICreatSubMenu(timeout, MENU_ONLINE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
#endif
}

//-----------------------------------------------------------------------------
// ���ƣ�UIConnectionModeSet
// ���ܣ�����ģʽ����
// ������iTimeout:��ʱʱ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIConnectionModeSet(int iTimeout) {
    short ret = 0;
    char *menuName[] =
        {
            MENU_TCP,
            MENU_SSL,
        };

    while (1) {
        ShowUiMenuPackY(MENU_CONNECTION_MODE, menuName, ITEM_OF(menuName), Net_GetSocketMode());

        ret = UIWaitKey(iTimeout, 0);
        switch (ret) {
            case UI_INPUT_CANCEL:
            case UI_INPUT_TIMEOUT:
                return TY_ERR;

            case '1':
                Net_SetSocketMode(NET_MODE_TCP);
                break;
            case '2':
                Net_SetSocketMode(NET_MODE_SSL);
                Lib_SetSslSwitch(0);
                break;

            default:
                return TY_ERR;
        }
    }

    return TY_OK;
}
