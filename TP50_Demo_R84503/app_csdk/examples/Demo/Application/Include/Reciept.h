#ifndef _RECIEPT_H
#define _RECIEPT_H

#include "LibString.h"
#include "Printer.h"
#include "PrinterFont.h"
#include "SystemLanguage.h"
#include "StringResource.h"
#include "Operator.h"
#include "Keyboard.h"
#define RECIEPT_TIMEOUT     (60 TIMER_SECONDS)
typedef enum {
    RECIEPT_OWNER_START,
    RECIEPT_OWNER_CUSTOMER,
    RECIEPT_OWNER_MERCHANT,
    RECIEPT_OWNER_AGAIN,
    RECIEPT_OWNER_REPORT,
    RECIEPT_OWNER_END,
} RecieptOwner;

typedef struct {
    uint8_t align;
    bool invertingStatus;
    PrinterFont printerFont;
    uint8_t density;
    //Timer timer;//@TODO: add field for timeout
} RecieptSetting;

bool reciept_showPaperHasRanOutOfAndGetApprovalByUser(int32_t timeout) ;
RecieptSetting *recieptSetting_initiateForPrinting(RecieptSetting *recieptSetting) ;
int32_t reciept_printHeader(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) ;
int32_t reciept_printBody(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) ;
int32_t reciept_printFooter(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) ;
int32_t reciept_print(const Transaction *const thisTransaction, RecieptOwner recieptOwner);

//===========================================================================================================================================================================

bool reciept_demo(Transaction*transaction, int32_t timeout) ;
//==========================================================================================================================================================================
#endif