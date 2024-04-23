//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Ui.h
// ����˵����ʵ�ֽ�����ʾ��ع���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __UI_H__
#define __UI_H__
#include "LibApi.h"
#include "MenuWidget.h"
#include "ParamManage.h"

//---------------------------------------------------------------------------
// �궨��
//---------------------------------------------------------------------------

// LCD�ֱ���
#define LCD_MAX_SEG 320
#define LCD_MAX_COM 240
#define LCD_W LCD_MAX_SEG
#define LCD_H LCD_MAX_COM

#define ESIGN_WIDTH (LCD_MAX_SEG)
#define ESIGN_HEIGHT 64

#define FONT_HZ_WIDTH 24
#define FONT_ASCII_WIDTH 12
#define LCD_LINE_CHAR_ML 20  // һ����ʾ�ַ�������20 ��������ַ�
#define BAR_HEIGTH 30        // ��һ��״̬����ʾ�ĸ߶�
#define LINE_HEIGTH 30       // ÿһ����ʾ�߶�

// ���֧��������
#define MAX_COM_LINES ((LCD_H - BAR_HEIGTH) / LINE_HEIGTH)  // 7

#define TEXT_ONE_LINE 0     // ����
#define TEXT_FIRST_LINE 1   // ��һ��
#define TEXT_MIDDLE_LINE 2  // �м���
#define TEXT_LAST_LINE 3    // �����

// LCD��ʾ����
#define ALIGN_L 0
#define ALIGN_M 1
#define ALIGN_R 2
#define ALIGN_J 3

// ��ʾģʽ DISPLAY MODE, BIT SELECT
#define DISP_MODE_NORMAL 0x00
#define DISP_MODE_REVERSE 0x01
#define DISP_MODE_UNDERLINE 0x02
#define DISP_MODE_REFRESH 0x04
#define DISP_MODE_DISXOR 0x10
#define DISP_MODE_TRANSP_R 0x20

// ������ʾ��Ϣ��ʼ�����Ϊ3
#define LCD_OP_Y_S 3

#define LCD_RGB(r, g, b) (unsigned short)((((r << 8) & 0xF800) | ((g << 3) & 0x7E0) | (b >> 3)))

#define FONT_BUF_SIZE (196)
#define FONT_6X12 0x060c
#define FONT_12X12 0x0c0c
#define FONT_8X16 0x0810
#define FONT_16X16 0x1010
#define FONT_9X18 0x0912
#define FONT_18X18 0x1212
#define FONT_10X20 0x0a14
#define FONT_20X20 0x1414
#define FONT_12X24 0x0C18
#define FONT_24X24 0x1818
#define FONT_24X48 0x1830
#define FONT_28X56 0x1C38
#define FONT_56X56 0x3838

#define DEFAULT_CN (0x1414)
#define DEFAULT_EN (0x0a14)

#define DEFAULT_LIST_CN (0x0a14)
#define DEFAULT_LIST_EN (0x1414)

#define BACK565_ORANGE LCD_RGB(255, 133, 39)
#define BACK565_BLUE 0x0A33
#define BACK565_GRAY 0xef5d
#define BACK565_GREEN 0x0543
#define BACK565_YELLOW 0xf5e6
#define BACK565_RED LCD_RGB(236, 81, 81)

/* LCD color ��׼��ɫ*/
#define RGB565_WHITE 0xFFFF  // ��ɫ
#define RGB565_BLACK 0x0000  // ��ɫ
#define RGB565_GREY 0xF7DE   // ��ɫ

#define RGB565_RED 0xF800           // ��ɫ
#define RGB565_GREEN BACK565_GREEN  // 0x07E0    //��ɫ
#define RGB565_BLUE 0x001F          // ��ɫ

#define RGB565_ORANGE 0xFD20   // ��ɫ
#define RGB565_YELLOW 0xFFE0   // ��ɫ
#define RGB565_CYAN 0x7FFF     // ��ɫ
#define RGB565_MAGENTA 0xF81F  // ��ɫ

// RGB��ɫ����
#define RGB_USER_DARK_GREY LCD_RGB(153, 153, 153)
#define RGB_USER_LIGHT_GREY LCD_RGB(247, 247, 247)
#define RGB_USER_RED LCD_RGB(236, 81, 81)
#define RGB_USER_BLACK LCD_RGB(51, 51, 51)

#define DEFAULT_FORG_COLOR GetColorParamEx(MAIN_FORE_COLOR_ID)
#define DEFAULT_BACK_COLOR GetColorParamEx(MAIN_BACK_COLOR_ID)
#define FORE565_MENU1 GetColorParamEx(MENU1_FORE_COLOR_ID)
#define BACK565_MENU1 GetColorParamEx(MENU1_BACK_COLOR_ID)
#define FORE565_MENU2 GetColorParamEx(MENU2_FORE_COLOR_ID)
#define BACK565_MENU2 GetColorParamEx(MENU2_BACK_COLOR_ID)
#define TIPS_FORE_COLOR GetColorParamEx(TIPS_FORE_COLOR_ID)
#define TIPS_BACK_COLOR GetColorParamEx(TIPS_BACK_COLOR_ID)

#define DRAW_LIST()                                                                           \
    Lib_LcdDrowArea(BACK565_MENU2, 0, BAR_HEIGTH + LINE_HEIGTH * 1, LCD_W, LINE_HEIGTH);      \
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH * 2, LCD_W, LINE_HEIGTH); \
    Lib_LcdDrowArea(BACK565_MENU2, 0, BAR_HEIGTH + LINE_HEIGTH * 3, LCD_W, LINE_HEIGTH);      \
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH * 4, LCD_W, LINE_HEIGTH); \
    Lib_LcdDrowArea(BACK565_MENU2, 0, BAR_HEIGTH + LINE_HEIGTH * 5, LCD_W, LINE_HEIGTH);      \
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH + LINE_HEIGTH * 6, LCD_W, LINE_HEIGTH)

//===================================================================================================================================
#define DRAW_TITLE(X)                                                                       \
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, FONT_10X20, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR); \
    UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_TRANSP_R, X);                      \
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR)
//===================================================================================================================================
#define DRAW_DEFAULT() Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR)

#define UIClearAllScreenRam() Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, BAR_HEIGTH, LCD_W, LCD_H - BAR_HEIGTH)

#define BUFCLR(szBuf) memset(szBuf, 0, sizeof(szBuf))

#define LINE_INDEX_INVALID 0xFF  // ��Ч����

typedef int16_t (*MenuFunction)(int32_t);

typedef struct {
    char *title;             // ָ�����
    short (*MenuCall)(int);  // �˵�����
    int para;                // �˵�����
} STMenu;

typedef STMenu Menu;

//#define MENU_INIT(title, menuCall, parameter)   {.title = title, .MenuCall = menuCall, .para = parameter}
#define MENU_INIT(title, menuCall, parameter)   { title, menuCall,  parameter}

typedef enum {
    THEME_COLOR_BLUE,
    THEME_COLOR_ORANGE,
    THEME_COLOR_RED,
} EThemeColor;

typedef struct{
    char *ButtonName;
    char *OptionName;
    unsigned short ButtonForeColor;
    unsigned short ButtonBackColor;
    unsigned short OptForeColor;
    unsigned short OptBackColor;
} stWiFiButtonOptions;

//-----------------------------------------------------------------------------
// ��������
//-----------------------------------------------------------------------------
void UISetBarRefreshFlag(unsigned char flag);
void UIClearRect(unsigned short usStartX, unsigned short usStartY, unsigned short usXsize, unsigned short usYsize);
void UIDefaultComposition(int id, uint16_t *pBuf, uint16_t w, uint16_t h);
short UIMenuSelect(int iTimeout);
int UITimeCnt(unsigned char *pStr, unsigned short usY, unsigned char mode);
short UIInputSum(unsigned char ucOutXmode, unsigned char *pcOut, unsigned char *pucOutLen, int iTimeout);
int UIIpDisp(unsigned short usYLine, char *pIpStr);
short UIUnsupport(int timeout);
short UIWaitKey(int iTimeout, unsigned char ucBeepFlag);
void UILabelShopName(char *pText);
void UILabelNFC(char *pText);
unsigned char UiRefreshNow(void);
void UIShowBMP(unsigned short usX, unsigned short usY, char *name);
void UIText(unsigned short usX, unsigned short usY, unsigned char ucMode, const char *pcFmt, ...);
void UITextAlign(unsigned char ucAlignMode, unsigned short ucY, unsigned char ucMode, const char *pText);
void UIUpdataRect(unsigned short usStartX, unsigned short usStartY, unsigned short usXsize, unsigned short usYsize);
short ShowAmount(char *pcAmt, unsigned short usY, unsigned short usForeCl, unsigned short usBlackCl);
void ShowUiMenuDefault(char *pText, const char **ppcMenuInfo, unsigned char ucTotalLines);
void ShowUiMenuPackY(char *pText, char **ppcMenuInfo, unsigned char ucTotalLines, unsigned char ucHighlightIndex);
void TimeHook(unsigned char ucMode);
void LayoutPackY(int id, unsigned short *pBuf, unsigned short w, unsigned short h);
short UIInput(unsigned char ucX, unsigned char ucY, char *pcDefaultInputStr, unsigned char *pucBuff,
              unsigned char *pucLen, unsigned char ucInputMode, int iTimeout, unsigned char ucBeepFlag);
short UICreatSubMenu(int timeout, const char *const title, STMenu *menuList, unsigned short menuSize);
short UISelectThemeColor(int themeColor);
short CreatButtonOptions(stWiFiButtonOptions *left, stWiFiButtonOptions *right);
void UITextSimplify(char *const pText, unsigned char replacePosit, const char *replaceTxt);

void UIDefaultComposition_RtoL(int id, uint16_t *pBuf, uint16_t w, uint16_t h);
void UITextAlignEx(unsigned long ulEncoding, unsigned char ucAlignMode, unsigned short ucY, unsigned char ucMode, const char *pText);

#endif  //__UI_H__
