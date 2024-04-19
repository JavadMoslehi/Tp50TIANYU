#ifndef _SECURITY_H
#define _SECURITY_H

#include "libString.h"
#include "DES.h"
#include "Debug.h"

const uint8_t *const security_key_getPinBlock() ;
const uint8_t *const security_key_getMac();
const uint8_t *const security_key_getMaster();
const uint8_t *const security_key_getData();
const uint8_t *const security_key_getTest();
bool security_getPinBlock(int8_t* thisPin, size_t thisPinTotalLength, int8_t* track2, size_t track2TotalLength, int8_t track2FieldSeparatorCharacter, uint8_t* inputKeyHexString);
size_t security_getMac(uint8_t outputMac[], size_t outputMacTotalCapacity, uint8_t inputData[], size_t inputDataLength, uint8_t inputKeyByteArray[], size_t inputKeyByteArrayLength) ;

#endif