#ifndef _RESPONSEAPDU_H
#define _RESPONSEAPDU_H

#include <stdbool.h>
#include <stdint.h>

#include "Debug.h"

#define RESPONSE_APDU_MAXIMUM_LENGTH_OF_DATA 512

typedef struct {
    uint16_t LenOut;
    uint8_t DataOut[RESPONSE_APDU_MAXIMUM_LENGTH_OF_DATA];
    uint8_t SWA;
    uint8_t SWB;
} ResponseApdu;

ResponseApdu* responseApdu_reset(ResponseApdu* thisResponseApdu);
ResponseApdu* responseApdu_new();
void responseApdu_delete(ResponseApdu* thisResponseApdu);
uint8_t responseApdu_getSw1(ResponseApdu* thisResponseApdu);
uint8_t responseApdu_getSw2(ResponseApdu* thisResponseApdu);
uint16_t responseApdu_getOutputLength(ResponseApdu* thisResponseApdu);
void responseApdu_getOutput(ResponseApdu* thisResponseApdu, uint8_t outputData[], uint16_t* outputDataLength);
void responseApdu_parse(ResponseApdu* thisResponseApdu, uint16_t* outputDataLength, uint8_t outputData[], uint8_t* outputSw1, uint8_t* outputSw2);
bool responseApdu_isOk(ResponseApdu* thisResponseApdu);
uint8_t* responseApdu_getDescriptionOfSw1Sw2(ResponseApdu* thisResponseApdu, uint8_t* outputString);
ResponseApdu* responseApdu_parseUint8Array(ResponseApdu* thisResponseApdu, uint8_t inputResponseApduByteArray[], uint16_t inputResponseApduByteArrayLength);








#define responseApdu_debug(booleanValue, titleString, thisResponseApdu)                                                                                                          \
    {                                                                                                                                                                            \
        if (booleanValue) {                                                                                                                                                      \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host<-------------------Smart Card");                                                                   \
            debug_sendToCoolWatcher(booleanValue, "%s thisResponseApdu->SWA: %02hhX, thisResponseApdu->SWB: %02hhX", titleString, thisResponseApdu->SWA, thisResponseApdu->SWB); \
            debug_uint8Array_sendToCoolWatcher(booleanValue, titleString, thisResponseApdu->DataOut, thisResponseApdu->LenOut);                                                  \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host<-------------------Smart Card");                                                                   \
        }                                                                                                                                                                        \
    }

#endif