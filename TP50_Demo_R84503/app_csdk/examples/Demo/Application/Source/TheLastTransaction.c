#include "TheLastTransaction.h"



TheLastTransaction* theLastTransaction_reset(TheLastTransaction* __this__) {
    OPERATOR_TERNARY_CONDITIONAL(__this__, memset(__this__, 0, sizeof(TheLastTransaction)), NULL);
    return __this__;
}

void theLastTransaction_setDateTime(TheLastTransaction* __this__, uint8_t* dateTime) {
    if (__this__ && string_hasContent(dateTime)) {
        memset(__this__->dataTime, 0, sizeof(__this__->dataTime));
        strncpy(__this__->dataTime, dateTime, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->dataTime, dateTime));
    }
}
uint8_t* theLastTransaction_getDateTime(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->dataTime, NULL);
}

void theLastTransaction_setTitle(TheLastTransaction* __this__, uint8_t* title) {
    if (__this__ && string_hasContent(title)) {
        memset(__this__->title, 0, sizeof(__this__->title));
        strncpy(__this__->title, title, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->title, title));
    }
}
uint8_t* theLastTransaction_getTitle(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->title, NULL);
}

void theLastTransaction_setOperationType1(TheLastTransaction* __this__, uint8_t* operationType1) {
    if (__this__ && string_hasContent(operationType1)) {
        memset(__this__->operationType1, 0, sizeof(__this__->operationType1));
        strncpy(__this__->operationType1, operationType1, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType1, operationType1));
    }
}
uint8_t* theLastTransaction_getOperationType1(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType1, NULL);
}

void theLastTransaction_setOperationType1Amount(TheLastTransaction* __this__, uint8_t* operationType1Amount) {
    if (__this__ && string_hasContent(operationType1Amount)) {
        memset(__this__->operationType1Amount, 0, sizeof(__this__->operationType1Amount));
        strncpy(__this__->operationType1Amount, operationType1Amount, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType1Amount, operationType1Amount));
    }
}
uint8_t* theLastTransaction_getOperationType1Amount(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType1Amount, NULL);
}

void theLastTransaction_setOperationType2(TheLastTransaction* __this__, uint8_t* operationType2) {
    if (__this__ && string_hasContent(operationType2)) {
        memset(__this__->operationType2, 0, sizeof(__this__->operationType2));
        strncpy(__this__->operationType2, operationType2, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType2, operationType2));
    }
}
uint8_t* theLastTransaction_getOperationType2(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType2, NULL);
}
void theLastTransaction_setOperationType2Amount(TheLastTransaction* __this__, uint8_t* operationType2Amount) {
    if (__this__ && string_hasContent(operationType2Amount)) {
        memset(__this__->operationType2Amount, 0, sizeof(__this__->operationType2Amount));
        strncpy(__this__->operationType2Amount, operationType2Amount, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType2Amount, operationType2Amount));
    }
}
uint8_t* theLastTransaction_getOperationType2Amount(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType2Amount, NULL);
}
void theLastTransaction_setRFU(TheLastTransaction* __this__, uint8_t* rfu) {
    if (__this__ && string_hasContent(rfu)) {
        memset(__this__->rfu, 0, sizeof(__this__->rfu));
        strncpy(__this__->rfu, rfu, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->rfu, rfu));
    }
}
uint8_t* theLastTransaction_getRFU(TheLastTransaction* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->rfu, NULL);
}

size_t theLastTransaction_parseHexString(TheLastTransaction outputTheLastTransactionArray[], size_t outputTheLastTransactionArrayTotalCapacity, uint8_t* inputHexString) {
    size_t outputTheLastTransactionArrayRealLength = 0;
    if (!outputTheLastTransactionArray || ((int64_t)outputTheLastTransactionArrayTotalCapacity <= 0) || string_isEmpty(inputHexString)) {
        return outputTheLastTransactionArrayRealLength;
    }
    

    uint8_t asciiString[DEBUG_BUFFER_LENGTH + 1] = {0};
    string_convertHexStringToAsciiString(asciiString, ARRAY_LENGTH(asciiString), inputHexString);
    size_t asciiStringTraverser = 0;
    for (size_t i = 0; string_hasContent(asciiString + asciiStringTraverser); i++) {
        if (outputTheLastTransactionArrayTotalCapacity > 0) {
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->dataTime, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->dataTime) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->dataTime) - 1;
            //============================================================================================================================================================================
            uint8_t stringLength[2 + 1] = {0};
            strncpy(stringLength, asciiString + asciiStringTraverser, sizeof(stringLength) - 1);
            asciiStringTraverser += sizeof(stringLength) - 1;
            strncpy((outputTheLastTransactionArray + i)->title, asciiString + asciiStringTraverser, atoi(stringLength));
            asciiStringTraverser += atoi(stringLength);
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->operationType1, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->operationType1) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType1) - 1;
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->operationType1Amount, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->operationType1Amount) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType1Amount) - 1;
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->operationType2, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->operationType2) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType2) - 1;
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->operationType2Amount, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->operationType2Amount) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType2Amount) - 1;
            //============================================================================================================================================================================
            strncpy((outputTheLastTransactionArray + i)->rfu, asciiString + asciiStringTraverser, sizeof((outputTheLastTransactionArray + i)->rfu) - 1);
            asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->rfu) - 1;
            //============================================================================================================================================================================
            outputTheLastTransactionArrayTotalCapacity--;
            outputTheLastTransactionArrayRealLength++;
            //============================================================================================================================================================================
        } else {
            break;
        }
    }
    return outputTheLastTransactionArrayRealLength;
}

uint8_t* theLastTransaction_toString(TheLastTransaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity, bool simpleFormatStatus) {
    uint8_t* completeFormatString = "TheLastTransaction[dateTime: %s], [title: %s], [operationType1: %s], [operationType1Amount: %s], [operationType2: %s], [operationType2Amount: %s], [rfu: %s]";
    uint8_t* simpleFormatString = "%s%s%s%s%s%s%s";
    if (!__this__ || !outputString || ((int64_t)outputStringTotalCapacity <= 0)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    uint8_t* formatString = OPERATOR_TERNARY_CONDITIONAL(simpleFormatStatus, simpleFormatString, completeFormatString);
    sprintf(outputString, formatString,
            __this__->dataTime,
            __this__->title,
            __this__->operationType1,
            __this__->operationType1Amount,
            __this__->operationType2,
            __this__->operationType2Amount,
            __this__->rfu);
    return outputString;
}
