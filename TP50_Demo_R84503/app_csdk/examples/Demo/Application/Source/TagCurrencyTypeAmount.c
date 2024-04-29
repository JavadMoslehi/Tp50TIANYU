//=================================================================================================================================
#include "TagCurrencyTypeAmount.h"
//=================================================================================================================================
TagCurrencyTypeAmount* tagCurrencyTypeAmount_reset(TagCurrencyTypeAmount* __this__) {
    if (__this__) {
        memset(__this__, 0, sizeof(TagCurrencyTypeAmount));
    }
    return __this__;
}

//=================================================================================================================================
void tagCurrencyTypeAmount_setTag(TagCurrencyTypeAmount* __this__, uint8_t* tag) {
    if (__this__ && string_hasContent(tag)) {
        memset(__this__->tag, 0, sizeof(__this__->tag));
        strncpy(__this__->tag, tag, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->tag, tag));
    }
}
uint8_t* tagCurrencyTypeAmount_getTag(TagCurrencyTypeAmount* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->tag, NULL);
}
//=================================================================================================================================
void tagCurrencyTypeAmount_setCurrency(TagCurrencyTypeAmount* __this__, uint8_t* currency) {
    if (__this__ && string_hasContent(currency)) {
        memset(__this__->currency, 0, sizeof(__this__->currency));
        strncpy(__this__->currency, currency, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->currency, currency));
    }
}
uint8_t* tagCurrencyTypeAmount_getCurrency(TagCurrencyTypeAmount* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->currency, NULL);
}
//=================================================================================================================================
void tagCurrencyTypeAmount_setType(TagCurrencyTypeAmount* __this__, uint8_t* type) {
    if (__this__ && string_hasContent(type)) {
        memset(__this__->type, 0, sizeof(__this__->type));
        strncpy(__this__->type, type, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->type, type));
    }
}
uint8_t* tagCurrencyTypeAmount_getType(TagCurrencyTypeAmount* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->type, NULL);
}
//=================================================================================================================================
void tagCurrencyTypeAmount_setAmount(TagCurrencyTypeAmount* __this__, uint8_t* amount) {
    if (__this__ && string_hasContent(amount)) {
        memset(__this__->amount, 0, sizeof(__this__->amount));
        strncpy(__this__->amount, amount, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->amount, amount));
    }
}
uint8_t* tagCurrencyTypeAmount_getAmount(TagCurrencyTypeAmount* __this__) {
    return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->amount, NULL);
}
//=================================================================================================================================

TagCurrencyTypeAmount* tagCurrencyTypeAmount_tagCurrencyTypeAmount(TagCurrencyTypeAmount* __this__, uint8_t* tag, uint8_t* currency, uint8_t* type, uint8_t* amount) {
    if (__this__) {
        tagCurrencyTypeAmount_setTag(__this__, tag);
        tagCurrencyTypeAmount_setCurrency(__this__, currency);
        tagCurrencyTypeAmount_setType(__this__, type);
        tagCurrencyTypeAmount_setAmount(__this__, amount);
    }
    return __this__;
}
//=================================================================================================================================
uint8_t* tagCurrencyTypeAmount_toString(TagCurrencyTypeAmount* __this__, uint8_t* outputString, size_t outputSringTotalCapacity, bool simpleFormatStringStatus) {
    uint8_t* simpleFormatString = "%s%s%s%s";
    uint8_t* completeFormatString = "[TagCurrencyTypeAmount: [tag: %s], [curency: %s], [type: %s], [amount: %s]]";

    uint8_t* formatString = NULL;

    switch (simpleFormatStringStatus) {
        case true:
            formatString = simpleFormatString;
            break;
        case false:
            formatString = completeFormatString;
            break;
    }

    int64_t minimumCapacity = ((string_length(formatString) - (4 * string_length("%s")) + (TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING)));

    if (!__this__ || !outputSringTotalCapacity || (((int64_t)outputSringTotalCapacity - 1) <= minimumCapacity)) {
        return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
    }
    sprintf(outputString,
            formatString,
            tagCurrencyTypeAmount_getTag(__this__),
            tagCurrencyTypeAmount_getCurrency(__this__),
            tagCurrencyTypeAmount_getType(__this__),
            tagCurrencyTypeAmount_getAmount(__this__));
    return outputString;
}
//=================================================================================================================================
bool tagCurrencyTypeAmount_parseByTagAndCurrency(TagCurrencyTypeAmount* __this__, uint8_t* inputAsciiString, uint8_t* inputSearchTag, uint8_t* inputSearchCurrency) {
    bool result = false;
    if (!__this__ || string_isEmpty(inputAsciiString) || (string_isEmpty(inputSearchTag) || string_isEmpty(inputSearchCurrency)) || ((string_length(inputSearchTag) > TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING) || (string_length(inputSearchCurrency) > TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING))) {
        return result;
    }
    //==============================================================================================================
    uint8_t foundString[(TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING + TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING) + 1] = {0};
    strcpy(foundString + string_length(foundString), inputSearchTag);
    strcpy(foundString + string_length(foundString), inputSearchCurrency);
    int64_t index = string_indexOfString(inputAsciiString, foundString);
    if (index < 0) {
        return result;
    }
    //==============================================================================================================
    memset(foundString, 0, sizeof(foundString));
    strncpy(foundString, inputAsciiString + index, sizeof(foundString) - 1);
    //==============================================================================================================
    uint8_t tag[(TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TAG_STRING) + 1] = {0};
    strncpy(tag, foundString, sizeof(tag) - 1);

    uint8_t currency[(TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_CURRENCY_STRING) + 1] = {0};
    strncpy(currency, foundString + string_length(tag), sizeof(currency) - 1);

    uint8_t type[(TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_TYPE_STRING) + 1] = {0};
    strncpy(type, foundString + string_length(tag) + string_length(currency), sizeof(type) - 1);

    uint8_t amount[(TAG_CURRENCY_TYPE_AMOUNT_LENGTH_OF_AMOUNT_STRING) + 1] = {0};
    strncpy(amount, foundString + string_length(tag) + string_length(currency) + string_length(type), sizeof(amount) - 1);
    //==============================================================================================================
    tagCurrencyTypeAmount_reset(__this__);
    tagCurrencyTypeAmount_tagCurrencyTypeAmount(__this__, tag, currency, type, amount);
    result = true;
    return result;
}
//=================================================================================================================================

size_t tagCurrencyTypeAmountArray_parseByTagsAndCurrencysArrays(TagCurrencyTypeAmount __thisArray__[], size_t __thisArrayTotalCapacity__, uint8_t* inputAsciiString, uint8_t* inputSearchTags[], size_t inputSearchTagsLength, uint8_t* inputSearchCurrencies[], size_t inputSearchCurrenciesLength) {
    size_t __thisArrayRealLength__ = 0;
    if ((!__thisArray__ || ((int64_t)__thisArrayTotalCapacity__ <= 0)) || (string_isEmpty(inputAsciiString)) || (!inputSearchTags || ((int64_t)inputSearchTagsLength <= 0)) || (!inputSearchCurrencies || ((int64_t)inputSearchCurrenciesLength <= 0))) {
        return __thisArrayRealLength__;
    }
    //==============================================================================================================
    size_t inputSearchLength = OPERATOR_MINIMUM_OF_2_ARGUMENTS(inputSearchTagsLength, inputSearchCurrenciesLength);
    //==============================================================================================================
    for (size_t i = 0; i < inputSearchLength; i++) {
        if (tagCurrencyTypeAmount_parseByTagAndCurrency(&__thisArray__[i], inputAsciiString, inputSearchTags[i], inputSearchCurrencies[i])) {
            if (__thisArrayTotalCapacity__ <= 0) {
                break;
            }
            __thisArrayRealLength__++;
            __thisArrayTotalCapacity__--;
        }
    }
    return __thisArrayRealLength__;
}

// int tagCurrencyTypeAmount_parseHexStringToTagCurrencyTypeAmountArray(TagCurrencyTypeAmount outputTagCurrencyTypeAmount[], int* outputTagCurrencyTypeAmountLength, char* inputHexStringOfFiled63, char* inputDelimiatorString /*="KH26"*/) {
//     // int outputArrayLength = 0;
//     // if (outputTagCurrencyTypeAmount == NULL) {
//     //	*outputTagCurrencyTypeAmountLength = 0;
//     //	return -1;
//     // }
//     // if (inputString == NULL) {
//     //	*outputTagCurrencyTypeAmountLength = 0;
//     //	return -2;
//     // }
//     // if (inputDelimiatorString == NULL) {
//     //	*outputTagCurrencyTypeAmountLength = 0;
//     //	return -3;
//     // }
//     ////=========================================================================================================================
//     // int indexFrom = string_findIndexOfFirstSubString(inputString, inputDelimiatorString);
//     ////fprintf(stdout, "indexFrom: %d\n", indexFrom);
//     // if (indexFrom >= 0) {
//     //	char* separatorString = " ";
//     //	char* output[100] = { 0 };
//     //	int tokenCounts = string_splitStringByString(inputString + indexFrom + string_length(inputDelimiatorString), output, 100, separatorString);
//     //
//     //	//for (int i = 0; i < tokenCounts; i++) {
//     //	//	fprintf(stdout, "output[%d]: %s\n", i, output[i]);
//     //	//}
//     //
//     //	//=========================================================================================================================
//     //	outputArrayLength = tokenCounts / 4;
//     //	for (int i = 0; i < outputArrayLength; i++) {
//     //		string_copy(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), output[(i * 4) + 0]);
//     //		string_copy(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), output[(i * 4) + 1]);
//     //		string_copy(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), output[(i * 4) + 2]);
//     //		string_copy(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount), output[(i * 4) + 3]);
//     //	}
//     //	//=========================================================================================================================
//     //
//     //	//for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
//     //	//	fprintf(stdout, "tag: %s\n", outputTagCurrencyTypeAmount[i].tag);
//     //	//	fprintf(stdout, "currency: %s\n", outputTagCurrencyTypeAmount[i].currency);
//     //	//	fprintf(stdout, "type: %s\n", outputTagCurrencyTypeAmount[i].type);
//     //	//	fprintf(stdout, "amount: %s\n", outputTagCurrencyTypeAmount[i].amount);
//     //	//}
//     //
//     //	*outputTagCurrencyTypeAmountLength = outputArrayLength;
//     //	return 0;
//     // }
//     //*outputTagCurrencyTypeAmountLength = 0;
//     // return -4;

//     int outputArrayLength = 0;
//     if (outputTagCurrencyTypeAmount == NULL) {
//         *outputTagCurrencyTypeAmountLength = 0;
//         return -1;
//     }
//     if (inputHexStringOfFiled63 == NULL) {
//         *outputTagCurrencyTypeAmountLength = 0;
//         return -2;
//     }

//     char string[2024] = {0};
//     string_convertHexStringToAsciiString(string, ARRAY_LENGTH(string), inputHexStringOfFiled63);

//     // fprintf(stdout, "string: %s\n", string);
//     //=========================================================================================================================

//     //=========================================================================================================================
//     int indexFrom = string_findIndexOfFirstSubString(string, inputDelimiatorString);
//     // fprintf(stdout, "indexFrom: %d\n", indexFrom);
//     if (indexFrom >= 0) {
//         // char* separatorString = " ";
//         char* output[100] = {0};

//         // int tokenCounts = string_splitStringByString(string + indexFrom + string_length(inputDelimiatorString), output, 100, separatorString);
//         // fprintf(stdout, "tokenCounts: %d\n", tokenCounts);
//         // for (int i = 0; i < tokenCounts; i++) {
//         //	fprintf(stdout, "output[%d]: %s\n", i, output[i]);
//         // }
//         // fprintf(stdout, "======================\n");
//         // outputTagCurrencyTypeAmountLength = tokenCounts / 4;
//         // for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
//         //	string_copy(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), output[(i * 4) + 0]);
//         //	string_copy(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), output[(i * 4) + 1]);
//         //	string_copy(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), output[(i * 4) + 2]);
//         //	string_copy(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount), output[(i * 4) + 3]);
//         // }

//         outputArrayLength = string_length((unsigned char*)output[0]) / (string_length((unsigned char*)"0001") + string_length((unsigned char*)"364") + string_length((unsigned char*)"C") + string_length((unsigned char*)"000002000000"));
//         // fprintf(stdout, "outputTagCurrencyTypeAmountLength: %d\n", outputTagCurrencyTypeAmountLength);
//         int i;
//         for (i = 0; i < outputArrayLength; i++) {
//             string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].tag, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].tag), (unsigned char*)output[0], (i * 20), 4);
//             string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].currency, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].currency), (unsigned char*)output[0], (i * 20) + 4, 3);
//             string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].type, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].type), (unsigned char*)output[0], (i * 20) + 4 + 3, 1);
//             string_copyFromIndexToLength(outputTagCurrencyTypeAmount[i].amount, ARRAY_LENGTH(outputTagCurrencyTypeAmount[i].amount), (unsigned char*)output[0], (i * 20) + 4 + 3 + 1, 12);
//         }
//         // fprintf(stdout, "======================\n");
//         // for (int i = 0; i < outputTagCurrencyTypeAmountLength; i++) {
//         //	fprintf(stdout, "tag: %s, currency: %s, type: %s, amount: %s\n",
//         //		outputTagCurrencyTypeAmount[i].tag,
//         //		outputTagCurrencyTypeAmount[i].currency,
//         //		outputTagCurrencyTypeAmount[i].type,
//         //		outputTagCurrencyTypeAmount[i].amount);
//         // }
//         *outputTagCurrencyTypeAmountLength = outputArrayLength;
//         return 0;
//     }
//     *outputTagCurrencyTypeAmountLength = 0;
//     return -4;
// }
//=================================================================================================================================
