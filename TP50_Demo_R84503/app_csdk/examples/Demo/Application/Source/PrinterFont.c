#include "PrinterFont.h"

void printerFont_setCharacterHeigth(PrinterFont* const __this__, uint8_t asciiCharacterHeigth) {
    if (__this__) {
        switch (asciiCharacterHeigth) {
            case FONT16:
            case FONT24:
                break;
            default:
                asciiCharacterHeigth = FONT16;
                break;
        }
        __this__->asciiCharacterHeigth = asciiCharacterHeigth;
    }
}
uint8_t printerFont_getCharacterHeigth(const PrinterFont* const __this__) {
    return __this__ ? __this__->asciiCharacterHeigth : 0;
}

void printerFont_setHorizentalMagnification(PrinterFont* const __this__, uint8_t horizentalMagnification) {
    if (__this__) {
        __this__->magnification.horizental = horizentalMagnification;
    }
}
uint8_t printerFont_getHorizentalMagnification(const PrinterFont* const __this__) {
    return __this__ ? __this__->magnification.horizental : 0;
}
void printerFont_setVerticalMagnification(PrinterFont* const __this__, uint8_t verticalMagnification) {
    if (__this__) {
        __this__->magnification.vertical = verticalMagnification;
    }
}
uint8_t printerFont_getVerticalMagnification(const PrinterFont* const __this__) {
    return __this__ ? __this__->magnification.vertical : 0;
}

PrinterFont* const printerFont_printerFont(PrinterFont* const __this__, uint8_t asciiCharacterHeigth, uint8_t horizentalMagnification, uint8_t verticalMagnification) {
    printerFont_setCharacterHeigth(__this__, asciiCharacterHeigth);
    printerFont_setHorizentalMagnification(__this__, horizentalMagnification);
    printerFont_setVerticalMagnification(__this__, verticalMagnification);
    return __this__;
}
bool printerFont_write(PrinterFont* __this__) {
    bool result = false;
    if (Lib_PrnSetFont(__this__->asciiCharacterHeigth, __this__->magnification.horizental, __this__->magnification.vertical) == TY_OK) {
        result = true;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PRINTER_FONT_VALUE, "printerFont_write result: %s", string_boolalpha(result));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PRINTER_FONT_VALUE, "__this__->asciiCharacterHeigth: %hhd, __this__->magnification.horizental: %hhd, __this__->magnification.vertical: %hhd", __this__->asciiCharacterHeigth, __this__->magnification.horizental, __this__->magnification.vertical);
    return result;
}
bool printerFont_read(PrinterFont* __this__) {
    bool result = false;
    if (!__this__) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PRINTER_FONT_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }
    memset(__this__, 0, sizeof(PrinterFont));
    if (Lib_PrnGetFont(&__this__->asciiCharacterHeigth, &__this__->magnification.horizental, &__this__->magnification.vertical) == TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PRINTER_FONT_VALUE, "__this__->asciiCharacterHeigth: %hhd, __this__->magnification.horizental: %hhd, __this__->magnification.vertical: %hhd", __this__->asciiCharacterHeigth, __this__->magnification.horizental, __this__->magnification.vertical);
        result = true;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PRINTER_FONT_VALUE, "printerFont_read result: %s", string_boolalpha(result));
    return result;
}
