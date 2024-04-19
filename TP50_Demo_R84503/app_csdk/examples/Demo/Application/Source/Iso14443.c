#include "Iso14443.h"

//============================================================================================================
CommandApdu* iso14443_createCommandApduCase1(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2) {
    return commandApdu_createCase1(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2);
}
CommandApdu* iso14443_createCommandApduCase2(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputEpilogueDataLength) {
    return commandApdu_createCase2(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputEpilogueDataLength);
}
CommandApdu* iso14443_createCommandApduCase3(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[]) {
    return commandApdu_createCase3(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData);
}
CommandApdu* iso14443_createCommandApduCase4(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[], uint16_t inputEpilogueDataLength) {
    return commandApdu_createCase4(commandApdu, inputClass, inputInstruction, inputParameter1, inputParameter2, inputDataLength, inputData, inputEpilogueDataLength);
}
void iso14443_resetCommandApdu(CommandApdu* thisResponseApdu) {
    commandApdu_reset(thisResponseApdu);
}
void iso14443_resetResponseApdu(ResponseApdu* thisResponseApdu) {
    responseApdu_reset(thisResponseApdu);
}
void iso14443_parseResponseApdu(ResponseApdu* thisResponseApdu, uint16_t* outputDataLength, uint8_t outputData[], uint8_t* outputSw1, uint8_t* outputSw2) {
    responseApdu_parse(thisResponseApdu, outputDataLength, outputData, outputSw1, outputSw2);
}
bool iso14443_isOkResponseApdu(ResponseApdu* thisResponseApdu) {
    return responseApdu_isOk(thisResponseApdu);
}
uint8_t* iso14443_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, uint8_t* outputString) {
    return responseApdu_getDescriptionOfSw1Sw2(thisResponseApdu, outputString);
}
void iso14443_debugApdu(CommandApdu* commandApdu, ResponseApdu* responseApdu) {
    commandApdu_debug(true, "commandApdu:", commandApdu);
    responseApdu_debug(true, "responseApdu: ", responseApdu);
}
bool iso14443_detectPicc(uint8_t detectMode, uint8_t* outputCardType, uint8_t* outputCardSerialNumber, uint8_t* cardLogicalChannel, uint8_t* outputCardResponseInformation) {
    return piccReader_detectPicc(detectMode, outputCardType, outputCardSerialNumber, cardLogicalChannel, outputCardResponseInformation);
}
bool iso14443_transmit(CommandApdu* commandApdu, ResponseApdu* responseApdu) {
    iso14443_resetResponseApdu(responseApdu);
    bool result = piccReader_transmit(commandApdu, responseApdu);
    iso14443_debugApdu(commandApdu, responseApdu);
    return result;
}
uint8_t iso14443_openPiccReader() {
    return piccReader_open();
}
void iso14443_closePiccReader() {
    piccReader_close();
}

//============================================================================================================
