#include "CardReader.h"

// inline int32_t cardReader_closeIccReader(uint8_t slot) {
//     return iccReader_close(slot);
// }
// inline int32_t cardReader_closePiccReader() {
//     return piccReader_close();
// }
// inline int32_t cardReader_closeMagneticCardReader() {
//     return magneticCardReader_close();
// }

int32_t cardReader_close(void* object, int64_t objectSize, CloseReader closeReader) {
    int32_t result = -1;
    if ((!object) || (objectSize < 0) || (!closeReader)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_close: %d", result);
        return result;
    }

    switch (objectSize) {
        case sizeof(uint8_t):
            (closeReader == iccReader_close) ? (result = iccReader_close(*((uint8_t*)object))) : NULL;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "iccReader_close: %d", result);
            break;
        default:
            (closeReader == piccReader_close) ? (result = piccReader_close()) : NULL;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "piccReader_close: %d", result);
            (closeReader == magneticCardReader_close) ? (result = magneticCardReader_close()) : NULL;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "magneticCardReader_close: %d", result);
            break;
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_close: %d", result);
    return result;
}

// inline void cardReader_openIccReader(uint8_t slot) {
//     iccReader_open(slot);
// }

// inline void cardReader_openPiccReader() {
//     piccReader_open();
// }

// inline void cardReader_openMagneticCardReader() {
//     magneticCardReader_open();
// }

int32_t cardReader_open(void* object, int64_t objectSize, OpenReader openReader) {
    int32_t result = TY_ERR;
    if (!openReader) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_open: %d", result);
        return result;
    }
    switch (objectSize) {
        case sizeof(uint8_t): {
            if (object && (openReader == iccReader_open)) {
                result = iccReader_open(*((uint8_t*)object));
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "iccReader_open: %d", result);
            }
        } break;
        default: {
            if (openReader == piccReader_open) {
                result = piccReader_open();
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "piccReader_open: %d", result);
            }
            if (openReader == magneticCardReader_open) {
                result = magneticCardReader_open();
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "magneticCardReader_open: %d", result);
            }
        } break;
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_open: %d", result);
    return result;
}
// inline bool cardReader_isIccCardPresent(uint8_t slot) {
//     return iccReader_isCardPresent(slot);
// }
// inline bool cardReader_isPiccPresent() {
//     return piccReader_isCardPresent();
// }
// inline bool cardReader_isMagneticCardPresent(MagneticCard* thisMagneticCard) {
//     return (thisMagneticCard && magneticCardReader_isCardPresent(thisMagneticCard));
// }
bool cardReader_isCardPresent(void* object, int64_t objectSize, IsCardPresent isCardPresent) {
    bool result = false;
    switch (objectSize) {
        case sizeof(uint8_t): {
            //timer_createDelay(100);
            if (object && isCardPresent == iccReader_isCardPresent) {
                result = iccReader_isCardPresent((*((uint8_t*)object)));
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "iccReader_isCardPresent: %s", string_boolalpha(result));
            }
        } break;
        case sizeof(MagneticCard): {
            // timer_createDelay(100);

            
            // if (object && isCardPresent == magneticCardReader_isCardPresent) {
            //     result = magneticCardReader_isCardPresent(((MagneticCard*)object));
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "magneticCardReader_isCardPresent: %s", string_boolalpha(result));
            // }
            result = magneticCardReader_isCardPresent(((MagneticCard*)object));
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "magneticCardReader_isCardPresent: %s", string_boolalpha(result));
        } break;
        default: {
            // timer_createDelay(100);
            if (isCardPresent == piccReader_isCardPresent) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "");
                result = piccReader_isCardPresent();
                if (piccReader_isCardPresent()) {
                    result = true;
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "piccReader_isCardPresent: %s", string_boolalpha(result));
                }
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "piccReader_isCardPresent: %s", string_boolalpha(result));
            }
        } break;
    }
    return result;
}
inline bool cardReader_transmitWithMagneticCard(MagneticCard* outputMagneticCard) {
    // return (thisMagneticCard && magneticCardReader_transmit(thisMagneticCard));
    return false;
}
inline bool cardReader_transmitWithPicc(ResponseApdu* outputResponseApdu, CommandApdu* inputCommandApdu) {
    // return (thisMagneticCard && magneticCardReader_transmit(thisMagneticCard));
    return false;
}
inline bool cardReader_transmitWithIcc(ResponseApdu* outputResponseApdu, CommandApdu* inputCommandApdu) {
    // return (thisMagneticCard && magneticCardReader_transmit(thisMagneticCard));
    return false;
}
bool cardReader_transmit(void* outputObject, int64_t outputObjectSize, void* inputObject, int64_t inputObjectSize, TransmitReader transmitReader) {
    bool result = false;
    if (!transmitReader) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_transmit: %s", string_boolalpha(result));
        return result;
    }
    // timer_createDelay(50);
    if (outputObject && (outputObjectSize == sizeof(MagneticCard)) && (transmitReader == magneticCardReader_transmit)) {
        int32_t ret = FAIL;
        // result = ((ret = magneticCardReader_transmit((MagneticCard*)outputObject)) == MSC_DETECETED);
        // result = (magneticCardReader_transmit((MagneticCard*)outputObject) == MSC_DETECETED);
        if (magneticCardReader_transmit((MagneticCard*)outputObject, NULL)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "");
            result = true;
        }
        result = false;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "magneticCardReader_transmit: %s", string_boolalpha(result));
        return result;
    }
    // timer_createDelay(50);
    //// write for iccReader
    if ((outputObject && outputObjectSize == sizeof(ResponseApdu)) && (inputObject && inputObjectSize == sizeof(CommandApdu)) && (transmitReader == piccReader_transmit)) {
        // int32_t ret = FAIL;
        // result = ((ret = piccReader_transmit((ResponseApdu*)outputObject, (CommandApdu*)inputObject)) == NFC_DETECETED);
        result = piccReader_transmit((ResponseApdu*)outputObject, (CommandApdu*)inputObject);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "piccReader_transmit: %s", string_boolalpha(result));
        return result;
    }
    // timer_createDelay(50);
    ////write for piccReader

    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_CARD_READER_VALUE, "cardReader_transmit: %s", string_boolalpha(result));
    return result;
}