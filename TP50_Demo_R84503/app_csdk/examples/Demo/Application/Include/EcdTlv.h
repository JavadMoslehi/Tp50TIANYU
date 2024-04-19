#ifndef _ECDTLV_H
#define _ECDTLV_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "Debug.h"
#include "libArray.h"
#include "libString.h"



#define ECDTLV_MAXIMUM_LENGTH_OF_VALUE 1024
typedef struct {
    uint64_t tag;
    uint64_t length;
    uint8_t value[ECDTLV_MAXIMUM_LENGTH_OF_VALUE];
} EcdTlv;


EcdTlv* const ecdTlv_reset(EcdTlv* const thisEcdTlv);
void ecdTlv_setTag(EcdTlv* const thisEcdTlv, uint64_t tag);
uint64_t ecdTlv_getTag(EcdTlv* const thisEcdTlv);
void ecdTlv_setLength(EcdTlv* const thisEcdTlv, uint64_t length);
uint64_t ecdTlv_getLength(EcdTlv* const thisEcdTlv);
void ecdTlv_setValue(EcdTlv* const thisEcdTlv, uint8_t inputValue[], uint64_t inputValueLength);
size_t ecdTlv_getValue(EcdTlv* const thisEcdTlv, uint8_t outputValue[], uint64_t outputValueTotalLength);
EcdTlv* ecdTlv_ecdTlv(EcdTlv* thisEcdTlv, uint64_t tag, uint64_t length, uint8_t value[]);
uint8_t* ecdTlv_toString(EcdTlv* thisEcdTlv, uint8_t* outputString, size_t outputStringTotalLength);
uint8_t* ecdTlvArray_toString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* outputString, size_t outputStringTotalLength) ;
EcdTlv* ecdTlv_copy(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
int32_t ecdTlv_compare(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
bool ecdTlv_equals(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
size_t ecdTlvArray_setTagLengthValueAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, uint64_t tag, uint64_t length, uint8_t value[]);
size_t ecdTlvArray_setEcdTlvAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, EcdTlv* inputEcdTlv);
size_t ecdTlvArray_resetIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex);
bool ecdTlv_parseAsciiStringByTagHexString(EcdTlv* thisEcdTlv, uint8_t* inputAsciiStringOfEcdTlv, size_t index, uint8_t* searchTagHexString);
size_t ecdTlvArray_parseHexStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputHexStringOfEcdTlv, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength);
size_t ecdTlvArray_parseAsciiStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputAsciiString, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) ;
int64_t ecdTlvArray_findEcdTlvByTagValue(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint64_t searchTagValue);
int64_t ecdTlvArray_findEcdTlvByTagHexString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* searchTagHexString);

#endif