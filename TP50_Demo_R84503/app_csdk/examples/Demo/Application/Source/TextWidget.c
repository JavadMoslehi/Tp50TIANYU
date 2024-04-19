#include "TextWidget.h"


TextWidget* textWidget_reset(TextWidget* thisTextWidget) {
    memset(thisTextWidget, 0, sizeof(TextWidget));
}
void textWidget_setText(TextWidget* thisTextWidget, uint8_t* string) {
    if (thisTextWidget && string_hasContent(string)) {
        thisTextWidget->pText = string;
        thisTextWidget->TextLen = string_length(string);
    }
}
uint8_t textWidget_getText(TextWidget* thisTextWidget) {
    if (!thisTextWidget) {
        return NULL;
    }
    return thisTextWidget->pText;
}
void textWidget_setXCoordinate(TextWidget* thisTextWidget, uint16_t xCoordinate) {
    if (thisTextWidget && coordinate_isValidX(xCoordinate)) {
        thisTextWidget->x = xCoordinate;
    }
}
uint16_t textWidget_getXCoordinate(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->x;
    }
    return 0;
}
void textWidget_setYCoordinate(TextWidget* thisTextWidget, uint16_t yCoordinate) {
    if (thisTextWidget && coordinate_isValidY(yCoordinate)) {
        thisTextWidget->y = yCoordinate;
    }
}
uint16_t textWidget_getYCoordinate(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->y;
    }
    return 0;
}
void textWidget_setCoordinate(TextWidget* thisTextWidget, Coordinate* coordinate) {
    if (thisTextWidget && coordinate_isValid(coordinate)) {
        thisTextWidget->x = coordinate_getXCoordinate(coordinate);
        thisTextWidget->y = coordinate_getYCoordinate(coordinate);
    }
}
void textWidget_setTextWidth(TextWidget* thisTextWidget, uint16_t textWidth) {
    if (thisTextWidget && coordinate_isValidWidth(textWidth)) {
        thisTextWidget->w = textWidth;
    }
}
uint16_t textWidget_getTextWidth(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->w;
    }
    return 0;
}
void textWidget_setTextHeight(TextWidget* thisTextWidget, uint16_t textHeight) {
    if (thisTextWidget && coordinate_isValidHeight(textHeight)) {
        thisTextWidget->h = textHeight;
    }
}
uint16_t textWidget_getTextHeight(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->h;
    }
    return 0;
}
void textWidget_setTextAlign(TextWidget* thisTextWidget, uint16_t textAligh) {
    if (thisTextWidget) {
        switch (textAligh) {
            case ALIGN_L:
            case ALIGN_M:
            case ALIGN_R:
            case ALIGN_J:
                thisTextWidget->Align = textAligh;
                break;
            default:
                break;
        }
    }
}
uint16_t textWidget_getTextAlign(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->Align;
    }
    return 0;
}
void textWidget_setTextFontEnglish(TextWidget* thisTextWidget, uint16_t textFontEnglish) {
    if (thisTextWidget) {
        switch (textFontEnglish) {
            case FONT_6X12:
            case FONT_12X12:
            case FONT_8X16:
            case FONT_16X16:
            case FONT_9X18:
            case FONT_18X18:
            case FONT_10X20:
            case FONT_20X20:
            case FONT_12X24:
            case FONT_24X24:
            case FONT_24X48:
            case FONT_28X56:
            case FONT_56X56:
                thisTextWidget->FontTextEn = textFontEnglish;
                break;
            default:
                thisTextWidget->FontTextEn = DEFAULT_EN;
                break;
        }
    }
}
uint16_t textWidget_getTextFontEnglish(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->FontTextEn;
    }
    return 0;
}
void textWidget_setTextFontChineese(TextWidget* thisTextWidget, uint16_t textFontChineese) {
    if (thisTextWidget) {
        switch (textFontChineese) {
            case FONT_6X12:
            case FONT_12X12:
            case FONT_8X16:
            case FONT_16X16:
            case FONT_9X18:
            case FONT_18X18:
            case FONT_10X20:
            case FONT_20X20:
            case FONT_12X24:
            case FONT_24X24:
            case FONT_24X48:
            case FONT_28X56:
            case FONT_56X56:
                thisTextWidget->FontTextEn = textFontChineese;
                break;
            default:
                thisTextWidget->FontTextEn = DEFAULT_CN;
                break;
        }
    }
}
uint16_t textWidget_getTextFontChineese(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->FontTextEn;
    }
    return 0;
}
void textWidget_setForegroundColorText(TextWidget* thisTextWidget, uint16_t foregroundColorText) {
    if (thisTextWidget) {
        thisTextWidget->ForegroundColorText = foregroundColorText;
    }
}
uint16_t textWidget_getForegroundColorText(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->ForegroundColorText;
    }
    return 0;
}
void textWidget_setBackgroundColorText(TextWidget* thisTextWidget, uint16_t backgroundColorText) {
    if (thisTextWidget) {
        thisTextWidget->BackgroundColorText = backgroundColorText;
    }
}
uint16_t textWidget_getBackgroundColorText(TextWidget* thisTextWidget) {
    if (thisTextWidget) {
        return thisTextWidget->BackgroundColorText;
    }
    return 0;
}
TextWidget* textWidget_textWidget(TextWidget* thisTextWidget, uint8_t* string, Coordinate* coordinate, uint16_t textWidth, uint16_t textHeight, uint16_t textAlign, uint16_t textFontEnglish, uint16_t textFontChineese, uint16_t foregroundColorText, uint16_t backgroundColorText) {
    textWidget_reset(thisTextWidget);
    textWidget_setText(thisTextWidget, string);
    textWidget_setCoordinate(thisTextWidget, coordinate);
    textWidget_setTextWidth(thisTextWidget, textWidth);
    textWidget_setTextHeight(thisTextWidget, textHeight);
    textWidget_setTextAlign(thisTextWidget, textAlign);
    textWidget_setTextFontEnglish(thisTextWidget, textFontEnglish);
    textWidget_setTextFontChineese(thisTextWidget, textFontChineese);
    textWidget_setForegroundColorText(thisTextWidget, foregroundColorText);
    textWidget_setBackgroundColorText(thisTextWidget, backgroundColorText);
    return thisTextWidget;
}
