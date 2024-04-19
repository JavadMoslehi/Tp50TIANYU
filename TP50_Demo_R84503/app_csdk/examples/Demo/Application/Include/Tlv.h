#ifndef _TLV_H
#define _TLV_H
//==================================================================================================
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "Debug.h"
#include "DateTime.h"

//-----------------------------------------------------------------------------
// Defines
//-----------------------------------------------------------------------------
#define TLV_MAXIMUM_LENGTH_OF_VALUE 512
#define TLV_MAXIMUM_LENGTH_OF_CHILD 50
//-----------------------------------------------------------------------------

typedef struct Tlv {
    uint16_t tag;
    uint16_t length;
    uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE];
    //-------------------------
    struct Tlv* child[TLV_MAXIMUM_LENGTH_OF_CHILD];
    int32_t numberOfChild;
} Tlv;

uint16_t tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[]);

int32_t tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(uint8_t inputArray[], int64_t inputArrayLength);

int64_t tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(uint8_t outputTlv[], uint16_t* outputTlvLength, uint8_t inputArray[], int64_t inputArrayLength, int64_t index);
void tlv_getNextTlvInUnsignedCharArrayAsTlv(uint8_t outputTlvArray[], uint16_t* outputTlvArrayLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength);

bool tlv_findTagFromThisUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag);

bool tlv_tag_isConstructed(uint16_t aTag);
uint16_t tlv_setTagLengthValueInUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint16_t inputTag, uint8_t inputValue[], uint16_t inputLength);
void tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(uint16_t* outputTag, uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[], uint16_t inputArrayLength);
uint8_t* tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(uint8_t outputArray[], int32_t* outputArrayLength, uint8_t inputArray[], uint16_t inputArrayLength, uint16_t searchTag);

////===================================================================================================

void tlv_reset(Tlv* thisTlv);
void tlv_child_reset(Tlv* thisTlv);
Tlv* tlv_new();
void tlv_delete(Tlv* thisTlv);
uint8_t tlv_hasChild(Tlv* thisTlv);
void tlv_setTag(Tlv* thisTlv, uint16_t tag);
uint16_t tlv_getTag(Tlv* thisTlv);
uint16_t tlv_getLength(Tlv* thisTlv);
void tlv_setLength(Tlv* thisTlv, uint16_t length);
void tlv_setValue(Tlv* thisTlv, uint8_t inputValue[], uint16_t inputValueLength);
uint16_t tlv_getValue(Tlv* thisTlv, uint8_t outputValue[], uint16_t* outputValueLength);
void tlv_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength);
int32_t tlv_getNumberOfChild(Tlv* thisTlv);
void tlv_child_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength);
Tlv* tlvArray_new(int32_t length);
void tlvArray_delete(Tlv thisArray[], int32_t thisArrayLength);
void tlvArray_reset(Tlv thisTlvArray[], int32_t thisTlvArrayLength);
int32_t tlv_parseUnsingedCharArrayAsTlvs(Tlv outputTlv[], int32_t* outputTlvLength, uint8_t inputArrayAsTlv[], int32_t inputArrayAsTlvLength);
void tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(Tlv* thisTlv, uint8_t inputArrayAsTlv[], uint16_t inputArrayAsTlvLength);
// void tlv_debug(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, Tlv* thisTlv);
// void tlvArray_debug(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, Tlv tlv[], int32_t tlvLength);
void tlv_child_parse(Tlv* thisTlv);
bool tlv_findTag(Tlv* thisTlv, Tlv* outputTlv, uint16_t inputTag);
void tlv_findTagsListFromThisUnsignedCharArrayAsTlv(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength, uint16_t inputTagsArray[], int32_t inputTagsArrayLength);
int8_t* tlv_convertToHexString(Tlv* thisTlv, int8_t* outputString);
bool tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(int8_t* outputHexString, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag);
int32_t tlvArray_findFirstElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag);
int32_t tlvArray_findLastElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag);
bool tlv_equals(Tlv* thisTlv, Tlv* tlv);
//====================================================================================================================
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter);
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort);
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength);
//====================================================================================================================
int32_t tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(uint8_t inputArray[], int32_t inputArrayLength);
uint16_t tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(uint8_t inputArray[]);
int64_t tlv_getIndexOfTlInUnsignedCharArrayAsTl(uint8_t outputTl[], uint16_t* outputTlLength, uint8_t inputArray[], int32_t inputArrayLength, int64_t index);
void tlv_parseUnsingedCharArrayAsTls(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputArrayAsTls[], int32_t inputArrayAsTlsLength);
//=====================================================================================================================

int32_t tlvArray_getValueFromUnsignedCharArrayAsTlv(Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint8_t unsignedCharArrayAsTlv[], uint16_t unsignedCharArrayAsTlvLength);
unsigned char* unsignedCharArray_new(int length);
void unsignedCharArray_delete(unsigned char* thisArray);

void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength);
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) ;
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) ;
int unsignedLongLong_getNumberOfByteOfValue(unsigned long long input) ;

int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil) ;

char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger) ;

void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input);
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) ;







#define tlv_debug(booleanValue, titleString, thisTlv)                                                                  \
    {                                                                                                                  \
        debug_sendToCoolWatcher(booleanValue, "%s-----------------------------------------------------", titleString); \
        debug_sendToCoolWatcher(booleanValue, "%s {tag: %04X}", titleString, thisTlv->tag);                            \
        debug_sendToCoolWatcher(booleanValue, "%s {length: %04X}", titleString, thisTlv->length);                      \
        debug_uint8Array_sendToCoolWatcher(booleanValue, titleString, thisTlv->value, thisTlv->length);                \
        debug_sendToCoolWatcher(booleanValue, "%s {numberOfChild: %04X}", titleString, thisTlv->numberOfChild);        \
        size_t i;                                                                                                      \
        for (i = 0; i < thisTlv->numberOfChild; i++) {                                                                 \
            debug_sendToCoolWatcher(booleanValue, "%s %s child number %u", titleString, "[", i);                       \
            tlv_debug(booleanValue, titleString, thisTlv->child[i]);                                                   \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "]");                                          \
        }                                                                                                              \
        debug_sendToCoolWatcher(booleanValue, "%s-----------------------------------------------------", titleString); \
    }

#define tlvArray_debug(booleanValue, titleString, tlvArray, tlvArrayLength) \
    {                                                                       \
        if (tlvArray && tlvArrayLength > 0) {                               \
            int32_t i;                                                      \
            for (i = 0; i < tlvArrayLength; i++) {                          \
                tlv_debug(debugLevel, titleString, &tlvArray[i]);           \
            }                                                               \
        }                                                                   \
    }

#endif
