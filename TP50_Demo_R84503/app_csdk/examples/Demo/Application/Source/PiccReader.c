#include "PiccReader.h"

inline int32_t piccReader_open() {
    int32_t result = Lib_PiccOpen();
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "result: %d", result);
    return result;
}
inline int32_t piccReader_close() {
    int32_t result = Lib_PiccClose();
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "result: %d", result);
    return result;
}
bool piccReader_isCardPresent() {
    int32_t result = FAIL;
    (CARD_NONE < (result = Lib_PiccInquiry(NULL, NULL, NULL, NULL))) ? ((result = NFC_DETECETED)) : (NULL);
    // //====================================================================================================================================
    // uint8_t atr[33 + 1] = {0};
    // uint8_t atrLength = 0;
    // uint8_t uid[10 + 1] = {0};
    // uint8_t uidLength = 0;
    // (CARD_NONE < (result = Lib_PiccInquiry(atr, &atrLength, uid, &uidLength))) ? ((result = NFC_DETECETED)) : (NULL);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "Lib_PiccInquiry result: %d", result);
    // debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "atr: ", atr, atrLength);
    // debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "uid: ", uid, uidLength);
    ////====================================================================================================================================
    // uint8_t atr[33 + 1] = {0};
    // uint8_t atrLength = 0;
    // uint8_t uid[10 + 1] = {0};
    // uint8_t uidLength = 0;
    // if ((result = Lib_PiccInquiry(atr, &atrLength, uid, &uidLength)) > CARD_NONE) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "Lib_PiccInquiry result: %d", result);
    //     debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "atr: ", atr, atrLength);
    //     debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "uid: ", uid, uidLength);
    //     result = NFC_DETECETED;
    // }
    ////====================================================================================================================================

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "piccReader_isCardPresent: %s", string_boolalpha(result == NFC_DETECETED));
    return (result == NFC_DETECETED);
}
inline bool piccReader_detectPicc(uint8_t detectMode, uint8_t *outputCardType, uint8_t *outputCardSerialNumber, uint8_t *cardLogicalChannel, uint8_t *outputCardResponseInformation) {
    return piccReader_isCardPresent();
}
inline bool piccReader_transmit(ResponseApdu *responseApdu, CommandApdu *commandApdu) {
    uint8_t commandApduByteArray[1 + 1 + 1 + 1 + 2 + COMMAND_APDU_MAXIMUM_LENGTH_OF_DATA + 2] = {0};
    uint16_t commandApduByteArrayLength = (uint16_t)commandApdu_toUint8Array(commandApdu, commandApduByteArray, ARRAY_LENGTH(commandApduByteArray));
    uint8_t responseApduByteArray[1 + 1 + 1 + 1 + 2 + RESPONSE_APDU_MAXIMUM_LENGTH_OF_DATA + 2] = {0};
    uint16_t responseApduByteArrayLength = 0;
    int32_t result;
    if ((result = Lib_PiccCommand(commandApduByteArray, (uint16_t)commandApduByteArrayLength, responseApduByteArray, &responseApduByteArrayLength)) > 0) {
        // debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "commandApduByteArray: ", commandApduByteArray, commandApduByteArrayLength);
        // debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "responseApduByteArray: ", responseApduByteArray, responseApduByteArrayLength);
        commandApdu_debug(DEBUG_LEVEL_ON_PICC_READER_VALUE, "commandApdu: ", commandApdu);
        responseApdu_debug(DEBUG_LEVEL_ON_PICC_READER_VALUE, "responseApdu: ", responseApdu);
        responseApdu_parseUint8Array(responseApdu, responseApduByteArray, responseApduByteArrayLength);
        uint8_t description[1024 + 1] = {0};
        responseApdu_getDescriptionOfSw1Sw2(responseApdu, description);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "description: %s", description);
        // if (responseApdu_isOk(responseApdu)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "OK  :):):):):):) responseApduByteArrayLength: %hd", responseApduByteArrayLength);
        //}
    } else {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "NOK ;(;(;(;(;(;( responseApduByteArrayLength: %hd", responseApduByteArrayLength);
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "piccReader_transmit: %s", string_boolalpha(result > 0));
    return (result > 0);
}