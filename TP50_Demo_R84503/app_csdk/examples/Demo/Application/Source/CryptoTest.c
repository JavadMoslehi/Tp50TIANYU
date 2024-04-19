#include "CryptoTest.h"

//=====================================================================================================================================================================
// 1 First of all, Lib_AlgDes() interface can be used to calculate Single key, Double Key, Triple Key Des operations (including ECB, CBC and encryption and decryption),
// while Lib_Des can only be used for ECB encryption and decryption operations with 8 byte keys.
// So it is recommended that you use Lib_AlgDes() interface for all of them, which can meet your needs.

// example:
// Lib_AlgDes(NULL, (u8 *)"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", pucRandom, 8, MODE_ECB|ENCRYPTION|DOUBLE_KEY)

// Under encryption operation: pucData input is plaintext, output is ciphertext;
// Under decryption operation: pucData input is ciphertext, output is plaintext.
// dwSize: the length of pucData.
// ucMode: specify the encryption/decryption mode and key length.
// return: 0: success; other: failure

//=====================================================================================================================================================================
// 2. calc  Mac
#define TPK_MAC_INDEX 2
#define MAC_X919_3DES 1  // Only the example calculation of MAC_X919_3DES is given here for now, to use the rest of the algorithm just change this value.

// It is assumed here that you have successfully injected the mac key and that the Index of the mac key is 2 (you can change this Index yourself).
int16_t MacTest(int timeout) {
    uint8_t data[500] = {0};
    size_t dataLength = 0;
    uint8_t mac[16] = {0};

    uint8_t testMacKeyIndex = 5;
    uint8_t testKeyMac[] = {
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
        0x1c,
    };
    int32_t result = Lib_PciWriteKeyExt(testMacKeyIndex, ARRAY_LENGTH(testKeyMac), testKeyMac, PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    int16_t resultOfCalculatingMac;
    if (result == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید مک موفق", "Successful key injection", "Injeção de chave key bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);

        // // memcpy(data, "\x02\x00\x60\x38\x06\x81\x20\x80\x90\x01\x16\x60\x37\x99\x29\x04\x12\x99\x07\x31\x00\x00\x00\x00\x06\x14\x38\x04\x02\x19\x00\x01\x00\x00\x14\x09\x50\x10\x05\x20\x90\x37\x60\x37\x99\x29\x04\x12\x99\x07\xD0\x21\xFF\xC8\x23\x6E\xAE\xC9\x8C\xD7\x1F\x31\x31\x32\x33\x33\x33\x32\x30\x33\x36\x34\xDA\x35\x0C\x65\x66\xC0\x43\xC3", 80);
        // uint8_t* rawDataHexString = "01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636";
        // uint8_t rawDataByteArray[500] = {0};
        // size_t rawDataByteArrayLength = string_convertHexStringToUint8Array(rawDataByteArray, ARRAY_LENGTH(rawDataByteArray), rawDataHexString);
        // memmove(data, rawDataByteArray, rawDataByteArrayLength);
        // dataLength = rawDataByteArrayLength;

        uint8_t* p = "\x01\x00\x60\x38\x00\x80\x20\xC0\x10\x09\x16\x58\x94\x63\x15\x65\x18\x99\x74\x31\x00\x00\x00\x00\x04\x12\x06\x53\x07\x14\x24\x37\x58\x94\x63\x15\x65\x18\x99\x74\xD0\x40\x75\x06\x15\x37\x73\x86\x00\x03\x00\x32\x30\x30\x30\x30\x30\x30\x31\x32\x30\x30\x30\x31\x37\x33\x37\x39\x30\x30\x30\x30\x30\x31\x2F\xF0\x7F\xB2\x3D\xF6\x04\x31\x00\x13\x50\x32\x36\x30\x33\x30\x30\x30\x30\x30\x30\x36\x36";
        // uint8_t *p="01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636";
        memmove(data, "\x01\x00\x60\x38\x00\x80\x20\xC0\x10\x09\x16\x58\x94\x63\x15\x65\x18\x99\x74\x31\x00\x00\x00\x00\x04\x12\x06\x53\x07\x14\x24\x37\x58\x94\x63\x15\x65\x18\x99\x74\xD0\x40\x75\x06\x15\x37\x73\x86\x00\x03\x00\x32\x30\x30\x30\x30\x30\x30\x31\x32\x30\x30\x30\x31\x37\x33\x37\x39\x30\x30\x30\x30\x30\x31\x2F\xF0\x7F\xB2\x3D\xF6\x04\x31\x00\x13\x50\x32\x36\x30\x33\x30\x30\x30\x30\x30\x30\x36\x36", 97);
        dataLength = 97;

        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "dataLength: %d", dataLength);
        debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "data: ", data, dataLength);

        size_t i;
        for (i = 0; i < 4; i++) {
            memset(mac, 0, sizeof(mac));
            //int16_t resultOfCalculatingMac = Lib_PciGetMac(testMacKeyIndex /*PED_INDEX_OF_TMK_TERMINAL_MAC_KEY */ /*TPK_MAC_INDEX*/, dataLength, data, mac, MAC_X919_3DES);
            int16_t resultOfCalculatingMac = Lib_PciGetMac(testMacKeyIndex /*PED_INDEX_OF_TMK_TERMINAL_MAC_KEY */ /*TPK_MAC_INDEX*/, dataLength, data, mac, i);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "resultOfCalculatingMac: %d", resultOfCalculatingMac);
            debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "mac: ", mac, 8);

            uint8_t validMacByteArray[] = {0x60, 0x9B, 0x85, 0x57, 0xB7, 0x98, 0x02, 0x39};
            if (memcmp(mac, validMacByteArray, 8) == 0) {
                MessageBox(systemLanguage_getString("محاسبه درست مک داده بدون پد", "Successful calcualtion mac data without PED", "cálculo bem-sucedido de dados mac sem PED"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
            } else {
                MessageBox(systemLanguage_getString("محاسبه نادرست مک داده بدون پد", "Unsuccessful calcualtion mac data without PED", "Cálculo de dados mac sem sucesso sem PED"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            }
        }

    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "result: %d", result);
        MessageBox(systemLanguage_getString("تزریق کلید مک ناموفق", "Unsuccessful key injection", "injeção de chave key malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    }

    return (resultOfCalculatingMac != TY_OK) ? TY_ERR : TY_OK;
}

//=====================================================================================================================================================================
// 3. pinblock
// About how to calculate pinblock, please see the file setpinblock screenshot, which has the sample code of pinblock interface.

//=====================================================================================================================================================================
// 4.Regarding the interface for injecting keys, the following sample code is divided into those with and without KCV.

//--------------------------------------------------------------------------------------
// without KCV
#define TMK_INDEX_1 1
#define TPK_INDEX_1 2

// Please inject the MK first, and then the working key.
int16_t MKTest1(int32_t timeout) {
    int32_t sRet = TY_ERR;
    uint8_t aucPlainKey[32] = {0};
    memcpy(aucPlainKey, "1234567812345678", 16);  // plain text
    uint8_t aucCipherKey[32] = {0};

    // The encryption is performed here so that you understand that the next interface should pass in the ciphertext and the actual encryption should be done by the server.
    Lib_PciGetDes(11, 16, aucPlainKey, aucCipherKey, 0);
    FUN_IN;
    TRACEBUF(aucCipherKey, 16);

    sRet = Lib_PciWriteKeyExt(TMK_INDEX_1, 16, aucCipherKey, 11, NULL, 0);
    FUN_IN;
    TRACE_LOG("sRet = %d", sRet);
    return (sRet != TY_OK) ? TY_ERR : TY_OK;
}

int16_t WKTest(int32_t timeout) {
    uint8_t aucPlainKey[32] = {0};
    memcpy(aucPlainKey, "1234567890123456", 16);  // plain text
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "aucPlainKey: %s", aucPlainKey);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "aucPlainKey: ", aucPlainKey, 16);

    uint8_t aucCipherKey[32] = {0};
    Lib_PciGetDes(TMK_INDEX_1, 16, aucPlainKey, aucCipherKey, 0);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "aucCipherKey: %s", aucCipherKey);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "aucCipherKey: ", aucCipherKey, 16);

    // int16_t result = Lib_PciWriteKeyExt(TPK_INDEX_1, 16, aucCipherKey, TMK_INDEX_1, NULL, 0);
    int16_t result = ped_injectKey(TPK_INDEX_1, aucCipherKey, 16, TMK_INDEX_1, NULL, 0);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "ped_injectKey result: %hd", result);

    return (result != TY_OK) ? TY_ERR : TY_OK;
}

//------------------------------------------------------------------------------------
// with  kcv
#define TMK_INDEX_1 1
#define TPK_INDEX_1 2

// Please inject the MK first, and then the working key.
int16_t MKTest2(int32_t timeout) {
    int32_t sRet = TY_ERR;
    uint8_t aucPlainKey[32] = {0};
    uint8_t aucCipherKey[32] = {0};

    // add about kcv
    uint8_t temp[16] = {0};
    uint8_t Kcv[16] = {0};

    memcpy(aucPlainKey, "1234567812345678", 16);  // plain text

    {
        // add about kcv
        // The kcv is supposed to be sent down from the server, here is just a simulation of the process of generating KCV data.
        Lib_3Des(temp, Kcv, aucPlainKey, 0);
        TRACE_LOG("Kcv = ");
        TRACEBUF(Kcv, 16);
    }

    Lib_PciGetDes(11, 16, aucPlainKey, aucCipherKey, 0);
    FUN_IN;
    TRACEBUF(aucCipherKey, 16);

    // modify about kcv
    // Note:
    // pucCheckValue: your KCV data, if your KCV is only 4 bytes, here pass 4 bytes can be;
    // ucCVLen: the length of your KCV.
    sRet = Lib_PciWriteKeyExt(TMK_INDEX_1, 16, aucCipherKey, 11, Kcv, 4);
    FUN_IN;
    TRACE_LOG("sRet = %d", sRet);
    return (sRet != TY_OK) ? TY_ERR : TY_OK;
}
// this has been tested and it is ok
void crypto_doDes_test1() {
    uint8_t vector[16] = {0};
    uint8_t plainText[16] = {0};  // plainText must be {0x10, 0xdd, 0x47, 0xf0, 0xba, 0xe2, 0x50, 0x7c, 0x19, 0x8f, 0xc6, 0x79, 0x84, 0x10, 0x01, 0x37};
    // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
    uint8_t key[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t cipherText[] = {0x7C, 0x93, 0x2E, 0xB1, 0x9E, 0xDE, 0x40, 0x25, 0xA1, 0xCE, 0xEA, 0x03, 0x70, 0x97, 0x70, 0x64};
    {
        uint8_t key1[8] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
        uint8_t key2[8] = {0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};

        crypto_doDes(vector, ARRAY_LENGTH(vector),
                     key, ARRAY_LENGTH(key),
                     cipherText, ARRAY_LENGTH(cipherText),
                     CRYPTO_DES(CRYPTO_KEY_DOUBLE, CRYPTO_TYPE_DECRYPTION, CRYPTO_MODE_ECB));

        debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "cipherText: ", cipherText, ARRAY_LENGTH(cipherText));
    }
}
void cryptoTest_ped_masterKey_inject() {
    uint8_t* masterKeyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
    uint8_t masterKeyByteArray[16] = {0};
    size_t masterKeyByteArrayLength = string_convertHexStringToUint8Array(masterKeyByteArray, ARRAY_LENGTH(masterKeyByteArray), masterKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "masterKeyByteArray: ", masterKeyByteArray, masterKeyByteArrayLength);
    int32_t resultOfInjectingMasterKey = ped_masterKey_inject(PED_INDEX_OF_TERMINAL_MASTER_KEY, masterKeyByteArray, masterKeyByteArrayLength, 0, NULL, 0);
    if (resultOfInjectingMasterKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق شاه کلید مک موفق", "Successful Master key injection", "Injeção de chave Master key bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "resultOfInjectingMasterKey: %d", resultOfInjectingMasterKey);
        MessageBox(systemLanguage_getString("تزریق شاه کلید مک ناموفق", "Unsuccessful Master key injection", "injeção de chave Master key malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    }
}
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================

//"01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636"
//"609B8557B7980239"
void cryptoTest_calculateMacWithoutApi(uint8_t* inputDataHexString, uint8_t* validMacHexString) {
    //====================================================================================
    uint8_t inputDataByteArray[500] = {0};
    size_t inputDataByteArrayLength = string_convertHexStringToUint8Array(inputDataByteArray, ARRAY_LENGTH(inputDataByteArray), inputDataHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "inputDataByteArray: ", inputDataByteArray, inputDataByteArrayLength);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "inputDataByteArrayLength: %d", inputDataByteArrayLength);
    //====================================================================================
    uint8_t* macKeyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "macKeyHexString: %s", macKeyHexString);
    uint8_t macKeyByteArray[16] = {0};
    size_t macKeyByteArrayLength = string_convertHexStringToUint8Array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
    //====================================================================================
    uint8_t validMacByteArray[8] = {0};
    size_t validMacByteArrayLength = string_convertHexStringToUint8Array(validMacByteArray, ARRAY_LENGTH(validMacByteArray), validMacHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "validMacByteArray: ", validMacByteArray, validMacByteArrayLength);
    //====================================================================================
    uint8_t mac[8] = {0};
    size_t macLength = security_getMac(mac, ARRAY_LENGTH(mac), inputDataByteArray, inputDataByteArrayLength, macKeyByteArray, macKeyByteArrayLength);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "mac: ", mac, macLength);
    if (memcmp(mac, validMacByteArray, validMacByteArrayLength) == 0) {
        MessageBox(systemLanguage_getString("محاسبه درست مک داده بدون پد", "Successful calcualtion mac data without PED", "cálculo bem-sucedido de dados mac sem PED"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("محاسبه نادرست مک داده بدون پد", "Unsuccessful calcualtion mac data without PED", "Cálculo de dados mac sem sucesso sem PED"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    }
}

void cryptoTest_calculateMackWithApi(uint8_t* inputDataHexString, uint8_t* validMacHexString) {
    // uint8_t testIndexOfMacKeyInPed = 5;
    //====================================================================================
    //  uint8_t* macKeyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
    //  uint8_t macKeyByteArray[16] = {0};
    //  size_t macKeyByteArrayLength = string_convertHexStringToUint8Array(macKeyByteArray, ARRAY_LENGTH(macKeyByteArray), macKeyHexString);
    //  debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "macKeyByteArray: ", macKeyByteArray, macKeyByteArrayLength);

    // uint8_t* encryptedMacKeyHexString = "26DAE53A0ACC025444E1A40884433AAF";
    // uint8_t encryptedMacKeyByteArray[16] = {0};
    // size_t encryptedMacKeyByteArrayLength = string_convertHexStringToUint8Array(encryptedMacKeyByteArray, ARRAY_LENGTH(encryptedMacKeyByteArray), encryptedMacKeyHexString);
    // debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "encryptedMacKeyByteArray: ", encryptedMacKeyByteArray, encryptedMacKeyByteArrayLength);
    int32_t resultofInjectingMacKey = 0;
    // resultofInjectingMacKey = ped_injectKey(PED_INDEX_OF_TMK_TERMINAL_MAC_KEY, encryptedMacKeyByteArray, encryptedMacKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    // if (resultofInjectingMacKey == TY_OK) {
    // MessageBox(systemLanguage_getString("تزریق کلید تستی مک موفق", "Successful test Mac key injection", "Injeção de chave test Mac bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    //====================================================================================
    uint8_t inputDataByteArray[500] = {0};
    size_t inputDataByteArrayLength = string_convertHexStringToUint8Array(inputDataByteArray, ARRAY_LENGTH(inputDataByteArray), inputDataHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "inputDataByteArray: ", inputDataByteArray, inputDataByteArrayLength);
    //====================================================================================
    uint8_t validMacByteArray[8] = {0};
    size_t validMacByteArrayLength = string_convertHexStringToUint8Array(validMacByteArray, ARRAY_LENGTH(validMacByteArray), validMacHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "validMacByteArray: ", validMacByteArray, validMacByteArrayLength);
    //====================================================================================
    uint8_t mac[8] = {0};
    size_t macLength = 0;
    for (uint8_t algorithmMode = 0; algorithmMode < 4; algorithmMode++) {
        memset(mac, 0, sizeof(mac));
        int32_t resultOfCalculatingMac = ped_calculateMacData(PED_INDEX_OF_TMK_TERMINAL_MAC_KEY, inputDataByteArray, (uint16_t)inputDataByteArrayLength, mac, /*MAC_X919_3DES*/ algorithmMode);
        if (resultOfCalculatingMac == TY_OK) {
            debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "mac: ", mac, ARRAY_LENGTH(mac));
            if (memcmp(mac, validMacByteArray, validMacByteArrayLength) == 0) {
                MessageBox(systemLanguage_getString("محاسبه درست مک داده با پد", "Successful calcualtion mac data with PED", "álculo bem-sucedido de dados mac com PED"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
            } else {
                MessageBox(systemLanguage_getString("محاسبه نادرست مک داده با پد", "Unsuccessful calcualtion mac data with PED", "Cálculo de dados mac sem sucesso com PED"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            }
        } else {
            MessageBox(systemLanguage_getString("ایراد در محاسبه مک داده با پد", "Error in calculating mac data with pad", "Erro ao calcular dados máximos com pad"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "resultOfCalculatingMac: %d", resultOfCalculatingMac);
        }
    }
    // } else {
    //     MessageBox(systemLanguage_getString("تزریق کلید تستی مک ناموفق", "Unsuccessful test Mac key injection", "injeção de chave test Mac malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CRYPTO_VALUE, "resultofInjectingMacKey: %d", resultofInjectingMacKey);
    // }
    //====================================================================================
}
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================
//===============================================================================================================================================================================

void cryptoTest_calculatePinBlockWithoutApi() {
    uint8_t track2[40+1] = {0};                            
    strcpy(track2, "5859831180581323=04125010000073210");
    uint8_t encryptedPin1[16 + 1] = {0};
    strcpy(encryptedPin1, "0256");
    uint8_t* keyHexString = "0123456789ABCDEFFEDCBA9876543210";//"02107A04C8468083";//"0123456789ABCDEFFEDCBA9876543210";  //"02107A04C846808302107A04C8468083";//"02107A04C8468083";  //"1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c";  //"02107A04C8468083";
    debug_sendToPort(DEBUG_LEVEL_ON_MENU_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedPin1: %s\n", encryptedPin1);
    security_getPinBlock(encryptedPin1, sizeof(encryptedPin1), track2, sizeof(track2), '=', keyHexString);
    debug_sendToPort(DEBUG_LEVEL_ON_MENU_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedPin1: %s\n", encryptedPin1);
}

void cryptoTest_calculatePinBlockWithApi() {
    //at first inject master key
    cryptoTest_ped_masterKey_inject();
    //after that inject pin key
    uint8_t* pinKeyHexString = "0123456789ABCDEFFEDCBA9876543210";
    uint8_t pinKeyByteArray[16] = {0};
    size_t pinKeyByteArrayLength = string_convertHexStringToUint8Array(pinKeyByteArray,ARRAY_LENGTH(pinKeyByteArray), pinKeyHexString);
    int32_t resultOfInjectingPinKey = ped_injectKey(PED_INDEX_OF_TPK_TERMINAL_PIN_KEY, pinKeyByteArray, pinKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjectingPinKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید پین موفق", "Successful Pin key injection", "Injeção de chave Pin key bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);

        //at last calculate pin block
        uint8_t pinBlock[8] = { 0 };
        //int32_t resultOfPinBlockCalculating = ped_calculatePinBlock()
    } else {
        debug_sendToPort(DEBUG_LEVEL_ON_CRYPTO_VALUE, __FILE__, __func__, __LINE__, NULL, "resultOfInjectingMasterKey: %d", resultOfInjectingPinKey);
        MessageBox(systemLanguage_getString("تزریق کلید پین ناموفق", "Unsuccessful Pin key injection", "injeção de chave Pin key malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    }

    
}