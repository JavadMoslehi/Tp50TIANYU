#include "EcdTlv.h"

EcdTlv* const ecdTlv_reset(EcdTlv* const thisEcdTlv) {
    if (thisEcdTlv) {
        thisEcdTlv->tag = 0;
        thisEcdTlv->length = 0;
        memset(thisEcdTlv->value, 0, sizeof(thisEcdTlv->value));
    }
    return thisEcdTlv;
}
void ecdTlv_setTag(EcdTlv* const thisEcdTlv, uint64_t tag) {
    if (thisEcdTlv) {
        thisEcdTlv->tag = tag;
    }
}
uint64_t ecdTlv_getTag(EcdTlv* const thisEcdTlv) {
    return thisEcdTlv ? (thisEcdTlv->tag) : 0;
}
void ecdTlv_setLength(EcdTlv* const thisEcdTlv, uint64_t length) {
    if (thisEcdTlv) {
        thisEcdTlv->length = length;
    }
}
uint64_t ecdTlv_getLength(EcdTlv* const thisEcdTlv) {
    return thisEcdTlv ? thisEcdTlv->length : 0;
}
void ecdTlv_setValue(EcdTlv* const thisEcdTlv, uint8_t inputValue[], uint64_t inputValueLength) {
    if (thisEcdTlv && inputValue && (((int64_t)inputValueLength) > 0)) {
        size_t lengthCanBeCopied = (inputValueLength > (sizeof(thisEcdTlv->value) - 1)) ? (sizeof(thisEcdTlv->value) - 1) : inputValueLength;
        memset(thisEcdTlv->value, 0, sizeof(thisEcdTlv->value));
        thisEcdTlv->length = lengthCanBeCopied;
        // memmove(thisEcdTlv->value, inputValue, lengthCanBeCopied);
        strncpy(thisEcdTlv->value, inputValue, lengthCanBeCopied);
    }
}
size_t ecdTlv_getValue(EcdTlv* const thisEcdTlv, uint8_t outputValue[], uint64_t outputValueTotalLength) {
    size_t outputValueRealLength = 0;
    if (thisEcdTlv && outputValue && (ecdTlv_getLength(thisEcdTlv) > 0) && outputValue && ((int64_t)outputValueTotalLength > 0)) {
        memset(outputValue, 0, outputValueTotalLength);
        size_t lengthCanBeCopied = (outputValueTotalLength > ecdTlv_getLength(thisEcdTlv)) ? ecdTlv_getLength(thisEcdTlv) : outputValueTotalLength;
        memmove(outputValue, thisEcdTlv->value, lengthCanBeCopied);
        outputValueRealLength = lengthCanBeCopied;
    }
    return outputValueRealLength;
}
EcdTlv* ecdTlv_ecdTlv(EcdTlv* thisEcdTlv, uint64_t tag, uint64_t length, uint8_t value[]) {
    if (thisEcdTlv && tag > 0 && length > 0 && value) {
        ecdTlv_reset(thisEcdTlv);
        ecdTlv_setTag(thisEcdTlv, tag);
        // ecdTlv_setLength(thisEcdTlv, length);
        ecdTlv_setValue(thisEcdTlv, value, length);
    }
    return thisEcdTlv;
}

static char uint8_convertToHexString(unsigned char* outputHexString, uint8_t inputCharacter) {
    //// UCHAR_MAX = 0xFF or 255
    // if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
    //     return -1;
    // }
    sprintf(outputHexString, "%02hhX", inputCharacter);
    outputHexString[1 * 2] = '\0';
    return 0;
}
static char uint16_convertToHexString(unsigned char* outputHexString, uint16_t inputShort) {
    // // SHRT_MAX = 0xFFFF or 65535
    // if (0 > inputShort || inputShort > USHRT_MAX) {
    //     return -1;
    // }
    switch (sizeof(inputShort)) {
        case 2:
            sprintf(outputHexString, "%04hX", inputShort);
            break;
        case 4:
            sprintf(outputHexString, "%08hX", inputShort);
            break;
    }
    return 0;
}
static char uint32_convertToHexString(unsigned char* outputHexString, uint32_t inputInteger) {
    // // UINT_MAX = 0xFFFFFFFF or 4294967295
    // if (0 > inputInteger || inputInteger > UINT_MAX) {
    //     return -1;
    // }
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf(outputHexString, "%04X", inputInteger);
            break;
        case 4:
            sprintf(outputHexString, "%08X", inputInteger);
            break;
    }
    return 0;
}
static char uint64_convertToHexString(unsigned char* outputHexString, uint64_t inputLongLong) {
    // // ULLONG_MAX = 0xFFFFFFFFFFFFFFFF
    // if (0 > inputLongLong || inputLongLong > ULLONG_MAX) {
    //     return -1;
    // }

    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf(outputHexString, "%016llX", inputLongLong);
            break;
        case 10:
            sprintf(outputHexString, "%020llX", inputLongLong);
            break;
    }
    return 0;
}

uint8_t* ecdTlv_toString(EcdTlv* thisEcdTlv, uint8_t* outputString, size_t outputStringTotalLength) {
    if (!thisEcdTlv || !outputString || outputStringTotalLength <= 0) {
        return outputString ? outputString : NULL;
    }
    memset(outputString, 0, outputStringTotalLength);
    outputStringTotalLength--;  // for null character
    //============================================================================================================
    if (0 < ecdTlv_getTag(thisEcdTlv) && ecdTlv_getTag(thisEcdTlv) <= 0xFF) {
        if (outputStringTotalLength >= (sizeof(uint8_t) * 2)) {
            uint8_convertToHexString(outputString + string_length(outputString), ecdTlv_getTag(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint8_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x0100 <= ecdTlv_getTag(thisEcdTlv) && ecdTlv_getTag(thisEcdTlv) <= 0xFFFF) {
        if (outputStringTotalLength >= (sizeof(uint16_t) * 2)) {
            uint16_convertToHexString(outputString + string_length(outputString), ecdTlv_getTag(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint16_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x00010000 <= ecdTlv_getTag(thisEcdTlv) && ecdTlv_getTag(thisEcdTlv) <= 0xFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint32_t) * 2)) {
            uint32_convertToHexString(outputString + string_length(outputString), ecdTlv_getTag(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint32_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x0000000100000000 <= ecdTlv_getTag(thisEcdTlv) && ecdTlv_getTag(thisEcdTlv) <= 0xFFFFFFFFFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint64_t) * 2)) {
            uint64_convertToHexString(outputString + string_length(outputString), ecdTlv_getTag(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint64_t) * 2);
        } else {
            return outputString;
        }
    }
    //============================================================================================================
    if (0 < ecdTlv_getLength(thisEcdTlv) && ecdTlv_getLength(thisEcdTlv) <= 0xFF) {
        if (outputStringTotalLength >= (sizeof(uint8_t) * 2)) {
            uint8_convertToHexString(outputString + string_length(outputString), ecdTlv_getLength(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint8_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x0100 <= ecdTlv_getLength(thisEcdTlv) && ecdTlv_getLength(thisEcdTlv) <= 0xFFFF) {
        if (outputStringTotalLength >= (sizeof(uint16_t) * 2)) {
            uint16_convertToHexString(outputString + string_length(outputString), ecdTlv_getLength(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint16_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x00010000 <= ecdTlv_getLength(thisEcdTlv) && ecdTlv_getLength(thisEcdTlv) <= 0xFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint32_t) * 2)) {
            uint32_convertToHexString(outputString + string_length(outputString), ecdTlv_getLength(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint32_t) * 2);
        } else {
            return outputString;
        }
    } else if (0x0000000100000000 <= ecdTlv_getLength(thisEcdTlv) && ecdTlv_getLength(thisEcdTlv) <= 0xFFFFFFFFFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint64_t) * 2)) {
            uint64_convertToHexString(outputString + string_length(outputString), ecdTlv_getLength(thisEcdTlv));
            outputStringTotalLength -= (sizeof(uint64_t) * 2);
        } else {
            return outputString;
        }
    }
    //============================================================================================================
    if (outputStringTotalLength >= thisEcdTlv->length) {
        // unsignedCharArray_convertToHexString(outputString + string_length(outputString), thisEcdTlv->value, thisEcdTlv->length);
        strncpy(outputString + string_length(outputString), thisEcdTlv->value, thisEcdTlv->length);
        outputStringTotalLength -= thisEcdTlv->length;
    }
    //============================================================================================================
    return outputString;
}
uint8_t* ecdTlvArray_toString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* outputString, size_t outputStringTotalLength) {
    if (!thisEcdTlvArray || ((int64_t)thisEcdTlvArrayLength) <= 0 || !outputString || outputStringTotalLength <= 0) {
        return outputString ? outputString : NULL;
    }
    size_t outputStringLength = string_length(outputString);
    size_t i;
    for (i = 0; i < thisEcdTlvArrayLength; i++) {
        if ((outputStringTotalLength - outputStringLength) == 0) {
            break;
        }
        ecdTlv_toString(&thisEcdTlvArray[i], outputString + outputStringLength, outputStringTotalLength - 1 - outputStringLength);
        outputStringLength = string_length(outputString);
    }
    return outputString;
}
EcdTlv* ecdTlv_copy(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv) {
    if (!thisEcdTlv) return NULL;
    inputEcdTlv ? memmove(thisEcdTlv, inputEcdTlv, sizeof(EcdTlv)) : NULL;
    return thisEcdTlv;
}
// negative result means thisEcdTlv < inputEcdTlv
// zero result means thisEcdTlv == inputEcdTlv
// positive result means thisEcdTlv > inputEcdTlv
int32_t ecdTlv_compare(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv) {
    if (thisEcdTlv == NULL && inputEcdTlv == NULL) return 0;
    if (thisEcdTlv == NULL && inputEcdTlv != NULL) return -1;
    if (thisEcdTlv != NULL && inputEcdTlv == NULL) return 1;
    return memcmp(thisEcdTlv, inputEcdTlv, sizeof(EcdTlv));
}
bool ecdTlv_equals(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv) {
    return (ecdTlv_compare(thisEcdTlv, inputEcdTlv) == 0);
}

size_t ecdTlvArray_setTagLengthValueAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, uint64_t tag, uint64_t length, uint8_t value[]) {
    if (!thisEcdTlvArray) return -1;
    if (((int64_t)thisEcdTlvArrayTotalLength) <= 0) return -2;
    if (0 > ((int64_t)thisEcdTlvArrayIndex) || ((int64_t)thisEcdTlvArrayIndex) > thisEcdTlvArrayTotalLength) return -3;
    if (!value) return -4;
    ecdTlv_ecdTlv(&thisEcdTlvArray[thisEcdTlvArrayIndex], tag, length, value);
    return thisEcdTlvArrayIndex;
}

size_t ecdTlvArray_setEcdTlvAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, EcdTlv* inputEcdTlv) {
    if (!thisEcdTlvArray) return -1;
    if (((int64_t)thisEcdTlvArrayTotalLength) <= 0) return -2;
    if (0 > ((int64_t)thisEcdTlvArrayIndex) || ((int64_t)thisEcdTlvArrayIndex) > thisEcdTlvArrayTotalLength) return -3;
    if (!inputEcdTlv) return -4;
    ecdTlv_copy(&thisEcdTlvArray[thisEcdTlvArrayIndex], inputEcdTlv);
    return thisEcdTlvArrayIndex;
}
size_t ecdTlvArray_resetIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex) {
    if (!thisEcdTlvArray) return -1;
    if (((int64_t)thisEcdTlvArrayTotalLength) <= 0) return -2;
    if (0 > ((int64_t)thisEcdTlvArrayIndex) || ((int64_t)thisEcdTlvArrayIndex) > thisEcdTlvArrayTotalLength) return -3;
    ecdTlv_reset(&thisEcdTlvArray[thisEcdTlvArrayIndex]);
    return thisEcdTlvArrayIndex;
}
//======================================================================================================================================
bool ecdTlv_parseAsciiStringByTagHexString(EcdTlv* thisEcdTlv, uint8_t* inputAsciiStringOfEcdTlv, size_t index, uint8_t* searchTagHexString) {
    if (!thisEcdTlv || string_isEmpty(inputAsciiStringOfEcdTlv) || ((int64_t)index) < 0 || string_isEmpty(inputAsciiStringOfEcdTlv + index) || string_isEmpty(searchTagHexString) || !string_isHexaDecimal(searchTagHexString)) {
        return false;
    }
    memset(thisEcdTlv, 0, sizeof(EcdTlv));
    //==============================================================================================================================
    int64_t foundIndex = string_indexOfStringFromIndex(inputAsciiStringOfEcdTlv, index, searchTagHexString);
    if (foundIndex >= 0) {
        //==============================================================================================================================
        uint8_t hexStringTag[2 + 1] = {0};
        strncpy(hexStringTag, inputAsciiStringOfEcdTlv + foundIndex, 2);
        if (string_length(hexStringTag) && string_isHexaDecimal(hexStringTag)) {
            ecdTlv_setTag(thisEcdTlv, string_convertHexStringToUint64(hexStringTag));
        } else {
            return false;
        }
        //==============================================================================================================================
        uint8_t hexStringLength[2 + 1] = {0};
        strncpy(hexStringLength, inputAsciiStringOfEcdTlv + foundIndex + string_length(hexStringTag), 2);
        if (string_length(hexStringLength) && string_isHexaDecimal(hexStringLength)) {
            ecdTlv_setLength(thisEcdTlv, string_convertHexStringToUint64(hexStringLength));
        } else {
            return false;
        }
        //==============================================================================================================================
        uint8_t stringValue[ECDTLV_MAXIMUM_LENGTH_OF_VALUE + 1] = {0};
        strncpy(stringValue, inputAsciiStringOfEcdTlv + foundIndex + string_length(hexStringTag) + string_length(hexStringLength), ecdTlv_getLength(thisEcdTlv));
        if (string_length(stringValue)) {
            ecdTlv_setValue(thisEcdTlv, inputAsciiStringOfEcdTlv + foundIndex + string_length(hexStringTag) + string_length(hexStringLength), ecdTlv_getLength(thisEcdTlv));
        } else {
            return false;
        }
        //==============================================================================================================================
        return true;
    }
    return false;
}
size_t ecdTlvArray_parseHexStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputHexStringOfEcdTlv, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) {
    size_t thisEcdTlvArrayLength = 0;
    if (!thisEcdTlvArray || (int64_t)thisEcdTlvArrayTotalCapacity <= 0 || string_isEmpty(inputHexStringOfEcdTlv) || !string_isHexaDecimal(inputHexStringOfEcdTlv) || !inputSearchTagHexStringArray || inputSearchTagHexStringArrayLength <= 0) {
        return thisEcdTlvArrayLength;
    }
    //================================================================================================================================
    size_t i;
    //================================================================================================================================
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (!string_isHexaDecimal(inputSearchTagHexStringArray[i])) {
            return thisEcdTlvArrayLength;
        }
    }
    //================================================================================================================================
    uint8_t inputAsciiString[ECDTLV_MAXIMUM_LENGTH_OF_VALUE + 1] = {0};
    string_convertHexStringToAsciiString(inputAsciiString, ARRAY_LENGTH(inputAsciiString), inputHexStringOfEcdTlv);
    //================================================================================================================================
    int64_t index = 0;
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (thisEcdTlvArrayTotalCapacity <= 0) {
            break;
        }
        if (ecdTlv_parseAsciiStringByTagHexString(&thisEcdTlvArray[thisEcdTlvArrayLength], inputAsciiString, index, inputSearchTagHexStringArray[i])) {
            index += 2 + 2 + ecdTlv_getLength(&thisEcdTlvArray[thisEcdTlvArrayLength]);
            thisEcdTlvArrayLength++;
            thisEcdTlvArrayTotalCapacity--;
        } else {
            break;
        }
    }
    //================================================================================================================================
    return thisEcdTlvArrayLength;
}
size_t ecdTlvArray_parseAsciiStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputAsciiString, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) {
    size_t thisEcdTlvArrayLength = 0;
    if (!thisEcdTlvArray || (int64_t)thisEcdTlvArrayTotalCapacity <= 0 || string_isEmpty(inputAsciiString) || !inputSearchTagHexStringArray || inputSearchTagHexStringArrayLength <= 0) {
        return thisEcdTlvArrayLength;
    }
    //================================================================================================================================
    size_t i;
    //================================================================================================================================
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (!string_isHexaDecimal(inputSearchTagHexStringArray[i])) {
            return thisEcdTlvArrayLength;
        }
    }
    //================================================================================================================================
    int64_t index = 0;
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (thisEcdTlvArrayTotalCapacity <= 0) {
            break;
        }
        if (ecdTlv_parseAsciiStringByTagHexString(&thisEcdTlvArray[thisEcdTlvArrayLength], inputAsciiString, index, inputSearchTagHexStringArray[i])) {
            index += 2 + 2 + ecdTlv_getLength(&thisEcdTlvArray[thisEcdTlvArrayLength]);
            thisEcdTlvArrayLength++;
            thisEcdTlvArrayTotalCapacity--;
        } else {
            break;
        }
    }
    //================================================================================================================================
    return thisEcdTlvArrayLength;
}

int64_t ecdTlvArray_findEcdTlvByTagValue(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint64_t searchTagValue) {
    int64_t foundIndex = -1;
    if (!thisEcdTlvArray || (int64_t)thisEcdTlvArrayLength <= 0) {
        return foundIndex;
    }
    for (size_t i = 0; i < thisEcdTlvArrayLength; i++) {
        if (ecdTlv_getTag(&thisEcdTlvArray[i]) == searchTagValue) {
            foundIndex = i;
            break;
        }
    }
    return foundIndex;
}
int64_t ecdTlvArray_findEcdTlvByTagHexString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* searchTagHexString) {
    if (!thisEcdTlvArray || (int64_t)thisEcdTlvArrayLength <= 0 || string_isEmpty(searchTagHexString) || !string_isHexaDecimal(searchTagHexString)) {
        return -1;
    }
    return ecdTlvArray_findEcdTlvByTagValue(thisEcdTlvArray, thisEcdTlvArrayLength, string_convertHexStringToUint64(searchTagHexString));
}
