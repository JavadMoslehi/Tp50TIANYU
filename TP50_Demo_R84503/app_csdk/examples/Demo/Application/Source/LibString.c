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

// char* string_subStringFromFirstString(const char* const inputString, const char* const subString) {
//     if (inputString == NULL) {
//         // exception_throwException(NULL, "input string is NULL");
//         return NULL;
//     }
//     if (subString == NULL) {
//         // exception_throwException(NULL, "sub string is NULL");
//         return NULL;
//     }
//     char* pointerToFirstCharacterOfString;
//     pointerToFirstCharacterOfString = ((char*)inputString);
//     while (*pointerToFirstCharacterOfString) {
//         if (strncmp(pointerToFirstCharacterOfString, subString, strlen(subString)) == 0) {
//             return pointerToFirstCharacterOfString;
//         }
//         pointerToFirstCharacterOfString++;
//     }
//     return NULL;
// }
// long long string_indexOfStringFromIndex(const char* const thisString, const unsigned long long fromIndex, const char* const subString) {
//     if (thisString == NULL) {
//         return -1;
//     }
//     if (strcmp(thisString, "\0") == 0)
//         return -2;
//     if (((long long)fromIndex) < 0) {
//         return -3;
//     }
//     if (fromIndex > string_length(thisString) - 1) {
//         return -4;
//     }
//     if (subString == NULL) {
//         return -5;
//     }
//     if (strcmp(subString, "\0") == 0) {
//         return -6;
//     }
//     const char* extractedString = string_subStringFromFirstString(thisString + fromIndex, subString);
//     if (extractedString == NULL) {
//         return -1;
//     }
//     return (extractedString - thisString);
// }

// char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length) {
//     int currentIndex = 0;
//     while (currentIndex < length) {
//         *(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
//         currentIndex++;
//     }
//     outputString[currentIndex] = '\0';
//     return outputString;
// }
// char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex) {
//     return string_substringFromIndexToLength(outputString, inputString, startIndex, strlen(inputString) - startIndex);
// }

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













































































































//============================================================================================================================================================
// This function acts like strstr
uint8_t* string_subStringFromFirstString(const uint8_t* const __thisString__, const uint8_t* const subString) {
    if (string_isEmpty(__thisString__)) {
        // exception_throwException(NULL, "input string is NULL");
        return NULL;
    }
    if (string_isEmpty(subString)) {
        // exception_throwException(NULL, "sub string is NULL");
        return NULL;
    }
    uint8_t* pointerToFirstCharacterOfString = NULL;
    pointerToFirstCharacterOfString = ((uint8_t*)__thisString__);
    while (*pointerToFirstCharacterOfString) {
        if (strncmp(pointerToFirstCharacterOfString, subString, strlen(subString)) == 0) {
            return pointerToFirstCharacterOfString;
        }
        pointerToFirstCharacterOfString++;
    }
    return NULL;
}
int64_t string_indexOfStringFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t* const subString) {
    int64_t index = -1;
    if (string_isEmpty(__thisString__) || (((int64_t)fromIndex) < 0) || (fromIndex > string_length(__thisString__) - 1) || string_isEmpty(subString)) {
        return index;
    }
    const uint8_t* extractedString = string_subStringFromFirstString(__thisString__ + fromIndex, subString);
    if (extractedString == NULL) {
        return index;
    }
    index = (extractedString - __thisString__);
    return index;
}

int64_t string_indexOfString(const uint8_t* const thisString, const uint8_t* const subString) {
    return string_indexOfStringFromIndex(thisString, 0, subString);
}
// size_t string_splittedCountsByString(uint8_t* const inputString, const uint8_t* const deliminatorString) {
//     size_t count = 0;
//     if (inputString == NULL) {
//         return count;
//     }
//     if (strcmp(inputString, "") == 0) {
//         return count;
//     }
//     if ((deliminatorString == NULL) || strcmp(deliminatorString, "") == 0) {
//         return count;
//     }
//     if (string_length(inputString) < string_length(deliminatorString)) {
//         return count;
//     }
//
//     uint8_t* pointerToString = inputString;
//     uint8_t* pointerToRemainOfString = NULL;
//     while ((pointerToRemainOfString = string_subStringFromFirstString(pointerToString, deliminatorString)) != NULL) {
//         pointerToString = pointerToRemainOfString + string_length(deliminatorString);
//         count++;
//     }
//     if (strcmp(pointerToString, "") == 0 || pointerToString == NULL) {
//         return count;
//     }
//     if (pointerToString != NULL) {
//         count++;
//     }
//     return count;
// }
// uint8_t* string_splittedIndexByString(uint8_t* outputString, size_t outputStringTotalCapacity, const uint8_t* inputString, size_t index, const uint8_t* sepratorString) {
//     if (!outputString || ((int64_t)outputStringTotalCapacity <= 0) || string_isEmpty(inputString) || (((int64_t)index) < 0)) {
//         return NULL;
//     }
//     uint8_t* pointerToInputString = NULL;
//     uint8_t* pointerToRemainOfInputString = NULL;
//     size_t i = 0;
//     pointerToInputString = (uint8_t*)inputString;
//     for (i = 0; i < index; i++) {
//         if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL) {
//             return NULL;
//         }
//         pointerToInputString = pointerToRemainOfInputString + string_length(sepratorString);
//     }
//     if ((pointerToRemainOfInputString = string_subStringFromFirstString(pointerToInputString, sepratorString)) == NULL) {
//         string_copy(outputString, outputStringTotalCapacity, pointerToInputString);
//     } else {
//         size_t len = (size_t)(pointerToRemainOfInputString - pointerToInputString);
//         string_copyFromIndexToLength(outputString, outputStringTotalCapacity, pointerToInputString, 0, len);
//     }
//     return outputString;
// }
//
// //=============================================================================================================================================================
// // This function acts like strrstr
// uint8_t* string_subStringFromLastString(const uint8_t* const __thisString__, const uint8_t* const subString) {
//     if (string_isEmpty(__thisString__) || string_isEmpty(subString)) {
//         // exception_throwException(NULL, "input string is NULL");
//         return NULL;
//     }
//     uint8_t* pointerToLastCharacterOfString;
//     pointerToLastCharacterOfString = ((char*)__thisString__) + (string_length(__thisString__) - 1);
//     while (*pointerToLastCharacterOfString) {
//         if (strncmp(pointerToLastCharacterOfString, subString, string_length(subString)) == 0) {
//             return (uint8_t*)pointerToLastCharacterOfString;
//         }
//         pointerToLastCharacterOfString--;
//     }
//     return NULL;
// }
// void demo_string_subStringFromLastString() {
//     // {
//     // 	char string[] = "This is a test string for testing";
//     // 	char *subString = "test";
//     // 	char *p2 = string_subStringFromLastString(string, subString);
//     // 	fprintf(stdout, "string: %s\n", string);
//     // 	fprintf(stdout, "p2: %s\n", p2);
//     // }
//
//     {
//         char* string = NULL;
//         char* subString = "|||";
//         const char* p2 = string_subStringFromLastString(NULL, subString);
//         fprintf(stdout, "string: %s\n", string);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* string = "123456780731122537|||2k595107|||2.3.49|||1|||000000025000|||000000035000";
//         char* subString = NULL;
//         const char* p2 = string_subStringFromLastString(string, NULL);
//         fprintf(stdout, "string: %s\n", string);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* string = "123456780731122537|||2k595107|||2.3.49|||1|||000000025000|||000000035000";
//         char* subString = "\0";
//         const char* p2 = string_subStringFromLastString(string, subString);
//         fprintf(stdout, "string: %s\n", string);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* string = "123456780731122537|||2k595107|||2.3.49|||1|||000000025000|||000000035000";
//         char* subString = "|||";
//         const char* p2 = string_subStringFromLastString(string, subString);
//         fprintf(stdout, "string: %s\n", string);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
// }
// int64_t string_lastIndexOfStringFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t* const subString) {
//     int64_t index = -1;
//     if (string_isEmpty(__thisString__) || (((int64_t)fromIndex) < 0) || (fromIndex > string_length(__thisString__) - 1) || string_isEmpty(subString)) {
//         return index;
//     }
//     const uint8_t* extractedString = string_subStringFromLastString(__thisString__ + fromIndex, subString);
//     if (extractedString == NULL) {
//         return index;
//     }
//     index = (int64_t)(extractedString - __thisString__);
//     return index;
// }
// void demo_string_lastIndexOfStringFromIndex() {
//     {
//         char* string = "{111,222},{333,444}";
//         int firstIndex;
//         firstIndex = string_lastIndexOfStringFromIndex(NULL, -80, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex("\0", -80, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, -80, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 10000, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 10000, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "{");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, ",");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "}");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 9, "{");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 9, ",");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 9, "}");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "a");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     }
//     fprintf(stdout, "------------------------------------\n");
//     {
//         char* string = "111|||222|||333|||444|||555";
//         int firstIndex;
//         firstIndex = string_lastIndexOfStringFromIndex(NULL, 0, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex("\0", 0, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, -50, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 80, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 5, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "|||");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 0, "a");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 9, "|||");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfStringFromIndex(string, 9, "a");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     }
// }
// int64_t string_lastIndexOfString(const uint8_t* const thisString, const uint8_t* const subString) {
//     return string_lastIndexOfStringFromIndex(thisString, 0, subString);
// }
// void demo_string_lastIndexOfString() {
//     {
//         char* string = "{111,222},{333,444}";
//         int firstIndex;
//         firstIndex = string_lastIndexOfString(NULL, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString("\0", NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "{");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, ",");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "}");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "a");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     }
//     fprintf(stdout, "------------------------------------\n");
//     {
//         char* string = "111|||222|||333|||444|||";
//         int firstIndex;
//         firstIndex = string_lastIndexOfString(NULL, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString("\0", NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, NULL);
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "\0");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "|||");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//         firstIndex = string_lastIndexOfString(string, "a");
//         fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     }
// }
// //=============================================================================================================================================================
// uint8_t* const string_subStringFromIndexToIndex(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex, const size_t endIndex) {
//     if (!outputString || ((int64_t)outputStringTotalCapacity <= 0) || string_isEmpty(inputString) || (((int64_t)startIndex < 0) || (startIndex > string_length(inputString) - 1)) || (((int64_t)endIndex < 0) || (endIndex > string_length(inputString) - 1)) || (endIndex <= startIndex)) {
//         return outputString ? outputString : NULL;
//     }
//     memset(outputString, 0, outputStringTotalCapacity);
//     outputStringTotalCapacity--;
//     size_t currentIndex = 0;
//     while (currentIndex < (endIndex - startIndex)) {
//         if (outputStringTotalCapacity) {
//             *(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
//             currentIndex++;
//             outputStringTotalCapacity--;
//         } else {
//             break;
//         }
//     }
//     *(outputString + currentIndex) = '\0';
//     return (uint8_t* const)outputString;
// }
// void demo_string_subStringFromIndexToIndex() {
//     unsigned long long startIndex;
//     unsigned long long endIndex;
//     char inputString[100 + 1] = "abcdefghijklmnopqrstuvwxyz";
//     char outputString[100 + 1];
//     fprintf(stdout, "input string: %s\n", inputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(NULL, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(outputString, 0, NULL, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(outputString, 0, "", startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 26;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 25;
//     endIndex = -6;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 25;
//     endIndex = 80;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 25;
//     endIndex = 80;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 3;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 3;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 20;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 70;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 5;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     endIndex = 6;
//     string_subStringFromIndexToIndex(outputString, 0, inputString, startIndex, endIndex);
//     fprintf(stdout, "startIndex: %llu, endIndex: %llu, outputString: %s\n", startIndex, endIndex, outputString);
// }
// uint8_t* const string_subStringFromIndexToLength(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex, const size_t length) {
//     if (!outputString || ((int64_t)outputStringTotalCapacity <= 0) || string_isEmpty(inputString) || (((int64_t)startIndex < 0) || (startIndex > string_length(inputString) - 1)) || (((long long)length <= 0) || (length > string_length(inputString) - startIndex))) {
//         return outputString ? outputString : NULL;
//     }
//     memset(outputString, 0, outputStringTotalCapacity);
//     outputStringTotalCapacity--;
//     size_t currentIndex = 0;
//     while (currentIndex < length) {
//         if (outputStringTotalCapacity) {
//             *(outputString + currentIndex) = *(inputString + startIndex + currentIndex);
//             currentIndex++;
//             outputStringTotalCapacity--;
//         } else {
//             break;
//         }
//     }
//     *(outputString + currentIndex) = '\0';
//     return (uint8_t* const)outputString;
// }
// void demo_string_subStringFromIndexToLength() {
//     unsigned long long startIndex;
//     unsigned long long length;
//     char inputString[100 + 1] = "abcdefghijklmnopqrstuvwxyz";
//     char outputString[100 + 1] = {0};
//     fprintf(stdout, "input string: %s\n", inputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     length = -6;
//     string_subStringFromIndexToLength(NULL, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     length = -6;
//     string_subStringFromIndexToLength(outputString, 0, NULL, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     length = -6;
//     string_subStringFromIndexToLength(outputString, 0, "", startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = -5;
//     length = -6;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 0;
//     length = -6;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     length = 0;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     length = 1;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     length = 6;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     length = 21;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 5;
//     length = 50;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 27;
//     length = 5;
//     string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//
//     memset(outputString, 0, sizeof(outputString));
//     startIndex = 0;
//     length = 10;
//     char* p = string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length);
//     fprintf(stdout, "startIndex: %llu, length: %llu, outputString: %s\n", startIndex, length, outputString);
//     fprintf(stdout, "%s\n", p);
//     char po[50 + 1] = {0};
//
//     strcpy(po, string_subStringFromIndexToLength(outputString, 0, inputString, startIndex, length));
//     fprintf(stdout, "po: %s\n", po);
// }
// uint8_t* const string_subStringFromIndex(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex) {
//     return string_subStringFromIndexToLength(outputString, outputStringTotalCapacity, inputString, startIndex, string_length(inputString) - startIndex);
// }
// //=============================================================================================================================================================
// // OK// This function acts like strchr
// uint8_t* string_subStringFromFirstCharacter(const uint8_t* __thisString__, const uint8_t subCharacter) {
//     uint8_t* pointerToRemainOfString = NULL;
//     if (string_isEmpty(__thisString__) || (subCharacter == '\0')) {
//         return pointerToRemainOfString;
//     }
//     while ((*(__thisString__) != '\0')) {
//         if ((*(__thisString__) == (char)subCharacter)) {
//             pointerToRemainOfString = (char*)__thisString__;
//             break;
//         }
//         __thisString__++;
//     }
//     return pointerToRemainOfString;
// }
// void demo_string_subStringFromFirstCharacter() {
//     // {
//     // 	char *inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//     // 	char deliminatorCharacter = '|';
//     // 	char *p1 = strchr(NULL, deliminatorCharacter);
//     // 	fprintf(stdout, "p1: %s\n", p1);
//     // }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = '\0';
//         const char* p1 = strchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromFirstCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = 0;
//         const char* p1 = strchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromFirstCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = '|';
//         const char* p1 = strchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromFirstCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
// }
// int64_t string_indexOfCharacterFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t subCharacter) {
//     int64_t index = -1;
//     if (string_isEmpty(__thisString__) || (((int64_t)fromIndex < 0) || (fromIndex > string_length(fromIndex) - 1)) || (subCharacter == '\0')) {
//         return index;
//     }
//     const uint8_t* extractedString = string_subStringFromFirstCharacter(__thisString__ + fromIndex, subCharacter);
//     if (extractedString == NULL) {
//         return index;
//     }
//     index = (extractedString - __thisString__);
//     return index;
// }
// void demo_string_indexOfCharacterFromIndex() {
//     char* string = "{111,222},{333,444}";
//     int firstIndex;
//     firstIndex = string_indexOfCharacterFromIndex(NULL, -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex("\0", -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 10000, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 0, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 0, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 0, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 0, '}');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 9, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 9, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 9, '}');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacterFromIndex(string, 0, 'a');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
// }
// int64_t string_indexOfCharacter(const uint8_t* const __thisString__, const uint8_t subCharacter) {
//     return string_indexOfCharacterFromIndex(__thisString__, 0, subCharacter);
// }
// void demo_string_indexOfCharacter() {
//     char* string = "{111,222},{333,444}";
//     int firstIndex;
//     firstIndex = string_indexOfCharacter(NULL, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacter("\0", '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacter(string, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacter(string, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacter(string, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_indexOfCharacter(string, '}');
//     firstIndex = string_indexOfCharacter(string, 'a');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
// }
//
// //=============================================================================================================================================================
// // This function acts like strrchr
// uint8_t* string_subStringFromLastCharacter(const uint8_t* __thisString__, const uint8_t subCharacter) {
//     uint8_t* pointerToRemainOfString = NULL;
//     if (string_isEmpty(__thisString__) || (subCharacter == '\0')) {
//         return pointerToRemainOfString;
//     }
//     while ((*(__thisString__) != '\0')) {
//         if ((*(__thisString__) == (uint8_t)subCharacter)) {
//             pointerToRemainOfString = (uint8_t*)__thisString__;
//         }
//         __thisString__++;
//     }
//     return pointerToRemainOfString;
// }
// void demo_string_subStringFromLastCharacter() {
//     // {
//     // 	char *inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//     // 	char deliminatorCharacter = '|';
//     // 	char *p1 = strchr(NULL, deliminatorCharacter);
//     // 	fprintf(stdout, "p1: %s\n", p1);
//     // }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = '\0';
//         const char* p1 = strrchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromLastCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = 0;
//         const char* p1 = strrchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromLastCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
//     {
//         char* inputString = "Javad|Moslehi|Is|A|Good|C|Programmer|In|Kiccc";
//         char deliminatorCharacter = '|';
//         const char* p1 = strrchr(inputString, deliminatorCharacter);
//         fprintf(stdout, "p1: %s\n", p1);
//         const char* p2 = string_subStringFromLastCharacter(inputString, deliminatorCharacter);
//         fprintf(stdout, "p2: %s\n", p2);
//     }
// }
// int64_t string_lastIndexOfCharacterFromIndex(const uint8_t* const thisString, const size_t fromIndex, const uint8_t subCharacter) {
//     int64_t index = -1;
//     if (string_isEmpty(thisString) || (((int64_t)fromIndex < 0) || (fromIndex > string_length(fromIndex) - 1)) || (subCharacter == '\0')) {
//         return index;
//     }
//     const uint8_t* extractedString = string_subStringFromLastCharacter(thisString + fromIndex, subCharacter);
//     if (extractedString == NULL) {
//         return index;
//     }
//     index = (int64_t)(extractedString - thisString);
//     return index;
// }
// void demo_string_lastIndexOfCharacterFromIndex() {
//     char* string = "{111,222},{333,444}";
//     int firstIndex;
//     firstIndex = string_lastIndexOfCharacterFromIndex(NULL, -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex("\0", -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, -80, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 10000, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 0, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 0, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 0, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 0, '}');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 9, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 9, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 9, '}');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacterFromIndex(string, 0, 'a');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
// }
// int64_t string_lastIndexOfCharacter(const uint8_t* const thisString, const uint8_t subCharacter) {
//     return string_lastIndexOfCharacterFromIndex(thisString, 0, subCharacter);
// }
// void demo_string_lastIndexOfCharacter() {
//     char* string = "{111,222},{333,444}";
//     int firstIndex;
//     firstIndex = string_lastIndexOfCharacter(NULL, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter("\0", '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter(string, '\0');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter(string, '{');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter(string, ',');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter(string, '}');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
//     firstIndex = string_lastIndexOfCharacter(string, 'a');
//     fprintf(stdout, "firstIndex: %d\n", firstIndex);
// }
// //=============================================================================================================================================================
// uint8_t* string_copyFromIndexToLength(uint8_t* __thisString__, size_t __thisStringTotalLength__, const uint8_t* inputString, size_t fromIndex, size_t length) {
//     if (!__thisString__ || ((int64_t)__thisStringTotalLength__ <= 0) || string_isEmpty(inputString) || (((int64_t)fromIndex < 0) || (fromIndex > string_length(inputString) - 1)) || (((long long)length <= 0) || (length > string_length(inputString) - fromIndex))) {
//         return __thisString__ ? __thisString__ : NULL;
//     }
//     memset(__thisString__, 0, __thisStringTotalLength__);
//     __thisStringTotalLength__--;
//     size_t inputStringLength = string_length(inputString);
//     size_t lengthCanBeCopied = 0;
//
//     if (length > __thisStringTotalLength__ - 1) {
//         lengthCanBeCopied = __thisStringTotalLength__ - 1;
//     } else {
//         if (length > inputStringLength) {
//             lengthCanBeCopied = inputStringLength - fromIndex;
//         } else if (length == inputStringLength) {
//             if (fromIndex == 0) {
//                 lengthCanBeCopied = inputStringLength;
//             } else if (fromIndex > 0) {
//                 lengthCanBeCopied = length - fromIndex;
//             }
//         } else {
//             lengthCanBeCopied = length;
//         }
//     }
//     //=============================================================================================================================
//     size_t i = 0;
//     while ((*(inputString + fromIndex + i) != '\0') && (i < lengthCanBeCopied)) {
//         if (__thisStringTotalLength__) {
//             *(__thisString__ + i) = *(inputString + fromIndex + i);
//             i++;
//             __thisStringTotalLength__--;
//         } else {
//             break;
//         }
//     }
//     *(__thisString__ + i) = '\0';
//     //=============================================================================================================================
//     return __thisString__;
// }
// void demo_string_copyFromIndexToLength() {
//     {
//         char inputString[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//         char outputString[50] = {0};
//         int indexFrom;
//         int length;
//         char* p = NULL;
//         p = string_copyFromIndexToLength(NULL, ARRAY_LENGTH(outputString), inputString, indexFrom = -50, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(NULL, 0, inputString, indexFrom = -50, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, 0, inputString, indexFrom = -50, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, -50, inputString, indexFrom = -50, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = -50, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = -60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = -50, length = 0);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = 0);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 60, length = 5);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = ARRAY_LENGTH(outputString) + 22);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = string_length(inputString) + 22);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 24, length = string_length(inputString) + 22);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = string_length(inputString));
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 24, length = string_length(inputString));
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = 25);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 24, length = 25);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 24, length = 80);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//     }
//     {
//         char inputString[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//
//         char outputString[5 + 1] = {0};
//         int indexFrom;
//         int length;
//         char* p = NULL;
//         // result = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = 6);
//         // 		fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         // result = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 0, length = 60);
//         // 		fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copyFromIndexToLength(outputString, ARRAY_LENGTH(outputString), inputString, indexFrom = 7, length = 60);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//     }
//     {
//         char inputString[32 + 1] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//         fprintf(stdout, "myyyyyyyyyyy: %s\n", inputString);
//         char outputString[50 + 1] = "Javad Moslehi is a C programmer, he is 33.........";
//         fprintf(stdout, "%d\n", string_length(outputString));
//     }
// }
//
// // testing demo is correct and error codes are ok
// uint8_t* string_copy(uint8_t* __thisString__, size_t __thisStringTotalLength__, const uint8_t* inputString) {
//     return string_copyFromIndexToLength(__thisString__, __thisStringTotalLength__, inputString, 0, string_length(inputString));
// }
// void demo_string_copy() {
//     char inputString[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
//     {
//         char outputString[50] = {0};
//         int length;
//         char* p = NULL;
//         p = string_copy(NULL, ARRAY_LENGTH(outputString), inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, 0, inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, 0, inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, ARRAY_LENGTH(outputString), NULL);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, ARRAY_LENGTH(outputString), inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//     }
//     {
//         char outputString[5 + 1] = {0};
//         int length;
//         char* p = NULL;
//         p = string_copy(NULL, ARRAY_LENGTH(outputString), inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, 0, inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, 0, inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, ARRAY_LENGTH(outputString), NULL);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//         p = string_copy(outputString, ARRAY_LENGTH(outputString), inputString);
//         fprintf(stdout, "p: %s, outputString: %s\n", p, outputString);
//     }
// }
//
// //=============================================================================================================================================================
uint8_t* string_formatStringForTitleValue(uint8_t* outputString, size_t outputStringTotalCapacity, uint8_t* titleString,uint8_t* middleString, uint8_t* valueString) {
    //=====================================================================================================================================================================
    if (!outputString || ((int64_t)outputStringTotalCapacity <= 0) || string_isEmpty(titleString) ||string_isEmpty(middleString)|| string_isEmpty(valueString)) {
        return outputString ? outputString : NULL;
    }
    //=====================================================================================================================================================================
    size_t titleStringLength = string_length(titleString);
    size_t valueStringLength = string_length(valueString);

    size_t middleStringLength = string_length(middleString);
    //=====================================================================================================================================================================

    //=====================================================================================================================================================================
    strcpy(outputString, titleString);
    while (titleStringLength + valueStringLength + middleStringLength < outputStringTotalCapacity) {
        strcat(outputString, middleString);
        titleStringLength += middleStringLength;
    }
    strcat(outputString, valueString);
    return outputString;
}

