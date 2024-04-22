#include "LibString.h"


bool string_hasCapacityFor(uint8_t* __this__, size_t __thisTotalCapacity__, size_t theCharactersCountToBeWantToBeWrotenIntoString) {
    bool result = false;

    if (__this__ && (((int64_t)__thisTotalCapacity__ - 1) > 0)) {
        if ((((int64_t)theCharactersCountToBeWantToBeWrotenIntoString > 0)) )  {
            result = (((int64_t)__thisTotalCapacity__) - 1) >= ((int64_t)theCharactersCountToBeWantToBeWrotenIntoString);
        } else {
            result = true;
        }
    }
    return result;
}

const size_t string_length(const char* const thisString) {
    if (thisString == NULL) {
        // 	exception_throwException(NULL, "input string can not be NULL");
        return 0;
    }
    const char* pointerToThisString = thisString;
    size_t lengthOfthisString = 0;  // LLU;
    while (*(pointerToThisString) != '\0') {
        pointerToThisString++;
        lengthOfthisString++;
    }
    return lengthOfthisString;
}
bool string_isEmpty(const int8_t* const thisString) {
    if (thisString == NULL) {  //(thisString == NULL) checks if the pointer is a null pointer (for ensuring it’s a valid pointer to continue).
        return true;           // string is null, in other word string is not valid pointer and it should not continue because program has unknown behavior, potentially crash
    }
    if (*thisString == '\0') {  //(*thisString == '\0') checks if the first character is the null-terminator (an empty string would start with a '\0').
        return true;            // The string has content
    }
    // If you’re checking for a non-empty string, it’s important to check for NULL first because dereferencing a NULL pointer (which would happen in the *p check) would lead to undefined behavior, potentially crashing your program.
    return false;  // The string is not empty or not NULL
}
//=========================================================================================================================================
bool string_hasContent(const int8_t* const thisString) {
    return (!string_isEmpty(thisString));
}

bool string_isDecimal(const int8_t* const thisString) {
    int8_t* p = (int8_t*)thisString;
    if (!string_hasContent(p)) {
        return false;
    }
    while (*p) {
        switch (char_isDecimal(*p)) {
            case true:
                break;
            case false:
                return false;
        }
        p++;
    }
    return true;
}
//===========================================================================================================================================

bool string_isHexaDecimal(const int8_t* const thisString) {
    int8_t* p = (int8_t*)thisString;
    if (string_isEmpty(p)) {
        return false;
    }
    while (*p) {
        switch (char_isHexaDecimal(*p)) {
            case true:
                break;
            case false:
                return false;
        }
        p++;
    }
    return true;
}
size_t string_convertHexStringToUint8Array(uint8_t outputArray[], size_t outputArrayTotalCapacity, uint8_t* inputHexString) {
    size_t outputArrayLength = 0;
    if (!outputArray || ((int64_t)outputArrayTotalCapacity <= 0) ||
        string_isEmpty(inputHexString) || !string_isHexaDecimal(inputHexString)) {
        return outputArrayLength;
    }
    //=====================================================================================================================================
    size_t inputHexStringLength = string_length(inputHexString);
    bool isOddInputHexStringLength = ((inputHexStringLength % 2) == 1);
    //=====================================================================================================================================
    if (isOddInputHexStringLength == true) {
        char temporary[2 + 1] = {0};
        strcpy(temporary + 0, "0");
        strncpy(temporary + 1, inputHexString, 1);
        sscanf(temporary, "%02hhX", outputArray);
        outputArray++;
        outputArrayLength++;
        outputArrayTotalCapacity--;
    }
    //=====================================================================================================================================
    uint8_t hexCharacter;
    uint8_t byte = 0;
    size_t i;
    //=====================================================================================================================================
    for (i = (isOddInputHexStringLength ? 1 : 0); i < inputHexStringLength; i++) {
        //===============================================================================================================================
        if (outputArrayTotalCapacity == 0) {
            break;
        }
        //===============================================================================================================================
        hexCharacter = *(inputHexString + i);
        //===============================================================================================================================
        if (char_isHexaDecimal(hexCharacter)) {
            if ((inputHexStringLength - i) % 2) {
                byte += hexCharacter & 0x0F;
                if (((hexCharacter & 0xF0) == 0x40) ||
                    ((hexCharacter & 0xF0) == 0x60)) {
                    byte += 0x09;
                }
                *(outputArray++) = byte;
                outputArrayLength++;
                outputArrayTotalCapacity--;
            } else {
                byte = (hexCharacter << 4);
                if (((hexCharacter & 0xF0) == 0x40) ||
                    ((hexCharacter & 0xF0) == 0x60)) {
                    byte += 0x90;
                }
            }
        } else {
            break;
        }
        //===============================================================================================================================
    }
    outputArrayLength = (i / 2) + (isOddInputHexStringLength ? 1 : 0);
    return outputArrayLength;
}
int64_t string_convertHexStringToUint8Array1(uint8_t outputArray[], int64_t* outputArrayLength, uint8_t* inputHexString) {
    int64_t inputHexStringLength = strlen(inputHexString);
    if (!outputArray || !outputArrayLength || string_isEmpty(inputHexString) || !string_isHexaDecimal(inputHexString)) {
        return -1;
    }
    bool isOddInputHexStringLength = ((inputHexStringLength % 2) == 1);
    if (isOddInputHexStringLength == true) {
        char temporary[2 + 1] = {0};
        strcpy(temporary + 0, "0");
        strncpy(temporary + 1, inputHexString, 1);
        sscanf(temporary, "%02hhX", outputArray);
        outputArray++;
    }
    uint8_t hexCharacter;
    uint8_t byte = 0;
    int64_t i;
    for (i = (isOddInputHexStringLength ? 1 : 0); i < inputHexStringLength; i++) {
        hexCharacter = *(inputHexString + i);
        if (char_isHexaDecimal(hexCharacter)) {
            if ((inputHexStringLength - i) % 2) {
                byte += hexCharacter & 0x0F;
                if (((hexCharacter & 0xF0) == 0x40) || ((hexCharacter & 0xF0) == 0x60)) {
                    byte += 0x09;
                }
                *(outputArray++) = byte;
            } else {
                byte = (hexCharacter << 4);
                if (((hexCharacter & 0xF0) == 0x40) || ((hexCharacter & 0xF0) == 0x60)) {
                    byte += 0x90;
                }
            }
        } else {
            break;
        }
    }
    *outputArrayLength = (i / 2) + (isOddInputHexStringLength ? 1 : 0);
    return *outputArrayLength;
}

int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString) {
    char s[500] = "";
    int lengthOfOutputArray = 0;
    int i = 0;
    char temporary[2 + 1] = {0};
    //==============================================================================================
    switch (strlen(inputHexString) % 2) {
        case 0:
            lengthOfOutputArray = (strlen(inputHexString) / 2);
            for (i = 0; i < lengthOfOutputArray; i++) {
                memset(temporary, 0, sizeof(temporary));
                memcpy(temporary, inputHexString + (i * 2), 2);
                sscanf(temporary, "%02hhX", &outputArray[i]);
            }
            break;
        case 1:
            lengthOfOutputArray = (strlen(inputHexString) / 2) + 1;

            for (i = 0; i < lengthOfOutputArray; i++) {
                memset(temporary, 0, sizeof(temporary));
                memcpy(temporary, inputHexString + (i * 2) + 1, 2);
                sscanf(temporary, "%02hhX", &outputArray[i + 1]);
            }
            {
                strcpy(&temporary[0], "0");
                strncpy(&temporary[1], &inputHexString[0], 1);
                sscanf(temporary, "%02hhX", &outputArray[0]);
            }
            break;
    }
    //==============================================================================================
    *outputArrayLength = lengthOfOutputArray;
    return lengthOfOutputArray;
}

uint8_t* string_separateIndexesByCharacter(uint8_t* outputString, int64_t outputStringTotalCapacity, const uint8_t* const thisString, const int64_t indexToIndex, const uint8_t separactorCharacter) {
    if (string_isEmpty(thisString) || indexToIndex <= 0 || separactorCharacter == '\0' || !outputString || outputStringTotalCapacity - 1 <= 0) {
        return outputString ? outputString : NULL;
    }
    outputStringTotalCapacity--;
    uint8_t* p = (uint8_t*)thisString;
    size_t indexToSeparateWithCharacter = string_length(p) % indexToIndex;
    strcpy(outputString, "");
    while (true) {
        if (indexToSeparateWithCharacter) {
            if (outputStringTotalCapacity < indexToSeparateWithCharacter) {
                break;
            }
            strncat(outputString, p, indexToSeparateWithCharacter);
            outputStringTotalCapacity -= indexToSeparateWithCharacter;
            p += indexToSeparateWithCharacter;
            if (*p == '\0') {
                break;
            }
            if (outputStringTotalCapacity < sizeof(separactorCharacter)) {
                break;
            }
            strncat(outputString, &separactorCharacter, 1);
            outputStringTotalCapacity--;
            outputString += indexToSeparateWithCharacter + 1;
        }
        indexToSeparateWithCharacter = indexToIndex;
    }
    return outputString;
}

int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength) {
    int i;
    for (i = 0; i < inputArrayLength; i++) {
        if (inputArray[i] == 0) {
            sprintf(outputCharString + (i), "%c", '0');
        } else {
            sprintf(outputCharString + (i), "%c", (unsigned char)inputArray[i]);
        }
    }
    outputCharString[i] = '\0';
    return i;
}
int string_convertHexStringToAsciiString2(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString) {
    if (inputHexString != NULL && outputAsciiString != NULL) {
        //=============================================================================================================================
        int inputHexStringLength = string_length(inputHexString);
        if (outputAsciiStringTotalLength < (inputHexStringLength / 2) + 1) {
            memset(outputAsciiString, 0, outputAsciiStringTotalLength);
            return 0;
        }
        //=============================================================================================================================
        unsigned char* outputArray = (unsigned char*)malloc((inputHexStringLength / 2) * sizeof(unsigned char));
        int outputArrayLength = 0;
        if (outputArray == NULL) {
            memset(outputAsciiString, 0, outputAsciiStringTotalLength);
            return -1;
        }
        //=============================================================================================================================
        string_convertHexStringToUnsignedCharArray(outputArray, &outputArrayLength, inputHexString);

        //=============================================================================================================================
        int outputAsciiStringLength = unsignedCharArray_convertToCharacterString(outputAsciiString, outputArray, outputArrayLength);
        //=============================================================================================================================
        free(outputArray);
        //=============================================================================================================================
        return outputAsciiStringLength;
    } else {
        return 0;
    }
}
uint64_t string_convertHexStringToUint64(const uint8_t* const thisString) {
    if (string_isEmpty(thisString) || !string_isHexaDecimal(thisString)) {
        return 0xffffffffffffffff;
    }
    uint64_t output = 0;
    uint8_t* p = (uint8_t*)thisString;

    while (*p != '\0') {
        if ('0' <= *p && *p <= '9') {
            output *= 16;
            output += ((*p + 0) - '0');
        } else if ('a' <= *p && *p <= 'f') {
            output *= 16;
            output += ((*p + 10) - 'a');
        } else if ('A' <= *p && *p <= 'F') {
            output *= 16;
            output += ((*p + 10) - 'A');
        } else {
            break;
        }
        p++;
    }
    return output;
}

unsigned char char_convertHexaDecimalCharacterToNibbleByte(char inputHexaDecimalCharacter) {
    switch (inputHexaDecimalCharacter) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return (unsigned char)(inputHexaDecimalCharacter - '0');
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return (unsigned char)(inputHexaDecimalCharacter - 'A' + 10);
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return (unsigned char)(inputHexaDecimalCharacter - 'a' + 10);
        default:
            break;
    }
    return 0x10;  // KO
}

unsigned char unsignedChar_convertNibbleByteToLowerCaseHexaDecimalCharacter(unsigned char inputNibbleByte) {
    if (inputNibbleByte < 10) {
        return (unsigned char)('0' + inputNibbleByte);
    }
    return (unsigned char)('a' + (inputNibbleByte - 10));
}
int string_convertHexStringToAsciiString(unsigned char* outputAsciiString, int outputAsciiStringTotalLength, const char* inputHexString) {
    if (outputAsciiString == NULL) {
        return -1;
    }
    if (outputAsciiStringTotalLength <= 0) {
        return -2;
    }
    if (inputHexString == NULL) {
        return -3;
    }
    int inputHexStringLength = string_length(inputHexString);
    if (outputAsciiStringTotalLength <= ((inputHexStringLength / 2) + 1)) {
        return -4;
    }
    int ret = 0;  // to be returned: number of characters processed
    unsigned char tmp = 0;
    while (inputHexStringLength--) {
        //----------------------------------------------------------------------------------------------------------------
        tmp = char_convertHexaDecimalCharacterToNibbleByte(*(inputHexString++));  // get first nibble
        if (tmp >= 0x10)
            break;
        *outputAsciiString = (unsigned char)(tmp << 4);
        //----------------------------------------------------------------------------------------------------------------
        tmp = char_convertHexaDecimalCharacterToNibbleByte(*(inputHexString++));  // get second nibble
        *outputAsciiString |= tmp;
        //----------------------------------------------------------------------------------------------------------------
        outputAsciiString++;
        ret++;
    }
    return ret;
}

char* string_subStringFromFirstString(const char* const inputString, const char* const subString) {
    if (inputString == NULL) {
        // exception_throwException(NULL, "input string is NULL");
        return NULL;
    }
    if (subString == NULL) {
        // exception_throwException(NULL, "sub string is NULL");
        return NULL;
    }
    char* pointerToFirstCharacterOfString;
    pointerToFirstCharacterOfString = ((char*)inputString);
    while (*pointerToFirstCharacterOfString) {
        if (strncmp(pointerToFirstCharacterOfString, subString, strlen(subString)) == 0) {
            return pointerToFirstCharacterOfString;
        }
        pointerToFirstCharacterOfString++;
    }
    return NULL;
}
long long string_indexOfStringFromIndex(const char* const thisString, const unsigned long long fromIndex, const char* const subString) {
    if (thisString == NULL) {
        return -1;
    }
    if (strcmp(thisString, "\0") == 0)
        return -2;
    if (((long long)fromIndex) < 0) {
        return -3;
    }
    if (fromIndex > string_length(thisString) - 1) {
        return -4;
    }
    if (subString == NULL) {
        return -5;
    }
    if (strcmp(subString, "\0") == 0) {
        return -6;
    }
    const char* extractedString = string_subStringFromFirstString(thisString + fromIndex, subString);
    if (extractedString == NULL) {
        return -1;
    }
    return (extractedString - thisString);
}

char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length) {
    int currentIndex = 0;
    while (currentIndex < length) {
        *(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
        currentIndex++;
    }
    outputString[currentIndex] = '\0';
    return outputString;
}
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex) {
    return string_substringFromIndexToLength(outputString, inputString, startIndex, strlen(inputString) - startIndex);
}

void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString) {
    int loop = 0;
    int i = 0;
    while (inputAsciiString[loop] != '\0') {
        outputArray[i++] = inputAsciiString[loop++];
    }
    *outputArrayLength = i;
}
unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong(char* thisString) {
    char* pointerToString;
    return strtoull(thisString, &pointerToString, 10);
}



int8_t* const string_reverseFromIndexToIndex(int8_t* const inputString, const size_t startIndex, const size_t endIndex) {
    if (!inputString) {
        return NULL;
    }
    // if (strcmp(inputString, "") == 0) {
    //	return NULL;
    // }
    if ((int64_t)startIndex < 0) {
        return NULL;
    }
    if ((int64_t)endIndex < 0) {
        return NULL;
    }
    size_t inputStringLength = string_length(inputString);
    if (startIndex > inputStringLength - 1) {
        return NULL;
    }
    if (endIndex > inputStringLength - 1) {
        return NULL;
    }
    if (startIndex > endIndex) {
        return NULL;
    } else if (startIndex == endIndex) {
        return inputString;
    } else {
        size_t forwardingIndex = startIndex;
        size_t backwardingIndex = endIndex;
        while (forwardingIndex < backwardingIndex) {
            //-----------swap character----------------
            int8_t temp = *(inputString + backwardingIndex);
            *(inputString + backwardingIndex) =
                *(inputString + forwardingIndex);
            *(inputString + forwardingIndex) = temp;
            //-----------swap character----------------
            forwardingIndex++;
            backwardingIndex--;
        }
        return inputString;
    }
}
int8_t* const string_reverseFromIndex(int8_t* const inputString,
                                      const size_t startIndex) {
    return string_reverseFromIndexToIndex(inputString, startIndex,
                                          string_length(inputString) - 1);
}
int8_t* const string_reverse(int8_t* const inputString) {
    return string_reverseFromIndexToIndex(inputString, 0,
                                          string_length(inputString) - 1);
}
uint8_t* string_removeLeftCharacters(const uint8_t* const __this__, uint8_t* outputString, const size_t outputStringTotalCapacity, const uint8_t leftPaddedCharacter) {
    size_t __thisLength__ = string_length(__this__);
    if (string_isEmpty(__this__) || !outputString || ((int64_t)outputStringTotalCapacity <= 0) || (outputStringTotalCapacity < __thisLength__) /*|| (leftPaddedCharacter == '\0')*/) {
        return outputString ? outputString : NULL;
    }
    memset(outputString, 0, outputStringTotalCapacity);

    uint8_t* p = (uint8_t*)__this__;
    while (*p == leftPaddedCharacter) p++;
    if (string_hasContent(p)) {
        strncpy(outputString, p, string_length(p));
    }
    return outputString;
}