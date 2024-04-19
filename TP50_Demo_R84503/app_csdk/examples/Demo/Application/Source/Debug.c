#include "Debug.h"



void debug_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t* description, ...) {
#ifndef REALEASE
    //------------------------------------------------------------------------------------------------------------------------------
    if (debugLevel) {
        //------------------------------------------------------------------------------------------------------------------------------
        char location[200] = {0};
        strcpy(location, "(");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t file[80 + 1] = {0};
        string_hasContent(thisFile) ? sprintf(file, "File: %s", thisFile) : NULL;
        string_hasContent(file) ? strcat(location, file) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t function[80 + 1] = {0};
        string_hasContent(thisFunction) ? sprintf(function, "Function: %s", thisFunction) : NULL;
        string_hasContent(function) ? strcat(location, function) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        char line[20 + 1] = {0};
        (thisLine > 0) ? sprintf(line, "Line: %ld", thisLine) : NULL;
        string_hasContent(line) ? strcat(location, line) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ")");
        //------------------------------------------------------------------------------------------------------------------------------

        //------------------------------------------------------------------------------------------------------------------------------
        char output[DEBUG_BUFFER_LENGTH] = {0};
        {
            if (string_hasContent(description)) {
                va_list args;
                va_start(args, description);
                vsprintf(output, description, args);
                va_end(args);
            }
        }
        //------------------------------------------------------------------------------------------------------------------------------
        char str[DEBUG_BUFFER_LENGTH] = {0};
        {
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "@CoolWatcher");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(location) ? strcat(str, location) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(title) ? strcat(str, title) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(output) ? strcat(str, output) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "\n");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(str) ? Lib_Trace(str) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
        }
        //------------------------------------------------------------------------------------------------------------------------------
    }
    //------------------------------------------------------------------------------------------------------------------------------
#endif
}

uint8_t* const debug_prepareUint8ArrayAsHexString(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t const inputArray[], const size_t inputArrayLength) {
#ifndef REALEASE
    if (!outputString || outputStringTotalCapacity <= 0 || !inputArray || inputArrayLength <= 0) {
        return outputString ? outputString : NULL;
    }
    size_t i;
    uint8_t temporary[10] = {0};
    for (i = 0; i < inputArrayLength; i++) {
        if (string_length(outputString) > (outputStringTotalCapacity - 1)) {
            break;
        }
        sprintf(temporary, "%02X ", (uint8_t)inputArray[i]);
        strcat(outputString, temporary);
        // outputStringTotalCapacity--;
        outputStringTotalCapacity -= strlen(temporary);
    }
    *(outputString + outputStringTotalCapacity) = '\0';
#endif
    return outputString;
}
void debug_uint8ArrayAsHexaDecimal_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t inputArray[], size_t inputArrayLength, uint8_t* description, ...) {
#ifndef REALEASE
    //------------------------------------------------------------------------------------------------------------------------------
    if (debugLevel) {
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t location[200] = {0};
        strcpy(location, "(");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t file[80 + 1] = {0};
        string_hasContent(thisFile) ? sprintf(file, "File: %s", thisFile) : NULL;
        string_hasContent(file) ? strcat(location, file) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t function[80 + 1] = {0};
        string_hasContent(thisFunction) ? sprintf(function, "Function: %s", thisFunction) : NULL;
        string_hasContent(function) ? strcat(location, function) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t line[20 + 1] = {0};
        (thisLine > 0) ? sprintf(line, "Line: %ld", thisLine) : NULL;
        string_hasContent(line) ? strcat(location, line) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ")");
        //------------------------------------------------------------------------------------------------------------------------------
        uint8_t hexString[DEBUG_BUFFER_LENGTH + 1] = {0};
        debug_prepareUint8ArrayAsHexString(hexString, ARRAY_LENGTH(hexString), inputArray, inputArrayLength);
        //------------------------------------------------------------------------------------------------------------------------------
        char output[DEBUG_BUFFER_LENGTH] = {0};
        {
            va_list args;
            va_start(args, description);
            vsprintf(output, description, args);
            va_end(args);
        }
        //------------------------------------------------------------------------------------------------------------------------------
        char str[2 * DEBUG_BUFFER_LENGTH] = {0};
        {
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "@CoolWatcher");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(location) ? strcat(str, location) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(title) ? strcat(str, title) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(hexString) ? strcat(str, hexString) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(output) ? strcat(str, output) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "\n");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(str) ? Lib_Trace(str) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
        }
        //------------------------------------------------------------------------------------------------------------------------------
    }
    //------------------------------------------------------------------------------------------------------------------------------
#endif
}

uint8_t* const debug_prepareUint8ArrayAsDecimalString(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t const inputArray[], const size_t inputArrayLength) {
#ifndef REALEASE
    if (!outputString || outputStringTotalCapacity <= 0 || !inputArray || inputArrayLength <= 0) {
        return outputString ? outputString : NULL;
    }
    size_t i;
    uint8_t temporary[15] = {0};
    for (i = 0; i < inputArrayLength; i++) {
        if (string_length(outputString) > (outputStringTotalCapacity - 1)) {
            break;
        }
        sprintf(temporary, "%d ", (uint8_t)inputArray[i]);
        strcat(outputString, temporary);
        // outputStringTotalCapacity--;
        outputStringTotalCapacity -= strlen(temporary);
    }
    *(outputString + outputStringTotalCapacity) = '\0';
#endif
    return outputString;
}
void debug_uint8ArrayAsDecimal_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t inputArray[], size_t inputArrayLength, uint8_t* description, ...) {
#ifndef REALEASE
    //------------------------------------------------------------------------------------------------------------------------------
    if (debugLevel) {
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t location[200] = {0};
        strcpy(location, "(");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t file[80 + 1] = {0};
        string_hasContent(thisFile) ? sprintf(file, "File: %s", thisFile) : NULL;
        string_hasContent(file) ? strcat(location, file) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t function[80 + 1] = {0};
        string_hasContent(thisFunction) ? sprintf(function, "Function: %s", thisFunction) : NULL;
        string_hasContent(function) ? strcat(location, function) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t line[20 + 1] = {0};
        (thisLine > 0) ? sprintf(line, "Line: %ld", thisLine) : NULL;
        string_hasContent(line) ? strcat(location, line) : NULL;
        //------------------------------------------------------------------------------------------------------------------------------
        strcat(location, ")");
        //------------------------------------------------------------------------------------------------------------------------------
        uint8_t hexString[DEBUG_BUFFER_LENGTH + 1] = {0};
        debug_prepareUint8ArrayAsHexString(hexString, ARRAY_LENGTH(hexString), inputArray, inputArrayLength);
        //------------------------------------------------------------------------------------------------------------------------------
        char output[DEBUG_BUFFER_LENGTH] = {0};
        {
            va_list args;
            va_start(args, description);
            vsprintf(output, description, args);
            va_end(args);
        }
        //------------------------------------------------------------------------------------------------------------------------------
        char str[2 * DEBUG_BUFFER_LENGTH] = {0};
        {
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "@CoolWatcher");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(location) ? strcat(str, location) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(title) ? strcat(str, title) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(hexString) ? strcat(str, hexString) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(output) ? strcat(str, output) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            strcat(str, "\n");
            //------------------------------------------------------------------------------------------------------------------------------
            string_hasContent(str) ? Lib_Trace(str) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
        }
        //------------------------------------------------------------------------------------------------------------------------------
    }
    //------------------------------------------------------------------------------------------------------------------------------
#endif
}
// void ff(uint8_t thisByteArray[], size_t thisByteArrayLength) {
//     uint8_t hexString[1024] = {0};
//     uint8Array_toHexString(hexString, ARRAY_LENGTH(hexString), thisByteArray, thisByteArrayLength);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "hexString: %s", hexString);
// }
