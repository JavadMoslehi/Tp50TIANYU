#include "Lcd.h"

//=============================================================================================================================================================================================
LcdSetting *lcdSetting_lcdSetting(LcdSetting *lcdSetting, uint16_t width, uint16_t height, uint16_t font, uint16_t forecolor, uint16_t backcolor) {
    if (lcdSetting) {
        memset(lcdSetting, 0, sizeof(LcdSetting));
        lcdSetting->width = width;
        lcdSetting->height = height;
        lcdSetting->font = font;
        lcdSetting->forecolor = forecolor;
        lcdSetting->backcolor = backcolor;
    }
    return lcdSetting;
}
LcdSetting *lcdSetting_readSetting(LcdSetting *lcdSetting) {
    if (lcdSetting) {
        Lib_LcdParaGet(&lcdSetting->width, &lcdSetting->height, &lcdSetting->font, &lcdSetting->forecolor, &lcdSetting->backcolor);
    }

    return lcdSetting;
}
void lcdSetting_writeSetting(LcdSetting *lcdSetting) {
    if (lcdSetting) {
        Lib_LcdParaSet(lcdSetting->width, lcdSetting->height, lcdSetting->font, lcdSetting->forecolor, lcdSetting->backcolor);
    }
    return lcdSetting;
}
//=============================================================================================================================================================================================
void lcd_clear() {
    Lib_LcdClrScreen();
}

void lcd_clearArea(Coordinate *startCoordinate, uint16_t width, uint16_t height) {
    if (lcd_isValidCoordinate(startCoordinate) && lcd_isValidWidth(width) && lcd_isValidHeight(height)) {
        Lib_LcdClrfRect(coordinate_getXCoordinate(startCoordinate), coordinate_getYCoordinate(startCoordinate), width, height);
    }
}
void lcd_setBright(uint8_t level) {
    if (1 <= level && level <= 8) {
        Lib_LcdSetBrightLevel(level);
    }
}

void lcd_refresh() {
    Lib_LcdRefresh();
}
int32_t lcd_refreshArea(uint16_t *buffer, Coordinate *coordinate, uint16_t width, uint16_t height) {
    int32_t result = -1;
    if (buffer && coordinate_isValid(coordinate) && coordinate_isValidWidth(width) && coordinate_isValidHeight(height)) {
        result = Lib_LcdDispMemcpy(buffer, coordinate_getXCoordinate(coordinate), coordinate_getYCoordinate(coordinate), width, height);
    }
    return result;
}
void lcd_showIcon(uint16_t iconIndex, Coordinate *coordinate, uint16_t iconForegroundColor, uint16_t iconBackgroundColor) {
    if (lcd_isValidCoordinate(coordinate)) {
        Lib_LcdDispIcon(iconIndex, coordinate_getXCoordinate(coordinate), coordinate_getYCoordinate(coordinate), iconForegroundColor, iconBackgroundColor);
    }
}
int32_t lcd_createText(uint16_t *outputText, uint32_t outputTextLength, TextWidget *inputTextWidget) {
    return Lib_LcdCreatText(inputTextWidget, outputText, outputTextLength);
}
int32_t lcd_createMenu(uint16_t outputBuffer, uint32_t outputBufferLength, WIDGET_MENU *inputWidgetMenu) {
    return Lib_LcdCreatMenu(inputWidgetMenu, outputBuffer, outputBufferLength);
}

int32_t lcd_setBackgorundColor(uint16_t backgroundColor, Coordinate *startCoordinate, uint16_t width, uint16_t height) {
    int32_t result = -1;
    if (lcd_isValidCoordinate(startCoordinate) && lcd_isValidWidth(width) && lcd_isValidHeight(height)) {
        result = Lib_LcdDrowArea(backgroundColor, coordinate_getXCoordinate(startCoordinate), coordinate_getYCoordinate(startCoordinate), width, height);
    }
    return result;
}
int32_t lcd_getStringWidthBasedOnFont(uint8_t *string) {
    int32_t stringWidthBasedOnFont = 0;
    if (string_hasContent(string)) {
    LcdSetting lcdSetting ;
    lcdSetting_readSetting(&lcdSetting);
     stringWidthBasedOnFont = Lib_LcdGetTextWidth(string, string_length(string), lcdSetting.font);
    }
    return stringWidthBasedOnFont;
}
int32_t lcd_convertDisplayFormat(uint16_t *convertedOutput, uint16_t *convertedOutputWidth, uint16_t *convertedOutputheight, uint8_t *path) {
    int32_t result = -1;
    if (string_hasContent(path) && convertedOutput && convertedOutputWidth && convertedOutputheight) {
        result = Lib_LcdCreatBmp(path, convertedOutput, convertedOutputWidth, convertedOutputheight);
    }
    return result;
}


//=============================================================================================================================================================================================
// void lcd_formatStringForFieldValue(uint8_t *outputstring, size_t outputstringTotalCapacity, uint8_t *field, uint8_t *value) {
//    
//  
//
//     //string_formatStringForTitleValue()
//     //
//     //
//     //     if (!outputString || ((int64_t)outputStringTotalCapacity <= 0) || string_isEmpty(titleString) ||string_isEmpty(middleString)|| string_isEmpty(valueString)) {
//     //     return outputString ? outputString : NULL;
//     // }
//     // //=====================================================================================================================================================================
//     // size_t titleStringLength = string_length(titleString);
//     // size_t valueStringLength = string_length(valueString);

//     // size_t middleStringLength = string_length(middleString);
//     // //=====================================================================================================================================================================

//     // //=====================================================================================================================================================================
//     // strcpy(outputString, titleString);
//     // while (titleStringLength + valueStringLength + middleStringLength < outputStringTotalCapacity) {
//     //     strcat(outputString, middleString);
//     //     titleStringLength += middleStringLength;
//     // }
//     // strcat(outputString, valueString);
//     // return outputString;







//     if (Lib_LcdGetTextWidth((unsigned char *)pText, len, font) <= LCD_W) {
//         return;
//     }
// }
