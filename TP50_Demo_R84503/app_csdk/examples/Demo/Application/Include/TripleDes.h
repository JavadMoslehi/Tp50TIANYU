#ifndef _TRIPLEDES_H
#define _TRIPLEDES_H
#include "DES.h"
#include "Debug.h"

bool tripleDes_cryptoHexString(uint8_t* outputHexString, size_t outputHexStringTotalCapacity, uint8_t* inputHexString, uint8_t* keyHexString, bool isCryptoModeEncrypting);
bool tripleDes_encrypteHexString(uint8_t* outputCipherTextHexString, size_t outputCipherTextHexStringTotalCapacity, uint8_t* inputPlainTextHexString, uint8_t* keyHexString);
bool tripleDes_decrypteHexString(uint8_t* outputPlainTextHexString, size_t outputPlainTextHexStringTotalCapacity, uint8_t* inputCipherTextHexString, uint8_t* keyHexString);
//========================================================================================================================================================================
bool tripleDes_cryptoByteArray(uint8_t outputByteArray[], size_t outputByteArrayTotalCapacity, uint8_t inputByteArray[], size_t inputByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength, bool isCryptoModeEncrypting);
bool tripleDes_encrypteByteArray(uint8_t outputCipherTextByteArray[], size_t outputCipherTextByteArrayTotalCapacity, uint8_t inputPlainTextByteArray[], size_t inputPlainTextByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength);
bool tripleDes_decrypteByteArray(uint8_t outputPlainTextByteArray[], size_t outputPlainTextByteArrayTotalCapacity, uint8_t inputCipherTextByteArray[], size_t inputCipherTextByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength);

#endif