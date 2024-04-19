#ifndef _ISO14443_H
#define _ISO14443_H
//============================================================================================================
#include "PiccReader.h"
//============================================================================================================
CommandApdu* iso14443_createCommandApduCase1(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2);
CommandApdu* iso14443_createCommandApduCase2(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputEpilogueDataLength);
CommandApdu* iso14443_createCommandApduCase3(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[]);
CommandApdu* iso14443_createCommandApduCase4(CommandApdu* commandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[], uint16_t inputEpilogueDataLength);
void iso14443_resetCommandApdu(CommandApdu* thisResponseApdu);
void iso14443_resetResponseApdu(ResponseApdu* thisResponseApdu);
void iso14443_parseResponseApdu(ResponseApdu* thisResponseApdu, uint16_t* outputDataLength, uint8_t outputData[], uint8_t* outputSw1, uint8_t* outputSw2);
bool iso14443_isOkResponseApdu(ResponseApdu* thisResponseApdu);
uint8_t* iso14443_getDescriptionOfResponseApdu(ResponseApdu* thisResponseApdu, uint8_t* outputString);
void iso14443_debugApdu(CommandApdu* commandApdu, ResponseApdu* responseApdu);
bool iso14443_transmit(CommandApdu* commandApdu, ResponseApdu* responseApdu);
uint8_t iso14443_openPiccReader();
void iso14443_closePiccReader();
bool iso14443_detectPicc(uint8_t detectMode, uint8_t* outputCardType, uint8_t* outputCardSerialNumber, uint8_t* cardLogicalChannel, uint8_t* outputCardResponseInformation) ;
//============================================================================================================
#endif 