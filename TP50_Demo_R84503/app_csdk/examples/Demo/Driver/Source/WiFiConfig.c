//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������WifiConfig.c
// ����˵����ʵ��WiFi��ع���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "WifiConfig.h"
#include "LibApi.h"
#include "Common.h"
#include "MessageBox.h"
#include "Drv.h"
#include "Ui.h"
#include "ParamManage.h"
#include "Input.h"
#include "Menu.h"
#include "Key.h"
#include "Language.h"
#include "M_NetInterface.h"
#include "Communication.h"

#if HW_WIFI

#define DECLARATION 1

#if DECLARATION
static short UINetModeCfg(int iTimeout, uint8_t flag);
short UIWifiNetList(int iTimeout);
static void WifiAPDisplay(const unsigned char *pucSource, unsigned char *pucMode, unsigned char ucSsidLen, unsigned char ucDispMode);
static short UIWifiInfoInPut(int iTimeout, unsigned char ucY, unsigned char ucInputClass, unsigned char *pucOutput, unsigned char *pucLen);
static short UIWifiNetInfoDisp(WIFI_INF wifiInfo, unsigned char ucY, unsigned char ucDispMode);
static short UIWifiSelectNet(int iTimeout, WIFI_INF wifiInfo);
static short UIWifiLinkAct(unsigned int iTimeout, WIFI_INF wifiInfo);
static short UIWifiLinkActNoCofig(unsigned int iTimeout, unsigned char *pucSsid, unsigned char ucSsidLen, unsigned char *pucPwd, unsigned char ucPwdLen);
#endif

// Network mode configuration maximum item
#define NET_MODE_MAX_ITEM       3

//-----------------------------------------------------------------------------
// ���ƣ�ShowUIWifiCfgMenu
// ���ܣ��˵���ʾ�ӿ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static void ShowUIWifiCfgMenu(char *pText, char **ppcMenuInfo, unsigned char ucTotalLines)
{

    WIDGET_TEXT Text = { 0 };
    WIDGET_MENU Menu = { 0 };
    uint16_t *pBuf;
    int Bufsize;
    uint16_t w;
    uint16_t h;
    char **ppStr;
    int i;
    char pDispBuf[64];


    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);

//ע��:����TEXT��MENU�ؼ��������BUF,�����ڴ�����,��Ҫȡ���ֵ
    w = 320;
    h = 32;

    Bufsize = w * h * 2;
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL)
    {
        return;
    }

    if (pText != NULL)
    {
        Text.ForegroundColorText = DEFAULT_BACK_COLOR;
        Text.BackgroundColorText = DEFAULT_FORG_COLOR;

        Text.w = 320;
        Text.h = 28;
        Text.FontTextEn = FONT_10X20;
        Text.FontTextCn = FONT_20X20;
        Text.pText = (uint8_t *)pText;
        Text.TextLen = strlen((const char *)Text.pText);
        Text.Align = ALIGN_M;
        Text.x = 0;
        Text.y = 30;
        Text.Mode = 1;
        Lib_LcdCreatText(&Text, pBuf, Bufsize);
        Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);
    }

//�˵��ؼ��ĸ߶�
    w = 248+32;
    h = 30;

    for(i=0; i<ucTotalLines; i++)
    {
        Menu.w1 = 30;  //seq width
        Menu.w2 = w - Menu.w1;
        Menu.h  = h;
        Menu.seq = i+1;  //���

        ppStr = ppcMenuInfo + i;
        Menu.Align = ALIGN_L;
        // Menu.pText = (uint8_t *)(*ppStr);
        BUFCLR(pDispBuf);
        strcat(pDispBuf, "  ");
        strcat((char *)&pDispBuf, (const char *)(*ppStr));
        Menu.pText = (unsigned char *)pDispBuf;
        Menu.TextLen = strlen((const char *)Menu.pText);

        Menu.FontSeq = FONT_10X20;    //�������
        Menu.FontTextEn = FONT_9X18; //�ı�Ӣ������
        Menu.FontTextCn = FONT_18X18; //�ı���������

        //�������ǰ��ɫ�ͱ���ɫ
        Menu.ForegroundColorSeq = FORE565_MENU1;
        Menu.BackgroundColorSeq = BACK565_MENU1;

        //�ı�����ǰ��ɫ�ͱ���ɫ
        Menu.ForegroundColorText = FORE565_MENU2;
        Menu.BackgroundColorText = BACK565_MENU2;
        Menu.Mode = 1;

        UiSubMenuGetLayout(Menu.seq, &Menu.x, &Menu.y);

        //���ɲ˵��ؼ�RGB565
        Lib_LcdCreatMenu(&Menu, pBuf, Bufsize);

        Lib_LcdDispMemcpy(pBuf, Menu.x, Menu.y, w, Menu.h);
    }

    Lib_LcdRefresh();

    Lib_free(pBuf);
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiCfgMenu
// ���ܣ�WIFI�������˵�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UINetCfgMenu(int iTimeout)
{
    short sRC=0;
    unsigned char ucLine;
    unsigned char ucLen, ucParam = NET_MODE_GPRS;
    unsigned char menu_flag;
    unsigned char save_flag;
    unsigned char ucMode;
    char **apcMenu = NULL;
    char *apcMenuWifi[] =
    {
        MENU_SELECT_MODE,          //ͨѶģʽѡ��
        MENU_CONNECT_WIFI,         //����WIFI
        //"�ֶ�����WIFI",
        //"ɨ������WIFI",
        //"�������Ӽ�¼"
    };
    char *apcMenuGprs[] =
    {
        MENU_SELECT_MODE,          //ͨѶģʽѡ��
        MENU_APN_DNS_SETTING,      //APN DNS����
        //"�ֶ�����WIFI",
        //"ɨ������WIFI",
        //"�������Ӽ�¼"
    };
    sRC = sRC;

NEW_UPDATE:
    ucLen = NET_WORK_MODE_SIZE;
    sRC = TerminalParamGet(NET_WORK_MODE_BIT, &ucParam, &ucLen);

    if (NET_MODE_GPRS == ucParam)
    {
        menu_flag = 0;
        apcMenu = apcMenuGprs;
        ucLine = sizeof(apcMenuGprs)/sizeof(char *);
    }
    else
    {
        // ����WIFI����ʱ���õ�ǰ����ģ��ΪWIFIģ��
        //NETSetInfo(NET_SETTING_CURRENT_MODULE, &ucMode, 1);
        Lib_WifiSetAutoConnectFlag(TRUE);
        menu_flag = 1;
        apcMenu = apcMenuWifi;
        ucLine = sizeof(apcMenuWifi)/sizeof(char *);
    }
    while (1)
    {
        ShowUIWifiCfgMenu(MENU_NETWORK_SETTING, apcMenu, ucLine);
        sRC = UIWaitKey(iTimeout, 0);
        switch (sRC)
        {
            case UI_INPUT_CANCEL:
            case UI_INPUT_TIMEOUT:
                return TY_ERR;

            case '1':   // ͨѶ��ʽѡ��
                ucLen = NET_WORK_MODE_SIZE;
                TerminalParamGet(NET_WORK_MODE_BIT, &save_flag, &ucLen);
                sRC = UINetModeCfg(iTimeout, save_flag);
                goto NEW_UPDATE;
            case '2':
                if(menu_flag == 1)
                    sRC = UIWifiNetList(iTimeout);
                else if(menu_flag == 0)
                    sRC = UICommParamSet(iTimeout);
                break;

            default:
                break;
        }
    }

    ucMode = GetNetWorkMode();
    //wifiģʽ���������AP��
    if (((ucMode == NET_MODE_WIFI) || (ucMode == NET_MODE_WIFI_PRIOR)) && (STA_AP_CONNECTED == Lib_WifiGetApStatus()))
    {
        return TY_OK;
    }

    //��ѡ��GPRSģʽ ������OK
    if (ucMode == NET_MODE_GPRS)
    {
        return TY_OK;
    }
    return TY_ERR;
}


//-----------------------------------------------------------------------------
// ���ƣ�UINetModeCfg
// ���ܣ����繤��ģʽ����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UINetModeCfg(int iTimeout, uint8_t flag)
{
    char buff[128];
    short sRC;
    char *menuName[] =
    {
        MENU_GPRS,
        MENU_WIFI,
        MENU_WIFI_PRIOR,
    };

    // FUN_IN;

    while (1)
    {
        ShowUiMenuPackY(MENU_SELECT_MODE, menuName, ITEM_OF(menuName), flag);

        sRC = UIWaitKey(iTimeout, 0);
        switch (sRC)
        {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_DOWN:
                flag ++;
                flag = flag % NET_MODE_MAX_ITEM;
                break;

            case UI_INPUT_UP:
                if (flag == 0)
                {
                    flag = NET_MODE_MAX_ITEM - 1;
                }
                else
                {
                    flag --;
                }
                break;

            case '1':
            case '2':
            case '3':
                flag = sRC - '1';
                break;

            case UI_INPUT_ENTER:

                Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 30 + 30, 320, 240 - 30 - 30);
                memset(buff, 0, sizeof(buff));
                if (flag == 0)
                {
                    strcpy(buff, TIP_GPRS_IS_SELECT);
                }
                else if (flag == 1)
                {
                    strcpy(buff, TIP_WIFI_IS_SELECT);

                }
                else if (flag == 2)
                {
                    strcpy(buff, TIP_WIFI_PRIOR);
                }
                if (UI_INPUT_ENTER == MessageBox(buff, MB_COLOR_YELLOW |MB_CENTER | MB_ICONQUESTION | MB_YESNO, 10000))
                {
                    // TRACE("WIFI MENU: FLAG = %d", flag);
                    if (TY_OK != SetNetWorkMode(flag))
                    {
                        // FUN_IN;
                        return TY_ERR;
                    }

                    memset(buff, 0, sizeof(buff));
                    sprintf(buff, "\n%s", TIP_OK);
                    MessageBox(buff, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);
                    return TY_OK;
                }

            default:
                break;
        }

    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�CheckWiFiFree
// ���ܣ��������ģ���Ƿ����
// ������pusS,�ȴ�ʱ���ָ�룬������󷵻����н��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short CheckWiFiFree(unsigned short *pusS)
{
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetLinkWifi
// ���ܣ���ȡ�����ӵ�Wifi
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetLinkWifi(WIFI_INF* wifiInfo)
{
    if (NULL == wifiInfo)
        return TY_ERR;

    // TRACE("GetLinkWifi");

    unsigned short paraLen = 0;
    unsigned char status = Lib_WifiGetApStatus();
    // TRACE("GetLinkWifi status : %d ", status);
    if (STA_AP_CONNECTED == status)
    {
        Lib_WifiGetLinkAp(wifiInfo->m_ausSSID, &paraLen, WIFI_PARA_SSID);
        Lib_WifiGetLinkAp(wifiInfo->m_aucPass, &paraLen, WIFI_PARA_PWD);
        // TRACE("GetLinkWifi OK");
        return TY_OK;
    }
    else if (STA_AP_DISCONNECTED == status)
    {
        // TRACE("GetLinkWifi Fail");
        return TYERR_TIMEOUT;
    }
    return TY_ERR;
}

//-----------------------------------------------------------------------------
// ���ƣ�GetLinkWifiConnectInfo
// ���ܣ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short GetLinkWifiConnectInfo(WIFI_NET_INFO* wifiNetInfo)
{
    if (NULL == wifiNetInfo)
        return TY_ERR;

    // FUN_IN;

    unsigned short paraLen = 0;
    unsigned char status = Lib_WifiGetApStatus();
    if (STA_AP_CONNECTED == status)
    {
        Lib_WifiGetLinkAp(wifiNetInfo->SsidName, &paraLen, WIFI_PARA_SSID);
        wifiNetInfo->SsidName[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->PassWordBuf, &paraLen, WIFI_PARA_PWD);
        wifiNetInfo->PassWordBuf[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->LocalIpAdd, &paraLen, WIFI_PARA_LOCAL_IP);
        wifiNetInfo->LocalIpAdd[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->LocalGateway, &paraLen, WIFI_PARA_NET_GATE);
        wifiNetInfo->LocalGateway[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->MacAdd, &paraLen, WIFI_PARA_LOCAL_MAC);
        wifiNetInfo->MacAdd[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->SsidMacAdd, &paraLen, WIFI_PARA_SSID_MAC);
        wifiNetInfo->SsidMacAdd[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->LocalSubnetMask, &paraLen, WIFI_PARA_NET_MASK);
        wifiNetInfo->LocalSubnetMask[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->DNS1, &paraLen, WIFI_PARA_NET_DNS1);
        wifiNetInfo->DNS1[paraLen] = 0;

        Lib_WifiGetLinkAp(wifiNetInfo->DNS2, &paraLen, WIFI_PARA_NET_DNS2);
        wifiNetInfo->DNS2[paraLen] = 0;
        return TY_OK;
    }
    return TY_ERR;
}

//-----------------------------------------------------------------------------
// ���ƣ�WifiConfigInfo
// ���ܣ�չʾ�����ӵ�wifi��ϸ������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short WifiConfigInfo(int iTimeout)
{
    unsigned char ucPageOfs = 0, ucPageMax = 3;
    short sRC;
//    unsigned short usWifiNetInfoLen;
//    unsigned short usCurSSIDLen;
    WIFI_NET_INFO st_WifiNetInfo;
    char pDispBuf[100];

    // FUN_IN;

    //��ȡwifi������Ϣ
    //��鵱ǰwifi����״̬
//  usCurSSIDLen = sizeof(aucCurSSID);
    WIFI_INF wifiInfo;
    sRC = GetLinkWifi(&wifiInfo);
    if (TY_OK != sRC)
    {
        // FUN_IN;
        return TY_ERR;
    }

    sRC = GetLinkWifiConnectInfo(&st_WifiNetInfo);
    if (TY_OK != sRC)
    {
        // FUN_IN;
        BUFCLR(pDispBuf);
        sprintf(pDispBuf, "\n%s", TIP_WIFI_INFO_GET_FAIL);
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        MessageBox(pDispBuf, MB_CENTER | MB_COLOR_RED | MB_ICONERROR | MB_ANYKEY, 3000);
        return TY_ERR;
    }

    while (1)
    {
        ucPageMax = 2;
        DRAW_LIST();
        if (0 == ucPageOfs)
        {
            BUFCLR(pDispBuf);
            sprintf(pDispBuf, "%s[1/2]", TIP_WIFI_INFO);
            DRAW_TITLE(pDispBuf);

            Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, BACK565_MENU2);
            UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, st_WifiNetInfo.StaticIpFlag?TIP_WIFI_STATIC_IP:TIP_WIFI_DYNAMIC_IP);
            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_GATEWAY, st_WifiNetInfo.LocalGateway);
            UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, pDispBuf);

            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_DNS1, st_WifiNetInfo.DNS1);
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, pDispBuf);

            Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, DEFAULT_BACK_COLOR);
            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_IP, st_WifiNetInfo.LocalIpAdd);
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, pDispBuf);
            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_SUBWAY, st_WifiNetInfo.LocalSubnetMask);
            UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, pDispBuf);
        }
        else
        {
            BUFCLR(pDispBuf);
            sprintf(pDispBuf, "%s[2/2]", TIP_WIFI_INFO);
            DRAW_TITLE(pDispBuf);

            Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, BACK565_MENU2);

            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_DNS2, st_WifiNetInfo.DNS2);
            UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pDispBuf);

            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_MAC, st_WifiNetInfo.MacAdd);
            UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, pDispBuf);

            Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, DEFAULT_BACK_COLOR);

            BUFCLR(pDispBuf);
            sprintf((char *)pDispBuf, "%s:%s", TIP_WIFI_BID, st_WifiNetInfo.SsidMacAdd);
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, pDispBuf);
        }

        stWiFiButtonOptions rightButtontOpt = { TIP_OK_CHA, TIP_CFG_CHA,
                                                RGB565_WHITE, BACK565_GREEN, BACK565_GREEN, RGB565_WHITE};

        sRC = CreatButtonOptions(NULL, &rightButtontOpt);
        if (TY_OK != sRC)
        {
            return sRC;
        }

        sRC = UIWaitKey(iTimeout, 0);
        // TRACE("WifiConfigInfo UIWaitKey:%d", sRC);
        if (UI_INPUT_UP == sRC)
        {
            if (ucPageOfs)
            {
                ucPageOfs--;
            }
            else
            {
                ucPageOfs = 0;
            }
        }
        else if (UI_INPUT_DOWN == sRC)
        {
            if (ucPageOfs < ucPageMax - 1)
            {
                ucPageOfs++;
            }
        }
        else if (UI_INPUT_ENTER == sRC)
        {
            return TY_OK;
        }
        else
        {
            return sRC;
        }
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiNetList
// ���ܣ�WIFIģʽ�»�ȡAP�б�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIWifiNetList(int iTimeout)
{
    short sCurrentIndex, sLastIndex;
    unsigned char ucDispMode = DISP_MODE_NORMAL;
    short sRC;
    unsigned int ulStartTime, uiRefreshTime;
    unsigned short usS;
    unsigned char ucConnectF = false;//ucMode = 1,
    unsigned char aucCurSSID[WIFI_SSID_MAX_LEN + 1];
    unsigned short usCurSSIDLen = 0;
    unsigned char ucPageIndex, ucPageMax;//, ucWifiNet;
    unsigned char aucTemp[80];
//  int iLen;
    WIFI_INF wifiInfo[40] = {0};
    unsigned short apCount = 0;
    unsigned char pDispBuf[100];

    memset(wifiInfo, 0, sizeof(wifiInfo));

    // FUN_IN;
    memset(pDispBuf, 0, sizeof(pDispBuf));
    sprintf((char *)pDispBuf, "\n%s", TIP_WIFI_SEARCH);
    MessageBox((char *)pDispBuf, MB_CENTER | MB_ICONINFORMATION|MB_COLOR_YELLOW | MB_NOKEY, 0);
    Lib_WifiNetworkScan(); // WIFI ��ʼ����AP

    usS = 60;
    sRC = CheckWiFiFree(&usS);
    if (sRC != TY_OK)
    {
        return sRC;
    }

    ulStartTime = Lib_SysGetTimer();
    while (1)
    {
        Lib_WifiGetAP(wifiInfo, &apCount, 40);
        // TRACE("AP List Len = %d\n", apCount);
        if (apCount > 0)
            break;

        if (KB_CANCEL == KbReadKey())
        {
            // FUN_IN;
            return TY_ERR;
        }

        if (usS == 0)
        {
            return UI_INPUT_TIMEOUT;
        }
        else
        {
            //��ʾ����ʱ
            if (IS_TIME_OUT(ulStartTime, 1000))
            {
                usS--;
                ulStartTime = Lib_SysGetTimer();
                memset(pDispBuf, 0, 100);
                sprintf((char *)pDispBuf, "\n%s\n%s(%03d)...", TIP_WIFI_GET_LIST, TIP_WAITTING_CHA, usS);
                MessageBox((char *)pDispBuf, MB_CENTER | MB_ICONINFORMATION|MB_COLOR_YELLOW | MB_NOKEY, 0);
            }
        }
    }


    if (0 == apCount)
    {
        memset(pDispBuf, 0, sizeof(pDispBuf));
        sprintf((char *)pDispBuf, "\n%s", TIP_WIFI_NO_AVAILABLE);
        MessageBox((char *)pDispBuf, MB_CENTER | MB_ICONINFORMATION|MB_COLOR_YELLOW | MB_ANYKEY, 3000);
        // FUN_IN;
        return TY_ERR;
    }

    //�����wifi�������ϣ�����wifi������ֲ���б���ǰ��
    ulStartTime = Lib_SysGetTimer();
    while (1)
    {
        unsigned char ucFlag = 0;

        //�鿴��ǰ���ӵ�wifi
        WIFI_INF curWifi;
        memset(&curWifi, 0, sizeof(WIFI_INF));
        sRC = GetLinkWifi(&curWifi);
        if (TY_OK == sRC)
        {
            // FUN_IN;
            usCurSSIDLen = strlen((const char *)curWifi.m_ausSSID);

            //�����wifi�������ϣ�����wifi������ֲ���б���ǰ��
            for (int i=0; i<apCount; i++)
            {
                if ((0 == memcmp(curWifi.m_ausSSID, wifiInfo[i].m_ausSSID, usCurSSIDLen))
                    && (strlen((const char *)wifiInfo[i].m_ausSSID) == usCurSSIDLen))
                {
                    // FUN_IN;
                    ucFlag = 1;
                    if (0 != i)
                    {
                        WIFI_INF tempWifi ;
                        memcpy(&tempWifi, &wifiInfo[0], sizeof(WIFI_INF));
                        memcpy(&wifiInfo[0], &wifiInfo[i], sizeof(WIFI_INF));
                        memcpy(&wifiInfo[i], &tempWifi, sizeof(WIFI_INF));
                    }
                    break;
                }
            }

            if (!ucFlag)
            {
                //����б���û������wifi��ֱ�Ӳ���
                for (int i=apCount-1; i>=0; i--)
                {
                    memcpy(&wifiInfo[i+1], &wifiInfo[i], sizeof(WIFI_INF));
                }
                memcpy(&wifiInfo[0], &curWifi, sizeof(WIFI_INF));
                apCount++;
                ucFlag = 1;
                break;
            }

            //�����ӵ�wifi�ö���ֱ���˳�
            if (ucFlag)
            {
                // FUN_IN;
                break;
            }
        }
        else
        {
            //δ����ֱ���˳�
            break;
        }
    }

    // TRACE("=usCnt: %d==\r\n", apCount);

    sCurrentIndex = 0;  //���б�����
    sLastIndex = -2;
    ucPageIndex = 0;
    ucPageMax = ((apCount-1)/DISP_NET_NUMS)+1;

    Lib_LcdDrowArea(RGB565_WHITE, 0, BAR_HEIGTH, LCD_W, LCD_H-BAR_HEIGTH);

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    ulStartTime = Lib_SysGetTimer();
    uiRefreshTime = Lib_SysGetTimer()-1000;
    while (1)
    {
        //ÿ��1000msˢ��һ��
        if (IS_TIME_OUT(uiRefreshTime, 1000))
        {
            uiRefreshTime = Lib_SysGetTimer();

            //��鵱ǰwifi����״̬
            WIFI_INF curWifi;
            sRC = GetLinkWifi(&curWifi);
            if (TY_OK == sRC)
            {
                ucConnectF = TRUE;
            }
            else
            {
                ucConnectF = false;
            }
        }

        //ˢ�µ�ǰҳwifi�б�
        if ((sCurrentIndex != sLastIndex))
        {
            sLastIndex = sCurrentIndex;
            ucPageIndex = sCurrentIndex/DISP_NET_NUMS;
            memset(pDispBuf, 0, 100);
            sprintf((char *)pDispBuf, "%s [%02d/%02d]", TIP_WIFI_AP_LIST, ucPageIndex+1, ucPageMax);
            DRAW_TITLE((const char *)pDispBuf);
            DRAW_LIST();
            for (int i = 0; i < DISP_NET_NUMS; i++)
            {
                if ((sCurrentIndex / DISP_NET_NUMS) * DISP_NET_NUMS + i > apCount - 1)
                {
                    break;
                }
                //ѡ������Ҫ����
                if (i == (sCurrentIndex % DISP_NET_NUMS))
                {
                    ucDispMode = DISP_MODE_REVERSE;
                }
                else
                {
                    ucDispMode = DISP_MODE_NORMAL;
                }
                UIWifiNetInfoDisp(wifiInfo[(sCurrentIndex / DISP_NET_NUMS) * DISP_NET_NUMS + i], MAX_COM_LINES-DISP_NET_NUMS-1 + i, ucDispMode);
            }

            memset(aucCurSSID, 0, sizeof(aucCurSSID));
            usCurSSIDLen = strlen((const char *)wifiInfo[sCurrentIndex].m_ausSSID);
            memcpy(aucCurSSID,wifiInfo[sCurrentIndex].m_ausSSID, usCurSSIDLen);


            if (ucConnectF && (sCurrentIndex < DISP_NET_NUMS))
            {
                //ѡ�е�һ��ҵ�һ���������У�ˢ��ͼ��Ϊ����
                Lib_LcdDrowArea(BACK565_MENU2, LCD_W - 30, (BAR_HEIGTH + 1*LINE_HEIGTH+5), 20,16);
                Lib_LcdDispIcon(E_ID_WIFI_CONNECTED, (LCD_W - 30), (BAR_HEIGTH + 1*LINE_HEIGTH+5), BACK565_GREEN, BACK565_MENU2);
            }

            stWiFiButtonOptions leftButtontOpt = { TIP_CLR_CHA, TIP_DEL_CHA,
                                                   RGB565_WHITE, 0x6329, RGB565_RED, RGB565_WHITE};
            stWiFiButtonOptions rightButtontOpt = { TIP_OK_CHA, TIP_CON_CHA,
                                                    RGB565_WHITE, BACK565_GREEN, BACK565_YELLOW, RGB565_WHITE};

            if (ucConnectF && (0 == sCurrentIndex))
            {
                rightButtontOpt.OptionName = TIP_CFG_CHA;
                rightButtontOpt.OptForeColor = BACK565_GREEN;
            }

            sRC = CreatButtonOptions(&leftButtontOpt, &rightButtontOpt);
            if (TY_OK != sRC)
            {
                return sRC;
            }
        }
        sRC = UIWaitKey(100, 0);
        if (UI_INPUT_TIMEOUT != sRC)
        {
            ulStartTime = Lib_SysGetTimer();
        }

        if (IS_TIME_OUT(ulStartTime, 60 * 1000))
        {
            return UI_INPUT_TIMEOUT;
        }

        switch (sRC)
        {
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
            //ѡ��ָ����
            if (((unsigned char)sRC & 0x0f) <= DISP_NET_NUMS)
            {
                if ((sCurrentIndex / DISP_NET_NUMS) * DISP_NET_NUMS + (unsigned char)(sRC & 0x0f) - 1 < apCount)
                {
                    sCurrentIndex = (sCurrentIndex / DISP_NET_NUMS) * DISP_NET_NUMS;
                    sCurrentIndex += (unsigned char)(sRC & 0x0f) - 1;
                }
            }
            break;

        case UI_INPUT_UP:
            if (ucPageIndex)
            {
                ucPageIndex--;
            }
            else
            {
                ucPageIndex = 0;
            }
            sCurrentIndex = ucPageIndex*DISP_NET_NUMS;
            ///ulStartTime = SysGetTimer();
            break;

        case UI_INPUT_DOWN:
            if (ucPageIndex < ucPageMax - 1)
            {
                ucPageIndex++;
            }
            sCurrentIndex = ucPageIndex*DISP_NET_NUMS;
            ///ulStartTime = SysGetTimer();
            break;

        case UI_INPUT_ENTER:
            // TRACE("ucConnectF:%d sCurrentIndex:%d", ucConnectF, sCurrentIndex);
            if (ucConnectF && (0 == sCurrentIndex))
            {
                //ѡ�е��ǵ�һ��ҵ�һ���Ѿ����ӣ�ȷ�ϼ�չʾ�����б�
                sRC = WifiConfigInfo(iTimeout);

                //����ʧ�ܣ�ֱ�ӷ��أ���Ҫ����ˢ���б�
                if ((sRC == NET_EXEC_FAIL)||(sRC == TY_OK))
                {
                    return sRC;
                }
            }
            else
            {
                //ȷ�ϼ�����
                //todo gx �Ƿ���Ҫ֧�����ּ�
                if (sCurrentIndex < apCount)
                {
                    //ȷ�ϼ�wifi����
                    sRC = UIWifiSelectNet(iTimeout, wifiInfo[sCurrentIndex]);

                    //����ʧ�ܣ�ֱ�ӷ��أ���Ҫ����ˢ���б�
                    if ((sRC == NET_EXEC_FAIL)||(sRC == TY_OK))
                    {
                        return sRC;
                    }
                }
            }

            sLastIndex = -2;
            break;


        case UI_INPUT_CLEAR:
            sLastIndex = -2;
            UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
            UITextAlign(ALIGN_M, LCD_OP_Y_S-1, DISP_MODE_NORMAL, TIP_WIFI_FORGET_NETWORK);

            memset(aucTemp, 0, sizeof(aucTemp));
            memcpy(aucTemp, (unsigned char*)aucCurSSID, usCurSSIDLen);

            UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, (const char *)aucTemp);
            if (UI_INPUT_ENTER == UIWaitKey(10000, 0))
            {
                Lib_WifiSetInfo(NET_WIFI_SETTING_DEL_SSID, aucCurSSID, usCurSSIDLen);
                memset(pDispBuf, 0, sizeof(pDispBuf));
                sprintf((char *)pDispBuf, "\n%s", TIP_WIFI_DEL_SUCC);
                MessageBox((char *)pDispBuf, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);
            }
            break;
        case UI_INPUT_CANCEL:
            return UI_INPUT_CANCEL;
        default:
            break;
        }

    }
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiInfoInPut
// ���ܣ�
// ������ucInputClass = 0,�������ƣ� = 1����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIWifiInfoInPut(int iTimeout, unsigned char ucY, unsigned char ucInputClass, unsigned char *pucOutput, unsigned char *pucLen)
{
    short sRC;
    char acParam[WIFI_SSID_MAX_LEN * 2 + 1], acDisplayBuff[WIFI_SSID_MAX_LEN * 2 + 1], acLcdDisp[96];
    unsigned char ucZm, ucParamLen, ucInputMethod = 0;

    char *pcMenu = NULL;

    if (ucInputClass > 1)
    {
        return TY_ERR;
    }
    memset(acParam, 0, sizeof(acParam));
    memset(acDisplayBuff, 0, sizeof(acDisplayBuff));

    ucParamLen = *pucLen;
    if (ucParamLen > 0)
    {
        if (ucParamLen > WIFI_SSID_MAX_LEN)
        {
            return TY_ERR;
        }
        memcpy(acParam, pucOutput, ucParamLen);
    }

    while (1)
    {
        // ���滹����ʾSSID, ȥ��ȫ�����
        //UIClearAllScreenRam();
        if (0 == ucInputClass)
        {
            pcMenu = TIP_WIFI_INPUT_SSID;
        }
        else
        {
            pcMenu = TIP_WIFI_INPUT_PASS;
        }


        DRAW_TITLE(pcMenu);

        // TRACE("ucParamLen=%d\n", ucParamLen);

        memset(acLcdDisp, 0, sizeof(acLcdDisp));
        //������ʾ��Ssid����
        memcpy(acDisplayBuff, acParam, ucParamLen);

        if (0 == ucInputClass)
        {
            if (WIFI_SSID_MAX_LEN != ucParamLen)
            {
                acDisplayBuff[ucParamLen] = '_';//�ַ���������
                acDisplayBuff[ucParamLen + 1] = 0;//�ַ���������
            }
            else
            {
                acDisplayBuff[ucParamLen] = 0;//�ַ���������
            }
        }
        else
        {
            if (WIFI_PWD_MAX_LEN != ucParamLen)
            {
                acDisplayBuff[ucParamLen] = '_';//�ַ���������
                acDisplayBuff[ucParamLen + 1] = 0;//�ַ���������
            }
            else
            {
                acDisplayBuff[ucParamLen] = 0;//�ַ���������
            }
        }

        memcpy(acLcdDisp, acDisplayBuff, strlen(acDisplayBuff));

        {
            unsigned short *pBuf;
            unsigned int Bufsize;
            WIDGET_TEXT Text = { 0 };
            Bufsize = 0xb000;
            int uiTmpLen;

            pBuf = (unsigned short *)Lib_malloc(Bufsize);
            if (pBuf == NULL)
            {
                return TYERR_OUT_OF_MEMORY;
            }

            Text.w = 700;
            Text.h = LINE_HEIGTH;

            Text.Align = ALIGN_M;
            Text.ForegroundColorText = DEFAULT_FORG_COLOR;
            Text.BackgroundColorText = BACK565_GRAY;
            Text.pText = (unsigned char *)acLcdDisp;
            Text.TextLen = strlen((const char *)Text.pText);

            Text.FontTextCn = 0x1414;
            Text.FontTextEn = 0x0a14;
            while(1)
            {
                uiTmpLen = Lib_LcdGetTextWidth(Text.pText, Text.TextLen, Text.FontTextCn);
                if (uiTmpLen >0)
                {
                    if (uiTmpLen < 260)
                    {
                        break;
                    }
                    Text.FontTextEn -= 0x0002;
                    Text.FontTextCn -= 0x0002;
                }
                else
                {
                    goto RESULT;
                }


            }

            Text.w = 320-50;
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 50, BAR_HEIGTH+LINE_HEIGTH*ucY, Text.w, Text.h);

            Text.w = 50;
            Text.h = LINE_HEIGTH;
            Text.Align = ALIGN_M;
            Text.ForegroundColorText = BACK565_YELLOW;
            Text.BackgroundColorText = BACK565_GRAY;

            Text.FontTextEn = FONT_10X20;
            Text.FontTextCn = FONT_20X20;
            if (ucInputMethod)
            {
                Text.pText = (unsigned char *)TIP_CHA;
            }
            else
            {
                Text.pText = (unsigned char *)TIP_NUM;
            }
            Text.TextLen = strlen((const char *)Text.pText);
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 0, BAR_HEIGTH+LINE_HEIGTH*ucY, Text.w, Text.h);


RESULT:
            if (pBuf)
            {
                Lib_free(pBuf);
            }
        }

        {
            unsigned short *pBuf;
            unsigned int Bufsize;
            Bufsize = 0x4000;

            pBuf = (unsigned short *)Lib_malloc(Bufsize);
            if (pBuf == NULL)
            {
                return TYERR_OUT_OF_MEMORY;
            }

            WIDGET_TEXT Text = { 0 };

            Text.w = 60;
            Text.h = LINE_HEIGTH - 6;
            Text.FontTextEn = FONT_10X20;
            Text.FontTextCn = FONT_20X20;
            Text.Align = ALIGN_M;

            Text.ForegroundColorText = RGB565_WHITE;
            Text.BackgroundColorText = BACK565_YELLOW;
            Text.pText = (unsigned char *)TIP_CHA;
            Text.TextLen = strlen((const char *)Text.pText);
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 60, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, Text.w, Text.h);
            Lib_LcdDrowArea(BACK565_YELLOW, 60, BAR_HEIGTH + LINE_HEIGTH * 6 + 2 + 24, Text.w, 2);

            Text.w = 160;
            Text.h = LINE_HEIGTH - 4;
            Text.ForegroundColorText = RGB565_BLACK;
            Text.BackgroundColorText = RGB565_WHITE;
            Text.pText = (unsigned char *)TIP_CHA_NUM;
            Text.TextLen = strlen((const char *)Text.pText);
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 110, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, Text.w, Text.h);

            if (pBuf)
            {
                Lib_free(pBuf);
            }
        }

        Lib_LcdRefresh();
        sRC = UIWaitKey(iTimeout, 1);
        // TRACE("sRC=0x%x\n", sRC);

        if (UI_INPUT_CANCEL == sRC)
        {
            return sRC;
        }
        else if (UI_INPUT_TIMEOUT == sRC)
        {
            //��ʱ�˳�
            return sRC;
        }
        else if (UI_INPUT_ZM == sRC)
        {
            ucInputMethod = (0 == ucInputMethod) ? 1 : 0;
        }
        else if (UI_INPUT_CLEAR == sRC)
        {
            if (ucParamLen > 0)
            {
                ucParamLen--;
            }
        }
        else if (UI_INPUT_ENTER == sRC)
        {
            *pucLen = ucParamLen;
            memcpy(pucOutput, acParam, ucParamLen);
            return TY_OK;
        }
        //Ӣ������
        else if (1 == ucInputMethod)
        {
            if (0 == ucInputClass)
            {
                if (ucParamLen >= WIFI_SSID_MAX_LEN)
                {
                    continue;
                }
            }
            else
            {
                if (ucParamLen >= WIFI_PWD_MAX_LEN)
                {
                    continue;
                }
            }

            if ((sRC >= '0') && (sRC <= '9'))
            {
                KbSetKey((unsigned char)sRC);
                sRC = KbWaitAsc(&ucZm, iTimeout, 4);

                if (KB_RETURN_OK == sRC)
                {
                    acParam[ucParamLen++] = ucZm;
                }
            }
        }
        else if ((sRC >= '0') && (sRC <= '9'))
        {
            if (0 == ucInputClass)
            {
                if (ucParamLen >= WIFI_SSID_MAX_LEN)
                {
                    continue;
                }
            }
            else
            {
                //��������PWD���Ϊ32
                if (ucParamLen >= WIFI_PWD_MAX_LEN)
                {
                    continue;
                }
            }

            acParam[ucParamLen++] = sRC;
        }
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiLinkActNoCofig
// ���ܣ�ִ��wifi����(�������ã�ֱ��wifi����)
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIWifiLinkActNoCofig(unsigned int iTimeout, unsigned char *pucSsid, unsigned char ucSsidLen, unsigned char *pucPwd, unsigned char ucPwdLen)
{
    unsigned char ucMode = 2;
//  unsigned short usCurSSIDLen;
    unsigned short usS;
    unsigned int uiStartTime;
    unsigned int uiRefreshTime;
    char acDisBuff[48] = {0};
    short sRC;

    // FUN_IN;

    memset(acDisBuff, 0, sizeof(acDisBuff));
    sprintf(acDisBuff, "\n%s", TIP_PLEASE_WAIT);
    MessageBox(acDisBuff, MB_CENTER |MB_COLOR_YELLOW| MB_ICONINFORMATION | MB_NOKEY, 0);

    usS = 60;
    sRC = CheckWiFiFree(&usS);
    if (sRC != TY_OK)
    {
        return sRC;
    }

    // ����AP
    Lib_WifiConnectAp((unsigned char *)"Infra", (unsigned char *)"WPA", (unsigned char *)"NONE", (char *)pucSsid, pucPwd);

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    uiStartTime = Lib_SysGetTimer();
    uiRefreshTime = Lib_SysGetTimer() - 200;
    while (1)
    {
        WIFI_INF wifiInfo;
        sRC = GetLinkWifi(&wifiInfo);
        if((TY_OK == sRC) || (TYERR_TIMEOUT == sRC))
        {
            break;
        }

        if (KB_CANCEL == KbReadKey())   // ȡ����
        {
            return UI_INPUT_CANCEL;
        }

        if ((NET_EXEC_TIMEOUT == sRC) || (IS_TIME_OUT(uiStartTime, WIFI_SET_NET_TIMEOUT))) // ��ʱ
        {
            return TYERR_TIMEOUT;
        }

        if (IS_TIME_OUT(uiRefreshTime, 200))
        {
            uiRefreshTime = Lib_SysGetTimer();
            WifiAPDisplay(pucSsid, &ucMode, ucSsidLen, DISP_MODE_NORMAL);
        }
    }

    // TRACE("UIWifiLinkActNoCofig src:%d", sRC);
    if( TY_OK == sRC)
    {
        memset(acDisBuff, 0, sizeof(acDisBuff));
        sprintf(acDisBuff, "\n%s", TIP_WIFI_CONNECT_SUCC);
        MessageBox(acDisBuff, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);

        TerminalParamSet(WIFI_SSID_BIT, pucSsid, strlen((char*)pucSsid));
        TerminalParamSet(WIFI_SSID_BIT, pucPwd, strlen((char*)pucPwd));

    }
    else
    {
        memset(acDisBuff, 0, sizeof(acDisBuff));
        sprintf(acDisBuff, "\n%s", TIP_WIFI_CONNECT_FAIL);
        MessageBox(acDisBuff, MB_CENTER | MB_COLOR_RED | MB_ICONERROR | MB_ANYKEY, 3000);
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiLinkAct
// ���ܣ�ִ��wifi����(wifi����+����)
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIWifiLinkAct(unsigned int iTimeout, WIFI_INF wifiInfo)
{
    char acDisBuff[48] = {0};
    short sRC;

//WAIT_INPUT:

    UIClearAllScreenRam();

    //ȷ��������Ϣ
    DRAW_TITLE(TIP_WIFI_PLEASE_CHECK);
    DRAW_LIST();

    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, BACK565_MENU2);
    memset(acDisBuff, 0, sizeof(acDisBuff));
    sprintf(acDisBuff, "%s:", TIP_WIFI_SSID);
    UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, acDisBuff);
    memset(acDisBuff, 0, sizeof(acDisBuff));
    sprintf(acDisBuff, "%s:", TIP_WIFI_PASS);
    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, acDisBuff);
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_LIST_EN, RGB565_BLACK, DEFAULT_BACK_COLOR);

#if 1
        {
            unsigned short *pBuf;
            unsigned int Bufsize;
            WIDGET_TEXT Text = { 0 };
            Bufsize = 0xb000;
            int uiTmpLen;

            pBuf = (unsigned short *)Lib_malloc(Bufsize);
            if (pBuf == NULL)
            {
                return TYERR_OUT_OF_MEMORY;
            }

            Text.w = 700;
            Text.h = LINE_HEIGTH;
            Text.Align = ALIGN_L;
            Text.ForegroundColorText = DEFAULT_FORG_COLOR;
            Text.BackgroundColorText = RGB565_WHITE;

            Text.pText = (unsigned char *)wifiInfo.m_ausSSID;
            Text.TextLen = strlen((const char *)Text.pText);
            Text.FontTextCn = 0x1414;
            Text.FontTextEn = 0x0a14;
            while (1)
            {
                uiTmpLen = Lib_LcdGetTextWidth(Text.pText, Text.TextLen, Text.FontTextCn);
                if (uiTmpLen >0)
                {
                    if (uiTmpLen < 260)
                    {
                        break;
                    }
                    Text.FontTextEn -= 0x0002;
                    Text.FontTextCn -= 0x0002;
                }
                else
                {
                    goto RESULT;
                }
            }

            Text.w = 320;
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 0, BAR_HEIGTH+LINE_HEIGTH*2, Text.w, Text.h);

            uiTmpLen = 0;
            Text.w = 700;
            Text.pText = (unsigned char *)wifiInfo.m_aucPass;
            Text.TextLen = strlen((const char *)Text.pText);
            Text.FontTextCn = 0x1414;
            Text.FontTextEn = 0x0a14;
            while (1)
            {
                uiTmpLen = Lib_LcdGetTextWidth(Text.pText, Text.TextLen, Text.FontTextCn);
                if (uiTmpLen >0)
                {
                    if (uiTmpLen < 260)
                    {
                        break;
                    }
                    Text.FontTextEn -= 0x0002;
                    Text.FontTextCn -= 0x0002;
                }
                else
                {
                    goto RESULT;
                }
            }

            Text.w = 320;
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 0, BAR_HEIGTH+LINE_HEIGTH*4, Text.w, Text.h);

RESULT:
            if (pBuf)
            {
                Lib_free(pBuf);
            }
        }
#endif
    stWiFiButtonOptions leftButtonOpt = { TIP_UD_CHA, TIP_SET_CHA,
                                          RGB565_WHITE, DEFAULT_FORG_COLOR, DEFAULT_FORG_COLOR, RGB565_WHITE};
    stWiFiButtonOptions rightButtontOpt = { TIP_OK_CHA, TIP_CON_CHA,
                                            RGB565_WHITE, BACK565_GREEN, BACK565_GREEN, RGB565_WHITE};

    sRC = CreatButtonOptions(&leftButtonOpt, &rightButtontOpt);
    if (TY_OK != sRC)
    {
        return sRC;
    }

    while (1)
    {
        sRC = UIWaitKey(iTimeout, 1);
        if (UI_INPUT_ENTER == sRC)
        {
            break;
        }
        else if (UI_INPUT_CANCEL == sRC || UI_INPUT_TIMEOUT == sRC)
        {
            return sRC;
        }
    }

    return UIWifiLinkActNoCofig(iTimeout, wifiInfo.m_ausSSID, strlen((const char *)wifiInfo.m_ausSSID),
        wifiInfo.m_aucPass, strlen((const char *)wifiInfo.m_aucPass));
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiNetInfoDisp
// ���ܣ���ʾwifi�б�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIWifiNetInfoDisp(WIFI_INF wifiInfo, unsigned char ucY, unsigned char ucDispMode)
{
//  unsigned char ucSsidLen;
    signed char cRssi, cEnc;
//  char *pcWifiIcon = NULL;
    unsigned char aucTemp[128] = {0};
    unsigned short usRgbForeTmp;
    unsigned short usRgbBackTmp;
    unsigned char ucIconId;

    // FUN_IN;

//  ucSsidLen = strlen(wifiInfo.m_ausSSID);
    cEnc =wifiInfo.m_aucEncryptType;
    cRssi = wifiInfo.m_aucSignalLevel;

    // TRACE("\r\n%s   Enc: %d Rssi: %d", wifiInfo.m_ausSSID, cEnc, cRssi);

    //wifi������ʾ��Ҫ�÷Ǹ�ʽ����ʾ
    //UIClearRect(0, ucY+1, LCD_MAX_SEG, 1);
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char*)aucTemp, "%1d.%s%s", ucY, wifiInfo.m_ausSSID, "      ");//���
    //memcpy(aucTemp+strlen((char*)aucTemp), wifiInfo.m_ausSSID, strlen((char*)wifiInfo.m_ausSSID));
    if (ucY%2)
    {
        usRgbBackTmp = BACK565_MENU2;
    }
    else
    {
        usRgbBackTmp = DEFAULT_BACK_COLOR;
    }
    usRgbForeTmp = RGB565_BLACK;

    if (DISP_MODE_NORMAL != ucDispMode)
    {
        usRgbForeTmp = DEFAULT_FORG_COLOR;
        Lib_LcdParaSet(LCD_W, LINE_HEIGTH, 0x0a14, usRgbForeTmp, usRgbBackTmp);
    }
    else
    {
        Lib_LcdParaSet(LCD_W, LINE_HEIGTH, 0x0a14, usRgbForeTmp, usRgbBackTmp);
    }
    UITextAlign(ALIGN_L, ucY, DISP_MODE_NORMAL, (char*)aucTemp);
    DRAW_DEFAULT();

    if (ucDispMode == DISP_MODE_REVERSE)
    {
        // TRACE("UIWifiNetInfoDisp %d row show reverse", ucY);
    }
    else
    {
        // TRACE("UIWifiNetInfoDisp %d row show normal", ucY);
    }

    ucIconId = 0;
    if (cRssi == WIFI_RSSI_MIN_VAL)
    {
        //���ź�
        ucIconId = E_ID_WIFI_01;
//      pcWifiIcon = (char*)IconWifi0;
    }
    else
    {
        if (cRssi < -100)
        {
            //���ź�
            ucIconId = E_ID_WIFI_01;
//          pcWifiIcon = (char*)IconWifi0;
        }
        else if (cRssi < -85)
        {
            ucIconId += E_ID_WIFI_11;
            //pcWifiIcon = (char*)((cEnc>0)?IconWifi1Lock:IconWifi1);
//          pcWifiIcon = (char*)IconWifi1;
        }
        else if (cRssi < -70)
        {
            ucIconId += E_ID_WIFI_12;
            //pcWifiIcon = (char*)((cEnc>0)?IconWifi2Lock:IconWifi2);
//          pcWifiIcon = (char*)IconWifi2;
        }
        else if (cRssi < 0)
        {
            ucIconId += E_ID_WIFI_13;
            //pcWifiIcon = (char*)((cEnc>0)?IconWifi3Lock:IconWifi3);
//          pcWifiIcon = (char*)IconWifi3;
        }
        else
        {
            ucIconId += E_ID_WIFI_13;
            //pcWifiIcon = (char*)((cEnc>0)?IconWifi3Lock:IconWifi3);
//          pcWifiIcon = (char*)IconWifi3;
        }
    }

    Lib_LcdDispIcon(ucIconId, (LCD_W - 30), (BAR_HEIGTH + ucY*LINE_HEIGTH+5), usRgbForeTmp, usRgbBackTmp);
    //UIIcon(LCD_W - 30, BAR_HEIGTH + ucY*LINE_HEIGTH+5, 20, 20, DISP_MODE_NORMAL, (unsigned char*)pcWifiIcon);


    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIWifiSelectNet
// ���ܣ�����wifi�������wifi����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short UIWifiSelectNet(int iTimeout, WIFI_INF wifiInfo)
{
    unsigned char aucSsid[WIFI_SSID_MAX_LEN + 1];
    unsigned char aucPwd[WIFI_PWD_MAX_LEN * 2 + 1], ucPwdLen, ucSsidLen;
	unsigned char aucRecPwd[WIFI_SSID_MAX_LEN * 2];
	unsigned short usRecLen;
    short sRC;
    char cEnc;

    // TRACE("UIWifiSelectNet");

	//��ѯ���봫�����������󳤶�
	usRecLen = sizeof(aucRecPwd);
	memset(aucRecPwd, 0x00, sizeof(aucRecPwd));
    memset(aucSsid, 0x00, sizeof(aucSsid));
    cEnc = wifiInfo.m_aucEncryptType;
    ucSsidLen = strlen((const char *)wifiInfo.m_ausSSID);
    memcpy(aucSsid, wifiInfo.m_ausSSID, ucSsidLen);
	memcpy(aucRecPwd, wifiInfo.m_ausSSID, ucSsidLen);

    ucPwdLen = strlen((const char *)wifiInfo.m_aucPass);
    // TRACE("ucPwdLen:%d cEnc:%d", ucPwdLen, cEnc);
    
    
    //TRACEBUF(wifiInfo.m_aucPass, ucPwdLen);

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, (char*)aucSsid);

    //����AP���ӵ�ʱ���Զ�չʾ���ܵĽ��棬�û��Լ��ж��費��Ҫ����
    //if (!cEnc || ucPwdLen != 0)
    if (ucPwdLen != 0)
    {
        sRC = UIWifiLinkAct(WIFI_INPUT_TIMEOUT, wifiInfo);
    }
    else
    {
  		//����SSID���ж��Ƿ���Ҫ��������
		sRC = Lib_WifiGetInfo(NET_WIFI_QUERY_SSID, aucRecPwd, &usRecLen);
		//��¼�д�����Ӧ������
		if (sRC == TY_OK)
		{
			// ������������
			sRC = UIWifiInfoInPut(WIFI_INPUT_TIMEOUT, 3, 1, aucRecPwd, (unsigned char *)&usRecLen);
			if (TY_OK != sRC)
			{
				// FUN_IN;
				return TY_ERR;
			}

			aucRecPwd[usRecLen] = 0;
            memcpy(wifiInfo.m_aucPass, aucRecPwd, usRecLen+1);
			// ����AP
			sRC = UIWifiLinkAct(WIFI_INPUT_TIMEOUT, wifiInfo);
		}
		else
		{
		    // ����AP����
            memset(aucPwd, 0, sizeof(aucPwd));
            sRC = UIWifiInfoInPut(WIFI_INPUT_TIMEOUT, 3, 1, aucPwd, &ucPwdLen);
            if (TY_OK != sRC)
            {
                // FUN_IN;
                return TY_ERR;
            }
            // ����AP
            memcpy(wifiInfo.m_aucPass, aucPwd, ucPwdLen);
            sRC = UIWifiLinkAct(WIFI_INPUT_TIMEOUT, wifiInfo);
        }
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// ���ƣ�WifiQrInfoDeal
// ���ܣ��Ӷ�ά���л�ȡ����������Ϣ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
__attribute__((unused)) static short WifiQrInfoDeal(const unsigned char *pucSource, unsigned char *pucSsid, unsigned char *pucSsidLen, unsigned char *pucPwd, unsigned char *pucPwdLen)
{
    //    short sRC;
    unsigned char *pStr;
    unsigned int uiDelta;
//  unsigned char i;
    unsigned char ucBufLen, aucBuf[40];

    if (NULL == strstr((char*)pucSource, QRCODE_WIFI_INFO_STR_A) || NULL == strstr((char*)pucSource, QRCODE_WIFI_INFO_STR_B) ||
        NULL == strstr((char*)pucSource, QRCODE_WIFI_INFO_STR_C)
        )
    {
        return TY_ERR;
    }

    //��ȡSSID
    pStr = (unsigned char*)(strstr((char*)pucSource, QRCODE_WIFI_INFO_STR_C) + strlen(QRCODE_WIFI_INFO_STR_C));
    uiDelta = ty_strcspn((char*)pStr, QRCODE_WIFI_INFO_STR_D);
    if (uiDelta > WIFI_SSID_MAX_LEN)
    {
        return TY_ERR;
    }
    *pucSsidLen = uiDelta;
    memcpy(pucSsid, pStr, uiDelta);

    //��ȡPWD����Щ��������ʹ�á������˴����ȹ��˵�
    pStr = (unsigned char*)(strstr((char*)pucSource, QRCODE_WIFI_INFO_STR_B) + strlen(QRCODE_WIFI_INFO_STR_B));
    uiDelta = ty_strcspn((char*)pStr, QRCODE_WIFI_INFO_STR_D);
    //
    memcpy(aucBuf, pStr, uiDelta);
    ucBufLen = 0;

#if 1
    //��Щ��������ʹ�á������˴����ȹ��˵���ȥ��ǰ��ġ���
    if ((0x22 == aucBuf[0]) && (0x22 == aucBuf[uiDelta-1]))
    {
        ucBufLen = uiDelta - 2;
        memcpy(pucPwd, aucBuf+1, ucBufLen);
    }
    else
    {
        ucBufLen = uiDelta;
        memcpy(pucPwd, aucBuf, ucBufLen);
    }
#else
    for (i = 0; i < uiDelta; i++)
    {
        if (0x22 != aucBuf[i])
        {
            *pucPwd++ = aucBuf[i];
            ucBufLen++;
        }
    }
#endif

    if (ucBufLen > WIFI_PWD_MAX_LEN)
    {
        return TY_ERR;
    }
    *pucPwdLen = ucBufLen;

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�WifiAPDisplay
// ���ܣ���ǰ��
// ������*pucMode=1����ʾ�����ӵ�wifi��*pucMode=2����ʾ��������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static void WifiAPDisplay(const unsigned char *pSSid, unsigned char *pucMode, unsigned char ucSsidLen, unsigned char ucDispMode)
{
//  unsigned short ucRecSsidLen;
    short sRC;
    static unsigned char ucCircle = 0;
    unsigned char   ucNowStuats;
//  int iLen;

    //����ʱ��ʾ�Ѿ���������AP
    if (*pucMode == 1)
    {
        WIFI_NET_INFO wifiNetInfo;
        sRC = GetLinkWifiConnectInfo(&wifiNetInfo);
        //�Ѿ�������WIFI
        if (sRC == TY_OK)
        {
            ucNowStuats = uiWiFiConnet; //������
            WIFI_INF wifiInfo;
            sRC = GetLinkWifi(&wifiInfo);
            if (sRC == TY_OK)
            {
//                iLen = 0;
                //UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, (char*)wifiInfo.m_ausSSID);
                Lib_LcdDispIcon(E_ID_WIFI_CONNECTED, LCD_MAX_SEG-13, 1, BACK565_GREEN, BACK565_GRAY);
                //UIIcon(LCD_MAX_SEG-13, 1, 13, 1, DISP_MODE_NORMAL, (unsigned char*)IconWifiConnected);
            }
        }
        else
        {
            ucNowStuats = uiWiFiDisConnet;  //δ����
            MessageBox(TIP_WIFI_UNABLE_CONNECT, MB_CENTER |MB_COLOR_YELLOW| MB_ICONINFORMATION | MB_NOKEY, 0);
        }
    }
    //WIFI����ʱ���б�
    else
    {
        ucNowStuats = uiWiFiConneting; //������
//      ucRecSsidLen = ucSsidLen;
        //UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, (const char*)pSSid);
        MessageBox(TIP_WIFI_CONNECTIONG, MB_CENTER |MB_COLOR_YELLOW| MB_ICONINFORMATION | MB_NOKEY, 0);
    }

    //���� ucNowStuats �� ucCircle�ж��Ƿ���1��
    if ((ucNowStuats == uiWiFiConnet) || (ucNowStuats == uiWiFiDisConnet))
    {
        //��ǰ״̬�ı�
        if (ucCircle != ucNowStuats)
        {
            UIClearRect(0, 1, LCD_MAX_SEG, 1);
            ucCircle = ucNowStuats;
        }
    }
}

#endif

