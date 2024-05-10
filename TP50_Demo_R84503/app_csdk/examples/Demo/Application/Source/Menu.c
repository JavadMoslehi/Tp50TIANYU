//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：menu.c
// 其它说明：菜单功能实现
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------

#include "Menu.h"
//==================================================================================================================================================================================================

//==================================================================================================================================================================================================

static short UIGprsNetModeCfg(int iTimeout, uint8_t flag);

/**
 * @brief 查看软件版本号界面。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
static short UIDevInfo(int iTimeout) {
    unsigned char ucLen, ucBatCap;
    unsigned char aucTemp[128];
    short sRC;

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    //    UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Dev Info");
    DRAW_TITLE(TIP_DEV_INFO);

    // 设备型号
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: %s", TIP_MODEL, DEV_PN);
    // memcpy(aucTemp, " Model: TP50V", strlen("Model: TP50V"));
    UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, (char *)aucTemp);

    // SN
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_SN);
    ucLen = strlen((char *)aucTemp);
    if (Lib_ReadSn(aucTemp + ucLen, sizeof(aucTemp) - ucLen) <= 0) {
        memcpy(aucTemp + ucLen, "null", 4);
    }
    UITextSimplify((char *)aucTemp, strlen(TIP_SN) + 3, NULL);
    UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (char *)aucTemp);

    // IMEI
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_IMEI);
    ucLen = strlen((char *)aucTemp);
    if (Lib_WlsGetInfo(ID_GPRS_IMEI, aucTemp + ucLen, sizeof(aucTemp) - ucLen) != TY_OK) {
        memcpy(aucTemp + ucLen, "null", 4);
    }
    UITextSimplify((char *)aucTemp, strlen(TIP_IMEI) + 3, NULL);
    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, (char *)aucTemp);

    while (1) {
        // 电量信息
        memset(aucTemp, 0, sizeof(aucTemp));
        if (Lib_ExtPower()) {
            sprintf((char *)aucTemp, " %s: %s", TIP_POWER, TIP_CHARGING);
        } else {
            ucBatCap = BatteryGetBatCapacity();
            sprintf((char *)aucTemp, " %s: %02d", TIP_POWER, ucBatCap);
        }
        UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, (const char *)aucTemp);

        memset(aucTemp, 0, sizeof(aucTemp));
        sprintf((char *)aucTemp, " Volt:  %04ld mV", Lib_GetBatVoltage());
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, (const char *)aucTemp);

        sRC = UIWaitKey(1000, 1);
        if ((UI_INPUT_CANCEL == sRC)) {
            return sRC;
        }
    }

    return TY_OK;
}

short UIFwVer(int iTimeout) {
    unsigned short ucLen = 0;
    unsigned char aucTemp[128];
    short sRC;

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    DRAW_TITLE(MENU_VER_INFO);

    // OS版本
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_OS);
    ucLen = strlen((char *)aucTemp);
    Lib_GetVersion(aucTemp + ucLen, sizeof(aucTemp) - ucLen, 0);
    UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, (char *)aucTemp);

    // SDK版本
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_SDK);
    ucLen = strlen((char *)aucTemp);
    Lib_GetVersion(aucTemp + ucLen, sizeof(aucTemp) - ucLen, 1);
    UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (char *)aucTemp);

    // 应用版本
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: %s", TIP_APP, APP_VERSION);
    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, (char *)aucTemp);

    // se版本
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_SE);
    ucLen = strlen((char *)aucTemp);
    Lib_GetVersion(aucTemp + ucLen, sizeof(aucTemp) - ucLen, 2);
    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, (char *)aucTemp);

    // wifi固件版本
    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, " %s: ", TIP_WIFI);
    ucLen = sizeof(aucTemp) - strlen((char *)aucTemp) - 1;
    Lib_WifiGetVersion((char *)aucTemp + strlen((char *)aucTemp), &ucLen);
    // TRACE("UISoftVer WIFI %s", aucTemp);
    UIText(0, 5, DISP_MODE_NORMAL, (const char *)aucTemp);

    while (1) {
        sRC = UIWaitKey(iTimeout, 1);
        if ((UI_INPUT_TIMEOUT == sRC) || (UI_INPUT_CANCEL == sRC)) {
            return sRC;
        }
    }

    return TY_OK;
}

short NewText(unsigned short usStartX, unsigned short usStartY, const char *pcStr, unsigned short usEnFont, unsigned short usCnFont, unsigned short usForeCl, unsigned short usBlackCl) {
    uint16_t *pBuf;
    unsigned int Bufsize;
    WIDGET_TEXT Text;
    int iRes;

    Bufsize = 320 * 200;

    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TYERR_PARAMETER;
    }
    if ((usEnFont & 0x00ff) > 0x18) {
        Text.h = 60;
    } else {
        Text.h = 30;
    }
    Text.ForegroundColorText = usForeCl;
    Text.BackgroundColorText = usBlackCl;
    Text.FontTextEn = usEnFont;
    Text.FontTextCn = usCnFont;
    Text.pText = (uint8_t *)pcStr;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Text.w = Lib_LcdGetTextWidth(Text.pText, Text.TextLen, usCnFont) + 4;
    iRes = Lib_LcdCreatText(&Text, pBuf, Bufsize);
    if (0 > iRes) {
        Lib_free(pBuf);
        return -1;
    }
    Lib_LcdDispMemcpy(pBuf, usStartX, usStartY, Text.w, Text.h);

    Lib_free(pBuf);

    return TY_OK;
}

//-----------------------------------------------------------------------------
/**
 * @brief 根据交易记录显示交易明细。
 *
 * @param[in]  pstTradeRec，交易记录地址
 * @param[in]  ucDown，0默认显示，1是下一页
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
short QueryListShow(TradeRecord *pstTradeRec, unsigned char usCurIndex, unsigned char usCount) {
    unsigned char aucStr[32], aucTemp[32], aucName[64];
    unsigned short usStartY = 38, usDeltaY1 = 52, usDeltaY2 = 27;
    unsigned short sLen = 50, usStartX;

    // FUN_IN;

    //// TRACE("Op Code:0x%x", pstTradeRec->ulOpCode);
    //// TRACE("aucDateH:");

    // TRACEBUF(pstTradeRec->aucDateH, 2);

    //// TRACE("aucSum:");

    // TRACEBUF(pstTradeRec->aucSum,6);

    // 不要清状态栏
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 210);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 12, usStartY, LCD_W - 12 - 12, LCD_H - usStartY - 30);

    memset(aucTemp, 0, sizeof(aucTemp));
    sprintf((char *)aucTemp, "%d/%d", usCurIndex + 1, usCount);

    sLen = Lib_LcdGetTextWidth(aucTemp, strlen((char *)aucTemp), FONT_8X16);
    NewText((320 - 12 - sLen), 210, (const char *)aucTemp, FONT_8X16, FONT_16X16, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);

    usStartX = 120;

    memset(aucTemp, 0, sizeof(aucTemp));

    NewText(10 + 16, usStartY, TIP_MONEY, FONT_8X16, FONT_16X16, RGB_USER_DARK_GREY, 0xffff);
    memset(aucStr, 0, sizeof(aucStr));
    BcdSum2AscSum(pstTradeRec->aucSum, (char *)aucStr);
    sLen = strlen((char *)aucStr);
    if (sLen < 7) {
        NewText(usStartX, usStartY, (const char *)aucStr, 0x1830, 0x3030, RGB_USER_RED, 0xffff);
    } else {
        NewText(usStartX, usStartY, (const char *)aucStr, 0x0c18, 0x1818, RGB_USER_RED, 0xffff);
    }

    memset(aucTemp, 0, sizeof(aucTemp));
    NewText(10 + 16, usStartY + usDeltaY1, TIP_STATUS, FONT_8X16, FONT_16X16, RGB_USER_DARK_GREY, 0xffff);
    NewText(usStartX, usStartY + usDeltaY1, TIP_PAY_OK, FONT_8X16, FONT_16X16, RGB_USER_BLACK, 0xffff);

    memset(aucTemp, 0, sizeof(aucTemp));
    NewText(10 + 16, usStartY + usDeltaY1 + usDeltaY2, TIP_OPCODE, FONT_8X16, FONT_16X16, RGB_USER_DARK_GREY, 0xffff);

    memset(aucName, 0, 64);
    if (TT_QR_CONSUMPTION == (pstTradeRec->ulOpCode & TT_QR_CONSUMPTION)) {
        memcpy(aucName, TIP_PAY_SCAN, strlen(TIP_PAY_SCAN));
    } else if (TT_CONSUMPTION == (pstTradeRec->ulOpCode & TT_CONSUMPTION)) {
        memcpy(aucName, TIP_PAY_CARD, strlen(TIP_PAY_CARD));
    } else {
        memcpy(aucName, TIP_OTHERS, strlen(TIP_OTHERS));
    }
    NewText(usStartX, usStartY + usDeltaY1 + usDeltaY2, (const char *)aucName, FONT_8X16, FONT_16X16, RGB_USER_BLACK, 0xffff);

    memset(aucTemp, 0, sizeof(aucTemp));
    NewText(10 + 16, usStartY + usDeltaY1 + usDeltaY2 * 2, TIP_TRANS_NO, FONT_8X16, FONT_16X16, RGB_USER_DARK_GREY, 0xffff);
    NewText(usStartX, usStartY + usDeltaY1 + usDeltaY2 * 2 + 2, "8554212122222", FONT_8X16, FONT_16X16, RGB_USER_BLACK, 0xffff);

    memset(aucTemp, 0, sizeof(aucTemp));
    NewText(10 + 16, usStartY + usDeltaY1 + usDeltaY2 * 3, TIP_TIME, FONT_8X16, FONT_16X16, RGB_USER_DARK_GREY, 0xffff);
    memset(aucTemp, 0, sizeof(aucTemp));
    memset(aucStr, 0, sizeof(aucStr));
    memcpy(aucStr, pstTradeRec->aucDateH, 20);
    NewText(usStartX, usStartY + usDeltaY1 + usDeltaY2 * 3 + 2, (const char *)aucStr, FONT_8X16, FONT_16X16, RGB_USER_BLACK, 0xffff);

    Lib_LcdRefresh();  // 一起刷新

    return TY_OK;
}

/**
 * @brief 查询交易明细。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 *             ucPrintNoteFlag，按确认键是否打印小票
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
static short UIQueryList(int iTimeout) {
    unsigned short usPos, usNum;
    short sRC;
    TradeRecord stTradeRec;

    // FUN_IN;

    // 获取交易记录总数量
    usNum = ApiGetRecNum();
    // TRACE("usNum=%x\n", usNum);

    if (!usNum) {
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_NO_RECORD);
        UIWaitKey(3000, 1);
        return TY_OK;
    }

    usPos = usNum - 1;

    // 依次查看交易记录
    while (1) {
        // TRACE("usPos=%x\n", usPos);
        ////      UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);

        // 获取交易记录头
        sRC = ApiGetRecByIndex(&stTradeRec, usPos);
        if (TY_OK != sRC) {
            UITextAlign(ALIGN_M, LCD_OP_Y_S + 1, DISP_MODE_NORMAL, TIP_NO_RECORD);
        } else {
            // 显示交易明细
            QueryListShow(&stTradeRec, usPos, usNum);
        }

        sRC = UIWaitKey(iTimeout, 1);

        if (UI_INPUT_UP == sRC) {
            if (usPos) {
                usPos--;
            } else {
                usPos = usNum - 1;
            }
        } else if (UI_INPUT_DOWN == sRC) {
            if (usPos < usNum - 1) {
                usPos++;
            } else {
                usPos = 0;
            }
        } else if ((UI_INPUT_TIMEOUT == sRC) || (UI_INPUT_CANCEL == sRC)) {
            return sRC;
        }
    }
}

/**
 * @brief 交易查询。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
static short UIQueryMenu(int timeout) {
    timeout = 60000;
    STMenu menuList[] =
        {
            {MENU_QUERY_DETAIL, UIQueryList, timeout},
            {MENU_QUERY_TOTAL, UIUnsupport, timeout},
        };

    return UICreatSubMenu(timeout, MENU_QUERY_TITLE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

static short UIEnterFwOta(int timeout) {
    short sRC;
    unsigned char ucSleepEnableF;

    STMenu menuList[] =
        {
            {MENU_OS_UPDATE, UITmsGprsMoudleDownOnline, timeout},
#if (FUNCTION_TMS_ENABLE == 1)
            {MENU_APP_FW_UPDATE, TmsRyxDownload, timeout},
            {MENU_FILE_UPDATE, UITmsFsMoudleDownOnline, timeout},
            {MENU_WIFI_UPDATE, UITmsWifiMoudleDownOnline, timeout},
            {MENU_SE_UPDATE, UITmsSeMoudleDownOnline, timeout},
#else
            {MENU_APP_FW_UPDATE, UIUnsupport, timeout},
#endif
        };

    ucSleepEnableF = DeviceSleepEnDisableGet();
    if (ucSleepEnableF) {
        DeviceSleepEnDisableSet(false);
    }

    sRC = UICreatSubMenu(timeout, MENU_FIRMWARE_OTA, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));

    DeviceSleepEnDisableSet(ucSleepEnableF);

    return sRC;
}
/**
 * @brief 一般操作员管理子界面。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
short UIManageMenu(int timeout) {
    timeout = 60000;

    STMenu menuList[] =
        {
            {MENU_LOG_IN, UIOnlineLogon, timeout},
            {MENU_LOG_OUT, UIUnsupport, timeout},
            {MENU_PAY_QUERY, UIQueryMenu, timeout},
            {MENU_DEV_INFO, UIDevInfo, timeout},
            {MENU_VER_INFO, UIFwVer, timeout},
            {MENU_FW_OTA, UIEnterFwOta, timeout},
        };

    return UICreatSubMenu(timeout, MENU_MANAGE_TITLE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

//-----------------------------------------------------------------------------
// 名称：UIShowStatusBar
// 功能：刷新rtc
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
void UIShowStatusBar(unsigned char ucY) {
    unsigned char aucTimeBcd[6];
    unsigned char aucTimeStr[12];
    unsigned char aucDisBuf[] = "2016/01/01 00:00:00";
    static unsigned long ulUiRefreshTime = 0;  //, ulUiRefreshTime2=0;

    // 避免屏幕闪烁
    if (Lib_SysGetTimer() > ulUiRefreshTime) {
        ulUiRefreshTime = Lib_SysGetTimer() + 300;

        // 显示时间
        Lib_GetDateTime(aucTimeBcd);
        // TRACE("RTC time BCD");

        // TRACEBUF(aucTimeBcd,6);

        BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);
        // TRACE("RTC time %s",aucTimeStr);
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
        //      UIText(0, ucY, DISP_MODE_NORMAL, (const char*)aucDisBuf);
        UITextAlign(ALIGN_M, ucY, DISP_MODE_NORMAL, (const char *)aucDisBuf);
    }
}

void UIDrawLetterTips(void) {
    unsigned short *pBuf;
    unsigned int Bufsize;
    Bufsize = 0x4000;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }
    WIDGET_TEXT Text;
    Text.w = 50;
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

    if (pBuf) {
        Lib_free(pBuf);
    }
}

#define HOST_URL_SIZE (50)
#define URL_MAX_LEN (50)
static short UISetAPNEx(int iTimeout, unsigned char ucBit, char *pcStr) {
    static char ucApn[3][HOST_URL_SIZE + 1] = {0};
    short sRC;
    char acParam[HOST_URL_SIZE + 1] = {0x00}, acDisplayBuff[HOST_URL_SIZE + 1] = {0x00}, acLcdDisp[HOST_URL_SIZE + 1];
    unsigned char ucZm, ucParamLen, ucInputMethod = 0;

    BUFCLR(acParam);
    BUFCLR(acDisplayBuff);

    ucParamLen = HOST_URL_SIZE;
    //  sRC = TerminalParamGet(ucBit, (unsigned char*)acParam, &ucParamLen);
    sRC = Lib_WlsGetApn(acParam, sizeof(acParam));
    if (ucBit != 0)
        BUFCLR(acParam);
    if (TY_ERR == sRC) {
        ucParamLen = 0;
        acDisplayBuff[0] = 0;  // 字符串结束符
    } else if (TY_OK == sRC) {
        ucParamLen = strlen((const char *)acParam);
        memcpy(acDisplayBuff, acParam, ucParamLen);
        acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
    }

    while (1) {
        UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pcStr);
        BUFCLR(acLcdDisp);
        BUFCLR(acDisplayBuff);

        memcpy(acDisplayBuff, acParam, ucParamLen);

        if (URL_MAX_LEN != ucParamLen) {
            acDisplayBuff[ucParamLen] = '_';    // 字符串结束符
            acDisplayBuff[ucParamLen + 1] = 0;  // 字符串结束符
        } else {
            acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
        }
        memcpy(acLcdDisp, acDisplayBuff, strlen(acDisplayBuff));
        if (ucBit == 2) {
            memset(acLcdDisp, '*', strlen(acDisplayBuff) - 1);
        }

        {
            unsigned short *pBuf;
            unsigned int Bufsize;
            WIDGET_TEXT Text;
            Bufsize = 0xb000;
            int uiTmpLen;

            pBuf = (unsigned short *)Lib_malloc(Bufsize);
            if (pBuf == NULL) {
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
            while (1) {
                uiTmpLen = Lib_LcdGetTextWidth(Text.pText, Text.TextLen, Text.FontTextEn);
                if (uiTmpLen > 0) {
                    if (uiTmpLen < 260) {
                        break;
                    }
                    Text.FontTextEn -= 0x0002;
                    Text.FontTextCn -= 0x0002;
                    if ((Text.FontTextEn & 0xff) <= 0x06) {
                        goto RESULT;
                    }

                } else {
                    goto RESULT;
                }
            }

            Text.w = 320 - 50;
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 50, BAR_HEIGTH + LINE_HEIGTH * 2, Text.w, Text.h);

            Text.w = 50;
            Text.h = LINE_HEIGTH;
            Text.Align = ALIGN_L;
            Text.ForegroundColorText = BACK565_YELLOW;
            Text.BackgroundColorText = BACK565_GRAY;

            Text.FontTextEn = FONT_10X20;
            Text.FontTextCn = FONT_20X20;
            if (ucInputMethod) {
                Text.pText = (unsigned char *)TIP_CHA;
            } else {
                Text.pText = (unsigned char *)TIP_NUM;
            }
            Text.TextLen = strlen((const char *)Text.pText);
            Lib_LcdCreatText(&Text, pBuf, Bufsize);
            Lib_LcdDispMemcpy(pBuf, 0, BAR_HEIGTH + LINE_HEIGTH * 2, Text.w, Text.h);

        RESULT:
            if (pBuf) {
                Lib_free(pBuf);
            }
        }

        UIDrawLetterTips();
        Lib_LcdRefresh();

        sRC = UIWaitKey(iTimeout, 1);
        // TRACE("sRC=0x%x\n", sRC);

        if (UI_INPUT_CANCEL == sRC) {
            return sRC;
        } else if (UI_INPUT_TIMEOUT == sRC) {
            // 超时退出
            return sRC;
        } else if (UI_INPUT_UP == sRC) {
            // 超时退出
            return sRC;
        } else if (UI_INPUT_DOWN == sRC) {
            // 超时退出
            return sRC;
        } else if (UI_INPUT_ZM == sRC) {
            ucInputMethod = (0 == ucInputMethod) ? 1 : 0;
        } else if (UI_INPUT_CLEAR == sRC) {
            if (ucParamLen > 0) {
                ucParamLen--;
            }
        } else if (UI_INPUT_ENTER == sRC) {
            if (ucParamLen > HOST_URL_SIZE) {
                if (0 == acParam[0]) {
                    UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);
                } else {
                    UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
                }
                Lib_LcdRefresh();
                UIWaitKey(3000, 1);
                continue;
            } else {
                //              sRC = TerminalParamSet(ucBit, (unsigned char*)acParam, ucParamLen);
                memset(&ucApn[ucBit], 0, HOST_URL_SIZE + 1);
                memcpy(&ucApn[ucBit], acParam, ucParamLen);
                //                if(ucBit == 0)
                {
                    sRC = Lib_WlsSetApn((char *)&ucApn[0], (char *)&ucApn[1], (char *)&ucApn[2]);
                }
                if (sRC < 0) {
                    MessageBox(TIP_SET_FAIL, MB_CENTER | MB_COLOR_RED | MB_ANYKEY, 3000);
                    return sRC;
                }
                //              SetBindingFlag(0);
                MessageBox(TIP_SET_SUCC, MB_CENTER | MB_COLOR_GREEN | MB_ANYKEY, 3000);
            }
            return TY_OK;
        }
        // 英文输入
        else if (1 == ucInputMethod) {
            if (ucParamLen >= URL_MAX_LEN) {
                continue;
            }

            if ((sRC >= '0') && (sRC <= '9')) {
                KbSetKey((unsigned char)sRC);
                sRC = KbWaitAsc(&ucZm, iTimeout, 4);

                if (KB_RETURN_OK == sRC) {
                    acParam[ucParamLen++] = ucZm;
                }
            }
        } else if ((sRC >= '0') && (sRC <= '9')) {
            if (ucParamLen >= URL_MAX_LEN) {
                continue;
            }
            acParam[ucParamLen++] = sRC;
        }
    }
}

short UISetAPN(int iTimeout) {
    return UISetAPNEx(iTimeout, 0, TIP_APN_SET);
}

short UISetAPNName(int iTimeout) {
    return UISetAPNEx(iTimeout, 1, TIP_APN_USERNAME_SET);
}

short UISetAPNPW(int iTimeout) {
    return UISetAPNEx(iTimeout, 2, TIP_APN_PASSWORD_SET);
}

typedef short (*UI_FUN)(int iTimeout);

static short UIGprsParamCfg(int iTimeout) {
    short sRC;
    UI_FUN aUiFun[] =
        {
            UISetAPN,      // APN
            UISetAPNName,  // apn 名
            UISetAPNPW,    // apn 秘钥
        };
    char acDisplayBuff[30];
    unsigned char i;
    unsigned char ucTotalItems;

    ucTotalItems = sizeof(aUiFun) / sizeof(UI_FUN);
    i = 0;
    while (1) {
        sprintf(acDisplayBuff, "%s [%d/%d]", MENU_APN_SET, (i + 1), ucTotalItems);
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        DRAW_TITLE(acDisplayBuff);
        Lib_LcdRefresh();

        sRC = (aUiFun[i])(iTimeout);
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                if (i > 0) {
                    i--;
                } else {
                    i = (ucTotalItems - 1);
                }
                break;
            case UI_INPUT_ENTER:
            case UI_INPUT_DOWN:
                i++;
                if (i >= ucTotalItems) {
                    i = 0;
                }
                break;
            default:
                break;
        }
    }
}

short UIInputIP(unsigned char ucX, unsigned char ucY, unsigned char *pucOut, unsigned char *pOutLen, int iTimeout, unsigned char IsSupportUpDown) {
    char acInput[20], acTemp[4];
    unsigned char aucDispBuf[48] = {0};
    unsigned char ucEn = 0;
    unsigned char ucIndex = 0;
    unsigned char ucDat = 0;
    unsigned char ucOffset = 0;
    unsigned char i = 0;
    unsigned char j = 0;
    int iCount = 0;
    short sRC = TY_OK;

    ucIndex = 0;   // IP总共分为4段，表示当前操作段序号
    ucOffset = 0;  // 每一段的偏移

    // 默认显示空白
    memcpy(acInput, "   .   .   .   ", 15);
    acInput[15] = 0;

    // 将传进来的参数进行存储
    for (i = 0; i < *pOutLen; i++) {
        if (ucIndex > 3 || ucOffset > 3) {
            break;
        }
        if (pucOut[i] >= '0' && pucOut[i] <= '9') {
            acInput[ucIndex * 4 + ucOffset] = pucOut[i];
            ucOffset++;
        } else if (pucOut[i] == '.') {
            ucIndex++;
            ucOffset = 0;
        } else {
            break;
        }
    }

    // 默认显示第一个IP段
    ucIndex = 0;

    while (1) {
        do {
            ucOffset = 0;
            // 获取当前IP段的下标
            for (i = 0; i < 4; i++) {
                if (acInput[ucIndex * 4 + i] >= '0' && acInput[ucIndex * 4 + i] <= '9') {
                    ucOffset++;
                    continue;
                }
                // 当在输入过程中 ucOffset下标往后移
                if (ucOffset && (ucEn == 0)) {
                    ucOffset--;
                }
                break;
            }

            // UIText(ALIGN_M, 6, DISP_MODE_NORMAL, "%s, %d, %d", acInput, ucIndex, ucOffset);

            // 记录当前IP段最后一个字节的内容
            ucDat = acInput[ucIndex * 4 + ucOffset];

            if ((iCount / 500) % 2) {
                acInput[ucIndex * 4 + ucOffset] = '_';
            }

            if (0 != acInput[0]) {
                UIIpDisp(ucY, acInput);
            } else {
                UIIpDisp(ucY, "0.0.0.0");
            }

            Lib_LcdRefresh();
            sRC = UIWaitKey(500, 1);
            iCount += 500;

            // 退出后取消'_'显示  还原
            acInput[ucIndex * 4 + ucOffset] = ucDat;
        } while ((iCount < iTimeout) && (UI_INPUT_TIMEOUT == sRC));
        // 读取按键输入
        ucEn = 0;
        if (UI_INPUT_CANCEL == sRC || UI_INPUT_TIMEOUT == sRC) {
            return sRC;
        } else if (UI_INPUT_TIMEOUT == sRC) {
            sRC = UIWaitKey(iTimeout, 1);
        } else if (UI_INPUT_UP == sRC || UI_INPUT_DOWN == sRC) {
            if (IsSupportUpDown == 1) {
                return sRC;
            }

            if (UI_INPUT_UP == sRC) {
                if (ucIndex) {
                    ucIndex--;
                } else {
                    // ucIndex = 3;
                }
            } else {
                if (ucIndex < 3) {
                    ucIndex++;
                }
                // ucIndex = (ucIndex + 1) % 4;
            }
        }

        if ((sRC >= '0') && (sRC <= '9')) {
            acInput[ucIndex * 4 + ucOffset] = sRC;
            // 第一位不是0
            if (acInput[ucIndex * 4] != '0') {
                ucOffset++;
                ucEn = 1;
            } else {
                acInput[ucIndex * 4] = ' ';
            }

            // 输入完毕
            if (ucOffset == 3) {
                ucEn = 0;
                memcpy(acTemp, acInput + ucIndex * 4, ucOffset);
                acTemp[ucOffset] = 0;

                if (atoi(acTemp) > 255) {
                    if (0 != acInput[0]) {
                        UIIpDisp(ucY, acInput);
                    } else {
                        UIIpDisp(ucY, "0.0.0.0");
                    }
                    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, BACK565_RED, DEFAULT_BACK_COLOR);
                    memset(aucDispBuf, 0, sizeof(aucDispBuf));
                    sprintf((char *)aucDispBuf, "%s %d!", TIP_PARA_CANNOT_MORE, 255);
                    UITextAlign(ALIGN_M, ucY + 1, DISP_MODE_NORMAL, (char *)aucDispBuf);
                    DRAW_DEFAULT();
                    Lib_LcdRefresh();
                    UIWaitKey(1000, 1);
                    UIClearRect(0, ucY + 1, LCD_MAX_SEG, 1);
                    Lib_LcdRefresh();
                    acInput[ucIndex * 4 + ucOffset - 1] = ' ';  // 最后写入的数据作废
                    continue;
                }
                // 输入完毕自动调到下一个IP段
                if (ucIndex == 3)
                    continue;
                ucIndex = (ucIndex + 1) % 4;
            }
        } else if (UI_INPUT_CLEAR == sRC) {
            acInput[ucIndex * 4 + ucOffset] = ' ';

            if (ucOffset > 0) {
                ucOffset--;
            } else {
                if (ucIndex > 0) {
                    ucIndex--;
                } else {
                    ucIndex = 0;
                }
                /*
                if (ucIndex > 0)
                {
                    ucIndex--;
                    for (i = 2; i > 0; i--)
                    {
                        if (acInput[ucIndex * 4 + i] != ' ')
                        {
                            break;
                        }
                    }
                    ucOffset = i;
                }
                */
            }
        } else if (UI_INPUT_ZM == sRC || UI_INPUT_ENTER == sRC) {
            // 如果该段输入长度为0，则不执行，长度必须大于0
            if (acInput[0] == ' ') {
                continue;
            }

            if (acInput[0] == '0') {
                if (0 != acInput[0]) {
                    UIIpDisp(ucY, acInput);
                } else {
                    UIIpDisp(ucY, "0.0.0.0");
                }
                Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, BACK565_RED, DEFAULT_BACK_COLOR);
                UITextAlign(ALIGN_M, ucY + 1, DISP_MODE_NORMAL, TIP_PARA_CANNOT_ZERO);
                DRAW_DEFAULT();
                Lib_LcdRefresh();
                UIWaitKey(1000, 1);
                UIClearRect(0, ucY + 1, LCD_MAX_SEG, 1);
                Lib_LcdRefresh();
                acInput[0] = ' ';
                continue;
            }

            // 如果按下Enter之后每个IP段均有效  则完成输入
            j = 0;
            for (i = 0; i < 4; i++) {
                if (acInput[i * 4] > '0' && acInput[i * 4] <= '9') {
                    j++;
                }
            }
            // 保存该段数据
            if (j > 3) {
                j = 0;
                for (i = 0; i < 15; i++) {
                    if (acInput[i] != ' ') {
                        pucOut[j++] = acInput[i];
                    }
                }
                pucOut[j] = 0;
                *pOutLen = j;
                return UI_INPUT_ENTER;
            } else {
                ucIndex = (ucIndex + 1) % 4;
            }
        }
    }
}

#define IP_SIZE 15
short UISetIP(unsigned char ucBitMap, int iTimeout) {
    short sRC = TY_OK;
    char acParam[IP_SIZE + 1], acDisplayBuff[22], acParam1[IP_SIZE + 1];
    unsigned char ucInputLen;
    unsigned char ucParamLen;
    char *pcP = NULL;
    char pDispBuf[100];

    // FUN_IN;

    switch (ucBitMap) {
        case 0:  // DNS主机
            pcP = TIP_DNS_MAIN;
            break;

        case 1:  // DNS备用
            pcP = TIP_DNS_BACK;
            break;

        case HOST1IP_BIT:
            pcP = TIP_SERVER_IP_MAIN;
            break;

        case HOST2IP_BIT:
            pcP = TIP_SERVER_IP_BACK;
            break;

        case TMS1IP_BIT:
            pcP = TIP_TMS_SERVER_IP_MAIN;
            break;

        case TMS2IP_BIT:
            pcP = TIP_TMS_SERVER_IP_BACK;
            break;
        default:
            return TY_ERR;
    }

    while (1) {
        /* TPDU（10位数字） 字符串 */
        ucParamLen = IP_SIZE;
        //      sRC = TerminalParamGet(ucBitMap, (unsigned char*)acParam, &ucParamLen);
        if (ucBitMap == 0) {
            sRC = Lib_WlsGetDns(acParam, sizeof(acParam), acParam1, sizeof(acParam1));
        } else if (ucBitMap == 1) {
            sRC = Lib_WlsGetDns(acParam1, sizeof(acParam1), acParam, sizeof(acParam));
        } else {
            sRC = ServerParamGet(ucBitMap, (unsigned char *)acParam, &ucParamLen);
        }
        // TRACE("UISetIP %s,%s, ucBitMap = %d, sRC = %d",acParam,acParam1, ucBitMap, sRC);
        if (TY_ERR == sRC) {
            ucParamLen = 0;
            acDisplayBuff[0] = 0;  // 字符串结束符
        } else if (TY_OK == sRC) {
            memcpy(acDisplayBuff, acParam, ucParamLen);
            acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
        }
        Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH, LCD_W, LCD_H - BAR_HEIGTH - LINE_HEIGTH);
        UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pcP);
        Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, BACK565_RED, DEFAULT_BACK_COLOR);
        if (0 == acDisplayBuff[0]) {
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, TIP_NONE);
        } else {
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
        }
        DRAW_DEFAULT();
        // UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, "Please input: ");
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);
        Lib_LcdRefresh();

    WAIT_INPUT:

        if (ucParamLen) {
            memcpy(acDisplayBuff, acParam, ucParamLen);
            acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
        } else {
            acDisplayBuff[0] = 0;  // 字符串结束符
        }

        Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH, LCD_W, LCD_H - BAR_HEIGTH - LINE_HEIGTH);
        UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pcP);
        Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, BACK565_RED, DEFAULT_BACK_COLOR);
        if (0 == acDisplayBuff[0]) {
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, TIP_NONE);
        } else {
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
        }
        DRAW_DEFAULT();
        // UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, "Please input: ");
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);
        Lib_LcdRefresh();

        sRC = UIWaitKey(iTimeout, 1);
        if (sRC != UI_INPUT_ENTER) {
            return sRC;
        }

        DRAW_DEFAULT();
        UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PLEASE_INPUT);
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, "");
        Lib_LcdRefresh();

        ucInputLen = IP_SIZE;
        memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
        if (ucBitMap == HOST1IP_BIT || ucBitMap == HOST2IP_BIT || ucBitMap == TMS1IP_BIT || ucBitMap == TMS2IP_BIT) {
            memcpy(acDisplayBuff, acParam, ucParamLen);
            // sRC = UIInputWifiIP(0, 5, (unsigned char*)acDisplayBuff, &ucInputLen, iTimeout, 0, 0);
            sRC = UIInputIP(0, 5, (unsigned char *)acDisplayBuff, &ucInputLen, iTimeout, 0);
        } else {
            sRC = UIInputIP(0, 5, (unsigned char *)acDisplayBuff, &ucInputLen, iTimeout, 0);
        }

        //      TRACESTRBUF((unsigned char *)"acDisplayBuff:", (unsigned char*)acDisplayBuff, ucInputLen);

        if (UI_INPUT_CANCEL == sRC) {
            // return sRC;
            continue;
        } else if (UI_INPUT_TIMEOUT == sRC) {
            // 超时退出
            return sRC;
        } else if (UI_INPUT_DOWN == sRC) {
            // 翻页
            return sRC;
        } else if (UI_INPUT_UP == sRC) {
            // 翻页
            return sRC;
        } else if (UI_INPUT_ENTER == sRC) {
            if ((ucInputLen < 6) || (ucInputLen > IP_SIZE)) {
                if (0 == ucInputLen) {
                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);
                } else {
                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
                }

                UIWaitKey(3000, 1);
                goto WAIT_INPUT;
            } else {
                //              sRC = TerminalParamSet(ucBitMap, (unsigned char*)acDisplayBuff, ucInputLen);
                if (ucBitMap == 0) {
                    sRC = Lib_WlsSetDns((unsigned char *)acDisplayBuff, (unsigned char *)acParam1);
                } else if (ucBitMap == 1) {
                    sRC = Lib_WlsSetDns((unsigned char *)acParam1, (unsigned char *)acDisplayBuff);
                } else {
                    sRC = ServerParamSet(ucBitMap, (unsigned char *)acDisplayBuff, ucInputLen);
                }
                if (sRC < 0) {
                    MessageBox(TIP_SET_FAIL, MB_COLOR_RED | MB_CENTER | MB_NOKEY, 3000);
                    return sRC;
                }

                BUFCLR(pDispBuf);
                strcat(pDispBuf, pcP);
                strcat(pDispBuf, "\n");
                strcat(pDispBuf, acDisplayBuff);
                MessageBox(pDispBuf, MB_COLOR_GREEN | MB_CENTER | MB_NOKEY, 3000);
                return UI_INPUT_ENTER;
            }
        }
    }
}

static short UISetDNSMain(int iTimeout) {
    return UISetIP(0, iTimeout);
}

static short UISetDNSBack(int iTimeout) {
    return UISetIP(1, iTimeout);
}

static short UIDNSParamCfg(int iTimeout) {
    short sRC;
    UI_FUN aUiFun[] =
        {
            UISetDNSMain,  // DNS主机
            UISetDNSBack,  // DNS备用
        };
    char acDisplayBuff[48];
    unsigned char i;
    unsigned char ucTotalItems;

    ucTotalItems = sizeof(aUiFun) / sizeof(UI_FUN);
    i = 0;
    while (1) {
        sprintf(acDisplayBuff, "%s [%d/%d]", MENU_DNS_SET, (i + 1), ucTotalItems);
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        DRAW_TITLE(acDisplayBuff);
        Lib_LcdRefresh();

        sRC = (aUiFun[i])(iTimeout);
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                if (i > 0) {
                    i--;
                } else {
                    i = (ucTotalItems - 1);
                }
                break;
            case UI_INPUT_ENTER:
            case UI_INPUT_DOWN:
                i++;
                if (i >= ucTotalItems) {
                    i = 0;
                }
                break;
            default:
                break;
        }
    }
}

short UICommParamSet(int timeout) {
    STMenu menuList[] =
        {
            {MENU_APN, UIGprsParamCfg, timeout},
            {MENU_DNS, UIDNSParamCfg, timeout},
        };

    return UICreatSubMenu(timeout, MENU_APN_DNS, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

/**
 * @brief 消费界面。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - 0，表示成功；
 * - <0，表示失败。
 */
static short UIConsume(int iTimeout) {
    //     MessageBox("UIConsume() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)

    //     uint8_t string[50] = { 0 };
    //     uint8_t portNumber = 0;
    //
    //     sprintf(string, "opening res: %d", Lib_ComOpen(portNumber, "9600,8,n,1"));
    //     MessageBox(string, MB_ANYKEY | MB_CENTER | MB_CENTER, 15000);
    //
    //     sprintf(string, "sending res: %d", Lib_ComSend(portNumber, "Hello", strlen("hello")));
    //     MessageBox(string, MB_ANYKEY | MB_CENTER | MB_CENTER, 15000);
    //
    //     sprintf(string, "closing res: %d", Lib_ComClose(portNumber));
    //     MessageBox(string, MB_ANYKEY | MB_CENTER | MB_CENTER, 15000);
    // )
    short sRC = UIOnlineTrade(iTimeout, TT_CONSUMPTION);

    return sRC;
}
//-----------------------------------------------------------------------------
// 名称：tphGetCharPosFromStr
// 功能：获取一串字符中某个字符的偏移量
// 参数：ucChar     - in -  待寻找的字符
//       pucData    - in -  待解析数据
//       uiDataLen  - in -  数据长度
// 返回：
// 说明：
//-----------------------------------------------------------------------------
unsigned int Lib_GetCharPosFromStr(unsigned char ucChar, unsigned char *pucData, unsigned int uiDataLen) {
    unsigned int uiPos = 0;

    while (uiPos < uiDataLen) {
        if (ucChar == pucData[uiPos]) {
            return uiPos;
        }

        uiPos++;
    }

    return uiDataLen;
}

//-----------------------------------------------------------------------------
// 名称：UIQRCodePayMenu
// 功能：扫码支付 带主扫功能
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
short UIQRCodePayMenu(int iTimeout) {
    // return UIBSXCodePayMenu(iTimeout);
    ///*
    short sRC;

    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 30, 320, 210);

    CamEnableControl(1);
    sRC = UIOnlineBSQrcodeTrade(iTimeout, TT_QR_CONSUMPTION);
    CamEnableControl(0);

    return sRC;
}

//----------------------------------add by leeon--------------------------------

t_OperatorTable s_OperatorList[16];

short UIOperatorList(int iTimeout) {
    short sRC = TY_OK;
    short sSelect = 0;
    int iMenuTimeout = 60000;
    // int netmode = 0;
    char *apcMenu[8];
    char buf[512];
    char *ptr = NULL, *temp = NULL;
    unsigned long s_time = 0, timeout = 1000 * 60 * 3;
    int flag = 0, sumpage = 0, index = 0, num = 0;
    s_time = Lib_SysGetTimer();

    // 如果是网络制式锁定模式, 先提示是否解锁, 再搜索运营商列表
    if (Lib_WlsGetNetMode() != 0) {
        if (UI_INPUT_ENTER == MessageBox(TIP_UNLOCKING, MB_COLOR_YELLOW | MB_CENTER | MB_ICONQUESTION | MB_YESNO, 5000)) {
            Lib_LcdDrowArea(RGB565_WHITE, 0, 30, LCD_WIDTH, 210);
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_SET_AUTOMODE);
            if (Lib_WlsSetOperator(0, NULL, 0) < 0) {
                MessageBox(TIP_ERROR, MB_CENTER | MB_COLOR_RED | MB_ICONINFORMATION | MB_ANYKEY, 1000);
            } else {
                MessageBox(TIP_OK, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 1000);
            }
        }
    }

    MessageBox(TIP_WAIT_3MINS, MB_CENTER | MB_COLOR_YELLOW | MB_ICONINFORMATION | MB_NOKEY, 0);

    for (;;) {
        if (Lib_SysGetTimer() > (s_time + timeout)) {
            return TY_ERR;
        }
        if (Lib_WlsGetOperatorList(buf, sizeof(buf)) == TY_OK) {
            break;
        }
        Lib_KbGetKey();
    }

    memset(s_OperatorList, 0, sizeof(s_OperatorList));
    temp = buf;
    int i = 0;
    for (i = 0; i < ITEM_OF(s_OperatorList); i++) {
        ptr = strstr(temp, "(");
        if (!ptr) {
            break;
        } else {
            sscanf(ptr, "(%d,\"%31[^\"]\",\"%15[^\"]\",\"%7[^\"]\",%d)", &s_OperatorList[i].status, s_OperatorList[i].longname, s_OperatorList[i].shortname, s_OperatorList[i].plmn, &s_OperatorList[i].mode);
            snprintf(s_OperatorList[i].view, sizeof(s_OperatorList[i].view) - 1, " %d-%s-%d", s_OperatorList[i].status, s_OperatorList[i].shortname, s_OperatorList[i].mode);
            apcMenu[i] = s_OperatorList[i].view;
            Lib_Trace("UIOperatorList %d,%s,%s,%s,%d", s_OperatorList[i].status, s_OperatorList[i].longname, s_OperatorList[i].shortname, s_OperatorList[i].plmn, s_OperatorList[i].mode);
            temp = ptr + 1;
            if (s_OperatorList[i].status == 2)  // 当前运营商高亮
                flag = i;
        }
    }
    // 清屏
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 30, 320, 210);
    sumpage = ((i % 4) ? (i / 4 + 1) : (i / 4));
    while (1) {
        num = (index < (sumpage - 1)) ? 4 : i % 4;
        if (i % 4 == 0)
            num = 4;
        // 显示设置菜单界面
        if ((flag >= (index * 4)) && (flag < ((index + 1) * 4)))
            ShowUiMenuPackY(MENU_OPERATOR_LIST, (char **)&apcMenu[index * 4], num, flag % 4);
        else
            ShowUiMenuPackY(MENU_OPERATOR_LIST, (char **)&apcMenu[index * 4], num, 0xff);

        sSelect = UIWaitKey(iMenuTimeout, 0);
        if (sSelect >= '0' && sRC <= '9')
            sSelect -= '0';
        // Lib_Trace("UIOperatorList i=%d,sumpage=%d,index=%d, num=%d", i, sumpage, index, num);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "UIOperatorList i: %d, sumpage: %d, index: %d, num: %d", i, sumpage, index, num);
        switch (sSelect) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sSelect;
            case UI_INPUT_UP:
                index++;
                index %= sumpage;
                break;
            case UI_INPUT_DOWN:
                if (index == 0)
                    index = sumpage;
                index--;
                break;
            case 0x01:
            case 0x02:
            case 0x03:
            case 0x04:
                MessageBox(TIP_WAIT_3MINS, MB_CENTER | MB_COLOR_YELLOW | MB_ICONINFORMATION | MB_NOKEY, 0);
                sRC = Lib_WlsSetOperator(1, s_OperatorList[index * 4 + sSelect - 1].plmn, s_OperatorList[index * 4 + sSelect - 1].mode);
                if (sRC < 0)
                    MessageBox(TIP_ERROR, MB_CENTER | MB_COLOR_RED | MB_ICONINFORMATION | MB_ANYKEY, 3000);
                else
                    MessageBox(TIP_OK, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);
                return TY_OK;
                ;
            default:
                break;
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "sRC: %hd", sRC);
    return sRC;
}

//-----------------------------------------------------------------------------
// 名称：UIEnterGprsModeCfg
// 功能：gprs模式设置
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIEnterGprsModeCfg(int timeout) {
    return UIGprsNetModeCfg(timeout, Lib_WlsGetNetMode() >> 1);
}

//-----------------------------------------------------------------------------
// 名称：UIOnlineSubMenu
// 功能：联网子菜单设置
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIOnlineSubMenu(int timeout) {
    timeout = 60000;
    STMenu menuList[] =
        {
            {MENU_NET_MODE_SETTING, UIEnterGprsModeCfg, timeout},
            {MENU_APN_DNS_SETTING, UICommParamSet, timeout},
            {MENU_OPERATOR_LIST, UIOperatorList, timeout},
        };

    return UICreatSubMenu(timeout, MENU_TEST_SUBTITLE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

//-----------------------------------------------------------------------------
// 名称：UIEnterDebugSwitch
// 功能：调试开关设置
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIEnterDebugSwitch(int timeout) {
    Lib_TraceLogConfig(0x80);
    MessageBox(TIP_SET_SUCC, MB_CENTER | MB_COLOR_GREEN | MB_ANYKEY, 2000);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UIOnlineComTest
// 功能：回响测试
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIOnlineMenu(int timeout) {
    timeout = 60000;
    STMenu menuList[] =
        {
            {MENU_ONLINE, UIOnlineComTest, timeout},
            {MENU_ONLINESET, UIOnlineSubMenu, timeout},
            {MENU_DEBUG_SWITCH, UIEnterDebugSwitch, timeout},
            {MENU_CONNECTION_MODE, UIConnectionModeSet, timeout},
        };

    return UICreatSubMenu(timeout, MENU_TEST_TITLE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

// 亮度设置
void UISlideBrightValue(unsigned char ucValue, unsigned char ucMax) {
    unsigned short *pBuf;
    unsigned int Bufsize;
    char pDispBuf[64];
    unsigned char ucStep;
    unsigned char ucStepAdd;

    ucStep = ((LCD_W - 12 - 12) - 20) / ucMax;
    ucStepAdd = (((LCD_W - 12 - 12) - 20) % ucMax) / 2;
    Bufsize = 0x5000;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }

    Lib_LcdDrowArea(RGB_USER_LIGHT_GREY, 12, 160, LCD_W - 12 - 12, 30);
    if (0 == ucValue) {
        /* code */
    } else {
        Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 12 + 10 + ucStepAdd, 160 + 5, ucValue * ucStep, 20);
    }

    WIDGET_TEXT Text;
    Text.w = 320;
    Text.h = 30;

    Text.ForegroundColorText = BACK565_RED;
    Text.BackgroundColorText = DEFAULT_BACK_COLOR;
    Text.FontTextEn = FONT_10X20;
    Text.FontTextCn = FONT_20X20;
    BUFCLR(pDispBuf);
    sprintf((char *)pDispBuf, "%d", ucValue);
    Text.pText = (unsigned char *)pDispBuf;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 120, Text.w, Text.h);

    if (pBuf) {
        Lib_free(pBuf);
    }
}

void UILabelBrightValue(unsigned char ucMax) {
    unsigned short *pBuf;
    unsigned int Bufsize;
    char pDispBuf[64];

    Bufsize = 0x5000;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }

    WIDGET_TEXT Text;
    Text.w = 320;
    Text.h = 30;

    Text.ForegroundColorText = RGB_USER_DARK_GREY;
    Text.BackgroundColorText = DEFAULT_BACK_COLOR;

    Text.FontTextEn = FONT_8X16;
    Text.FontTextCn = FONT_16X16;
    BUFCLR(pDispBuf);
    sprintf((char *)pDispBuf, "%s (1-%d)", TIP_CURRENT, ucMax);
    Text.pText = (unsigned char *)pDispBuf;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 86, Text.w, Text.h);

    Text.FontTextEn = FONT_8X16;
    Text.FontTextCn = FONT_16X16;
    Text.pText = (unsigned char *)TIP_ARR_NUM_TO_SET;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 210, Text.w, Text.h);

    if (pBuf) {
        Lib_free(pBuf);
    }
}

//-----------------------------------------------------------------------------
/**
 * @brief 本机IP地址。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - UI_INPUT_CANCEL
 * - UI_INPUT_TIMEOUT
 * - UI_INPUT_UP
 * - UI_INPUT_DOWN
 */
short UISetHostAddr(char *pInT, unsigned char ucBitMap, int iTimeout) {
#define MAX_CHAR_COUNT (20)
    short sRC = TY_OK;
    char acParam[60] = {0};
    char acDisplayBuff[60] = {0};
    // unsigned char ucTitleLen = 0;
    unsigned char ucZm = 0;
    unsigned char ucParamLen = 0;
    unsigned char ucInputMethod = 1;

    while (1) {
        // 服务器域名
        ucParamLen = NETWORK_ADDR_SIZE;
        if (TY_OK != ServerParamGet(ucBitMap, (unsigned char *)acParam, &ucParamLen)) {
            ucParamLen = 0;
        }

        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pInT);

        if (!ucParamLen) {
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, TIP_NONE);
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, "");
        } else {
            if (ucParamLen <= MAX_CHAR_COUNT) {
                memcpy(acDisplayBuff, acParam, ucParamLen);
                acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
                UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, "");
            } else {
                memcpy(acDisplayBuff, acParam, MAX_CHAR_COUNT);
                acDisplayBuff[MAX_CHAR_COUNT] = 0;  // 字符串结束符
                UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                memcpy(acDisplayBuff, acParam + MAX_CHAR_COUNT, ucParamLen - 24);
                acDisplayBuff[ucParamLen - MAX_CHAR_COUNT] = 0;  // 字符串结束符
                UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
            }
        }

        UITextAlign(ALIGN_L, MAX_COM_LINES - 2, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);

        sRC = UIWaitKey(iTimeout, 1);
        if (sRC < 0) {
            return sRC;
        } else if (UI_INPUT_ENTER == sRC) {
            ucParamLen = 0;

            while (1) {
                UIClearRect(0, 5, LCD_MAX_SEG, MAX_COM_LINES - 5);

                if (ucInputMethod != 0) {
                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_ALPHA_INPUT);
                } else {
                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_DIGIT_INPUT);
                }

                if (ucParamLen <= MAX_CHAR_COUNT) {
                    memcpy(acDisplayBuff, acParam, ucParamLen);
                    acDisplayBuff[ucParamLen] = '_';    // 字符串结束符
                    acDisplayBuff[ucParamLen + 1] = 0;  // 字符串结束符
                    if (ucParamLen == MAX_CHAR_COUNT) {
                        acDisplayBuff[ucParamLen] = 0;
                    }
                    UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                    if (ucParamLen == MAX_CHAR_COUNT) {
                        UITextAlign(ALIGN_M, 6, DISP_MODE_NORMAL, "_");
                    } else {
                        UITextAlign(ALIGN_M, 6, DISP_MODE_NORMAL, "");
                    }
                } else {
                    memcpy(acDisplayBuff, acParam, MAX_CHAR_COUNT);
                    acDisplayBuff[MAX_CHAR_COUNT] = 0;  // 字符串结束符
                    UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                    memcpy(acDisplayBuff, acParam + MAX_CHAR_COUNT, ucParamLen - MAX_CHAR_COUNT);
                    acDisplayBuff[ucParamLen - MAX_CHAR_COUNT] = '_';    // 字符串结束符
                    acDisplayBuff[ucParamLen - MAX_CHAR_COUNT + 1] = 0;  // 字符串结束符
                    UITextAlign(ALIGN_M, 6, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                }

                sRC = UIWaitKey(iTimeout, 1);
                TRACE("sRC=0x%x\n", sRC);

                if (UI_INPUT_CANCEL == sRC) {
                    return sRC;
                } else if (UI_INPUT_TIMEOUT == sRC) {
                    // 超时退出
                    return sRC;
                } else if (UI_INPUT_ZM == sRC) {
                    ucInputMethod = (0 == ucInputMethod) ? 1 : 0;
                } else if (UI_INPUT_CLEAR == sRC) {
                    if (ucParamLen > 0) {
                        ucParamLen--;
                    }
                } else if (UI_INPUT_ENTER == sRC) {
                    // 域名
                    if (3 > ucParamLen)  // 域名不能小于3
                    {
                        UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PARA_LEN_ERR);
                        ucParamLen = 0;
                        UIWaitKey(3000, 1);
                        continue;
                    }

                    sRC = ServerParamSet(ucBitMap, (unsigned char *)acParam, ucParamLen);
                    if (sRC < 0) {
                        return sRC;
                    }

                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_SET_SUCC);
                    UIWaitKey(3000, 1);
                    break;
                }
                // 英文输入
                else if (1 == ucInputMethod) {
                    if (ucParamLen >= NETWORK_ADDR_SIZE) {
                        continue;
                    }

                    if ((sRC >= '0') && (sRC <= '9')) {
                        KbSetKey((unsigned char)sRC);

                        // 输入英文+特殊字符（不支持转义字符）
                        // sRC = KbWaitZM(&ucZm, iTimeout, MAX_COM_LINES-1);
                        sRC = KbWaitAsc(&ucZm, iTimeout, MAX_COM_LINES - 1);
                        if (KB_RETURN_OK == sRC) {
                            acParam[ucParamLen++] = ucZm;
                        }
                    }
                } else if ((sRC >= '0') && (sRC <= '9')) {
                    if (ucParamLen >= NETWORK_ADDR_SIZE) {
                        continue;
                    }

                    acParam[ucParamLen++] = sRC;
                }
            }
        }
    }

    return sRC;
}

//-----------------------------------------------------------------------------
// @brief 设置网络端口号
//
// @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
//                       >0，超时后返回；
//                      ==0，立即返回；
//                       <0，永远等待按键，直到CANCEL按键。
// @return
// - UI_INPUT_CANCEL
// - UI_INPUT_TIMEOUT
// - UI_INPUT_UP
// - UI_INPUT_DOWN
//-----------------------------------------------------------------------------
short UISetPort(char *pInT, unsigned char ucBitMap, unsigned char ucBitMapLen, int iTimeout) {
    short sRC = TY_OK;
    char acParam[64] = {0};
    char acDisplayBuff[64] = {0};
    unsigned char ucInputLen = 0;
    unsigned char ucParamLen = 0;
    unsigned char aucTemp[4] = {0};

    while (1) {
        // 通用参数
        ucParamLen = ucBitMapLen;
        sRC = ServerParamGet(ucBitMap, (unsigned char *)acParam, &ucParamLen);

        if (TY_OK == sRC) {
            memcpy(acDisplayBuff, acParam, ucParamLen);
            acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
        } else {
            ucParamLen = 0;
            acDisplayBuff[0] = 0;  // 字符串结束符
        }

        UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
        UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pInT);
        if (0 == acDisplayBuff[0]) {
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, TIP_NONE);
        } else {
            UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
        }
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);

        sRC = UIWaitKey(iTimeout, 1);
        if (sRC < 0) {
            return sRC;
        } else if (UI_INPUT_ENTER == sRC) {
        WAIT_INPUT:
            if (ucParamLen) {
                memcpy(acDisplayBuff, acParam, ucParamLen);
                acDisplayBuff[ucParamLen] = 0;  // 字符串结束符
            } else {
                acDisplayBuff[0] = 0;  // 字符串结束符
            }

            UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
            UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pInT);
            UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PLEASE_INPUT);
            if (0 == acDisplayBuff[0]) {
                UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, TIP_NONE);
            } else {
                UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
            }

            ucInputLen = ucBitMapLen;
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
            sRC = UIInput(0, 5, NULL, (unsigned char *)acDisplayBuff, &ucInputLen, INPUT_DIGIT_MODE, iTimeout, 1);
            if (UI_INPUT_ENTER == sRC) {
                if (!ucInputLen) {
                    // UIClearRect(0, 3, LCD_MAX_SEG, 1);
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);

                    UIWaitKey(3000, 1);
                    goto WAIT_INPUT;
                }
                // 输入不能大于65535
                else if (5 == ucInputLen) {
                    AscToBcd(acDisplayBuff, (unsigned char *)aucTemp, 5);
                    if (BcdToInt((unsigned char *)aucTemp, 3) > 65535) {
                        // UIClearRect(0, 3, LCD_MAX_SEG, 1);
                        UIText(ALIGN_L, 5, DISP_MODE_NORMAL, "%s %d!", TIP_PARA_CANNOT_MORE, 65535);

                        UIWaitKey(3000, 1);
                        goto WAIT_INPUT;
                    }
                }

                sRC = ServerParamSet(ucBitMap, (unsigned char *)acDisplayBuff, ucInputLen);
                if (sRC < 0) {
                    return sRC;
                }

                UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
                UITextAlign(ALIGN_L, 1, DISP_MODE_NORMAL, pInT);
                if (0 == acDisplayBuff[0]) {
                    UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, TIP_NONE);
                } else {
                    UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, (const char *)acDisplayBuff);
                }

                UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_SET_SUCC);
                UIWaitKey(3000, 1);
            }
        }
    }

    return sRC;
}

static short UISetHost1IP(int iTimeout) {
    return UISetIP(HOST1IP_BIT, iTimeout);
}

static short UISetHost1Port(int iTimeout) {
    return UISetPort(TIP_SERVER_PORT_MAIN, HOST1PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetHost2IP(int iTimeout) {
    return UISetIP(HOST2IP_BIT, iTimeout);
}

static short UISetHost2Port(int iTimeout) {
    return UISetPort(TIP_SERVER_PORT_BACK, HOST2PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetPospServerName(int iTimeout) {
    return UISetHostAddr(TIP_DOMAIN_NAME_MAIN, NET_NAME_POSP_BIT, iTimeout);
}

static short UISetPospServerNamePort(int iTimeout) {
    return UISetPort(TIP_DOMAIN_PORT_MAIN, NET_NAME_POSP_PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetPospServerName2(int iTimeout) {
    return UISetHostAddr(TIP_DOMAIN_NAME_BACK, NET_NAME_POSP_2_BIT, iTimeout);
}

static short UISetPospServerNamePort2(int iTimeout) {
    return UISetPort(TIP_DOMAIN_PORT_BACK, NET_NAME_POSP_PORT_2_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetTmsHost1IP(int iTimeout) {
    return UISetIP(TMS1IP_BIT, iTimeout);
}

static short UISetTmsHost1Port(int iTimeout) {
    return UISetPort(TIP_TMS_SERVER_PORT_MAIN, TMS1PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetTmsHost2IP(int iTimeout) {
    return UISetIP(TMS2IP_BIT, iTimeout);
}

static short UISetTmsHost2Port(int iTimeout) {
    return UISetPort(TIP_TMS_SERVER_PORT_BACK, TMS2PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetTmsServerName(int iTimeout) {
    return UISetHostAddr(TIP_TMS_DOMAIN_NAME_MAIN, NET_NAME_TMS_BIT, iTimeout);
}

static short UISetTmsServerNamePort(int iTimeout) {
    return UISetPort(TIP_TMS_DOMAIN_PORT_MAIN, NET_NAME_TMS_PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetTmsServerName2(int iTimeout) {
    return UISetHostAddr(TIP_TMS_DOMAIN_NAME_BACK, NET_NAME_TMS_2_BIT, iTimeout);
}

static short UISetTmsServerNamePort2(int iTimeout) {
    return UISetPort(TIP_TMS_DOMAIN_PORT_BACK, NET_NAME_TMS_PORT_2_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UISetModuleServerName(int iTimeout) {
    return UISetHostAddr(TIP_TMS_OS_DOMAIN_NAME_MAIN, NET_NAME_MODULE_BIT, iTimeout);
}

static short UISetModuleServerNamePort(int iTimeout) {
    return UISetPort(TIP_TMS_OS_DOMAIN_PORT_MAIN, NET_NAME_MODULE_PORT_BIT, NETWORK_PORT_SIZE, iTimeout);
}

static short UINetParaCfg(int iTimeout) {
    short sRC = TY_OK;
    unsigned char i = 0;
    unsigned char ucTotalItems = 0;
    unsigned char acDisplayBuff[64] = {0};
    static UI_FUN aUiFun[] = {
        UISetHost1IP,              // 主机1IP
        UISetHost1Port,            // 主机1端口
        UISetHost2IP,              // 主机2IP
        UISetHost2Port,            // 主机2端口
        UISetPospServerName,       // POSP主域名
        UISetPospServerNamePort,   // POSP主域名端口
        UISetPospServerName2,      // POSP备域名
        UISetPospServerNamePort2,  // POSP主域名端口
    };

    ucTotalItems = sizeof(aUiFun) / sizeof(UI_FUN);

    if (ucTotalItems == 0) {
        return TY_ERR;
    }

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

    while (1) {
        sprintf((char *)acDisplayBuff, "%s [%d/%d]", TIP_POSP_CFG, i + 1, ucTotalItems);
        UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL, (const char *)acDisplayBuff);

        sRC = (aUiFun[i])(iTimeout);

        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                if (i > 0) {
                    i--;
                } else {
                    i = (ucTotalItems - 1);
                }
                break;
            case UI_INPUT_DOWN:
                i++;
                if (i >= ucTotalItems) {
                    i = 0;
                }
                break;
            default:
                break;
        }
    }

    return sRC;
}

static short UITmsParaCfg(int iTimeout) {
    short sRC = TY_OK;
    unsigned char i = 0;
    unsigned char ucTotalItems = 0;
    unsigned char acDisplayBuff[64] = {0};
    static UI_FUN aUiFun[] = {
        UISetTmsHost1IP,          // TMS 1IP
        UISetTmsHost1Port,        // TMS 1端口
        UISetTmsHost2IP,          // TMS2 IP
        UISetTmsHost2Port,        // TMS2 端口
        UISetTmsServerName,       // TMS主域名
        UISetTmsServerNamePort,   // TMS主域名端口
        UISetTmsServerName2,      // TMS备域名
        UISetTmsServerNamePort2,  // TMS主域名端口
    };

    ucTotalItems = sizeof(aUiFun) / sizeof(UI_FUN);

    if (ucTotalItems == 0) {
        return TY_ERR;
    }

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

    while (1) {
        sprintf((char *)acDisplayBuff, "%s [%d/%d]", TIP_TMS_CFG, i + 1, ucTotalItems);
        UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL, (const char *)acDisplayBuff);

        sRC = (aUiFun[i])(iTimeout);

        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                if (i > 0) {
                    i--;
                } else {
                    i = (ucTotalItems - 1);
                }
                break;
            case UI_INPUT_DOWN:
                i++;
                if (i >= ucTotalItems) {
                    i = 0;
                }
                break;
            default:
                break;
        }
    }

    return sRC;
}

static short UITmsModuleParaCfg(int iTimeout) {
    short sRC = TY_OK;
    unsigned char i = 0;
    unsigned char ucTotalItems = 0;
    unsigned char acDisplayBuff[64] = {0};
    static UI_FUN aUiFun[] = {
        UISetModuleServerName,      // TMS模块域名
        UISetModuleServerNamePort,  // TMS模块端口
    };

    ucTotalItems = sizeof(aUiFun) / sizeof(UI_FUN);

    if (ucTotalItems == 0) {
        return TY_ERR;
    }

    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

    while (1) {
        sprintf((char *)acDisplayBuff, "%s [%d/%d]", MENU_TMS_OTHER_SERVER, i + 1, ucTotalItems);
        UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL, (const char *)acDisplayBuff);

        sRC = (aUiFun[i])(iTimeout);

        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                if (i > 0) {
                    i--;
                } else {
                    i = (ucTotalItems - 1);
                }
                break;
            case UI_INPUT_DOWN:
                i++;
                if (i >= ucTotalItems) {
                    i = 0;
                }
                break;
            default:
                break;
        }
    }

    return sRC;
}

/**
 * @brief 设置终端其他参数。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - UI_INPUT_CANCEL
 * - UI_INPUT_TIMEOUT
 * - UI_INPUT_UP
 * - UI_INPUT_DOWN
 */
static short UISetStTerminalOp1(char *pInT, unsigned char ucBitMap, unsigned char ucBitMapLen, int iTimeout) {
    short sRC = TY_OK;
    char acDisplayBuff[40] = {0};
    char acParam[22] = {0};
    unsigned char ucParamLen = 0;
    unsigned char ucInputLen = 0;
    unsigned char ucLen = 0;

    ucLen = strlen(pInT);
    if (ucLen > 30) {
        ucLen = 30;
    }

    while (1) {
        // 通用参数
        ucParamLen = ucBitMapLen;
        sRC = ServerParamGet(ucBitMap, (unsigned char *)acParam, &ucParamLen);
        if (TY_OK != sRC) {
            ucParamLen = 0;
            acParam[0] = 0x30;  // 字符串结束符
        }

        // 显示待设置业务名称
        memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
        memcpy(acDisplayBuff, pInT, ucLen);
        UIClearRect(0, 3, LCD_MAX_SEG, MAX_COM_LINES - 3);
        UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, acDisplayBuff);
        UIText(ALIGN_L, 3, DISP_MODE_NORMAL, "[%d]:%s [%d]:%s", 1, TIP_YES, 0, TIP_NO);

        memset(acDisplayBuff, 0, sizeof(acDisplayBuff));
        if (acParam[0] != '0') {
            sprintf(acDisplayBuff, "%s: %s", TIP_CURRENT_RESULT, TIP_YES);
        } else {
            sprintf(acDisplayBuff, "%s: %s", TIP_CURRENT_RESULT, TIP_NO);
        }
        UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, acDisplayBuff);
        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_ENTER_TO_EDIT);

        // WAIT_INPUT:

        // 等待用户操作
        sRC = UIWaitKey(iTimeout, 1);
        if (UI_INPUT_ENTER == sRC) {
            UIClearRect(0, 5, LCD_MAX_SEG, MAX_COM_LINES - 5);
            UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, TIP_PLEASE_INPUT);
            ucInputLen = 1;
            memset(acDisplayBuff, 0, sizeof(acDisplayBuff));

            sRC = UIInput(0, 5,
                          "",
                          (unsigned char *)acDisplayBuff, &ucInputLen,
                          INPUT_DIGIT_MODE,
                          //                  (INPUT_MATCH_LEN | INPUT_EN_ZERO_LEN | INPUT_DIGIT_MODE),
                          iTimeout, 1);

            if (UI_INPUT_ENTER == sRC) {
                if (1 != ucInputLen) {
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_CANNOT_EMPTY);
                    UIWaitKey(3000, 1);
                    // goto WAIT_INPUT;
                    continue;
                } else {
                    if (acDisplayBuff[0] > '1') {
                        UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_PARA_INPUT_ERR);
                        UIWaitKey(3000, 1);
                        // goto WAIT_INPUT;
                        continue;
                    }

                    sRC = ServerParamSet(ucBitMap, (unsigned char *)acDisplayBuff, ucBitMapLen);
                    if (sRC < 0) {
                        return sRC;
                    }

                    UIClearRect(0, 3, LCD_MAX_SEG, MAX_COM_LINES - 3);
                    if (acDisplayBuff[0] != '0') {
                        sprintf(acDisplayBuff, "%s: %s", TIP_CURRENT_RESULT, TIP_YES);
                    } else {
                        sprintf(acDisplayBuff, "%s: %s", TIP_CURRENT_RESULT, TIP_NO);
                    }
                    UITextAlign(ALIGN_L, 4, DISP_MODE_NORMAL, acDisplayBuff);
                    UITextAlign(ALIGN_L, 5, DISP_MODE_NORMAL, TIP_SET_SUCC);
                    UIWaitKey(3000, 1);
                }
                return sRC;
            }
        } else if ((UI_INPUT_TIMEOUT == sRC) || (UI_INPUT_CANCEL == sRC)) {
            return sRC;
        } else if ((UI_INPUT_UP == sRC) || (UI_INPUT_DOWN == sRC)) {
            // 复用该函数 使在设置按键声音的时候 能够上下键翻页
            // if (BUZZERBEEP_CLOSE_SET_BIT == ucBitMap)
            {
                return sRC;
            }
        }
    }
}

/**
 * @brief 设置POSP服务器访问方式。
 *
 * @param[in]  iTimeout，界面超时。单位：毫秒。取值范围：-1 ~ 655350
 *                       >0，超时后返回；
 *                      ==0，立即返回；
 *                       <0，永远等待按键，直到CANCEL按键。
 * @return
 * - UI_INPUT_CANCEL
 * - UI_INPUT_TIMEOUT
 * - UI_INPUT_UP
 * - UI_INPUT_DOWN
 */
short UISetPospServerMode(int iTimeout) {
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL, TIP_POSP_MODE_SETTING);

    return UISetStTerminalOp1(TIP_IS_USE_DOMAIN, POSP_SERVER_MODE_BIT, SERVER_MODE_SIZE, iTimeout);
}

short UISetTmsServerMode(int iTimeout) {
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL, TIP_TMS_MODE_SETTING);

    return UISetStTerminalOp1(TIP_IS_USE_DOMAIN, TMS_SERVER_MODE_BIT, SERVER_MODE_SIZE, iTimeout);
}

static short UITmsServerCfg(int timeout) {
    STMenu menuList[] =
        {
            {MENU_TMS_APP_SERVER, UITmsParaCfg, timeout},
            {MENU_TMS_APP_SERVER_MODE, UISetTmsServerMode, timeout},
            {MENU_TMS_OTHER_SERVER, UITmsModuleParaCfg, timeout},
        };

    return UICreatSubMenu(timeout, MENU_TMS, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

short UINetSet(int timeout) {
    timeout = 60000;
    STMenu menuList[] = {
        {/*MENU_NETWORK*/ STRING_RESOURCE_NETWORK, UINetCfgMenu, timeout},
        {/*MENU_POSP*/ STRING_RESOURCE_POS_PARTNER, UINetParaCfg, timeout},
        {/*MENU_POSP_MODE*/ STRING_RESOURCE_POS_PARTNER_MODE, UISetPospServerMode, timeout},
        {/*MENU_TMS*/ STRING_RESOURCE_TMS, UITmsServerCfg, timeout},
    };
    return UICreatSubMenu(timeout, /*MENU_NET_SETTING*/ STRING_RESOURCE_NET_SETTING, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}

short UIBrightSet(int iTimeout) {
    short sRC;
    unsigned char ucBrightLevel;
    unsigned char ucSetBrightLevel;
    unsigned char ucLen;

    // 清屏
    UIClearAllScreenRam();
    // 交换前景色和背景色,达到反选的效果
    DRAW_TITLE(MENU_BRIGHTNESS);
    Lib_LcdRefresh();

    ucLen = 1;
    sRC = TerminalParamGet(BRIGHT_LEVEL_BIT, &ucBrightLevel, &ucLen);
    if (TY_OK != sRC || BRIGHT_LEVEL_MAX < ucBrightLevel || 1 != ucLen) {
        ucBrightLevel = BRIGHT_LEVEL_MAX;
    }
    ucSetBrightLevel = ucBrightLevel;
    UILabelBrightValue(BRIGHT_LEVEL_MAX);

    while (1) {
        UISlideBrightValue(ucSetBrightLevel, BRIGHT_LEVEL_MAX);
        Lib_LcdRefresh();

        g_teminal_param.ucBrightLevel = ucSetBrightLevel;
        Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
        sRC = UIWaitKey(iTimeout, 0);
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
                g_teminal_param.ucBrightLevel = ucBrightLevel;
                MessageBox(/*TIP_WAIT_TIMEOUT*/ STRING_RESOURCE_WAIT_TIMEOUT, MB_CENTER | MB_COLOR_YELLOW | MB_OK, 2000);
                goto RESULT;
                break;

            case UI_INPUT_CANCEL:
                g_teminal_param.ucBrightLevel = ucBrightLevel;
                Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
                // MessageBox("取消设置", MB_CENTER |MB_COLOR_YELLOW|MB_OK, 2000);
                goto RESULT;
                break;

            case UI_INPUT_ENTER:
                ucBrightLevel = ucSetBrightLevel;
                sRC = TerminalParamSet(BRIGHT_LEVEL_BIT, &ucBrightLevel, BRIGHT_LEVEL_SIZE);
                // g_ucAudioLevelResetFlag = 1;
                Lib_LcdSetBrightLevel(ucBrightLevel);
                // AudioPlay(AUDIO_USR_STR, AUDIO_STR_1);  // 同时播报欢迎语提示声音大小
                MessageBox(TIP_SET_SUCC, MB_CENTER | MB_COLOR_GREEN | MB_OK, 3000);
                goto RESULT;
                break;

            case UI_INPUT_UP:
                if (ucSetBrightLevel >= BRIGHT_LEVEL_MAX) {
                    ucSetBrightLevel = BRIGHT_LEVEL_MAX;
                } else {
                    ucSetBrightLevel++;
                }
                break;

            case UI_INPUT_DOWN:
                if (ucSetBrightLevel <= 1) {
                    ucSetBrightLevel = 1;
                } else {
                    ucSetBrightLevel--;
                }
                break;

            // case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
                ucSetBrightLevel = sRC - '0';
                break;

            default:
                break;
        }
    }

RESULT:

    return TY_OK;
}

short UIBeepSet(int iTimeout) {
    short ret;
    unsigned char beep_flag;
    unsigned char beep_len = 1;

    // 清屏
    Lib_LcdDrowArea(RGB565_WHITE, 0, 60, 320, 180);

    Lib_LcdRefresh();

    TerminalParamGet(BEEP_BIT, &beep_flag, &beep_len);

    char *beep_on_menu[] =
        {
            TIP_ON_EN,
            TIP_OFF,
        };

    char *beep_off_menu[] =
        {
            TIP_ON,
            TIP_OFF_EN,
        };

    if (beep_flag == 0) {
        ret = '2';
    } else if (beep_flag == 1) {
        ret = '1';
    } else {
        // 参数不合法，默认开启
        ret = '1';
        beep_flag = 1;
        TerminalParamSet(BEEP_BIT, &beep_flag, beep_len);
    }

    while (1) {
        switch (ret) {
            case '1':
                ShowUiMenuPackY(TIP_BEEP_SETTING, beep_on_menu, ITEM_OF(beep_on_menu), ret - '1');
                beep_flag = 1;
                break;
            case '2':
                ShowUiMenuPackY(TIP_BEEP_SETTING, beep_off_menu, ITEM_OF(beep_off_menu), ret - '1');
                beep_flag = 0;
                break;
        }

        ret = UIWaitKey(iTimeout, 1);
        if ((UI_INPUT_CANCEL == ret) || (UI_INPUT_TIMEOUT == ret)) {
            return ret;
        } else if (ret == UI_INPUT_ENTER) {
            TerminalParamSet(BEEP_BIT, &beep_flag, beep_len);
            return ret;
        }
    }

    // Label_ret:
    return TY_OK;
}

static short UIColorSet(int timeout) {
    STMenu menuList[] =
        {
            {MENU_THEME_BLUE, UISelectThemeColor, THEME_COLOR_BLUE},
            {MENU_THEME_ORANGE, UISelectThemeColor, THEME_COLOR_ORANGE},
            {MENU_THEME_RED, UISelectThemeColor, THEME_COLOR_RED},
        };

    return UICreatSubMenu(timeout, MENU_THEME_TITLE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

static short UILayerDemo(int timeout) {
    int ret = 0;
    short kbRet = 0;
    unsigned short i = 0;
    unsigned short page = 0;
    unsigned short foreColor[MAX_COM_LINES] = {RGB565_WHITE,
                                               RGB565_YELLOW, RGB565_GREEN, RGB565_BLUE, RGB565_CYAN, RGB565_MAGENTA, RGB565_RED};
    unsigned short *dispBuf = NULL;
    unsigned long dispBufSize = 0;
    unsigned char text[128] = {0};
    char *backPic[] = {"backimg1.zip", "backimg2.zip"};
    WIDGET_TEXT widgetText = {0};

    // 创建文本显示的缓存,高度为30的整行显示
    dispBufSize = LINE_HEIGTH * LCD_W * 2;
    dispBuf = (unsigned short *)Lib_malloc(dispBufSize);
    if (dispBuf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    while (1) {
        // 创建图层
        ret = Lib_LcdCreatLayer(0, 0, backPic[page]);
        if (ret != TY_OK) {
            Lib_free(dispBuf);
            return TY_ERR;
        }

        // 开启图层显示
        Lib_LcdCtrlLayerEn(1);
        // 立即刷新状态栏
        UiRefreshNow();

        widgetText.w = LCD_W;
        widgetText.h = LINE_HEIGTH;
        widgetText.FontTextEn = DEFAULT_EN;
        widgetText.FontTextCn = DEFAULT_CN;
        widgetText.BackgroundColorText = RGB565_WHITE;
        widgetText.Align = ALIGN_M;
        // 创建文本并显示
        for (i = 0; i < MAX_COM_LINES; i++) {
            // 首行一行
            if (i == 0) {
                sprintf((char *)text, "Sample page[%d/%d]", page + 1, sizeof(backPic) / sizeof(char *));
            }
            // 最后一行
            else if (i == MAX_COM_LINES - 1) {
                sprintf((char *)text, "%s", "Press [X] to exit, F1/F2 to flip");
            }
            // 正常显示
            else {
                sprintf((char *)text, "[%d] line: %s", i, "Sample text");
            }

            widgetText.ForegroundColorText = foreColor[i];
            widgetText.x = 0;
            widgetText.y = BAR_HEIGTH + LINE_HEIGTH * i;
            widgetText.pText = text;
            widgetText.TextLen = strlen((char *)widgetText.pText);
            Lib_LcdCreatText(&widgetText, dispBuf, dispBufSize);
            Lib_LcdDispMemcpy(dispBuf, widgetText.x, widgetText.y, widgetText.w, widgetText.h);
            Lib_LcdRefresh();
        }

        kbRet = UIWaitKey(timeout, 1);
        if (kbRet == UI_INPUT_CANCEL) {
            // 关闭图层显示
            Lib_LcdCtrlLayerEn(0);
            UiRefreshNow();
            break;
        } else if (kbRet == UI_INPUT_UP) {
            if (page == 0) {
                page = sizeof(backPic) / sizeof(char *);
            }
            page--;
            // 关闭图层显示
            Lib_LcdCtrlLayerEn(0);
            UiRefreshNow();
            UITextAlign(ALIGN_M, MAX_COM_LINES - 2, DISP_MODE_NORMAL, "Switching layer...");
            UIWaitKey(500, 1);
        } else if (kbRet == UI_INPUT_DOWN) {
            page = (page + 1) % (sizeof(backPic) / sizeof(char *));
            // 关闭图层显示
            Lib_LcdCtrlLayerEn(0);
            UiRefreshNow();
            UITextAlign(ALIGN_M, MAX_COM_LINES - 2, DISP_MODE_NORMAL, "Switching layer...");
            UIWaitKey(500, 1);
        }
    }

    Lib_free(dispBuf);

    return TY_OK;
}

static int UIMenuUSBSelect(uint8_t flag) {
    uint8_t *menu[] = {
        MENU_USB_CCID,
        MENU_USB_COM,
    };

    uint8_t ucTotalLines = ARRAY_LENGTH(menu);

    WIDGET_TEXT Text;
    WIDGET_MENU Menu;
    uint16_t *pBuf;
    int Bufsize;
    uint16_t w;
    uint16_t h;
    int i;

    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);

    w = 320;
    h = 32;

    Bufsize = w * h * 2;
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    Text.ForegroundColorText = DEFAULT_BACK_COLOR;
    Text.BackgroundColorText = DEFAULT_FORG_COLOR;

    Text.w = 320;
    Text.h = 28;
    Text.FontTextEn = FONT_10X20;
    Text.FontTextCn = FONT_20X20;
    Text.pText = (uint8_t *)MENU_USB_MODE;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 30, Text.w, Text.h);

    // 菜单控件的高度
    w = 140;
    h = 30;

    for (i = 0; i < ucTotalLines; i++) {
        Menu.w1 = 30;  // seq width
        Menu.w2 = w - Menu.w1;
        Menu.h = h;
        Menu.seq = i + 1;

        Menu.Align = ALIGN_M;
        Menu.pText = (uint8_t *)menu[i];
        Menu.TextLen = strlen((const char *)Menu.pText);

        Menu.FontSeq = FONT_10X20;
        Menu.FontTextEn = FONT_10X20;
        Menu.FontTextCn = FONT_20X20;

        Menu.ForegroundColorSeq = FORE565_MENU1;
        Menu.BackgroundColorSeq = BACK565_MENU1;

        if (i == flag) {
            Menu.ForegroundColorText = DEFAULT_FORG_COLOR;
        } else {
            Menu.ForegroundColorText = FORE565_MENU2;
        }
        Menu.BackgroundColorText = BACK565_MENU2;

        Lib_LcdCreatMenu(&Menu, pBuf, Bufsize);

        // UIMenuLayout_4GWIFISelect(Menu.seq, pBuf, w, h);
        UIDefaultComposition(Menu.seq, pBuf, w, h);
    }

    Lib_LcdRefresh();

    Lib_free(pBuf);

    return TY_OK;
}

static short UIUSBModeCfg(int iTimeout, uint8_t flag) {
    short sRC;

    // FUN_IN;

    //    flag = apiUsbGetMode();
    while (1) {
        UIMenuUSBSelect(flag);
        sRC = UIWaitKey(iTimeout, 0);

        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                flag++;
                flag = flag % 2;
                break;

            case UI_INPUT_DOWN:
                if (flag == 0) {
                    flag = 1;
                } else {
                    flag--;
                }
                break;

            case '1':
            case '2':
                flag = sRC - '1';
                break;
            case UI_INPUT_ENTER:
                Lib_UsbSetMode(flag + 1);
                MessageBox(TIP_OK, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);
                break;

            default:
                break;
        }
    }

    return TY_OK;
}

static int UIMenuGprsNetModeSelect(uint8_t flag) {
    char *menu[] =
        {
            TIP_NET_MODE_AUTO,
            TIP_NET_MODE_2G,
            TIP_NET_MODE_4G};

    unsigned char ucTotalLines;

    WIDGET_TEXT Text;
    WIDGET_MENU Menu;
    uint16_t *pBuf;
    int Bufsize;
    uint16_t w;
    uint16_t h;
    int i;

    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);

    // 注意:由于TEXT和MENU控件共用这个BUF,所以内存申请,需要取最大值
    w = 320;
    h = 32;

    Bufsize = w * h * 2;
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    Text.ForegroundColorText = DEFAULT_BACK_COLOR;
    Text.BackgroundColorText = DEFAULT_FORG_COLOR;

    Text.w = 320;
    Text.h = 28;
    Text.FontTextEn = FONT_10X20;
    Text.FontTextCn = FONT_20X20;
    Text.pText = (uint8_t *)MENU_SET_GPRS_MODE;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 30, Text.w, Text.h);

    // 菜单控件的高度
    w = 248 + 32;
    h = 30;
    ucTotalLines = sizeof(menu) / sizeof(char *);

    for (i = 0; i < ucTotalLines; i++) {
        Menu.w1 = 30;  // seq width
        Menu.w2 = w - Menu.w1;
        Menu.h = h;
        Menu.seq = i + 1;  // 序号

        Menu.Align = ALIGN_L;
        Menu.pText = (uint8_t *)menu[i];
        Menu.TextLen = strlen((const char *)Menu.pText);

        Menu.FontSeq = FONT_10X20;     // 序号字体
        Menu.FontTextEn = FONT_10X20;  // 文本英文字体
        Menu.FontTextCn = FONT_20X20;  // 文本中文字体

        // 数字序号前景色和背景色
        Menu.ForegroundColorSeq = FORE565_MENU1;
        Menu.BackgroundColorSeq = BACK565_MENU1;

        // 文本内容前景色和背景色
        if (i == flag) {
            Menu.ForegroundColorText = DEFAULT_FORG_COLOR;
        } else {
            Menu.ForegroundColorText = FORE565_MENU2;
        }
        Menu.BackgroundColorText = BACK565_MENU2;

        // 生成菜单控件RGB565
        Lib_LcdCreatMenu(&Menu, pBuf, Bufsize);

        // 菜单排版布局函数
        // UIMenuLayout_4GWIFISelect(Menu.seq, pBuf, w, h);
        LayoutPackY(Menu.seq, pBuf, w, h);
    }

    Lib_LcdRefresh();

    Lib_free(pBuf);

    return TY_OK;
}

static short UIGprsNetModeCfg(int iTimeout, uint8_t flag) {
    short sRC;

    // FUN_IN;

    //    flag = apiUsbGetMode();
    while (1) {
        UIMenuGprsNetModeSelect(flag);
        sRC = UIWaitKey(iTimeout, 0);

        switch (sRC) {
            case UI_INPUT_TIMEOUT:
            case UI_INPUT_CANCEL:
                return sRC;

            case UI_INPUT_UP:
                flag++;
                flag = flag % 3;
                break;

            case UI_INPUT_DOWN:
                if (flag == 0) {
                    flag = 2;
                } else {
                    flag--;
                }
                break;

            case '1':
            case '2':
            case '3':
                flag = sRC - '1';
                break;
            case UI_INPUT_ENTER:
                Lib_WlsSetNetMode(flag * 2);
                MessageBox(TIP_OK, MB_CENTER | MB_COLOR_GREEN | MB_ICONINFORMATION | MB_ANYKEY, 3000);
                break;

            default:
                break;
        }
    }

    return TY_OK;
}

static short UIEnterMaintenanceMode(int timeout) {
    Lib_MaintenanceMode();
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UIEnterHwDiag
// 功能：硬件自检
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIEnterHwDiag(int mode) {
    SelfCheckTest(mode);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UISelfCheckMenu
// 功能：自检菜单
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UISelfCheckMenu(int timeout) {
    STMenu menuList[] =
        {
            {MENU_DEV_CHECK, UIEnterHwDiag, SELF_CHECK_MODE_WHOLE},
            {MENU_AGING_CHECK, UIEnterHwDiag, SELF_CHECK_MODE_AGING},
            {MENU_FEATURE_CHECK, UIEnterHwDiag, SELF_CHECK_MODE_SINGLE},
        };

    timeout = 60000;
    return UICreatSubMenu(timeout, MENU_SELF_CHECK, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

//-----------------------------------------------------------------------------
// 名称：UIDebugSwitchSet
// 功能：调试开关设置菜单
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
int16_t UIDebugSwitchSet(int32_t timeout) {
    char *menuName[] = {
        STRING_RESOURCE_OFF_IN_THE_BRACE /*TIP_OFF_EN*/,
        STRING_RESOURCE_ON_TO_DEBUG_TOOLS /*TIP_EN_TO_DEBUG_TOOLS*/,
        STRING_RESOURCE_ON_TO_FILE /*TIP_EN_TO_FILE*/,
        STRING_RESOURCE_ON_UPLOAD_FILE /*TIP_EN_TO_UPLOAD_FILE*/,
    };

    int16_t ret = 0;
    while (true) {
        ShowUiMenuPackY(STRING_RESOURCE_DEBUG_OUTPUT, menuName, /*ITEM_OF(menuName)*/ ARRAY_LENGTH(menuName), GetTraceFlag());

        switch (ret = UIWaitKey(timeout, 0)) {
            case UI_INPUT_CANCEL:
            case UI_INPUT_TIMEOUT:
                return TY_ERR;

            case '1':
            case '2':
            case '3':
            case '4':
                SetTraceLogConfig(ret - '1');
                break;

            default:
                break;
        }
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UIEnterUsbMode
// 功能：USB
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIEnterUsbMode(int timeout) {
    UIUSBModeCfg(timeout, Lib_UsbGetMode() - 1);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UIMoreMenu
// 功能：其他菜单
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
// main function
static short UIMoreMenu_1(int timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {
        {/*MENU_MAINTENANCE*/ STRING_RESOURCE_MAINTENANCE, UIEnterMaintenanceMode, timeout},
        {/*MENU_SELF_CHECK*/ STRING_RESOURCE_SELF_CHECK, UISelfCheckMenu, timeout},
        {/*MENU_DEBUG_SWITCH*/ STRING_RESOURCE_DEBUG_OUTPUT, UIDebugSwitchSet, timeout},
        {/*MENU_USB_MODE*/ STRING_RESOURCE_USB_MODE, UIEnterUsbMode, timeout},
    };
    return UICreatSubMenu(timeout, /*MENU_MORE*/ STRING_RESOURCE_MORE, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}
static short UIReports(int timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {

        {STRING_RESOURCE_LAST_TRANSACTION, transactionsReports_getReportWithLastTransaction, timeout},
        {STRING_RESOURCE_ALL_TRANSACTIONS, transactionsReports_getReportWithFullReciept, timeout},
        //         {/*MENU_MAINTENANCE*/ STRING_RESOURCE_MAINTENANCE, UIEnterMaintenanceMode, timeout},
        //         {/*MENU_SELF_CHECK*/ STRING_RESOURCE_SELF_CHECK, UISelfCheckMenu, timeout},
        //         {/*MENU_DEBUG_SWITCH*/ STRING_RESOURCE_DEBUG_OUTPUT, UIDebugSwitchSet, timeout},
        //         {/*MENU_USB_MODE*/ STRING_RESOURCE_USB_MODE, UIEnterUsbMode, timeout},
        //         {STRING_RESOURCE_NET_SETTING /*MENU_NET_SETTING*/, UINetSet, timeout},
        //         {STRING_RESOURCE_BRIGHTNESS /*MENU_BRIGHTNESS*/, UIBrightSet, timeout},
        //         {STRING_RESOURCE_SYSTEM_TIME /*MENU_SYSTIME_SETTING*/, UISysTimeSet, timeout},
        //         {STRING_RESOURCE_BEEP /*MENU_BEEP*/, UIBeepSet, timeout},
        //         {STRING_RESOURCE_THEME_COLOR /*MENU_THEME_COLOR*/, UIColorSet, timeout},
        // #if (MULTI_LANGUAGE_EN == 1)
        //         {STRING_RESOURCE_LANGUAGE /*MENU_LANGUAGE_SETTING*/, LanguageMenuSet, timeout},
        // #endif
        //         {STRING_RESOURCE_LAYER_DEMO /*MENU_LAYER_DEMO*/, UILayerDemo, timeout}
    };
    return UICreatSubMenu(timeout, /*MENU_MORE*/ STRING_RESOURCE_REPORTS, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}
static short UIMoreMenu(int timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {
        {/*MENU_MAINTENANCE*/ STRING_RESOURCE_REPORTS, UIReports, timeout},
        {/*MENU_MAINTENANCE*/ STRING_RESOURCE_MAINTENANCE, UIEnterMaintenanceMode, timeout},
        {/*MENU_SELF_CHECK*/ STRING_RESOURCE_SELF_CHECK, UISelfCheckMenu, timeout},
        {/*MENU_DEBUG_SWITCH*/ STRING_RESOURCE_DEBUG_OUTPUT, UIDebugSwitchSet, timeout},
        {/*MENU_USB_MODE*/ STRING_RESOURCE_USB_MODE, UIEnterUsbMode, timeout},
        {STRING_RESOURCE_NET_SETTING /*MENU_NET_SETTING*/, UINetSet, timeout},
        {STRING_RESOURCE_BRIGHTNESS /*MENU_BRIGHTNESS*/, UIBrightSet, timeout},
        {STRING_RESOURCE_SYSTEM_TIME /*MENU_SYSTIME_SETTING*/, UISysTimeSet, timeout},
        {STRING_RESOURCE_BEEP /*MENU_BEEP*/, UIBeepSet, timeout},
        {STRING_RESOURCE_THEME_COLOR /*MENU_THEME_COLOR*/, UIColorSet, timeout},
#if (MULTI_LANGUAGE_EN == 1)
        {STRING_RESOURCE_LANGUAGE /*MENU_LANGUAGE_SETTING*/, LanguageMenuSet, timeout},
#endif
        {STRING_RESOURCE_LAYER_DEMO /*MENU_LAYER_DEMO*/, UILayerDemo, timeout}};
    return UICreatSubMenu(timeout, /*MENU_MORE*/ STRING_RESOURCE_MORE, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}
//-----------------------------------------------------------------------------
// 名称：UIDeviceSetMenu
// 功能：一般管理员可配置设备菜单项
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static int16_t UIDeviceSetMenu(int32_t timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {
        {STRING_RESOURCE_NET_SETTING /*MENU_NET_SETTING*/, UINetSet, timeout},
        {STRING_RESOURCE_BRIGHTNESS /*MENU_BRIGHTNESS*/, UIBrightSet, timeout},
        {STRING_RESOURCE_SYSTEM_TIME /*MENU_SYSTIME_SETTING*/, UISysTimeSet, timeout},
        {STRING_RESOURCE_BEEP /*MENU_BEEP*/, UIBeepSet, timeout},
        {STRING_RESOURCE_THEME_COLOR /*MENU_THEME_COLOR*/, UIColorSet, timeout},
#if (MULTI_LANGUAGE_EN == 1)
        {STRING_RESOURCE_LANGUAGE /*MENU_LANGUAGE_SETTING*/, LanguageMenuSet, timeout},
#endif
        {STRING_RESOURCE_LAYER_DEMO /*MENU_LAYER_DEMO*/, UILayerDemo, timeout}};
    return UICreatSubMenu(timeout, STRING_RESOURCE_SETTING /*MENU_SET_TITLE*/, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}

static int16_t menu_normalCharge(int32_t timeout) {
    OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, 60 TIMER_SECONDS, timeout);
    STMenu menuList[] = {

        {STRING_RESOURCE_NET_SETTING /*MENU_NET_SETTING*/, UINetSet, timeout},
        {STRING_RESOURCE_BRIGHTNESS /*MENU_BRIGHTNESS*/, UIBrightSet, timeout},
        {STRING_RESOURCE_SYSTEM_TIME /*MENU_SYSTIME_SETTING*/, UISysTimeSet, timeout},
        {STRING_RESOURCE_BEEP /*MENU_BEEP*/, UIBeepSet, timeout},
        {STRING_RESOURCE_THEME_COLOR /*MENU_THEME_COLOR*/, UIColorSet, timeout},
#if (MULTI_LANGUAGE_EN == 1)
        {STRING_RESOURCE_LANGUAGE /*MENU_LANGUAGE_SETTING*/, LanguageMenuSet, timeout},
#endif
        {STRING_RESOURCE_LAYER_DEMO /*MENU_LAYER_DEMO*/, UILayerDemo, timeout}};
    return UICreatSubMenu(timeout, STRING_RESOURCE_SETTING /*MENU_SET_TITLE*/, (STMenu *)&menuList, ARRAY_LENGTH(menuList));
}

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// 名称：UIPrintTest
// 功能：打印签购单
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIPrintTest(int timeout) {
    static unsigned char printGrade = 0;
    printGrade++;
    Lib_PrnSetGrade(printGrade);
    PrintReceipt();

    return TY_OK;
}

//-----------------------------------------------------------------------------
// 名称：UIFunTestMenu
// 功能：功能测试菜单
// 参数：iTimeout:超时时间
// 返回：
// 说明：
//-----------------------------------------------------------------------------
static short UIFunTestMenu(int timeout) {
    timeout = 60000;

    STMenu menuList[] =
        {
            {MENU_PRINT_RECEIPT, UIPrintTest, timeout},
            {MENU_CALIB_SCREEN, UICalibScreen, timeout},
            {MENU_PRINT_ESIG, UIPrintEsig, timeout},
        };

    return UICreatSubMenu(timeout, MENU_PRINT_TITILE, (STMenu *)&menuList, sizeof(menuList) / sizeof(STMenu));
}

//-----------------------------------------------------------------------------
// 名称：UIICCardPayMenu
// 功能：主菜单
// 参数：
// 返回：
// 说明：
//-----------------------------------------------------------------------------
// main
short UIICCardPayMenu_1(int iTimeout) {
    short sRC;
    short sSelect;
    unsigned char ucTotalLines;
    int iMenuTimeout = 60000;
    const char *apcMenu[] =
        {
            MENU_PAY,      // 1. 消费
            MENU_REFUND,   // 2. 退款
            MENU_SCAN,     // 3. 扫码
            MENU_TEST,     // 4. 测试
            MENU_MANAGE,   // 5. 管理
            MENU_PRINT,    // 6. 打印
            MENU_SETTING,  // 7. 设置
            MENU_MORE,     // 8. 其他
        };

    // FUN_IN;

    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);

    while (true) {
        // 操作员处理界面
        ucTotalLines = sizeof(apcMenu) / sizeof(char *);
        // debug_sendToPort(DEBUG_LEVEL_ON_CARD_TRADE_VALUE, __FILE__, __FUNCTION__, __LINE__, "for sample, ", "ucTotalLines: %hhu", ucTotalLines);
        // FUN_IN;
        while (true) {
            ShowUiMenuDefault(MENU_MAIN, apcMenu, ucTotalLines);
            sSelect = UIMenuSelect(iMenuTimeout);
            if ((UI_INPUT_TIMEOUT == sSelect) || (UI_INPUT_CANCEL == sSelect)) {
                return sSelect;
            }

            sRC = TY_OK;
            switch (sSelect) {
                case 0x01:  // 消费
                    sRC = UIConsume(iTimeout);
                    DisplayDisEnbleIC();
                    break;
                case 0x02:  // 撤销
                    UIUnsupport(iTimeout);
                    // sRC = UIRepeal(iTimeout);
                    // DisplayDisEnbleIC();
                    break;
                case 0x03:  // 二维码
                    UIQRCodePayMenu(iTimeout);
                    break;
                case 0x04:  // 测试
                    UIOnlineMenu(iTimeout);
                    // sRC = UIHandBack(iTimeout);
                    break;
                case 0x05:  // 管理
                    sRC = UIManageMenu(iTimeout);
                    break;
                case 0x06:  // 打印
                    // sRC = UITphManage(iTimeout);
                    sRC = UIFunTestMenu(iTimeout);
                    break;
                case 0x07:  // 设置
                    UIDeviceSetMenu(iTimeout);
                    // sRC = UIWifiNetList(iTimeout);
                    // Lib_LcdClrScreen();
                    break;
                case 0x08:  // 其他
                    UIMoreMenu(iTimeout);
                    // Lib_MaintenanceMode();
                    // SetSysWorkMode(SUBAPP_WORK_MODE);
                    // sRC = UIPlusManage(iTimeout);
                    break;
                default:
                    break;
            }

            if (/*OPERATOR_UI_LOGOFF*/ -2009 == sRC) {
                return sRC;
            } else if (UI_INPUT_TIMEOUT == sRC) {
                // 返回待机界面
                break;
            }
        }
    }
}
// main function
short UIICCardPayMenu_2(int iTimeout) {
    short sRC;
    short sSelect;
    unsigned char ucTotalLines;
    int iMenuTimeout = 60000;
    const char *apcMenu[] = {
        MENU_PAY,      // 1. 消费
        MENU_REFUND,   // 2. 退款
        MENU_SCAN,     // 3. 扫码
        MENU_TEST,     // 4. 测试
        MENU_MANAGE,   // 5. 管理
        MENU_PRINT,    // 6. 打印
        MENU_SETTING,  // 7. 设置
        MENU_MORE,     // 8. 其他
    };

    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);

    while (true) {
        // 操作员处理界面
        ucTotalLines = (uint8_t)ARRAY_LENGTH(apcMenu);  // sizeof(apcMenu) / sizeof(char *);
        while (true) {
            ShowUiMenuDefault(MENU_MAIN, apcMenu, ucTotalLines);
            sSelect = UIMenuSelect(iMenuTimeout);
            if ((UI_INPUT_TIMEOUT == sSelect) || (UI_INPUT_CANCEL == sSelect)) {
                return sSelect;
            }

            sRC = TY_OK;
            switch (sSelect) {
                case 0x01:
                    sRC = UIConsume(iTimeout);
                    DisplayDisEnbleIC();
                    break;
                case 0x02:  // 撤销
                    UIUnsupport(iTimeout);
                    // sRC = UIRepeal(iTimeout);
                    // DisplayDisEnbleIC();
                    break;
                case 0x03:  // 二维码
                    UIQRCodePayMenu(iTimeout);
                    break;
                case 0x04:  // 测试
                    UIOnlineMenu(iTimeout);
                    // sRC = UIHandBack(iTimeout);
                    break;
                case 0x05:  // 管理
                    sRC = UIManageMenu(iTimeout);
                    break;
                case 0x06:  // 打印
                    // sRC = UITphManage(iTimeout);
                    sRC = UIFunTestMenu(iTimeout);
                    break;
                case 0x07:  // 设置
                    UIDeviceSetMenu(iTimeout);
                    // sRC = UIWifiNetList(iTimeout);
                    // Lib_LcdClrScreen();
                    break;
                case 0x08:  // 其他
                    UIMoreMenu(iTimeout);
                    // Lib_MaintenanceMode();
                    // SetSysWorkMode(SUBAPP_WORK_MODE);
                    // sRC = UIPlusManage(iTimeout);
                    break;
                case 9:
                    break;
                case 0: {
                    {
                        userInterface_magneticCard_demo();
                    }
                    {
                        //========================================================================================================================
                        ////UIOnlineLogon(60000);
                        //========================================================================================================================
                        // int8_t domainName[256] = {0};
                        // uint16_t port = 0;
                        // strcpy(domainName, "151.240.168.19");
                        // port = 60333;
                        // int16_t ret = userInterface_network_tcpLink(domainName, ARRAY_LENGTH(domainName), port, 2, NET_MAX_INIT_TIME);
                        // if (ret == TY_OK) {
                        //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "connection is established");
                        // } else {
                        //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "connection is not established, ret: %hd", ret);
                        // }
                    }
                } break;

                default:
                    break;
            }

            if (/*OPERATOR_UI_LOGOFF*/ -2009 == sRC) {
                return sRC;
            } else if (UI_INPUT_TIMEOUT == sRC) {
                // 返回待机界面
                break;
            }
        }
    }
}

int16_t menu_selectItem(int iTimeout) {
    uint8_t currentPage = 0;
    int16_t selected;
    int16_t result;

    while (true) {
        result = keyboard_waitForPressingKey(iTimeout);
        if (UI_INPUT_TIMEOUT == result) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd", result);
            return UI_INPUT_TIMEOUT;
        }
        if (KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE == result) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd", result);
            return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
        }

        switch (result) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                selected = ((currentPage << 4) | (result & 0x0F));
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd, selected: %hd", result, selected);
                return selected;
            case UI_INPUT_UP:
            case UI_INPUT_DOWN:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd", result);
                return result;
            case UI_INPUT_CANCEL:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd", result);
                return UI_INPUT_CANCEL;
            default:
                break;
        }
    }

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "result: %hd", result);
    return result;
}
void userInterface_string_demo() {
    uint8_t valueHexString[50 + 1] = {0};
    // strcpy(valueHexString, terminalConfig_getMainMerchantName());
    strcpy(valueHexString, "ff90f3ee97a4f8f7feedffee91a496ff");
    // strncpy(valueHexString, "\xff\x90\xf3\xee\x97\xa4\xf8\xf7\xfe\xed\xff\xee\x91\xa4\x96\xff", strlen("\xff\x90\xf3\xee\x97\xa4\xf8\xf7\xfe\xed\xff\xee\x91\xa4\x96\xff"));
    //  memmove(valueHexString, "\xff\x90\xf3\xee\x97\xa4\xf8\xf7\xfe\xed\xff\xee\x91\xa4\x96\xff",strlen("\xff\x90\xf3\xee\x97\xa4\xf8\xf7\xfe\xed\xff\xee\x91\xa4\x96\xff"));
    MessageBox(valueHexString, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    {
        uint8_t temporary[50 + 1] = {0};
        string_convertHexStringToUint8Array(temporary, ARRAY_LENGTH(temporary), valueHexString);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        _ConvertUTF8_2_IranSystem(valueHexString, temporary);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
        uint8_t outputString[50 + 1] = {0};
        _ConvertUTF8_2_IranSystem(temporary, outputString);
        MessageBox(outputString, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
        cnv_Convert2AsciiS(temporary, -1, true);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
        cnv_Convert2PAXCPS(temporary, -1, true);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        strcpy(temporary, valueHexString);
        cnv_Convert2AsciiS(temporary, -1, true);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }
    {
        uint8_t temporary[50 + 1] = {0};
        strcpy(temporary, valueHexString);
        cnv_Convert2PAXCPS(temporary, -1, true);
        MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    }

    // uint8_t value[32 + 1] = {0};
    // _ConvertUTF8_2_IranSystem(temporary, value);
    // MessageBox(value, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    // if (string_hasContent(value)) {
    //     Lib_PrnStrEx(0, value, string_length(value));
    // }
}

bool userinterface_transaction_addSample() {
    Transaction transaction;
    DateTime dateTime;
    transaction_getSampleTransaction(&transaction, isoPurchaseFinancial, dateTime_dateTime(&dateTime, 2024, 5, 9, 13, 24, 34), "11111111", "123456789123456", "2150", "5859831180581323=04125010000073210", 11, "999999999999");
    if (terminalConfig_saveAtAllTransactions(&transaction)) {
        transaction_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "transaction:", &transaction);
    }
    transaction_reset(&transaction);
    transaction_getSampleTransaction(&transaction, isoPurchaseFinancial, dateTime_dateTime(&dateTime, 2024, 5, 9, 13, 24, 34), "22222222", "987654321098765", "15980", "6063731101988849=26031006220234908298", 13, "555555555555");
    if (terminalConfig_saveAtAllTransactions(&transaction)) {
        transaction_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "transaction:", &transaction);
    }
    return true;
}

bool userInterface_transaction_demo(int32_t timeout) {
    Transaction transaction;
    DateTime dateTime;
    transaction_getSampleTransaction(&transaction, isoPurchaseFinancial, dateTime_dateTime(&dateTime, 2024, 5, 8, 13, 24, 34), "11111111", "123456789123456", "2150", "5859831180581323=04125010000073210", 11, "999999999999");
    //return reciept_demo(&transaction, timeout);
    int32_t result = TY_ERR;
    if (reciept_demo(&transaction, timeout)) {
        result =reciept_print(&transaction, RECIEPT_OWNER_CUSTOMER);
    }
    return (result == TY_OK);
}
short UIICCardPayMenu(int timeout) {
    //===========================================================================================================================
    const uint8_t *menuTitles[] = {
        STRING_RESOURCE_PURCHASE,
        STRING_RESOURCE_BALANCE,
        STRING_RESOURCE_BILL_PAYMENT,
        STRING_RESOURCE_NORMAL_CHARGE,
        STRING_RESOURCE_DIRECT_CHARGE,
        STRING_RESOURCE_THE_LAST_TEN_TRANSACTIONS,
        // STRING_RESOURCE_PURCHASE_WITH_ID,
        STRING_RESOURCE_PIN_CONFIRMATION,
        STRING_RESOURCE_MORE,
    };
    uint8_t totalLines = (uint8_t)ARRAY_LENGTH(menuTitles);
    //===========================================================================================================================
    int16_t sRC;
    //===========================================================================================================================
    // dateTime_demo();
    // DateTime dateTime;
    // dateTime_getCurrentDateTime(&dateTime);
    // dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(DEBUG_LEVEL_ON_MENU_VALUE, __FILE__, __func__, __LINE__, "currentDateTime: ", &dateTime);
    // dateTime_setCurrentDateTime(&dateTime);
    //===========================================================================================================================
    // dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(DEBUG_LEVEL_ON_MENU_VALUE, __FILE__, __func__, __LINE__, "CurrentDateTime: ", NULL);
    // debug_sendToCoolWatcher(true, "%s", "TODOVAR(123, 456, 789)");
    //===========================================================================================================================
    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES - 2);
    //===========================================================================================================================
    int16_t selectedMenu;
    //===========================================================================================================================
    while (true) {      // start of first while
        while (true) {  // start of second while
            //================================================================================================================================================================
            ShowUiMenuDefault(MENU_MAIN, menuTitles, totalLines);
            // selectedMenu = UIMenuSelect(timeout);
            selectedMenu = menu_selectItem(timeout);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "selectedMenu: %hd", selectedMenu);
            //================================================================================================================================================================
            if ((UI_INPUT_TIMEOUT == selectedMenu) || (UI_INPUT_CANCEL == selectedMenu)) {
                return selectedMenu;
            }
            //================================================================================================================================================================
            sRC = TY_OK;
            //================================================================================================================================================================
            switch (selectedMenu) {  // start of switch case
                case KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE:
                case 0x01:
                    // sRC = UIConsume(timeout);
                    // DisplayDisEnbleIC();

                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoPurchaseFinancial, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
                    DisplayDisEnbleIC();
                    break;
                case 0x02: {
                    // sRC = userInterface_transaction_do(TRANSACTION_TYPE_INQUIERY_BALANCE, timeout, TT_CONSUMPTION);
                    //// =======================================================================================================
                    //// {
                    ////     crypto_doDes_test1();
                    //// }
                    //// =======================================================================================================
                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoBalanceInquiry, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    // sRC = userInterface_transaction_do(isoBalanceInquiry, timeout, TT_CONSUMPTION);
                    // {
                    //     // cryptoTest_ped_masterKey_inject();
                    //     //  =======================================================================================================
                    //     userinterface_ped_injectKey_testInjectingMasterKey();
                    //     //  =======================================================================================================
                    //     userinterface_ped_injectKey_testInjectingMacKey(PED_INDEX_OF_TMK_TERMINAL_MAC_KEY, "26DAE53A0ACC025444E1A40884433AAF", false, NULL /*"0C8773"*/ /*"0C8773D7FDCB74F4BDFB302BBFCA499E"*/);
                    //     ////=======================================================================================================
                    //     cryptoTest_calculateMacWithoutApi("01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636", "609B8557B7980239");
                    //     // // MacTest(iMenuTimeout);
                    //     // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "===================================");
                    //     // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "===================================");
                    //     cryptoTest_calculateMackWithApi("01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636", "609B8557B7980239");
                    // }
                    // // =======================================================================================================
                    DisplayDisEnbleIC();
                } break;
                case 0x03: {
                    // // sRC = userInterface_transaction_do(TRANSACTION_TYPE_INQUIERY_BILL, timeout, TT_CONSUMPTION);
                    // // sRC = userInterface_transaction_do(TRANSACTION_TYPE_FINANCIAL_BILL, timeout, TT_CONSUMPTION);
                    // // sRC = WKTest(timeout);
                    // MacTest(iMenuTimeout);
                    // // userinterface_ped_injectKey_testInjectingPinKey();
                    // // userinterface_ped_injectKey_testInjectingDataKey();

                    // cryptoTest_calculatePinBlockWithoutApi();

                    // UIOnlineCombinationTest(timeout);

                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoBillFinancial, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    // sRC = userInterface_transaction_do(isoBillFinancial, timeout, TT_CONSUMPTION);
                    DisplayDisEnbleIC();
                } break;
                case 0x04: {
                    // sRC = userInterface_transaction_do(TRANSACTION_TYPE_FINANCIAL_CHARGE_PIN, timeout, TT_CONSUMPTION);
                    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");

                    // Transaction transaction;
                    // transaction_init(&transaction, isoPurchase);
                    // transaction_setAmountTransaction(&transaction, "123456789");
                    // strcpy(transaction.track2, "5859831180581323=04125010000073210");
                    // transaction.traceNumber = 987987;
                    // strcpy(transaction.referenceNumber, "987654329876");
                    // for (size_t i = 0; i < 5; i++) {
                    //     reciept_print(&transaction, /*RECIEPT_OWNER_MERCHANT*/ RECIEPT_OWNER_CUSTOMER);
                    // }
                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoVoucherFinancial, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());

                    DisplayDisEnbleIC();
                } break;
                case 0x05:
                    // sRC = UIFunTestMenu(timeout);
                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoTopupFinancial, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    DisplayDisEnbleIC();
                    break;
                case 0x06:
                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoThe10LastTransactions, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    // sRC = UIManageMenu(timeout);
                    break;
                case 0x07:
                    sRC = userInterface_transaction_doWithAmountAndTrack2(isoPinConfirmation, timeout, TT_CONSUMPTION, NULL, eventManagement_magneticCard_getTrack2());
                    // UIDeviceSetMenu(timeout);
                    break;
                case 0x08:
                    UIMoreMenu(timeout);
                    break;
                case 0x09:
                    // userinterface_transaction_addSample();

                    // bool userInterface_validator_enterPassword(uint8_t* validatePassword, timeout);
                    userInterface_transaction_getTerminalConfig(timeout);
                    break;
                case 0x00: {
                    // userInterface_string_demo();
                    userInterface_transaction_demo(timeout);

                    // {
                    //     // sRC = userInterface_magneticCard_demo();
                    //     //  switch (sRC) {
                    //     //      case MSC_DETECETED:
                    //     //      case NFC_DETECETED:
                    //     //      case SCI_DETECETED:
                    //     //          debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit success, sRC: %hd", sRC);
                    //     //          break;
                    //     //      default:
                    //     //          debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit Failed, sRC: %hd", sRC);
                    //     //          break;
                    //     //  }
                    // }
                    // {
                    //     //     ResponseApdu responseApdu;
                    //     //     CommandApdu commandApdu;
                    //     //     MagneticCard magneticCard;
                    //     //     iso14443_createCommandApduCase3(&commandApdu, 0x00, 0xa4, 0x04, 0x00, 0x0e, (uint8_t[]){0x32, 0x50, 0x41, 0x59, 0x2e, 0x53, 0x59, 0x53, 0x2e, 0x44, 0x44, 0x46, 0x30, 0x31});
                    //     //     if (userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
                    //     //         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit success");
                    //     //     } else {
                    //     //         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit not success");
                    //     //     }
                    // }
                    // {
                    //     // current here developing ...
                    //     Transaction transaction;
                    //     transaction_reset(&transaction);
                    //     transaction_setTransactionType(&transaction, isoPurchase);
                    //     dateTime_getCurrentDateTime(&transaction.gregorianDateTime);
                    //     dateTime_convertDateFromGregorianToPersian(&transaction.solarDateTime, &transaction.gregorianDateTime);
                    //     transaction_setAmountTransaction(&transaction, "2000");
                    //     // ResponseApdu responseApdu;
                    //     // CommandApdu commandApdu;
                    //     // MagneticCard magneticCard;
                    //     // if (userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
                    //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit success");
                    //     // } else {
                    //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "transmit not success");
                    //     // }
                    //     kahroba_transmit(&transaction);
                    // }
                    // {
                    //     //========================================================================================================================
                    //     ////UIOnlineLogon(60000);
                    //     //========================================================================================================================
                    //     // int8_t domainName[256] = {0};
                    //     // uint16_t port = 0;
                    //     // strcpy(domainName, "151.240.168.19");
                    //     // port = 60333;
                    //     // int16_t ret = userInterface_network_tcpLink(domainName, ARRAY_LENGTH(domainName), port, 2, NET_MAX_INIT_TIME);
                    //     // if (ret == TY_OK) {
                    //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "connection is established");
                    //     // } else {
                    //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "connection is not established, ret: %hd", ret);
                    //     // }
                    // }

                    // {
                    //     uint8_t valueHexString1[50 + 1] = {0};
                    //     strcpy(valueHexString1, terminalConfig_getMainMerchantName());
                    //     MessageBox(valueHexString1, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     uint8_t valueHexString[50 + 1] = {0};
                    //     string_convertHexStringToUint8Array(valueHexString,ARRAY_LENGTH(valueHexString), valueHexString1);
                    //     MessageBox(valueHexString1, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         _ConvertUTF8_2_IranSystem(valueHexString, temporary);
                    //         MessageBox(valueHexString, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //         uint8_t outputString[50 + 1] = {0};
                    //         _ConvertUTF8_2_IranSystem(temporary, outputString);
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
                    //         cnv_Convert2AsciiS(temporary, -1, true);
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         common_HexStringToBinary(valueHexString, temporary, string_length(valueHexString));
                    //         cnv_Convert2PAXCPS(temporary, -1, true);
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         strcpy(temporary, valueHexString);
                    //         cnv_Convert2AsciiS(temporary, -1, true);
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //     {
                    //         uint8_t temporary[50 + 1] = {0};
                    //         strcpy(temporary, valueHexString);
                    //         cnv_Convert2PAXCPS(temporary, -1, true);
                    //         MessageBox(temporary, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     }
                    //
                    //     // uint8_t value[32 + 1] = {0};
                    //     // _ConvertUTF8_2_IranSystem(temporary, value);
                    //     // MessageBox(value, MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
                    //     // if (string_hasContent(value)) {
                    //     //     Lib_PrnStrEx(0, value, string_length(value));
                    //     // }
                    // }

                } break;

                default: {
                    {
                        // sRC = eventManagement_detectSwipingMagneticCard(NULL, 0, NULL, 0, 0) ;
                    }

                } break;
            }  // endof switch case
            //================================================================================================================================================================
            eventManagement_magneticCard_resetTrack2();
            //================================================================================================================================================================
            if (/*OPERATOR_UI_LOGOFF*/ -2009 == sRC) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "return, selectedMenu: %hd, sRC: %hd", selectedMenu, sRC);
                eventManagement_magneticCard_resetTrack2();
                return sRC;
            } else if (UI_INPUT_TIMEOUT == sRC) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "break, selectedMenu: %hd, sRC: %hd", selectedMenu, sRC);
                eventManagement_magneticCard_resetTrack2();
                break;
            }
            //================================================================================================================================================================
        }  // end of second while
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "out of first while");
    }  // end of first while
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "out of second while");
}
//=================================================================================================================================================================================================================
Menu *menu_reset(Menu *__this__) {
    if (__this__) {
        __this__->title = NULL;
        __this__->MenuCall = NULL;
        __this__->para = 0;
    }
    return __this__;
}

void menu_setTitle(Menu *__this__, uint8_t *title) {
    OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->title = title, NULL);
}
uint8_t *menu_getTitle(Menu *__this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->title, NULL);
}
void menu_setMenuFunction(Menu *__this__, MenuFunction menuFunction) {
    OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->MenuCall = menuFunction, NULL);
}
MenuFunction menu_getMenuFunction(Menu *__this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->MenuCall, NULL);
}
void menu_setMenuFunctionParameter(Menu *__this__, int32_t parameter) {
    OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->para = parameter, NULL);
}
int32_t menu_getMenuFunctionParameter(Menu *__this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->para, NULL);
}
Menu *menu_menu(Menu *__this__, uint8_t *title, MenuFunction menuFunction, int32_t parameter) {
    if (__this__) {
        menu_setTitle(__this__, title);
        menu_setMenuFunction(__this__, menuFunction);
        menu_setMenuFunctionParameter(__this__, parameter);
    }
    return __this__;
}
//=================================================================================================================================================================================================================
Menu *menuArray_reset(Menu __thisArray__[], size_t __thisArrayLength__) {
    if (!__thisArray__ || ((int64_t)__thisArrayLength__ <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(__thisArray__, __thisArray__, NULL);
    }
    for (size_t i = 0; i < __thisArrayLength__; i++) {
        menu_reset(&__thisArray__[i]);
    }
    return __thisArray__;
}

Menu *menuArray_menuArray(Menu __thisMenuArray__[], size_t __thisMenuArrayLength__, uint8_t *titleStringArray[], size_t titleStringArrayLength, MenuFunction menuFunctionArray[], size_t menuFunctionArrayLength, int32_t parameterArray[], size_t parameterArrayLength) {
    if ((!__thisMenuArray__ || ((int64_t)__thisMenuArrayLength__ <= 0)) || (!titleStringArray || ((int64_t)titleStringArrayLength <= 0)) || (!menuFunctionArray || ((int64_t)menuFunctionArrayLength <= 0)) || (!parameterArray || ((int64_t)parameterArrayLength <= 0)) || (!OPERATOR_EQUALITY_3_ARGUMENTS(titleStringArrayLength, menuFunctionArrayLength, parameterArrayLength)) || ((__thisMenuArrayLength__ < titleStringArrayLength)
                                                                                                                                                                                                                                                                                                                                                                                        // ||
                                                                                                                                                                                                                                                                                                                                                                                        // (__thisMenuArrayLength__  < menuFunctionArrayLength)
                                                                                                                                                                                                                                                                                                                                                                                        // ||
                                                                                                                                                                                                                                                                                                                                                                                        // (__thisMenuArrayLength__ < parameterArrayLength)
                                                                                                                                                                                                                                                                                                                                                                                        )) {
        return OPERATOR_TERNARY_CONDITIONAL(__thisMenuArray__, __thisMenuArray__, NULL);
    }
    for (size_t i = 0; i < __thisMenuArrayLength__; i++) {
        menu_menu(&__thisMenuArray__[i], titleStringArray[i], menuFunctionArray[i], parameterArray[i]);
    }
    return __thisMenuArray__;
}

//=================================================================================================================================================================================================================
