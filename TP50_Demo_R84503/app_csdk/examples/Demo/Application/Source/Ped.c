#include "Ped.h"

int32_t ped_injectKey(uint8_t pedKeyIndex, uint8_t key[], uint8_t keyLength, uint8_t pedMasterKeyIndex, uint8_t keyCheckValue[], uint8_t keyCheckValueLength) {
    return Lib_PciWriteKeyExt(pedKeyIndex, keyLength, key, pedMasterKeyIndex, keyCheckValue, keyCheckValueLength);
}
int32_t ped_calculateMacData(uint8_t pedKeyIndex, uint8_t inputData[], uint16_t inputDataLength, uint8_t outputMac[], uint8_t mode) {
    return Lib_PciGetMac(pedKeyIndex, inputDataLength, inputData, outputMac, mode);
}
int32_t ped_calculatePinBlock(uint8_t pinKeyIndex, uint8_t *cardNumberString, uint8_t outputPinBlock[] , size_t outputPinBlockTotalCapacity) {
    if (!outputPinBlock || (outputPinBlockTotalCapacity<= 0) || (outputPinBlockTotalCapacity < 8)) {
        return -2;
    }
    int32_t result = Lib_PciGetPin(pinKeyIndex, 8,8, cardNumberString, 0, outputPinBlock, 0, NULL);
    if (result != TY_OK) {
        memset(outputPinBlock,0,outputPinBlockTotalCapacity);
    }
    return result;
}
//=====================================================================================================================================================================
int32_t ped_masterKey_inject(uint8_t masterKeyIndex, uint8_t masterKeybyteArray[], uint8_t masterKeybyteArrayLength, uint8_t masterKeyProtectIndex, uint8_t keyCheckValueByteArray[], uint8_t keyCheckValueByteArrayLength) {
    return ped_injectKey(masterKeyIndex, masterKeybyteArray, masterKeybyteArrayLength, masterKeyProtectIndex, keyCheckValueByteArray, keyCheckValueByteArrayLength);
}
//=====================================================================================================================================================================
bool ped_injectMacKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, sizeof(encryptedKeyHexString) - 1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t terminalMacKeyHexString[32 + 1] = {0};
    tripleDes_decrypteHexString(terminalMacKeyHexString, ARRAY_LENGTH(terminalMacKeyHexString), encryptedKeyHexString, /*terminalConfig_security_getTestKey()*/ inputKeyHexString);
    terminalConfig_security_setMacKey(terminalMacKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getMacKey(): %s", terminalConfig_security_getMacKey());
    int32_t resultOfInjectingMacKey = ped_injectKey(PED_INDEX_OF_TMK_TERMINAL_MAC_KEY, terminalMacKeyHexString, string_length(terminalMacKeyHexString), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingMacKey: %d", resultOfInjectingMacKey);
    return (resultOfInjectingMacKey == 0);
}
bool ped_injectPinKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, sizeof(encryptedKeyHexString) - 1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t terminalPinKeyHexString[32 + 1] = {0};
    tripleDes_decrypteHexString(terminalPinKeyHexString, ARRAY_LENGTH(terminalPinKeyHexString), encryptedKeyHexString, /*terminalConfig_security_getTestKey()*/ inputKeyHexString);
    terminalConfig_security_setPinKey(terminalPinKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    int32_t resultOfInjectingPinKey = ped_injectKey(PED_INDEX_OF_TPK_TERMINAL_PIN_KEY, terminalPinKeyHexString, string_length(terminalPinKeyHexString), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingPinKey: %d", resultOfInjectingPinKey);
    return (resultOfInjectingPinKey == 0);
}
bool ped_injectDataKeyHexString(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, sizeof(encryptedKeyHexString) - 1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t terminalDataKeyHexString[32 + 1] = {0};
    tripleDes_decrypteHexString(terminalDataKeyHexString, ARRAY_LENGTH(terminalDataKeyHexString), encryptedKeyHexString, /*terminalConfig_security_getTestKey()*/ inputKeyHexString);
    terminalConfig_security_setDataKey(terminalDataKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getDataKey(): %s", terminalConfig_security_getDataKey());
    int32_t resultOfInjectingDataKey = ped_injectKey(PED_INDEX_OF_TDK_TERMINAL_DATA_KEY, terminalDataKeyHexString, string_length(terminalDataKeyHexString), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingDataKey: %d", resultOfInjectingDataKey);
    return (resultOfInjectingDataKey == 0);
}
//=============================================================================================================================================================================
//=============================================================================================================================================================================
//=============================================================================================================================================================================
//=============================================================================================================================================================================
//=============================================================================================================================================================================
// dcryptAndInjectMacKey
bool ped_injectMacKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    //=========================================================================================================================================================================
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(encryptedKeyHexString, valueHexString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t encryptedKeyByteArray[16] = {0};
    size_t encryptedKeyByteArrayLength = string_convertHexStringToUint8Array(encryptedKeyByteArray, ARRAY_LENGTH(encryptedKeyByteArray), encryptedKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "encryptedKeyByteArray: ", encryptedKeyByteArray, encryptedKeyByteArrayLength);
    //=========================================================================================================================================================================
    uint8_t KeyHexString[32 + 1] = {0};
    strncpy(KeyHexString, inputKeyHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(KeyHexString, inputKeyHexString));
    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convertHexStringToUint8Array(keyByteArray, ARRAY_LENGTH(keyByteArray), inputKeyHexString);
    //=========================================================================================================================================================================
    uint8_t vector[16] = {0};
    //=========================================================================================================================================================================
    crypto_doDes(vector, ARRAY_LENGTH(vector), keyByteArray, keyByteArrayLength, encryptedKeyByteArray, encryptedKeyByteArrayLength, CRYPTO_DES(CRYPTO_KEY_DOUBLE, CRYPTO_TYPE_DECRYPTION, CRYPTO_MODE_ECB));
    //=========================================================================================================================================================================
    uint8_t terminalMacKeyByteArray[16] = {0};
    memmove(terminalMacKeyByteArray, encryptedKeyByteArray, encryptedKeyByteArrayLength);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "terminalMacKeyByteArray: ", terminalMacKeyByteArray, ARRAY_LENGTH(terminalMacKeyByteArray));
    //=========================================================================================================================================================================
    int32_t resultOfInjectingMacKey = ped_injectKey(PED_INDEX_OF_TMK_TERMINAL_MAC_KEY, terminalMacKeyByteArray, ARRAY_LENGTH(terminalMacKeyByteArray), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjectingMacKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید مک موفق", "Successful mac key injection", "Injeção de chave Mac bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید مک ناموفق", "Unsuccessful mac key injection", "injeção de chave mac malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingMacKey: %d", resultOfInjectingMacKey);
    }
    //=========================================================================================================================================================================
    // #ifdef DEBUG_MOSLEHI_TEST
    uint8_t terminalMacKeyHexString[(2 * 16) + 1] = {0};
    uint8Array_toHexString(terminalMacKeyHexString, ARRAY_LENGTH(terminalMacKeyHexString), terminalMacKeyByteArray, ARRAY_LENGTH(terminalMacKeyByteArray));
    terminalConfig_security_setMacKey(terminalMacKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getMacKey(): %s", terminalConfig_security_getMacKey());
    // #endif
    //=========================================================================================================================================================================
    return (resultOfInjectingMacKey == 0);
}
bool ped_injectPinKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    //=========================================================================================================================================================================
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(encryptedKeyHexString, valueHexString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t encryptedKeyByteArray[16] = {0};
    size_t encryptedKeyByteArrayLength = string_convertHexStringToUint8Array(encryptedKeyByteArray, ARRAY_LENGTH(encryptedKeyByteArray), encryptedKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "encryptedKeyByteArray: ", encryptedKeyByteArray, encryptedKeyByteArrayLength);
    //=========================================================================================================================================================================
    uint8_t KeyHexString[32 + 1] = {0};
    strncpy(KeyHexString, inputKeyHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(KeyHexString, inputKeyHexString));
    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convertHexStringToUint8Array(keyByteArray, ARRAY_LENGTH(keyByteArray), inputKeyHexString);
    //=========================================================================================================================================================================
    uint8_t vector[16] = {0};
    //=========================================================================================================================================================================
    crypto_doDes(vector, ARRAY_LENGTH(vector), keyByteArray, keyByteArrayLength, encryptedKeyByteArray, encryptedKeyByteArrayLength, CRYPTO_DES(CRYPTO_KEY_DOUBLE, CRYPTO_TYPE_DECRYPTION, CRYPTO_MODE_ECB));
    //=========================================================================================================================================================================
    uint8_t terminalPinKeyByteArray[16] = {0};
    memmove(terminalPinKeyByteArray, encryptedKeyByteArray, encryptedKeyByteArrayLength);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "terminalPinKeyByteArray: ", terminalPinKeyByteArray, ARRAY_LENGTH(terminalPinKeyByteArray));
    //=========================================================================================================================================================================
    int32_t resultOfInjectingPinKey = ped_injectKey(PED_INDEX_OF_TPK_TERMINAL_PIN_KEY, terminalPinKeyByteArray, ARRAY_LENGTH(terminalPinKeyByteArray), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjectingPinKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید پین موفق", "Successful Pin key injection", "Injeção de chave Pin bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید پین ناموفق", "Unsuccessful Pin key injection", "injeção de chave Pin malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingPinKey: %d", resultOfInjectingPinKey);
    }
    //=========================================================================================================================================================================
    // #ifdef DEBUG_MOSLEHI_TEST
    uint8_t terminalPinKeyHexString[(2 * 16) + 1] = {0};
    uint8Array_toHexString(terminalPinKeyHexString, ARRAY_LENGTH(terminalPinKeyHexString), terminalPinKeyByteArray, ARRAY_LENGTH(terminalPinKeyByteArray));
    terminalConfig_security_setPinKey(terminalPinKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    // #endif
    //=========================================================================================================================================================================
    return (resultOfInjectingPinKey == 0);
}
bool ped_injectDataKeyByteArrayWithApiCrypto(uint8_t* valueHexString, uint8_t* inputKeyHexString) {
    if (string_isEmpty(valueHexString) || string_isEmpty(inputKeyHexString)) return false;
    //=========================================================================================================================================================================
    uint8_t encryptedKeyHexString[32 + 1] = {0};
    strncpy(encryptedKeyHexString, valueHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(encryptedKeyHexString, valueHexString));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "encryptedKeyHexString: %s", encryptedKeyHexString);
    uint8_t encryptedKeyByteArray[16] = {0};
    size_t encryptedKeyByteArrayLength = string_convertHexStringToUint8Array(encryptedKeyByteArray, ARRAY_LENGTH(encryptedKeyByteArray), encryptedKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "encryptedKeyByteArray: ", encryptedKeyByteArray, encryptedKeyByteArrayLength);
    //=========================================================================================================================================================================
    uint8_t KeyHexString[32 + 1] = {0};
    strncpy(KeyHexString, inputKeyHexString, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(KeyHexString, inputKeyHexString));
    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convertHexStringToUint8Array(keyByteArray, ARRAY_LENGTH(keyByteArray), inputKeyHexString);
    //=========================================================================================================================================================================
    uint8_t vector[16] = {0};
    //=========================================================================================================================================================================
    crypto_doDes(vector, ARRAY_LENGTH(vector), keyByteArray, keyByteArrayLength, encryptedKeyByteArray, encryptedKeyByteArrayLength, CRYPTO_DES(CRYPTO_KEY_DOUBLE, CRYPTO_TYPE_DECRYPTION, CRYPTO_MODE_ECB));
    //=========================================================================================================================================================================
    uint8_t terminalDataKeyByteArray[16] = {0};
    memmove(terminalDataKeyByteArray, encryptedKeyByteArray, encryptedKeyByteArrayLength);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PED_VALUE, "terminalDataKeyByteArray: ", terminalDataKeyByteArray, ARRAY_LENGTH(terminalDataKeyByteArray));
    //=========================================================================================================================================================================
    int32_t resultOfInjectingDataKey = ped_injectKey(PED_INDEX_OF_TPK_TERMINAL_PIN_KEY, terminalDataKeyByteArray, ARRAY_LENGTH(terminalDataKeyByteArray), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjectingDataKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید دیتا موفق", "Successful Data key injection", "Injeção de chave Data bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید دیتا ناموفق", "Unsuccessful Data key injection", "injeção de chave Data malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "resultOfInjectingDataKey: %d", resultOfInjectingDataKey);
    }
    //=========================================================================================================================================================================
    // #ifdef DEBUG_MOSLEHI_TEST
    uint8_t terminalDataKeyHexString[(2 * 16) + 1] = {0};
    uint8Array_toHexString(terminalDataKeyHexString, ARRAY_LENGTH(terminalDataKeyHexString), terminalDataKeyByteArray, ARRAY_LENGTH(terminalDataKeyByteArray));
    terminalConfig_security_setDataKey(terminalDataKeyHexString);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getDataKey(): %s", terminalConfig_security_getDataKey());
    // #endif
    //=========================================================================================================================================================================
    return (resultOfInjectingDataKey == 0);
}