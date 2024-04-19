#ifndef _COMMANDAPDU_H
#define _COMMANDAPDU_H

#include <stdbool.h>
#include <stdint.h>

#include "Debug.h"
#define COMMAND_APDU_MAXIMUM_LENGTH_OF_DATA 512

typedef struct {
    uint8_t Command[4];
    uint16_t Lc;
    uint8_t DataIn[COMMAND_APDU_MAXIMUM_LENGTH_OF_DATA];
    uint16_t Le;
} CommandApdu;


//=============================================================================================================================

CommandApdu* const commandApdu_reset(CommandApdu* const thisCommandApdu);
CommandApdu* commandApdu_new();
void commandApdu_delete(CommandApdu* const thisCommandApdu);
void commandApdu_setClass(CommandApdu* const thisCommandApdu, uint8_t cardClass);
uint8_t commandApdu_getClass(CommandApdu* const thisCommandApdu);
void commandApdu_setInsruction(CommandApdu* const thisCommandApdu, uint8_t instruction);
uint8_t commandApdu_getInstruction(CommandApdu* const thisCommandApdu);
void commandApdu_setParameter1(CommandApdu* const thisCommandApdu, uint8_t parameter1);
uint8_t commandApdu_getParameter1(CommandApdu* const thisCommandApdu);
void commandApdu_setParameter2(CommandApdu* const thisCommandApdu, uint8_t parameter2);
uint8_t commandApdu_getParameter2(CommandApdu* const thisCommandApdu);
void commandApdu_setDataLength(CommandApdu* const thisCommandApdu, uint16_t lengthOfData);
uint16_t commandApdu_getDataLength(CommandApdu* const thisCommandApdu);
void commandApdu_setData(CommandApdu* const thisCommandApdu, uint8_t data[], uint16_t lengthOfData);
void commandApdu_getData(CommandApdu* const thisCommandApdu, uint8_t data[], uint16_t* lengthOfData);
void commandApdu_setEpilogueDataLength(CommandApdu* const thisCommandApdu, uint16_t epilogueDataLength);
uint16_t commandApdu_getEpilogueDataLength(CommandApdu* const thisCommandApdu);
CommandApdu* const commandApdu_createCase4(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[], uint16_t inputEpilogueDataLength);
CommandApdu* const commandApdu_createCase3(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputDataLength, uint8_t inputData[]);
CommandApdu* const commandApdu_createCase2(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2, uint16_t inputEpilogueDataLength);
CommandApdu* const commandApdu_createCase1(CommandApdu* const thisCommandApdu, uint8_t inputClass, uint8_t inputInstruction, uint8_t inputParameter1, uint8_t inputParameter2);
size_t commandApdu_toUint8Array(CommandApdu* const thisCommandApdu, uint8_t outputArray[], size_t outputArrayTotalCapacity);
//===================================================================================================================================
#define commandApdu_debug(booleanValue, titleString, thisCommandApdu)                                                               \
    {                                                                                                                               \
        if (booleanValue) {                                                                                                         \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host------------------->Smart Card");                      \
            uint8_t byteArray[2 * COMMAND_APDU_MAXIMUM_LENGTH_OF_DATA] = {0};                                                       \
            size_t byteArrayLength = commandApdu_toUint8Array((CommandApdu*)thisCommandApdu, byteArray, ARRAY_LENGTH(byteArray));   \
            debug_sendToCoolWatcher(booleanValue, "%s byteArrayLength: %u", titleString, byteArrayLength );                       \
            debug_uint8Array_sendToCoolWatcher(booleanValue, titleString, byteArray, byteArrayLength);                              \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host------------------->Smart Card");                      \
        }                                                                                                                           \
    }
//====================================================================================================================================

#endif