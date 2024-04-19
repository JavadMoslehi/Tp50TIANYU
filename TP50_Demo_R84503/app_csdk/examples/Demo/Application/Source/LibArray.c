#include "LibArray.h"

size_t uint8Array_toHexString_1(int8_t* outputHexString, size_t outputHexStringTotalCapacity, uint8_t inputArray[], size_t inputArrayLength) {
    if (
        (!outputHexString) ||
        ((int64_t)outputHexStringTotalCapacity <= 0) ||
        (!inputArray) ||
        ((int64_t)inputArrayLength <= 0) ||
        ((int64_t)outputHexStringTotalCapacity - 1 < ((2 * ((int64_t)inputArrayLength))))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_LIBARRAY_VALUE, "");
            return 0;
    }
    memset(outputHexString, 0, outputHexStringTotalCapacity);
    size_t i;
    for (i = 0; (i < (inputArrayLength * 2)); i++) {
        uint8_t byte = 0x00;
        //-----------------------------------------------------------------------------------------------------------------------------
        byte = inputArray[i] >> 4;  // right nibble
        *(outputHexString + ((i * 2) + 0)) = (byte > 9) ? (byte - 10 + 'A') : (byte + '0');
        //-----------------------------------------------------------------------------------------------------------------------------
        byte = inputArray[i] & 0xF;  // left nibble
        *(outputHexString + ((i * 2) + 1)) = (byte > 9) ? (byte - 10 + 'A') : (byte + '0');
        //-----------------------------------------------------------------------------------------------------------------------------
    }
    *(outputHexString + i) = '\0';
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_LIBARRAY_VALUE, "i: %d, outputHexString: %s", i, outputHexString);
    return i;
}


size_t uint8Array_toHexString(int8_t* outputHexString, size_t outputHexStringTotalCapacity, uint8_t inputArray[], size_t inputArrayLength) {
    if (
        (!outputHexString) ||
        ((int64_t)outputHexStringTotalCapacity <= 0) ||
        (!inputArray) ||
        ((int64_t)inputArrayLength <= 0) ||
        ((int64_t)outputHexStringTotalCapacity - 1 <= 0)) {
        return 0;
    }
    memset(outputHexString, 0, outputHexStringTotalCapacity);
    outputHexStringTotalCapacity--;
    size_t i;
    size_t outputHexStringRealLength = 0;
    for (i = 0; (i < (inputArrayLength * 2)); i++) {
        uint8_t byte = 0x00;
        //-----------------------------------------------------------------------------------------------------------------------------
        if (outputHexStringTotalCapacity <= 0) {
            break;
        }
        byte = inputArray[i] >> 4;  // right nibble
        *(outputHexString + ((i * 2) + 0)) = (byte > 9) ? (byte - 10 + 'A') : (byte + '0');
        outputHexStringTotalCapacity--;
        outputHexStringRealLength++;
        //-----------------------------------------------------------------------------------------------------------------------------
        if (outputHexStringTotalCapacity <= 0) {
            break;
        }
        byte = inputArray[i] & 0xF;  // left nibble
        *(outputHexString + ((i * 2) + 1)) = (byte > 9) ? (byte - 10 + 'A') : (byte + '0');
        outputHexStringTotalCapacity--;
        outputHexStringRealLength++;
        //-----------------------------------------------------------------------------------------------------------------------------
    }
    *(outputHexString + outputHexStringRealLength) = '\0';
    return outputHexStringRealLength;
}