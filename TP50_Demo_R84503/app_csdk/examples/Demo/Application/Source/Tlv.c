#include "Tlv.h"

//====================================================================================================================
static uint16_t getUnsignedShortFromArray(uint8_t inputArray[]) {
    return (uint16_t)((uint16_t) * (inputArray + 1) + (uint16_t)(*inputArray << 8));
}
//==================================================================================================
uint16_t tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (!inputArray) {
        return 0;
    }
    return (uint16_t)(tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) +
                      tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray) +
                      tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
}
uint16_t tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (!inputArray) {
        return 0;
    }
    return (uint16_t)(((*inputArray & 0x1F) == 0x1F) ? 2 : 1);
}
uint16_t tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (!inputArray) {
        return 0;
    }

    if ((*inputArray & 0x1F) != 0x1F) {  // tag is 1 byte
        return (uint16_t)(*inputArray);
    }
    return getUnsignedShortFromArray(inputArray);  // tag is 2 bytes
}
uint16_t tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    uint8_t* pointer;
    if (!inputArray) {
        return 0;
    }
    pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if (*pointer & 0x80) {
        return (uint16_t)((*pointer & 0x7F) + 1);
    }
    return 1;
}
uint16_t tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    uint8_t* pointer;
    if (inputArray == NULL) {
        return 0;
    }
    pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if ((*pointer & 0x80) == 0) {
        return *pointer;
    } else if (*pointer == 0x81) {
        return *(pointer + 1);
    } else if (*pointer == 0x82) {
        return getUnsignedShortFromArray(pointer + 1);
    }
    return 0xFFFF;
}
uint16_t tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    return tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
}
uint16_t tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[]) {
    uint16_t valueLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
    *outputValueLength = valueLength;
    memmove(outputValue, inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray), tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
    return valueLength;
}
//==================================================================================================
int32_t tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(uint8_t inputArray[], int64_t inputArrayLength) {
    int64_t indexOfNextTlv = 0;
    uint16_t thisTlvLength = 0;
    int32_t tlvNumbers = 0;
    while (indexOfNextTlv < inputArrayLength) {
        thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
        indexOfNextTlv += thisTlvLength;
        tlvNumbers++;
    }
    return tlvNumbers;
}
int64_t tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(uint8_t outputTlv[], uint16_t* outputTlvLength, uint8_t inputArray[], int64_t inputArrayLength, int64_t index) {
    int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
    int32_t indexOfNextTlv = 0;
    uint16_t thisTlvLength = 0;
    if (0 <= index && index < tlvs) {
        int32_t i;
        for (i = 0; i < index; i++) {
            thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
            indexOfNextTlv += thisTlvLength;
        }
        memmove(outputTlv, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv));
        *outputTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
        return index;
    } else {
        *outputTlvLength = 0;
        return -1;
    }
}
void tlv_getNextTlvInUnsignedCharArrayAsTlv(uint8_t outputTlvArray[], uint16_t* outputTlvArrayLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength) {
    if (inputTlvArray == NULL) {
        return;
    }
    uint16_t currentTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray);
    uint16_t nextTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray + currentTlvTotalLength);
    if (currentTlvTotalLength + nextTlvTotalLength <= inputTlvArrayLength) {
        memmove(outputTlvArray, inputTlvArray + currentTlvTotalLength, nextTlvTotalLength);
        *outputTlvArrayLength = nextTlvTotalLength;
        return;
    } else {
        *outputTlvArrayLength = 0;
    }
}
bool tlv_findTagFromThisUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag) {
    int32_t totlaTlvArrays = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
    int32_t i;
    for (i = 0; i < totlaTlvArrays; i++) {
        uint8_t thisOutputArray[TLV_MAXIMUM_LENGTH_OF_VALUE];
        uint16_t thisOutputArrayLength = 0;

        tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(thisOutputArray, &thisOutputArrayLength, inputArray, inputArrayLength, i);
        uint16_t thisTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray);

        if (searchedTag == thisTag) {  // searchedTag == thisTag
            memmove(outputArray, thisOutputArray, thisOutputArrayLength);
            *outputArrayLength = thisOutputArrayLength;
            return 1;
        } else {
            if (tlv_tag_isConstructed(thisTag) == true) {  // if is Constructed go to childs

                if (1 == tlv_findTagFromThisUnsignedCharArrayAsTlv(outputArray,
                                                                   outputArrayLength,
                                                                   thisOutputArray +
                                                                       tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) +
                                                                       tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
                                                                   thisOutputArrayLength -
                                                                       tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) -
                                                                       tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
                                                                   searchedTag)) {
                    return 1;
                }
            } else {  // if is not constructed continue loop
                continue;
            }
        }
    }
    *outputArrayLength = 0;  // return false//not found tag
    return 0;
}

bool tlv_tag_isConstructed(uint16_t inputTag) {
    uint8_t firstByteOfTag = (uint8_t)((inputTag > 0x00FF) ? (inputTag >> 8) : (inputTag));
    if (((firstByteOfTag & 0xFF) & 0x20) != 0) {
        return true;
    }
    return false;
}
uint16_t tlv_setTagLengthValueInUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint16_t inputTag, uint8_t inputValue[], uint16_t inputLength) {
    uint16_t lengthOfOutput = 0;
    // tag
    if (inputTag > 0x00FF) {
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag & 0x00FF);
    } else {
        outputArray[lengthOfOutput++] = (uint8_t)inputTag;
    }
    // length
    if (inputLength < 0x0080) {
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else if (inputLength < 0x0100) {
        outputArray[lengthOfOutput++] = 0x81;
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else {
        outputArray[lengthOfOutput++] = 0x82;
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength & 0x00FF);
    }
    // value
    // memcpy(outputArray + lengthOfOutput, inputValue, inputLength);
    memmove(outputArray + lengthOfOutput, inputValue, inputLength);
    lengthOfOutput += inputLength;

    *outputArrayLength = lengthOfOutput;
    return lengthOfOutput;
}
void tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(uint16_t* outputTag, uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[], uint16_t inputArrayLength) {
    *outputTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(outputValue, outputValueLength, inputArray);
}
//===================================================================================================
uint8_t* tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(uint8_t outputArray[], int32_t* outputArrayLength, uint8_t inputArray[], uint16_t inputArrayLength, uint16_t searchTag) {
    uint8_t* pointerOfBytes;
    if (inputArray == NULL) {
        return NULL;
    }

    pointerOfBytes = inputArray;
    while (pointerOfBytes < inputArray + inputArrayLength) {
        if (tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(pointerOfBytes) == searchTag) {
            uint16_t totalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
            memmove(outputArray, pointerOfBytes, totalLength);
            *outputArrayLength = totalLength;
            return pointerOfBytes;
        }
        pointerOfBytes += tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
    }
    return NULL;
}
//===================================================================================================
void tlv_reset(Tlv* thisTlv) {
    thisTlv->tag = 0;
    thisTlv->length = 0;
    memset(thisTlv->value, 0, sizeof(thisTlv->value));
    tlv_child_reset(thisTlv);
}
// main version
void tlv_child_reset_1(Tlv* thisTlv) {
    if (thisTlv) {
        int32_t i;
        switch (thisTlv->numberOfChild) {
            case 0:
                for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
                    thisTlv->child[i] = NULL;
                }
                break;
            default:
                for (i = 0; i < thisTlv->numberOfChild; i++) {
                    free(thisTlv->child[i]);
                    thisTlv->child[i] = NULL;
                }
                break;
        }
        thisTlv->numberOfChild = 0;
    }
}
// current version
void tlv_child_reset(Tlv* thisTlv) {
    if (thisTlv) {
        int32_t i = 0;
        bool mustBeFreeMemory = false;
        (thisTlv->numberOfChild > 0) ? (mustBeFreeMemory = true) : (mustBeFreeMemory = false);
        int32_t count = (mustBeFreeMemory ? thisTlv->numberOfChild : TLV_MAXIMUM_LENGTH_OF_CHILD);
        for (i = 0; i < count; i++) {
            mustBeFreeMemory ? (free(thisTlv->child[i])) : NULL;
            thisTlv->child[i] = NULL;
        }
        thisTlv->numberOfChild = 0;
    }
}
// current version that works
void tlv_child_reset_2(Tlv* thisTlv) {
    if (thisTlv) {
        int32_t i;
        for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
            thisTlv->child[i] = NULL;
        }
        thisTlv->numberOfChild = 0;
    }
}
Tlv* tlv_new() {
    Tlv* tlv = (Tlv*)malloc(sizeof(Tlv));
    if (!tlv) {
        return NULL;
    }
    tlv->numberOfChild = 0;
    tlv_reset(tlv);

    return tlv;
}
void tlv_delete(Tlv* thisTlv) {
    if (thisTlv) {
        tlv_reset(thisTlv);
        free(thisTlv);
    }
}
uint8_t tlv_hasChild(Tlv* thisTlv) {
    if (thisTlv != NULL) {
        return tlv_tag_isConstructed(thisTlv->tag);
    }
    return 0;
}
void tlv_setTag(Tlv* thisTlv, uint16_t tag) {
    if (thisTlv != NULL) {
        thisTlv->tag = tag;
    }
}
uint16_t tlv_getTag(Tlv* thisTlv) {
    if (thisTlv != NULL) {
        return thisTlv->tag;
    }
    return 0;
}
uint16_t tlv_getLength(Tlv* thisTlv) {
    if (thisTlv != NULL) {
        return thisTlv->length;
    }
    return 0;
}
void tlv_setLength(Tlv* thisTlv, uint16_t length) {
    if (thisTlv != NULL) {
        thisTlv->length = length;
    }
}
void tlv_setValue(Tlv* thisTlv, uint8_t inputValue[], uint16_t inputValueLength) {
    if (thisTlv != NULL) {
        memset(thisTlv->value, 0, TLV_MAXIMUM_LENGTH_OF_VALUE);
        memmove(thisTlv->value, inputValue, inputValueLength);
        tlv_setLength(thisTlv, inputValueLength);
    }
}
uint16_t tlv_getValue(Tlv* thisTlv, uint8_t outputValue[], uint16_t* outputValueLength) {
    if (thisTlv != NULL) {
        uint16_t outputLength = tlv_getLength(thisTlv);
        memmove(outputValue, thisTlv->value, outputLength);
        *outputValueLength = outputLength;
        return outputLength;
    }
    return 0;
}
void tlv_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
    if (thisTlv != NULL) {
        tlv_setTag(thisTlv, inputTag);
        tlv_setValue(thisTlv, inputValue, inputValueLength);
        tlv_child_reset(thisTlv);
    }
}
int32_t tlv_getNumberOfChild(Tlv* thisTlv) {
    if (thisTlv != NULL) {
        return thisTlv->numberOfChild;
    }
    return 0;
}
void tlv_child_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
    if (thisTlv->numberOfChild < TLV_MAXIMUM_LENGTH_OF_CHILD) {
        if ((thisTlv->child[thisTlv->numberOfChild] = tlv_new()) != NULL) {
            // #ifdef DEBUG_LEVEL_ON_TLV
            //			int32_t i;
            //			for (i = 0; i < inputValueLength; i++) {
            //				communicationPort_usb_characterArray_sendElementAsHexaDecimal("inputValue[", i, "]: ", inputValue[i], ", ");
            //			}
            // #endif

            memset(thisTlv->child[thisTlv->numberOfChild], 0, sizeof(Tlv));
            tlv_setTlv(thisTlv->child[thisTlv->numberOfChild], inputTag, inputValue, inputValueLength);
            thisTlv->numberOfChild++;
        }
    }
}
void tlv_child_delete(Tlv* thisTlv) {
    if (thisTlv) {
        int32_t i;
        for (i = 0; i < thisTlv->numberOfChild; i++) {
            tlv_delete(thisTlv->child[i]);
        }
    }
}
// TODO: this version must be fixed
Tlv* tlvArray_new_1(int32_t length) {
    Tlv* tlvArray = (Tlv*)malloc(length * sizeof(Tlv));
    if (!tlvArray) {
        return NULL;
    }
    tlvArray_reset(tlvArray, length);
    return tlvArray;
}
// the true version
Tlv* tlvArray_new(int32_t length) {
    Tlv* tlvArray = (Tlv*)malloc(length * sizeof(Tlv));
    if (!tlvArray) {
        return NULL;
    }
    memset(tlvArray, 0, (length * sizeof(Tlv)));
    // tlvArray_reset(tlvArray, length);
    return tlvArray;
}
void tlvArray_delete(Tlv thisArray[], int32_t thisArrayLength) {
    tlvArray_reset(thisArray, thisArrayLength);
    free((void*)thisArray);
}
void tlvArray_reset(Tlv thisTlvArray[], int32_t thisTlvArrayLength) {
    if (thisTlvArray && thisTlvArrayLength > 0) {
        int32_t i;
        for (i = 0; i < thisTlvArrayLength; i++) {
            tlv_reset(&thisTlvArray[i]);
        }
    }
}
void tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(Tlv* thisTlv, uint8_t inputArrayAsTlv[], uint16_t inputArrayAsTlvLength) {
    tlv_reset(thisTlv);
    tlv_setTag(thisTlv, tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
    tlv_setValue(thisTlv,
                 inputArrayAsTlv + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv),
                 tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
}
int32_t tlv_parseUnsingedCharArrayAsTlvs(Tlv outputTlv[], int32_t* outputTlvLength, uint8_t inputArrayAsTlv[], int32_t inputArrayAsTlvLength) {
    int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArrayAsTlv, inputArrayAsTlvLength);
    int32_t i;
    for (i = 0; i < tlvs; i++) {
        uint8_t outputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = {0};
        uint16_t outputTlvArrayLength = 0;
        tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, inputArrayAsTlv, inputArrayAsTlvLength, i);
        {
            uint16_t tag = 0;
            uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = {0};
            uint16_t valueLength = 0;
            tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, outputTlvArray, outputTlvArrayLength);
            tlv_setTlv(&outputTlv[i], tag, value, valueLength);
        }
        if (tlv_hasChild(&outputTlv[i]) == true) {
            tlv_child_parse(&outputTlv[i]);
        } else {
        }
    }
    *outputTlvLength = tlvs;

    ////this below function must be uncommented, because it do debug operation for total tlv and it is long, it has been uncommented
    // tlvArray_debug(outputTlv, tlvs);
    return tlvs;
}

void tlv_child_parse(Tlv* thisTlv) {
    int32_t childTlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(thisTlv->value, thisTlv->length);
    int32_t j;
    for (j = 0; j < childTlvs; j++) {
        uint16_t childTag = 0;
        uint8_t childOutputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = {0};
        uint16_t childOutputTlvArrayLength = 0;
        tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(childOutputTlvArray, &childOutputTlvArrayLength, thisTlv->value, thisTlv->length, j);
        {
            uint16_t tag = 0;
            uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = {0};
            uint16_t valueLength = 0;
            tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, childOutputTlvArray, childOutputTlvArrayLength);
            tlv_child_setTlv(thisTlv, tag, value, valueLength);
        }
        if (tlv_hasChild(thisTlv->child[j]) == true) {
            tlv_child_parse(thisTlv->child[j]);
        }
    }
}
bool tlv_findTag(Tlv* thisTlv, Tlv* outputTlv, uint16_t inputTag) {
    if (thisTlv != NULL) {
        //============================================================================================================
        tlv_reset(outputTlv);
        //============================================================================================================
        if (thisTlv->tag == inputTag) {
            tlv_setTag(outputTlv, thisTlv->tag);
            tlv_setValue(outputTlv, thisTlv->value, thisTlv->length);
            return true;
        }
        //============================================================================================================
        if (tlv_hasChild(thisTlv) == true) {
            int32_t j = 0;
            while (thisTlv->child[j] != NULL) {
                if (tlv_findTag(thisTlv->child[j], outputTlv, inputTag) == true) {
                    return true;
                }
                j++;
            }
        }
        //============================================================================================================
        return false;
        //============================================================================================================
    }
    //============================================================================================================
    return false;
}
void tlv_findTagsListFromThisUnsignedCharArrayAsTlv(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength, uint16_t inputTagsArray[], int32_t inputTagsArrayLength) {
    int32_t numberOfoutputTlvs = 0;
    if (!inputTlvArray) {
        *outputTlvsLength = 0;
        return;
    }

    if (inputTlvArrayLength == 0) {
        *outputTlvsLength = 0;
        return;
    }

    //================================================================================================================
    if (!inputTagsArray) {
        *outputTlvsLength = 0;
        return;
    }
    if (inputTagsArrayLength == 0) {
        *outputTlvsLength = 0;
        return;
    }

    //================================================================================================================
    if (!outputTlvs) {
        *outputTlvsLength = 0;
        return;
    }
    //================================================================================================================
#define TLV_ARRAY_MAXIMUM_LENGTH 100  // const int32_t outputParsedTlvsMaximumLength = 100;
    //================================================================================================================
    Tlv* outputParsedTlvs = tlvArray_new(TLV_ARRAY_MAXIMUM_LENGTH);  // Tlv outputParsedTlvs[TLV_ARRAY_MAXIMUM_LENGTH] = {0};
    int32_t outputParsedTlvsLength = 0;
    if (!outputParsedTlvs) {
        return;
    } else {
        tlvArray_reset(outputParsedTlvs, TLV_ARRAY_MAXIMUM_LENGTH);
        //============================================================================================================
        tlv_parseUnsingedCharArrayAsTlvs(outputParsedTlvs, &outputParsedTlvsLength, inputTlvArray, inputTlvArrayLength);
        int32_t i;
        int32_t j;
        for (i = 0; i < outputParsedTlvsLength; i++) {
            for (j = 0; j < inputTagsArrayLength; j++) {
                Tlv foundTlv = {0};
                switch (tlv_findTag(&outputParsedTlvs[i], &foundTlv, inputTagsArray[j])) {
                    case true:
                        outputTlvs[numberOfoutputTlvs++] = foundTlv;  // memcpy(&outputTlvs[numberOfoutputTlvs++], &foundTlv, sizeof(foundTlv));
                        break;
                    case false:
                        break;
                }
            }
        }
        //============================================================================================================
        // free(outputParsedTlvs);

        tlvArray_delete(outputParsedTlvs, TLV_ARRAY_MAXIMUM_LENGTH);
        *outputTlvsLength = numberOfoutputTlvs;
    }
}
char unsignedChar_convertToHexString(unsigned char* outputHexString, unsigned char inputCharacter) {
	if (0 > inputCharacter || inputCharacter > 255/*0xFF*/) {
		return -1;
	}
	sprintf(outputHexString, "%02hhX", inputCharacter);
	outputHexString[1 * 2] = '\0';
	return 0;
}
char unsignedShort_convertToHexString(unsigned char* outputHexString, unsigned short inputShort) {
	if (0 > inputShort || inputShort > 65535/*0xFFFF*/) {
		return -1;
	}
	switch (sizeof(inputShort)) {
		case 2:
			sprintf(outputHexString, "%04hX", inputShort);
			break;
		case 4:
			sprintf(outputHexString, "%08hX", inputShort);
			break;
	}
	return 0;
}
int unsignedCharArray_convertToHexString(unsigned char* outputHexString, unsigned char inputArray[], int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {

		sprintf(outputHexString + (i * 2), "%02hhX", inputArray[i]);

	}
	outputHexString[i * 2] = '\0';
	return (i * 2);
}
int8_t* tlv_convertToHexString(Tlv* thisTlv, int8_t* outputHexString) {
    // if (thisTlv != NULL) {
    //	//============================================================================================================
    //	int8_t hexString[2000 + 1] = { 0 };
    //	//============================================================================================================
    //	if (thisTlv->tag > 0xFF) {
    //		unsignedShort_convertToHexString(hexString + strlen(hexString), thisTlv->tag);
    //	}
    //	else {
    //		unsignedChar_convertToHexString(hexString + strlen(hexString), thisTlv->tag);
    //	}
    //	//============================================================================================================
    //	if (thisTlv->length > 0xFF) {
    //		unsignedShort_convertToHexString(hexString + strlen(hexString), thisTlv->length);
    //	}
    //	else {
    //		unsignedChar_convertToHexString(hexString + strlen(hexString), thisTlv->length);
    //	}
    //	//============================================================================================================
    //	unsignedCharArray_convertToHexString(hexString + strlen(hexString), thisTlv->value, thisTlv->length);
    //	//============================================================================================================
    //	strcpy(outputHexString, hexString);
    //	//============================================================================================================
    //	return outputHexString;
    // }
    // return NULL;
    if (thisTlv && outputHexString) {
        //============================================================================================================
        if (thisTlv->tag > 0xFF) {
            unsignedShort_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->tag);
        } else {
            unsignedChar_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->tag);
        }
        //============================================================================================================
        if (thisTlv->length > 0xFF) {
            unsignedShort_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->length);
        } else {
            unsignedChar_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->length);
        }
        //============================================================================================================
        unsignedCharArray_convertToHexString(outputHexString + strlen(outputHexString), thisTlv->value, thisTlv->length);
        //============================================================================================================
        return outputHexString;
    }
    return NULL;
}
bool tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(int8_t* outputHexString, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag) {
    Tlv outputTlv[20] = {0};
    int32_t outputTlvLength = 0;
    tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, inputArrayLength);
    int32_t i;
    for (i = 0; i < outputTlvLength; i++) {
        Tlv foundTlvByTag;
        tlv_reset(&foundTlvByTag);
        if (tlv_findTag(&outputTlv[i], &foundTlvByTag, searchedTag) == true) {
            tlv_convertToHexString(&foundTlvByTag, outputHexString);
            return true;
        }
        tlv_convertToHexString(&foundTlvByTag, outputHexString);
    }
    return false;
}
int32_t tlvArray_findFirstElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag) {
    int32_t i;
    for (i = 0; i < thisTlvArrayLength; i++) {
        if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
            memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
            // f = outputTlvs[i];
            return i;
        }
    }
    return -1;
}
int32_t tlvArray_findLastElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag) {
    int32_t i;
    for (i = thisTlvArrayLength; i >= 0; i--) {
        // if (thisTlvArray[i].tag == searchTag) {
        if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
            memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
            // f = outputTlvs[i];
            return i;
        }
    }
    return -1;
}
bool tlv_equals(Tlv* thisTlv, Tlv* tlv) {
    if (thisTlv == NULL && tlv == NULL) {
        return true;  // true
    }
    //==================================================
    if (thisTlv == NULL || tlv == NULL) {
        return false;  // false
    }
    //==================================================
    if (thisTlv == tlv) {
        return true;  // true
    }
    //==================================================
    return (memcmp(thisTlv, tlv, sizeof(*thisTlv)) == 0) ? 1 : 0;
}
//=====================================================================================================================
int32_t tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(uint8_t inputArray[], int32_t inputArrayLength) {
    int32_t i = 0;
    int32_t tlsNumber = 0;
    do {
        // valueOfTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i);
        // valueOfLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
        // fprintf(stdout, "%hX %hX\n", valueOfTag, valueOfLength);

        i += tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
        tlsNumber++;
    } while (i < inputArrayLength);
    return tlsNumber;
}
uint16_t tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(uint8_t inputArray[]) {
    if (inputArray == NULL) {
        return 0;
    }
    return (uint16_t)(tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) +
                      tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
}
int64_t tlv_getIndexOfTlInUnsignedCharArrayAsTl(uint8_t outputTl[], uint16_t* outputTlLength, uint8_t inputArray[], int32_t inputArrayLength, int64_t index) {
    int32_t tls = tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(inputArray, inputArrayLength);
    int32_t indexOfNextTlv = 0;
    uint16_t thisTlvLength = 0;
    if (0 <= index && index < tls) {
        int32_t i;
        for (i = 0; i < index; i++) {
            thisTlvLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
            indexOfNextTlv += thisTlvLength;
        }
        memmove(outputTl, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv));
        *outputTlLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
        return index;
    } else {
        *outputTlLength = 0;
        return -1;
    }
}
void tlv_parseUnsingedCharArrayAsTls(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputArrayAsTls[], int32_t inputArrayAsTlsLength) {
    int32_t temporary = 0;
    //================================================================================================================
    uint8_t outputArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = {0};
    uint16_t outputArrayLength = 0;
    while (tlv_getIndexOfTlInUnsignedCharArrayAsTl(outputArray, &outputArrayLength, inputArrayAsTls, inputArrayAsTlsLength, temporary) != -1) {
        tlv_reset(&outputTlvs[temporary]);
        tlv_setTag(&outputTlvs[temporary], tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(outputArray));
        tlv_setLength(&outputTlvs[temporary], tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(outputArray));
        temporary++;
    }
    *outputTlvsLength = temporary;
}

//=====================================================================================================================
int32_t tlvArray_getValueFromUnsignedCharArrayAsTlv(Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint8_t unsignedCharArrayAsTlv[], uint16_t unsignedCharArrayAsTlvLength) {
    if (!thisTlvArray || !unsignedCharArrayAsTlv) {
        return 0;
    }
    int32_t i;
    for (i = 0; i < thisTlvArrayLength; i++) {
        if (tlv_getLength(&thisTlvArray[i]) == 0) {
            uint8_t temporary[512] = {0};
            uint16_t temporaryLength = 0;
            if (tlv_findTagFromThisUnsignedCharArrayAsTlv(temporary, &temporaryLength, unsignedCharArrayAsTlv, unsignedCharArrayAsTlvLength, tlv_getTag(&thisTlvArray[i])) == true) {
                tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(&thisTlvArray[i], temporary, temporaryLength);
            }
        }
    }
    return 1;
}
unsigned char* unsignedCharArray_new(int length) {
	unsigned char* unsignedCharArray = (unsigned char*)malloc(length * sizeof(unsigned char));
	if (unsignedCharArray == NULL) {
		return NULL;
	}
	memset(unsignedCharArray, NULL, length * sizeof(unsigned char));
	return unsignedCharArray;
}
void unsignedCharArray_delete(unsigned char* thisArray) {
	
	free(thisArray);
}
void unsignedCharArray_reset(unsigned char thisArray[], int thisArrayLength) {
	memset(thisArray, 0, thisArrayLength * sizeof(thisArray[0]));
}
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) {
	unsigned int numberOfDigits = 0;
	do {
		input /= 10;
		++numberOfDigits;
	} while (input != 0);
	return numberOfDigits;
}


void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 8;
		(*(thisArray + index + 1)) = input >> 0;
	}
	return;
}
int unsignedLongLong_getNumberOfByteOfValue(unsigned long long input) {
	char hexString[50 + 1] = { 0 };
	sprintf(hexString, "%X", input);
	return ((strlen(hexString) % 2 == 0) ? (strlen(hexString) / 2) : ((strlen(hexString) / 2) + 1));
}
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil) {
	DateTime gregorianDateTime;
	DateTime solarDateTime;
	dateTime_getCurrentDateTime(&gregorianDateTime);
	dateTime_convertDateFromGregorianToPersian(&solarDateTime, &gregorianDateTime);
	srand((unsigned int)dateTime_generateRandomNumberFromThisTime(&solarDateTime));
	//============================================================================================================================================
	if (inputFloor == inputCeil) {
		if (inputFloor < 0) {
			inputFloor = 0;
		}
		else if (0 < inputFloor && inputFloor < 0xFFFFFFFF) {
			;
		}
		else if (inputFloor > 0xFFFFFFFF) {
			inputFloor = 0xFFFFFFFF;
		}
		if (inputCeil < 0) {
			inputCeil = 0;
		}
		else if (0 < inputCeil && inputCeil < 0xFFFFFFFF) {
			;
		}
		else if (inputCeil > 0xFFFFFFFF) {
			inputCeil = 0xFFFFFFFF;
		}
	}
	//============================================================================================================================================
	return ((rand() % (inputCeil - inputFloor)) + inputFloor);
}

char unsignedInt_convertToHexString(unsigned char* outputHexString, unsigned int inputInteger) {
	if (0 > inputInteger || inputInteger > 4294967295/*0xFFFFFFFF*/) {
		return -1;
	}
	switch (sizeof(inputInteger)) {
		case 2:
			sprintf(outputHexString, "%04X", inputInteger);
			break;
		case 4:
			sprintf(outputHexString, "%08X", inputInteger);
			break;
	}
	return 0;
}
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 56;
		(*(thisArray + index + 1)) = input >> 48;
		(*(thisArray + index + 2)) = input >> 40;
		(*(thisArray + index + 3)) = input >> 32;
		(*(thisArray + index + 4)) = input >> 24;
		(*(thisArray + index + 5)) = input >> 16;
		(*(thisArray + index + 6)) = input >> 8;
		(*(thisArray + index + 7)) = input >> 0;

	}
	return;
}
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) {
	if (thisArray == NULL) {
		return;
	}
	if (thisArrayLength == 0) {
		return;
	}
	if (0 <= index && index <= thisArrayLength - sizeof(input)) {
		(*(thisArray + index + 0)) = input >> 24;
		(*(thisArray + index + 1)) = input >> 16;
		(*(thisArray + index + 2)) = input >> 8;
		(*(thisArray + index + 3)) = input >> 0;
	}
	return;
}

