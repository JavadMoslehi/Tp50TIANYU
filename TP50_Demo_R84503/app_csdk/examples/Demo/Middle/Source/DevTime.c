//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ��������豸ʱ��ӿ�
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "DevTime.h"

#include "Common.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "Menu.h"
#include "ParamManage.h"
#include "Power.h"
#include "Ui.h"

static unsigned long s_lastSyncUtcTime = 0;

// ʱ��ֵΪʵ��ʱ�����ı�,��1Сʱ������4�ȷ�
static const stWorldTimeZone s_timeZoneTable[] = {
    {"UTC-12:00", -48},
    {"UTC-11:00", -44},
    {"UTC-10:00", -40},
    {"UTC-09:30", -38},
    {"UTC-09:00", -36},
    {"UTC-08:00", -32},
    {"UTC-07:00", -28},
    {"UTC-06:00", -24},
    {"UTC-05:00", -20},
    {"UTC-04:00", -16},
    {"UTC-03:30", -14},
    {"UTC-03:00", -12},
    {"UTC-02:00", -8},
    {"UTC-01:00", -4},
    {"UTC+00:00", 0},
    {"UTC+01:00", 4},
    {"UTC+02:00", 8},
    {"UTC+03:00", 12},
    {"UTC+03:30", 14},
    {"UTC+04:00", 16},
    {"UTC+04:30", 18},
    {"UTC+05:00", 20},
    {"UTC+05:30", 22},
    {"UTC+05:45", 23},
    {"UTC+06:00", 24},
    {"UTC+06:30", 26},
    {"UTC+07:00", 28},
    {"UTC+08:00", 32},
    {"UTC+08:45", 35},
    {"UTC+09:00", 36},
    {"UTC+09:30", 38},
    {"UTC+10:00", 40},
    {"UTC+10:30", 42},
    {"UTC+11:00", 44},
    {"UTC+12:00", 48},
};

// ��ʾ����ʱ��
void ShowInputTime(unsigned char Y, char *pucIn) {
    unsigned char ucLen = 0, ucPos = 0, i = 0;
    unsigned char aucDisBuf[] = "____-__-__ __:__:__";

    ucLen = strlen(pucIn);
    for (i = 0; i < ucLen; i++) {
        if (i < 4) {
            ucPos = i;
        } else if (i < 6) {
            ucPos = i + 1;
        } else if (i < 8) {
            ucPos = i + 2;
        } else if (i < 10) {
            ucPos = i + 3;
        } else if (i < 12) {
            ucPos = i + 4;
        } else {
            ucPos = i + 5;
        }

        aucDisBuf[ucPos] = pucIn[i];
    }

    //  UIClearRect(0, Y, LCD_MAX_SEG, 1);
    // UITextAlign(ALIGN_L, Y, DISP_MODE_NORMAL, (const char*)aucDisBuf);
    UIText(11, Y, DISP_MODE_NORMAL, (const char *)aucDisBuf);
    UIUpdataRect(0, Y, LCD_MAX_SEG, 1);
}

// ��ʾ��ǰʱ��
void ShowCurTime(unsigned char Y) {
    unsigned char aucTimeBcd[6];
    unsigned char aucTimeStr[12];
    unsigned char aucDisBuf[] = "2019-01-01 00:00:00";

    Lib_GetDateTime(aucTimeBcd);
    BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);

    aucDisBuf[2] = aucTimeStr[0];
    aucDisBuf[3] = aucTimeStr[1];

    aucDisBuf[5] = aucTimeStr[2];
    aucDisBuf[6] = aucTimeStr[3];

    aucDisBuf[8] = aucTimeStr[4];
    aucDisBuf[9] = aucTimeStr[5];

    aucDisBuf[11] = aucTimeStr[6];
    aucDisBuf[12] = aucTimeStr[7];

    aucDisBuf[14] = aucTimeStr[8];
    aucDisBuf[15] = aucTimeStr[9];

    aucDisBuf[17] = aucTimeStr[10];
    aucDisBuf[18] = aucTimeStr[11];

    //  UIClearRect(0, Y, LCD_MAX_SEG, 1);
    // UITextAlign(ALIGN_L, Y, DISP_MODE_NORMAL, (const char*)aucDisBuf);
    UIText(11, Y, DISP_MODE_NORMAL, (const char *)aucDisBuf);
    UIUpdataRect(0, Y, LCD_MAX_SEG, 1);
}

static short UISyncTime(int timeout) {
    unsigned char len = 0;
    int ret = 0;
    int timeZone = 0;
    char server[128] = {0};

    // ����
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_REVERSE, /*MENU_NTP_SYNC*/STRING_RESOURCE_SYNCHRONIZATION);

    // ��ȡ��ǰ������
    ServerParamGet(NTP_SERVER_BIT, (unsigned char *)server, &len);
    UITextSimplify(server, 0, NULL);
    TODOVAR(this below line has been commented by Moslehi becuase of not showing server name)
    //UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, server);
    UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, /*TIP_PLEASE_WAIT*/STRING_RESOURCE_PLEASE_WAIT);

    // ��ȡ��ǰʱ��
    if (TerminalParamGet(TIME_ZONE_BIT, &timeZone, &len) != TY_OK) {
        UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, /*TIP_WAIT_TIMEOUT*/STRING_RESOURCE_WAIT_TIMEOUT);
        return UIWaitKey(3000, 1);
    }

    // �������ʾ�ַ��պ���ntp����������ַ
    ret = Lib_SyncDateTime(server, timeZone, 2000);
    if (ret != TY_OK) {
        UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, /*TIP_SET_FAIL*/STRING_RESOURCE_SET_FAILED);
    } else {
        UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, /*TIP_SET_SUCC*/STRING_RESOURCE_SET_SUCCESS);
    }

    return UIWaitKey(3000, 1);
}

int16_t userInterface_synchronizeDateTime(int32_t timeout) {
return UISyncTime(timeout);
}
static short UITimeZoneSet(int timeout) {
    unsigned char len = 0;
    short sRet = 0;
    int i = 0;
    int timeZone = 0;
    char dispBuf[128] = {0};

    // ����
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_REVERSE,/*MENU_TIME_ZONE*/STRING_RESOURCE_TIME_ZONE);

    while (1) {
        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        // ��ȡ��ǰʱ��
        sRet = TerminalParamGet(TIME_ZONE_BIT, &timeZone, &len);
        if (sRet != TY_OK) {
            snprintf(dispBuf, sizeof(dispBuf), "%s %s", /*MENU_TIME_ZONE*/STRING_RESOURCE_TIME_ZONE, /*TIP_ERROR*/STRING_RESOURCE_ERROR);
            UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, (const char *)dispBuf);
            UIWaitKey(3000, 1);
            return sRet;
        }

        // ��鵱ǰʱ���Ƿ��ڱ���
        len = ARRAY_LENGTH(s_timeZoneTable) ;
        for (i = 0; i < len; i++) {
            if (s_timeZoneTable[i].timeZone == timeZone) {
                break;
            }
        }

        // ʱ������֧�ֵı���
        if (i == len) {
            snprintf(dispBuf, sizeof(dispBuf), "%s %s", /*MENU_TIME_ZONE*/STRING_RESOURCE_TIME_ZONE, /*TIP_ERROR*/STRING_RESOURCE_ERROR);
            UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, (const char *)dispBuf);
            UIWaitKey(3000, 1);
            return TY_ERR;
        }

        // ��ʾ��ǰʱ��
        snprintf(dispBuf, sizeof(dispBuf), "%s: %s", /*TIP_CURRENT_RESULT*/STRING_RESOURCE_CURRENT_RESULT, s_timeZoneTable[i].name);
        UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (const char *)dispBuf);

        // ��ʾ��ȥ����
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, /*TIP_ENTER_TO_EDIT*/STRING_RESOURCE_ENTER_TO_EDIT);
        sRet = UIWaitKey(timeout, 1);
        if (sRet != UI_INPUT_ENTER) {
            return sRet;
        }

        // ��ʾ�����е�ʱ��
        while (1) {
            // ��ʾ��ǰʱ��
            snprintf(dispBuf, sizeof(dispBuf), "%s: %s", /*TIP_CURRENT_RESULT*/STRING_RESOURCE_CURRENT_RESULT, s_timeZoneTable[i].name);
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (const char *)dispBuf);
            UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, /*TIP_ARROW_TO_SET*/STRING_RESOURCE_ARROW_TO_SET);
            UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, /*TIP_O_CONFIRM_X_CANCEL*/STRING_RESOURCE_CONFIRM_X_CANCEL);

            // �ȴ�����
            sRet = UIWaitKey(timeout, 1);
            if (sRet == UI_INPUT_ENTER) {
                UIClearRect(0, 5, LCD_MAX_SEG, MAX_COM_LINES - 5);
                if (TerminalParamSet(TIME_ZONE_BIT, (void *)&s_timeZoneTable[i].timeZone, sizeof(s_timeZoneTable[i].timeZone)) == TY_OK) {
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, /*TIP_SET_SUCC*/STRING_RESOURCE_SET_SUCCESS);
                } else {
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, /*TIP_SET_FAIL*/STRING_RESOURCE_SET_FAILED);
                }

                UIWaitKey(1000, 1);
                return UISyncTime(timeout);
            } else if (sRet == UI_INPUT_UP) {
                i++;
                if (i >= len) {
                    i = 0;
                }
            } else if (sRet == UI_INPUT_DOWN) {
                i--;
                if (i < 0) {
                    i = len - 1;
                }
            } else if (sRet == UI_INPUT_CANCEL || sRet == UI_INPUT_TIMEOUT) {
                break;
            } else {
                continue;
            }
        }
    }

    return sRet;
}

static short UIDateTimeSet(int iTimeout) {
    char acParam[14 + 1] = {0};
    unsigned char aucTimeBcd[7 + 1];
    unsigned short ucParamLen = 0, ucMaxLen = 14;
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char min;
    unsigned char sec;
    short sRC;

    // ����
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);

    // ����ǰ��ɫ�ͱ���ɫ,�ﵽ��ѡ��Ч��
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_REVERSE, TIP_DATE_AND_TIME);
    UIText(ALIGN_L, 2, DISP_MODE_NORMAL, "%s:", TIP_DATE_AND_TIME);
    ShowCurTime(3);

    Lib_LcdRefresh();

    while (1) {
        acParam[ucParamLen] = 0;
        ShowInputTime(4, acParam);

        sRC = UIWaitKey(iTimeout, 1);
        if ((UI_INPUT_CANCEL == sRC) || (UI_INPUT_TIMEOUT == sRC)) {
            return sRC;
        } else if (UI_INPUT_ENTER == sRC) {
            if (ucParamLen < ucMaxLen) {
                continue;
            }

            // ��Ч�Լ��
            year = (acParam[0] - '0') * 1000 + (acParam[1] - '0') * 100 + (acParam[2] - '0') * 10 + (acParam[3] - '0');
            month = (acParam[4] - '0') * 10 + (acParam[5] - '0');
            day = (acParam[6] - '0') * 10 + (acParam[7] - '0');
            hour = (acParam[8] - '0') * 10 + (acParam[9] - '0');
            min = (acParam[10] - '0') * 10 + (acParam[11] - '0');
            sec = (acParam[12] - '0') * 10 + (acParam[13] - '0');
            if (TRUE != DateIsLegal(year, month, day)) {
                ucParamLen = 0;
                // UIClearRect(0, 4, LCD_MAX_SEG, 1);
                Lib_LcdParaSet(320, 30, DEFAULT_EN, RGB565_RED, DEFAULT_BACK_COLOR);
                UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, TIP_DATA_ERR);
                Lib_LcdParaSet(320, 30, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
                Lib_LcdRefresh();
                // UIUpdataRect(0, 4, LCD_MAX_SEG, 1);
                UIWaitKey(3000, 1);
                continue;
            }
            if ((hour > 23) || (min > 59) || (sec > 59)) {
                ucParamLen = 0;
                Lib_LcdParaSet(320, 30, DEFAULT_EN, RGB565_RED, DEFAULT_BACK_COLOR);
                UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, TIP_DATA_ERR);
                Lib_LcdParaSet(320, 30, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
                Lib_LcdRefresh();
                UIWaitKey(3000, 1);
                continue;
            }

            AscToBcd(acParam, aucTimeBcd, 14);
            Lib_SetDateTime(aucTimeBcd + 1);
            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_SET_SUCC);
            UIUpdataRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UIWaitKey(3000, 1);

            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UIText(ALIGN_L, 2, DISP_MODE_NORMAL, "%s:", TIP_DATE_AND_TIME);
            UIUpdataRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            ShowCurTime(3);
            ucParamLen = 0;
        } else if (UI_INPUT_CLEAR == sRC) {
            if (ucParamLen > 0) {
                ucParamLen--;
            }
        } else if ((sRC >= '0') && (sRC <= '9')) {
            if (ucParamLen >= ucMaxLen) {
                continue;
            }

            acParam[ucParamLen++] = sRC;
        }
    }
}

static short UISetNtpServerName(int iTimeout) {
    // ����
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);

    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_REVERSE, /*MENU_NTP_SERVER*/STRING_RESOURCE_NTP_SERVER);

    return UISetHostAddr(/*TIP_DOMAIN_NAME_MAIN*/STRING_RESOURCE_DOMAIN_NAME_MAIN, NTP_SERVER_BIT, iTimeout);
}

static short UISyncSwitchSet(int timeout) {
    unsigned char len = 0;
    unsigned char highLightInx = 0;
    short ret = 0;
    char *menuName[] =
        {
            TIP_OFF,  // ���Զ�ͬ��
            TIP_ON,   // ���Զ�ͬ��
        };

    while (1) {
        TerminalParamGet(NTP_SYNC_SWITCH_BIT, &highLightInx, &len);
        ShowUiMenuPackY(MENU_NTP_SYNC_SWITCH, menuName, ITEM_OF(menuName), highLightInx);

        ret = UIWaitKey(timeout, 0);
        switch (ret) {
            case UI_INPUT_CANCEL:
            case UI_INPUT_TIMEOUT:
                return TY_ERR;

            case '1':
            case '2':
                highLightInx = ret - '1';
                TerminalParamSet(NTP_SYNC_SWITCH_BIT, &highLightInx, sizeof(highLightInx));
                break;

            default:
                break;
        }
    }

    return TY_OK;
}

short UISyncInterHour(int timeout) {
    short sRC = TY_OK;
    char acParam[64] = {0};
    char acDisplayBuff[64] = {0};
    unsigned char ucInputLen = 0;
    unsigned char ucParamLen = 0;
    unsigned char aucTemp[3] = {0};
    unsigned char hour = 0;
    int temp = 0;

    // ����
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_REVERSE, MENU_NTP_SYNC_SETTING);

    while (1) {
        // ͨ�ò���
        sRC = TerminalParamGet(NTP_SYNC_INTER_BIT, &hour, &ucParamLen);
        if (TY_OK == sRC) {
            snprintf(acParam, sizeof(acParam), "%d", hour);
            ucParamLen = strlen(acParam);
            memcpy(acDisplayBuff, acParam, ucParamLen);
            acDisplayBuff[ucParamLen] = 0;  // �ַ���������
        } else {
            ucParamLen = 0;
            acDisplayBuff[0] = 0;  // �ַ���������
        }

        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UIText(ALIGN_L, 2, DISP_MODE_NORMAL, "%s (D):", TIP_SYNC_PERIOD);
        if (0 == acDisplayBuff[0]) {
            UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, TIP_NONE);
        } else {
            UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
        }
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);

        sRC = UIWaitKey(timeout, 1);
        if (sRC < 0) {
            return sRC;
        } else if (UI_INPUT_ENTER == sRC) {
        WAIT_INPUT:
            if (ucParamLen) {
                memcpy(acDisplayBuff, acParam, ucParamLen);
                acDisplayBuff[ucParamLen] = 0;  // �ַ���������
            } else {
                acDisplayBuff[0] = 0;  // �ַ���������
            }

            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UIText(ALIGN_L, 2, DISP_MODE_NORMAL, "%s (D):", TIP_SYNC_PERIOD);
            UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PLEASE_INPUT);
            if (0 == acDisplayBuff[0]) {
                UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, TIP_NONE);
            } else {
                UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
            }

            ucInputLen = 3;
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            sRC = UIInput(0, 5, NULL, (unsigned char *)acDisplayBuff, &ucInputLen, INPUT_DIGIT_MODE, timeout, 1);
            if (UI_INPUT_ENTER == sRC) {
                if (!ucInputLen) {
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);

                    UIWaitKey(3000, 1);
                    goto WAIT_INPUT;
                }

                AscToBcd(acDisplayBuff, (unsigned char *)aucTemp, ucInputLen);
                ucInputLen = ucInputLen / 2 + ucInputLen % 2;
                temp = BcdToInt((unsigned char *)aucTemp, ucInputLen);
                // ���벻�ܴ��� NTP_SYNC_INTER_HOUR_MAX
                if (temp > NTP_SYNC_INTER_HOUR_MAX) {
                    UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d!", TIP_PARA_CANNOT_MORE, NTP_SYNC_INTER_HOUR_MAX);

                    UIWaitKey(3000, 1);
                    goto WAIT_INPUT;
                }
                // ���벻��С�� NTP_SYNC_INTER_HOUR_MIN
                else if (temp < NTP_SYNC_INTER_HOUR_MIN) {
                    UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d!", TIP_PARA_LEN_LESS, NTP_SYNC_INTER_HOUR_MIN);
                    UIWaitKey(3000, 1);
                    goto WAIT_INPUT;
                }

                hour = (unsigned char)temp;
                sRC = TerminalParamSet(NTP_SYNC_INTER_BIT, &hour, sizeof(hour));
                if (sRC < 0) {
                    return sRC;
                }

                UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
                UIText(ALIGN_L, 2, DISP_MODE_NORMAL, "%s (D):", TIP_SYNC_PERIOD);
                if (0 == acDisplayBuff[0]) {
                    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, TIP_NONE);
                } else {
                    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                }

                UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_SET_SUCC);
                UIWaitKey(3000, 1);
            }
        }
    }

    return sRC;
}

static short UIAutoSync(int timeout) {
        OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] =
        {
            {/*MENU_NTP_SYNC_SWITCH*/STRING_RESOURCE_NTP_SYNCHRONIZATION_SWITCH, UISyncSwitchSet, timeout},
            {/*MENU_NTP_SYNC_SETTING*/STRING_RESOURCE_NTP_SYNCHRONIZATION_SETTING, UISyncInterHour, timeout},
        };

    return UICreatSubMenu(timeout, /*MENU_NTP_AUTO_SYNC*/STRING_RESOURCE_NTP_AUTO_SYNC, (STMenu *)&menuList, ARRAY_LENGTH(menuList) );
}

short UINtpSet(int timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {
        {STRING_RESOURCE_NTP_SERVER/*MENU_NTP_SERVER*/, UISetNtpServerName, timeout},
        {STRING_RESOURCE_SYNCHRONIZATION/*MENU_NTP_SYNC*/, UISyncTime, timeout},
        {STRING_RESOURCE_NTP_AUTO_SYNC/*MENU_NTP_AUTO_SYNC*/, UIAutoSync, timeout},
    };
    return UICreatSubMenu(timeout, STRING_RESOURCE_NTP/*MENU_NTP*/, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}

short UISysTimeSet(int timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {
        {STRING_RESOURCE_NTP/*MENU_NTP*/, UINtpSet, timeout},
        {STRING_RESOURCE_TIME_ZONE/*MENU_TIME_ZONE*/, UITimeZoneSet, timeout},
        {STRING_RESOURCE_DATE_AND_TIME/*MENU_DATE_AND_TIME*/, UIDateTimeSet, timeout},
    };
    return UICreatSubMenu(timeout, STRING_RESOURCE_SYSTEM_TIME/*MENU_SYSTIME_SETTING*/, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}

void AutoSyncDateTimeFun(void) {
    static unsigned char isForce = 1;
    unsigned char paraSize = 0;
    unsigned char syncEn = 0;
    unsigned char syncInter = 0;
    unsigned char curBcdTime[6] = {0};
    unsigned long utc = 0;
    int timeZone = 0;
    short ret = 0;
    char server[64] = {0};

    // �ȼ���Ƿ��������Զ�ͬ������
    ret = TerminalParamGet(NTP_SYNC_SWITCH_BIT, &syncEn, &paraSize);
    if (ret != TY_OK) {
        return;
    }

    // û�п����Զ�ͬ������,ȡ������ͬ��ʱ��Ĺ���
    if (syncEn == 0) {
        isForce = 0;
        return;
    }

    // �������״̬
    if ((Lib_WlsGetInitStatus() < 0 || Lib_WlsCheckSim()) && STA_AP_CONNECTED != Lib_WifiGetApStatus()) {
        return;
    }

    // ��ǿ��ͬ��
    if (isForce == 0) {
        // ��ȡ�Զ���ʱ����Ĳ���
        ret = TerminalParamGet(NTP_SYNC_INTER_BIT, &syncInter, &paraSize);
        if (ret != TY_OK) {
            return;
        }

        // ��ȡ��ǰʱ��
        if (TY_OK != Lib_GetDateTime(curBcdTime)) {
            return;
        }

        // �����ص�ǰʱ��תΪUTCʱ���
        if (TY_OK != Lib_RtcToUtcSec(curBcdTime, sizeof(curBcdTime), &utc)) {
            return;
        }

        // ���ص�ǰʱ������һ��У׼ʱUTCʱ����ľ��Բ�ֵ
        utc = (utc > s_lastSyncUtcTime) ? (utc - s_lastSyncUtcTime) : (s_lastSyncUtcTime - utc);

        // ���ʱ���Ƿ�ﵽ�Զ�ͬ�����õļ��
        if (utc <= ((unsigned long)syncInter * 24 * 60 * 60)) {
            return;
        }
    } else {
        isForce = 0;
    }

    // ��ȡ����������
    ret = TerminalParamGet(NTP_SERVER_BIT, server, &paraSize);
    if (ret != TY_OK) {
        return;
    }

    // ��ȡʱ��
    ret = TerminalParamGet(TIME_ZONE_BIT, &timeZone, &paraSize);
    if (ret != TY_OK) {
        return;
    }

    UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, MENU_NTP_AUTO_SYNC);
    // ͬ��ʱ��ʧ��Ҳ��Ҫ����ǰʱ���¼��Ϊ�µ�Уʱ��ʼ��
    Lib_SyncDateTime(server, timeZone, 2000);
    Lib_LcdDrowArea(RGB565_WHITE, 0, 210, 320, 30);
    // ��ȡ��ǰʱ��
    if (TY_OK != Lib_GetDateTime(curBcdTime)) {
        return;
    }

    // �����µ�ʱ����Ϊ�µ�Уʱ��ʼ��
    Lib_RtcToUtcSec(curBcdTime, sizeof(curBcdTime), &s_lastSyncUtcTime);
    Lib_UtcSecToRtc(s_lastSyncUtcTime, curBcdTime, sizeof(curBcdTime));
    memset(server, 0, sizeof(server));
    BcdToAsc(curBcdTime, server, sizeof(curBcdTime));
    TRACE_LOG("s_lastSyncUtcTime = %d,%s", s_lastSyncUtcTime, server);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_DATE_TIME_VALUE, "s_lastSyncUtcTime = %d,%s", s_lastSyncUtcTime, server);
}
