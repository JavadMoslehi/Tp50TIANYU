#include "SimpleTlv.h"
SimpleTlv* const simpleTlv_reset(SimpleTlv* const __this__) {
    if (__this__) {
        __this__->tag = 0;
        __this__->length = 0;
        memset(__this__->value, 0, sizeof(__this__->value));
    }
    return __this__;
}
void simpleTlv_setTag(SimpleTlv* const __this__, uint64_t tag) {
    if (__this__) {
        __this__->tag = tag;
    }
}
uint64_t simpleTlv_getTag(SimpleTlv* const __this__) {
    return __this__ ? (__this__->tag) : 0;
}
void simpleTlv_setLength(SimpleTlv* const __this__, uint64_t length) {
    if (__this__) {
        __this__->length = length;
    }
}
uint64_t simpleTlv_getLength(SimpleTlv* const __this__) {
    return __this__ ? __this__->length : 0;
}
void simpleTlv_setValue(SimpleTlv* const __this__, uint8_t inputValue[], uint64_t inputValueLength) {
    if (__this__ && inputValue && (((int64_t)inputValueLength) > 0)) {
        size_t lengthCanBeCopied = (inputValueLength > (sizeof(__this__->value) - 1)) ? (sizeof(__this__->value) - 1) : inputValueLength;
        memset(__this__->value, 0, sizeof(__this__->value));
        __this__->length = lengthCanBeCopied;
        // memmove(__this__->value, inputValue, lengthCanBeCopied);
        strncpy(__this__->value, inputValue, lengthCanBeCopied);
    }
}
size_t simpleTlv_getValue(SimpleTlv* const __this__, uint8_t outputValue[], uint64_t outputValueTotalLength) {    
    size_t outputValueRealLength = 0;
    if (__this__ && outputValue && (simpleTlv_getLength(__this__) > 0) && outputValue && ((int64_t)outputValueTotalLength > 0)) {
        memset(outputValue, 0, outputValueTotalLength);
        size_t lengthCanBeCopied = (outputValueTotalLength > simpleTlv_getLength(__this__)) ? simpleTlv_getLength(__this__) : outputValueTotalLength;
        memmove(outputValue, __this__->value, lengthCanBeCopied);
        outputValueRealLength = lengthCanBeCopied;
    }
    return outputValueRealLength;
}
SimpleTlv* simpleTlv_simpleTlv(SimpleTlv* __this__, uint64_t tag, uint64_t length, uint8_t value[]) {    
    if (__this__ && tag > 0 && length > 0 && value) {
        simpleTlv_reset(__this__);
        simpleTlv_setTag(__this__, tag);
        // simpleTlv_setLength(__this__, length);
        simpleTlv_setValue(__this__, value, length);
    }
    return __this__;
}
//=============================================================================================================================================
static char uint8_t_toHexString(unsigned char* outputHexString, uint8_t inputCharacter) {    
    //// UCHAR_MAX = 0xFF or 255
    // if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
    //     return -1;
    // }
    sprintf(outputHexString, "%02hhX", inputCharacter);
    outputHexString[1 * 2] = '\0';
    return 0;
}
static char uint16_t_toHexString(unsigned char* outputHexString, uint16_t inputShort) {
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
static char uint32_t_toHexString(unsigned char* outputHexString, uint32_t inputInteger) {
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
static char uint64_t_toHexString(unsigned char* outputHexString, uint64_t inputLongLong) {    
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
//=============================================================================================================================================
uint8_t* simpleTlv_toString(SimpleTlv* __this__, uint8_t* outputString, size_t outputStringTotalLength) {    
    if (!__this__ || !outputString || outputStringTotalLength <= 0) {
        return outputString ? outputString : NULL;
    }
    memset(outputString,0,outputStringTotalLength);
    outputStringTotalLength--;//for null character
    //============================================================================================================
    if (0 < simpleTlv_getTag(__this__) && simpleTlv_getTag(__this__) <= 0xFF) {
        if (outputStringTotalLength >= (sizeof(uint8_t)*2)) {
            uint8_t_toHexString(outputString + string_length(outputString), simpleTlv_getTag(__this__));
            outputStringTotalLength -= (sizeof(uint8_t)*2);
        } else {
            return outputString;
        }
    } else if (0x0100 <= simpleTlv_getTag(__this__) && simpleTlv_getTag(__this__) <= 0xFFFF) {
        if (outputStringTotalLength >= (sizeof(uint16_t)*2)) {
            uint16_t_toHexString(outputString + string_length(outputString), simpleTlv_getTag(__this__));
            outputStringTotalLength -= (sizeof(uint16_t)*2);
        } else {
            return outputString;
        }
    } else if (0x00010000 <= simpleTlv_getTag(__this__) && simpleTlv_getTag(__this__) <= 0xFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint32_t)*2)) {
            uint32_t_toHexString(outputString + string_length(outputString), simpleTlv_getTag(__this__));
            outputStringTotalLength -= (sizeof(uint32_t)*2);
        } else {
            return outputString;
        }
    } else if (0x0000000100000000 <= simpleTlv_getTag(__this__) && simpleTlv_getTag(__this__) <= 0xFFFFFFFFFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint64_t)*2)) {
            uint64_t_toHexString(outputString + string_length(outputString), simpleTlv_getTag(__this__));
            outputStringTotalLength -= (sizeof(uint64_t)*2);
        } else {
            return outputString;
        }
    }
    //============================================================================================================
    if (0 < simpleTlv_getLength(__this__) && simpleTlv_getLength(__this__) <= 0xFF) {
        if (outputStringTotalLength >= (sizeof(uint8_t)*2)) {
            uint8_t_toHexString(outputString + string_length(outputString), simpleTlv_getLength(__this__));
            outputStringTotalLength -= (sizeof(uint8_t)*2);
        } else {
            return outputString;
        }
    } else if (0x0100 <= simpleTlv_getLength(__this__) && simpleTlv_getLength(__this__) <= 0xFFFF) {
        if (outputStringTotalLength >= (sizeof(uint16_t)*2)) {
            uint16_t_toHexString(outputString + string_length(outputString), simpleTlv_getLength(__this__));
            outputStringTotalLength -= (sizeof(uint16_t)*2);
        } else {
            return outputString;
        }
    } else if (0x00010000 <= simpleTlv_getLength(__this__) && simpleTlv_getLength(__this__) <= 0xFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint32_t)*2)) {
            uint32_t_toHexString(outputString + string_length(outputString), simpleTlv_getLength(__this__));
            outputStringTotalLength -= (sizeof(uint32_t)*2);
        } else {
            return outputString;
        }
    } else if (0x0000000100000000 <= simpleTlv_getLength(__this__) && simpleTlv_getLength(__this__) <= 0xFFFFFFFFFFFFFFFF) {
        if (outputStringTotalLength >= (sizeof(uint64_t)*2)) {
            uint64_t_toHexString(outputString + string_length(outputString), simpleTlv_getLength(__this__));
            outputStringTotalLength -= (sizeof(uint64_t)*2);
        } else {
            return outputString;
        }
    }
    //============================================================================================================
    if (outputStringTotalLength >= __this__->length ) {
        // unsignedCharArray_convertToHexString(outputString + string_length(outputString), thisSimpleTlv->value, thisSimpleTlv->length);
        strncpy(outputString + string_length(outputString), __this__->value, __this__->length);
        outputStringTotalLength -= __this__->length;
    }
    //============================================================================================================
    return outputString;
}
uint8_t* simpleTlvArray_toString(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint8_t* outputString, size_t outputStringTotalLength) {
    if (!__thisArray__ || ((int64_t)__thisArrayLength__) <= 0 || !outputString || outputStringTotalLength <= 0) {
        return outputString ? outputString : NULL;
    }
    size_t outputStringLength = string_length(outputString);
    size_t i;
    for (i = 0; i < __thisArrayLength__; i++) {
        if ((outputStringTotalLength - outputStringLength) == 0) {
            break;
        }
        simpleTlv_toString(&__thisArray__[i], outputString + outputStringLength, outputStringTotalLength - 1 - outputStringLength);
        outputStringLength = string_length(outputString);
    }
    return outputString;
}
SimpleTlv* simpleTlv_copy(SimpleTlv* __this__, SimpleTlv* input) {
    if (!__this__) return NULL;
    input ? memmove(__this__, input, sizeof(SimpleTlv)) : NULL;
    return __this__;
}
// negative result means    __this__ < input
// zero result means        __this__ == input
// positive result means    __this__ > input
int32_t simpleTlv_compare(SimpleTlv* __this__, SimpleTlv* input) {
    if (__this__ == NULL && input == NULL) return 0;
    if (__this__ == NULL && input != NULL) return -1;
    if (__this__ != NULL && input == NULL) return 1;
    return memcmp(__this__, input, sizeof(SimpleTlv));
}
bool simpleTlv_equals(SimpleTlv* __this__, SimpleTlv* input) {    
    return (simpleTlv_compare(__this__, input) == 0);
}
size_t simpleTlvArray_setTagLengthValueAtIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index, uint64_t tag, uint64_t length, uint8_t value[]) {
    if (!__thisArray__) return -1;
    if (((int64_t)__thisArrayTotalLength__) <= 0) return -1;
    if (0 > ((int64_t)index) || ((int64_t)index) > __thisArrayTotalLength__) return -1;
    if (!value) return -1;
    simpleTlv_simpleTlv(&__thisArray__[index], tag, length, value);
    return index;
}
size_t simpleTlvArray_setSimpleTlvAtIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index, SimpleTlv* input) {
    if (!__thisArray__) return -1;
    if (((int64_t)__thisArrayTotalLength__) <= 0) return -1;
    if (0 > ((int64_t)index) || ((int64_t)index) > __thisArrayTotalLength__) return -1;
    if (!input) return -1;
    simpleTlv_copy(&__thisArray__[index], input);
    return index;
}
size_t simpleTlvArray_resetIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index) {
    if (!__thisArray__) return -1;
    if (((int64_t)__thisArrayTotalLength__) <= 0) return -1;
    if (0 > ((int64_t)index) || ((int64_t)index) > __thisArrayTotalLength__) return -1;
    simpleTlv_reset(&__thisArray__[index]);
    return index;
}
//======================================================================================================================================
bool simpleTlv_parseAsciiStringByTagHexString(SimpleTlv* __this__, uint8_t* inputAsciiStringOfSimpleTlv, size_t index, uint8_t* searchTagHexString) {
    if (!__this__ || string_isEmpty(inputAsciiStringOfSimpleTlv) || ((int64_t)index) < 0 || string_isEmpty(inputAsciiStringOfSimpleTlv + index) || string_isEmpty(searchTagHexString) || !string_isHexaDecimal(searchTagHexString)) {
        return false;
    }
    memset(__this__, 0, sizeof(SimpleTlv));
    //==============================================================================================================================
    int64_t foundIndex = string_indexOfStringFromIndex(inputAsciiStringOfSimpleTlv, index, searchTagHexString);
    if (foundIndex >= 0) {
        //==============================================================================================================================
        uint8_t hexStringTag[2 + 1] = {0};
        strncpy(hexStringTag, inputAsciiStringOfSimpleTlv + foundIndex, 2);
        if (string_length(hexStringTag) && string_isHexaDecimal(hexStringTag)) {
            simpleTlv_setTag(__this__, string_convertHexStringToUint64(hexStringTag));
        } else {
            return false;
        }
        //==============================================================================================================================
        uint8_t hexStringLength[2 + 1] = {0};
        strncpy(hexStringLength, inputAsciiStringOfSimpleTlv + foundIndex + string_length(hexStringTag), 2);
        if (string_length(hexStringLength) && string_isHexaDecimal(hexStringLength)) {
            simpleTlv_setLength(__this__, string_convertHexStringToUint64(hexStringLength));
        } else {
            return false;
        }
        //==============================================================================================================================
        uint8_t stringValue[SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE + 1] = {0};
        strncpy(stringValue, inputAsciiStringOfSimpleTlv + foundIndex + string_length(hexStringTag) + string_length(hexStringLength), simpleTlv_getLength(__this__));
        if (string_length(stringValue)) {
            simpleTlv_setValue(__this__, inputAsciiStringOfSimpleTlv + foundIndex + string_length(hexStringTag) + string_length(hexStringLength), simpleTlv_getLength(__this__));
        } else {
            return false;
        }
        //==============================================================================================================================
        return true;
    }
    return false;
}
size_t simpleTlvArray_parseHexStringOfSimpleTlvByTagHexStringArray(SimpleTlv __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputHexStringOfSimpleTlv, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) {    
    size_t __thisArrayLength__ = 0;
    if (!__thisArray__ || (int64_t)__thisArrayTotalCapacity__ <= 0 || string_isEmpty(inputHexStringOfSimpleTlv) || !string_isHexaDecimal(inputHexStringOfSimpleTlv) || !inputSearchTagHexStringArray || inputSearchTagHexStringArrayLength <= 0) {
        return __thisArrayLength__;
    }
    //================================================================================================================================
    size_t i;
    //================================================================================================================================
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (!string_isHexaDecimal(inputSearchTagHexStringArray[i])) {
            return __thisArrayLength__;
        }
    }
    //================================================================================================================================
    uint8_t inputAsciiString[SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE + 1] = {0};
    string_convertHexStringToAsciiString(inputAsciiString, ARRAY_LENGTH(inputAsciiString), inputHexStringOfSimpleTlv);
    //================================================================================================================================
    int64_t index = 0;
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (__thisArrayTotalCapacity__ <= 0) {
            break;
        }
        if (simpleTlv_parseAsciiStringByTagHexString(&__thisArray__[__thisArrayLength__], inputAsciiString, index, inputSearchTagHexStringArray[i])) {
            index += 2 + 2 + simpleTlv_getLength(&__thisArray__[__thisArrayLength__]);
            __thisArrayLength__++;
            __thisArrayTotalCapacity__--;
        } else {
            break;
        }
    }
    //================================================================================================================================
    return __thisArrayLength__;
}
size_t simpleTlvArray_parseAsciiStringOfSimpleTlvByTagHexStringArray(SimpleTlv __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputAsciiString, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) {
    size_t __thisArrayLength__ = 0;
    if (!__thisArray__ || (int64_t)__thisArrayTotalCapacity__ <= 0 || string_isEmpty(inputAsciiString) || !inputSearchTagHexStringArray || inputSearchTagHexStringArrayLength <= 0) {
        return __thisArrayLength__;
    }
    //================================================================================================================================
    size_t i;
    //================================================================================================================================
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (!string_isHexaDecimal(inputSearchTagHexStringArray[i])) {
            return __thisArrayLength__;
        }
    }
    //================================================================================================================================
    int64_t index = 0;
    for (i = 0; i < inputSearchTagHexStringArrayLength; i++) {
        if (__thisArrayTotalCapacity__ <= 0) {
            break;
        }
        if (simpleTlv_parseAsciiStringByTagHexString(&__thisArray__[__thisArrayLength__], inputAsciiString, index, inputSearchTagHexStringArray[i])) {
            index += 2 + 2 + simpleTlv_getLength(&__thisArray__[__thisArrayLength__]);
            __thisArrayLength__++;
            __thisArrayTotalCapacity__--;
        } else {
            break;
        }
    }
    //================================================================================================================================
    return __thisArrayLength__;
}
int64_t simpleTlvArray_findSimpleTlvByTagValue(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint64_t searchTagValue){
    int64_t foundIndex = -1;
    if (!__thisArray__ || (int64_t)__thisArrayLength__ <= 0) {
        return foundIndex;
    }
    for (size_t i = 0; i < __thisArrayLength__; i++)    {
        if (simpleTlv_getTag(&__thisArray__[i]) == searchTagValue) {
            foundIndex = i;
            break;
        }
    }
    return foundIndex;
}
int64_t simpleTlvArray_findSimpleTlvByTagHexString(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint8_t* searchTagHexString){
    if (!__thisArray__ || (int64_t)__thisArrayLength__ <= 0 || string_isEmpty(searchTagHexString) || !string_isHexaDecimal(searchTagHexString)) {
        return -1;
    }
    return simpleTlvArray_findSimpleTlvByTagValue(__thisArray__, __thisArrayLength__, string_convertHexStringToUint64(searchTagHexString));
}
