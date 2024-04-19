#include "IccReader.h"

inline int32_t iccReader_open(uint8_t slot) {
    int32_t result = Lib_IccOpen(slot);
    //debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ICC_READER_VALUE, "result: %d", result);
    return result;
}
inline int32_t iccReader_close(uint8_t slot) {
    int32_t result = Lib_IccClose(slot);
    //debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ICC_READER_VALUE, "result: %d", result);
    return result;
}
inline bool iccReader_isCardPresent(uint8_t slot) {
    // bool result = false;
    // int32_t ret = FAIL;
    // if ((ret = Lib_IccIsPresent(slot)) == 1) {
    //     if (CARD_NONE < Lib_IccInquiry(slot, NULL, NULL, NULL, NULL)) {
    //         BeepOn();
    //         ret = SCI_DETECETED;
    //     }
    // }
    int32_t ret = FAIL;
    bool result = (((ret = Lib_IccIsPresent(slot)) == 1) && ((CARD_NONE < Lib_IccInquiry(slot, NULL, NULL, NULL, NULL)))) ? (ret == SCI_DETECETED) : false;
    //debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ICC_READER_VALUE, "iccReader_isCardPresent: %s", string_boolalpha(result));
    return result;
}