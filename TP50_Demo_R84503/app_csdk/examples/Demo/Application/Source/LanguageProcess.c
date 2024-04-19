//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������ʵ�ֶ�������ʾ����
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------
#include "LanguageProcess.h"

#include "Common.h"
#include "Drv.h"
#include "Language.h"
#include "LanguageResource.h"
#include "ParamManage.h"

typedef struct tagLanguageFileInfo {
    unsigned char m_ucLanguage;
    char *m_pscFileName;
    char *m_pscFontFileName;
    unsigned long m_ulFontFileSize;
} LANGUAGE_FILE_INFO_ST;

LANGUAGE_FILE_INFO_ST g_astLangFileInfo[] = {
    {ENGLISH_ID, "language-en-US.xml", "syht_bb4171_Latin.ttf", 150 * 1024},
    {PORTUGUESE_ID, "language-pt-BR.xml", "syht_bb4171_Latin.ttf", 150 * 1024},
    {FARSI_ID, "language-fa-IR.xml", "IRANYekanMobileBold(FaNum).ttf", 100 * 1024},
};

unsigned char g_ucLanguage = 0xFF;

//-----------------------------------------------------------------------------
// Name��TopBarTimeFormat
// Function��Callback function that combines the time to be displayed on the status bar based on paucRtcTime
// Parameters��
//              paucRtcTime[in]: the content is the current time, a total of 12 data, in order of the year, month, day, hour, minutes, seconds, each data has two(YYMMDDHHMMSS)
//              paucRtcTimeStr[out]:The time string to be displayed on the status bar, ending with '\0'.
//              ucRtcTimeStrLen[in/out]:The input is the maximum length of data that can be received in the paucRtcTimeStr cache, and the output is the real length of data stored in paucRtcTimeStr
// return��
// Description��
//-----------------------------------------------------------------------------
void TopBarTimeFormat(unsigned char *paucRtcTime, unsigned char *paucRtcTimeStr, unsigned char *ucRtcTimeStrLen) {
    unsigned char ucRtcTime[20] = {0};

    if (paucRtcTime == NULL) {
        FUN_IN_ERR;
        return;
    }

    // Here you need to convert the paucRtcTime to the desired format and fill it into paucRtcTimeStr
    memcpy(ucRtcTime, "2020-01-01 00:00:00", strlen("2020-01-01 00:00:00"));

    ucRtcTime[2] = paucRtcTime[0];
    ucRtcTime[3] = paucRtcTime[1];

    ucRtcTime[5] = paucRtcTime[2];
    ucRtcTime[6] = paucRtcTime[3];

    ucRtcTime[8] = paucRtcTime[4];
    ucRtcTime[9] = paucRtcTime[5];

    ucRtcTime[11] = paucRtcTime[6];
    ucRtcTime[12] = paucRtcTime[7];

    ucRtcTime[14] = paucRtcTime[8];
    ucRtcTime[15] = paucRtcTime[9];

    ucRtcTime[17] = paucRtcTime[10];
    ucRtcTime[18] = paucRtcTime[11];

    if (strlen((char *)ucRtcTime) < *ucRtcTimeStrLen) {
        memcpy(paucRtcTimeStr, ucRtcTime, strlen((char *)ucRtcTime));
        *ucRtcTimeStrLen = strlen((char *)ucRtcTime);
    }

    return;
}

// ���ݲ������������Դ��ʼ��
int ResourceInit(void) {
    Lib_SetInfo(E_LANG_TYPE, &g_ucLanguage, sizeof(unsigned char));

    Lib_SetInfo(E_FONT_NAME, g_astLangFileInfo[g_ucLanguage].m_pscFontFileName, strlen(g_astLangFileInfo[g_ucLanguage].m_pscFontFileName));

    Lib_SetInfo(E_FONT_SIZE, &g_astLangFileInfo[g_ucLanguage].m_ulFontFileSize, sizeof(unsigned long));

    Lib_SetInfo(E_MENU_XML_NAME, g_astLangFileInfo[g_ucLanguage].m_pscFileName, strlen(g_astLangFileInfo[g_ucLanguage].m_pscFileName));

    unsigned char len = 0;
    int timeZone = 0;
    TerminalParamGet(TIME_ZONE_BIT, &timeZone, &len);
    Lib_SetInfo(E_TIME_ZONE, &timeZone, sizeof(timeZone));

    unsigned char NTPServer[NETWORK_ADDR_SIZE] = {0};
    TerminalParamGet(NTP_SERVER_BIT, NTPServer, &len);
    Lib_SetInfo(E_NTP_SERVER, NTPServer, sizeof(NTPServer));

    Lib_SetInfo(E_APP_VERSION, APP_VERSION, strlen(APP_VERSION));

    char acVersionBuffer[64] = {0x00};
    unsigned short usVerInfoLen = 0;
    usVerInfoLen = sizeof(acVersionBuffer);
    Lib_EmvGetLibVersion(acVersionBuffer, &usVerInfoLen);
    if (usVerInfoLen) {
        Lib_SetInfo(E_EMV_LIB_VERSION, acVersionBuffer, usVerInfoLen);
    }

    usVerInfoLen = sizeof(acVersionBuffer);
    memset(acVersionBuffer, 0x00, usVerInfoLen);
    GetSelfCheckLibVersion(acVersionBuffer, &usVerInfoLen);
    if (usVerInfoLen) {
        Lib_SetInfo(E_SELFCHECK_LIB_VERSION, acVersionBuffer, usVerInfoLen);
    }
    unsigned char ucParam = GetNetWorkMode();
    Lib_SetInfo(E_NET_MODE, &ucParam, sizeof(ucParam));
    return TY_OK;
}

short LanguageMenuSet(int iTimeout) {
    WIDGET_MENU Menu = {0};
    unsigned short *pBuf;
    unsigned char i;
    unsigned short w;
    unsigned short h;
    unsigned long Bufsize;
    short sRC;
    unsigned char ucLanguage = g_ucLanguage;
    unsigned char aucDispBuf[64];
    unsigned char ucLanguageNum = ITEM_OF(g_astLangFileInfo);

    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, LCD_WIDTH, 30);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, LCD_WIDTH, 180);

    // ע��:����TEXT��MENU�ؼ��������BUF,�����ڴ�����,��Ҫȡ���ֵ
    w = LCD_WIDTH;
    h = 32;

    Bufsize = w * h * 2;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TY_ERR;
    }

    // ��ʾ�����迼����ʼλ��, ���ܳ�����ʾ������320
    w = 300;
    h = 28;
    for (i = 0; i < ucLanguageNum; i++) {
        Menu.w1 = 32;  // seq width
        Menu.w2 = w - Menu.w1;
        Menu.h = h;
        Menu.seq = i + 1;  // ���

        Menu.Align = ALIGN_L;
        memset(aucDispBuf, 0, sizeof(aucDispBuf));
        memcpy(aucDispBuf, " ", strlen(" "));
        Menu.pText = aucDispBuf;
        Menu.TextLen = strlen((const char *)Menu.pText);

        Menu.FontSeq = FONT_10X20;     // �������
        Menu.FontTextEn = FONT_10X20;  // �ı�Ӣ������
        Menu.FontTextCn = FONT_20X20;  // �ı���������

        // �������ǰ��ɫ�ͱ���ɫ
        Menu.ForegroundColorSeq = FORE565_MENU1;
        Menu.BackgroundColorSeq = BACK565_MENU1;

        // �ı�����ǰ��ɫ�ͱ���ɫ
        Menu.ForegroundColorText = FORE565_MENU2;
        Menu.BackgroundColorText = RGB565_WHITE;
        Menu.Mode = 1;

        UiSubMenuGetLayout(Menu.seq, &Menu.x, &Menu.y);

        // ���ɲ˵��ؼ�RGB565
        Lib_LcdCreatMenu(&Menu, pBuf, Bufsize);

        // �˵��Ű沼�ֺ���
        Lib_LcdDispMemcpy(pBuf, Menu.x, Menu.y, w, Menu.h);

        // ��ʾ����ѡ��ͼƬ
        if (i == 0) {
            UIShowBMP(55, 79, "English.bmp");
        } else if (i == 1) {
            UIShowBMP(55, 117, "Portuguese.bmp");
        } else if (i == 2) {
            UIShowBMP(55, 155, "Farsi.bmp");
        }
    }

    Lib_LcdRefresh();
    Lib_free(pBuf);

    while (1) {
        sRC = UIWaitKey(iTimeout, 0);

        // ��������
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case '1':
            case '2':
            case '3':
                ucLanguage = sRC - '1';
                UIText(0, MAX_COM_LINES - 1, DISP_MODE_NORMAL, "%s: %c ", SELECT_LANG, sRC);
                break;

            case UI_INPUT_ENTER:
                if (ucLanguage != g_ucLanguage) {
                    UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, INITIALIZE_LANG);
                    // �л����԰�
                    // sRC = LanguagePackSwitch(ucLanguage);
                    sRC = TY_OK;
                    if (TY_OK == sRC) {
                        g_ucLanguage = ucLanguage;
                        UITextAlign(ALIGN_M, MAX_COM_LINES - 2, DISP_MODE_NORMAL, SETTING_DONE);
                        // �������Բ���
                        SetLanguageParam(&g_ucLanguage, sizeof(g_ucLanguage));
                        UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, TIP_PLEASE_REBOOT_LATER);
                        ResourceInit();

                        UIWaitKey(3000, 1);
                        Lib_Reboot();
                    } else {
                        UITextAlign(ALIGN_M, MAX_COM_LINES - 2, DISP_MODE_NORMAL, INITIALIZE_FAIL);
                    }

                    UIWaitKey(3000, 0);
                }

                return TY_OK;

            default:
                break;
        }
    }

    return TY_OK;
}
