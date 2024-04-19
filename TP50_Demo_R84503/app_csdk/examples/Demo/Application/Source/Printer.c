#include "Printer.h"

int32_t printer_restoreDefaultSetting() {
    return Lib_PrnParaDefaultInit();
}

void printer_setColumnSpace(uint8_t spaces) {
    if (1 <= spaces && spaces <= 16) {
    } else {
        spaces = 4;
    }
    Lib_PrnSetSpace(spaces);
}

int32_t printer_printString(uint8_t *string, ...) {
    char formattedString[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    {
        va_list args;
        va_start(args, string);
        vsprintf(formattedString, string, args);
        va_end(args);
    }
    if (string_hasContent(formattedString)) {
        return Lib_PrnStr(formattedString);
    }
    return -1;
}

int32_t printer_printStringWithAlign(uint8_t align, bool inverted, uint8_t *string, ...) {
    char formattedString[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    {
        va_list args;
        va_start(args, string);
        vsprintf(formattedString, string, args);
        va_end(args);
    }
    if (string_hasContent(formattedString)) {
        uint8_t mode = 0;
        inverted ? uint8_t_setHighNibble(&mode, 0x1) : uint8_t_setHighNibble(&mode, 0x0);
        uint8_t_setLowNibble(&mode, align);
        return Lib_PrnStrEx(mode, formattedString, string_length(formattedString));
    }
    return -1;
}
// must be handled exception
//  bool printer_printFormattedString(PrinterFont *printerFont, uint8_t align, bool inverted, uint8_t *formattedString) {
//      if (printerFont) {
//          printerFont_write(printerFont);
//      }
//      int32_t result = printer_printStringWithAlign(align, inverted, formattedString);
//      return (result == TY_OK);
//  }
int32_t printer_printBitMap(uint8_t *logo) {
    return Lib_PrnBmp(logo);
}
int32_t printer_open() {
    return Lib_PrnOpen();
}
int32_t printer_close() {
    return Lib_PrnClose();
}
bool printer_hasPaper() {
    return (Lib_PrnCheckStatus() == TY_OK);
}
int32_t printer_getPaperStatus() {
    return Lib_PrnCheckStatus();
}
void printer_setPrintDensity(uint8_t grade) {
    if (grade < 1) {
        grade = 1;
    }
    if (grade > 5) {
        grade = 5;
    }
    Lib_PrnSetGrade(grade);
}
int32_t print_electronicSignature(uint8_t tochScreenSignature) {
    // the print data is returned from the Lib_TsGetESignData interface；
    return Lib_PrnEsig(tochScreenSignature);
}
int32_t printer_printBitMapFromLocation(uint16_t startPosition, uint8_t *logo) {
    return Lib_PrnBmpEx(startPosition, logo);
}
int32_t printeer_printBarcodeOrQrCode(uint16_t startingCoordinate, uint8_t *buffer, uint16_t widthOfBarcodeSizeOfQRCode, uint16_t heightOfBarcodeOfQRCod, uint8_t *logo) {
    return Lib_PrnXCode(startingCoordinate, buffer, widthOfBarcodeSizeOfQRCode, heightOfBarcodeOfQRCod, logo);
}
int32_t printer_getStringWidthBasedOnCurrentPrinterFont(const uint8_t *const string, const PrinterFont *const printerFont) {
    return Lib_PrnGetStrWidth(string, string_length(string), printerFont_getCharacterHeigth(printerFont), printerFont_getHorizentalMagnification(printerFont));
}
