#ifndef _TEXTWIDGET_H
#define _TEXTWIDGET_H

#include <string.h>

#include "Coordinate.h"
#include "LibLcd.h"
#include "LibString.h"

typedef WIDGET_TEXT TextWidget;

TextWidget* textWidget_reset(TextWidget* thisTextWidget);
void textWidget_setText(TextWidget* thisTextWidget, uint8_t* string);
uint8_t textWidget_getText(TextWidget* thisTextWidget);
void textWidget_setXCoordinate(TextWidget* thisTextWidget, uint16_t xCoordinate);
uint16_t textWidget_getXCoordinate(TextWidget* thisTextWidget);
void textWidget_setYCoordinate(TextWidget* thisTextWidget, uint16_t yCoordinate);
uint16_t textWidget_getYCoordinate(TextWidget* thisTextWidget);
void textWidget_setCoordinate(TextWidget* thisTextWidget, Coordinate* coordinate);
void textWidget_setTextWidth(TextWidget* thisTextWidget, uint16_t textWidth);
uint16_t textWidget_getTextWidth(TextWidget* thisTextWidget);
void textWidget_setTextHeight(TextWidget* thisTextWidget, uint16_t textHeight);
uint16_t textWidget_getTextHeight(TextWidget* thisTextWidget);
void textWidget_setTextAlign(TextWidget* thisTextWidget, uint16_t textAligh);
uint16_t textWidget_getTextAlign(TextWidget* thisTextWidget);
void textWidget_setTextFontEnglish(TextWidget* thisTextWidget, uint16_t textFontEnglish);
uint16_t textWidget_getTextFontEnglish(TextWidget* thisTextWidget);
void textWidget_setTextFontChineese(TextWidget* thisTextWidget, uint16_t textFontChineese);
uint16_t textWidget_getTextFontChineese(TextWidget* thisTextWidget);
void textWidget_setForegroundColorText(TextWidget* thisTextWidget, uint16_t foregroundColorText);
uint16_t textWidget_getForegroundColorText(TextWidget* thisTextWidget);
void textWidget_setBackgroundColorText(TextWidget* thisTextWidget, uint16_t backgroundColorText);
uint16_t textWidget_getBackgroundColorText(TextWidget* thisTextWidget);
TextWidget* textWidget_textWidget(TextWidget* thisTextWidget, uint8_t* string, Coordinate* coordinate, uint16_t textWidth, uint16_t textHeight, uint16_t textAlign, uint16_t textFontEnglish, uint16_t textFontChineese, uint16_t foregroundColorText, uint16_t backgroundColorText);

#endif