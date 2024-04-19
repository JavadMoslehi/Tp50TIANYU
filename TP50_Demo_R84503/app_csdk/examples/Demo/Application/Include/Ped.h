#ifndef _PED_H
#define _PED_H

//====================================================================================================================================

#include <stdbool.h>
#include <stdint.h>

#include "Crypto.h"
#include "Debug.h"
#include "LibPinpad.h"
#include "TerminalConfig.h"
#include"MessageBox.h"
#include "Timer.h"
//====================================================================================================================================

#define PED_INDEX_OF_TERMINAL_MASTER_KEY 1
#define PED_INDEX_OF_TMK_TERMINAL_MAC_KEY 2  // 1
#define PED_INDEX_OF_TPK_TERMINAL_PIN_KEY 3
#define PED_INDEX_OF_TDK_TERMINAL_DATA_KEY 4

//====================================================================================================================================
#define PED_CALCULATE_MAC_MODE_ALGORITHM_X919_3DES  1
//====================================================================================================================================
int32_t ped_injectKey(uint8_t pedKeyIndex, uint8_t key[], uint8_t keyLength, uint8_t pedMasterKeyIndex, uint8_t keyCheckValue[], uint8_t keyCheckValueLength);
int32_t ped_calculateMacData(uint8_t pedKeyIndex, uint8_t inputData[], uint16_t inputDataLength, uint8_t outputMac[], uint8_t mode);
int32_t ped_calculatePinBlock(uint8_t pinKeyIndex, uint8_t *cardNumberString, uint8_t outputPinBlock[] , size_t outputPinBlockTotalCapacity);
//====================================================================================================================================
int32_t ped_masterKey_inject(uint8_t masterKeyIndex, uint8_t masterKeybyteArray[], uint8_t masterKeybyteArrayLength, uint8_t masterKeyProtectIndex, uint8_t keyCheckValueByteArray[], uint8_t keyCheckValueByteArrayLength);
//====================================================================================================================================
bool ped_injectMacKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString);
bool ped_injectPinKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString);
bool ped_injectDataKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString);
//====================================================================================================================================
bool ped_injectMacKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString);
bool ped_injectPinKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString);
bool ped_injectDataKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString);
//====================================================================================================================================

#endif
