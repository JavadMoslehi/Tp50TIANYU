#ifndef _PRINTERFONT_H
#define _PRINTERFONT_H

#include <stdbool.h>
#include <stdint.h>

#include "Common.h"
#include "LibPrint.h"
#include "Print.h"
#include "SystemLanguage.h"

typedef struct {
    uint8_t asciiCharacterHeigth;
    struct {
        uint8_t horizental;
        uint8_t vertical;
    } magnification;
} PrinterFont;

void printerFont_setCharacterHeigth(PrinterFont* const __this__, uint8_t asciiCharacterHeigth);
uint8_t printerFont_getCharacterHeigth(const PrinterFont* const __this__);
void printerFont_setHorizentalMagnification(PrinterFont* const __this__, uint8_t horizentalMagnification);
uint8_t printerFont_getHorizentalMagnification(const PrinterFont* const __this__);
void printerFont_setVerticalMagnification(PrinterFont* const __this__, uint8_t verticalMagnification);
uint8_t printerFont_getVerticalMagnification(const PrinterFont* const __this__);
PrinterFont* const printerFont_printerFont(PrinterFont* const __this__, uint8_t asciiCharacterHeigth, uint8_t horizentalMagnification, uint8_t verticalMagnification);
bool printerFont_write(PrinterFont* __this__);
bool printerFont_read(PrinterFont* __this__);


#endif