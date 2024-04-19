#ifndef _PRINTER_H
#define _PRINTER_H


#include <LibPrint.h>

#include <stdint.h>
#include <stdbool.h>
#include "Transaction.h"
#include "Print.h"
#include "PrinterFont.h"
#include "libInt8.h"

#define PRINTER_MAXIMUM_BUFFER_LENGHT   ((DEBUG_BUFFER_LENGTH / 14)+38)//1500

#define PRINTER_ALIGN_TO_LEFT  0x00
#define PRINTER_ALIGN_TO_CENTER  0x01
#define PRINTER_ALIGN_TO_RIGHT  0x02
#define PRINTER_ALIGN_TO_JUSTIFIED  0x03

#define PRINTER_PAPER_STATUS_RAN_OUT_OF_PAPER TYERR_TPH_NO_PAPER



int32_t printer_restoreDefaultSetting();
void printer_setColumnSpace(uint8_t spaces);
int32_t printer_printString(uint8_t *string, ...);
int32_t printer_printStringWithAlign(uint8_t align, bool inverted, uint8_t *string, ...);
bool printer_printFormattedString(PrinterFont *printerFont, uint8_t align, bool inverted, uint8_t *formattedString) ;
int32_t printer_printBitMap(uint8_t *logo);
int32_t printer_open() ;
int32_t printer_close();
bool printer_hasPaper();
int32_t printer_getPaperStatus();
void printer_setPrintDensity(uint8_t grade);
int32_t print_electronicSignature(uint8_t tochScreenSignature);
int32_t printer_printBitMapFromLocation(uint16_t startPosition, uint8_t *logo);
int32_t printeer_printBarcodeOrQrCode(uint16_t startingCoordinate, uint8_t *buffer, uint16_t widthOfBarcodeSizeOfQRCode, uint16_t heightOfBarcodeOfQRCod, uint8_t *logo);
int32_t printer_getStringWidthBasedOnCurrentPrinterFont(const uint8_t *const string, const PrinterFont *const printerFont);




#endif