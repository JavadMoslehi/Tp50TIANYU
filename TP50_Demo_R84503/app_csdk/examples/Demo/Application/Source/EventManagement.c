#include "EventManagement.h"
//==============================================================================================================================================================================
static uint8_t _track2[MAGNETIC_CARD_TRACK_2_LENGTH + 1];
uint8_t* eventManagement_magneticCard_resetTrack2() {
    memset(_track2, 0, sizeof(_track2));
    return _track2;
}
void eventManagement_magneticCard_setTrack2(uint8_t* inputMangneticCardTrack2) {
    if (string_hasContent(inputMangneticCardTrack2)) {
        eventManagement_magneticCard_resetTrack2();
        strncpy(_track2, inputMangneticCardTrack2, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(_track2, inputMangneticCardTrack2));
    }
}
uint8_t* eventManagement_magneticCard_getTrack2() {
    return _track2;
}

//==============================================================================================================================================================================

int16_t eventManagement_detectKeyPressed(uint8_t* outputObject, size_t outputObjectLength, void* inputObject, size_t inputObjectLength, int32_t timeout) {
    DeviceSleepEnDisableSet(false);
    int16_t result = UIICCardPayMenu(timeout);
    DeviceSleepEnDisableSet(true);
    return result;
}

int16_t eventManagement_detectSwipingMagneticCard(uint8_t* outputObject, size_t outputObjectLength, void* inputObject, size_t inputObjectLength, int32_t timeout) {
    int16_t result = TY_ERR;
    ResponseApdu responseApdu= {0};
    CommandApdu commandApdu= {0};
    MagneticCard magneticCard = {0};
    // if (!userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader not success");
    //     return result;
    // }

    int16_t cardTransmition = FAIL;
    if (cardReader_isCardPresent(&magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        BeepOn();
        cardTransmition = MSC_DETECETED;
    }

    if (cardTransmition == MSC_DETECETED) {
        if (string_isEmpty(magneticCard_getTrack2(&magneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success but track 2 is empty");
            //MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR |MB_NOKEY | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
            eventManagement_magneticCard_resetTrack2();
            return result;
        }
        if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
            eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
            result = TY_OK;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
        }
    }
    return result;
}