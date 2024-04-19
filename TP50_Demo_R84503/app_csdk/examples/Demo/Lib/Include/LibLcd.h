#ifndef __LIB_LCD_H__
#define __LIB_LCD_H__

#include <sys/_types.h>
#include <sys/_stdint.h>

#include "Ui.h"
#include "LibTypedef.h"

#define LCD_HIGH		(240)
#define LCD_WIDTH		(320)




typedef struct
{
	uint16_t w1;	//seq width
	uint16_t w2;	//text width
	uint16_t h;
	uint16_t seq;	 //序号

	uint8_t *pText;
	uint16_t TextLen;

	uint16_t FontSeq;			 //序号字体
	uint16_t FontTextEn;		 //文本英文字体
	uint16_t FontTextCn;		 //文本中文字体

	//数字序号前景色和背景色
	uint16_t ForegroundColorSeq;
	uint16_t BackgroundColorSeq;

	//文本内容前景色和背景色
	uint16_t ForegroundColorText;
	uint16_t BackgroundColorText;

	//对齐方式
	uint16_t Align;

    uint16_t x;
    uint16_t y;
    uint16_t Mode;
}WIDGET_MENU;

typedef struct
{
	uint8_t *pText;
	uint16_t TextLen;

	uint16_t w;    //text width
	uint16_t h;

	uint16_t FontTextEn;		 //文本英文字体
	uint16_t FontTextCn;		 //文本中文字体


	//文本内容前景色和背景色
	uint16_t ForegroundColorText;
	uint16_t BackgroundColorText;

	//对齐方式
	uint16_t Align;

    uint16_t x;
    uint16_t y;
    uint16_t Mode;
    uint16_t LineType;
}WIDGET_TEXT;


typedef struct RECT
{
    uint16_t m_usX;                 // X-axis starting coordinate
    uint16_t m_usY;                 // Y-axis starting coordinate

    uint16_t m_usWidth;             // width of rectangle
    uint16_t m_usHeight;            // height of rectangle

    uint16_t m_usBackgroundColor;   // fill color

    uint16_t m_usBorderColor;       // Border Color
    uint16_t m_usBorderWidth;       // Border width
    uint16_t m_usRadius;            // radius of rectangle
    uint16_t m_usGrandient;         // Gradient effect of rectangles

    uint16_t m_usTransparent;       // Transparent or not
    uint16_t  m_usRefreshSw;        // refresh or not
    uint16_t  m_usAlignMode;        // refresh or not
}WIDGET_RECT;


extern void Lib_LcdSetBrightLevel(unsigned char ucLevel);
extern void Lib_LcdClrScreen(void);
extern void Lib_LcdClrfRect(unsigned short x, unsigned short y, unsigned short w, unsigned short h);
extern void Lib_LcdRefresh(void);
extern void Lib_LcdDispIcon(unsigned short usIndex, unsigned short usX, unsigned short usY, unsigned short usForecolor, unsigned short usBackcolor);
extern int Lib_LcdCreatText(WIDGET_TEXT *pWidgetText, unsigned short *pBuf, unsigned long len);
extern int Lib_LcdCreatMenu(WIDGET_MENU *pWidgetMenu, unsigned short *pBuf, unsigned long len);
extern int Lib_LcdDispMemcpy(unsigned short *src, unsigned short x, unsigned short y, unsigned short w, unsigned short h);
extern int Lib_LcdDrowArea(unsigned short color, unsigned short x, unsigned short y, unsigned short w, unsigned short h);
extern int Lib_LcdGetTextWidth(uint8_t *pText, unsigned short TextLen, unsigned short FontTextEn);
extern int Lib_LcdCreatBmp(const char *path, unsigned short *color_buf, unsigned short *w, unsigned short *h);
extern void Lib_LcdParaSet(unsigned short w, unsigned short h, unsigned short FontTextEn, unsigned short ForegroundColorText, unsigned short BackgroundColorText);
extern void Lib_LcdParaGet(unsigned short *w, unsigned short *h, unsigned short *FontTextEn, unsigned short *ForegroundColorText, unsigned short *BackgroundColorText);
extern int Lib_LcdCreatLayer(unsigned short startX, unsigned short startY, char *pictureName);
extern void Lib_LcdCtrlLayerEn(unsigned char layerEn);
extern int Lib_LcdDispXCode(const char *pStr, unsigned short x, unsigned short y, unsigned short w, unsigned short h, const char *pucLogo);
int Lib_LcdShowBmp(const char *path, WIDGET_RECT *pWidgetRect);
int Lib_LcdDrowAreaExt(WIDGET_RECT *pWidgetRect);

#endif
