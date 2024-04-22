//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������MessageBox.c
// ����˵������Ϣ��ʾ����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "MessageBox.h"

#include "Common.h"
#include "Key.h"

//-----------------------------------------------------------------------------
// ���ƣ�MessageBox
// ���ܣ���Ϣ��ʾ��
// ��������Σ� pcDisp    ��Ϣ����ʾ���ݣ�����ʾ���У���"\n"����
//       ��Σ� uiType       ��Ϣ�����ͣ��磺���뷽ʽ | �ַ���ɫ | ��Ϣ������ | ��Ӧ����
//                                          ���뷽ʽ��MB_LEFT���󣩡�MB_RIGHT���ң���MB_CENTER���У�
//                                          �ַ���ɫ��MB_COLOR_RED���죩��MB_COLOR_GREEN���̣���MB_COLOR_BLUE������
//                                          ��Ϣ�����ͣ�MB_ICONERROR������򣩡�MB_ICONQUESTION�����ʿ򣩡�MB_ICONINFORMATION����Ϣ��
//                                          ��Ӧ������MB_ANYKEY�����������MB_YESNO��ȷ�ϼ� �� ȡ������
//       ��Σ� iTimeDly     ��Ϣ����ʾʱ�䣬��λ����
// ���أ����ذ�����ֵ �� ��ʱ
//-----------------------------------------------------------------------------
int32_t MessageBox(uint8_t *pcDisp, uint32_t uiType, int32_t iTimeDly) {
    uint8_t acBuffer[3][40] = {0};
    uint8_t acBuffer5[80];
    uint8_t ucBufferLen;
    //  unsigned short usX = 0;
    uint8_t ucY = 0;
    int16_t sRC;
    uint8_t ucBegin = 0;
    uint8_t ucEnd = 0;
    uint8_t uc = 0;
    uint8_t pDispBuf[100];

    uint16_t usForeColor;

    memset(acBuffer, 0, sizeof(acBuffer));
    // ���У��������
    while (pcDisp[ucEnd] != 0 && uc < 3) {
        // �ԡ�\n��=10��Ϊ���м��
        if (pcDisp[ucEnd] == 10) {
            ucBufferLen = ucEnd - ucBegin;
            if (Lib_LcdGetTextWidth((uint8_t *)pcDisp + ucBegin, ucBufferLen, FONT_10X20) > LCD_W) {
                // һ���ַ�����LCD_LINE_CHAR_ML���ͷ���
                ucBufferLen = LCD_LINE_CHAR_ML;
                iSplitStr(pcDisp + ucBegin, ucBufferLen, acBuffer[uc], acBuffer5);
                memcpy(acBuffer[uc] + LCD_LINE_CHAR_ML - 3, "...", 3);
            } else {
                iSplitStr(pcDisp + ucBegin, ucBufferLen, acBuffer[uc], acBuffer5);
            }
            ucBegin = ucEnd + 1;
            ;
            uc++;
        }
        ucEnd++;
    }
    ucEnd = strlen(pcDisp);
    if (ucEnd > ucBegin) {
        ucBufferLen = ucEnd - ucBegin;
        if (Lib_LcdGetTextWidth((uint8_t *)pcDisp + ucBegin, ucBufferLen, FONT_10X20) > LCD_W) {
            // һ���ַ�����LCD_LINE_CHAR_ML���ͷ���
            ucBufferLen = LCD_LINE_CHAR_ML - 3;
            iSplitStr(pcDisp + ucBegin, ucBufferLen, acBuffer[uc], acBuffer5);
            memcpy(acBuffer[uc] + LCD_LINE_CHAR_ML - 3, "...", 3);
        } else {
            iSplitStr(pcDisp + ucBegin, ucBufferLen, acBuffer[uc], acBuffer5);
        }
        uc++;
    }

    if ((uiType & MB_COLOR_RED) == MB_COLOR_RED) {
        usForeColor = RGB565_RED;
        Lib_LcdParaSet(LCD_W, BAR_HEIGTH, FONT_10X20, usForeColor, DEFAULT_BACK_COLOR);
    } else if ((uiType & MB_COLOR_GREEN) == MB_COLOR_GREEN) {
        usForeColor = BACK565_GREEN;
        Lib_LcdParaSet(LCD_W, BAR_HEIGTH, FONT_10X20, usForeColor, DEFAULT_BACK_COLOR);
    } else if ((uiType & MB_COLOR_BLUE) == MB_COLOR_BLUE) {
        usForeColor = DEFAULT_FORG_COLOR;
        Lib_LcdParaSet(LCD_W, BAR_HEIGTH, FONT_10X20, usForeColor, DEFAULT_BACK_COLOR);
    } else if ((uiType & MB_COLOR_YELLOW) == MB_COLOR_YELLOW) {
        usForeColor = BACK565_YELLOW;
        Lib_LcdParaSet(LCD_W, BAR_HEIGTH, FONT_10X20, usForeColor, DEFAULT_BACK_COLOR);
    }

    // �����ʾ����

    if ((uiType & MB_TITLE) == MB_TITLE) {
        Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH, LCD_W, LCD_H - BAR_HEIGTH - LINE_HEIGTH);
    } else {
        Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH, LCD_W, LCD_H - BAR_HEIGTH);
        WIDGET_RECT stWidgetRect;

        memset((uint8_t *)&stWidgetRect, 0, sizeof(WIDGET_RECT));

        stWidgetRect.m_usBackgroundColor = RGB565_WHITE;
        stWidgetRect.m_usAlignMode = ALIGN_M;
        stWidgetRect.m_usRefreshSw = 0;
        stWidgetRect.m_usTransparent = 1;
        stWidgetRect.m_usX = 0xFFFF;
        stWidgetRect.m_usY = 40;
        if ((uiType & MB_COLOR_RED) == MB_COLOR_RED) {
            Lib_LcdShowBmp("img_error_100.bmp", &stWidgetRect);
        } else if ((uiType & MB_COLOR_GREEN) == MB_COLOR_GREEN) {
            Lib_LcdShowBmp("img_success_100.bmp", &stWidgetRect);
        } else if ((uiType & MB_COLOR_BLUE) == MB_COLOR_BLUE) {
            Lib_LcdShowBmp("img_warning_100.bmp", &stWidgetRect);

        } else if ((uiType & MB_COLOR_YELLOW) == MB_COLOR_YELLOW) {
            Lib_LcdShowBmp("img_waitting_100.bmp", &stWidgetRect);
        }
    }

    while (ucY < uc) {
        ucBufferLen = strlen(acBuffer[ucY]);
        if (ucBufferLen == 0) {
            ucY++;
            continue;
        }

        // ���ݶ��뷽ʽ��������ʾ����
        if ((uiType & MB_RIGHT) == MB_RIGHT) {
            UITextAlign(ALIGN_R, ucY + 4, DISP_MODE_NORMAL, acBuffer[ucY]);
        } else if ((uiType & MB_CENTER) == MB_CENTER) {
            UITextAlign(ALIGN_M, ucY + 4, DISP_MODE_NORMAL, acBuffer[ucY]);
        } else {
            UITextAlign(ALIGN_L, ucY + 4, DISP_MODE_NORMAL, acBuffer[ucY]);
        }

        ucY++;
    }

    // ��ԭ��ɫ
    if ((uiType & (MB_COLOR_RED | MB_COLOR_GREEN | MB_COLOR_BLUE | MB_COLOR_YELLOW)) != 0) {
        // ��ʾ�����Ҫ�޸Ļ���
        Lib_LcdParaSet(LCD_W, BAR_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
    }

    // ��ʾȡ�� �� ȷ�� ��
    if ((uiType & MB_YESNO) == MB_YESNO) {
        // const int8_t KEY_UNDO_STR[] = "NO";
        // const int8_t KEY_ENTER_STR[] = "YES";
        const uint8_t *KEY_UNDO_STR = STRING_RESOURCE_NO;
        const uint8_t *KEY_ENTER_STR = STRING_RESOURCE_YES;
        uint32_t Bufsize = 0x4000;
        uint16_t *pBuf = (uint16_t *)Lib_malloc(Bufsize);
        if (pBuf == NULL) {
            return TYERR_OUT_OF_MEMORY;
        }

        WIDGET_TEXT Text = {0};

        Text.w = 50;
        Text.h = LINE_HEIGTH - 6;
        Text.FontTextEn = FONT_10X20;
        Text.FontTextCn = FONT_20X20;
        Text.Align = ALIGN_M;
        Text.x = 12;
        Text.y = BAR_HEIGTH + LINE_HEIGTH * 6 + 2;

        Text.ForegroundColorText = RGB565_WHITE;
        Text.BackgroundColorText = BACK565_RED;
        Text.pText = (unsigned char *)KEY_UNDO_STR;
        Text.TextLen = strlen((const char *)Text.pText);
        Lib_LcdCreatText(&Text, pBuf, Bufsize);
        Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);
        Lib_LcdDrowArea(BACK565_RED, Text.x, Text.y, Text.w, 2);

        Text.x = LCD_W - 50 - 12;
        Text.y = BAR_HEIGTH + LINE_HEIGTH * 6 + 2;
        Text.ForegroundColorText = RGB565_WHITE;
        Text.BackgroundColorText = BACK565_GREEN;
        Text.pText = (unsigned char *)KEY_ENTER_STR;
        Text.TextLen = strlen((const char *)Text.pText);
        Lib_LcdCreatText(&Text, pBuf, Bufsize);
        Lib_LcdDispMemcpy(pBuf, Text.x, Text.y, Text.w, Text.h);
        Lib_LcdDrowArea(BACK565_GREEN, Text.x, Text.y, Text.w, 2);

        if (pBuf) {
            Lib_free(pBuf);
        }
        // UITextAlign(ALIGN_M, 6, DISP_MODE_NORMAL, "[ȡ��]                     [ȷ��]");
    }

    Lib_LcdRefresh();

    if (iTimeDly > 0) {
        iTimeDly /= 100;
        // Lib_LcdParaSet(LCD_W, BAR_HEIGTH, DEFAULT_CN, usForeColor, DEFAULT_BACK_COLOR);
        while (iTimeDly > 10) {
            memset(pDispBuf, 0, sizeof(pDispBuf));
            sprintf((uint8_t *)pDispBuf, (uint8_t *)"%03d", iTimeDly / 10);
            UITimeCnt(pDispBuf, 6, 1);
            // UITextAlign(ALIGN_R, 4, DISP_MODE_NORMAL, pDispBuf);
            Lib_LcdRefresh();

            sRC = UIWaitKey(100, 0);
            switch (sRC) {
                //------------------------------------------
                case UI_INPUT_ENTER:
                case UI_INPUT_CANCEL:
                    goto RESULT_CNT;
                    //------------------------------------------
                case UI_INPUT_TIMEOUT:
                    break;
                    //------------------------------------------
                default:
                    if ((uiType & MB_ANYKEY) == MB_ANYKEY) {
                        // ��������ؼ�ֵ
                        goto RESULT_CNT;
                    }
                    break;
                    //------------------------------------------
            }
            iTimeDly--;
        }
        sRC = UI_INPUT_TIMEOUT;
    RESULT_CNT:
        // Lib_LcdParaSet(LCD_W, BAR_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
        return sRC;
    } else if ((uiType & 0x0000000f) == MB_NOKEY) {
        // ���谴��
        return KB_ENTER;
    }

    return IDYES;
}
