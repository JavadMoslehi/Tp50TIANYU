#include "MagneticCardReader.h"

#include "MagneticCard.h"

inline int32_t magneticCardReader_open() {
    int32_t result = Lib_McrOpen();
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %d", result);
    return result;
}
inline int32_t magneticCardReader_close() {
    int32_t result = Lib_McrClose();
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %d", result);
    return result;
}
inline int32_t magneticCardReader_transmit_1(MagneticCard* thisMagneticCard) {
    int32_t result = -1;
    if (!thisMagneticCard) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCardReader_transmit: %d", result);
        return result;
    }
    //-----------------------------------------------------------------------------
    uint8_t aucCiTrackBuf[3][256] = {0};
    {
        memset(aucCiTrackBuf[0], 0, 256);
        memset(aucCiTrackBuf[1], 0, 256);
        memset(aucCiTrackBuf[2], 0, 256);
    }
    //-----------------------------------------------------------------------------
    ST_MSC_TRACK astCiTrack[3];
    {
        astCiTrack[0].pucTrackBuf = aucCiTrackBuf[0];
        astCiTrack[0].pucTrackTmpBuf = NULL;
        astCiTrack[0].ucTrackLen = 0;
        astCiTrack[0].ucTrackValid = 0;

        astCiTrack[1].pucTrackBuf = aucCiTrackBuf[1];
        astCiTrack[1].pucTrackTmpBuf = NULL;
        astCiTrack[1].ucTrackLen = 0;
        astCiTrack[1].ucTrackValid = 0;

        astCiTrack[2].pucTrackBuf = aucCiTrackBuf[2];
        astCiTrack[2].pucTrackTmpBuf = NULL;
        astCiTrack[2].ucTrackLen = 0;
        astCiTrack[2].ucTrackValid = 0;
    }
    //-----------------------------------------------------------------------------
    ;
    if ((result = Lib_McrRead(&astCiTrack[0], &astCiTrack[1], &astCiTrack[2])) == MSC_DETECETED) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[0].pucTrackBuf: %s", astCiTrack[0].pucTrackBuf);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[1].pucTrackBuf: %s", astCiTrack[1].pucTrackBuf);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[2].pucTrackBuf: %s", astCiTrack[2].pucTrackBuf);
        //-----------------------------------------------------------------------------
        uint8_t track1[MAGNETIC_CARD_TRACK_1_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[0].pucTrackBuf) ? strncpy(track1, astCiTrack[0].pucTrackBuf + string_length(";"), string_length(astCiTrack[0].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        uint8_t track2[MAGNETIC_CARD_TRACK_2_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[1].pucTrackBuf) ? strncpy(track2, astCiTrack[1].pucTrackBuf + string_length(";"), string_length(astCiTrack[1].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        uint8_t track3[MAGNETIC_CARD_TRACK_3_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[2].pucTrackBuf) ? strncpy(track3, astCiTrack[2].pucTrackBuf + string_length(";"), string_length(astCiTrack[2].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        magneticCard_magneticCard(thisMagneticCard, track1, track2, track3);
        if (string_hasContent(magneticCard_getTrack1(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack1(thisMagneticCard): %s", magneticCard_getTrack1(thisMagneticCard));
        }
        if (string_hasContent(magneticCard_getTrack2(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack2(thisMagneticCard): %s", magneticCard_getTrack2(thisMagneticCard));
        }
        if (string_hasContent(magneticCard_getTrack3(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack3(thisMagneticCard): %s", magneticCard_getTrack3(thisMagneticCard));
        }
        //-----------------------------------------------------------------------------
        result = MSC_DETECETED;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %d", result);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %d", result);
    return result;
}
inline bool magneticCardReader_transmit(MagneticCard* thisMagneticCard, void* inputObject) {
    int32_t result = FAIL;
    if (!thisMagneticCard) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCardReader_transmit: %d", result);
        return (result == MSC_DETECETED);
    }
    //-----------------------------------------------------------------------------
    uint8_t aucCiTrackBuf[3][256] = {0};
    {
        memset(aucCiTrackBuf[0], 0, 256);
        memset(aucCiTrackBuf[1], 0, 256);
        memset(aucCiTrackBuf[2], 0, 256);
    }
    //-----------------------------------------------------------------------------
    ST_MSC_TRACK astCiTrack[3];
    {
        astCiTrack[0].pucTrackBuf = aucCiTrackBuf[0];
        astCiTrack[0].pucTrackTmpBuf = NULL;
        astCiTrack[0].ucTrackLen = 0;
        astCiTrack[0].ucTrackValid = 0;

        astCiTrack[1].pucTrackBuf = aucCiTrackBuf[1];
        astCiTrack[1].pucTrackTmpBuf = NULL;
        astCiTrack[1].ucTrackLen = 0;
        astCiTrack[1].ucTrackValid = 0;

        astCiTrack[2].pucTrackBuf = aucCiTrackBuf[2];
        astCiTrack[2].pucTrackTmpBuf = NULL;
        astCiTrack[2].ucTrackLen = 0;
        astCiTrack[2].ucTrackValid = 0;
    }
    //-----------------------------------------------------------------------------
    ;
    if ((result = Lib_McrRead(&astCiTrack[0], &astCiTrack[1], &astCiTrack[2])) == MSC_DETECETED) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[0].pucTrackBuf: %s", astCiTrack[0].pucTrackBuf);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[1].pucTrackBuf: %s", astCiTrack[1].pucTrackBuf);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "astCiTrack[2].pucTrackBuf: %s", astCiTrack[2].pucTrackBuf);
        //-----------------------------------------------------------------------------
        uint8_t track1[MAGNETIC_CARD_TRACK_1_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[0].pucTrackBuf) ? strncpy(track1, astCiTrack[0].pucTrackBuf + string_length(";"), string_length(astCiTrack[0].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        uint8_t track2[MAGNETIC_CARD_TRACK_2_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[1].pucTrackBuf) ? strncpy(track2, astCiTrack[1].pucTrackBuf + string_length(";"), string_length(astCiTrack[1].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        uint8_t track3[MAGNETIC_CARD_TRACK_3_LENGTH + 1] = {0};
        string_hasContent(astCiTrack[2].pucTrackBuf) ? strncpy(track3, astCiTrack[2].pucTrackBuf + string_length(";"), string_length(astCiTrack[2].pucTrackBuf) - string_length(";!")) : NULL;
        //-----------------------------------------------------------------------------
        magneticCard_magneticCard(thisMagneticCard, track1, track2, track3);
        if (string_hasContent(magneticCard_getTrack1(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack1(thisMagneticCard): %s", magneticCard_getTrack1(thisMagneticCard));
        }
        if (string_hasContent(magneticCard_getTrack2(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack2(thisMagneticCard): %s", magneticCard_getTrack2(thisMagneticCard));
        }
        if (string_hasContent(magneticCard_getTrack3(thisMagneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "magneticCard_getTrack3(thisMagneticCard): %s", magneticCard_getTrack3(thisMagneticCard));
        }
        //-----------------------------------------------------------------------------
        result = MSC_DETECETED;
        
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %s", string_boolalpha(result == MSC_DETECETED));
    return (result == MSC_DETECETED);
}
// inline bool magneticCardReader_isCardPresent(MagneticCard* thisMagneticCard) {
//     if (!thisMagneticCard) return false;
//     int32_t result = FAIL;
//     if ((result = magneticCardReader_transmit(thisMagneticCard,NULL)) == MSC_DETECETED) {
//         result = MSC_DETECETED;

//     }
//     return (result == MSC_DETECETED);
// }

inline bool magneticCardReader_isCardPresent(MagneticCard* thisMagneticCard) {
    // if (!thisMagneticCard) {
    //     return false;
    // }
    // int32_t result = FAIL;
    // if (magneticCardReader_transmit(thisMagneticCard, NULL)) {
    //     result = MSC_DETECETED;
    // }
    // return (result == MSC_DETECETED);

    int32_t result = FAIL;
    if (thisMagneticCard) {
        result = magneticCardReader_transmit(thisMagneticCard, NULL);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE, "result: %s", string_boolalpha(result == MSC_DETECETED));
    return (result == MSC_DETECETED);
}