#include "Transaction.h"

Transaction* transaction_getSample(Transaction* __this__) {
    transaction_reset(__this__);

    strcpy(__this__->track2, "5859831180581323=04125010000073210");
    strcpy(__this__->merchantId, "030000000401719");
    strcpy(__this__->terminalId, "03427548");
    __this__->cIsoMsgType = 2;
    memset(__this__->encryptedPin1, 0, sizeof(__this__->encryptedPin1));
    strcpy(__this__->encryptedPin1, "0256");
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "__this__->encryptedPin1: %s\n", __this__->encryptedPin1);
    security_getPinBlock(__this__->encryptedPin1, sizeof(__this__->encryptedPin1), __this__->track2, sizeof(__this__->track2), '=', security_key_getPinBlock());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "__this__->encryptedPin1: %s\n", __this__->encryptedPin1);
    // D63C60DD8B5BED28
    strcpy(__this__->amountTransaction, "000000002000");
    __this__->traceNumber = 43;
    // transaction->solarDateTime: 1402/10/10-17:19:04
    // transaction->gregorianDateTime: 2023/12/31-17:19:04
    dateTime_dateTime(&__this__->gregorianDateTime, 2023, 12, 31, 17, 19, 04);
    dateTime_convertDateFromGregorianToPersian(&__this__->solarDateTime, &__this__->gregorianDateTime);
    return __this__;
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Transaction* const transaction_reset(Transaction* const __this__) {
    return !__this__ ? NULL : (memset(__this__, 0, sizeof(Transaction)), __this__);
}
void transaction_setTransactionType(Transaction* const __this__, int32_t transactionType) {
    __this__ ? (__this__->cIsoMsgType = transactionType) : NULL;
}
int32_t transaction_getTransactionType(Transaction* const __this__) {
    return __this__ ? __this__->cIsoMsgType : -1;
}
void transaction_setMessageTypeId(Transaction* const __this__, int32_t messageTypeId) {
    __this__ ? (__this__->messageTypeId = messageTypeId) : NULL;
}
int32_t transaction_getMessageTypeId(Transaction* const __this__) {
    return __this__ ? __this__->messageTypeId : -1;
}
void transaction_setProcessCode(Transaction* const __this__, int32_t processCode) {
    __this__ ? (__this__->processCode = processCode) : NULL;
}
int32_t transaction_getProcessCode(Transaction* const __this__) {
    return __this__ ? __this__->processCode : -1;
}
void transaction_setMerchantId(Transaction* const __this__, const uint8_t* const merchantId) {
    ((__this__) && (string_hasContent(merchantId)) && (string_length(merchantId) <= (sizeof(__this__->merchantId) - 1)))
        ? strncpy(__this__->merchantId, merchantId, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->merchantId, merchantId))
        : NULL;
}
uint8_t* transaction_getMerchantId(Transaction* const __this__) {
    return __this__ ? __this__->merchantId : NULL;
}
void transaction_setTerminalId(Transaction* const __this__, const uint8_t* const terminalId) {
    ((__this__) && (string_hasContent(terminalId)) && (string_length(terminalId) <= (sizeof(__this__->terminalId) - 1)))
        ? strncpy(__this__->terminalId, terminalId, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->terminalId, terminalId))
        : NULL;
}
uint8_t* transaction_getTerminalId(Transaction* const __this__) {
    return __this__ ? __this__->terminalId : NULL;
}

void transaction_setAmountTransaction(Transaction* const __this__, const uint8_t* const amount) {
    if (!__this__ || !string_hasContent(amount) || (string_length(amount) > (sizeof(__this__->amountTransaction) - 1))) {
        return;
    }
    size_t amountLength = string_length(amount);
    if (amountLength > 0) {
        strcpy(__this__->amountTransaction, "000000000000");
        memcpy(__this__->amountTransaction + (12 - amountLength), amount, amountLength);
    }
}
uint8_t* transaction_getAmountTransaction(Transaction* const __this__) {
    return __this__ ? __this__->amountTransaction : NULL;
}

void transaction_setTrack2(Transaction* const __this__, const uint8_t* const track2) {
    ((__this__) && (string_hasContent(track2)) && (string_length(track2) <= (sizeof(__this__->track2) - 1)))
        ? strncpy(__this__->track2, track2, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->track2, track2))
        : NULL;
}
uint8_t* transaction_getTrack2(Transaction* const __this__) {
    return __this__ ? __this__->track2 : NULL;
}
void transaction_setEncryptedPin1(Transaction* const __this__, const uint8_t* const encryptedPin1) {
    ((__this__) && (string_hasContent(encryptedPin1)) && (string_length(encryptedPin1) <= (sizeof(__this__->encryptedPin1) - 1)))
        ? strncpy(__this__->encryptedPin1, encryptedPin1, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->encryptedPin1, encryptedPin1))
        : NULL;
}
uint8_t* transaction_getEncryptedPin1(Transaction* const __this__) {
    return __this__ ? __this__->encryptedPin1 : NULL;
}
void transaction_setReferenceNumber(Transaction* const __this__, const uint8_t* const referenceNumber) {
    ((__this__) && (string_hasContent(referenceNumber)) && (string_length(referenceNumber) <= (sizeof(__this__->referenceNumber) - 1)))
        ? strncpy(__this__->referenceNumber, referenceNumber, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->referenceNumber, referenceNumber))
        : NULL;
}
uint8_t* transaction_getReferenceNumber(Transaction* const __this__) {
    return __this__ ? __this__->referenceNumber : NULL;
}
void transaction_setTraceNumber(Transaction* const __this__, int32_t traceNumber) {
    ((__this__))
        ? (__this__->traceNumber = traceNumber)
        : NULL;
}
int32_t transaction_getTraceNumber(Transaction* const __this__) {
    return __this__ ? __this__->traceNumber : NULL;
}
void transaction_setGregorianDateTime(Transaction* const __this__, const DateTime* const gregorianDateTime) {
    ((__this__) && gregorianDateTime && dateTime_isValidDateTime(gregorianDateTime))
        ? dateTime_copy(&__this__->gregorianDateTime, gregorianDateTime)
        : NULL;
}
const DateTime* const transaction_getGregorianDateTime(Transaction* __this__) {
    return __this__ ? &__this__->gregorianDateTime : NULL;
}
void transaction_setSolarDateTime(Transaction* const __this__, const DateTime* const solarDateTime) {
    ((__this__) && solarDateTime && dateTime_isValidDateTime(solarDateTime))
        ? dateTime_copy(&__this__->solarDateTime, solarDateTime)
        : NULL;
}
const DateTime* const transaction_getSolarDateTime(Transaction* __this__) {
    return __this__ ? &__this__->solarDateTime : NULL;
}
void transaction_setResponseCode(Transaction* const __this__, int32_t responseCode) {
    ((__this__))
        ? __this__->responseCode = responseCode
        : NULL;
}
int32_t transaction_getResponseCode(Transaction* __this__) {
    return __this__ ? __this__->responseCode : -1;
}
void transaction_setCommunicationError(Transaction* const __this__, int32_t communicationError) {
    ((__this__))
        ? __this__->communicationError = communicationError
        : NULL;
}
int32_t transaction_getCommunicationError(Transaction* __this__) {
    return __this__ ? __this__->communicationError : -1;
}
void transaction_setField55(Transaction* __this__, char* field55) {
    if (!__this__ || !field55 || (string_length(field55) <= 0)) {
        return;
    }
    // string_copy(thisTransaction->field55, ARRAY_LENGTH(__this__->field55), field55);
    strcpy(__this__->field55, field55);
    return;
}
void transaction_setField56(Transaction* __this__, char* field56) {
    if (!__this__) {
        return;
    }
    if (!field56) {
        return;
    }
    if (string_length(field56) <= 0) {
        return;
    }
    // string_copy(__this__->field56, ARRAY_LENGTH(__this__->field56), field56);
    strcpy(__this__->field56, field56);
}
int transaction_kahroba_setApplicationId(Transaction* __this__, char* applicationId) {
    if (__this__ == NULL) {
        return -1;
    }
    if (applicationId == NULL) {
        return -2;
    }
    if (string_length(applicationId) <= 0) {
        return -3;
    }
    // string_concatenate(thisTransaction->kahroba.applicationId, ARRAY_LENGTH(thisTransaction->kahroba.applicationId), applicationId);
    strcpy(__this__->kahroba.applicationId, applicationId);
    return 0;
}
void transaction_kahroba_setBin(Transaction* __this__, uint8_t* bin) {
    if (!__this__ || !bin || string_length(bin) <= 0) {
        return;
    }
    memset(__this__->kahroba.bin, 0, sizeof(__this__->kahroba.bin));
    strncpy(__this__->kahroba.bin, bin, sizeof(__this__->kahroba.bin) - 1);
}
uint8_t* transaction_kahroba_getBin(Transaction* __this__) {
    if (__this__) {
        return __this__->kahroba.bin;
    }
    return NULL;
}
void transaction_kahroba_setLast4DigitsOfPan(Transaction* __this__, char* last4DigitsOfPan) {
    if (!__this__ || !last4DigitsOfPan || string_length(last4DigitsOfPan) <= 0) {
        return;
    }
    memset(__this__->kahroba.last4DigitsOfPan, 0, sizeof(__this__->kahroba.last4DigitsOfPan));
    strncpy(__this__->kahroba.last4DigitsOfPan, last4DigitsOfPan, sizeof(__this__->kahroba.last4DigitsOfPan) - 1);
}
char* transaction_kahroba_getLast4DigitsOfPan(Transaction* __this__) {
    if (transaction_isKahroba(__this__)) {
        return __this__->kahroba.last4DigitsOfPan;
    }
    return NULL;
}
void transaction_kahroba_setApplicationLable(Transaction* __this__, char* applicationLable) {
    if (!__this__ || !applicationLable || string_length(applicationLable) <= 0) {
        return;
    }
    memset(__this__->kahroba.applicationLable, 0, sizeof(__this__->kahroba.applicationLable));
    strncpy(__this__->kahroba.applicationLable, applicationLable, sizeof(__this__->kahroba.applicationLable) - 1);
}
char* transaction_kahroba_getApplicationLable(Transaction* __this__) {
    if (transaction_isKahroba(__this__)) {
        return __this__->kahroba.applicationLable;
    }
    return NULL;
}
int transaction_addField55(Transaction* __this__, char* field55) {
    if (!__this__ || !field55 || (string_length(field55) <= 0)) {
        return -1;
    }
    // string_concatenate(thisTransaction->field55, ARRAY_LENGTH(thisTransaction->field55), field55);
    strcat(__this__->field56, field55);
    return 0;
}
bool transaction_isKahroba(Transaction* __this__) {
    return (strlen(__this__->kahroba.applicationCryptogram) > 0) &&
           (strlen(__this__->kahroba.applicationId) > 0) &&
           (strlen(__this__->kahroba.randomNumber) > 0);
}
bool transaction_kahroba_getPinRequirement(Transaction* __this__) {
    return __this__ ? __this__->kahroba.pinRequirement : false;
}
void transaction_kahroba_setPinRequirement(Transaction* __this__, bool pinRequirement) {
    __this__ ? (__this__->kahroba.pinRequirement = pinRequirement) : NULL;
}

void transaction_setPurchaseId(Transaction* __this__, uint8_t* purchaseId) {
    if (!__this__ || string_isEmpty(purchaseId)) {
        return __this__ ? __this__ : NULL;
    }
    strncpy(__this__->purchase.id, purchaseId, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->purchase.id, purchaseId));
}
// void transaction_setPurchaseId(Transaction*__this__, uint8_t*purchaseId) {
//     if (!__this__ || string_isEmpty(purchaseId)) {
//         return __this__ ?  __this__:NULL;
//     }
//     memset(__this__->purchase.id,0,sizeof(__this__->purchase.id));
//     strncpy(__this__->purchase.id, purchaseId,STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->purchase.id, purchaseId));
// }
// uint8_t* transaction_getPurchaseId(Transaction*__this__) {
//     return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->purchase.id, NULL);
// }
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
short transaction_prepareGetTerminalInformation(int iTimeout, unsigned long ulOpCode) {
    Transaction transaction = {0};
    // unsigned long TradeTime = 0;
    // FUN_IN;
    if (
        (TT_CONSUMPTION != ulOpCode) &&
        (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) &&
        (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        return TY_ERR;
    }
    //================================================================
    transaction_reset(&transaction);
    // here

    //================================================================
    short sRC = CupTradeInit(iTimeout, ulOpCode);
    if (TY_OK != sRC) {
        return sRC;
    }
    //================================================================
    sRC = CupOpSum(iTimeout, 1, NULL, false);
    if (TY_OK != sRC) {
        // FUN_IN;
        return sRC;
    }
    //================================================================
    DeviceSleepEnDisableSet(false);
    //================================================================
    sRC = CupOpCardDeal(ulOpCode, false, iTimeout);
    if (TY_OK != sRC) {
        return sRC;
    }
    //================================================================

    sRC = CupOpTx8583Pack(OnlineTradeSetSendData, iTimeout);
    if (TY_OK != sRC) {
        return sRC;
    }
    //================================================================
    sRC = CupOpRx8583Pack(iTimeout, ulOpCode, OnlineTradeDealRecvData);
    if (TY_OK != sRC) {
        // �Ƿ����̳���
        IsFastRevert(iTimeout, ulOpCode);
        return sRC;
    }
    //================================================================
    CupOpResultDeal(ulOpCode, iTimeout);
    //================================================================
    uint8_t aucTemp[40];
    uint8_t aucBuf[128];
    memset(aucTemp, 0, sizeof(aucTemp));
    memset(aucBuf, 0, sizeof(aucBuf));
    memcpy(aucBuf, globalTradeRecord.aucSum, 6);
    BcdSum2AscSum(aucBuf, (char*)aucTemp);
    memset(aucBuf, 0, sizeof(aucBuf));
    sprintf((char*)aucBuf, "%s\n%s%s $\n%s", TIP_TRADE_OK, TIP_AMOUNT, aucTemp, TIP_PRINTING);

    MessageBox((char*)aucBuf, MB_CENTER | MB_COLOR_GREEN, 0);

    //================================================================
    ApiAddRec(&globalTradeRecord);
    //================================================================
    // AudioPlay(AUDIO_STR_AND_AMOUNT, (unsigned char *)aucTemp);
    //================================================================
    PrintReceipt();
    return sRC;
}
Transaction* const transaction_init(Transaction* const __this__, int8_t transactionIsoType) {
    if (!transaction_reset(__this__)) {
        return NULL;
    }
    //-----------------------------------------------------------------------------------------------------------------------
    __this__->cIsoMsgType = transactionIsoType;
    __this__->processCode = -1;
    __this__->responseCode = -1;
    __this__->communicationError = TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL;
    __this__->bIsReversal = false;
    strcpy(__this__->balance, "000000000000");

    transaction_setBalanceInquieryAccessableBalance(__this__, "000000000000");
    transaction_setBalanceInquieryRealBalance(__this__, "000000000000");
    //-----------------------------------------------------------------------------------------------------------------------
    switch (__this__->cIsoMsgType) {
        case isoGetTerminalInformation:
            __this__->traceNumber = 1;
            break;

        default:
            __this__->traceNumber = terminalConfig_transactionSetting_getCurrentTraceNumber() + 1;
            break;
    }

    terminalConfig_transactionSetting_setCurrentTraceNumber(__this__->traceNumber);
    terminalConfig_save();
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "__this__->traceNumber: %d\n", __this__->traceNumber);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "terminalConfig_transactionSetting_getCurrentTraceNumber(): %d\n", terminalConfig_transactionSetting_getCurrentTraceNumber());
    dateTime_getCurrentDateTime(&__this__->gregorianDateTime);
    dateTime_convertDateFromGregorianToPersian(&__this__->solarDateTime, &__this__->gregorianDateTime);
    //-----------------------------------------------------------------------------------------------------------------------
    string_hasContent(terminalConfig_getMainTerminalId()) ? strcpy(__this__->terminalId, terminalConfig_getMainTerminalId()) : NULL;
    string_hasContent(terminalConfig_getMainMerchantId()) ? strcpy(__this__->merchantId, terminalConfig_getMainMerchantId()) : NULL;
    // strcpy(__this__->terminalId, terminalConfig_getMainTerminalId());
    // strcpy(__this__->merchantId, terminalConfig_getMainMerchantId());
    //-----------------------------------------------------------------------------------------------------------------------
    uint8_t dateTimeString[14 + 1] = {0};
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->gregorianDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "gregorianDateTimeString: %s\n", dateTimeString);
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->solarDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "solarDateTimeString: %s\n", dateTimeString);
    //-----------------------------------------------------------------------------------------------------------------------
    return __this__;
}
Transaction* const transaction_initWithAmountAndTrack2(Transaction* const __this__, int8_t transactionIsoType, uint8_t* amount, uint8_t* track2) {
    if (transaction_init(__this__, transactionIsoType)) {
        transaction_setAmountTransaction(__this__, amount);
        transaction_setTrack2(__this__, track2);
    }
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__, NULL);
}

Transaction* transaction_getSampleTransaction(Transaction* __this__, uint8_t transactionIsoType, DateTime* gregorianDateTime, uint8_t* terminalId, uint8_t* merchantId, uint8_t* amount, uint8_t* track2, int32_t traceNumber, uint8_t* referenceNumber) {
    if (!__this__) {
        return NULL;
    }
    //-----------------------------------------------------------------------------------------------------------------------
    __this__->cIsoMsgType = transactionIsoType;
    __this__->processCode = -1;
    __this__->responseCode = -1;
    __this__->communicationError = TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL;
    __this__->bIsReversal = false;
    strcpy(__this__->balance, "000000000000");

    transaction_setBalanceInquieryAccessableBalance(__this__, "000000000000");
    transaction_setBalanceInquieryRealBalance(__this__, "000000000000");
    //-----------------------------------------------------------------------------------------------------------------------
    string_hasContent(terminalId) ? strcpy(__this__->terminalId, terminalId) : NULL;
    string_hasContent(merchantId) ? strcpy(__this__->merchantId, merchantId) : NULL;
    //-----------------------------------------------------------------------------------------------------------------------
    dateTime_getCurrentDateTime(&__this__->gregorianDateTime);
    dateTime_convertDateFromGregorianToPersian(&__this__->solarDateTime, &__this__->gregorianDateTime);
    //-----------------------------------------------------------------------------------------------------------------------
    uint8_t dateTimeString[14 + 1] = {0};
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->gregorianDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "gregorianDateTimeString: %s\n", dateTimeString);
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->solarDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "solarDateTimeString: %s\n", dateTimeString);
    //-----------------------------------------------------------------------------------------------------------------------
    transaction_setAmountTransaction(__this__, amount);
    //-----------------------------------------------------------------------------------------------------------------------
    transaction_setTrack2(__this__, track2);
    //-----------------------------------------------------------------------------------------------------------------------
    if (traceNumber <= terminalConfig_transactionSetting_getCurrentTraceNumber()) {
        __this__->traceNumber = terminalConfig_transactionSetting_getCurrentTraceNumber() + 1;
    } else {
        __this__->traceNumber = traceNumber;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "__this__->traceNumber: %d\n", __this__->traceNumber);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "terminalConfig_transactionSetting_getCurrentTraceNumber(): %d\n", terminalConfig_transactionSetting_getCurrentTraceNumber());
    //-----------------------------------------------------------------------------------------------------------------------
    transaction_setReferenceNumber(__this__, referenceNumber);
    //-----------------------------------------------------------------------------------------------------------------------
    return __this__;
}

Transaction* const transaction_getSampleTerminalInformation(Transaction* const __this__) {
    memset(__this__, 0, sizeof(Transaction));
    __this__->cIsoMsgType = isoGetTerminalInformation;  // 12;
    // __this__->messageTypeId = 0x0800;
    // __this__->processCode = 990000;

    __this__->traceNumber = terminalConfig_transactionSetting_getCurrentTraceNumber() + 1;
    terminalConfig_transactionSetting_setCurrentTraceNumber(__this__->traceNumber);
    terminalConfig_save();

    dateTime_getCurrentDateTime(&__this__->gregorianDateTime);
    dateTime_convertDateFromGregorianToPersian(&__this__->solarDateTime, &__this__->gregorianDateTime);
    uint8_t dateTimeString[14 + 1] = {0};
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->gregorianDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "dateTimeString: %s\n", dateTimeString);
    memset(dateTimeString, 0, sizeof(dateTimeString));
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->solarDateTime, dateTimeString, sizeof(dateTimeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "dateTimeString: %s\n", dateTimeString);
    return __this__;
}

bool transaction_bill_checkId(uint8_t* billId) {
    uint8_t szTmp[128] = {0};
    uint8_t szDigit[128] = {0};
    int32_t nCheckDigit = 0;
    int32_t i = 0;
    int32_t nCoef = 0;
    int32_t dCalc = 0;

    if (string_length(billId) == 0) {
        return false;
    }

    if ((szTmp[0] = billId[strlen(billId) - 1]) == 0x00) {
        return false;
    }

    nCheckDigit = atoi(szTmp);
    memcpy(szDigit, billId, strlen(billId) - 1);
    dCalc = 0;
    for (i = strlen(szDigit) - 1, nCoef = 2; i >= 0; --i, ++nCoef) {
        dCalc += (szDigit[i] - 0x30) * nCoef;
        if (nCoef == 7)
            nCoef = 1;
    }

    dCalc = dCalc % 11;
    dCalc = (dCalc < 2) ? 0 : 11 - dCalc;

    if (dCalc != nCheckDigit) {
        return false;
    }
    return true;
}
bool transaction_bill_checkPayId(uint8_t* billId, uint8_t* billPayId) {
    uint8_t lpszSub[128];
    uint8_t* pTemp;
    uint8_t szMain[256];

    strcpy(lpszSub, billId);
    pTemp = lpszSub;
    while (*pTemp == '0')
        pTemp++;
    strcpy(szMain, pTemp);

    strcpy(lpszSub, billPayId);

    pTemp = lpszSub;
    while (*pTemp == '0')
        pTemp++;

    strcat(szMain, pTemp);
    if (transaction_bill_checkId(szMain)) {
        return true;
    }

    return false;
}
uint8_t* transaction_bill_calculateAmount(uint8_t* thisBillPayId, uint8_t* outputAmount) {
    if (string_isEmpty(thisBillPayId) || !outputAmount) return outputAmount ? outputAmount : NULL;
    uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    memcpy(amount, thisBillPayId, strlen(thisBillPayId) - 5);
    strcat(amount, "000");
    strcpy(outputAmount, amount);
    return outputAmount;
}

uint8_t* transaction_getCardNumber(Transaction* __this__, uint8_t* outputCardNumber, size_t outputCardNumberTotalCapacity) {
    if (!__this__ || !outputCardNumber || outputCardNumberTotalCapacity - 1 < 19) {
        return outputCardNumber ? outputCardNumber : NULL;
    }

    // char deleimnatorCharacter;
    // switch (__this__->cIsoMsgType) {
    //     // case isoEmvFinancial:
    //     // case isoEmvVerify:
    //     // case isoEmvReversal:
    //     // 	deleimnatorCharacter = 'D';
    //     // 	break;
    //     default:
    //         deleimnatorCharacter = '=';
    //         break;
    // }
    // int nEqIndex;
    // char* lpEq = strchr(__this__->track2, deleimnatorCharacter);
    // if (lpEq) {
    //     nEqIndex = lpEq - __this__->track2;
    // } else {
    //     nEqIndex = 19;
    // }
    // strncpy(outputCardNumber, __this__->track2, nEqIndex);
    // outputCardNumber[nEqIndex] = '\0';
    // return outputCardNumber;

    int nEqIndex;
    char* lpEq;
    if ((lpEq = strchr(__this__->track2, '=')) || (lpEq = strchr(__this__->track2, 'D'))) {
        nEqIndex = lpEq - __this__->track2;
    } else {
        nEqIndex = 19;
    }
    strncpy(outputCardNumber, __this__->track2, nEqIndex);
    outputCardNumber[nEqIndex] = '\0';
    return outputCardNumber;
}
const uint8_t* transaction_getBankName(const Transaction* const __this__) {
    if (!__this__ || string_isEmpty(__this__->track2)) {
        return NULL;
    }
    //===========================================================================================
    uint8_t cardOrPan[19 + 1] = {0};
    transaction_getCardNumber(__this__, cardOrPan, ARRAY_LENGTH(cardOrPan));
    //===========================================================================================
    char sixFirstDigit[6 + 1] = {0};
    strncpy(sixFirstDigit, cardOrPan, 6);
    //===========================================================================================
    uint8_t* output = NULL;
    if (strcmp(sixFirstDigit, "16606") == 0) {
        output = systemLanguage_getString("بانک مرکزی", "Central Bank", "Banco Central");
    } else if (strcmp(sixFirstDigit, "502806") == 0 || strcmp(sixFirstDigit, "504706") == 0) {
        output = systemLanguage_getString("بانک شهر", "Shahr Bank", "Shahr Central");
    } else if (strcmp(sixFirstDigit, "502908") == 0) {
        output = systemLanguage_getString("توسعه تعاون", "Tosee va Taavon", "Tosee va Taavon");
    } else if (strcmp(sixFirstDigit, "502938") == 0) {
        output = systemLanguage_getString("دی", "Dey", "Dey");
    } else if (strcmp(sixFirstDigit, "589210") == 0) {
        output = systemLanguage_getString("سپه", "Sepah", "Sepah");
    } else if (strcmp(sixFirstDigit, "589463") == 0) {
        output = systemLanguage_getString("رفاه", "Refah", "Refah");
    } else if (strcmp(sixFirstDigit, "603769") == 0) {
        output = systemLanguage_getString("صادرات", "Saderat", "Saderat");
    } else if (strcmp(sixFirstDigit, "603770") == 0 || strcmp(sixFirstDigit, "639217") == 0) {
        output = systemLanguage_getString("کشاورزی", "Keshavarzi", "Keshavarzi");
    } else if (strcmp(sixFirstDigit, "603799") == 0) {
        output = systemLanguage_getString("ملی", "Melli", "Melli");
    } else if (strcmp(sixFirstDigit, "610433") == 0) {
        output = systemLanguage_getString("ملت", "Mellat", "Mellat");
    } else if (strcmp(sixFirstDigit, "621986") == 0) {
        output = systemLanguage_getString("سامان", "Saman", "Saman");
    } else if (strcmp(sixFirstDigit, "636214") == 0 || strcmp(sixFirstDigit, "186214") == 0) {
        output = systemLanguage_getString("آینده", "Ayandeh", "Ayandeh");
    } else if (strcmp(sixFirstDigit, "622106") == 0 || strcmp(sixFirstDigit, "627884") == 0 || strcmp(sixFirstDigit, "639194") == 0) {
        output = systemLanguage_getString("پارسیان", "Parsian", "Parsian");
    } else if (strcmp(sixFirstDigit, "627353") == 0 || strcmp(sixFirstDigit, "585983") == 0) {
        output = systemLanguage_getString("تجارت", "Tejarat", "Tejarat");
    } else if (strcmp(sixFirstDigit, "627381") == 0) {
        output = systemLanguage_getString("سپه(انصار سابق)", "Sepah(Previous Ansar)", "Sepah(Previous Ansar)");
    } else if (strcmp(sixFirstDigit, "627412") == 0) {
        output = systemLanguage_getString("اقتصاد نوین", "Eghtesad novin", "Eghtesad novin");
    } else if (strcmp(sixFirstDigit, "627488") == 0 || strcmp(sixFirstDigit, "502910") == 0) {
        output = systemLanguage_getString("کارآفرین", "Kar afarin", "Kar afarin");
    } else if (strcmp(sixFirstDigit, "627648") == 0 || strcmp(sixFirstDigit, "207177") == 0) {
        output = systemLanguage_getString("توسعه صادرات", "Export Development", "Desenvolvimento de Exportação");
    } else if (strcmp(sixFirstDigit, "627760") == 0) {
        output = systemLanguage_getString("پست بانک", "Post Bank", "Banco Postal");
    } else if (strcmp(sixFirstDigit, "627961") == 0) {
        output = systemLanguage_getString("صنعت و معدن", "Industry and Mine", "Indústria e Mina");
    } else if (strcmp(sixFirstDigit, "628023") == 0) {
        output = systemLanguage_getString("مسکن", "Maskan", "Maskan");
    } else if (strcmp(sixFirstDigit, "639346") == 0) {
        output = systemLanguage_getString("سینا", "Sina", "Sina");
    } else if (strcmp(sixFirstDigit, "639347") == 0 || strcmp(sixFirstDigit, "502229") == 0) {
        output = systemLanguage_getString("پاسارگارد", "Pasargad", "Pasargad");
    } else if (strcmp(sixFirstDigit, "639607") == 0) {
        output = systemLanguage_getString("سرمایه", "Fund", "Fundo");
    } else if (strcmp(sixFirstDigit, "628157") == 0) {
        output = systemLanguage_getString("اعتباری توسعه", "Tosee Credit", "Tosee Credit");
    } else if (strcmp(sixFirstDigit, "606373") == 0) {
        output = systemLanguage_getString("مهر ایران", "Mehr Iran", "Mehr Iran");
    } else if (strcmp(sixFirstDigit, "505416") == 0) {
        output = systemLanguage_getString("گردشگری", "Tourism", "Turismo");
    } else if (strcmp(sixFirstDigit, "505785") == 0) {
        output = systemLanguage_getString("ایران زمین", "Iran Zamin", "Iran Zamin");
    } else if (strcmp(sixFirstDigit, "639599") == 0 || strcmp(sixFirstDigit, "639591") == 0) {
        output = systemLanguage_getString("قوامین", "Ghavamin", "Ghavamin");
    } else if (strcmp(sixFirstDigit, "636795") == 0) {
        output = systemLanguage_getString("مرکزی", "Central", "Central");
    } else if (strcmp(sixFirstDigit, "639370") == 0) {
        output = systemLanguage_getString("سپه(مهر سابق)", "Sepah(Previous Mehr)", "Sepah(Previous Mehr)");
    } else if (strcmp(sixFirstDigit, "505801") == 0) {
        output = systemLanguage_getString("اعتباری کوثر", "Kowsar Credit", "Kowsar Credit");
    } else if (strcmp(sixFirstDigit, "606256") == 0) {
        output = systemLanguage_getString("اعتباری ملل", "Nations Credit", "Nations Credit");
    } else if (strcmp(sixFirstDigit, "636949") == 0) {
        output = systemLanguage_getString("سپه(حکمت سابق)", "Sepah(Previous Hekmat)", "Sepah(Previous Hekmat)");
    } else if (strcmp(sixFirstDigit, "504172") == 0) {
        output = systemLanguage_getString("رسالت", "Resalat", "Resalat");
    } else if (strcmp(sixFirstDigit, "505809") == 0 || strcmp(sixFirstDigit, "585947") == 0) {
        output = systemLanguage_getString("خاورمیانه", "Middle east", "Middle east");
    } else if (strcmp(sixFirstDigit, "507677") == 0) {
        output = systemLanguage_getString("اعتباری نور", "Noor Credit", "Noor Credit");
    } else if (strcmp(sixFirstDigit, "300033") == 0) {
        output = systemLanguage_getString("ایساکو", "Isaco", "Isaco");
    }
    return output;
}
//=======================================================================================================
uint8_t* transaction_toString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!__this__ || !outputString || (int64_t)outputStringTotalCapacity <= 0) {
        return outputString ? outputString : NULL;
    }

    uint8_t solarDateTimeString[14 + 1] = {0};
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->solarDateTime, solarDateTimeString, ARRAY_LENGTH(solarDateTimeString));
    uint8_t gregorianDateTimeString[14 + 1] = {0};
    dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->gregorianDateTime, gregorianDateTimeString, ARRAY_LENGTH(gregorianDateTimeString));

    sprintf(outputString,
            "Transaction[cIsoMsgType: %d], [merchantId: %s], [terminalId: %s], [traceNumber: %d], [referenceNumber: %s], [gregorianDateTime: %s], [solarDateTime: %s], [amount: %s], [track2: %s], [encryptedPin1: %s], [responseCode: %d]",
            __this__->cIsoMsgType,
            __this__->merchantId,
            __this__->terminalId,
            __this__->traceNumber,
            __this__->referenceNumber,
            gregorianDateTimeString,
            solarDateTimeString,
            //__this__->amount,
            __this__->amountTransaction,
            __this__->track2,
            __this__->encryptedPin1,
            __this__->responseCode);
    return outputString;
}
void transaction_debug(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, Transaction* __this__) {
    uint8_t toString[((DEBUG_BUFFER_LENGTH / 20) * 2) + 1] = {0};
    transaction_toString(__this__, toString, ARRAY_LENGTH(toString));
    debug_sendToCoolWatcher2(debugLevel, thisFile, thisFunction, thisLine, title, "%s", toString);
}
Transaction* transaction_clearEncryptedPin1(Transaction* outputTransaction, Transaction* __this__) {
    if (!outputTransaction || !__this__) {
        return outputTransaction ? outputTransaction : NULL;
    }
    memset(outputTransaction, 0, sizeof(Transaction));
    memmove(outputTransaction, __this__, sizeof(Transaction));
    memset(outputTransaction->encryptedPin1, 0, sizeof(outputTransaction->encryptedPin1));
    strcpy(outputTransaction->encryptedPin1, "XXXXXXXXXXXXXXXX");
    return outputTransaction;
}
bool transaction_isFinancial(Transaction* __this__) {
    bool result = false;
    if (__this__) {
        switch (__this__->cIsoMsgType) {
            case isoPurchaseFinancial:
            case isoBillFinancial:
            case isoVoucherFinancial:
            case isoTopupFinancial:
                result = true;
                break;
            default:
                break;
        }
    }
    return result;
}

bool transaction_isReversal(Transaction* __this__) {
    bool result = false;
    if (__this__) {
        switch (__this__->cIsoMsgType) {
            case isoPurchaseReversal:
            case isoPurchaseVerify:
            case isoBillVerify:
            case isoBillReversal:
            case isoVoucherVerify:
            case isoVoucherReversal:
            case isoTopupVerify:
            case isoTopupReversal:
                // case isoEmvReversal:
                // case isoEmvVerify:
                result = true;
                break;
            default:
                result = false;
                break;
        }
    }
    return result;
}
bool transaction_saveAtLastTransaction(Transaction* __this__) {
    if (!transaction_isFinancial(__this__)) {
        return false;
    }
    //=============================================================================================================================
    transaction_deleteLastTransaction();
    //	screen_icon_set(SCREEN_ICON_LOCK, SCREEN_ICON_DISABLE);//danger
    //=============================================================================================================================
    Transaction transaction = {0};
    transaction_clearEncryptedPin1(&transaction, __this__);
    transaction_debug(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __func__, __LINE__, "transaction to be saved: ", &transaction);
    bool resultOfSaving = fileManagement_writeByFileName(TRANSACTION_FILE_NAME_LAST_TRANSACTION, &transaction, sizeof(transaction));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "resultOfSaving: %s", string_boolalpha(resultOfSaving));
    return resultOfSaving;
}
bool transaction_hasCommunicationError(Transaction* __this__) {
    bool hasCommunicationErrorResult = true;
    if (__this__) {
        switch (__this__->communicationError) {
            case TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL:
                hasCommunicationErrorResult = false;  // false means is ok
            default:
                break;
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "hasCommunicationErrorResult: %s", string_boolalpha(hasCommunicationErrorResult));
    return hasCommunicationErrorResult;
}
bool transaction_isVerifyOrReversal(Transaction* __this__) {
    bool result = false;
    if (__this__) {
        switch (__this__->cIsoMsgType) {
            case isoPurchaseReversal:
            case isoPurchaseVerify:
            case isoBillVerify:
            case isoBillReversal:
            case isoVoucherVerify:
            case isoVoucherReversal:
            case isoTopupVerify:
            case isoTopupReversal:
                // case isoEmvVerify:
                // case isoEmvReversal:
                result = true;
                break;
            default:
                result = false;
                break;
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "result: %s", string_boolalpha(result));
    return result;
}

bool transaction_isOk(Transaction* __this__) {
    bool result = false;
    if (transaction_hasCommunicationError(__this__)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }

    switch (transaction_isVerifyOrReversal(__this__)) {
        case true: {
            switch (__this__->responseCode) {
                // case 80:
                // case 84:
                // case 5:
                case 91:
                case -1:
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
                    result = false;
                    break;
                default:
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
                    result = true;
                    break;
            }
        } break;
        case false: {
            switch (__this__->responseCode) {
                case 0:
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
                    result = true;
                    break;
                default:
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
                    result = false;
                    break;
            }
        } break;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "result: %s", string_boolalpha(result));
    return result;
}

TODO(must be checked)
bool transaction_isThereAnythingForSending(uint8_t* fileName) {
    bool fileExistanceStatus = fileManagement_isExistByFileName(fileName);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "fileExistanceStatus: %s", string_boolalpha(fileExistanceStatus));
    return fileExistanceStatus;
}

TODOVAR(Do exactly same error for communication error, because this is important to send verify or correction transaction)
bool transaction_shouldBeReversed(Transaction* __this__) {
    //============================================================================================================================
    switch (transaction_isFinancial(__this__)) {
        case true:
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "") break;
        case false:
            return false;
    }
    //============================================================================================================================
    switch (__this__->communicationError) {
        case TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL:  // there is no communication problem and transfer has been occurred successfully
            break;
            //========================================================================
        case TRANSACTION_COMMUNICATION_ERROR_IN_SENDING_DATA:
        case TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_DATA:
        case TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_TIMEOUT:
        case TRANSACTION_COMMUNICATION_ERROR_IN_UNPACKING_DATA_BAD_FORMAT:
            return true;
            //========================================================================
        default:
            return false;
            //========================================================================
    }
    //============================================================================================================================
    switch (__this__->responseCode) {
        case 91:
            break;
        default:
            return false;
    }
    //============================================================================================================================
    return true;
}
bool transaction_deleteLastTransaction() {
    return fileManagement_deleteByFileName(TRANSACTION_FILE_NAME_LAST_TRANSACTION);
}
bool transaction_isExistLastTransaction() {
    return fileManagement_isExistByFileName(TRANSACTION_FILE_NAME_LAST_TRANSACTION);
}
bool transaction_readLastTransaction(Transaction* outputTransaction) {
    bool result = false;
    if (outputTransaction) {
        Transaction transaction;
        transaction_reset(&transaction);
        if (result = fileManagement_readByFileName(TRANSACTION_FILE_NAME_LAST_TRANSACTION, &transaction, sizeof(Transaction))) {
            transaction_reset(outputTransaction);
            memmove(outputTransaction, &transaction, sizeof(Transaction));
        }
    }
    return result;
}
bool transaction_hasBeenPassedMoreThanOneDay(Transaction* __this__) {
    bool result = false;
    if (__this__) {
        DateTime currentGregorianDateTime = {0};
        dateTime_getCurrentDateTime(&currentGregorianDateTime);
        DateTime currentSolarDateTime = {0};
        dateTime_convertDateFromGregorianToPersian(&currentSolarDateTime, &currentGregorianDateTime);
        uint8_t stringOfCurrentSoalrDateTime[14 + 1] = {0};
        dateTime_toStringInFormatYyyyMmDdHhMmSs(&currentSolarDateTime, stringOfCurrentSoalrDateTime, ARRAY_LENGTH(stringOfCurrentSoalrDateTime));
        uint8_t stringOfTransactionSolarDateTime[14 + 1] = {0};
        dateTime_toStringInFormatYyyyMmDdHhMmSs(&__this__->solarDateTime, stringOfTransactionSolarDateTime, ARRAY_LENGTH(stringOfTransactionSolarDateTime));
        if (strncmp(stringOfCurrentSoalrDateTime, stringOfTransactionSolarDateTime, (4 /*year*/ + 2 /*month*/ + 2 /*day*/)) > 0) {
            result = true;
        }
    }
    return result;
}
Transaction* transaction_copy(Transaction* __this__, Transaction* output) {
    if (__this__ || output) {
        transaction_reset(output);
        memmove(output, __this__, sizeof(Transaction));
    }
    return output ? output : NULL;
}
bool transaction_copyFinancial(Transaction* __this__, Transaction* outputTransaction) {
    bool result = false;
    if (transaction_isFinancial(__this__) && outputTransaction) {
        //======================================================================================================================
        transaction_copy(__this__, outputTransaction);
        outputTransaction->responseCode = -1;
        outputTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL;
        //======================================================================================================================
        result = true;
        //======================================================================================================================
    }
    return result;
}

bool transaction_convertFinancialToVerify(Transaction* __this__, Transaction* outputVerifyTransaction) {
    bool result = false;
    if (result = transaction_copyFinancial(__this__, outputVerifyTransaction)) {
        switch (outputVerifyTransaction->cIsoMsgType) {
            case isoPurchaseFinancial:
                outputVerifyTransaction->cIsoMsgType = isoPurchaseVerify;
                break;
            case isoBillFinancial:
                outputVerifyTransaction->cIsoMsgType = isoBillVerify;
                break;
            case isoVoucherFinancial:
                outputVerifyTransaction->cIsoMsgType = isoVoucherVerify;
                break;
            case isoTopupFinancial:
                outputVerifyTransaction->cIsoMsgType = isoTopupVerify;
                break;
            default:
                result = false;
                break;
        }
        //======================================================================================================================
        if (!result) {
            transaction_reset(outputVerifyTransaction);
        }
    }
    return result;
}

bool transaction_convertFinancialToReversal(Transaction* __this__, Transaction* outputReversalTransaction) {
    bool result = false;
    if (result = transaction_copyFinancial(__this__, outputReversalTransaction)) {
        //======================================================================================================================
        switch (outputReversalTransaction->cIsoMsgType) {
            case isoPurchaseFinancial:
                outputReversalTransaction->cIsoMsgType = isoPurchaseReversal;
                break;
            case isoBillFinancial:
                outputReversalTransaction->cIsoMsgType = isoBillReversal;
                break;
            case isoVoucherFinancial:
                outputReversalTransaction->cIsoMsgType = isoVoucherReversal;
                break;
            case isoTopupFinancial:
                outputReversalTransaction->cIsoMsgType = isoTopupReversal;
                break;
            default:
                result = false;
                break;
        }
        //======================================================================================================================
        if (!result) {
            transaction_reset(outputReversalTransaction);
        }
        //======================================================================================================================
    }
    return result;
}
bool transaction_isValidTransactionType(int32_t transactionType) {
    return (isoBeg < transactionType && transactionType < isoEnd);
}

void transaction_setBillId(Transaction* const __this__, const uint8_t* const billId) {
    ((__this__) && (string_hasContent(billId)) && (string_length(billId) <= (sizeof(__this__->bill.id) - 1)))
        ? strncpy(__this__->bill.id, billId, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->bill.id, billId))
        : NULL;
}
uint8_t* transaction_getBillId(const Transaction* const __this__) {
    return __this__ ? __this__->bill.id : NULL;
}
bool transaction_checkBillId(const Transaction* const __this__) {
    if (!__this__ || string_isEmpty(__this__->bill.id)) {
        return false;
    }
    return transaction_bill_checkId(__this__->bill.id);
}
void transaction_setBillPayId(Transaction* const __this__, const uint8_t* const billPayId) {
    ((__this__) && (string_hasContent(billPayId)) && (string_length(billPayId) <= (sizeof(__this__->bill.payId) - 1)))
        ? strncpy(__this__->bill.payId, billPayId, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->bill.payId, billPayId))
        : NULL;
}
uint8_t* transaction_getBillPayId(const Transaction* const __this__) {
    return __this__ ? __this__->bill.payId : NULL;
}

bool transaction_checkBillPayId(const Transaction* const __this__) {
    if (!__this__ || string_isEmpty(__this__->bill.id) || string_isEmpty(__this__->bill.payId)) {
        return false;
    }
    return transaction_bill_checkPayId(__this__->bill.id, __this__->bill.payId);
}
bool transaction_calculateBillAmountFromPayId(const Transaction* const __this__) {
    if (!__this__ || string_isEmpty(__this__->bill.payId)) {
        return false;
    }
    uint8_t billAmount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    if (!transaction_bill_calculateAmount(__this__->bill.payId, billAmount)) {
        return false;
    }
    transaction_setAmountTransaction(__this__, billAmount);
    return true;
}
uint8_t* transaction_getBillName(Transaction* __this__) {
    uint8_t* p = NULL;
    if (!__this__ || string_isEmpty(__this__->bill.id)) {
        return p;
    }
    typedef enum {
        BILL_TYPE_WATER = '1',
        BILL_TYPE_ELECTRICITY = '2',
        BILL_TYPE_GAS = '3',
        BILL_TYPE_PHONE = '4',
        BILL_TYPE_MOBILE = '5',
        BILL_TYPE_SHAHRDARI = '6',
        BILL_TYPE_Fine = '9',
    } BillType;
    char szBillId[128] = {0};
    strcpy(szBillId, __this__->bill.id);
    char orgCode = szBillId[strlen(szBillId) - 2];
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "orgCode: %c", orgCode);
    switch (orgCode) {
        case BILL_TYPE_WATER:
            p = STRING_RESOURCE_BILL_WATER;
            break;
        case BILL_TYPE_ELECTRICITY:
            p = STRING_RESOURCE_BILL_ELECTRICITY;
            break;
        case BILL_TYPE_GAS:
            p = STRING_RESOURCE_BILL_GAS;
            break;
        case BILL_TYPE_PHONE:
            p = STRING_RESOURCE_BILL_TELEPHONE;
            break;
        case BILL_TYPE_MOBILE:
            p = STRING_RESOURCE_BILL_MOBILE;
            break;
        case BILL_TYPE_SHAHRDARI:
            p = STRING_RESOURCE_BILL_MUNICIPAL;
            break;
        case BILL_TYPE_Fine:
            p = STRING_RESOURCE_BILL_FINE;
            break;
        default:
            p = NULL;
            break;
    }
    return p;
}
uint8_t* transaction_getStringOfCommunicationError(Transaction* __this__) {
    uint8_t* p = NULL;
    if (__this__ && transaction_hasCommunicationError(__this__)) {
        switch (__this__->communicationError) {
            case TRANSACTION_COMMUNICATION_ERROR_IN_PACKING_DATA:
                p = STRING_RESOURCE_ERROR_IN_PACKING_DATA;
                break;

            case TRANSACTION_COMMUNICATION_ERROR_IN_NOT_ESTABLISHINING_CONNECTION:
                p = STRING_RESOURCE_ERROR_IN_NOT_ESTABLISHINING_CONNECTION;
                break;

            case TRANSACTION_COMMUNICATION_ERROR_IN_SENDING_DATA:
                p = STRING_RESOURCE_ERROR_IN_SENDING_DATA;
                break;

            case TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_TIMEOUT:
                p = STRING_RESOURCE_ERROR_IN_RECEIVING_TIMEOUT;

                break;

            case TRANSACTION_COMMUNICATION_ERROR_IN_UNPACKING_DATA_BAD_FORMAT:
                p = STRING_RESOURCE_ERROR_IN_UNPACKING_DATA_BAD_FORMAT;
                break;

            default:
                break;
        }
    }
    return p;
}
uint8_t* transaction_getStringOfresponseCode(Transaction* __this__) {
    uint8_t* p = NULL;
    if (__this__) {
        switch (__this__->responseCode) {
            case TRANSACTION_RESPONSE_CODE_00:
                p = STRING_RESOURCE_OPERATION_SUCCESSFULL;
                break;

            case TRANSACTION_RESPONSE_CODE_01:
                p = STRING_RESOURCE_REGARDLESS_OF_TRANSACTION;
                break;

            case TRANSACTION_RESPONSE_CODE_03:
                p = STRING_RESOURCE_INVALID_STORE_ACCEPTOR;
                break;
            case TRANSACTION_RESPONSE_CODE_05:
                p = STRING_RESOURCE_CARD_OR_CENTER_PROBLEM;
                break;
            case TRANSACTION_RESPONSE_CODE_07:
                p = STRING_RESOURCE_THE_TRANSACTION_WAS_MADE_ON_THE_FINANCIAL_DAY;
                break;
            case TRANSACTION_RESPONSE_CODE_09:
                p = STRING_RESOURCE_DEVICE_NOT_REGISTERED;
                break;
            case TRANSACTION_RESPONSE_CODE_10:
                p = STRING_RESOURCE_UNAUTHORIZED_NUMBER_OF_PURCHASES;
                break;
            case TRANSACTION_RESPONSE_CODE_12:
                p = STRING_RESOURCE_THE_AMOUNT_IS_NOT_CORRECT;
                break;
            case TRANSACTION_RESPONSE_CODE_13:
                p = STRING_RESOURCE_ACCOUNT_OVER_LIMIT;
                break;
            case TRANSACTION_RESPONSE_CODE_14:
                p = STRING_RESOURCE_INVALID_CARD_NUMBER;
                break;
            case TRANSACTION_RESPONSE_CODE_15:
                p = STRING_RESOURCE_INVALID_CARD_ISSUER;
                break;
            case TRANSACTION_RESPONSE_CODE_16:
                p = STRING_RESOURCE_TERMINAL_IS_INACTIVE;
                break;
            case TRANSACTION_RESPONSE_CODE_19:
                p = STRING_RESOURCE_RESUBMIT_THE_TRANSACTION;
                break;
            case TRANSACTION_RESPONSE_CODE_23:
                p = STRING_RESOURCE_UNACCEPTABLE_FEE;
                break;
            case TRANSACTION_RESPONSE_CODE_25:
                p = STRING_RESOURCE_THE_INVALIDITY_OF_THE_TERMINAL_OR_RECIEVER_CODE;
                break;
            case TRANSACTION_RESPONSE_CODE_30:
                p = STRING_RESOURCE_ERROR_IN_MESSAGE_FORMAT;
                break;
            case TRANSACTION_RESPONSE_CODE_31:
                p = STRING_RESOURCE_THE_RECIEVER_IS_NOT_SUPPORTED_BY_THE_SWITCH;
                break;
            case TRANSACTION_RESPONSE_CODE_33:
                p = STRING_RESOURCE_CARD_HAS_EXPIRED;
                break;
            case TRANSACTION_RESPONSE_CODE_34:
                p = STRING_RESOURCE_THE_CARD_HOLDER_IS_SUSPECTED_OF_FRAUD;
                break;
            case TRANSACTION_RESPONSE_CODE_38:
            case TRANSACTION_RESPONSE_CODE_75:
                p = STRING_RESOURCE_CARD_BLOCKED;
                break;
            case TRANSACTION_RESPONSE_CODE_39:
            case TRANSACTION_RESPONSE_CODE_42:
            case TRANSACTION_RESPONSE_CODE_52:
            case TRANSACTION_RESPONSE_CODE_53:
            case TRANSACTION_RESPONSE_CODE_54:
                p = STRING_RESOURCE_THE_CARD_IS_INVALID;
                break;

            case TRANSACTION_RESPONSE_CODE_40:
                p = STRING_RESOURCE_REQUESTED_OPERATION_IS_NOT_SUPPORTED;
                break;
            case TRANSACTION_RESPONSE_CODE_41:
                p = STRING_RESOURCE_THE_CARD_IS_MISSING;
                break;
            case TRANSACTION_RESPONSE_CODE_43:
                p = STRING_RESOURCE_THE_CARD_IS_STOLEN;
                break;
            case TRANSACTION_RESPONSE_CODE_78:
                p = STRING_RESOURCE_THE_CARD_IS_NOT_ACTIVE;
                break;
            case TRANSACTION_RESPONSE_CODE_44:
                p = STRING_RESOURCE_THE_BILL_IS_WRONG;
                break;
            case TRANSACTION_RESPONSE_CODE_48:
                p = STRING_RESOURCE_THE_BILL_HAS_ALREADY_BEEN_PAID;
                break;
            case TRANSACTION_RESPONSE_CODE_51:
                p = STRING_RESOURCE_INSUFFICIENT_INVENTORY;
                break;
            case TRANSACTION_RESPONSE_CODE_55:
                p = STRING_RESOURCE_INVALID_CARD_PASSWORD;
                break;
            case TRANSACTION_RESPONSE_CODE_56:
                p = STRING_RESOURCE_INVALID_CARD;
                break;
            case TRANSACTION_RESPONSE_CODE_57:
                p = STRING_RESOURCE_UNAUTHORIZED_TRANSACTION;
                break;
            case TRANSACTION_RESPONSE_CODE_58:
                p = STRING_RESOURCE_PERFORMING_THE_RELEVANT_TRANSACTION_IS_NOT_ALLOWED_BY_THE_PERFORMING_TERMINAL;
                break;
            case TRANSACTION_RESPONSE_CODE_59:
                p = STRING_RESOURCE_FUEL_LEVEL_NOT_ALLOWED;
                break;
            case TRANSACTION_RESPONSE_CODE_61:
                p = STRING_RESOURCE_TRANSACTION_AMOUNT_EXCEEDS_THE_LIMIT;
                break;
            case TRANSACTION_RESPONSE_CODE_62:
                p = STRING_RESOURCE_CARD_IS_RESTRICTED;
                break;
            case TRANSACTION_RESPONSE_CODE_63:
                p = STRING_RESOURCE_SECURITY_MEASURES_HAVE_BEEN_VIOLATED;
                break;
            case TRANSACTION_RESPONSE_CODE_64:
                p = STRING_RESOURCE_UNAUTHORIZED_AMOUNT;
                break;
            case TRANSACTION_RESPONSE_CODE_65:
                p = STRING_RESOURCE_THE_NUMBER_OF_TRANSACTION_REQUESTS_EXCEEDS_THE_LIMIT;
                break;
            case TRANSACTION_RESPONSE_CODE_66:
                p = STRING_RESOURCE_ACCOUNT_BLOCKED;
                break;
            case TRANSACTION_RESPONSE_CODE_71:
                p = STRING_RESOURCE_INVALID_VENDOR_NUMBER;
                break;
            case TRANSACTION_RESPONSE_CODE_72:
                p = STRING_RESOURCE_INVALID_TERMINAL_CUMBER;
                break;
            case TRANSACTION_RESPONSE_CODE_73:
                p = STRING_RESOURCE_NO_QUOTA;
                break;
            case TRANSACTION_RESPONSE_CODE_74:
                p = STRING_RESOURCE_INVALID_FUEL_CODE;
                break;

            case TRANSACTION_RESPONSE_CODE_76:
                p = STRING_RESOURCE_THE_CEILING_IS_NOT_ENOUGH;
                break;
            case TRANSACTION_RESPONSE_CODE_77:
                p = STRING_RESOURCE_FINANCIAL_DAY_IS_NOT_CORRECT;
                break;

            case TRANSACTION_RESPONSE_CODE_79:
                p = STRING_RESOURCE_ACCOUNT_LINKED_TO_AN_INVALID_CARD;
                break;
            case TRANSACTION_RESPONSE_CODE_80:
            case TRANSACTION_RESPONSE_CODE_84:
                p = STRING_RESOURCE_NO_RESPONSE_FROM_ISSUING_SWITCH;
                break;
            case TRANSACTION_RESPONSE_CODE_83:
                p = STRING_RESOURCE_THE_CENTER_IS_NOT_RESPONSIVE;
                break;
            case TRANSACTION_RESPONSE_CODE_85:
                p = STRING_RESOURCE_WRONG_CIRCULATION_CATEGORY;
                break;
            case TRANSACTION_RESPONSE_CODE_86:
                p = STRING_RESOURCE_ALREADY_CONFIGURED;
                break;
            case TRANSACTION_RESPONSE_CODE_89:
                p = STRING_RESOURCE_WRONG_TERMINAL_NUMBER;
                break;
            case TRANSACTION_RESPONSE_CODE_90:
            case TRANSACTION_RESPONSE_CODE_96:
            case TRANSACTION_RESPONSE_CODE_99:
                p = STRING_RESOURCE_OPERATION_FAILED;
                break;
            case TRANSACTION_RESPONSE_CODE_91:
                p = STRING_RESOURCE_NO_COMMUNICATION_WITH_THE_CENTER;
                break;
            case TRANSACTION_RESPONSE_CODE_92:
                p = STRING_RESOURCE_DECLARATION_INSTITUTIONS_ARE_NOT_VALID;
                break;
            case TRANSACTION_RESPONSE_CODE_93:
                p = STRING_RESOURCE_NO_RESPONSE_FROM_THE_SWITCH;
                break;
            case TRANSACTION_RESPONSE_CODE_94:
                p = STRING_RESOURCE_RECURRING_TRANSACTION;
                break;
            case TRANSACTION_RESPONSE_CODE_95:
                p = STRING_RESOURCE_RESUBMIT_CIRCULATION;
                break;
            case TRANSACTION_RESPONSE_CODE_97:
                p = STRING_RESOURCE_PERFORMING_KEY_CHANGE;
                break;
            default:
                p = STRING_RESOURCE_INVALID_OPERATION;
                break;
        }
    }
    return p;
}

bool transaction_getStringOfError(Transaction* __this__, uint8_t* outputString1, size_t outputString1TotalCapacity, uint8_t* outputString2, size_t outputString2TotalCapacity) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
    if (!__this__ || !outputString1 || ((int64_t)outputString1TotalCapacity - 1 <= 0) || !outputString2 || ((int64_t)outputString2TotalCapacity - 1 <= 0)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
        return false;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");

    uint8_t string1[150 + 1] = {0};
    uint8_t string2[150 + 1] = {0};

    switch (transaction_isOk(__this__)) {
        case true: {
            // strcpy(string1, STRING_RESOURCE_TRANSACTION_SUCCESSFULL);
        } break;

        case false: {
            // strcpy(string1, STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL);
            // strcat(string1, " ");
            // if (transaction_hasCommunicationError(__this__)) {
            //     strcat(string1, transaction_getStringOfCommunicationError(__this__));
            // } else {
            //     //--------------------------------------------------------------------------
            //     strcat(string1, STRING_RESOURCE_ERROR_CODE_WITH_QUOTATION_MARKS);
            //     strcat(string1, " ");
            //     uint8_t stringOfErrorCode[2 + 1] = {0};
            //     sprintf(stringOfErrorCode, "%02d", __this__->responseCode);
            //     strcat(string1, stringOfErrorCode);
            //     //--------------------------------------------------------------------------
            //     strcat(string2, transaction_getStringOfresponseCode(__this__));
            //     //--------------------------------------------------------------------------
            // }
            if (transaction_hasCommunicationError(__this__)) {
                strcpy(string1, transaction_getStringOfCommunicationError(__this__));
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");

            } else {
                //--------------------------------------------------------------------------
                strcpy(string1, STRING_RESOURCE_ERROR_CODE_WITH_QUOTATION_MARKS);
                strcat(string1, " ");
                uint8_t stringOfErrorCode[2 + 1] = {0};
                sprintf(stringOfErrorCode, "%02d", __this__->responseCode);
                strcat(string1, stringOfErrorCode);
                //--------------------------------------------------------------------------
                strcat(string2, transaction_getStringOfresponseCode(__this__));
                //--------------------------------------------------------------------------
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "");
            }
        } break;
    }
    bool result1 = string_hasCapacityFor(outputString1, outputString1TotalCapacity, string_length(string1));
    strcpy(outputString1, string1);
    bool result2 = string_hasCapacityFor(outputString2, outputString2TotalCapacity, string_length(string2));
    strcpy(outputString2, string2);
    bool hasWotenCompletelyDescriptions = result1 && result2;
    return hasWotenCompletelyDescriptions;
}
//=======================================================================================================================================
uint8_t* transaction_getAmountWithSeparator(uint8_t* outputAmountWithSepartor, size_t outputAmountWithSepartorTotalCapacity, const uint8_t* const amountWithoutSepartor) {
    if (!outputAmountWithSepartor || (((int64_t)outputAmountWithSepartorTotalCapacity - 1) < TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT) || string_isEmpty(amountWithoutSepartor)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputAmountWithSepartor, outputAmountWithSepartor, NULL);
    }
    return string_separateIndexesByCharacter(outputAmountWithSepartor, outputAmountWithSepartorTotalCapacity, amountWithoutSepartor, 3, ',');
}
uint8_t* transaction_getAmountWithoutLeftZeroes(uint8_t* outputAmountWithoutZeroes, size_t outputAmountWithoutZeroesTotalCapacity, const uint8_t* const inputAmountWithZeroes) {
    if (!inputAmountWithZeroes || !outputAmountWithoutZeroes || ((int64_t)outputAmountWithoutZeroesTotalCapacity <= 0)) {
        return outputAmountWithoutZeroes ? outputAmountWithoutZeroes : NULL;
    }
    string_removeLeftCharacters(inputAmountWithZeroes, outputAmountWithoutZeroes, outputAmountWithoutZeroesTotalCapacity, '0');
    return outputAmountWithoutZeroes;
}
uint8_t* transaction_getAmountWithSeparatorWithoutLeftZeroes(uint8_t* outputString, size_t outputStringTotalCapacity, const uint8_t* const amountWithLeftZeroes) {
    if (!outputString || (((int64_t)outputStringTotalCapacity - 1) < TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT) || string_isEmpty(amountWithLeftZeroes)) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "amountWithLeftZeroes: %s", amountWithLeftZeroes);
    uint8_t amountWithoutLeftZeroes[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    transaction_getAmountWithoutLeftZeroes(amountWithoutLeftZeroes, ARRAY_LENGTH(amountWithoutLeftZeroes), amountWithLeftZeroes);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "amountWithoutLeftZeroes: %s", amountWithoutLeftZeroes);
    uint8_t amountWithSeparator[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 4 /*for maxinimum separators*/ + 1] = {0};
    transaction_getAmountWithSeparator(amountWithSeparator, ARRAY_LENGTH(amountWithSeparator), amountWithoutLeftZeroes);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "amountWithSeparator: %s", amountWithSeparator);
    strcpy(outputString, amountWithSeparator);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "outputString: %s", outputString);
    return outputString;
}
//=======================================================================================================================================
void transaction_setVoucherAmount(Transaction* const __this__, const uint8_t* const amount) {
    if (!__this__ || !string_hasContent(amount) || (string_length(amount) > (sizeof(__this__->voucher.amount) - 1))) {
        return;
    }
    size_t amountLength = string_length(amount);
    if (amountLength > 0) {
        strcpy(__this__->voucher.amount, "000000000000");
        memcpy(__this__->voucher.amount + (12 - amountLength), amount, amountLength);
    }
}
uint8_t* transaction_getVoucherAmount(const Transaction* const __this__) {
    return __this__ ? __this__->voucher.amount : NULL;
}
void transaction_setVoucherOperator(Transaction* const __this__, const uint8_t* const operator) {
    if (!__this__ || !string_hasContent(operator) || (string_length(operator) > (sizeof(__this__->voucher.operator) - 1))) {
        return;
    }
    memset(__this__->voucher.operator, 0, sizeof(__this__->voucher.operator));
    strncpy(__this__->voucher.operator, operator, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->voucher.operator, operator));
}
uint8_t* transaction_getVoucherOperator(const Transaction* const __this__) {
    return __this__ ? __this__->voucher.operator: NULL;
}
uint8_t* transaction_getVoucherOperatorString(const Transaction* const __this__) {
    uint8_t* p = transaction_getVoucherOperator(__this__);
    if (string_hasContent(p)) {
        if (strcmp(TRANSACTION_OPERATOR_MCI, p) == 0) {
            p = STRING_RESOURCE_MCI;
        } else if (strcmp(TRANSACTION_OPERATOR_MTN, p) == 0) {
            p = STRING_RESOURCE_MTN;
        } else if (strcmp(TRANSACTION_OPERATOR_RIGHTEL, p) == 0) {
            p = STRING_RESOURCE_RIGHTEL;
        } else {
            p = STRING_RESOURCE_UNKNOWN;
        }
    }
    return p;
}
bool transaction_isVoucherOperatorMci(Transaction* __this__) {
    uint8_t* p = transaction_getVoucherOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_MCI, p) == 0));
}
bool transaction_isVoucherOperatorMtn(Transaction* __this__) {
    uint8_t* p = transaction_getVoucherOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_MTN, p) == 0));
}
bool transaction_isVoucherOperatorRightel(Transaction* __this__) {
    uint8_t* p = transaction_getVoucherOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_RIGHTEL, p) == 0));
}
void transaction_setVoucherSerialCode(Transaction* const __this__, const uint8_t* const serialCode) {
    if (!__this__ || !string_hasContent(serialCode) || (string_length(serialCode) > (sizeof(__this__->voucher.serialCode) - 1))) {
        return;
    }
    memset(__this__->voucher.serialCode, 0, sizeof(__this__->voucher.serialCode));
    strncpy(__this__->voucher.serialCode, serialCode, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->voucher.serialCode, serialCode));
}

uint8_t* transaction_getVoucherSerialCode(const Transaction* const __this__) {
    return __this__ ? __this__->voucher.serialCode : NULL;
}
void transaction_setVoucherChargeCode(Transaction* const __this__, const uint8_t* const chargeCode) {
    if (!__this__ || !string_hasContent(chargeCode) || (string_length(chargeCode) > (sizeof(__this__->voucher.chargeCode) - 1))) {
        return;
    }
    memset(__this__->voucher.chargeCode, 0, sizeof(__this__->voucher.chargeCode));
    strncpy(__this__->voucher.chargeCode, chargeCode, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->voucher.chargeCode, chargeCode));
}
uint8_t* transaction_getVoucherChargeCode(const Transaction* const __this__) {
    return __this__ ? __this__->voucher.chargeCode : NULL;
}
//=======================================================================================================================================
void transaction_setTopupAmount(Transaction* const __this__, const uint8_t* const amount) {
    if (!__this__ || !string_hasContent(amount) || (string_length(amount) > (sizeof(__this__->topup.amount) - 1))) {
        return;
    }
    size_t amountLength = string_length(amount);
    if (amountLength > 0) {
        strcpy(__this__->topup.amount, "000000000000");
        memcpy(__this__->topup.amount + (12 - amountLength), amount, amountLength);
    }
}
uint8_t* transaction_getTopupAmount(const Transaction* const __this__) {
    return __this__ ? __this__->topup.amount : NULL;
}
void transaction_setTopupOperator(Transaction* const __this__, const uint8_t* const operator) {
    if (!__this__ || !string_hasContent(operator) || (string_length(operator) > (sizeof(__this__->topup.operator) - 1))) {
        return;
    }
    memset(__this__->topup.operator, 0, sizeof(__this__->topup.operator));
    strncpy(__this__->topup.operator, operator, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->topup.operator, operator));
}
uint8_t* transaction_getTopupOperator(const Transaction* const __this__) {
    return __this__ ? __this__->topup.operator: NULL;
}

uint8_t* transaction_getTopupOperatorString(const Transaction* const __this__) {
    uint8_t* p = transaction_getTopupOperator(__this__);
    if (string_hasContent(p)) {
        if (strcmp(TRANSACTION_OPERATOR_MCI, p) == 0) {
            p = STRING_RESOURCE_MCI;
        } else if (strcmp(TRANSACTION_OPERATOR_MTN, p) == 0) {
            p = STRING_RESOURCE_MTN;
        } else if (strcmp(TRANSACTION_OPERATOR_RIGHTEL, p) == 0) {
            p = STRING_RESOURCE_RIGHTEL;
        } else {
            p = STRING_RESOURCE_UNKNOWN;
        }
    }
    return p;
}

void transaction_setTopupMobileNumber(Transaction* const __this__, const uint8_t* const mobileNumber) {
    if (!__this__ || !string_hasContent(mobileNumber) || (string_length(mobileNumber) > (sizeof(__this__->topup.mobileNumber) - 1))) {
        return;
    }
    memset(__this__->topup.mobileNumber, 0, sizeof(__this__->topup.mobileNumber));
    strncpy(__this__->topup.mobileNumber, mobileNumber, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->topup.mobileNumber, mobileNumber));
}
uint8_t* transaction_getTopupMobileNumber(const Transaction* const __this__) {
    return __this__ ? __this__->topup.mobileNumber : NULL;
}

bool transaction_isTopupOperatorMci(Transaction* __this__) {
    uint8_t* p = transaction_getTopupOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_MCI, p) == 0));
}
bool transaction_isTopupOperatorMtn(Transaction* __this__) {
    uint8_t* p = transaction_getTopupOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_MTN, p) == 0));
}
bool transaction_isTopupOperatorRightel(Transaction* __this__) {
    uint8_t* p = transaction_getTopupOperator(__this__);
    return (string_hasContent(p) && (strcmp(TRANSACTION_OPERATOR_RIGHTEL, p) == 0));
}
//==============================================================================================================================================
void transaction_setBalanceInquieryAccessableBalance(const Transaction* const __this__, uint8_t* accessableBalance) {
    if (!__this__ || !string_hasContent(accessableBalance) || (string_length(accessableBalance) > (sizeof(__this__->balanceInquiery.accessableBalance) - 1))) {
        return;
    }
    size_t amountLength = string_length(accessableBalance);
    if (amountLength > 0) {
        strcpy(__this__->balanceInquiery.accessableBalance, "000000000000");
        memcpy(__this__->balanceInquiery.accessableBalance + (12 - amountLength), accessableBalance, amountLength);
    }
}
uint8_t* transaction_getBalanceInquieryAccessableBalance(const Transaction* const __this__) {
    return __this__->balanceInquiery.accessableBalance;
}

void transaction_setBalanceInquieryRealBalance(const Transaction* const __this__, uint8_t* realBalance) {
    if (!__this__ || !string_hasContent(realBalance) || (string_length(realBalance) > (sizeof(__this__->balanceInquiery.realBalance) - 1))) {
        return;
    }
    size_t amountLength = string_length(realBalance);
    if (amountLength > 0) {
        strcpy(__this__->balanceInquiery.realBalance, "000000000000");
        memcpy(__this__->balanceInquiery.realBalance + (12 - amountLength), realBalance, amountLength);
    }
}
uint8_t* transaction_getBalanceInquieryRealBalance(const Transaction* const __this__) {
    return __this__->balanceInquiery.realBalance;
}
//==============================================================================================================================================
void transaction_setThe10LastTransactionsInquieryAccessableBalance(const Transaction* const __this__, uint8_t* accessableBalance) {
    if (!__this__ || !string_hasContent(accessableBalance) || (string_length(accessableBalance) > (sizeof(__this__->balanceInquiery.accessableBalance) - 1))) {
        return;
    }
    size_t amountLength = string_length(accessableBalance);
    if (amountLength > 0) {
        strcpy(__this__->the10LastTransactionsInquiery.accessableBalance, "000000000000");
        memcpy(__this__->the10LastTransactionsInquiery.accessableBalance + (12 - amountLength), accessableBalance, amountLength);
    }
}
uint8_t* transaction_getThe10LastTransactionsInquieryAccessableBalance(const Transaction* const __this__) {
    return __this__->the10LastTransactionsInquiery.accessableBalance;
}

void transaction_setThe10LastTransactionsInquieryRealBalance(const Transaction* const __this__, uint8_t* realBalance) {
    if (!__this__ || !string_hasContent(realBalance) || (string_length(realBalance) > (sizeof(__this__->balanceInquiery.realBalance) - 1))) {
        return;
    }
    size_t amountLength = string_length(realBalance);
    if (amountLength > 0) {
        strcpy(__this__->the10LastTransactionsInquiery.realBalance, "000000000000");
        memcpy(__this__->the10LastTransactionsInquiery.realBalance + (12 - amountLength), realBalance, amountLength);
    }
}
uint8_t* transaction_getThe10LastTransactionsInquieryRealBalance(const Transaction* const __this__) {
    return __this__->the10LastTransactionsInquiery.realBalance;
}
//==============================================================================================================================================
uint8_t* transaction_getTransactionOwnerAndTitleAndResult(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity, int32_t recieptOwner) {
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    //====================================================================================================================================================================
    uint8_t* p = STRING_EMPTY;
    //====================================================================================================================================================================
    p = reciept_getTransactionTitle(__this__);
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = STRING_RESOURCE_RECIEPT;
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getRecieptOwner(recieptOwner);
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = "-";
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    p = reciept_getTransactionResult(__this__);
    string_hasContent(p) ? strncpy(outputString + string_length(outputString), p, string_length(p)) : NULL;
    //====================================================================================================================================================================
    return p;
}
uint8_t* transaction_getCardNumberString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    // {
    //     size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &recieptSetting->printerFont);
    //     size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &recieptSetting->printerFont);
    //     size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont("\x20", &recieptSetting->printerFont);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //     //=====================================================================================================================================================================
    //     uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //     //=====================================================================================================================================================================
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "(fieldNameLength + fieldValueLength + spaceLength): %d", (fieldNameLength + fieldValueLength + spaceLength));
    //     strcpy(buffer, fieldName);
    //     while (fieldNameLength + fieldValueLength + spaceLength < 380) {
    //         strcat(buffer, "\x20");
    //         fieldNameLength += spaceLength;
    //         // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    //     }
    //     strcat(buffer, fieldValue);
    // }

    uint8_t title[64 + 1] = {0};
    //strcpy(title, STRING_RESOURCE_CARD);
    strcpy(title, transaction_getBankName(__this__));
    uint8_t temporaryCardNumber[19 + 1] = {0};
    transaction_getCardNumber(__this__, temporaryCardNumber, ARRAY_LENGTH(temporaryCardNumber));
    uint8_t value[19 + 1] = {0};

    if (string_length(temporaryCardNumber) == 16) {
        strncpy(value, temporaryCardNumber + 12, 4);
    } else {
        strncpy(value, temporaryCardNumber + 15, 4);
    }
    strncat(value, "**", string_length("**"));
    strncat(value, temporaryCardNumber, 6);
    // string_reverse(cardNumber);
    sprintf((char*)outputString, "%s %s", title, value);
    return outputString;
}

uint8_t* transaction_getTerminalIdAndTimeString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    // {
    //     size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &recieptSetting->printerFont);
    //     size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &recieptSetting->printerFont);
    //     size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont("\x20", &recieptSetting->printerFont);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //     //=====================================================================================================================================================================
    //     uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //     //=====================================================================================================================================================================
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "(fieldNameLength + fieldValueLength + spaceLength): %d", (fieldNameLength + fieldValueLength + spaceLength));
    //     strcpy(buffer, fieldName);
    //     while (fieldNameLength + fieldValueLength + spaceLength < 380) {
    //         strcat(buffer, "\x20");
    //         fieldNameLength += spaceLength;
    //         // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    //     }
    //     strcat(buffer, fieldValue);
    // }

    uint8_t title[64 + 1] = {0};
    strcpy(title, STRING_RESOURCE_TERMINAL_DATE);



    DateTime solarDateTime = {0};
    dateTime_convertDateFromGregorianToPersian(&solarDateTime, &__this__->gregorianDateTime);

   
    uint8_t timeString[64 + 1] = {0};
    dateTime_toStatndardFormat(&solarDateTime, timeString, ARRAY_LENGTH(timeString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "timeString: %s", timeString);
    uint8_t value[64+1]={0};
    sprintf(value, "%s-%s", transaction_getTerminalId(__this__), timeString);
    sprintf((char*)outputString, "%s %s", title, value);

    return outputString;
}

uint8_t* transactions_getTraceAndReferencenumberString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    // {
    //     size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &recieptSetting->printerFont);
    //     size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &recieptSetting->printerFont);
    //     size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont("\x20", &recieptSetting->printerFont);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //     //=====================================================================================================================================================================
    //     uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //     //=====================================================================================================================================================================
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "(fieldNameLength + fieldValueLength + spaceLength): %d", (fieldNameLength + fieldValueLength + spaceLength));
    //     strcpy(buffer, fieldName);
    //     while (fieldNameLength + fieldValueLength + spaceLength < 380) {
    //         strcat(buffer, "\x20");
    //         fieldNameLength += spaceLength;
    //         // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    //     }
    //     strcat(buffer, fieldValue);
    // }

    uint8_t title[64 + 1] = {0};
    strcpy(title, STRING_RESOURCE_TRACE_REFERENCE);
    uint8_t value[64 + 1] = {0};
    sprintf(value, "%d/%s", transaction_getTraceNumber(__this__), transaction_getReferenceNumber(__this__));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "value: %s", value);
    sprintf((char*)outputString, "%s %s", title, value);
    return outputString;
}

uint8_t* transactions_getAmountString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) {
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    // {
    //     size_t fieldNameLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldName, &recieptSetting->printerFont);
    //     size_t fieldValueLength = printer_getStringWidthBasedOnCurrentPrinterFont(fieldValue, &recieptSetting->printerFont);
    //     size_t spaceLength = printer_getStringWidthBasedOnCurrentPrinterFont("\x20", &recieptSetting->printerFont);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "fieldNameLength: %d, fieldValueLength: %d, spaceLength: %d", fieldNameLength, fieldValueLength, spaceLength);
    //     //=====================================================================================================================================================================
    //     uint8_t buffer[PRINTER_MAXIMUM_BUFFER_LENGHT + 1] = {0};
    //     //=====================================================================================================================================================================
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "(fieldNameLength + fieldValueLength + spaceLength): %d", (fieldNameLength + fieldValueLength + spaceLength));
    //     strcpy(buffer, fieldName);
    //     while (fieldNameLength + fieldValueLength + spaceLength < 380) {
    //         strcat(buffer, "\x20");
    //         fieldNameLength += spaceLength;
    //         // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_RECIEPT_VALUE, "");
    //     }
    //     strcat(buffer, fieldValue);
    // }

    uint8_t title[64 + 1] = {0};
    strcpy(title, STRING_RESOURCE_AMOUNT_RIALS);
    uint8_t amount[12 + 1] = {0};
    strcpy(amount, transaction_getAmount(__this__));
    uint8_t value[64 + 1] = {0};
    transaction_getAmountWithSeparatorWithoutLeftZeroes(value, ARRAY_LENGTH(value), amount);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTION_VALUE, "value: %s", value);
    sprintf((char*)outputString, "%s %s", title, value);
    return outputString;
}
//==============================================================================================================================================
uint8_t* transaction_getAmount(const Transaction* const __this__) {
    uint8_t* p = NULL;
    if (__this__) {
        switch (__this__->cIsoMsgType) {
            case isoBalanceInquiry:
            case isoPurchaseFinancial:
            case isoPurchaseVerify:
            case isoPurchaseReversal:
            case isoBillFinancial:
            case isoBillVerify:
            case isoBillReversal:

                p = __this__->amountTransaction;
                break;

            case isoVoucherFinancial:
            case isoVoucherVerify:
            case isoVoucherReversal:
                p = transaction_getVoucherAmount(__this__);
                break;

            case isoTopupFinancial:
            case isoTopupVerify:
            case isoTopupReversal:
                p = transaction_getTopupAmount(__this__);
                break;

            default:
                break;
        }
    }
    return p;
}
