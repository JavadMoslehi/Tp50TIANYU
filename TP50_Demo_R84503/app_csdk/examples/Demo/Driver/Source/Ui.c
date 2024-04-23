//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Ui.c
// ����˵����ʵ�ֽ�����ʾ��ع���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Ui.h"

#include "Battery.h"
#include "Common.h"
#include "Communication.h"
#include "Drv.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "LanguageProcess.h"
#include "LanguageResource.h"
#include "M_NetInterface.h"
#include "MessageBox.h"
#include "ParamManage.h"

#define RGB24toRGB16(r, g, b) (((uint32_t)r >> 3) << 11) | (((uint32_t)g >> 2) << 5) | (b >> 3)

#define PAGE_MAX_SHOW_MENU_COUNT (4)

const uint16_t MenuXY[][2] = {
    {20, 79},
    {166, 79},
    {20, 117},
    {166, 117},
    {20, 155},
    {166, 155},
    {20, 193},
    {166, 193},
};

const uint16_t MenuPTXY[][2] = {
    {166, 79},
    {20, 79},
    {166, 117},
    {20, 117},
    {166, 155},
    {20, 155},
    {166, 193},
    {20, 193},
};

const uint16_t SubMenuXY[][2] = {
    {20, 79},
    {20, 117},
    {20, 155},
    {20, 193},
};

static unsigned char s_barRefreshFlag = 1;  // Ĭ�Ͽ���

void UISetBarRefreshFlag(unsigned char flag) {
    s_barRefreshFlag = flag;
    Lib_LcdClrScreen();
    if (s_barRefreshFlag != 0) {
        UiRefreshNow();
    }
}

void UIText(unsigned short usX, unsigned short usY, unsigned char ucMode, const char *pcFmt, ...) {
    char str[110];
    unsigned char language = 0;

    memset(str, 0, sizeof(str));

    //	if (!s_ucUpdataLcdEnable)
    //	{
    //		//lcd��ʾˢ�¿��عر�
    //		return;
    //	}

    if ((usX > LCD_MAX_SEG - 1) || (usY > MAX_COM_LINES - 1)) {
        return;
    }

    if (!pcFmt) {
        return;
    }

    if (strlen(pcFmt) > sizeof(str)) {
        // FUN_IN;
        return;
    }

#if 1
    {
        va_list aptr;
        va_start(aptr, pcFmt);
        vsprintf(str, pcFmt, aptr);
        va_end(aptr);
    }
#endif

    if (usY > MAX_COM_LINES - 1) {
        return;
    }

    GetLanguageParam(&language, sizeof(language));
    if (language != FARSI_ID) {
        UITextAlign(ALIGN_L, usY, ucMode, str);
    } else {
        UITextAlign(ALIGN_R, usY, ucMode, str);
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�WifiIconRefresh
// ���ܣ�wifiͼ����ʾ
// ������ucX��X����ֵ����Χ��0~127
//       ucY��Y����ֵ����Χ��0~3
// ���أ�
// ˵����0    С�ڵ���-113 dB
//		 1    -111 dBm
//		 2...30    -109... -53 dBm
//		 31    ���ڵ���-51 dBm
//		 99    δ֪�򲻿ɲ�
//-----------------------------------------------------------------------------
void WifiIconRefresh(unsigned char ucX, unsigned char ucY, unsigned char ucMode) {
    //    static int simtimeout = 0, flag = 0;
    int sCsqD;
    int simret;
    int iRssiVal;
    unsigned short usIconIndex = 0;
    unsigned short usColour = 0xFFFF;
    unsigned char ucNetMode;
    GPRS_NET_SYS_TYPE ucNetAct = NET_SYS_NA;

    ucNetMode = GetNetWorkMode();
    if ((NET_MODE_WIFI == ucNetMode) || (NET_MODE_WIFI_PRIOR == ucNetMode)) {
        // wifiģʽ

        // Ҫ���ж�AP�Ƿ����ϣ�ֻ��AP���ϲ�����ʾWIFI�ź�ǿ��
        short status = Lib_WifiGetApStatus();
        // TRACE("WifiIconRefresh status:%d", status);
        if ((status == STA_AP_CONNECTED) || (status == WifiLinkTcpSta)) {
            Lib_WifiCheckSignal(&iRssiVal);
            // TRACE("Lib_WifiCheckSignal UI iRssiVal = %d", iRssiVal);

            if (iRssiVal == WIFI_RSSI_MIN_VAL) {
                // ���ź�
                usIconIndex = E_ID_WIFI_01;
            } else {
                if (iRssiVal < -100) {
                    // �źŲ�����
                    usIconIndex = E_ID_WIFI_01;
                } else if (iRssiVal < -85) {
                    usIconIndex = E_ID_WIFI_11;
                } else if (iRssiVal < -70) {
                    usIconIndex = E_ID_WIFI_12;
                } else if (iRssiVal < 0) {
                    usIconIndex = E_ID_WIFI_13;
                } else {
                    usIconIndex = E_ID_WIFI_13;
                }
                if (E_ID_WIFI_01 == usIconIndex) {
                    usColour = 0x8410;  // ���ɫ
                } else {
                    usColour = 0xFFFF;
                }
            }
        } else {
            usIconIndex = E_ID_WIFI_14;
        }

    } else {
        // gprsģʽ
        simret = 0;
        simret = Lib_WlsCheckSim();
        // TRACE("Lib_WlsCheckSim sim = %d", simret);
        if (WLS_NOSIM == simret) {
            // Icon_No_Sim
            usIconIndex = E_ID_GPRS_NOSIM;  // ��SIM��״̬
        } else if (Lib_WlsGetInitStatus() < 0) {
            usIconIndex = E_ID_GPRS_FAIL;  // δ��ʼ�����
        } else {
            // ��ȡ�ź�ǿ��
            Lib_WlsCheckSignal(&sCsqD);
            if ((sCsqD > 31) || (sCsqD <= 0)) {
                // �ź�δ֪
                return;
            }
            sCsqD = -113 + 2 * sCsqD;
            // TRACE("Lib_WlsCheckSignal UI sCsqD = %d dB", sCsqD);

            if (sCsqD < -113) {
                // �źŲ�����
                usIconIndex = E_ID_GPRS_FAIL;
            } else if (sCsqD < -97) {
                usIconIndex = E_ID_GPRS_CSQ_1;
            } else if (sCsqD < -81) {
                usIconIndex = E_ID_GPRS_CSQ_2;
            } else if (sCsqD < -65) {
                usIconIndex = E_ID_GPRS_CSQ_3;
            } else {
                usIconIndex = E_ID_GPRS_CSQ_4;
            }
            if (E_ID_GPRS_NOSIM == usIconIndex) {
                usColour = 0xFFFF;
            } else if (E_ID_GPRS_FAIL == usIconIndex) {
                usColour = 0x8410;  // ���ɫ
            } else {
                usColour = 0xFFFF;
            }
        }
    }

    Lib_LcdDispIcon(usIconIndex, ucX, ucY, usColour, DEFAULT_FORG_COLOR);

    if ((E_ID_GPRS_CSQ_1 <= usIconIndex) && (E_ID_GPRS_CSQ_4 >= usIconIndex)) {
        // ����4Gͼ����ʾ
        Lib_LcdDispIcon(E_ID_GPRS_TYPE, ucX + 32, ucY, usColour, DEFAULT_FORG_COLOR);
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�MainUiRefresh
// ���ܣ�����������״̬��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
unsigned char UiRefreshNow(void) {
    uint16_t inx = E_ID_EMPTY;
    uint16_t ucOffset;
    uint16_t ucIconW;
    uint16_t uY = 4;
    ST_TOPBAR_TIME_PARAM st_TopBar_Time = {0};
    unsigned long ucTimeSize = sizeof(ST_TOPBAR_TIME_PARAM);
    uint8_t beep_flag;
    uint8_t beep_len = 1;
    ucIconW = 32;

    if (!s_barRefreshFlag) {
        return 0;
    }

    ucOffset = LCD_MAX_SEG - ucIconW - 5;
    // TRACE("ucOffset:%d", ucOffset);
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 0, 320, 30);
    // if (IS_TIME_OUT(BattIconRefStartTim, 4000))
    {
        BattIconRefresh(ucOffset, uY, DISP_MODE_NORMAL);
    }

    // TRACE("ucOffset:%d", ucOffset);
    ucIconW = 20;

    // gprsͼ��
    // ����ͼ��ǰ�� ����ͼ��λ�ò���
    WifiIconRefresh(10, uY, DISP_MODE_NORMAL);
    ucOffset -= ucIconW;

    // Determine if the buzzer is in a switch state
    TerminalParamGet(BEEP_BIT, &beep_flag, &beep_len);
    if (beep_flag == 1) {
        Lib_LcdDispIcon(E_ID_BEEP_ON, 250, uY > 1 ? uY - 1 : uY, 0xFFFF, DEFAULT_FORG_COLOR);
    } else {
        Lib_LcdDispIcon(E_ID_BEEP_OFF, 250, uY > 1 ? uY - 1 : uY, 0xFFFF, DEFAULT_FORG_COLOR);
    }

    Lib_GetInfo(E_TIME_DISPLAY, &st_TopBar_Time, &ucTimeSize);
    if (st_TopBar_Time.uc_Switch == TOPBAR_DISP_TIME_ENABLE) {
        Lib_LcdDispIcon(E_ID_TIME, (LCD_MAX_SEG) / 2, 0, 0xFFFF, DEFAULT_FORG_COLOR);
        Lib_LcdRefresh();
        return 0;
    }
    if (!Lib_GetDevState(ID_DEV_IS_SE_PROTECT)) {
        inx = E_ID_DEBUG;
    }
    Lib_LcdDispIcon(inx, (LCD_MAX_SEG - ucIconW) / 2, uY, 0xf800, DEFAULT_FORG_COLOR);
    Lib_LcdRefresh();
    return 0;
}

/**
 * @brief UI����ȴ�������
 *
 * @param[in]  iTimeout����ʱʱ�䣬��λ�����롣ȡֵ��Χ��-1 ~ 655350
 *                       >0���ȴ���������ʱ�󷵻أ�
 *                      ==0���������أ�
 *                       <0����Զ�ȴ�������ֱ����ü�ֵ��
 * @param[in]  ucBeepFlag������ʱ 0-���������죻
 *                               1-�������졣
 * @return ���ذ���UI�¼���
 *         UI_INPUT_TIMEOUT
 *         UI_INPUT_CANCEL
 *         UI_INPUT_UP
 *         UI_INPUT_DOWN
 *         UI_INPUT_ENTER
 */
short UIWaitKey(int iTimeout, unsigned char ucBeepFlag) {
    uint8_t ucKey;
    int16_t sRC = KbWaitingKey(&ucKey, iTimeout);

    if (KB_RETURN_TIMEOUT == sRC) {
        return UI_INPUT_TIMEOUT;
    } else {
        switch (ucKey) {
            case KB_CANCEL:
                return UI_INPUT_CANCEL;
            case KB_UP:
                return UI_INPUT_UP;
            case KB_DOWN:
                return UI_INPUT_DOWN;
            case KB_ENTER:
                return UI_INPUT_ENTER;
            case KB_CLEAR:
                return UI_INPUT_CLEAR;
            case KB_POWER_OFF:
                return UI_POWER_OFF;
            case KB_ZM:
                return UI_INPUT_ZM;
            case KB_FUN:
                return UI_INPUT_FUN;
            case KB_MENU:
                return UI_INPUT_MENU;
            default:
                return (short)ucKey;
        }
    }
    //	return TY_ERR;
}

//-----------------------------------------------------------------------------
// ���ƣ�Str2Ip
// ���ܣ��������ip�ַ�����ת����4���ַ������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
static short Str2Ip(char *pcIp, char *pcOut1, char *pcOut2, char *pcOut3, char *pcOut4) {
    unsigned char i;
    char acIp[24] = {0};
    char *pcTemp = 0;
    char *pcStart = 0;

    if (strlen(pcIp) > sizeof(acIp) - 1) {
        return TY_ERR;
    }

    memcpy(acIp, pcIp, strlen(pcIp));
    pcStart = acIp;

    for (i = 0; i < 3; i++) {
        pcTemp = strchr(pcStart, '.');
        if (NULL == pcTemp) {
            return TY_ERR;
        }
        pcTemp[0] = 0;

        if (strlen(pcStart) > 3) {
            return TY_ERR;
        }

        if (0 == i) {
            memcpy(pcOut1, pcStart, strlen(pcStart));
        } else if (1 == i) {
            memcpy(pcOut2, pcStart, strlen(pcStart));
        } else if (2 == i) {
            memcpy(pcOut3, pcStart, strlen(pcStart));
        }

        pcStart = pcTemp + 1;
    }

    memcpy(pcOut4, pcStart, strlen(pcStart));
    return TY_OK;
}

/**
 * @brief �������ѽ����档
 *
 * @param[out] puiSum����������Ľ����Ϣ��
 * @param[in]  iTimeout����ʱʱ�䣬��λ�����롣ȡֵ��Χ��-1 ~ 655350
 *                       >0���ȴ���������ʱ�󷵻أ�
 *                      ==0���������أ�
 *                       <0����Զ�ȴ�������ֱ����ü�ֵ��
 * @return ������������
 *         UI_INPUT_ENTER
 *         UI_INPUT_TIMEOUT
 *         UI_INPUT_CANCEL
 */
// main
short UIInputSum(unsigned char ucOutXmode, unsigned char *outputString, unsigned char *outputStringLength, int iTimeout) {
    // unsigned char  ucKey;

    int8_t displayString[64] = {0};
    uint8_t displayStringLength;
    //============================================================================================================
    int16_t sRC;
    //============================================================================================================
    uint8_t userInputMaximumLength = 12;
    uint8_t userInputcount = 0;
    //============================================================================================================
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 140);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 170, 320, 70);
    //============================================================================================================
    outputString[0] = 0;
    //============================================================================================================

    while (true) {
        DRAW_TITLE(TIP_ENTER_AMOUNT);
        UILabelShopName(TIP_SHOP_NAME);
        memset(displayString, 0, sizeof(displayString));
        displayStringLength = (unsigned char)strlen((char *)outputString);

        if (displayStringLength < 3) {
            memcpy(displayString, "0.00", strlen("0.00"));
            memcpy(displayString + 4 - displayStringLength, outputString, displayStringLength);
            displayStringLength = 4;
        } else {
            memcpy(displayString, outputString, displayStringLength - 2);
            displayString[displayStringLength - 2] = '.';
            memcpy(displayString + displayStringLength - 1, outputString + displayStringLength - 2, 2);
            displayStringLength = displayStringLength + 1;
        }
        ShowAmount(displayString, 90, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);
        //============================================================================================================
        sRC = UIWaitKey(iTimeout, 1);
        //============================================================================================================
        if (UI_INPUT_TIMEOUT == sRC) {
            return UI_INPUT_TIMEOUT;
        }
        if ((sRC >= '0') && (sRC <= '9')) {
            if ((userInputcount == 0) && ('0' == sRC)) {
                continue;
            }
            if (userInputcount < userInputMaximumLength) {
                outputString[userInputcount++] = sRC;
                outputString[userInputcount] = 0;
            }
        } else if (UI_INPUT_CLEAR == sRC) {
            if (userInputcount > 0) {
                outputString[--userInputcount] = 0;
                // UIClearRect(0, 3, LCD_MAX_SEG, 1);
            }
        } else if (UI_INPUT_ENTER == sRC) {
            outputString[userInputcount] = 0; /* �ַ��������� */
            *outputStringLength = userInputcount;
            // TRACE("userInputcount==%d \r\n", userInputcount);
            // TRACEBUF(outputString, userInputcount);
            return UI_INPUT_ENTER;
        } else if (UI_INPUT_CANCEL == sRC) {
            memset(outputString, 0, userInputcount);
            *outputStringLength = 0;
            userInputcount = 0;
            return UI_INPUT_CANCEL;
        } else if (UI_INPUT_MENU == sRC) {
            *outputStringLength = 0;
            return UI_INPUT_MENU;
        } else {
            //
        }
    }
}

/**
 * @brief �ڽ�����ͨ������������Ϣ��
 *
 * @param[in]  ucX����ʼ���X���ꡣȡֵ��Χ��0 ~ 127��
 * @param[in]  ucY����ʼ���Y���ꡣȡֵ��Χ��0 ~ 4��
 * @param[in]  pcDefaultInputStr��Ĭ��������Ϣ��
 * @param[out] pucBuff����õ�������Ϣ���档
 *                      �û��泤��Ӧ��ϣ��������Ϣ���ȶ�һ���ֽڣ�
 *                      ���ڱ����ַ�����������
 * @param[in/out] pucLen�����������ϣ��������Ϣ���ȣ�
 *                        ����������õ�������Ϣ��ʵ�ʳ��ȡ�
 * @param[in]  ucInputMode������ģʽ������ģʽ����������ģʽ��ָ������ģʽ�����ⳤ��ģʽ��
 * @param[in]  iTimeout�����볬ʱʱ�䣬��λ�����롣ȡֵ��Χ��-1 ~ 655350
 *                       >0����ʱ�󷵻أ�
 *                       ==0�������������أ�
 *                       <0��һֱ�ȴ����룬ֱ��������ϣ�����ȷ��/ȡ������
 * @param[in]  ucBeepFlag������ʱ 0-���������죻
 *                               1-�������졣
 *
 * @return ������Ϣ�����
 * -  0����ʾ������Ч��UI_INPUT_ENTER��
 * - <0����ʾ������Ч��
 *       TYERR_PARAMETER
 *       UI_INPUT_CANCEL
 *       UI_INPUT_TIMEOUT
 *
 * @note pucBuff�����㹻��
 *       ��8X16����Ҫ����Ƶı�������
 */
short UIInput(unsigned char ucX, unsigned char ucY,
              char *pcDefaultInputStr,
              unsigned char *pucBuff, unsigned char *pucLen,
              unsigned char ucInputMode, int iTimeout,
              unsigned char ucBeepFlag) {
    unsigned char ucInputLenMax; /* ������볤�� */
    unsigned char ucInputCnt;    /* ������� */
    // unsigned char ucBlankX;/* ��ʾ�� ���ַ���λ�� */
    short sRC;
    unsigned char *p;
    unsigned char ucStrLen;
    unsigned char ucStarCnt;
    // unsigned char ucByteWidth;
    unsigned char aucTemp[30];

    /* �жϲ����Ƿ�Ϸ� */
    if ((ucX > 127) || (ucY > MAX_COM_LINES - 1)) {
        return TYERR_PARAMETER;
    }
    if ((pucBuff == NULL) || (pucLen == NULL)) {
        return TYERR_PARAMETER;
    }
    if (iTimeout > 0x7FFFFFFF) {
        return TYERR_PARAMETER;
    }

    //
    if (iTimeout == 0) {
        return UI_INPUT_TIMEOUT;
    }

    //
    ucInputLenMax = *pucLen;

    /* ��ʾĬ���ַ��� */
    if (pcDefaultInputStr == NULL) {
        ucInputCnt = 0;
    } else {
        ucInputCnt = strlen(pcDefaultInputStr);
        if (ucInputCnt > ucInputLenMax) {
            ucInputCnt = ucInputLenMax;
        }
        memcpy(pucBuff, pcDefaultInputStr, ucInputCnt);
    }

    /* ��û�дﵽ������볤���ǣ�ĩβ��һ���»�����ʾ�� */
    if (ucInputCnt < ucInputLenMax) {
        pucBuff[ucInputCnt] = '_';
        pucBuff[ucInputCnt + 1] = 0; /* �ַ��������� */
    } else {
        pucBuff[ucInputCnt] = 0; /* �ַ��������� */
    }

    // UIDispStr(ucX, ucY, (char *)pucBuff, ucInputLenMax);
    UITextAlign(ALIGN_L, ucY, DISP_MODE_NORMAL, (char *)pucBuff);
    // ucByteWidth = 6;

    while (1) {
        // ��ȡ��������
        sRC = UIWaitKey(iTimeout, 1);

        if ((UI_INPUT_TIMEOUT == sRC) || (UI_POWER_OFF == sRC))
        // if(UI_INPUT_TIMEOUT == sRC)
        {
            return sRC;
        }

        if ((sRC >= '0') && (sRC <= '9')) {
            if ((INPUT_ZERO_ONE & ucInputMode) && (sRC >= '2')) {
                ;
            } else if (ucInputCnt < ucInputLenMax) {
                pucBuff[ucInputCnt++] = sRC;

                /* ��û�дﵽ������볤��ʱ��ĩβ��һ���»�����ʾ�� */
                if (ucInputCnt < ucInputLenMax) {
                    pucBuff[ucInputCnt] = '_';
                    pucBuff[ucInputCnt + 1] = 0; /* �ַ��������� */
                } else {
                    pucBuff[ucInputCnt] = 0; /* �ַ��������� */
                }

                /*
                 * ��ʾ��������
                 * ����ģʽ��ʾ��*��
                 */
                ucStrLen = strlen((const char *)pucBuff);
                if (ucStrLen >= (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH)) {
                    p = pucBuff + ucStrLen - (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH);
                } else {
                    p = pucBuff;
                }

                if (ucInputMode & INPUT_PWD_MODE) {
                    /* ����ʾ�滻���ַ���*�� */
                    if (pucBuff[ucInputCnt] == '_') {
                        // ĩβ��������ʾ��
                        ucStarCnt = strlen((char *)p) - 1;
                        memset(aucTemp, '*', ucStarCnt);
                        aucTemp[ucStarCnt] = '_';
                        aucTemp[ucStarCnt + 1] = 0;
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)aucTemp);
                    } else {
                        // ĩβ��������ʾ��
                        ucStarCnt = strlen((char *)p);
                        memset(aucTemp, '*', ucStarCnt);
                        aucTemp[ucStarCnt] = 0;
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)aucTemp);
                    }
                } else {
                    UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)p);
                }

                if ((ucInputCnt == ucInputLenMax) && (INPUT_AUTO_RETURN & ucInputMode)) {
                    return UI_INPUT_ENTER;
                }
            }
        } else if (UI_INPUT_CLEAR == sRC) {
            if (ucInputCnt > 0) {
                ucInputCnt--;
                pucBuff[ucInputCnt] = '_';
                pucBuff[ucInputCnt + 1] = 0; /* �ַ��������� */

                /*
                 * ��ʾ��������
                 * ����ģʽ��ʾ��*��
                 */
                if (ucInputMode & INPUT_PWD_MODE) {
                    /* ����ʾ�滻���ַ���*�� */
                    ucStrLen = strlen((const char *)pucBuff);

                    if (ucStrLen >= (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH)) {
                        p = pucBuff + ucStrLen - (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH);
                        ucStarCnt = strlen((char *)p) - 1;

                        memset(aucTemp, '*', ucStarCnt);
                        aucTemp[ucStarCnt] = '_';
                        aucTemp[ucStarCnt + 1] = 0;
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)aucTemp);
                    } else {
                        p = pucBuff;
                        ucStarCnt = strlen((char *)p) - 1;

                        // �������ʱ��ǰһ����ʾ�ġ�_������Ҫ�����������������ʾ
                        memset(aucTemp, '*', ucStarCnt);
                        aucTemp[ucStarCnt] = '_';
                        aucTemp[ucStarCnt + 1] = ' ';
                        aucTemp[ucStarCnt + 2] = 0;
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)aucTemp);
                    }
                } else {
                    ucStrLen = strlen((const char *)pucBuff);

                    if (ucStrLen >= (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH)) {
                        p = pucBuff + ucStrLen - (LCD_LINE_CHAR_ML - ucX / FONT_ASCII_WIDTH);
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)p);
                    } else {
                        p = pucBuff;
                        UIText(ucX, ucY, DISP_MODE_NORMAL, (const char *)p);

                        // ucBlankX = ucX + (ucStrLen * ucByteWidth);
                        // UIText(ucBlankX, ucY, DISP_MODE_NORMAL, " ");
                    }
                }
            }
        } else if (UI_INPUT_ENTER == sRC) {
            if (ucInputMode & INPUT_MATCH_LEN) {
                if (ucInputCnt == *pucLen) {
                    pucBuff[ucInputCnt] = 0; /* �ַ��������� */
                    return UI_INPUT_ENTER;
                } else if ((ucInputMode & INPUT_EN_ZERO_LEN) && (ucInputCnt == 0)) {
                    pucBuff[ucInputCnt] = 0; /* �ַ��������� */
                    *pucLen = ucInputCnt;
                    return UI_INPUT_ENTER;
                }
            } else {
                pucBuff[ucInputCnt] = 0; /* �ַ��������� */
                *pucLen = ucInputCnt;
                return UI_INPUT_ENTER;
            }
        } else if (UI_INPUT_CANCEL == sRC) {
            *pucLen = 0;
            return UI_INPUT_CANCEL;
        } else {
            ;  // do nothing
        }
    }
}

void UILabelShopTime(char *pText) {
    uint16_t *pBuf;
    uint32_t Bufsize = 0x5000;  // 20480 = 20k
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }

    WIDGET_TEXT Text = {0};
    Text.ForegroundColorText = 0x8410;
    Text.BackgroundColorText = RGB565_WHITE;

    Text.w = 320;
    Text.h = LINE_HEIGTH;
    Text.FontTextEn = FONT_8X16;
    Text.FontTextCn = FONT_16X16;
    Text.pText = (unsigned char *)pText;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Text.x = 0;
    Text.y = LINE_HEIGTH * 6 + BAR_HEIGTH;
    Text.Mode = 1;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);
    Lib_LcdRefresh();
    if (pBuf) {
        Lib_free(pBuf);
    }
}

// main function
void TimeHook_1(unsigned char ucMode) {
    static unsigned char aucRtc[6 + 1] = {0};  // ����ʱ��
    unsigned char aucBuf[20];
    char acDispBuffer[30];
    ST_TOPBAR_TIME_PARAM st_Time = {0};
    unsigned long ucTimeSize = sizeof(ST_TOPBAR_TIME_PARAM);

    Lib_GetInfo(E_TIME_DISPLAY, &st_Time, &ucTimeSize);

    if (st_Time.uc_Switch == TOPBAR_DISP_TIME_ENABLE) {
        return;
    }

    if (0 == ucMode) {
        memset(aucRtc, 0, sizeof(aucRtc));
    }

    Lib_GetDateTime(aucBuf);

    if (0 != memcmp(aucBuf, aucRtc, 6)) {
        memcpy(aucRtc, aucBuf, 6);

        memset(acDispBuffer, 0, sizeof(acDispBuffer));
        sprintf(acDispBuffer, "20%02x-%02x-%02x %02x:%02x:%02x", aucRtc[0], aucRtc[1], aucRtc[2], aucRtc[3], aucRtc[4], aucRtc[5]);

        // UITextAlign(ALIGN_M, 6, DISP_MODE_REFRESH, acDispBuffer);
        UILabelShopTime(acDispBuffer);
    }
}

#include "DateTime.h"
#include "SystemLanguage.h"
void TimeHook(unsigned char ucMode) {
    static unsigned char aucRtc[6 + 1] = {0};  // ����ʱ��
    unsigned char aucBuf[20];
    char acDispBuffer[30];
    ST_TOPBAR_TIME_PARAM st_Time = {0};
    unsigned long ucTimeSize = sizeof(ST_TOPBAR_TIME_PARAM);

    Lib_GetInfo(E_TIME_DISPLAY, &st_Time, &ucTimeSize);

    if (st_Time.uc_Switch == TOPBAR_DISP_TIME_ENABLE) {
        return;
    }

    if (0 == ucMode) {
        memset(aucRtc, 0, sizeof(aucRtc));
    }

    Lib_GetDateTime(aucBuf);

    if (0 != memcmp(aucBuf, aucRtc, 6)) {
        memcpy(aucRtc, aucBuf, 6);

        if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
            DateTime gregorian;
            dateTime_getCurrentDateTime(&gregorian);
            DateTime persian;
            dateTime_convertDateFromGregorianToPersian(&persian, &gregorian);

            uint8_t asciiString[14 + 1] = {0};  //"20240708010203";
            dateTime_toStringInFormatYyyyMmDdHhMmSs(&persian, asciiString, ARRAY_LENGTH(asciiString));
            // debug_sendToCoolWatcher(true, "asciiString: %s", asciiString);
            uint8_t bcdString[7 + 1] = {0};
            AscToBcd(asciiString, bcdString, string_length(asciiString));
            // debug_uint8Array_sendToCoolWatcher(true, "bcdString:", bcdString, 8);

            memcpy(aucRtc, bcdString + 1, 6);
            memset(acDispBuffer, 0, sizeof(acDispBuffer));
            sprintf(acDispBuffer, "14%02x-%02x-%02x %02x:%02x:%02x", aucRtc[0], aucRtc[1], aucRtc[2], aucRtc[3], aucRtc[4], aucRtc[5]);
        } else {
            memset(acDispBuffer, 0, sizeof(acDispBuffer));
            sprintf(acDispBuffer, "20%02x-%02x-%02x %02x:%02x:%02x", aucRtc[0], aucRtc[1], aucRtc[2], aucRtc[3], aucRtc[4], aucRtc[5]);
        }

        // UITextAlign(ALIGN_M, 6, DISP_MODE_REFRESH, acDispBuffer);
        UILabelShopTime(acDispBuffer);
    }
}

short ShowAmount(char *pcAmt, unsigned short usY, unsigned short usForeCl, unsigned short usBlackCl) {
    uint16_t *pBuf;

    int iRes;
    unsigned int Bufsize;
    uint16_t height = 64;
    Bufsize = 320 * height * 2;
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return -1;
    }

    WIDGET_TEXT Text = {0};

    Text.ForegroundColorText = usForeCl;
    Text.BackgroundColorText = usBlackCl;

    Text.h = height;
    Text.FontTextEn = FONT_28X56;
    Text.FontTextCn = FONT_24X24;  // FONT_56X56;
    Text.pText = (uint8_t *)pcAmt;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Text.w = 320;
    Text.x = 0;
    Text.y = usY;
    Text.Mode = 0;
    iRes = Lib_LcdCreatText(&Text, pBuf, Bufsize);
    if (0 > iRes) {
        Lib_free(pBuf);
        return -1;
    }
    Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);

    Lib_LcdRefresh();

    Lib_free(pBuf);
    return 0;
}

// Ĭ�ϲ˵��Ű�ӿ� ���ҵ�����ʾ
void UIDefaultComposition_RtoL(int id, uint16_t *pBuf, uint16_t w, uint16_t h) {
    switch (id) {
        case 01:
            Lib_LcdDispMemcpy(pBuf, 166, 79, w, h);
            break;

        case 0x02:
            Lib_LcdDispMemcpy(pBuf, 20, 79, w, h);
            break;

        case 0x03:
            Lib_LcdDispMemcpy(pBuf, 166, 117, w, h);
            break;

        case 0x04:
            Lib_LcdDispMemcpy(pBuf, 20, 117, w, h);
            break;

        case 0x05:
            Lib_LcdDispMemcpy(pBuf, 166, 155, w, h);
            break;

        case 0x06:
            Lib_LcdDispMemcpy(pBuf, 20, 155, w, h);
            break;

        case 0x07:
            Lib_LcdDispMemcpy(pBuf, 166, 193, w, h);
            break;

        case 0x08:
            Lib_LcdDispMemcpy(pBuf, 20, 193, w, h);
            break;

        default:
            break;
    }
}

void UiMenuGetLayout(int id, uint16_t *x, uint16_t *y) {
    id = (id - 1) % 8;
    if (g_ucLanguage == FARSI_ID) {
        *x = MenuPTXY[id][0];
        *y = MenuPTXY[id][1];
    } else {
        *x = MenuXY[id][0];
        *y = MenuXY[id][1];
    }
}

void UiSubMenuGetLayout(int id, uint16_t *x, uint16_t *y) {
    id = (id - 1) % 4;
    *x = SubMenuXY[id][0];
    *y = SubMenuXY[id][1];
}

// main method
void ShowUiMenuDefault_1(char *titleString, const char **menuTitleStringArray, unsigned char totalLines) {
    if (totalLines > 8) {
        return;
    }
    //=====================================================================================================
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    //=====================================================================================================
    uint16_t w = 320;
    uint16_t h = 32;
    int Bufsize = w * h * 2;
    uint16_t *pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }
    //=====================================================================================================
    if (titleString != NULL) {
        DRAW_TITLE(titleString);
    }
    //=====================================================================================================
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);
    //=====================================================================================================
    w = 134;
    h = 28;
    //=====================================================================================================
    char **ppStr;
    // int i;
    WIDGET_MENU menuWidget = {0};

    for (int i = 0; i < totalLines; i++) {
        //==========================================================================
        menuWidget.w1 = 32;  // seq width
        menuWidget.w2 = w - menuWidget.w1;
        menuWidget.h = h;
        menuWidget.seq = i + 1;
        ppStr = (char **)menuTitleStringArray + i;
        menuWidget.Align = ALIGN_M;
        menuWidget.pText = (uint8_t *)(*ppStr);
        menuWidget.TextLen = strlen((const char *)menuWidget.pText);
        menuWidget.FontSeq = FONT_10X20;
        menuWidget.FontTextEn = FONT_10X20;
        menuWidget.FontTextCn = FONT_20X20;
        menuWidget.ForegroundColorSeq = FORE565_MENU1;
        menuWidget.BackgroundColorSeq = BACK565_MENU1;
        menuWidget.ForegroundColorText = FORE565_MENU2;
        menuWidget.BackgroundColorText = BACK565_MENU2;
        menuWidget.Mode = 1;

        //==========================================================================

        UiMenuGetLayout(menuWidget.seq, &menuWidget.x, &menuWidget.y);
        Lib_LcdCreatMenu(&menuWidget, pBuf, Bufsize);
        Lib_LcdDispMemcpy(pBuf, menuWidget.x, menuWidget.y, w, menuWidget.h);
    }
    Lib_LcdRefresh();
    Lib_free(pBuf);
}
// Added by Moslehi
void ShowUiMenuDefault(char *titleString, const char **menuTitleStringArray, unsigned char totalLines) {
    if (totalLines > 8) {
        return;
    }
    //=====================================================================================================
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    //=====================================================================================================
    uint16_t w = 320;
    uint16_t h = 32;
    int Bufsize = w * h * 2;
    uint16_t *pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (!pBuf) {
        return;
    }
    //=====================================================================================================
    if (titleString != NULL) {
        DRAW_TITLE(titleString);
    }
    //=====================================================================================================
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);
    //=====================================================================================================
    w = 134;
    h = 28;
    //=====================================================================================================
    char **ppStr;
    // int i;
    WIDGET_MENU menuWidget = {0};
    int i;
    for (i = 0; i < totalLines; i++) {
        //==========================================================================
        menuWidget.w1 = 32;  // seq width
        menuWidget.w2 = w - menuWidget.w1;
        menuWidget.h = h;
        menuWidget.seq = i + 1;
        ppStr = (char **)menuTitleStringArray + i;
        menuWidget.Align = ALIGN_M;
        menuWidget.pText = (uint8_t *)(*ppStr);
        menuWidget.TextLen = strlen((const char *)menuWidget.pText);
        menuWidget.FontSeq = FONT_8X16;     // FONT_6X12;;//FONT_10X20;
        menuWidget.FontTextEn = FONT_8X16;  // FONT_6X12;//FONT_10X20;
        menuWidget.FontTextCn = FONT_8X16;
        ;  // FONT_6X12;//FONT_20X20;
        menuWidget.ForegroundColorSeq = FORE565_MENU1;
        menuWidget.BackgroundColorSeq = BACK565_MENU1;
        menuWidget.ForegroundColorText = FORE565_MENU2;
        menuWidget.BackgroundColorText = BACK565_MENU2;
        menuWidget.Mode = 1;
        //==========================================================================
        UiMenuGetLayout(menuWidget.seq, &menuWidget.x, &menuWidget.y);
        Lib_LcdCreatMenu(&menuWidget, pBuf, Bufsize);
        Lib_LcdDispMemcpy(pBuf, menuWidget.x, menuWidget.y, w, menuWidget.h);
    }
    Lib_LcdRefresh();
    Lib_free(pBuf);
}

// Ĭ�ϲ˵��Ű�ӿ� ��������ʾ
void UIDefaultComposition(int id, uint16_t *pBuf, uint16_t w, uint16_t h) {
    switch (id) {
        case 01:
            Lib_LcdDispMemcpy(pBuf, 20, 79, w, h);
            break;

        case 0x02:
            Lib_LcdDispMemcpy(pBuf, 166, 79, w, h);
            break;

        case 0x03:
            Lib_LcdDispMemcpy(pBuf, 20, 117, w, h);
            break;

        case 0x04:
            Lib_LcdDispMemcpy(pBuf, 166, 117, w, h);
            break;

        case 0x05:
            Lib_LcdDispMemcpy(pBuf, 20, 155, w, h);
            break;

        case 0x06:
            Lib_LcdDispMemcpy(pBuf, 166, 155, w, h);
            break;

        case 0x07:
            Lib_LcdDispMemcpy(pBuf, 20, 193, w, h);
            break;

        case 0x08:
            Lib_LcdDispMemcpy(pBuf, 166, 193, w, h);
            break;

        default:
            break;
    }
}

short UIMenuSelect(int iTimeout) {
    int16_t sRC;
    int16_t Selected;
    uint8_t ucCurPage = 0;

    /* ��ʾ�˵���ȴ����� */
    while (true) {
        /* �ȴ�����ѡ�� */
        sRC = UIWaitKey(iTimeout, true);

        if (UI_INPUT_TIMEOUT == sRC) {
            return UI_INPUT_TIMEOUT;
        }

        switch (sRC) {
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
                Selected = ((ucCurPage << 4) | (sRC & 0x0F));
                return Selected;

            case UI_INPUT_UP:
            case UI_INPUT_DOWN:
                return sRC;

            case UI_INPUT_CANCEL:
                return UI_INPUT_CANCEL;

            default:
                break;
        }
    }
}

void LayoutPackY(int id, uint16_t *pBuf, uint16_t w, uint16_t h) {
    switch (id) {
        case 0x01:
            Lib_LcdDispMemcpy(pBuf, 20, 79, w, h);
            break;

        case 0x02:
            Lib_LcdDispMemcpy(pBuf, 20, 117, w, h);
            break;

        case 0x03:
            Lib_LcdDispMemcpy(pBuf, 20, 155, w, h);
            break;

        case 0x04:
            Lib_LcdDispMemcpy(pBuf, 20, 193, w, h);
            break;

        default:
            break;
    }
}

void ShowUiMenuPackY(char *pText, char **ppcMenuInfo, unsigned char ucTotalLines, unsigned char ucHighlightIndex) {
    //    WIDGET_TEXT Text = { 0 };
    WIDGET_MENU Menu = {0};
    uint16_t *pBuf;
    int Bufsize;
    uint16_t w;
    uint16_t h;
    char **ppStr;
    int i;
    char pDispBuf[64];

    // The menu can only have a maximum of 8 items
    if (ucTotalLines > 4) {
        return;
    }

    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 30);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 60, 320, 180);

    // Note: Due to the shared BUF between TEXT and MENU controls,
    // the maximum value needs to be taken for memory application
    w = 320;
    h = 32;

    Bufsize = w * h * 2;
    pBuf = (uint16_t *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }

    // Show title bar
    if (pText != NULL) {
        DRAW_TITLE(pText);
    }

    // the height of the menu control
    w = 248 + 32;
    h = 30;

    for (i = 0; i < ucTotalLines; i++) {
        Menu.w1 = 32;  // seq width
        Menu.w2 = w - Menu.w1;
        Menu.h = h;
        Menu.seq = i + 1;  // seq number

        ppStr = ppcMenuInfo + i;
        Menu.Align = ALIGN_L;
        // Left justified here, with 2 spaces before the characters
        BUFCLR(pDispBuf);
        strcat(pDispBuf, "  ");
        strcat((char *)&pDispBuf, (const char *)(*ppStr));
        Menu.pText = (unsigned char *)pDispBuf;
        Menu.TextLen = strlen((const char *)Menu.pText);

        Menu.FontSeq = FONT_10X20;     // seq number font
        Menu.FontTextEn = FONT_10X20;  // Text English font
        Menu.FontTextCn = FONT_20X20;  // Text Chinese font

        // Number Idx Foreground and Background Colors
        Menu.ForegroundColorSeq = FORE565_MENU1;
        Menu.BackgroundColorSeq = BACK565_MENU1;

        // Text content foreground and background colors
        if ((i == ucHighlightIndex) && (ucHighlightIndex != LINE_INDEX_INVALID)) {
            Menu.ForegroundColorText = DEFAULT_FORG_COLOR;
        } else {
            Menu.ForegroundColorText = FORE565_MENU2;
        }
        Menu.BackgroundColorText = BACK565_MENU2;
        Menu.Mode = 1;

        UiSubMenuGetLayout(Menu.seq, &Menu.x, &Menu.y);

        // Generate menu control RGB565
        Lib_LcdCreatMenu(&Menu, pBuf, Bufsize);

        // Menu Layout Function
        // LayoutPackY(Menu.seq, pBuf, w, h);
        Lib_LcdDispMemcpy(pBuf, Menu.x, Menu.y, w, Menu.h);
    }

    Lib_LcdRefresh();

    Lib_free(pBuf);
}

int UITimeCnt(unsigned char *pStr, unsigned short usY, unsigned char mode) {
    unsigned short *pBuf;
    unsigned int Bufsize;
    Bufsize = 0x4000;

    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    WIDGET_TEXT Text = {0};

    Text.w = 50;
    Text.h = LINE_HEIGTH;
    Text.FontTextEn = FONT_9X18;
    Text.FontTextCn = FONT_18X18;
    Text.Align = ALIGN_M;
    Text.ForegroundColorText = RGB565_BLACK;
    Text.BackgroundColorText = DEFAULT_BACK_COLOR;
    Text.pText = (unsigned char *)pStr;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.x = mode ? (LCD_W / 2 - 25) : (LCD_W - 50);
    Text.y = BAR_HEIGTH + LINE_HEIGTH * usY;
    Text.Mode = 1;

    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);

    if (pBuf) {
        Lib_free(pBuf);
    }
    return TY_OK;
}

int UIIpDisp(unsigned short usYLine, char *pIpStr) {
    unsigned short *pBuf;
    unsigned short pBufDot[300];
    unsigned int Bufsize;
    unsigned char aucIp[4][4];

    BUFCLR(aucIp);
    // ��ʹ��sscanf��ռ�ô���ռ�ܴ�
    if (TY_OK != Str2Ip((char *)pIpStr, (char *)&aucIp[0][0], (char *)&aucIp[1][0], (char *)&aucIp[2][0], (char *)&aucIp[3][0])) {
        FUN_IN_ERR;
        return TY_ERR;
    }

    Bufsize = 0x4000;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    WIDGET_TEXT Text = {0};
    Text.w = 10;
    Text.h = 30;
    Text.FontTextEn = DEFAULT_EN;
    Text.FontTextCn = DEFAULT_CN;
    Text.Align = ALIGN_M;
    Text.ForegroundColorText = RGB565_BLACK;
    Text.BackgroundColorText = RGB565_WHITE;
    Text.pText = (unsigned char *)".";
    Text.TextLen = strlen((const char *)Text.pText);
    Lib_LcdCreatText(&Text, pBufDot, Bufsize);

    Text.h = LINE_HEIGTH;
    Text.w = 50;
    for (size_t i = 0; i < 4; i++) {
        Text.ForegroundColorText = RGB565_BLACK;
        Text.BackgroundColorText = BACK565_GRAY;
        Text.pText = (unsigned char *)&aucIp[i][0];
        Text.TextLen = strlen((const char *)Text.pText);
        Lib_LcdCreatText(&Text, pBuf, Bufsize);
        if (3 != i) {
            Lib_LcdDispMemcpy((unsigned short *)&pBufDot, 45 + (i + 1) * 60 - 10, BAR_HEIGTH + LINE_HEIGTH * usYLine, 10, 30);
        }
        Lib_LcdDispMemcpy(pBuf, 45 + i * 60, BAR_HEIGTH + LINE_HEIGTH * usYLine, Text.w, LINE_HEIGTH);
    }

    if (pBuf) {
        Lib_free(pBuf);
    }
    return TY_OK;
}

short UIUnsupport(int timeout) {
    MessageBox(TIP_NOT_SUPPORT, MB_CENTER | MB_COLOR_RED, 3000);
    return TY_OK;
}

void UILabelShopName(char *pText) {
    uint16_t *pBuf;
    uint32_t Bufsize = 0x5000;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (pBuf == NULL) {
        return;
    }

    WIDGET_TEXT Text = {0};
    Text.ForegroundColorText = 0x3186;
    Text.BackgroundColorText = RGB565_WHITE;

    Text.w = 320;
    Text.h = 24;
    Text.FontTextEn = FONT_9X18;
    Text.FontTextCn = FONT_18X18;
    Text.pText = (unsigned char *)pText;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Text.Mode = 1;
    Text.x = 0;
    Text.y = 170 + 10;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);
    {
        WIDGET_RECT stWidgetRect;
        memset((char *)&stWidgetRect, 0, sizeof(WIDGET_RECT));
        stWidgetRect.m_usBackgroundColor = RGB565_WHITE;
        stWidgetRect.m_usAlignMode = ALIGN_L;
        stWidgetRect.m_usRefreshSw = 0;
        stWidgetRect.m_usTransparent = 1;
        stWidgetRect.m_usX = 0;
        stWidgetRect.m_usY = 170 + 11;

        Lib_LcdShowBmp("shop.bmp", &stWidgetRect);
    }

    if (pBuf) {
        Lib_free(pBuf);
    }
}

void UILabelNFC(char *pText) {
    unsigned short *pBuf;
    unsigned int Bufsize;
    Bufsize = 0x5000 * 2;
    pBuf = (unsigned short *)Lib_malloc(Bufsize);
    if (!pBuf) {
        return;
    }

    WIDGET_TEXT Text = {0};
    Text.ForegroundColorText = 0x3186;
    Text.BackgroundColorText = RGB565_WHITE;

    Text.w = 320;
    Text.h = 24;
    Text.FontTextEn = FONT_9X18;
    Text.FontTextCn = FONT_18X18;
    Text.pText = (unsigned char *)pText;
    Text.TextLen = strlen((const char *)Text.pText);
    Text.Align = ALIGN_M;
    Text.Mode = 1;
    Text.x = 0;
    Text.y = 140 + 30;
    Lib_LcdCreatText(&Text, pBuf, Bufsize);
    Lib_LcdDispMemcpy(pBuf, 0, 140 + 30, Text.w, Text.h);

    {
        WIDGET_RECT stWidgetRect;
        memset((char *)&stWidgetRect, 0, sizeof(WIDGET_RECT));
        stWidgetRect.m_usBackgroundColor = RGB565_WHITE;
        stWidgetRect.m_usAlignMode = ALIGN_M;
        stWidgetRect.m_usRefreshSw = 0;
        stWidgetRect.m_usTransparent = 1;
        stWidgetRect.m_usX = 0xFFFF;
        stWidgetRect.m_usY = 60;
        Lib_LcdShowBmp("nfc.bmp", &stWidgetRect);
    }

    if (pBuf) {
        Lib_free(pBuf);
    }
}

void UIShowBMP(unsigned short usX, unsigned short usY, char *name) {
    WIDGET_RECT stWidgetRect;

    memset((char *)&stWidgetRect, 0x00, sizeof(WIDGET_RECT));

    stWidgetRect.m_usBackgroundColor = RGB565_WHITE;
    stWidgetRect.m_usAlignMode = ALIGN_L;
    stWidgetRect.m_usRefreshSw = 0;
    stWidgetRect.m_usTransparent = 1;
    stWidgetRect.m_usX = usX;
    stWidgetRect.m_usY = usY;
    stWidgetRect.m_usWidth = 320;
    stWidgetRect.m_usHeight = 100;

    Lib_LcdShowBmp(name, &stWidgetRect);

    Lib_LcdRefresh();
}

//-----------------------------------------------------------------------------
// ���ƣ�UITextSimplify
// ���ܣ�����ʾ�ĳ��ı����м���ʾ,�򻯷�ʽΪһ����ʾ,֧����ĳ��λ�ò����ض����滻��
// ������pText,ԭ���ı�,
//       replacePosit,��ԭ�Ŀ�ʼ�򻯵�λ��, ��Ӧԭ���ַ������±�
//       replaceTxt,�滻��
// ���أ��޷���
// ˵����
//       pText              " SN: 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
//       replacePosit       4
//       replacePosit       "..."
//       ���ԭ�ı���Ϊ:          " SN: ...GHIJKLMNOPQRSTUVWXYZ"
// ע��: ���óɹ���pTextԭ�����ݻ���
//-----------------------------------------------------------------------------
void UITextSimplify(char *const pText, unsigned char replacePosit, const char *replaceTxt) {
    const unsigned short maxShowCharCount = 25;
    unsigned short w, h, font, forecolor, backcolor;
    unsigned short len = 0;
    unsigned short replaceLen = 0;
    unsigned short offset = 0;
    unsigned char flag = 0;
    unsigned char simplyText[128] = {0};

    if (pText == NULL) {
        return;
    }

    len = strlen(pText);
    // ��ȡ�滻�����ı�����
    if (replaceTxt != NULL) {
        replaceLen = strlen(replaceTxt);
    }

    // �����replacePosit�����λ�ñ�ԭ�Ļ������߲����쳣(���������ڶ���Ļ���,3��Ԥ����,��Ϊû���������ʱ��,Ĭ����...���)
    if (replacePosit >= len || (replacePosit + replaceLen + 3) > sizeof(simplyText)) {
        return;
    }

    // ��ȡLcd��Ļ����
    Lib_LcdParaGet(&w, &h, &font, &forecolor, &backcolor);
    // һ�п�����ʾ�������˳�
    if (Lib_LcdGetTextWidth((unsigned char *)pText, len, font) <= LCD_W) {
        return;
    }

    // һ����ʾ���¸��Ƶ��򻯵��ı���
    if (replacePosit) {
        memcpy(simplyText, pText, replacePosit);
    }

    // ������ڼ򻯲���
    if (replaceLen) {
        memcpy(simplyText + replacePosit, replaceTxt, replaceLen);
    } else {
        // �����ڼ򻯲���Ĭ��ʹ��...��
        replaceLen = 3;
        memcpy(simplyText + replacePosit, "...", replaceLen);
    }

    // �����滻��֮ǰ���п���
    w = Lib_LcdGetTextWidth(simplyText, replacePosit + replaceLen, font);
    if (w > LCD_W) {
        return;
    }

    // ������򻯵��ַ�������ΪreplacePosit + replaceLen
    offset = replacePosit;
    if (len >= maxShowCharCount) {
        offset = len + offset - maxShowCharCount;
    }

    while (true) {
        // ƫ�Ƶ�λ�ò��Ϸ�
        if (offset >= len || offset <= 0) {
            return;
        }

        // ����һ����ʾ��
        h = Lib_LcdGetTextWidth((unsigned char *)pText + offset, len - offset, font);
        // TRACE_LOG("flag = %d, offset = %d, width = %d", flag, offset, w + h);
        if (h + w < LCD_W) {
            // ��һ��Ҫ���в�����ʾ��ȫ
            if (flag == 2) {
                break;
            }
            flag = 1;
            offset--;
        } else {
            offset++;
            // ��һ��һ�о�����ʾ��ȫ
            if (flag == 1) {
                break;
            }
            flag = 2;
        }
    }

    memcpy(simplyText + replacePosit + replaceLen, pText + offset, len - offset);
    len = strlen((char *)simplyText);
    memcpy(pText, simplyText, len);
    pText[len] = 0;
    // TRACE_LOG("offset = %d, width = %d", offset, Lib_LcdGetTextWidth((unsigned char *)pText, len, font));
}

void UITextAlign(unsigned char ucAlignMode, unsigned short ucY, unsigned char ucMode, const char *pText) {
    const unsigned char minFullShow = 18;
    unsigned char *showText = NULL;
    unsigned char showLine = 0;
    unsigned char maxLine = 0;
    unsigned short lineLen[7] = {0};
    unsigned short i = 0;
    unsigned short len = 0;
    int ret = 0;
    WIDGET_TEXT WidgetText = {0};
    unsigned short *pBuf;
    int size;
    unsigned short TextLen;
    unsigned short y;
    unsigned short Align;
    unsigned short w, h, font, forecolor, backcolor;
    unsigned int offset = 0;

    Lib_LcdParaGet(&w, &h, &font, &forecolor, &backcolor);
    // TRACE("#w = %d, h = %d\r\n", w, h);
    if (ucY >= 7) {
        // FUN_IN;
        return;
    }

    // ��ǰ֧���Զ���ʾ�������
    maxLine = 7 - ucY;

    Align = ucAlignMode;
    y = BAR_HEIGTH + LINE_HEIGTH * ucY;
    TextLen = strlen(pText);
    // TRACE("#TextLen = %d, y = %d\r\n", TextLen, y);

    size = w * h * 2;
    pBuf = (uint16_t *)Lib_malloc(size);

    if (pBuf == NULL) {
        // FUN_IN;
        // TRACE("#Lib_malloc Failed\r\n");
        return;
    }

    WidgetText.pText = (unsigned char *)pText;
    WidgetText.TextLen = TextLen;

    WidgetText.w = w;  // text width
    WidgetText.h = h;

    WidgetText.FontTextEn = font;        // �ı�Ӣ������
    WidgetText.FontTextCn = FONT_20X20;  // �ı���������

    // �ı�����ǰ��ɫ�ͱ���ɫ
    if (ucMode & DISP_MODE_REVERSE) {
        WidgetText.ForegroundColorText = backcolor;
        WidgetText.BackgroundColorText = forecolor;
    } else {
        WidgetText.ForegroundColorText = forecolor;
        WidgetText.BackgroundColorText = backcolor;
    }

    WidgetText.Mode = 1;
    if (ucMode & DISP_MODE_TRANSP_R) {
        // FUN_IN;
        Lib_DelayMs(1);
        WidgetText.Mode = 0;
    }

    // ���뷽ʽ
    WidgetText.Align = Align;

    // Ĭ��һ�� ����Ϊ�����ַ�����
    showLine = 0;
    showText = (unsigned char *)pText;
    lineLen[0] = WidgetText.TextLen;

    if (Lib_LcdGetTextWidth(WidgetText.pText, WidgetText.TextLen, font) > LCD_W) {
        for (i = 0; i < WidgetText.TextLen; i += offset) {
            offset = 0;
            offset = Lib_GetStrSignOffset(WidgetText.pText + i, WidgetText.TextLen - i, LCD_W, font, 1);
            lineLen[showLine] = offset;
            showLine++;
        }
    } else {
        showLine = 1;
    }

    showText = (unsigned char *)pText;
    for (i = 0; i < showLine; i++) {
        WidgetText.Align = Align;
        WidgetText.pText = showText;
        WidgetText.TextLen = lineLen[i];
        // ����ͼ�㹦�ܺ���Ҫ����x��y����ʼ����
        WidgetText.x = 0;
        WidgetText.y = y + LINE_HEIGTH * i;
        if (showLine > 1) {
            if (i == 0) {
                WidgetText.LineType = TEXT_FIRST_LINE;
            } else if (i == showLine - 1) {
                WidgetText.LineType = TEXT_LAST_LINE;
            } else {
                WidgetText.LineType = TEXT_MIDDLE_LINE;
            }
        }
        showText += lineLen[i];
        ret = Lib_LcdCreatText(&WidgetText, pBuf, size);
        if (ret == TY_OK) {
            // FUN_IN;
            Lib_LcdDispMemcpy(pBuf, WidgetText.x, WidgetText.y, WidgetText.w, WidgetText.h);
        }
    }
    Lib_LcdRefresh();

    if (pBuf != NULL) {
        Lib_free(pBuf);
    }
    return;
}

void UIUpdataRect(unsigned short usStartX, unsigned short usStartY, unsigned short usXsize, unsigned short usYsize) {
    if ((usXsize == 0) || (usYsize == 0)) {
        return;
    }

    if ((usStartX + usXsize > LCD_MAX_SEG) || (usStartY + usYsize > MAX_COM_LINES)) {
        // TRACE("UIUpdataRect= %d %d %d %d\r\n", usStartX, usStartY, usXsize, usYsize);
        return;
    }
    Lib_LcdRefresh();
}

//-----------------------------------------------------------------------------
// ���ƣ�UIClearRect
// ���ܣ������������
// ������ucStartX��X��ʼ����ֵ����Χ��0~319
//       ucStartY��Y��ʼ����ֵ����Χ��0~6
//       ucXsize��X�������С����Χ��1~320
//       ucYsize��Y�������С����Χ��1~7
// ���أ�
// ˵����
//-----------------------------------------------------------------------------

void UIClearRect(unsigned short usStartX, unsigned short usStartY, unsigned short usXsize, unsigned short usYsize) {
    if ((usXsize == 0) || (usYsize == 0)) {
        return;
    }

    if ((usStartX + usXsize > LCD_MAX_SEG) || (usStartY + usYsize > (MAX_COM_LINES + 1))) {
        // TRACE("UIUpdataRect= %d %d %d %d\r\n", usStartX, usStartY, usXsize, usYsize);
        return;
    }
    usYsize += 1;
    Lib_LcdDrowArea(RGB565_WHITE, usStartX, BAR_HEIGTH + (usStartY - 1) * LINE_HEIGTH, usXsize, usYsize * (LINE_HEIGTH));
    Lib_LcdRefresh();
}

short UICreatSubMenu(int timeout, const char *const title, STMenu *menuList, unsigned short menuSize) {
    short ret = TY_OK;
    unsigned char i = 0;
    unsigned char curPage = 0;
    unsigned char maxPage = 0;
    unsigned char curShowSize = 0;
    unsigned char selectInx = 0;
    char dispBuff[48] = {0};
    char *menuName[PAGE_MAX_SHOW_MENU_COUNT] = {0};

    // һҳֻ����ʾ4���˵�
    maxPage = (menuSize - 1) / PAGE_MAX_SHOW_MENU_COUNT;

    while (true) {
        // Ĭ����ʾ4���˵�
        curShowSize = PAGE_MAX_SHOW_MENU_COUNT;
        if (curPage >= maxPage && (menuSize % PAGE_MAX_SHOW_MENU_COUNT)) {
            curShowSize = menuSize % PAGE_MAX_SHOW_MENU_COUNT;
        }

        for (i = 0; i < PAGE_MAX_SHOW_MENU_COUNT; i++) {
            menuName[i] = menuList[curPage * PAGE_MAX_SHOW_MENU_COUNT + i].title;

            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, " menuList[%d]: %s", i, menuList[curPage * PAGE_MAX_SHOW_MENU_COUNT + i].title);
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, " menuName[%d]: %s", i, menuName[i]);
        }

        memset(dispBuff, 0, sizeof(dispBuff));
        sprintf(dispBuff, "%s[%d/%d]", title, curPage + 1, maxPage + 1);
        ShowUiMenuPackY(dispBuff, menuName, curShowSize, LINE_INDEX_INVALID);
        ret = UIMenuSelect(timeout);
        if (UI_INPUT_TIMEOUT == ret || UI_INPUT_CANCEL == ret) {
            return ret;
        } else if (UI_INPUT_UP == ret) {
            (curPage > 0) ? (curPage--) : (curPage = maxPage);
            continue;
        } else if (UI_INPUT_DOWN == ret) {
            (curPage < maxPage) ? (curPage++) : (curPage = 0);
            continue;
        } else if (ret < 1 || ret > curShowSize) {
            continue;
        }

        selectInx = curPage * PAGE_MAX_SHOW_MENU_COUNT + ret - 1;
        if (menuList[selectInx].MenuCall != NULL) {
            menuList[selectInx].MenuCall(menuList[selectInx].para);
        } else {  // Added by Moslehi to handle null function
            ret = selectInx;
            break;
        }
    }
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�
// ���ܣ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UISelectThemeColor(int themeColor) {
    ST_COLOR_PARAM themePara = {0};
    short ret = TY_OK;

    ret = GetColorParam(&themePara, sizeof(themePara));
    if (ret != TY_OK) {
        return TY_ERR;
    }

    switch (themeColor) {
        case THEME_COLOR_BLUE:
            themePara.mainForeColor = BACK565_BLUE;
            themePara.menu1BackColor = BACK565_BLUE;
            themePara.tipsForeColor = BACK565_BLUE;
            break;
        case THEME_COLOR_ORANGE:
            themePara.mainForeColor = BACK565_ORANGE;
            themePara.menu1BackColor = BACK565_ORANGE;
            themePara.tipsForeColor = BACK565_ORANGE;
            break;
        case THEME_COLOR_RED:
            themePara.mainForeColor = BACK565_RED;
            themePara.menu1BackColor = BACK565_RED;
            themePara.tipsForeColor = BACK565_RED;
            break;
        default:
            return TY_ERR;
            break;
    }

    ret = SetColorParam(&themePara, sizeof(themePara));
    UiRefreshNow();

    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�CreatButtonOptions
// ���ܣ��ڵ�ǰҳ�����ײ�������ťѡ��
// ������left,���½Ǵ���һ����ťѡ��
//       right,���½Ǵ���һ����ťѡ��
// ���أ��ɹ�����0,ʧ�ܷ���<0
// ˵��������Ҫ���Դ������ΪNULL
//-----------------------------------------------------------------------------
short CreatButtonOptions(stWiFiButtonOptions *left, stWiFiButtonOptions *right) {
    const unsigned int bufSize = 0x4000;
    unsigned short *buf = NULL;
    WIDGET_TEXT text = {0};

    DRAW_DEFAULT();

    buf = (unsigned short *)Lib_malloc(bufSize);
    if (buf == NULL) {
        return TYERR_OUT_OF_MEMORY;
    }

    text.w = 50;
    text.h = LINE_HEIGTH - 4;
    text.FontTextEn = FONT_10X20;
    text.FontTextCn = FONT_20X20;
    text.Align = ALIGN_M;

    if (left != NULL) {
        if (left->ButtonName != NULL) {
            text.ForegroundColorText = left->ButtonForeColor;
            text.BackgroundColorText = left->ButtonBackColor;
            text.pText = (unsigned char *)left->ButtonName;
            text.TextLen = strlen((const char *)text.pText);
            Lib_LcdCreatText(&text, buf, bufSize);
            Lib_LcdDispMemcpy(buf, 10, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, text.w, text.h);
        }

        if (left->OptionName != NULL) {
            text.ForegroundColorText = left->OptForeColor;
            text.BackgroundColorText = left->OptBackColor;
            text.pText = (unsigned char *)left->OptionName;
            text.TextLen = strlen((const char *)text.pText);
            Lib_LcdCreatText(&text, buf, bufSize);
            Lib_LcdDispMemcpy(buf, 60, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, text.w, text.h);
        }
    }

    if (right != NULL) {
        if (right->ButtonName != NULL) {
            text.ForegroundColorText = right->ButtonForeColor;
            text.BackgroundColorText = right->ButtonBackColor;
            text.pText = (unsigned char *)right->ButtonName;
            text.TextLen = strlen((const char *)text.pText);
            Lib_LcdCreatText(&text, buf, bufSize);
            Lib_LcdDispMemcpy(buf, 210, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, text.w, text.h);
        }

        if (right->OptionName != NULL) {
            text.ForegroundColorText = right->OptForeColor;
            text.BackgroundColorText = right->OptBackColor;
            text.pText = (unsigned char *)right->OptionName;
            text.TextLen = strlen((const char *)text.pText);
            Lib_LcdCreatText(&text, buf, bufSize);
            Lib_LcdDispMemcpy(buf, 260, BAR_HEIGTH + LINE_HEIGTH * 6 + 2, text.w, text.h);
        }
    }

    if (buf != NULL) {
        Lib_free(buf);
    }

    Lib_LcdRefresh();

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UITextAlignEx
// ���ܣ������ַ�������ʾָ������
// ������ulEncoding : �ַ����� �ɲο�ö�ٶ��� E_CHARACTER_ENCODING_COLLECTION
//       ucAlignMode: ���뷽ʽ
//       ucY        : Y������ʾ����
//       ucMode     : ��ʾ��ʽ��ʽ
//       pText      : ��ʾ����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void UITextAlignEx(unsigned long ulEncoding, unsigned char ucAlignMode, unsigned short ucY, unsigned char ucMode, const char *pText) {
    unsigned long ulOldEncodingType, ulLen;

    ulLen = sizeof(unsigned long);
    Lib_GetInfo(E_CHARACTER_ENCODING_TYPE, &ulOldEncodingType, &ulLen);

    Lib_SetInfo(E_CHARACTER_ENCODING_TYPE, &ulEncoding, sizeof(unsigned long));
    UITextAlign(ucAlignMode, ucY, ucMode, pText);
    Lib_SetInfo(E_CHARACTER_ENCODING_TYPE, &ulOldEncodingType, sizeof(unsigned long));
}
//------------------------------------------------------------------------------------------------------
