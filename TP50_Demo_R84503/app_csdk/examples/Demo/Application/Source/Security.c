#include "Security.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "DES.h"
#include "libString.h"
//============================================================================================================================================================================
#define _SECURITY_KEY_PIN_BLOCK     "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"//"79467073A0A081DB818C011CB0B895E3"//"02107A04C8468083"
#define _SECURITY_KEY_MAC           "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"//"D9F80D3D25BF8F07F2CC0F752EC937CA"//"DB4DA9AC3DBDA94808D869C803DB59C2"
#define _SECURITY_KEY_MASTER        "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"
#define _SECURITY_KEY_TEST          "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"
#define _SECURITY_KEY_DATA          "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C"//"0E45EA27109EF57B2E3B0E9F33A0E84D"
//============================================================================================================================================================================
static const uint8_t *const security_getPinBlockKey() {
    static uint8_t pinBlockKey[32 + 1];
    if (string_isEmpty(pinBlockKey)) {
        memset(pinBlockKey, 0, sizeof(pinBlockKey));
        strncpy(pinBlockKey, _SECURITY_KEY_PIN_BLOCK, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(pinBlockKey, _SECURITY_KEY_PIN_BLOCK));
    }
    return pinBlockKey;
}
static const uint8_t *const security_getMacKey() {
    static uint8_t macKey[32 + 1];
    if (string_isEmpty(macKey)) {
        memset(macKey, 0, sizeof(macKey));
        strncpy(macKey, _SECURITY_KEY_MAC, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(macKey, _SECURITY_KEY_MAC));
    }
    return macKey;
}
static const uint8_t *const security_getMasterKey() {
    static uint8_t testMasterKey[32 + 1];
    if (string_isEmpty(testMasterKey)) {
        memset(testMasterKey, 0, sizeof(testMasterKey));
        strncpy(testMasterKey, _SECURITY_KEY_MASTER, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(testMasterKey, _SECURITY_KEY_MASTER));
    }
    return testMasterKey;
}
static const uint8_t *const security_getDataKey() {
    static uint8_t dataKey[32 + 1];
    if (string_isEmpty(dataKey)) {
        memset(dataKey, 0, sizeof(dataKey));
        strncpy(dataKey, _SECURITY_KEY_DATA, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(dataKey, _SECURITY_KEY_DATA));
    }
    return dataKey;
}
static const uint8_t *const security_getTestKey() {
    static uint8_t testKey[32 + 1];
    if (string_isEmpty(testKey)) {
        memset(testKey, 0, sizeof(testKey));
        strncpy(testKey, _SECURITY_KEY_TEST, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(testKey, _SECURITY_KEY_TEST));
    }
    return testKey;
}

//============================================================================================================================================================================
const uint8_t *const security_key_getPinBlock() {
    return security_getPinBlockKey();
}
const uint8_t *const security_key_getMac() {
    return security_getMacKey();
}
const uint8_t *const security_key_getMaster() {
    return security_getMasterKey();
}
const uint8_t *const security_key_getData() {
    return security_getDataKey();
}
const uint8_t *const security_key_getTest() {
    return security_getTestKey();
}
//============================================================================================================================================================================
static char intToHex(int num) {
    char sz[2] = {0};
    sprintf(sz, "%1.1X", num);
    return sz[0];
}

static int hexToInt(char c) {
    if (c >= 'A' && c <= 'F') {
        return (c + 10) - 'A';
    } else if (c >= 'a' && c <= 'f') {
        return (c + 10) - 'a';
    } else {
        return c - '0';
    }
}
//============================================================================================================================================================================




bool security_getPinBlock(int8_t* thisPin, size_t thisPinTotalLength, int8_t* track2, size_t track2TotalLength, int8_t track2FieldSeparatorCharacter, uint8_t* inputKeyHexString) {
    if (string_isEmpty(thisPin)) return false;
    if (string_length(thisPin) <= 0 || string_length(thisPin) > 16) return false;
    if ((int64_t)thisPinTotalLength != (16 + 1)) return false;
    if (string_isEmpty(track2)) return false;
    if (string_length(track2) <= 0 || string_length(track2) > 40) return false;
    if ((int64_t)track2TotalLength > (40 + 1)) return false;
    if (track2FieldSeparatorCharacter != 'D' && track2FieldSeparatorCharacter != '=') return false;

    int8_t stringOf_F_Characters[16 + 1] = {0};
    memset(stringOf_F_Characters, 'F', 16);
    stringOf_F_Characters[16 - (strlen(thisPin) + 2)] = '\0';

    int8_t temporaryEncryptedPin1[16 + 1] = {0};
    sprintf(temporaryEncryptedPin1, "%2.2d%s%s", strlen(thisPin), thisPin, stringOf_F_Characters);

    strcpy(thisPin, temporaryEncryptedPin1);

    int8_t cardNumber[19 + 1] = {0};
    strncpy(cardNumber,
            track2,
            (track2FieldSeparatorCharacter == 'D')
                ? (strchr(track2, 'D') - (char*)track2)
                : (strchr(track2, '=') - (char*)track2));

    int8_t panToXor[16 + 1] = {0};
    strcpy(panToXor, "0000");
    strncat(panToXor, cardNumber + strlen(cardNumber) - 13, 12);

    uint8_t bPan;
    uint8_t bPin;
    int i;
    for (i = 0; i < 16; i += 2) {
        bPin = (hexToInt(thisPin[i]) << 4) | (hexToInt(thisPin[i + 1]) & 0x0F);
        bPan = (hexToInt(panToXor[i]) << 4) | (hexToInt(panToXor[i + 1]) & 0x0F);
        bPin ^= bPan;
        thisPin[i + 0] = intToHex(bPin >> 4);
        thisPin[i + 1] = intToHex(bPin & 0x0F);
    }
    //====================================================================================
    uint8_t keyHexString[(2 * 16) + 1] = {0};
    memset(keyHexString, 0, sizeof(keyHexString));
    memset(keyHexString, '0', sizeof(keyHexString) - 1);
    size_t inputKeyHexStringLength = string_length(inputKeyHexString);
    if (inputKeyHexStringLength > 0) {
        strncpy(keyHexString, inputKeyHexString, inputKeyHexStringLength);
    }
    //====================================================================================
    uint8_t key1HexString[16 + 1] = {0};
    uint8_t key2HexString[16 + 1] = {0};
    strncpy(key1HexString, keyHexString + 0, 16);
    strncpy(key2HexString, keyHexString + 16, 16);
    des_Encrypte((unsigned char*)thisPin, (unsigned char*)key1HexString);
    des_Decrypte((unsigned char*)thisPin, (unsigned char*)key2HexString);
    des_Encrypte((unsigned char*)thisPin, (unsigned char*)key1HexString);
    return true;
}
//===================================================================================================================================================================
static int security_Asc2Hex(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    int temp = 0;
    char szTemp[10] = {0};

    for (i = 0; i < SrcLen / 2; i++) {
        memset(szTemp, 0, sizeof(szTemp));
        memcpy(szTemp, Src + i * 2, 2);
        /*sscanf(Src + i * 2,"%02X", &temp);*/
        sscanf(szTemp, "%02X", &temp);
        Dest[i] = temp;
    }
    return true;
}
static int security_Hex2Asc(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    for (i = 0; i < SrcLen; i++) {
        sprintf(Dest + i * 2, "%02X", (unsigned char)Src[i]);
    }
    Dest[i * 2] = 0;
    return true;
}
size_t security_getMac(uint8_t outputMac[], size_t outputMacTotalCapacity, uint8_t inputData[], size_t inputDataLength, uint8_t inputKeyByteArray[], size_t inputKeyByteArrayLength) {
    if (!outputMac || outputMacTotalCapacity < 8 || !inputData || inputDataLength <= 0 || !inputKeyByteArray || inputKeyByteArrayLength < 16) {
        return 0;
    }
    int i = 0;
    int j = 0;
    char _DataBlock[8] = {0};
    char _Result[8] = {0};

    char _LeftMacKey[8] = {0};
    char _RightMacKey[8] = {0};

    int _Remain = inputDataLength % 8;
    int _LoopCount = inputDataLength / 8;

    memcpy(_LeftMacKey, inputKeyByteArray + 0, 8);
    memcpy(_RightMacKey, inputKeyByteArray + 8, 8);

    if (_Remain == 0) {
        _LoopCount--;
        _Remain = 8;
    }

    memcpy(_Result, inputData, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte(result, leftKey);
        memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }

    for (i = 1; i < _LoopCount; i++) {
        memset(_DataBlock, 0, sizeof(_DataBlock));
        memcpy(_DataBlock, inputData + i * 8, 8);

        for (j = 0; j < 8; j++) {
            _DataBlock[j] ^= _Result[j];
        }

        memset(_Result, 0, sizeof(_Result));
        memcpy(_Result, _DataBlock, 8);

        {
            char result[16 + 1] = {0};
            char leftKey[16 + 1] = {0};
            security_Hex2Asc(result, _Result, sizeof(_Result));
            security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
            des_Encrypte(result, leftKey);
            memset(_Result, 0, sizeof(_Result));
            security_Asc2Hex(_Result, result, strlen(result));
        }
    }

    memset(_DataBlock, 0, sizeof(_DataBlock));
    memcpy(_DataBlock, inputData + inputDataLength - _Remain, _Remain);

    for (j = 0; j < 8; j++) {
        _DataBlock[j] ^= _Result[j];
    }

    memset(_Result, 0, sizeof(_Result));
    memcpy(_Result, _DataBlock, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte(result, leftKey);
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char rightKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(rightKey, _RightMacKey, sizeof(_RightMacKey));
        des_Decrypte(result, rightKey);
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte(result, leftKey);
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    size_t outputMacRealLength = 8;
    memset(outputMac, 0, outputMacTotalCapacity);
    memcpy(outputMac, _Result, outputMacRealLength);
    return outputMacRealLength;
}