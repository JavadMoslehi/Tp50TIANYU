#ifndef _TAG_CURRENCY_TYPE_AMOUNT_H
#define _TAG_CURRENCY_TYPE_AMOUNT_H
//=================================================================================================================================
#include <stdbool.h>
#include <stdint.h>

#include "libString.h"
#include "Operator.h"

//=================================================================================================================================
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING 4
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING 3
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING 1
#define TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING 12

//=================================================================================================================================
typedef struct {
    uint8_t tag[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING + 1];
    uint8_t currency[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING + 1];
    uint8_t type[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING + 1];
    uint8_t amount[TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING + 1];
} TagCurrencyTypeAmount;
//=================================================================================================================================
TagCurrencyTypeAmount* tagCurrencyTypeAmount_reset(TagCurrencyTypeAmount* __this__);
//=================================================================================================================================
void tagCurrencyTypeAmount_setTag(TagCurrencyTypeAmount* __this__, uint8_t* tag);
uint8_t* tagCurrencyTypeAmount_getTag(TagCurrencyTypeAmount* __this__);
//=================================================================================================================================
void tagCurrencyTypeAmount_setCurrency(TagCurrencyTypeAmount* __this__, uint8_t* currency);
uint8_t* tagCurrencyTypeAmount_getCurrency(TagCurrencyTypeAmount* __this__);
//=================================================================================================================================
void tagCurrencyTypeAmount_setType(TagCurrencyTypeAmount* __this__, uint8_t* type);
uint8_t* tagCurrencyTypeAmount_getType(TagCurrencyTypeAmount* __this__);
//=================================================================================================================================
void tagCurrencyTypeAmount_setAmount(TagCurrencyTypeAmount* __this__, uint8_t* amount);
uint8_t* tagCurrencyTypeAmount_getAmount(TagCurrencyTypeAmount* __this__);
//=================================================================================================================================
TagCurrencyTypeAmount* tagCurrencyTypeAmount_tagCurrencyTypeAmount(TagCurrencyTypeAmount* __this__, uint8_t* tag, uint8_t* currency, uint8_t* type, uint8_t* amount);
//=================================================================================================================================
uint8_t* tagCurrencyTypeAmount_toString(TagCurrencyTypeAmount* __this__, uint8_t* outputString, size_t outputSringTotalCapacity, bool simpleFormatString) ;
//=================================================================================================================================
bool tagCurrencyTypeAmount_parseByTagAndCurrency(TagCurrencyTypeAmount* __this__, uint8_t* inputAsciiString, uint8_t* inputSearchTag, uint8_t* inputSearchCurrency) ;
//=================================================================================================================================
size_t tagCurrencyTypeAmountArray_parseByTagsAndCurrencysArrays(TagCurrencyTypeAmount __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputAsciiString, uint8_t* inputSearchTags[], size_t inputSearchTagsLength, uint8_t* inputSearchCurrencies[], size_t inputSearchCurrenciesLength) ;
//=================================================================================================================================


#endif
