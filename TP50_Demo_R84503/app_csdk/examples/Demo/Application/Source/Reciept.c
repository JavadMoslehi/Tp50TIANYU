#include "Reciept.h"
//==============================================================================================================================================================================
RecieptSetting *recieptSetting_reset(RecieptSetting *__this__) {
    if (__this__) {
        memset(__this__, 0, sizeof(__this__));
    }
    return __this__;
}
void recieptSetting_setAlign(RecieptSetting *__this__, uint8_t align) {
    if (__this__) {
        switch (align) {
            case PRINTER_ALIGN_TO_CENTER:
            case PRINTER_ALIGN_TO_JUSTIFIED:
            case PRINTER_ALIGN_TO_LEFT:
            case PRINTER_ALIGN_TO_RIGHT:
                __this__->align = align;
                break;
            default:
                break;
        }
    }
}
void recieptSetting_setInvertingStatus(RecieptSetting *__this__, bool invertingStatus) {
    (__this__) ? (__this__->invertingStatus = invertingStatus) : (true);
}
void recieptSetting_setPrinterFont(RecieptSetting *__this__, PrinterFont *printerFont) {
    if (__this__ && printerFont) {
        printerFont_printerFont(&__this__->printerFont, printerFont->asciiCharacterHeigth, printerFont->magnification.horizental, printerFont->magnification.vertical);
    }
}
void recieptSetting_setDensity(RecieptSetting *__this__, uint8_t density) {
    if (__this__) {
        switch (density) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            default:
                density = 5;
                break;
        }
        __this__->density = density;
    }
}
RecieptSetting *recieptSetting_init(RecieptSetting *__this__, uint8_t align, bool invertingStatus, PrinterFont *printerFont, uint8_t density) {
    if (__this__) {
        recieptSetting_reset(__this__);
        recieptSetting_setAlign(__this__, align);
        recieptSetting_setInvertingStatus(__this__, invertingStatus);
        recieptSetting_setPrinterFont(__this__, printerFont);
    }
    return __this__;
}
RecieptSetting *recieptSetting_setAlignBasedOnSystemLanguage(RecieptSetting *__this__) {
    if (__this__) {
        if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
            recieptSetting_setAlign(__this__, PRINTER_ALIGN_TO_RIGHT);
        } else {
            recieptSetting_setAlign(__this__, PRINTER_ALIGN_TO_LEFT);
        }
    }
    return __this__;
}
RecieptSetting *recieptSetting_setPrinterFontBasedOnSystemLanguage(RecieptSetting *__this__) {
    if (__this__) {
        if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
            printerFont_printerFont(&__this__->printerFont, FONT24, 1, 1);
        } else {
            printerFont_printerFont(&__this__->printerFont, FONT16, 1, 1);
        }
    }
    return __this__;
}

RecieptSetting *recieptSetting_initBasedOnSystemLanguage(RecieptSetting *__this__) {
    if (__this__) {
        if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
            recieptSetting_setAlign(__this__, PRINTER_ALIGN_TO_RIGHT);
            printerFont_printerFont(&__this__->printerFont, FONT24, 1, 1);
        } else {
            recieptSetting_setAlign(__this__, PRINTER_ALIGN_TO_LEFT);
            printerFont_printerFont(&__this__->printerFont, FONT16, 1, 1);
        }
        recieptSetting_setInvertingStatus(__this__, false);
        recieptSetting_setDensity(__this__, 5);
    }
    return __this__;
}

bool reciept_printLine(RecieptSetting *recieptSetting, uint8_t *buffer) {
    bool result = false;
    if (recieptSetting && string_hasContent(buffer)) {
        printer_setPrintDensity(recieptSetting->density);
        printerFont_write(&recieptSetting->printerFont);
        result = (printer_printStringWithAlign(recieptSetting->align, recieptSetting->invertingStatus, buffer) == TY_OK);
    }
    return result;
}

//==============================================================================================================================================================================
uint8_t *reciept_getRecieptOwner(RecieptOwner recieptOwner) {
    uint8_t *reciptOwnerString = STRING_EMPTY;
    switch (recieptOwner) {
        case RECIEPT_OWNER_CUSTOMER:
            reciptOwnerString = STRING_RESOURCE_CUSTOMER;
            break;
        case RECIEPT_OWNER_MERCHANT:
            reciptOwnerString = STRING_RESOURCE_MERCHANT;
            break;
        case RECIEPT_OWNER_AGAIN:
            reciptOwnerString = STRING_RESOURCE_AGAIN;
            break;
        case RECIEPT_OWNER_REPORT:
            reciptOwnerString = STRING_RESOURCE_REPORT;
            break;
        default:
            break;
    }
    return reciptOwnerString;
}
uint8_t *reciept_getTransactionTitle(const Transaction *const thisTransaction) {
    uint8_t *title = STRING_EMPTY;
    switch (thisTransaction->cIsoMsgType) {
        case isoGetTerminalInformation:
            title = STRING_RESOURCE_CONFIGURATION;
            break;
        case isoGetTerminalKey:
            title = STRING_RESOURCE_KEY_INJECTION;
            break;
        case isoPurchaseFinancial:
            title = STRING_RESOURCE_PURCHASE;
            break;
        case isoBalanceInquiry:
            title = title = STRING_RESOURCE_BALANCE;
            break;
        case isoBillFinancial:
            title = title = STRING_RESOURCE_BILL_PAYMENT;
            break;
        case isoVoucherFinancial:
            title = title = STRING_RESOURCE_NORMAL_CHARGE;
            break;
        case isoTopupFinancial:
            title = title = STRING_RESOURCE_DIRECT_CHARGE;
            break;
        case isoThe10LastTransactions:
            title = STRING_RESOURCE_THE_LAST_TEN_TRANSACTIONS;
            break;
        case isoPinConfirmation:
            title = title = STRING_RESOURCE_PIN_CONFIRMATION;
            break;
        default:
            break;
    }
    return title;
}
uint8_t *reciept_getTransactionResult(const Transaction *const thisTransaction) {
    return OPERATOR_TERNARY_CONDITIONAL(thisTransaction->responseCode == 0, STRING_RESOURCE_SUCCESSFULL, STRING_RESOURCE_UNSUCCESSFULL);
}
bool reciept_printTransactionOwnerAndTitleAndResult_1(const Transaction *const thisTransaction, RecieptOwner recieptOwner) {
    if (!thisTransaction || recieptOwner == RECIEPT_OWNER_START || recieptOwner == RECIEPT_OWNER_END) {
        return false;
    }
    //====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    uint8_t *p = STRING_EMPTY;
    //====================================================================================================================================================================
    p = reciept_getTransactionTitle(thisTransaction);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = STRING_RESOURCE_RECIEPT;
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getRecieptOwner(recieptOwner);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getTransactionResult(thisTransaction);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    // printer_setPrintDensity(5);
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        PrinterFont printerFont;
        printerFont_write(printerFont_printerFont(&printerFont, FONT24, 1, 1));
    } else {
        PrinterFont printerFont;
        printerFont_write(printerFont_printerFont(&printerFont, FONT16, 1, 1));
    }

    if (printer_printStringWithAlign(PRINTER_ALIGN_TO_CENTER, false, buffer) != TY_OK) {
        return false;
    }

    return true;
}
bool reciept_printMainMerchantNameAndPhoneNumber(RecieptSetting *recieptSetting) {
    // if (!recieptSetting) {
    //     return false;
    // }
    // //====================================================================================================================================================================
    // uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    // uint8_t *p = STRING_EMPTY;
    // //====================================================================================================================================================================
    // p = terminalConfig_getMainMerchantName();
    // string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    // //====================================================================================================================================================================
    // p = "-";
    // string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    // //====================================================================================================================================================================
    // p = terminalConfig_getMainMerchantPhoneNumber();
    // string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    // //====================================================================================================================================================================
    // return reciept_printLine(recieptSetting, buffer);

    if (!recieptSetting) {
        return false;
    }
    //====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    uint8_t *p = STRING_EMPTY;
    //====================================================================================================================================================================
    p = terminalConfig_getMainMerchantName();
    uint8_t merchantName[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    // strcpy(merchantName, p);
    string_convertHexStringToUint8Array(merchantName, ARRAY_LENGTH(merchantName), p);
    cnv_Convert2PAXCPS(merchantName, -1, true);
    // uint8_t iranSystem[50+1]={0};
    // _ConvertUTF8_2_IranSystem(merchantName, iranSystem);
    // memset(merchantName, 0,sizeof(merchantName));
    // strcpy(merchantName, iranSystem);
    strncpy(buffer + string_length(buffer), merchantName, string_length(merchantName));
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    uint8_t merchantPhoneNumber[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(merchantPhoneNumber, terminalConfig_getMainMerchantPhoneNumber());
    strncpy(buffer + string_length(buffer), merchantPhoneNumber, string_length(merchantPhoneNumber));
    //====================================================================================================================================================================
    return reciept_printLine(recieptSetting, buffer);
}
bool reciept_printTransactionOwnerAndTitleAndResult(const Transaction *const thisTransaction, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) {
    if (!thisTransaction || recieptOwner == RECIEPT_OWNER_START || recieptOwner == RECIEPT_OWNER_END || !recieptSetting) {
        return false;
    }
    //====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //====================================================================================================================================================================
    uint8_t *p = STRING_EMPTY;
    //====================================================================================================================================================================
    p = reciept_getTransactionTitle(thisTransaction);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = STRING_RESOURCE_RECIEPT;
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getRecieptOwner(recieptOwner);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getTransactionResult(thisTransaction);
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    // // printer_setPrintDensity(5);
    // printerFont_write(recieptSetting->printerFont);
    // if (printer_printStringWithAlign(recieptSetting->align, recieptSetting->invertingStatus, buffer) != TY_OK) {
    //     return false;
    // }
    //     return true;
    return reciept_printLine(recieptSetting, buffer);
}
//==============================================================================================================================================================================
// true version
bool reciept_printField_old(uint8_t align, bool inverted, uint8_t *fieldName, uint8_t *fieldValue) {
    bool result = false;
    if (string_isEmpty(fieldName) || string_isEmpty(fieldValue)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }
    //=====================================================================================================================================================================
    PrinterFont printerFont = {0};
    if (!printerFont_read(&printerFont)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }
    //=====================================================================================================================================================================
    size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &printerFont);
    size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &printerFont);
    size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont(" ", &printerFont);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //=====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //=====================================================================================================================================================================
    strcpy(buffer, fieldName);
    while (fieldNameLength + fieldValueLength + spaceLength < 380) {
        strcat(buffer, " ");
        fieldNameLength += spaceLength;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    }
    strcat(buffer, fieldValue);
    ////=====================================================================================================================================================================
    printerFont_write(&printerFont);
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printerFont_printerFont(&printerFont, FONT24, 1, 1);
        // printer_setPrintDensity(5);
    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printerFont_printerFont(&printerFont, FONT16, 1, 1);
        // printer_setPrintDensity(5);
    }

    ////=====================================================================================================================================================================
    if (printer_printStringWithAlign(align, inverted, buffer) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }
    result = true;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
    return result;
}

bool reciept_printField(RecieptSetting *recieptSetting, uint8_t *fieldName, uint8_t *fieldValue) {
    bool result = false;
    if (string_isEmpty(fieldName) || string_isEmpty(fieldValue)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }
    // //=====================================================================================================================================================================
    // PrinterFont printerFont = {0};
    // if (!printerFont_read(&printerFont)) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
    //     return result;
    // }
    // //=====================================================================================================================================================================
    // size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &printerFont);
    // size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &printerFont);
    // size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont(" ", &printerFont);
    size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &recieptSetting->printerFont);
    size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &recieptSetting->printerFont);
    size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont("\x20", &recieptSetting->printerFont);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //=====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //=====================================================================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "(fieldNameLength + fieldValueLength + spaceLength): %d", (fieldNameLength + fieldValueLength + spaceLength));
    strcpy(buffer, fieldName);
    while (fieldNameLength + fieldValueLength + spaceLength < 380) {
        strcat(buffer, "\x20");
        fieldNameLength += spaceLength;
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    }
    strcat(buffer, fieldValue);
    //=====================================================================================================================================================================
    // recieptSetting_setPrinterFontBasedOnSystemLanguage(recieptSetting);
    printerFont_write(&recieptSetting->printerFont);
    return reciept_printLine(recieptSetting, buffer);
}
//==============================================================================================================================================================================

bool reciept_printCardNumber(const Transaction *const __this__) {
    
    uint8_t temporaryCardNumber[19 + 1] = {0};
    transaction_getCardNumber(__this__, temporaryCardNumber, ARRAY_LENGTH(temporaryCardNumber));
    uint8_t cardNumber[19 + 1] = {0};
    strncpy(cardNumber, temporaryCardNumber, 6);
    strncat(cardNumber, "**", string_length("**"));
    if (string_length(temporaryCardNumber) == 16) {
        strncat(cardNumber, temporaryCardNumber + 14, 2);
    } else {
        strncat(cardNumber, temporaryCardNumber + 17, 2);
    }
    string_reverse(cardNumber);
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    sprintf((char *)buffer, "%s %s", STRING_RESOURCE_CARD, cardNumber);
    int32_t iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    return true;
}
// This is true but is old
bool reciept_printTimeAndTerminalId_oldest(const Transaction *const thisTransaction) {
    if (!thisTransaction) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_DATE_TERMINAL);

    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        dateTime_toStatndardFormat(&thisTransaction->solarDateTime, value, ARRAY_LENGTH(value));
    } else {
        dateTime_toStatndardFormat(&thisTransaction->gregorianDateTime, value, ARRAY_LENGTH(value));
    }
    // strncpy(value + string_length(value), "/", string_length("/"));
    strcat(value, "/");
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    // strncpy(value + string_length(value), thisTransaction->terminalId, string_length(thisTransaction->terminalId));
    strcat(value, thisTransaction->terminalId);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    //=================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //=================================================================================================================================================
    uint8_t align;
    bool invertingStatus = false;
    // printer_setPrintDensity(5);
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        // sprintf(buffer, "%s-%s", title, value);
        align = PRINTER_ALIGN_TO_RIGHT;
        PrinterFont printerFont;
        printerFont_write(printerFont_printerFont(&printerFont, FONT24, 1, 1));
    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        sprintf(buffer, "%s-%s", title, value);
        align = PRINTER_ALIGN_TO_LEFT;
        PrinterFont printerFont;
        printerFont_write(printerFont_printerFont(&printerFont, FONT16, 1, 1));
    }

    // if ((printer_printStringWithAlign(align, false, buffer)) != TY_OK) {
    //     return false;
    // }
    if (!reciept_printField_old(align, invertingStatus, title, value)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        return false;
    }

    return true;
}
bool reciept_printTimeAndTerminalId_older(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_TERMINAL_DATE);
    //=================================================================================================================================================
    DateTime *dateTime;
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        dateTime = &thisTransaction->solarDateTime;
    } else {
        dateTime = &thisTransaction->gregorianDateTime;
    }
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    dateTime_toStatndardFormat(dateTime, value, ARRAY_LENGTH(value));
    strcat(value, "/");
    strcat(value, thisTransaction->terminalId);
    //=================================================================================================================================================
    printerFont_write(&recieptSetting->printerFont);
    if (!reciept_printField_old(recieptSetting->align, recieptSetting->invertingStatus, title, value)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        return false;
    }
    return true;
}
bool reciept_printTimeAndTerminalId_1(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_TERMINAL_DATE);
    //=================================================================================================================================================
    DateTime *dateTime = NULL;
    if (systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN) {
        dateTime = &thisTransaction->solarDateTime;
    } else {
        dateTime = &thisTransaction->gregorianDateTime;
    }
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    dateTime_toStatndardFormat(dateTime, value, ARRAY_LENGTH(value));
    strcat(value, "/");
    string_hasContent(thisTransaction->terminalId) ? strcat(value, thisTransaction->terminalId) : NULL;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printTimeAndTerminalId(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_TERMINAL /*STRING_RESOURCE_TERMINAL_DATE*/);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    DateTime *dateTime = OPERATOR_TERNARY_CONDITIONAL((systemLanguage_getLanguage() == SYSTEM_LANGUAGE_PERSIAN), &thisTransaction->solarDateTime, &thisTransaction->gregorianDateTime);
    dateTime_toStatndardFormat(dateTime, value, ARRAY_LENGTH(value));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    strcat(value, "-");  // strcat(value, "/");
    string_hasContent(thisTransaction->terminalId) ? strcat(value, thisTransaction->terminalId) : NULL;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, STRING_RESOURCE_TERMINAL /*STRING_RESOURCE_TERMINAL_DATE*/ /*title*/, value);
}
bool reciept_printTraceAndReferenceNumber(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_TRACE_REFERENCE);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    sprintf(value, "%6d", thisTransaction->traceNumber);
    strcat(value, "/");
    string_hasContent(thisTransaction->referenceNumber) ? strcat(value, thisTransaction->referenceNumber) : NULL;
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}

bool reciept_printBillIdTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoBillFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_BILL_ID);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, thisTransaction->bill.id);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}

bool reciept_printBillPayIdTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoBillFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_BILL_PAY_ID);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, thisTransaction->bill.payId);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}

bool reciept_printVoucherSerialCodeTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_VOUCHER_CHARGE_SERIAL);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, transaction_getVoucherSerialCode(thisTransaction));
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printVoucherChargeCodeTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_VOUCHER_CHARGE_CODE);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, transaction_getVoucherChargeCode(thisTransaction));
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printVoucherOperatorTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_NORMAL_CHARGE);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, transaction_getVoucherOperatorString(thisTransaction));
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printTopupOperator(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoTopupFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_DIRECT_CHARGE);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, transaction_getTopupOperatorString(thisTransaction));
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printTopupMobileNumber(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType != isoTopupFinancial) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_DIRECT_CHARGE);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(value, transaction_getTopupMobileNumber(thisTransaction));
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}

// bool reciept_printTopupSerialCodeTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
//     if (!thisTransaction || !recieptSetting) {
//         return false;
//     }
//     //=================================================================================================================================================
//     if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
//         return false;
//     }
//     //=================================================================================================================================================
//     uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(title, STRING_RESOURCE_VOUCHER_CHARGE_SERIAL);
//     //=================================================================================================================================================
//     uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(value, transaction_getVoucherSerialCode(thisTransaction));
//     //=================================================================================================================================================
//     return reciept_printField(recieptSetting, title, value);
// }
// bool reciept_printTopupChargeCodeTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
//     if (!thisTransaction || !recieptSetting) {
//         return false;
//     }
//     //=================================================================================================================================================
//     if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
//         return false;
//     }
//     //=================================================================================================================================================
//     uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(title, STRING_RESOURCE_VOUCHER_CHARGE_CODE);
//     //=================================================================================================================================================
//     uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(value, transaction_getVoucherChargeCode(thisTransaction));
//     //=================================================================================================================================================
//     return reciept_printField(recieptSetting, title, value);
// }
// bool reciept_printTopupOperatorTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
//     if (!thisTransaction || !recieptSetting) {
//         return false;
//     }
//     //=================================================================================================================================================
//     if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
//         return false;
//     }
//     //=================================================================================================================================================
//     uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(title, STRING_RESOURCE_NORMAL_CHARGE);
//     //=================================================================================================================================================
//     uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(value, transaction_getVoucherOperatorString(thisTransaction));
//     //=================================================================================================================================================
//     return reciept_printField(recieptSetting, title, value);
// }
// bool reciept_printTopupMobileNumberTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
//     if (!thisTransaction || !recieptSetting) {
//         return false;
//     }
//     //=================================================================================================================================================
//     if (thisTransaction->cIsoMsgType != isoVoucherFinancial) {
//         return false;
//     }
//     //=================================================================================================================================================
//     uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(title, STRING_RESOURCE_NORMAL_CHARGE);
//     //=================================================================================================================================================
//     uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
//     strcpy(value, transaction_getVoucherOperatorString(thisTransaction));
//     //=================================================================================================================================================
//     return reciept_printField(recieptSetting, title, value);
// }

// true version
bool reciept_printAmountTransaction(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    if (thisTransaction->cIsoMsgType == isoBalanceInquiry) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title, STRING_RESOURCE_BALANCE_RIALS);
    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title, STRING_RESOURCE_AMOUNT_RIALS);
    }
    //=================================================================================================================================================
    uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    strcpy(amount, transaction_getAmount(thisTransaction));
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    transaction_getAmountWithSeparatorWithoutLeftZeroes(value, ARRAY_LENGTH(value), amount /*thisTransaction->amountTransaction*/);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}

bool reciept_printAmount_1(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    bool result = false;
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType == isoBalanceInquiry) {
        uint8_t title1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title1, STRING_RESOURCE_BALANCE_RIALS);
        uint8_t amount1[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount1, transaction_getBalanceInquieryRealBalance(thisTransaction));
        uint8_t value1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value1, ARRAY_LENGTH(value1), amount1 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "1: %s", value1);
        result = reciept_printField(recieptSetting, title1, value1);
        //=================================================================================================================================================
        uint8_t title2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title2, STRING_RESOURCE_BALANCE_ACCESSABLE_RIALS);
        uint8_t amount2[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount2, transaction_getBalanceInquieryAccessableBalance(thisTransaction));
        uint8_t value2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value2, ARRAY_LENGTH(value2), amount2 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value2: %s", value2);
        result = reciept_printField(recieptSetting, title2, value2);
    } else {
        uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title, STRING_RESOURCE_AMOUNT_RIALS);
        uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount, transaction_getAmount(thisTransaction));
        uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value, ARRAY_LENGTH(value), amount /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
        result = reciept_printField(recieptSetting, title, value);
    }
    //=================================================================================================================================================

    //=================================================================================================================================================
    return result;
}

bool reciept_printAmount(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    bool result = false;
    //=================================================================================================================================================
    if (thisTransaction->cIsoMsgType == isoBalanceInquiry) {
        uint8_t title1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title1, STRING_RESOURCE_BALANCE_RIALS);
        uint8_t amount1[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount1, transaction_getBalanceInquieryRealBalance(thisTransaction));
        uint8_t value1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value1, ARRAY_LENGTH(value1), amount1 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "1: %s", value1);
        result = reciept_printField(recieptSetting, title1, value1);
        //=================================================================================================================================================
        uint8_t title2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title2, STRING_RESOURCE_BALANCE_ACCESSABLE_RIALS);
        uint8_t amount2[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount2, transaction_getBalanceInquieryAccessableBalance(thisTransaction));
        uint8_t value2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value2, ARRAY_LENGTH(value2), amount2 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value2: %s", value2);
        result = reciept_printField(recieptSetting, title2, value2);
    } else if (thisTransaction->cIsoMsgType == isoThe10LastTransactions) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArrayLength: %d", thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArrayLength);
        uint8_t align = recieptSetting->align;
        for (size_t i = 0; i < thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArrayLength; i++) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "i: %d", i);

            uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
            strcpy(title, theLastTransaction_getDateTime(&thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArray[i]));
            DateTime dateTime;
            dateTime_convertYyyyMmDdHhMmSsFormatStringToDateTime(&dateTime, title);
            dateTime_debug(DEBUG_LEVEL_ON_RECIEPT_VALUE, __FILE__, __func__, __LINE__, "Here", &dateTime, true);
            memset(title, 0, sizeof(title));
            dateTime_toStatndardFormat(&dateTime, title, ARRAY_LENGTH(title));
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "title: %s", title);

            uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
            if (strcmp(theLastTransaction_getOperationType1(&thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArray[i]), "D") == 0) {
                strcpy(value, "-");
            } else {
                strcpy(value, "+");
            }
            uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
            strcpy(amount, theLastTransaction_getOperationType1Amount(&thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArray[i]));
            uint8_t amountWithSeparatorWithoutLeftZeroes[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 4 + 1] = {0};
            transaction_getAmountWithSeparatorWithoutLeftZeroes(amountWithSeparatorWithoutLeftZeroes, ARRAY_LENGTH(amountWithSeparatorWithoutLeftZeroes), amount);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "amountWithSeparatorWithoutLeftZeroes: %s", amountWithSeparatorWithoutLeftZeroes);
            strcat(value, amountWithSeparatorWithoutLeftZeroes);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);

            result = reciept_printField(recieptSetting, title, value);
            if (!result) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "result: %s", string_boolalpha(result));
                return result;
            }

            uint8_t align = recieptSetting->align;
            recieptSetting_setAlign(recieptSetting, PRINTER_ALIGN_TO_CENTER);
            uint8_t transactionTitle[100 + 1] = {0};
            strcpy(transactionTitle, theLastTransaction_getTitle(&thisTransaction->the10LastTransactionsInquiery.theLastTransactionsArray[i]));
            reciept_printLine(recieptSetting, transactionTitle);
            // {
            //     uint8_t output[100 + 1] = {0};
            //     common_HexStringToBinary(transactionTitle, output, string_length(transactionTitle));
            //     reciept_printLine(recieptSetting, output);
            //     cnv_Convert2PAXCPS(output, -1, true);
            //     reciept_printLine(recieptSetting, output);
            // }
            // {
            //     uint8_t output[100 + 1] = {0};
            //     strcpy(output, transactionTitle);
            //     cnv_Convert2PAXCPS(output, -1, true);
            //     reciept_printLine(recieptSetting, output);
            // }
            // {
            //     uint8_t output[100 + 1] = {0};
            //     strcpy(output, transactionTitle);
            //     uint8_t iransystem[100 + 1];
            //     _ConvertUTF8_2_IranSystem(output, iransystem);
            //     reciept_printLine(recieptSetting, iransystem);
            // }
        }
        recieptSetting_setAlign(recieptSetting, align);

        //================================================================================================
        uint8_t title1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title1, STRING_RESOURCE_BALANCE_RIALS);
        uint8_t amount1[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount1, transaction_getThe10LastTransactionsInquieryRealBalance(thisTransaction));
        uint8_t value1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value1, ARRAY_LENGTH(value1), amount1 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "1: %s", value1);
        result = reciept_printField(recieptSetting, title1, value1);
        //=================================================================================================================================================
        uint8_t title2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title2, STRING_RESOURCE_BALANCE_ACCESSABLE_RIALS);
        uint8_t amount2[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount2, transaction_getThe10LastTransactionsInquieryAccessableBalance(thisTransaction));
        uint8_t value2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value2, ARRAY_LENGTH(value2), amount2 /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value2: %s", value2);
        result = reciept_printField(recieptSetting, title2, value2);
        //================================================================================================
    } else {
        uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        strcpy(title, STRING_RESOURCE_AMOUNT_RIALS);
        uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        strcpy(amount, transaction_getAmount(thisTransaction));
        uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
        transaction_getAmountWithSeparatorWithoutLeftZeroes(value, ARRAY_LENGTH(value), amount /*thisTransaction->amountTransaction*/);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "value: %s", value);
        result = reciept_printField(recieptSetting, title, value);
    }
    //=================================================================================================================================================

    //=================================================================================================================================================
    return result;
}
bool reciept_printWage(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, STRING_RESOURCE_WAGE_RIALS);
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    string_separateIndexesByCharacter(value, ARRAY_LENGTH(value), TRANSACTION_BALANCE_WAGE, 3, ',');
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
bool reciept_printCard(const Transaction *const thisTransaction, RecieptSetting *recieptSetting) {
    if (!thisTransaction || !recieptSetting) {
        return false;
    }
    //=================================================================================================================================================
    uint8_t title[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strcpy(title, transaction_getBankName(thisTransaction));
    //=================================================================================================================================================
    uint8_t pan[19 + 1] = {0};
    transaction_getCardNumber(thisTransaction, pan, ARRAY_LENGTH(pan));
    //=================================================================================================================================================
    uint8_t value[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    strncat(value, pan + 12, 4);
    strcat(value, "**");
    strncat(value, pan, 6);
    //=================================================================================================================================================
    return reciept_printField(recieptSetting, title, value);
}
//==============================================================================================================================================================================
bool reciept_showPaperHasRanOutOfAndGetApprovalByUser(int32_t timeout) {
    uint8_t displayBuffer[128] = {0};
    memset(displayBuffer, 0, sizeof(displayBuffer));
    // sprintf((char *)displayBuffer, "%s\n %s", TIP_PRN_PAPER_OUT, TIP_PRN_PAPER_ADD);
    sprintf((uint8_t *)displayBuffer, "%s\n%s", STRING_RESOURCE_PAPER_RAN_OUT_OF, STRING_RESOURCE_PUT_A_NEW_ROLL);
    int32_t result = MessageBox(displayBuffer, MB_COLOR_YELLOW | MB_CENTER | MB_ICONQUESTION, timeout);
    if (result == UI_INPUT_ENTER) {
        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        // UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, TIP_PRINTING);
        UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, STRING_RESOURCE_PRINTING);
    }
    return (result == UI_INPUT_ENTER);
}
bool reciept_checkPaper(int32_t timeout) {
    if ((printer_getPaperStatus() == PRINTER_PAPER_STATUS_RAN_OUT_OF_PAPER)) {
        return reciept_showPaperHasRanOutOfAndGetApprovalByUser(timeout);
    }
    return true;
}

bool reciept_printTransactionErrorResult(const Transaction *const thisTransaction, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) {
    if (!thisTransaction || recieptOwner == RECIEPT_OWNER_START || recieptOwner == RECIEPT_OWNER_END || !recieptSetting) {
        return false;
    }
    // if (transaction_isOk(thisTransaction)) {  // there is no need to print successful
    //     return false;
    // }
    //====================================================================================================================================================================
    uint8_t string1[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    uint8_t string2[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    transaction_getStringOfError(thisTransaction, string1, ARRAY_LENGTH(string1), string2, ARRAY_LENGTH(string2));
    //====================================================================================================================================================================
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    uint8_t *p = STRING_EMPTY;
    //====================================================================================================================================================================
    p = string1;
    string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    if (!transaction_isOk(thisTransaction)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");

        if (string_hasContent(string2)) {
            //====================================================================================================================================================================
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
            p = "-";
            string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
            //====================================================================================================================================================================
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
            p = string2;
            string_hasContent(p) ? strncpy(buffer + string_length(buffer), p, string_length(p)) : NULL;
            //====================================================================================================================================================================
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
    return reciept_printLine(recieptSetting, buffer);
}
//==============================================================================================================================================================================
int32_t reciept_printHeader(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) {
recieptSetting_initBasedOnSystemLanguage(&recieptSetting);
    printerFont_write(&recieptSetting->printerFont);   
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(&recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printMainMerchantNameAndPhoneNumber(&recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    return TY_OK;
}
int32_t reciept_printBody(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) {
        recieptSetting_initBasedOnSystemLanguage(&recieptSetting);
    printerFont_write(&recieptSetting->printerFont);   
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printTransactionOwnerAndTitleAndResult(__this__, recieptOwner, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printTimeAndTerminalId(__this__, recieptSetting)) {
                // if (!reciept_printTimeAndTerminalId_older(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printTraceAndReferenceNumber(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }

    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoGetTerminalInformation:
        case isoGetTerminalKey:
            break;
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printCard(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================

    switch (__this__->cIsoMsgType) {
        case isoBillFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printBillIdTransaction(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoBillFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printBillPayIdTransaction(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    // From here
    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printVoucherSerialCodeTransaction(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printVoucherChargeCodeTransaction(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }
    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printVoucherOperatorTransaction(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    // For topup
    switch (__this__->cIsoMsgType) {
        case isoTopupFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printTopupOperator(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoTopupFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            if (!reciept_printTopupMobileNumber(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoGetTerminalInformation:
        case isoGetTerminalKey:
            break;
        case isoBalanceInquiry:
        case isoPurchaseFinancial:
        case isoBillFinancial:
        case isoVoucherFinancial:
        case isoTopupFinancial:
        case isoThe10LastTransactions:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            // if (!reciept_printAmountTransaction(__this__, recieptSetting)) {
            if (!reciept_printAmount(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
        default:
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoBalanceInquiry:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            // recieptSetting_setAlignBasedOnSystemLanguage(recieptSetting);
            recieptSetting_setAlign(recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printWage(__this__, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
        default:
            break;
    }
    return TY_OK;
}
int32_t reciept_printFooter(const Transaction *const __this__, RecieptOwner recieptOwner, RecieptSetting *recieptSetting) {
    recieptSetting_initBasedOnSystemLanguage(&recieptSetting);
    printerFont_write(&recieptSetting->printerFont);   
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printTransactionErrorResult(__this__, recieptOwner, recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }

    //========================================================================================
    ////========================================================================================
    // sprintf((char *)buffer, "%s %s", TIP_MERCHANT_ID, "Wal_Mart");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    ////========================================================================================
    // uint8_t temporaryCardNumber[19 + 1] = {0};
    // transaction_getCardNumber(__this__, temporaryCardNumber, ARRAY_LENGTH(temporaryCardNumber));
    // uint8_t cardNumber[19 + 1] = {0};
    // strncpy(cardNumber, temporaryCardNumber, 6);
    // strncat(cardNumber, "**", string_length("**"));
    // if (string_length(temporaryCardNumber) == 16) {
    //     strncat(cardNumber, temporaryCardNumber + 14, 2);
    // } else {
    //     strncat(cardNumber, temporaryCardNumber + 17, 2);
    // }
    // string_reverse(cardNumber);
    // sprintf((char *)buffer, "%s %s", systemLanguage_getString("کارت:", "Card:", "cartão:"), cardNumber);
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_MERCHANT_NO, "804020101");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_TERMINAL_ID, "12345678");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_CASHIER_NO, "01");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // // Lib_PrnSetFont(FONT16, 2, 3);
    // memset(buffer, 0, sizeof(buffer));
    // switch (globalTradeRecord.ulOpCode) {
    //     case TT_CONSUMPTION:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_CARD);
    //         break;
    //     case TT_QR_CONSUMPTION:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_SCAN);
    //         break;
    //     default:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_UNKNOW);
    //         break;
    // }
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // Lib_PrnSetFont(FONT24, 1, 1);
    // unsigned char aucTemp[20];
    // memset(aucTemp, 0, sizeof(aucTemp));
    // memset(buffer, 0, sizeof(buffer));
    // memcpy(buffer, globalTradeRecord.aucSum, 6);
    // BcdSum2AscSum(buffer, (char *)aucTemp);
    // memset(buffer, 0, sizeof(buffer));
    // iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_TOTAL, strlen(TIP_TOTAL));
    // sprintf((char *)buffer, " %s", aucTemp);
    // iRc = Lib_PrintStr(ALIGN_M, buffer, strlen((char *)buffer));
    // //========================================================================================
    // Lib_PrnSetFont(FONT24, 1, 1);
    // //DATE/TIME:
    // Lib_GetDateTime(aucTimeBcd);
    // BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);
    // memset(buffer, 0, sizeof(buffer));
    // memcpy(buffer, "2020-01-01 00:00:00", strlen("2020-01-01 00:00:00"));
    // buffer[2] = aucTimeStr[0];
    // buffer[3] = aucTimeStr[1];
    //
    // buffer[5] = aucTimeStr[2];
    // buffer[6] = aucTimeStr[3];
    //
    // buffer[8] = aucTimeStr[4];
    // buffer[9] = aucTimeStr[5];
    //
    // buffer[11] = aucTimeStr[6];
    // buffer[12] = aucTimeStr[7];
    //
    // buffer[14] = aucTimeStr[8];
    // buffer[15] = aucTimeStr[9];
    //
    // buffer[17] = aucTimeStr[10];
    // buffer[18] = aucTimeStr[11];
    //
    // iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_DATE_TIME, strlen(TIP_DATE_TIME));
    // iRc = Lib_PrintStr(ALIGN_M, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // usLen = strlen(TIP_PURCHASE);
    // iRc = Lib_PrintStr(ALIGN_M, (unsigned char *)TIP_PURCHASE, usLen);
    // if (TY_OK != iRc) {
    //     return iRc;
    // }
    //========================================================================================
    int32_t iRc = printer_close();
    if (iRc == PRINTER_PAPER_STATUS_RAN_OUT_OF_PAPER) {
        if (!reciept_showPaperHasRanOutOfAndGetApprovalByUser(RECIEPT_TIMEOUT)) {
            return TY_ERR;
        }
    }
    //========================================================================================
    return TY_OK;
}

// main
int32_t reciept_print(const Transaction *const __this__, RecieptOwner recieptOwner) {
    int32_t iRc = 0;
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};  // 打印缓存
    uint16_t usLen = 0;
    uint8_t aucTimeBcd[7];
    uint8_t aucTimeStr[12];
    //========================================================================================
    printer_open();
    //========================================================================================
    RecieptSetting recieptSetting;
    recieptSetting_initBasedOnSystemLanguage(&recieptSetting);
    printerFont_write(&recieptSetting.printerFont);
    // timer_createDelay( TIMER_CONVERT_MILLISECOND_TO_SECOND(50));
    //========================================================================================
    if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printer_close();
        return TY_ERR;
    }
    //========================================================================================
Again:
    //========================================================================================
    // printer_setColumnSpace(2);
    //========================================================================================
    if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printer_close();
        return TY_ERR;
    }
    printer_printBitMap("printlogo.bmp");
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(&recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printMainMerchantNameAndPhoneNumber(&recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(&recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printTransactionOwnerAndTitleAndResult(__this__, recieptOwner, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printTimeAndTerminalId(__this__, &recieptSetting)) {
                // if (!reciept_printTimeAndTerminalId_older(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printTraceAndReferenceNumber(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }

    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoGetTerminalInformation:
        case isoGetTerminalKey:
            break;
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printCard(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }
    //========================================================================================

    switch (__this__->cIsoMsgType) {
        case isoBillFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printBillIdTransaction(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoBillFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printBillPayIdTransaction(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    // From here
    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printVoucherSerialCodeTransaction(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printVoucherChargeCodeTransaction(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }
    switch (__this__->cIsoMsgType) {
        case isoVoucherFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printVoucherOperatorTransaction(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    // For topup
    switch (__this__->cIsoMsgType) {
        case isoTopupFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printTopupOperator(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    switch (__this__->cIsoMsgType) {
        case isoTopupFinancial:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            if (!reciept_printTopupMobileNumber(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
        default:
            break;
    }

    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoGetTerminalInformation:
        case isoGetTerminalKey:
            break;
        case isoBalanceInquiry:
        case isoPurchaseFinancial:
        case isoBillFinancial:
        case isoVoucherFinancial:
        case isoTopupFinancial:
        case isoThe10LastTransactions:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            // if (!reciept_printAmountTransaction(__this__, &recieptSetting)) {
            if (!reciept_printAmount(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
        default:
            break;
    }
    //========================================================================================
    switch (__this__->cIsoMsgType) {
        case isoBalanceInquiry:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            // recieptSetting_setAlignBasedOnSystemLanguage(&recieptSetting);
            recieptSetting_setAlign(&recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printWage(__this__, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
        default:
            break;
    }
    //=========================================================================================
    switch (__this__->cIsoMsgType) {
        default:
            if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            recieptSetting_setAlign(&recieptSetting, PRINTER_ALIGN_TO_CENTER);
            if (!reciept_printTransactionErrorResult(__this__, recieptOwner, &recieptSetting)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
                printer_close();
                return TY_ERR;
            }
            break;
    }

    //========================================================================================
    memset(buffer, 0, sizeof(buffer));
    ////========================================================================================
    // sprintf((char *)buffer, "%s %s", TIP_MERCHANT_ID, "Wal_Mart");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    ////========================================================================================
    // uint8_t temporaryCardNumber[19 + 1] = {0};
    // transaction_getCardNumber(__this__, temporaryCardNumber, ARRAY_LENGTH(temporaryCardNumber));
    // uint8_t cardNumber[19 + 1] = {0};
    // strncpy(cardNumber, temporaryCardNumber, 6);
    // strncat(cardNumber, "**", string_length("**"));
    // if (string_length(temporaryCardNumber) == 16) {
    //     strncat(cardNumber, temporaryCardNumber + 14, 2);
    // } else {
    //     strncat(cardNumber, temporaryCardNumber + 17, 2);
    // }
    // string_reverse(cardNumber);
    // sprintf((char *)buffer, "%s %s", systemLanguage_getString("کارت:", "Card:", "cartão:"), cardNumber);
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_MERCHANT_NO, "804020101");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_TERMINAL_ID, "12345678");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // sprintf((char *)buffer, "%s %s", TIP_CASHIER_NO, "01");
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // // Lib_PrnSetFont(FONT16, 2, 3);
    // memset(buffer, 0, sizeof(buffer));
    // switch (globalTradeRecord.ulOpCode) {
    //     case TT_CONSUMPTION:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_CARD);
    //         break;
    //     case TT_QR_CONSUMPTION:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_SCAN);
    //         break;
    //     default:
    //         sprintf((char *)buffer, "%s %s", TIP_PAY_TYPE, TIP_PAY_UNKNOW);
    //         break;
    // }
    // iRc = Lib_PrintStr(ALIGN_L, buffer, strlen((char *)buffer));
    // //========================================================================================
    // Lib_PrnSetFont(FONT24, 1, 1);
    // unsigned char aucTemp[20];
    // memset(aucTemp, 0, sizeof(aucTemp));
    // memset(buffer, 0, sizeof(buffer));
    // memcpy(buffer, globalTradeRecord.aucSum, 6);
    // BcdSum2AscSum(buffer, (char *)aucTemp);
    // memset(buffer, 0, sizeof(buffer));
    // iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_TOTAL, strlen(TIP_TOTAL));
    // sprintf((char *)buffer, " %s", aucTemp);
    // iRc = Lib_PrintStr(ALIGN_M, buffer, strlen((char *)buffer));
    // //========================================================================================
    // Lib_PrnSetFont(FONT24, 1, 1);
    // //DATE/TIME:
    // Lib_GetDateTime(aucTimeBcd);
    // BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);
    // memset(buffer, 0, sizeof(buffer));
    // memcpy(buffer, "2020-01-01 00:00:00", strlen("2020-01-01 00:00:00"));
    // buffer[2] = aucTimeStr[0];
    // buffer[3] = aucTimeStr[1];

    // buffer[5] = aucTimeStr[2];
    // buffer[6] = aucTimeStr[3];

    // buffer[8] = aucTimeStr[4];
    // buffer[9] = aucTimeStr[5];

    // buffer[11] = aucTimeStr[6];
    // buffer[12] = aucTimeStr[7];

    // buffer[14] = aucTimeStr[8];
    // buffer[15] = aucTimeStr[9];

    // buffer[17] = aucTimeStr[10];
    // buffer[18] = aucTimeStr[11];

    // iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_DATE_TIME, strlen(TIP_DATE_TIME));
    // iRc = Lib_PrintStr(ALIGN_M, buffer, strlen((char *)buffer));
    // //========================================================================================
    // memset(buffer, 0, sizeof(buffer));
    // usLen = strlen(TIP_PURCHASE);
    // iRc = Lib_PrintStr(ALIGN_M, (unsigned char *)TIP_PURCHASE, usLen);
    // if (TY_OK != iRc) {
    //     return iRc;
    // }
    //========================================================================================
    iRc = printer_close();
    if (iRc == PRINTER_PAPER_STATUS_RAN_OUT_OF_PAPER) {
        if (!reciept_showPaperHasRanOutOfAndGetApprovalByUser(RECIEPT_TIMEOUT)) {
            return TY_ERR;
        }
    }
    //========================================================================================
    return TY_OK;
}

RecieptSetting *recieptSetting_initiateForPrinting(RecieptSetting *recieptSetting) {
    recieptSetting_initBasedOnSystemLanguage(recieptSetting);
    printerFont_write(&recieptSetting->printerFont);
    return recieptSetting;
}
// test
int32_t reciept_print_2(const Transaction *const __this__, RecieptOwner recieptOwner) {
    int32_t iRc = 0;
    uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};  // 打印缓存
    uint16_t usLen = 0;
    uint8_t aucTimeBcd[7];
    uint8_t aucTimeStr[12];
    //========================================================================================
    printer_open();
    //========================================================================================
    RecieptSetting recieptSetting;
    recieptSetting_initBasedOnSystemLanguage(&recieptSetting);
    printerFont_write(&recieptSetting.printerFont);    
    //========================================================================================
    // timer_createDelay( TIMER_CONVERT_MILLISECOND_TO_SECOND(50));
    //========================================================================================
    if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printer_close();
        return TY_ERR;
    }
    //========================================================================================
Again:
    //========================================================================================
    // printer_setColumnSpace(2);
    //========================================================================================
    if (!reciept_checkPaper(RECIEPT_TIMEOUT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        printer_close();
        return TY_ERR;
    }
    printer_printBitMap("printlogo.bmp");
    //========================================================================================
    if (reciept_printHeader(__this__, recieptOwner, &recieptSetting) == TY_ERR) {
        return TY_ERR;
    }
    //========================================================================================

    if (reciept_printBody(__this__, recieptOwner, &recieptSetting) == TY_ERR) {
        return TY_ERR;
    }

    if (reciept_printFooter(__this__, recieptOwner, &recieptSetting) == TY_ERR) {
        return TY_ERR;
    }
}
//===========================================================================================================================================================================
static void reciept_demoTransactionOwnerAndTitleAndResult(Transaction *transaction, RecieptOwner recieptOwner, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transaction_getTransactionOwnerAndTitleAndResult(transaction, string, ARRAY_LENGTH(string), recieptOwner);
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}
static void reciept_demoCardNumber(Transaction *transaction, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transaction_getCardNumberString(transaction, string, ARRAY_LENGTH(string));
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}
static void reciept_demoDateTime(Transaction *transaction, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transaction_getTerminalIdAndTimeString(transaction, string, ARRAY_LENGTH( string)); 
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}
static void reciept_demoTraceAndReferencenumber(Transaction *transaction, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transactions_getTraceAndReferencenumberString(transaction, string, ARRAY_LENGTH( string)); 
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}
static void reciept_demoAmount(Transaction *transaction, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transactions_getAmountString(transaction, string, ARRAY_LENGTH( string)); 
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}

bool reciept_demo(Transaction*transaction, int32_t timeout) {
   Lib_LcdClrScreen();
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    {
        reciept_demoTransactionOwnerAndTitleAndResult(transaction, RECIEPT_OWNER_MERCHANT, 0);
        reciept_demoCardNumber(transaction, 1);
        reciept_demoDateTime(transaction, 2);
        reciept_demoTraceAndReferencenumber(transaction, 3);
        reciept_demoAmount(transaction, 4);
    }
    UIUpdataRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    userInterface_lcd_showText(ALIGN_M, 5, DISP_MODE_NORMAL, STRING_RESOURCE_CONFIRM_O_CANCEL_X);
    return keyboard_getConfigm(timeout);
}