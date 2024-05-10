#ifndef _LIBSTRING_H
#define _LIBSTRING_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "LibArray.h"
#define STRING_EMPTY ""
#define STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisString, inputString) ((size_t)((((size_t)string_length(inputString)) > ((size_t)(sizeof(thisString) - 1)) ? (sizeof(thisString) - 1) : (string_length(inputString)))))

#define string_boolalpha(boolValue) ((uint8_t*)((((bool)boolValue) == true) ? "true" : "false"))

bool string_hasCapacityFor(uint8_t* __this__, size_t __thisTotalCapacity__, size_t theCharactersCountToBeWantToBeWrotenIntoString) ;

const size_t string_length(const char* const thisString);
bool string_isEmpty(const int8_t* const thisString);
bool string_hasContent(const int8_t* const thisString);
bool string_isDecimal(const int8_t* const thisString);
bool string_isHexaDecimal(const int8_t* const thisString);
size_t string_convertHexStringToUint8Array(uint8_t outputArray[], size_t outputArrayTotalCapacity, uint8_t* inputHexString);
int64_t string_convertHexStringToUint8Array1(uint8_t outputArray[], int64_t* outputArrayLength, uint8_t* inputHexString);
int string_convertHexStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, unsigned char* inputHexString);
uint8_t* string_separateIndexesByCharacter(uint8_t* outputString, int64_t outputStringTotalCapacity, const uint8_t* const thisString, const int64_t indexToIndex, const uint8_t separactorCharacter);
int unsignedCharArray_convertToCharacterString(unsigned char* outputCharString, unsigned char inputArray[], int inputArrayLength);
int string_convertHexStringToAsciiString2(char* outputAsciiString, int outputAsciiStringTotalLength, char* inputHexString);
uint64_t string_convertHexStringToUint64(const uint8_t* const thisString);
unsigned char char_convertHexaDecimalCharacterToNibbleByte(char inputHexaDecimalCharacter);
unsigned char unsignedChar_convertNibbleByteToLowerCaseHexaDecimalCharacter(unsigned char inputNibbleByte);
int string_convertHexStringToAsciiString(unsigned char* outputAsciiString, int outputAsciiStringTotalLength, const char* inputHexString);


char* string_substringFromIndexToLength(char* outputString, const char* inputString, int startIndex, int length);
char* string_subStringFromIndex(char* outputString, const char* inputString, int startIndex);
void string_convertAsciiStringToUnsignedCharArray(unsigned char outputArray[], int* outputArrayLength, char* inputAsciiString);
unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong(char* thisString);

int8_t* const string_reverseFromIndexToIndex(int8_t* const inputString, const size_t startIndex, const size_t endIndex);
int8_t* const string_reverseFromIndex(int8_t* const inputString, const size_t startIndex);
int8_t* const string_reverse(int8_t* const inputString);
uint8_t* string_removeLeftCharacters(const uint8_t* const __this__, uint8_t* outputString, const size_t outputStringTotalCapacity, const uint8_t leftPaddedCharacter) ;


































//============================================================================================================================================================
//char* string_subStringFromFirstString(const char* const inputString, const char* const subString);

uint8_t* string_subStringFromFirstString(const uint8_t* const __thisString__, const uint8_t* const subString) ;

 int64_t string_indexOfStringFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t* const subString) ;

 int64_t string_indexOfString(const uint8_t* const thisString, const uint8_t* const subString) ;

// size_t string_splittedCountsByString(uint8_t* const inputString, const uint8_t* const deliminatorString) ;

// uint8_t* string_splittedIndexByString(uint8_t* outputString, size_t outputStringTotalCapacity, const uint8_t* inputString, size_t index, const uint8_t* sepratorString) ;

// //=============================================================================================================================================================
// uint8_t* string_subStringFromLastString(const uint8_t* const __thisString__, const uint8_t* const subString) ;

// int64_t string_lastIndexOfStringFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t* const subString) ;

// int64_t string_lastIndexOfString(const uint8_t* const thisString, const uint8_t* const subString) ;

// //=============================================================================================================================================================
// uint8_t* const string_subStringFromIndexToIndex(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex, const size_t endIndex) ;

// uint8_t* const string_subStringFromIndexToLength(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex, const size_t length) ;

// uint8_t* const string_subStringFromIndex(uint8_t* const outputString, size_t outputStringTotalCapacity, const uint8_t* const inputString, const size_t startIndex) ;

// //=============================================================================================================================================================

// uint8_t* string_subStringFromFirstCharacter(const uint8_t* __thisString__, const uint8_t subCharacter) ;

// int64_t string_indexOfCharacterFromIndex(const uint8_t* const __thisString__, const size_t fromIndex, const uint8_t subCharacter) ;

// int64_t string_indexOfCharacter(const uint8_t* const __thisString__, const uint8_t subCharacter) ;

// //=============================================================================================================================================================
// // This function acts like strrchr
// uint8_t* string_subStringFromLastCharacter(const uint8_t* __thisString__, const uint8_t subCharacter) ;

// int64_t string_lastIndexOfCharacterFromIndex(const uint8_t* const thisString, const size_t fromIndex, const uint8_t subCharacter) ;

// int64_t string_lastIndexOfCharacter(const uint8_t* const thisString, const uint8_t subCharacter) ;

// //=============================================================================================================================================================
// uint8_t* string_copyFromIndexToLength(uint8_t* __thisString__, size_t __thisStringTotalLength__, const uint8_t* inputString, size_t fromIndex, size_t length);

// uint8_t* string_copy(uint8_t* __thisString__, size_t __thisStringTotalLength__, const uint8_t* inputString) ;

// //=============================================================================================================================================================

uint8_t* string_formatStringForTitleValue(uint8_t* outputString, size_t outputStringTotalCapacity, uint8_t* titleString,uint8_t* middleString, uint8_t* valueString) ;
//=============================================================================================================================================================





#endif