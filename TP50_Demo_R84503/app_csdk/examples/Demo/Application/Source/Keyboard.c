#include "Keyboard.h"

uint8_t keyboard_getKey() {
    return Lib_KbGetKey();
}

// main function
int16_t keyboard_getKeyWithTimeout_2(uint8_t *outputKeyPressed, int32_t timeout) {
    if (0 == timeout) {
        return KB_RETURN_TIMEOUT;
    }

    unsigned long ulStartTime = Lib_SysGetTimer();
    uint8_t ucKey;

    while (true) {
        ucKey = KB_NULL;
        ucKey = KbReadKey();
        if (ucKey > 0 && ucKey != 0xff) {
            if (outputKeyPressed != NULL) {
                *outputKeyPressed = ucKey;
            }
            return KB_RETURN_OK;
        }

        {
            int16_t result = TY_ERR;
            // ResponseApdu responseApdu;
            // CommandApdu commandApdu;
            MagneticCard magneticCard = {0};
            // if (!userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader not success");
            //     return result;
            // }
            int16_t cardTransmition = FAIL;
            if (cardReader_isCardPresent(&magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                // BeepOn();
                cardTransmition = MSC_DETECETED;
            }

            // if ((cardTransmition == MSC_DETECETED) && string_hasContent(magneticCard_getTrack2(&magneticCard))) {
            //     eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
            //     result = TY_OK;
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
            //     //sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
            //     return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
            // }

            if (cardTransmition == MSC_DETECETED) {
                eventManagement_magneticCard_resetTrack2();
                if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
                    eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
                    result = TY_OK;
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
                    // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
                    return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
                } else {
                    MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
                }
            }
        }

        if (IS_TIME_OUT(ulStartTime, timeout)) {
            return KB_RETURN_TIMEOUT;
        }
    }
}

// last true version
int16_t keyboard_getKeyWithTimeout_3(uint8_t *outputKeyPressed, int32_t timeout) {
    if (0 == timeout) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "");
        return KB_RETURN_TIMEOUT;
    }

    unsigned long ulStartTime = Lib_SysGetTimer();
    // uint8_t ucKey = KB_NULL;

    while ((!IS_TIME_OUT(ulStartTime, timeout))) {
        {
            uint8_t ucKey = KB_NULL;
            ucKey = KbReadKey();
            if (ucKey > 0 && ucKey != 0xff) {
                if (outputKeyPressed != NULL) {
                    *outputKeyPressed = ucKey;
                }
                return KB_RETURN_OK;
            }
        }
        {
            eventManagement_magneticCard_resetTrack2();
            int16_t result = TY_ERR;
            // ResponseApdu responseApdu;
            // CommandApdu commandApdu;
            MagneticCard magneticCard = {0};
            // if (!userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "card reader not success");
            //     return result;
            // }
            int16_t cardTransmition = FAIL;
            if (cardReader_isCardPresent(&magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                BeepOn();
                cardTransmition = MSC_DETECETED;
            }

            // if ((cardTransmition == MSC_DETECETED) && string_hasContent(magneticCard_getTrack2(&magneticCard))) {
            //     eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
            //     result = TY_OK;
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
            //     //sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
            //     return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
            // }

            if (cardTransmition == MSC_DETECETED) {
                if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
                    eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
                    result = TY_OK;
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
                    // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
                    return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
                } else {
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "%s", STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL);
                    // MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
                }
            }
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "go out from function");
    return KB_RETURN_TIMEOUT;
}

int16_t keyboard_getKeyWithTimeout(uint8_t *outputKeyPressed, int32_t timeout) {
    if (0 == timeout) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "");
        return KB_RETURN_TIMEOUT;
    }

    unsigned long ulStartTime = Lib_SysGetTimer();
    // uint8_t ucKey = KB_NULL;


    while ((!IS_TIME_OUT(ulStartTime, timeout))) {
        {
            uint8_t ucKey = KB_NULL;
            ucKey = KbReadKey();
            if (ucKey > 0 && ucKey != 0xff) {
                if (outputKeyPressed != NULL) {
                    *outputKeyPressed = ucKey;
                }
                return KB_RETURN_OK;
            }
        }
        // {
        //     eventManagement_magneticCard_resetTrack2();
        //     int16_t result = TY_ERR;
        //     // ResponseApdu responseApdu;
        //     // CommandApdu commandApdu;
        //     MagneticCard magneticCard = {0};
        //     // if (!userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
        //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "card reader not success");
        //     //     return result;
        //     // }
        //     int16_t cardTransmition = FAIL;
        //     if (cardReader_isCardPresent(&magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
        //         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        //         BeepOn();
        //         cardTransmition = MSC_DETECETED;
        //
        //     }
        //
        //     // if ((cardTransmition == MSC_DETECETED) && string_hasContent(magneticCard_getTrack2(&magneticCard))) {
        //     //     eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
        //     //     result = TY_OK;
        //     //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
        //     //     //sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
        //     //     return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
        //     // }
        //
        //     if (cardTransmition == MSC_DETECETED) {
        //         if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
        //             eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
        //             result = TY_OK;
        //             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "eventManagement_magneticCard_getTrack2(): %s", eventManagement_magneticCard_getTrack2());
        //             // sRC = userInterface_transaction_do(isoPurchaseFinancial, timeout, TT_CONSUMPTION);
        //             return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
        //         } else {
        //             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "%s", STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL);
        //             // MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        //         }
        //     }
        // }

        {
            MagneticCard magneticCard = {0};
            if (userInterface_cardReader_transmitData(NULL, NULL, &magneticCard) == MSC_DETECETED) {
                if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
                    eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
                    return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
                }
            }
        }

        ////it makes crashed but you can get idea from it
        // {
        //     ResponseApdu responseApdu = {0};
        //     CommandApdu commandApdu = {0};
        //     MagneticCard magneticCard = {0};
        //     if (userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
        //         if (string_hasContent(magneticCard_getTrack2(&magneticCard))) {
        //             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success");
        //             eventManagement_magneticCard_setTrack2(magneticCard_getTrack2(&magneticCard));
        //             return KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE;
        //         }
        //     }
        // }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "go out from function");
    return KB_RETURN_TIMEOUT;
}

int16_t keyboard_waitForPressingKey(int timeout) {
    uint8_t keyPressed;
    int16_t result = keyboard_getKeyWithTimeout(&keyPressed, timeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "result: %hd", result);
    if (KB_RETURN_TIMEOUT == result) {
        result = UI_INPUT_TIMEOUT;
    } else if (KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE == result) {
        ;  // do nothing
    } else {
        switch (keyPressed) {
            case KB_CANCEL:
                result = UI_INPUT_CANCEL;
                break;
            case KB_UP:
                result = UI_INPUT_UP;
                break;
            case KB_DOWN:
                result = UI_INPUT_DOWN;
                break;
            case KB_ENTER:
                result = UI_INPUT_ENTER;
                break;
            case KB_CLEAR:
                result = UI_INPUT_CLEAR;
                break;
            case KB_POWER_OFF:
                result = UI_POWER_OFF;
                break;
            case KB_ZM:
                result = UI_INPUT_ZM;
                break;
            case KB_FUN:
                result = UI_INPUT_FUN;
                break;
            case KB_MENU:
                result = UI_INPUT_MENU;
                break;
            default:
                result = (int16_t)keyPressed;
                break;
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_KEYBOARD_VALUE, "result: %hd", result);
    return result;
}

bool keyboard_getConfigm(int32_t timeout) {
    bool result = false;
    

    switch (UIWaitKey(timeout, false)) {
        //------------------------------------------
        case UI_INPUT_ENTER:
            result = true;
            break;
        //------------------------------------------
        case UI_INPUT_CANCEL:
        case UI_INPUT_TIMEOUT:
        default:
            break;
            //------------------------------------------
    }
    return result;
}