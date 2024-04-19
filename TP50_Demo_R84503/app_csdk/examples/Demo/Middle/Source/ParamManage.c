//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ParamManage.c
// ����˵����������������
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "ParamManage.h"

#include "Common.h"
#include "Drv.h"
#include "Idle.h"
#include "LanguageProcess.h"
#include "LibApi.h"
#include "Power.h"
#include "Tms_DL_ZipFileDownload.h"
#include "Tms_LongDisDownload.h"
#include "Tms_Moudle.h"
#include "Tms_Ryx.h"

extern unsigned char g_ucNetMode;

// �ն�������Ϣ�ļ�
#define TEMIMAL_PARAM_FILE "Terminalparam/terminal_param.bin"
// ��������Ϣ�ļ�
#define SERVER_PARAM_FILE "server_param.bin"
// ��ɫ��Ϣ�ļ�
#define COLOR_PARAM_FILE "color_param.bin"
// ������Ϣ�ļ�
#define LANGUAGE_PARAM_FILE "language_param.bin"
// TMS�������ļ�
#define TMS_SERVER_PARAM_FILE "tms_server_param.bin"

// TMS �̼���Ϣ
#define TMS_INFO_PARA "tms_info_para.bin"

ST_TEMINAL_PARAM g_teminal_param = {0};

ST_SERVER_PARAM g_stServerParam = {0};

ST_SERVER_PARAM g_stTmsServerParam = {0};

ST_COLOR_PARAM g_stColorParam = {0};

// Ĭ��ָ��posp��������
static EN_SERVER_OPT g_serverOpt = SERVER_OPT_POSP_MAIN;

//-----------------------------------------------------------------------------
// ���ƣ�WriteParamToFile
// ���ܣ�������Ϣд���ļ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short WriteParamToFile(char *fileName, void *para, int paraSize) {
    // FUN_IN;
    

    int fd = Lib_FileOpen(fileName, LFS_O_RDWR | LFS_O_CREAT);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "fd: %d", fd);
    if (fd < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    int ret = Lib_FileSeek(fd, 0, LFS_SEEK_SET);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    int len = Lib_FileWrite(fd, (unsigned char *)para, paraSize);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "len: %d", len);
    if (len < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    ret = Lib_FileClose(fd);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ReadFileToParam
// ���ܣ���ȡ������Ϣ���ļ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short ReadFileToParam(char *fileName, void *para, int paraSize, short (*initParaCb)(void)) {
    int fd = -1;
    int ret = 0;
    int len = 0;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "fileName: %s", fileName);
    fd = Lib_FileOpen(fileName, LFS_O_RDONLY);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "fd: %d", fd);
    if (fd < 0) {
        ret = TY_ERR;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        if (initParaCb != NULL) {
            ret = initParaCb();
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
        }
        return ret;
    }

    ret = Lib_FileSeek(fd, 0, LFS_SEEK_SET);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    len = Lib_FileRead(fd, (unsigned char *)para, paraSize);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "len: %d", len);
    if (len < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    ret = Lib_FileClose(fd);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalDefaultParam
// ���ܣ�������Ϣд��Ĭ��ֵ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static void TerminalDefaultParam(void) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

    // FUN_IN;
    memcpy(g_teminal_param.aucTerminalNo, "\x31\x32\x33\x34\x35\x36\x37\x38", TERMINAL_NO_SIZE);
    g_teminal_param.ucNetWorkMode = 1;
    g_teminal_param.ucBrightLevel = 5;
    g_ucNetMode = g_teminal_param.ucNetWorkMode;
    memcpy(g_teminal_param.ssid, "whtyzdrj", strlen("whtyzdrj"));
    memcpy(g_teminal_param.pass, "whtyzdrj1234", strlen("whtyzdrj1234"));
    g_teminal_param.beep_en = 1;
    g_teminal_param.timeZone = 32;  // Ĭ�϶�8����
    memcpy(g_teminal_param.ntpDomain, NTP_SERVER_DOMAIN, strlen(NTP_SERVER_DOMAIN));
    g_teminal_param.timeSyncSwitch = 0;  // Ĭ�Ϲر��Զ�ͬ������
    g_teminal_param.SyncInterHour = 7;   // Ĭ��һ��ͬ��һ��
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalParamSetDefaultParam
// ���ܣ�������Ϣд��Ĭ��ֵ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TerminalParamSetDefaultParam(void) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
    TerminalDefaultParam();
    return WriteParamToFile(TEMIMAL_PARAM_FILE, &g_teminal_param, sizeof(g_teminal_param));
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalParamInit
// ���ܣ��ն˲�����Ϣ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TerminalParamInit(void) {
    // FUN_IN;
    if (Lib_FileMkdir(TEMIMAL_PARAM_FILE, 0) < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        return TY_ERR;
    }

    int curFileSize = Lib_FileSize(TEMIMAL_PARAM_FILE);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "curFileSize: %d", curFileSize);
    if (curFileSize != sizeof(g_teminal_param)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
        if (curFileSize <= 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
            return TerminalParamSetDefaultParam();
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

        TerminalDefaultParam();
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

        if (TY_OK != ReadFileToParam(TEMIMAL_PARAM_FILE, &g_teminal_param, curFileSize, NULL)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
            return TerminalParamSetDefaultParam();
        }
        Lib_FileRemove(TEMIMAL_PARAM_FILE);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

        g_ucNetMode = g_teminal_param.ucNetWorkMode;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

        return WriteParamToFile(TEMIMAL_PARAM_FILE, &g_teminal_param, sizeof(g_teminal_param));
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");

    int ret = ReadFileToParam(TEMIMAL_PARAM_FILE, &g_teminal_param, sizeof(g_teminal_param), TerminalParamSetDefaultParam);
    g_ucNetMode = g_teminal_param.ucNetWorkMode;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ret: %d", ret);
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalParamGet
// ���ܣ������ն˲�����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TerminalParamSet(unsigned char ucParamId, void *para, unsigned char ucParamLen) {
    unsigned char *pucParam = (unsigned char *)para;
    int temp = 0;

    if (pucParam == NULL || ucParamLen <= 0)
        return TY_ERR;

    // FUN_IN;

    switch (ucParamId) {
        case TERMINAL_NO_BIT:
            memset(g_teminal_param.aucTerminalNo, 0, TERMINAL_NO_SIZE);
            if (ucParamLen > TERMINAL_NO_SIZE)
                ucParamLen = TERMINAL_NO_SIZE;
            memcpy(g_teminal_param.aucTerminalNo, pucParam, ucParamLen);
            break;
        case NET_WORK_MODE_BIT:
            g_teminal_param.ucNetWorkMode = pucParam[0];
            // TRACE("TerminalParamSet net:%d", g_teminal_param.ucNetWorkMode);
            break;
        case BRIGHT_LEVEL_BIT:
            g_teminal_param.ucBrightLevel = pucParam[0];
            // TRACE("TerminalParamSet Bright level:%d", g_teminal_param.ucBrightLevel);
            break;
        case BEEP_BIT:
            g_teminal_param.beep_en = *pucParam;
            break;
        case WIFI_SSID_BIT:
            memcpy(g_teminal_param.ssid, pucParam, ucParamLen);
            g_teminal_param.ssid[ucParamLen] = 0;
            break;
        case WIFI_PASS_BIT:
            memcpy(g_teminal_param.pass, pucParam, ucParamLen);
            g_teminal_param.pass[ucParamLen] = 0;
            break;
        case TIME_ZONE_BIT:
            temp = *(int *)para;
            if (temp < TIME_ZONE_MIN || temp > TIME_ZONE_MAX || ucParamLen != sizeof(int)) {
                return TYERR_PARAMETER;
            }
            g_teminal_param.timeZone = temp;
            Lib_SetInfo(E_TIME_ZONE, &g_teminal_param.timeZone, sizeof(g_teminal_param.timeZone));
            break;
        case NTP_SERVER_BIT:
            if (ucParamLen > NETWORK_ADDR_SIZE) {
                return TYERR_OUT_OF_MEMORY;
            }
            memcpy(g_teminal_param.ntpDomain, pucParam, ucParamLen);
            g_teminal_param.ntpDomain[ucParamLen] = 0;
            break;
        case NTP_SYNC_SWITCH_BIT:
            g_teminal_param.timeSyncSwitch = *pucParam;
            break;
        case NTP_SYNC_INTER_BIT:
            if (*pucParam < NTP_SYNC_INTER_HOUR_MIN || *pucParam > NTP_SYNC_INTER_HOUR_MAX || ucParamLen != sizeof(unsigned char)) {
                return TYERR_PARAMETER;
            }
            g_teminal_param.SyncInterHour = *pucParam;
            break;
        case TMS_APP_VER_BIT:
            if (ucParamLen > TMS_APP_VER_SIZE) {
                ucParamLen = TMS_APP_VER_SIZE;
            }
            return WriteTmsFile(ID_TMS_VER_RECORD, GET_STRUCT_OFFSET(ST_TMS_VER_RECORD, newAppVer), pucParam, ucParamLen);
            break;
        case TMS_PARA_VER_BIT:
            if (ucParamLen > TMS_PARA_VER_SIZE) {
                ucParamLen = TMS_PARA_VER_SIZE;
            }
            return WriteTmsFile(ID_TMS_VER_RECORD, GET_STRUCT_OFFSET(ST_TMS_VER_RECORD, newParaVer), pucParam, ucParamLen);
            break;
        default:
            return TY_ERR;
    }

    return WriteParamToFile(TEMIMAL_PARAM_FILE, &g_teminal_param, sizeof(g_teminal_param));
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalParamGet
// ���ܣ���ȡ������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short TerminalParamGet(unsigned char ucParamId, void *para, unsigned char *pucParamLen) {
    unsigned char *pucParam = (unsigned char *)para;

    if (para == NULL || pucParamLen == NULL)
        return TY_ERR;

    switch (ucParamId) {
        case TERMINAL_NO_BIT:
            memcpy(pucParam, g_teminal_param.aucTerminalNo, TERMINAL_NO_SIZE);
            *pucParamLen = TERMINAL_NO_SIZE;
            break;
        case NET_WORK_MODE_BIT:
            pucParam[0] = g_teminal_param.ucNetWorkMode;
            *pucParamLen = 1;
            break;
        case BRIGHT_LEVEL_BIT:
            pucParam[0] = g_teminal_param.ucBrightLevel;
            *pucParamLen = 1;
            break;
        case BEEP_BIT:
            *pucParam = g_teminal_param.beep_en;
            *pucParamLen = 1;
            break;
        case WIFI_SSID_BIT:
            *pucParamLen = strlen((char *)g_teminal_param.ssid);
            memcpy(pucParam, g_teminal_param.ssid, *pucParamLen);
            break;
        case WIFI_PASS_BIT:
            *pucParamLen = strlen((char *)g_teminal_param.pass);
            memcpy(pucParam, g_teminal_param.pass, *pucParamLen);
            break;
        case TIME_ZONE_BIT:
            *pucParamLen = sizeof(g_teminal_param.timeZone);
            *(int *)para = g_teminal_param.timeZone;
            break;
        case NTP_SERVER_BIT:
            *pucParamLen = strlen((char *)g_teminal_param.ntpDomain) + 1;
            memcpy(pucParam, g_teminal_param.ntpDomain, *pucParamLen);
            break;
        case NTP_SYNC_SWITCH_BIT:
            *pucParam = g_teminal_param.timeSyncSwitch;
            *pucParamLen = 1;
            break;
        case NTP_SYNC_INTER_BIT:
            *pucParam = g_teminal_param.SyncInterHour;
            *pucParamLen = 1;
            break;
        case TMS_APP_VER_BIT:
            *pucParamLen = sizeof(TMS_APP_VER_SIZE);
            return ReadTmsFile(ID_TMS_VER_RECORD, GET_STRUCT_OFFSET(ST_TMS_VER_RECORD, newAppVer), pucParam, *pucParamLen);
            break;
        case TMS_PARA_VER_BIT:
            *pucParamLen = sizeof(TMS_PARA_VER_SIZE);
            return ReadTmsFile(ID_TMS_VER_RECORD, GET_STRUCT_OFFSET(ST_TMS_VER_RECORD, newParaVer), pucParam, *pucParamLen);
            break;
        default:
            return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamSetDefaultParam
// ���ܣ�������������ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short ServerParamSetDefaultParam(void) {
    // Ĭ��ʹ��IP����
    g_stServerParam.ucUseDomainNameEn = '0';

    memcpy(g_stServerParam.aucIP1, HOST1_IP, strlen(HOST1_IP));
    memcpy(g_stServerParam.aucPort1, HOST1_PORT, strlen(HOST1_PORT));

    memcpy(g_stServerParam.aucIP2, HOST2_IP, strlen(HOST2_IP));
    memcpy(g_stServerParam.aucPort2, HOST2_PORT, strlen(HOST2_PORT));

    memcpy(g_stServerParam.aucDomain1, NET_NAME_POSP, strlen(NET_NAME_POSP));
    memcpy(g_stServerParam.aucDomainPort1, NET_NAME_POSP_PORT, strlen(NET_NAME_POSP_PORT));

    memcpy(g_stServerParam.aucDomain2, NET_NAME_POSP_2, strlen(NET_NAME_POSP_2));
    memcpy(g_stServerParam.aucDomainPort2, NET_NAME_POSP_PORT_2, strlen(NET_NAME_POSP_PORT_2));

    return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamInit
// ���ܣ�������������Ϣ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short ServerParamInit(void) {
    int curFileSize = Lib_FileSize(SERVER_PARAM_FILE);
    if (curFileSize != sizeof(g_stServerParam)) {
        if (curFileSize <= 0) {
            return ServerParamSetDefaultParam();
        }
        if (TY_OK != ReadFileToParam(SERVER_PARAM_FILE, &g_stServerParam, curFileSize, NULL)) {
            return ServerParamSetDefaultParam();
        }
        Lib_FileRemove(SERVER_PARAM_FILE);
        return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
    }

    return ReadFileToParam(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam), ServerParamSetDefaultParam);
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsServerParamSetDefaultParam
// ���ܣ�������������ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsServerParamSetDefaultParam(void) {
    // Ĭ��ʹ��IP����
    g_stTmsServerParam.ucUseDomainNameEn = '1';

    memcpy(g_stTmsServerParam.aucIP1, TMS_HOST1_IP, strlen(TMS_HOST1_IP));
    memcpy(g_stTmsServerParam.aucPort1, TMS_HOST1_PORT, strlen(TMS_HOST1_PORT));

    memcpy(g_stTmsServerParam.aucIP2, TMS_HOST2_IP, strlen(TMS_HOST2_IP));
    memcpy(g_stTmsServerParam.aucPort2, TMS_HOST2_PORT, strlen(TMS_HOST2_PORT));

    memcpy(g_stTmsServerParam.aucDomain1, TMS_NET_NAME_POSP, strlen(TMS_NET_NAME_POSP));
    memcpy(g_stTmsServerParam.aucDomainPort1, TMS_NET_NAME_POSP_PORT, strlen(TMS_NET_NAME_POSP_PORT));

    memcpy(g_stTmsServerParam.aucDomain2, TMS_NET_NAME_POSP_2, strlen(TMS_NET_NAME_POSP_2));
    memcpy(g_stTmsServerParam.aucDomainPort2, TMS_NET_NAME_POSP_PORT_2, strlen(TMS_NET_NAME_POSP_PORT_2));

    return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsServerParamInit
// ���ܣ�TMS������������Ϣ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short TmsServerParamInit(void) {
    int curFileSize = Lib_FileSize(TMS_SERVER_PARAM_FILE);
    // �ṹ���С�б��
    if (curFileSize != sizeof(g_stTmsServerParam)) {
        Lib_FileRemove(TMS_SERVER_PARAM_FILE);
        return TmsServerParamSetDefaultParam();
    }
    return ReadFileToParam(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam), TmsServerParamSetDefaultParam);
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamGet
// ���ܣ������ն˲�����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short ServerParamSet(unsigned char ucParamId, unsigned char *pucParam, unsigned char ucParamLen) {
    ST_MODULE_SERVER_PARAM stTmsModuleServerPara = {0};

    if (pucParam == NULL || ucParamLen <= 0)
        return TY_ERR;

    // FUN_IN;

    switch (ucParamId) {
        case POSP_SERVER_MODE_BIT:
            g_stServerParam.ucUseDomainNameEn = pucParam[0];
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case NET_NAME_POSP_BIT:  // ����
            memset(g_stServerParam.aucDomain1, 0, sizeof(g_stServerParam.aucDomain1));
            if (ucParamLen > sizeof(g_stServerParam.aucDomain1)) {
                ucParamLen = sizeof(g_stServerParam.aucDomain1);
            }
            memcpy(g_stServerParam.aucDomain1, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case NET_NAME_POSP_PORT_BIT:  // �����˿�
            memset(g_stServerParam.aucDomainPort1, 0, sizeof(g_stServerParam.aucDomainPort1));
            if (ucParamLen > sizeof(g_stServerParam.aucDomainPort1)) {
                ucParamLen = sizeof(g_stServerParam.aucDomainPort1);
            }
            memcpy(g_stServerParam.aucDomainPort1, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case NET_NAME_POSP_2_BIT:
            memset(g_stServerParam.aucDomain2, 0, sizeof(g_stServerParam.aucDomain2));
            if (ucParamLen > sizeof(g_stServerParam.aucDomain2)) {
                ucParamLen = sizeof(g_stServerParam.aucDomain2);
            }
            memcpy(g_stServerParam.aucDomain2, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case NET_NAME_POSP_PORT_2_BIT:
            memset(g_stServerParam.aucDomainPort2, 0, sizeof(g_stServerParam.aucDomainPort2));
            if (ucParamLen > sizeof(g_stServerParam.aucDomainPort2)) {
                ucParamLen = sizeof(g_stServerParam.aucDomainPort2);
            }
            memcpy(g_stServerParam.aucDomainPort2, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));

        case HOST1IP_BIT:
            memset(g_stServerParam.aucIP1, 0, sizeof(g_stServerParam.aucIP1));
            if (ucParamLen > sizeof(g_stServerParam.aucIP1)) {
                ucParamLen = sizeof(g_stServerParam.aucIP1);
            }
            memcpy(g_stServerParam.aucIP1, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case HOST1PORT_BIT:
            memset(g_stServerParam.aucPort1, 0, sizeof(g_stServerParam.aucPort1));
            if (ucParamLen > sizeof(g_stServerParam.aucPort1)) {
                ucParamLen = sizeof(g_stServerParam.aucPort1);
            }
            memcpy(g_stServerParam.aucPort1, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case HOST2IP_BIT:
            memset(g_stServerParam.aucIP2, 0, sizeof(g_stServerParam.aucIP2));
            if (ucParamLen > sizeof(g_stServerParam.aucIP2)) {
                ucParamLen = sizeof(g_stServerParam.aucIP2);
            }
            memcpy(g_stServerParam.aucIP2, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));
        case HOST2PORT_BIT:
            memset(g_stServerParam.aucPort2, 0, sizeof(g_stServerParam.aucPort2));
            if (ucParamLen > sizeof(g_stServerParam.aucPort2)) {
                ucParamLen = sizeof(g_stServerParam.aucPort2);
            }
            memcpy(g_stServerParam.aucPort2, pucParam, ucParamLen);
            return WriteParamToFile(SERVER_PARAM_FILE, &g_stServerParam, sizeof(g_stServerParam));

        // TMS����������
        case TMS_SERVER_MODE_BIT:
            g_stTmsServerParam.ucUseDomainNameEn = pucParam[0];
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case NET_NAME_TMS_BIT:  // ����
            memset(g_stTmsServerParam.aucDomain1, 0, sizeof(g_stTmsServerParam.aucDomain1));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucDomain1)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucDomain1);
            }
            memcpy(g_stTmsServerParam.aucDomain1, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case NET_NAME_TMS_PORT_BIT:  // �����˿�
            memset(g_stTmsServerParam.aucDomainPort1, 0, sizeof(g_stTmsServerParam.aucDomainPort1));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucDomainPort1)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucDomainPort1);
            }
            memcpy(g_stTmsServerParam.aucDomainPort1, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case NET_NAME_TMS_2_BIT:
            memset(g_stTmsServerParam.aucDomain2, 0, sizeof(g_stTmsServerParam.aucDomain2));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucDomain2)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucDomain2);
            }
            memcpy(g_stTmsServerParam.aucDomain2, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case NET_NAME_TMS_PORT_2_BIT:
            memset(g_stTmsServerParam.aucDomainPort2, 0, sizeof(g_stTmsServerParam.aucDomainPort2));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucDomainPort2)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucDomainPort2);
            }
            memcpy(g_stTmsServerParam.aucDomainPort2, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));

        case TMS1IP_BIT:
            memset(g_stTmsServerParam.aucIP1, 0, sizeof(g_stTmsServerParam.aucIP1));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucIP1)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucIP1);
            }
            memcpy(g_stTmsServerParam.aucIP1, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case TMS1PORT_BIT:
            memset(g_stTmsServerParam.aucPort1, 0, sizeof(g_stTmsServerParam.aucPort1));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucPort1)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucPort1);
            }
            memcpy(g_stTmsServerParam.aucPort1, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case TMS2IP_BIT:
            memset(g_stTmsServerParam.aucIP2, 0, sizeof(g_stTmsServerParam.aucIP2));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucIP2)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucIP2);
            }
            memcpy(g_stTmsServerParam.aucIP2, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));
        case TMS2PORT_BIT:
            memset(g_stTmsServerParam.aucPort2, 0, sizeof(g_stTmsServerParam.aucPort2));
            if (ucParamLen > sizeof(g_stTmsServerParam.aucPort2)) {
                ucParamLen = sizeof(g_stTmsServerParam.aucPort2);
            }
            memcpy(g_stTmsServerParam.aucPort2, pucParam, ucParamLen);
            return WriteParamToFile(TMS_SERVER_PARAM_FILE, &g_stTmsServerParam, sizeof(g_stTmsServerParam));

        // NTP �������Ĳ���
        case NTP_SERVER_BIT:
            return TerminalParamSet(ucParamId, pucParam, ucParamLen);

        case NET_NAME_MODULE_BIT:
            if (ucParamLen > NETWORK_ADDR_SIZE) {
                ucParamLen = NETWORK_ADDR_SIZE;
            }
            memcpy(stTmsModuleServerPara.aucDomain1, pucParam, ucParamLen);
            return WriteTmsFile(ID_TMS_MODULE_SREVER_INFO, GET_STRUCT_OFFSET(ST_MODULE_SERVER_PARAM, aucDomain1), stTmsModuleServerPara.aucDomain1, NETWORK_ADDR_SIZE);
        case NET_NAME_MODULE_PORT_BIT:
            if (ucParamLen > NETWORK_PORT_SIZE + 1) {
                ucParamLen = NETWORK_PORT_SIZE + 1;
            }
            memcpy(stTmsModuleServerPara.aucDomainPort1, pucParam, ucParamLen);
            return WriteTmsFile(ID_TMS_MODULE_SREVER_INFO, GET_STRUCT_OFFSET(ST_MODULE_SERVER_PARAM, aucDomainPort1), stTmsModuleServerPara.aucDomainPort1, NETWORK_PORT_SIZE + 1);
        default:
            return TY_ERR;
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamGet
// ���ܣ���ȡ������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short ServerParamGet(unsigned char ucParamId, unsigned char *pucParam, unsigned char *pucParamLen) {
    if (pucParam == NULL || pucParamLen == NULL)
        return TY_ERR;

    switch (ucParamId) {
        case POSP_SERVER_MODE_BIT:
            *pucParam = g_stServerParam.ucUseDomainNameEn;
            *pucParamLen = 1;
            break;
        case NET_NAME_POSP_BIT:
            memcpy(pucParam, g_stServerParam.aucDomain1, sizeof(g_stServerParam.aucDomain1));
            *pucParamLen = sizeof(g_stServerParam.aucDomain1);
            break;
        case NET_NAME_POSP_PORT_BIT:
            memcpy(pucParam, g_stServerParam.aucDomainPort1, sizeof(g_stServerParam.aucDomainPort1));
            *pucParamLen = sizeof(g_stServerParam.aucDomainPort1);
            break;
        case NET_NAME_POSP_2_BIT:
            memcpy(pucParam, g_stServerParam.aucDomain2, sizeof(g_stServerParam.aucDomain2));
            *pucParamLen = sizeof(g_stServerParam.aucDomain2);
            break;
        case NET_NAME_POSP_PORT_2_BIT:
            memcpy(pucParam, g_stServerParam.aucDomainPort2, sizeof(g_stServerParam.aucDomainPort2));
            *pucParamLen = sizeof(g_stServerParam.aucDomainPort2);
            break;
        case HOST1IP_BIT:
            memcpy(pucParam, g_stServerParam.aucIP1, sizeof(g_stServerParam.aucIP1));
            *pucParamLen = sizeof(g_stServerParam.aucIP1);
            break;
        case HOST1PORT_BIT:
            memcpy(pucParam, g_stServerParam.aucPort1, sizeof(g_stServerParam.aucPort1));
            *pucParamLen = sizeof(g_stServerParam.aucPort1);
            break;
        case HOST2IP_BIT:
            memcpy(pucParam, g_stServerParam.aucIP2, sizeof(g_stServerParam.aucIP2));
            *pucParamLen = sizeof(g_stServerParam.aucIP2);
            break;
        case HOST2PORT_BIT:
            memcpy(pucParam, g_stServerParam.aucPort2, sizeof(g_stServerParam.aucPort2));
            *pucParamLen = sizeof(g_stServerParam.aucPort2);
            break;

        // TMS�������Ĳ���
        case TMS_SERVER_MODE_BIT:
            *pucParam = g_stTmsServerParam.ucUseDomainNameEn;
            *pucParamLen = 1;
            break;
        case NET_NAME_TMS_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucDomain1, sizeof(g_stTmsServerParam.aucDomain1));
            *pucParamLen = sizeof(g_stTmsServerParam.aucDomain1);
            break;
        case NET_NAME_TMS_PORT_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucDomainPort1, sizeof(g_stTmsServerParam.aucDomainPort1));
            *pucParamLen = sizeof(g_stTmsServerParam.aucDomainPort1);
            break;
        case NET_NAME_TMS_2_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucDomain2, sizeof(g_stTmsServerParam.aucDomain2));
            *pucParamLen = sizeof(g_stTmsServerParam.aucDomain2);
            break;
        case NET_NAME_TMS_PORT_2_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucDomainPort2, sizeof(g_stTmsServerParam.aucDomainPort2));
            *pucParamLen = sizeof(g_stTmsServerParam.aucDomainPort2);
            break;
        case TMS1IP_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucIP1, sizeof(g_stTmsServerParam.aucIP1));
            *pucParamLen = sizeof(g_stTmsServerParam.aucIP1);
            break;
        case TMS1PORT_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucPort1, sizeof(g_stTmsServerParam.aucPort1));
            *pucParamLen = sizeof(g_stTmsServerParam.aucPort1);
            break;
        case TMS2IP_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucIP2, sizeof(g_stTmsServerParam.aucIP2));
            *pucParamLen = sizeof(g_stTmsServerParam.aucIP2);
            break;
        case TMS2PORT_BIT:
            memcpy(pucParam, g_stTmsServerParam.aucPort2, sizeof(g_stTmsServerParam.aucPort2));
            *pucParamLen = sizeof(g_stTmsServerParam.aucPort2);
            break;

        // NTP �������Ĳ���
        case NTP_SERVER_BIT:
            return TerminalParamGet(ucParamId, pucParam, pucParamLen);

        case NET_NAME_MODULE_BIT:
            if (TY_OK != ReadTmsFile(ID_TMS_MODULE_SREVER_INFO, GET_STRUCT_OFFSET(ST_MODULE_SERVER_PARAM, aucDomain1), pucParam, NETWORK_ADDR_SIZE)) {
                return TY_ERR;
            }
            *pucParamLen = NETWORK_ADDR_SIZE;
            break;

        case NET_NAME_MODULE_PORT_BIT:
            if (TY_OK != ReadTmsFile(ID_TMS_MODULE_SREVER_INFO, GET_STRUCT_OFFSET(ST_MODULE_SERVER_PARAM, aucDomainPort1), pucParam, NETWORK_PORT_SIZE + 1)) {
                return TY_ERR;
            }
            *pucParamLen = NETWORK_PORT_SIZE + 1;
            break;

        default:
            return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�TerminalParamSetDefaultParam
// ���ܣ�������Ϣд��Ĭ��ֵ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short ColorParamSetDefaultParam(void) {
    // FUN_IN;

    g_stColorParam.mainForeColor = BACK565_BLUE;
    g_stColorParam.mainBackColor = RGB565_WHITE;

    g_stColorParam.menu1ForeColor = RGB565_WHITE;
    g_stColorParam.menu1BackColor = BACK565_BLUE;

    g_stColorParam.menu2ForeColor = RGB_USER_BLACK;
    g_stColorParam.menu2BackColor = RGB_USER_LIGHT_GREY;

    g_stColorParam.tipsForeColor = BACK565_BLUE;
    g_stColorParam.tipsBackColor = RGB565_WHITE;

    return WriteParamToFile(COLOR_PARAM_FILE, &g_stColorParam, sizeof(g_stColorParam));
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamInit
// ���ܣ�������������Ϣ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short ColorParamInit(void) {
    short ret = ReadFileToParam(COLOR_PARAM_FILE, &g_stColorParam, sizeof(g_stColorParam), ColorParamSetDefaultParam);
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetColorParam
// ���ܣ�������ɫ������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short SetColorParam(ST_COLOR_PARAM *param, int paramSize) {
    if (paramSize != sizeof(g_stColorParam)) {
        return TY_ERR;
    }

    memcpy(&g_stColorParam, param, paramSize);

    return WriteParamToFile(COLOR_PARAM_FILE, &g_stColorParam, paramSize);
}

//-----------------------------------------------------------------------------
// ���ƣ�GetColorParam
// ���ܣ�������ɫ������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetColorParam(ST_COLOR_PARAM *param, int paramSize) {
    if (paramSize != sizeof(g_stColorParam)) {
        return TY_ERR;
    }

    memcpy(param, &g_stColorParam, paramSize);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ServerParamGet
// ���ܣ������ն˲�����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
unsigned short GetColorParamEx(E_ID_COLOR paramId) {
    unsigned short ret = 0;

    switch (paramId) {
        case MAIN_FORE_COLOR_ID:
            ret = g_stColorParam.mainForeColor;
            break;
        case MAIN_BACK_COLOR_ID:
            ret = g_stColorParam.mainBackColor;
            break;
        case MENU1_FORE_COLOR_ID:
            ret = g_stColorParam.menu1ForeColor;
            break;
        case MENU1_BACK_COLOR_ID:
            ret = g_stColorParam.menu1BackColor;
            break;
        case MENU2_FORE_COLOR_ID:
            ret = g_stColorParam.menu2ForeColor;
            break;
        case MENU2_BACK_COLOR_ID:
            ret = g_stColorParam.menu2BackColor;
            break;
        case TIPS_FORE_COLOR_ID:
            ret = g_stColorParam.tipsForeColor;
            break;
        case TIPS_BACK_COLOR_ID:
            ret = g_stColorParam.tipsBackColor;
            break;
        default:
            break;
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�LanguageParamSetDefaultParam
// ���ܣ����Բ���д��Ĭ��ֵ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short LanguageParamSetDefaultParam(void) {
    // FUN_IN;
    g_ucLanguage = ENGLISH_ID;  // Ĭ��Ӣ��
    return WriteParamToFile(LANGUAGE_PARAM_FILE, &g_ucLanguage, sizeof(g_ucLanguage));
}

//-----------------------------------------------------------------------------
// ���ƣ�LanguageParamInit
// ���ܣ����Բ�����Ϣ��ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short LanguageParamInit(void) {
    short ret = 0;

    ret = ReadFileToParam(LANGUAGE_PARAM_FILE, &g_ucLanguage, sizeof(g_ucLanguage), LanguageParamSetDefaultParam);
    // ������δ����ʼ��, Ĭ��ΪӢ��
    if (g_ucLanguage == 0xFF) {
        g_ucLanguage = ENGLISH_ID;
    }
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetLanguageParam
// ���ܣ��������Բ�����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short SetLanguageParam(unsigned char *param, int paramSize) {
    if (paramSize != sizeof(g_ucLanguage)) {
        return TY_ERR;
    }

    memcpy(&g_ucLanguage, param, paramSize);

    return WriteParamToFile(LANGUAGE_PARAM_FILE, &g_ucLanguage, paramSize);
}

//-----------------------------------------------------------------------------
// ���ƣ�GetLanguageParam
// ���ܣ��������Բ�����Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetLanguageParam(unsigned char *param, int paramSize) {
    if (paramSize != sizeof(g_ucLanguage)) {
        return TY_ERR;
    }

#if 1
    memcpy(param, &g_ucLanguage, paramSize);

    return TY_OK;
#else
    return ReadFileToParam(LANGUAGE_PARAM_FILE, param, paramSize, NULL);
#endif
}

//-----------------------------------------------------------------------------
// ���ƣ�TmsParaInit
// ���ܣ���ʼ��TMS��������
// ������void
// ���أ���������0�����򷵻�<0
// ˵������TMS�汾��¼�洢 + TMS�汾���� + TMSԶ������Դ�ļ���Ϣ�����������е�˳��洢
//-----------------------------------------------------------------------------
int TmsParaInit(void) {
    // ��ʼ���ļ�:TMS�汾��¼�洢+TMS�汾����+TMSԶ������Դ�ļ���Ϣ
    // TMSģ��İ汾��¼+TMSģ���������Ϣ+ģ�����������Ϣ
    int size = 0;
    int ret = 0;
    int fd = -1;

    ST_TMS_VER_RECORD stTmsVerRecord = {0};
    ST_RYX_VER stTmsRyxVer = {0};
    TMS_APP_DOWNLOAD_INFO stTmsAppDownloadInfo = {0};
    ST_TMS_MOUDLE_INFO stTmsModuleInfo = {0};
    TMS_MOUDLE_DOWNLOAD_INFO stTmsModuleDownloadInfo = {0};
    ST_MODULE_SERVER_PARAM stTmsModuleServerPara = {TMS_MODULE_DOMAIN_1, TMS_MODULE_DOMAIN_PORT_1};

    size = Lib_FileSize(TMS_INFO_PARA);

    // �ļ������Ҵ�С��Ԥ��һ��
    if (size == sizeof(ST_TMS_VER_RECORD) + sizeof(ST_RYX_VER) + sizeof(TMS_APP_DOWNLOAD_INFO) +
                    sizeof(ST_TMS_MOUDLE_INFO) + sizeof(TMS_MOUDLE_DOWNLOAD_INFO) + sizeof(ST_MODULE_SERVER_PARAM)) {
        return TY_OK;
    }

    // Ĭ�����FF
    memset(&stTmsVerRecord, 0xFF, sizeof(stTmsVerRecord));
    memset(&stTmsRyxVer, 0xFF, sizeof(stTmsRyxVer));
    memset(&stTmsAppDownloadInfo, 0xFF, sizeof(stTmsAppDownloadInfo));
    memset(&stTmsModuleInfo, 0xFF, sizeof(stTmsModuleInfo));
    memset(&stTmsModuleDownloadInfo, 0xFF, sizeof(stTmsModuleDownloadInfo));

    Lib_FileRemove(TMS_INFO_PARA);
    fd = Lib_FileOpen(TMS_INFO_PARA, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
    if (fd < 0) {
        ret = -1;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsVerRecord, sizeof(stTmsVerRecord)) < 0) {
        ret = -2;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsRyxVer, sizeof(stTmsRyxVer)) < 0) {
        ret = -3;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsAppDownloadInfo, sizeof(stTmsAppDownloadInfo)) < 0) {
        ret = -4;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsModuleInfo, sizeof(stTmsModuleInfo)) < 0) {
        ret = -5;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsModuleDownloadInfo, sizeof(stTmsModuleDownloadInfo)) < 0) {
        ret = -6;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)&stTmsModuleServerPara, sizeof(stTmsModuleServerPara)) < 0) {
        ret = -7;
        goto Result;
    }

    ret = TY_OK;

Result:
    if (fd > 0) {
        Lib_FileClose(fd);
    }

    if (ret != TY_OK) {
        TRACE_LOG("ret = %d", ret);
    }

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�CheckTmsFileParaPosit
// ���ܣ���������TMS�ļ��������Ƿ����
// ������tmsId       ָ����ͬ�Ĳ���
//       offset   ������ƫ��ֵ
//       para     �����洢��ַ
//       paraSize �����洢��С
// ���أ��������ض�Ӧ��ƫ��ֵ�����򷵻�<0
// ˵����offsetƫ��ֵΪ���ƫ��
//-----------------------------------------------------------------------------
static int CheckTmsFileParaPosit(E_ID_TMS_FILE tmsId, int offset, void *para, int paraSize) {
    if (para == NULL) {
        return TY_ERR;
    }

    switch (tmsId) {
        case ID_TMS_VER_RECORD:
            if ((offset + paraSize) > sizeof(ST_TMS_VER_RECORD)) {
                return TY_ERR;
            }
            break;
        case ID_TMS_VER_INFO:
            if ((offset + paraSize) > sizeof(ST_RYX_VER)) {
                return TY_ERR;
            }
            offset += sizeof(ST_TMS_VER_RECORD);
            break;
        case ID_TMS_DOWNLOAD_INFO:
            if ((offset + paraSize) > sizeof(TMS_APP_DOWNLOAD_INFO)) {
                return TY_ERR;
            }
            offset += sizeof(ST_TMS_VER_RECORD) + sizeof(ST_RYX_VER);
            break;
        case ID_TMS_MODULE_VER_INFO:
            if ((offset + paraSize) > sizeof(ST_TMS_MOUDLE_INFO)) {
                return TY_ERR;
            }
            offset += sizeof(ST_TMS_VER_RECORD) + sizeof(ST_RYX_VER) + sizeof(TMS_APP_DOWNLOAD_INFO);
            break;
        case ID_TMS_MODULE_DOWNLOAD_INFO:
            if ((offset + paraSize) > sizeof(TMS_MOUDLE_DOWNLOAD_INFO)) {
                return TY_ERR;
            }
            offset += sizeof(ST_TMS_VER_RECORD) + sizeof(ST_RYX_VER) + sizeof(TMS_APP_DOWNLOAD_INFO) + sizeof(ST_TMS_MOUDLE_INFO);
            break;
        case ID_TMS_MODULE_SREVER_INFO:
            if ((offset + paraSize) > sizeof(ST_MODULE_SERVER_PARAM)) {
                return TY_ERR;
            }
            offset += sizeof(ST_TMS_VER_RECORD) + sizeof(ST_RYX_VER) + sizeof(TMS_APP_DOWNLOAD_INFO) + sizeof(ST_TMS_MOUDLE_INFO) + sizeof(TMS_MOUDLE_DOWNLOAD_INFO);
            break;
        default:
            return TY_ERR;
    }

    return offset;
}

//-----------------------------------------------------------------------------
// ���ƣ�ReadTmsFile
// ���ܣ���ȡTMS��������ز���
// ������tmsId       ָ����ͬ�Ĳ���
//       offset   ������ƫ��ֵ
//       para     �����洢��ַ
//       paraSize �����洢��С
// ���أ���������0�����򷵻�<0
// ˵����offsetƫ��ֵΪ���ƫ��
//-----------------------------------------------------------------------------
int ReadTmsFile(E_ID_TMS_FILE tmsId, int offset, void *para, int paraSize) {
    int fd = -1;
    int ret = 0;

    offset = CheckTmsFileParaPosit(tmsId, offset, para, paraSize);
    if (offset < 0) {
        ret = -1;
        goto Result;
    }

    fd = Lib_FileOpen(TMS_INFO_PARA, LFS_O_RDONLY);
    if (fd < 0) {
        ret = -2;
        goto Result;
    }

    if (Lib_FileSeek(fd, offset, LFS_SEEK_SET) < 0) {
        ret = -3;
        goto Result;
    }

    if (Lib_FileRead(fd, (unsigned char *)para, paraSize) < 0) {
        ret = -4;
        goto Result;
    }

Result:
    if (fd > 0) {
        Lib_FileClose(fd);
    }

    if (ret != TY_OK) {
        TRACE_LOG("ret = %d", ret);
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�WriteTmsFile
// ���ܣ�д��TMS��������ز���
// ������tmsId       ָ����ͬ�Ĳ���
//       offset   ������ƫ��ֵ
//       para     ������ַ
//       paraSize ������С
// ���أ���������0�����򷵻�<0
// ˵����offsetƫ��ֵΪ���ƫ��
//-----------------------------------------------------------------------------
int WriteTmsFile(E_ID_TMS_FILE tmsId, int offset, void *para, int paraSize) {
    int fd = -1;
    int ret = 0;

    offset = CheckTmsFileParaPosit(tmsId, offset, para, paraSize);
    if (offset < 0) {
        ret = -1;
        goto Result;
    }

    fd = Lib_FileOpen(TMS_INFO_PARA, LFS_O_RDWR | LFS_O_CREAT);
    if (fd < 0) {
        ret = -2;
        goto Result;
    }

    if (Lib_FileSeek(fd, offset, LFS_SEEK_SET) < 0) {
        ret = -3;
        goto Result;
    }

    if (Lib_FileWrite(fd, (unsigned char *)para, paraSize) < 0) {
        ret = -4;
        goto Result;
    }

Result:
    if (fd > 0) {
        Lib_FileClose(fd);
    }

    if (ret != TY_OK) {
        TRACE_LOG("ret = %d", ret);
        return TY_ERR;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�EraseTmsFile
// ���ܣ�����TMS��������ز���
// ������tmsId       ָ����ͬ�Ĳ���
// ���أ���������0�����򷵻�<0
// ˵���������Ĳ���ΪFF
//-----------------------------------------------------------------------------
int EraseTmsFile(E_ID_TMS_FILE tmsId) {
    ST_TMS_VER_RECORD stVerRecord = {0};
    ST_RYX_VER stRyxVer = {0};
    TMS_APP_DOWNLOAD_INFO stDownInfo = {0};
    ST_TMS_MOUDLE_INFO stTmsModuleInfo = {0};
    TMS_MOUDLE_DOWNLOAD_INFO stTmsModuleDownloadInfo = {0};
    ST_MODULE_SERVER_PARAM stTmsModuleServerPara = {0};

    switch (tmsId) {
        case ID_TMS_VER_RECORD:
            memset(&stVerRecord, 0xFF, sizeof(stVerRecord));
            return WriteTmsFile(tmsId, 0, &stVerRecord, sizeof(stVerRecord));
        case ID_TMS_VER_INFO:
            memset(&stRyxVer, 0xFF, sizeof(stRyxVer));
            return WriteTmsFile(tmsId, 0, &stRyxVer, sizeof(stRyxVer));
        case ID_TMS_DOWNLOAD_INFO:
            memset(&stDownInfo, 0xFF, sizeof(stDownInfo));
            return WriteTmsFile(tmsId, 0, &stDownInfo, sizeof(stDownInfo));
        case ID_TMS_MODULE_VER_INFO:
            memset(&stTmsModuleInfo, 0xFF, sizeof(stTmsModuleInfo));
            return WriteTmsFile(tmsId, 0, &stTmsModuleInfo, sizeof(stTmsModuleInfo));
        case ID_TMS_MODULE_DOWNLOAD_INFO:
            memset(&stTmsModuleDownloadInfo, 0xFF, sizeof(stTmsModuleDownloadInfo));
            return WriteTmsFile(tmsId, 0, &stTmsModuleDownloadInfo, sizeof(stTmsModuleDownloadInfo));
        case ID_TMS_MODULE_SREVER_INFO:
            memset(&stTmsModuleServerPara, 0xFF, sizeof(stTmsModuleServerPara));
            return WriteTmsFile(tmsId, 0, &stTmsModuleServerPara, sizeof(stTmsModuleServerPara));
        default:
            break;
    }

    return TY_ERR;
}

//-----------------------------------------------------------------------------
// ���ƣ�DeviceParaInit
// ���ܣ��豸������ʼ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void DeviceParaInit(void) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
    TerminalParamInit();
    ServerParamInit();
    ColorParamInit();
    LanguageParamInit();
    TmsServerParamInit();

#if (FUNCTION_TMS_ENABLE == 1)
    TmsParaInit();
#endif

    // TRACE("TerminalParamInit ssid:%s", g_teminal_param.ssid);
    // TRACE("TerminalParamInit pass:%s", g_teminal_param.pass);
    if (g_teminal_param.ucBrightLevel <= 0) {
        g_teminal_param.ucBrightLevel = BRIGHT_LEVEL_DEF;
    }
    // TRACE("TerminalParamInit ucBrightLevel:%d", g_teminal_param.ucBrightLevel);
    Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
}

//-----------------------------------------------------------------------------
// ���ƣ�GetServerIpPort
// ���ܣ���ȡip�Ͷ˿�
// ������ucTcpSelect��tcpģʽѡ��
//       pucOutIp��ip���
//       pusOutPort���˿����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetServerIpPort(char *pucOutIp, unsigned short *pusOutPort) {
    ST_MODULE_SERVER_PARAM stModuleServer = {0};
    unsigned char *server = NULL;
    unsigned char *port = NULL;

    switch (g_serverOpt) {
        case SERVER_OPT_POSP_MAIN:
            if (g_stServerParam.ucUseDomainNameEn == '1') {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stServerParam.aucDomain1;
                port = g_stServerParam.aucDomainPort1;
                memcpy(pucOutIp, server, strlen((char *)server));
                pucOutIp[strlen((char *)server)] = 0;
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stServerParam.aucIP1;
                port = g_stServerParam.aucPort1;
                memcpy(pucOutIp, server, sizeof(g_stServerParam.aucIP1));
            }
            break;
        case SERVER_OPT_POSP_BACKUP:
            if (g_stServerParam.ucUseDomainNameEn == '1') {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stServerParam.aucDomain2;
                port = g_stServerParam.aucDomainPort2;
                memcpy(pucOutIp, server, strlen((char *)server));
                pucOutIp[strlen((char *)server)] = 0;
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stServerParam.aucIP2;
                port = g_stServerParam.aucPort2;
                memcpy(pucOutIp, server, sizeof(g_stServerParam.aucIP1));
            }
            break;
        case SERVER_OPT_TMS_MAIN:
            if (g_stTmsServerParam.ucUseDomainNameEn == '1') {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stTmsServerParam.aucDomain1;
                port = g_stTmsServerParam.aucDomainPort1;
                memcpy(pucOutIp, server, strlen((char *)server));
                pucOutIp[strlen((char *)server)] = 0;
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stTmsServerParam.aucIP1;
                port = g_stTmsServerParam.aucPort1;
                memcpy(pucOutIp, server, sizeof(g_stTmsServerParam.aucIP1));
            }
            break;
        case SERVER_OPT_TMS_BACKUP:
            if (g_stTmsServerParam.ucUseDomainNameEn == '1') {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stTmsServerParam.aucDomain2;
                port = g_stTmsServerParam.aucDomainPort2;
                memcpy(pucOutIp, server, strlen((char *)server));
                pucOutIp[strlen((char *)server)] = 0;
            } else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
                server = g_stTmsServerParam.aucIP2;
                port = g_stTmsServerParam.aucPort2;
                memcpy(pucOutIp, server, sizeof(g_stTmsServerParam.aucIP2));
            }
            break;
        case SERVER_OPT_TMS_MODULE:
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
            ReadTmsFile(ID_TMS_MODULE_SREVER_INFO, 0, &stModuleServer, sizeof(stModuleServer));
            server = stModuleServer.aucDomain1;
            port = stModuleServer.aucDomainPort1;
            memcpy(pucOutIp, server, strlen((char *)server));
            pucOutIp[strlen((char *)server)] = 0;
            break;
        default:
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "");
            Lib_GetServerIpPortBySDK(pucOutIp, pusOutPort);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ip: %s", pucOutIp);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "port: %hu", *pusOutPort);
            return TY_OK;
    }

    *pusOutPort = atoi((const char *)port);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "ip: %s", pucOutIp);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE, "port: %hu", *pusOutPort);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetServerOpt
// ���ܣ����÷�����ѡ��
// ������serverOpt ����������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void SetServerOpt(EN_SERVER_OPT serverOpt) {
    g_serverOpt = serverOpt;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetServerOpt
// ���ܣ���ȡ������ѡ��
// ������
// ���أ�������ѡ��
// ˵����
//-----------------------------------------------------------------------------
EN_SERVER_OPT GetServerOpt(void) {
    return g_serverOpt;
}

//-----------------------------------------------------------------------------
// ���ƣ�AppendFile
// ���ܣ���������ƫ�Ƶ�ַд�뵽���ļ�ϵͳ
// ������fileName:�ļ���
//       offset:д���ƫ�Ƶ�ַ
//       para:������ַ
//       paraSize:������С
// ���أ��ɹ�����0,ʧ�ܷ���<0
// ˵����
//-----------------------------------------------------------------------------
int AppendFile(char *fileName, void *para, int paraSize) {
    int fd = -1;
    int ret = 0;

    // ���ļ�����
    fd = Lib_FileOpen(fileName, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
    if (fd < 0) {
        ret = -1;
        goto Result;
    }

    // Ĭ��д��ĳ���Ϊ0
    ret = 0;
    if (para != NULL) {
        ret = Lib_FileWrite(fd, (unsigned char *)para, paraSize);
        if (ret < 0) {
            ret = -2;
            goto Result;
        }
    }

Result:
    if (fd > 0) {
        Lib_FileClose(fd);
    }

    TRACE_LOG("ret = %d", ret);

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�WriteFile
// ���ܣ���������ƫ�Ƶ�ַд�뵽���ļ�ϵͳ
// ������fileName:�ļ���
//       offset:д���ƫ�Ƶ�ַ
//       para:������ַ
//       paraSize:������С
// ���أ��ɹ�����0,ʧ�ܷ���<0
// ˵����
//-----------------------------------------------------------------------------
int WriteFile(char *fileName, int offset, void *para, int paraSize) {
    int fd = -1;
    int ret = 0;

    // ���ļ�����
    fd = Lib_FileOpen(fileName, LFS_O_RDWR | LFS_O_CREAT);
    if (fd < 0) {
        ret = -1;
        goto Result;
    }

    ret = Lib_FileSeek(fd, offset, LFS_SEEK_SET);
    if (ret < 0) {
        ret = -2;
        goto Result;
    }

    // Ĭ��д�볤��Ϊ0
    ret = 0;
    if (para != NULL) {
        ret = Lib_FileWrite(fd, (unsigned char *)para, paraSize);
        if (ret < 0) {
            ret = -3;
            goto Result;
        }
    }

Result:
    if (fd > 0) {
        Lib_FileClose(fd);
    }

    TRACE_LOG("ret = %d", ret);
    // ��ȷ����д��ĳ���,���򷵻ظ���
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�ReadFile
// ���ܣ����ļ�ϵͳ��ƫ�Ƶ�ַ��ȡ����
// ������fileName:�ļ���
//       offset:��ȡ��ƫ�Ƶ�ַ
//       para:������ַ
//       paraSize:������С
// ���أ��ɹ�����0,ʧ�ܷ���-1
// ˵����
//-----------------------------------------------------------------------------
int ReadFile(char *fileName, int offset, void *para, int paraSize) {
    int fd = -1;
    int ret = 0;

    // ���ļ�����
    fd = Lib_FileOpen(fileName, LFS_O_RDONLY);
    if (fd < 0) {
        ret = -1;
        goto Result;
    }

    // ����ļ���С
    ret = Lib_FileSeek(fd, 0, LFS_SEEK_END);
    if (ret < 0) {
        ret = -2;
        goto Result;
    }

    // ����ȡ����ʼƫ��
    if (offset >= ret) {
        ret = -3;
        goto Result;
    }

    // ��ȡ���ݴ�С��鳬������ļ���С
    if (offset + paraSize > ret) {
        // ��ȡʣ��Ĵ�С
        paraSize = ret - offset;
    }

    ret = Lib_FileSeek(fd, offset, LFS_SEEK_SET);
    if (ret < 0) {
        ret = -4;
        goto Result;
    }

    if (para != NULL) {
        ret = Lib_FileRead(fd, (unsigned char *)para, paraSize);
        if (ret < 0) {
            ret = -5;
            goto Result;
        }
    }

Result:

    if (fd > 0) {
        Lib_FileClose(fd);
    }

    TRACE_LOG("ret = %d", ret);

    // ���ض�ȡ�ĳ���,���󷵻ظ���
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�InitFilePara
// ���ܣ���ʼ���ļ�
// ������fileName:�ļ���
//       fileSize:�ļ���С
// ���أ��ɹ�����0,ʧ�ܷ���<0
// ˵����1. ÿ���ϵ����ļ���С�Ƿ����Ԥ��,����Ԥ�ڴ�С���޸�
//       2. �ϵ��⵽�����ڸ��ļ����򴴽��ļ���ȫ��дFF
//       3. �ϵ��⵽���ڸ��ļ������ļ����ݶ���ɾ���ļ�������д�룬���������ݸ���DefaultInit
//       4. ע�⣺������ɾ���������ݣ�ֻ�����Ӳ�������
//-----------------------------------------------------------------------------
int InitFilePara(char *fileName, unsigned long fileSize, void (*DefaultInit)(void *para, unsigned long paraSize)) {
    unsigned char *srcBuf = NULL;
    int curFileSize = 0;

    // ��ȡ��ǰ�ļ��Ĵ�С
    curFileSize = Lib_FileSize(fileName);
    // ��ǰ��Ԥ�ڴ�Сһ��
    if (curFileSize == fileSize) {
        TRACE_LOG("init file:%s[%d/%d] already exist!", fileName, curFileSize, fileSize);
        return TY_OK;
    }

    // ����curFileSize���ָ���Ӱ������ıȽ�����
    if (curFileSize < 0) {
        curFileSize = 0;
    }

    // Ԥ��д���ļ��Ĵ�С������0��ȵ�ǰ�ļ�����ҪС
    if ((fileSize <= 0) || (fileSize < curFileSize)) {
        TRACE_LOG("init file:%s[%d/%d] init para err!", fileName, curFileSize, fileSize);
        return TYERR_PARAMETER;
    }

    // ����һƬ�洢�ռ�
    srcBuf = (unsigned char *)Lib_malloc(fileSize);
    if (srcBuf == NULL) {
        TRACE_LOG("init file:%s[%d/%d] malloc failed!", fileName, curFileSize, fileSize);
        return TYERR_OUT_OF_MEMORY;
    }

    // ��ʼ������ռ�
    if (DefaultInit != NULL) {
        DefaultInit(srcBuf, fileSize);
    } else {
        memset(srcBuf, 0xFF, fileSize);
    }

    // �ļ��Ѵ���
    if (curFileSize > 0) {
        // ��ȡ��ǰ�ļ�����
        if (ReadFile(fileName, 0, srcBuf, curFileSize) <= 0) {
            TRACE_LOG("read file:%s[%d/%d] failed!", fileName, curFileSize, fileSize);
            Lib_free(srcBuf);
            return TY_ERR;
        }

        // ɾ����ʷ�ļ�
        Lib_FileRemove(fileName);
    }

    // д�����ݵ����ļ���
    if (fileSize != WriteFile(fileName, 0, srcBuf, fileSize)) {
        TRACE_LOG("write file:%s[%d/%d] failed!", fileName, curFileSize, fileSize);
        Lib_free(srcBuf);
        return TY_ERR;
    }

    TRACE_LOG("write file:%s[%d/%d] success!", fileName, curFileSize, fileSize);
    Lib_free(srcBuf);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// Name       ��GetPwrParam
// Function   ��Obtain power management related parameters
// Parameter  ��ucId:Parameter ID
// Return     ��Parameter value
// Description��1.
//-----------------------------------------------------------------------------
unsigned char GetPwrParam(E_INFO ucId) {
    unsigned char aucValue = 0;
    unsigned long ulInfoLen = 1;

    if (ucId < E_POWER_OFF_TIME || (ucId > E_BLACKLIGHT_TIME)) {
        return 0;
    }

    if (TY_OK != Lib_GetInfo(ucId, &aucValue, &ulInfoLen)) {
        switch (ucId) {
            case E_POWER_OFF_TIME:
                return SDK_TIME_MIN_POWER_OFF_DEF;

            case E_SLEEP_TIME:
                return SDK_TIME_SEC_SLEEP_DEF;

            case E_BLACKLIGHT_TIME:
                return SDK_TIME_BACKLIGHT_LCD_DEF;
            default:
                return 0;
        }
    }

    return aucValue;
}
