#ifndef _SIMPLETLV_H
#define _SIMPLETLV_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "Debug.h"
#include "libArray.h"
#include "libString.h"

#define SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE 1024
typedef struct {
    uint64_t tag;
    uint64_t length;
    uint8_t value[SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE];
} SimpleTlv;



SimpleTlv* const simpleTlv_reset(SimpleTlv* const __this__) ;
void simpleTlv_setTag(SimpleTlv* const __this__, uint64_t tag) ;
uint64_t simpleTlv_getTag(SimpleTlv* const __this__) ;
void simpleTlv_setLength(SimpleTlv* const __this__, uint64_t length) ;
uint64_t simpleTlv_getLength(SimpleTlv* const __this__) ;
void simpleTlv_setValue(SimpleTlv* const __this__, uint8_t inputValue[], uint64_t inputValueLength) ;
size_t simpleTlv_getValue(SimpleTlv* const __this__, uint8_t outputValue[], uint64_t outputValueTotalLength) ;
SimpleTlv* simpleTlv_simpleTlv(SimpleTlv* __this__, uint64_t tag, uint64_t length, uint8_t value[]);
//=============================================================================================================================================
uint8_t* simpleTlv_toString(SimpleTlv* __this__, uint8_t* outputString, size_t outputStringTotalLength) ;
uint8_t* simpleTlvArray_toString(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint8_t* outputString, size_t outputStringTotalLength) ;
SimpleTlv* simpleTlv_copy(SimpleTlv* __this__, SimpleTlv* input) ;
// negative result means    __this__ < input
// zero result means        __this__ == input
// positive result means    __this__ > input
int32_t simpleTlv_compare(SimpleTlv* __this__, SimpleTlv* input) ;
bool simpleTlv_equals(SimpleTlv* __this__, SimpleTlv* input) ;
size_t simpleTlvArray_setTagLengthValueAtIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index, uint64_t tag, uint64_t length, uint8_t value[]) ;
size_t simpleTlvArray_setSimpleTlvAtIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index, SimpleTlv* input);
size_t simpleTlvArray_resetIndex(SimpleTlv __thisArray__[], size_t __thisArrayTotalLength__, size_t index);
//======================================================================================================================================
bool simpleTlv_parseAsciiStringByTagHexString(SimpleTlv* __this__, uint8_t* inputAsciiStringOfSimpleTlv, size_t index, uint8_t* searchTagHexString);
size_t simpleTlvArray_parseHexStringOfSimpleTlvByTagHexStringArray(SimpleTlv __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputHexStringOfSimpleTlv, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) ;
size_t simpleTlvArray_parseAsciiStringOfSimpleTlvByTagHexStringArray(SimpleTlv __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputAsciiString, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) ;
int64_t simpleTlvArray_findSimpleTlvByTagValue(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint64_t searchTagValue);
int64_t simpleTlvArray_findSimpleTlvByTagHexString(SimpleTlv __thisArray__[], size_t __thisArrayLength__, uint8_t* searchTagHexString);


#endif