#include "Lcd.h"
void lcd_clear() {
    Lib_LcdClrScreen();
}

void lcd_clearArea(Coordinate *startCoordinate, uint16_t width, uint16_t height) {
    if (lcd_isValidCoordinate(startCoordinate)&&lcd_isValidWidth(width)&&lcd_isValidHeight(height)) {
        Lib_LcdClrfRect(coordinate_getXCoordinate(startCoordinate), coordinate_getYCoordinate(startCoordinate), width, height);
    }
}
void lcd_setBright(uint8_t level) {
    if (1<=level&&level<=8) {
        Lib_LcdSetBrightLevel(level);
    }
}

void lcd_refresh() {
    Lib_LcdRefresh();
}
int32_t lcd_refreshArea(uint16_t* buffer, Coordinate*coordinate, uint16_t width, uint16_t height){
    int32_t result = -1;
    if (buffer && coordinate_isValid(coordinate) && coordinate_isValidWidth(width) && coordinate_isValidHeight(height)) {
        result = Lib_LcdDispMemcpy(buffer, coordinate_getXCoordinate(coordinate), coordinate_getYCoordinate(coordinate), width, height);
    }
    return result;
}
void lcd_showIcon(uint16_t iconIndex, Coordinate* coordinate, uint16_t iconForegroundColor, uint16_t iconBackgroundColor) {
    if (lcd_isValidCoordinate(coordinate)) {
        Lib_LcdDispIcon(iconIndex, coordinate_getXCoordinate(coordinate),  coordinate_getYCoordinate(coordinate), iconForegroundColor, iconBackgroundColor);
    }
}
int32_t lcd_createText(uint16_t* outputText,uint32_t outputTextLength, TextWidget *inputTextWidget ){
    return Lib_LcdCreatText(inputTextWidget, outputText, outputTextLength);
}
int32_t lcd_createMenu(uint16_t outputBuffer, uint32_t outputBufferLength, WIDGET_MENU*inputWidgetMenu){
    return Lib_LcdCreatMenu(inputWidgetMenu, outputBuffer, outputBufferLength);
}

int32_t lcd_setBackgorundColor(uint16_t backgroundColor, Coordinate*startCoordinate, uint16_t width, uint16_t height){
    int32_t result = -1;
    if (lcd_isValidCoordinate(startCoordinate)&&lcd_isValidWidth(width)&&lcd_isValidHeight(height)) {
        result= Lib_LcdDrowArea(backgroundColor, coordinate_getXCoordinate(startCoordinate), coordinate_getYCoordinate(startCoordinate), width, height);
    }
    return result;
}
int32_t lcd_getStringWidthBasedOnFont(uint8_t*string, uint16_t englishFont){
    return Lib_LcdGetTextWidth(string, string_length(string), englishFont);
}
int32_t lcd_convertDisplayFormat(uint16_t*convertedOutput,uint16_t*convertedOutputWidth, uint16_t*convertedOutputheight,uint8_t *path) {
    int32_t result = -1;
    if (string_hasContent(path) && convertedOutput && convertedOutputWidth && convertedOutputheight) {
        result = Lib_LcdCreatBmp(path, convertedOutput, convertedOutputWidth, convertedOutputheight);
    }
    return result;
}
