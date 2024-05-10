#include "UserInterface.h"

#include "MagneticCard.h"
#include "MagneticCardReader.h"

// uint8_t userInterface_getKey() {
//     return Lib_KbGetKey();
// }
// void userInterface_clearLcd(Coordinate *coordinate, uint16_t width, uint16_t height) {
//     if (coordinate && width > 0 && height > 0) {
//         Lib_LcdClrfRect(coordinate_getXCoordinate(coordinate), coordinate_getYCoordinate(coordinate), width, height);
//     }
//     Lib_LcdClrScreen();
// }
// void userInterface_setBrightness(uint8_t brightnessLevel) {
//     Lib_LcdSetBrightLevel(brightnessLevel);
// }
// void userInterface_refreshLcd() {
//     Lib_LcdRefresh();
// }
// uint16_t userInterface_getRGB(uint8_t red, uint8_t green, uint8_t blue) {
//     return LCD_RGB(red, green, blue);
// }
// void userInterface_displayIcon(uint16_t iconIndex, Coordinate *coordinate, uint16_t foreGroundColor, uint16_t backGroundcolor) {
//     Lib_LcdDispIcon(iconIndex, coordinate_getXCoordinate(coordinate), coordinate_getYCoordinate(coordinate), foreGroundColor, backGroundcolor);
// }
// int32_t userInterface_createText(TextWidget *textWidget, uint16_t *buffer, unsigned long bufferLength) {
//     return Lib_LcdCreatText(textWidget, buffer, bufferLength);  // up to this function in api doucumnet
// }
// int32_t userInterface_createMenu() {
//     // Lib_LcdCreatMenu
// }
// void userInterface_showStatusBar(uint8_t alignMode, uint8_t ucY, uint8_t displayMode) {
//     static unsigned long ulUiRefreshTime = 0;  //, ulUiRefreshTime2=0;
//     if (Lib_SysGetTimer() > ulUiRefreshTime) {
//         ulUiRefreshTime = Lib_SysGetTimer() + 300;

//         unsigned char aucTimeBcd[6];
//         Lib_GetDateTime(aucTimeBcd);
//         // TRACE("RTC time BCD");

//         // TRACEBUF(aucTimeBcd,6);

//         unsigned char aucTimeStr[12] = {0};
//         BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);  //
//         // uint8Array_toHexString(aucTimeStr,ARRAY_LENGTH(aucTimeStr), aucTimeBcd,ARRAY_LENGTH(aucTimeBcd));
//         //  TRACE("RTC time %s",aucTimeStr);

//         unsigned char aucDisBuf[] = "2016/01/01 00:00:00";
//         aucDisBuf[2] = aucTimeStr[0];
//         aucDisBuf[3] = aucTimeStr[1];

//         aucDisBuf[5] = aucTimeStr[2];
//         aucDisBuf[6] = aucTimeStr[3];

//         aucDisBuf[8] = aucTimeStr[4];
//         aucDisBuf[9] = aucTimeStr[5];

//         aucDisBuf[11] = aucTimeStr[6];
//         aucDisBuf[12] = aucTimeStr[7];

//         aucDisBuf[14] = aucTimeStr[8];
//         aucDisBuf[15] = aucTimeStr[9];

//         aucDisBuf[17] = aucTimeStr[10];
//         aucDisBuf[18] = aucTimeStr[11];

//         switch (alignMode) {
//             case ALIGN_L:
//             case ALIGN_M:
//             case ALIGN_R:
//             case ALIGN_J:
//                 break;

//             default:
//                 alignMode = ALIGN_M;
//                 break;
//         }
//         switch (displayMode) {
//             case DISP_MODE_NORMAL:
//             case DISP_MODE_REVERSE:
//             case DISP_MODE_UNDERLINE:
//             case DISP_MODE_REFRESH:
//             case DISP_MODE_DISXOR:
//             case DISP_MODE_TRANSP_R:
//                 break;

//             default:
//                 displayMode = DISP_MODE_NORMAL;
//                 break;
//         }
//         //      UIText(0, ucY, DISP_MODE_NORMAL, (const char*)aucDisBuf);
//         UITextAlign(alignMode, ucY, DISP_MODE_NORMAL, (const char *)aucDisBuf);
//     }
// }

short CheckCardForTradeInDefaultUI2(void) {
    int16_t ret = FAIL;
    //==========================================================================================================================================
    bool transmittingResult = false;
    //==========================================================================================================================================
    uint8_t slot = ICC_SLOT_EMV_IC;
    if (cardReader_isCardPresent(&slot, sizeof(slot), iccReader_isCardPresent)) {
        //---------------------
        BeepOn();
        ret = SCI_DETECETED;
        //---------------------
    }
    //==========================================================================================================================================
    timer_createDelay(200);
    if (cardReader_isCardPresent(NULL, 0, piccReader_isCardPresent)) {
        //---------------------
        BeepOn();
        ret = NFC_DETECETED;
        //---------------------
        CommandApdu c;
        commandApdu_createCase4(&c, 0x00, 0xa4, 0x04, 0x00, 0x0e, (uint8_t[]){0x32, 0x50, 0x41, 0x59, 0x2e, 0x53, 0x59, 0x53, 0x2e, 0x44, 0x44, 0x46, 0x30, 0x31}, 0x0100);
        ResponseApdu r;
        transmittingResult = cardReader_transmit(&r, sizeof(r), &c, sizeof(c), piccReader_transmit);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transmittingResult: %s", string_boolalpha(transmittingResult));
    }
    //==========================================================================================================================================
    timer_createDelay(200);
    MagneticCard magneticCard;
    if (cardReader_isCardPresent(&magneticCard, sizeof(magneticCard), magneticCardReader_isCardPresent)) {
        //---------------------
        BeepOn();
        ret = MSC_DETECETED;
        //---------------------
        transmittingResult = cardReader_transmit(&magneticCard, sizeof(magneticCard), NULL, 0, magneticCardReader_transmit);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transmittingResult: %s", string_boolalpha(transmittingResult));
    }

    //     //=====================================================================================================================
    //     CommandApdu c;
    //     // 00 A4 04 00
    //     // 0E
    //     // 32 50 41 59 2E 53 59 53 2E 44 44 46 30 31
    //     commandApdu_createCase4(&c, 0x00, 0xa4, 0x04, 0x00, 0x0e, (uint8_t[]){0x32, 0x50, 0x41, 0x59, 0x2e, 0x53, 0x59, 0x53, 0x2e, 0x44, 0x44, 0x46, 0x30, 0x31}, 0x0100);
    //     commandApdu_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "HEREEEEEEEE: ", &c);
    //     ResponseApdu r;
    //     ret = cardReader_transmit(&r, sizeof(r), &c, sizeof(c), piccReader_transmit);
    //     //=====================================================================================================================
    // #if defined(TRACK1_EN)
    //     ret = Lib_McrRead(&astCiTrack[SDK_TRACK1], &astCiTrack[SDK_TRACK2], &astCiTrack[SDK_TRACK3]);
    // #else
    //     MagneticCard mc;
    //     // ret = magneticCardReader_transmit(&mc);
    //     ret = cardReader_transmit(&mc, sizeof(mc), NULL, 0, magneticCardReader_transmit);
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "ret: %d", ret);
    // #endif
    //=====================================================================================================================
    int16_t ucTemp = 0;
    if (transmittingResult) {
        switch (ret) {
            case MSC_DETECETED:
            case NFC_DETECETED:
            case SCI_DETECETED:
                ucTemp = ret;
                BeepOn();
                break;
            default:
                ucTemp = TY_ERR;
                break;
        }
    } else {
        ucTemp = TY_ERR;
    }

    //======================================================================================
#if 0
    if (ucTemp > 0)
    {
        Lib_IccClose(ICC_SLOT_EMV_IC);
        Lib_PiccClose();
        Lib_McrClose();
        return ucTemp ;
    }
#endif
    //======================================================================================
    return ucTemp;
}

int16_t userInterface_cardReader_transmitData_1(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard) {
    int16_t cardDetected = FAIL;
    //==========================================================================================================================================
    bool transmittingResult = false;
    //==========================================================================================================================================
    uint8_t slot = ICC_SLOT_EMV_IC;
    if (cardReader_isCardPresent(&slot, sizeof(slot), iccReader_isCardPresent)) {
        //---------------------
        cardDetected = SCI_DETECETED;
        //---------------------
    }
    //==========================================================================================================================================
    if (cardReader_isCardPresent(NULL, 0, piccReader_isCardPresent)) {
        //---------------------
        cardDetected = NFC_DETECETED;
        //---------------------
        transmittingResult = cardReader_transmit(responseApdu, sizeof(ResponseApdu), commandApdu, sizeof(CommandApdu), piccReader_transmit);
    }
    //==========================================================================================================================================
    if (cardReader_isCardPresent(magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
        //---------------------
        cardDetected = MSC_DETECETED;
        //---------------------
        transmittingResult = cardReader_transmit(magneticCard, sizeof(MagneticCard), NULL, 0, magneticCardReader_transmit);
    }
    //=====================================================================================================================
    int16_t cardTransmitted = TY_ERR;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transmittingResult: %s", string_boolalpha(transmittingResult));
    if (transmittingResult == true) {
        switch (cardDetected) {
            case MSC_DETECETED:
            case NFC_DETECETED:
            case SCI_DETECETED:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "card detected");
                cardTransmitted = cardDetected;
                BeepOn();
                break;
            default:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "No card detected");
                break;
        }
    }
    return cardTransmitted;
}

int16_t userInterface_cardReader_transmitData(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard) {
    int16_t cardDetected = FAIL;
    int16_t cardTransmition = FAIL;
    //==========================================================================================================================================

    // uint8_t slot = ICC_SLOT_EMV_IC;
    // if (responseApdu && commandApdu && cardReader_isCardPresent(&slot, sizeof(slot), iccReader_isCardPresent)) {
    //     //---------------------
    //     cardDetected = SCI_DETECETED;
    //     //---------------------
    // }

    //==========================================================================================================================================

    // // timer_createDelay(50);
    // if (responseApdu && commandApdu && cardReader_isCardPresent(NULL, 0, piccReader_isCardPresent)) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     //---------------------
    //     cardDetected = NFC_DETECETED;
    //     //---------------------
    //     //if (cardReader_transmit(responseApdu, sizeof(ResponseApdu), commandApdu, sizeof(CommandApdu), piccReader_transmit)) {
    //          BeepOn();
    //          cardTransmition = cardDetected;
    //          return cardTransmition;
    //     //}
    // }
    //==========================================================================================================================================

    // timer_createDelay(50);
    if (magneticCard && cardReader_isCardPresent(magneticCard, sizeof(MagneticCard), magneticCardReader_isCardPresent)) {
        //---------------------
        cardDetected = MSC_DETECETED;
        //---------------------
        // if (cardReader_transmit(magneticCard, sizeof(MagneticCard), NULL, 0, magneticCardReader_transmit)) {//Do not use thiss if block
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        BeepOn();
        Lib_Beep(25);
        cardTransmition = cardDetected;
        return cardTransmition;
        //}
    }
    //=====================================================================================================================
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "cardTransmition: %hd", cardTransmition);
    return cardTransmition;
}
int16_t userInterface_magneticCard_demo() {
    //====================================================================================================================
#if defined(EMV_KERNEL)
    short sRet = 0;
#endif

    //====================================================================================================================
    uint8_t slot = ICC_SLOT_EMV_IC;
    // cardReader_close(&slot, sizeof(slot), iccReader_close);
    // cardReader_close(NULL, 0, piccReader_close);
    // cardReader_close(NULL, 0, magneticCardReader_close);
    //====================================================================================================================
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UILabelNFC(TIP_PAY_BY_CARD);
    //====================================================================================================================
    Lib_LcdRefresh();
    //====================================================================================================================
    // CardInitForTrade();
    cardReader_open(&slot, sizeof(slot), iccReader_open);
    cardReader_open(NULL, 0, piccReader_open);
    cardReader_open(NULL, 0, magneticCardReader_open);
    //====================================================================================================================
    int16_t sRC;
    uint8_t ucKey;
    //====================================================================================================================
    Timer timer;
    timer_start(timer_timer(&timer, 0, 150000));
    //====================================================================================================================
    while (!timer_isTimeout(&timer)) {
        // ˢ��rtc
        UIShowStatusBar(MAX_COM_LINES - 1);
        ucKey = KbReadKey();
        if (KB_NULL != ucKey) {
            if (KB_CANCEL == ucKey) {
                sRC = UI_INPUT_CANCEL;
                goto QUIT;
            }
            // else if(KB_ENTER == ucKey)
            //{
            //   sRC = TY_OK;
            //   goto QUIT;
            // }
            else {
                continue;
            }
        }
        timer_createDelay(50);
        // sRC = CheckCardForTradeInDefaultUI();
        sRC = CheckCardForTradeInDefaultUI2();
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        if (sRC < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "Continue 1");
            continue;
        } else if ((MSC_DETECETED != sRC) && (SCI_DETECETED != sRC) && (NFC_DETECETED != sRC)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "Continue 2");
            continue;
        }

        switch (sRC) {
            case MSC_DETECETED:
            case SCI_DETECETED:
            case NFC_DETECETED:
                cardReader_close(NULL, 0, magneticCardReader_close);
                cardReader_close(&slot, sizeof(slot), iccReader_close);
                cardReader_close(NULL, 0, piccReader_close);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "OOOOOPPPPPPPSSSSSSSSS ......");
                return sRC;
                break;

            default:
                break;
        }
            // Lib_McrClose();
            // cardReader_close(NULL, 0, magneticCardReader_close);
            // cardReader_close(&slot, sizeof(slot), iccReader_close);
            // cardReader_close(NULL, 0, piccReader_close);

#if defined(EMV_KERNEL)
        BeepOn();
        sRet = CardDemo(sRC);
        if (sRet == 0) {
            TRACE("Emv Test OK.\n");
            MessageBox("test ok", MB_CENTER | MB_COLOR_GREEN, 0);
        } else {
            TRACE("Emv Test Failed.\n");
            MessageBox("test failed", MB_CENTER | MB_COLOR_RED, 0);
        }
        // UIWaitKey(5000, 1);
#endif
        sRC = TY_OK;
        break;
    }
    //====================================================================================================================
QUIT:
    // Lib_McrClose();
    // Lib_IccClose(ICC_SLOT_EMV_IC);
    // Lib_PiccClose();
    cardReader_close(NULL, 0, magneticCardReader_close);
    cardReader_close(&slot, sizeof(slot), iccReader_close);
    cardReader_close(NULL, 0, piccReader_close);
    return sRC;
    //====================================================================================================================
}

// main function
int16_t userInterface_cardReader_transmit_1(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //====================================================================================================================
#if defined(EMV_KERNEL)
    short sRet = 0;
#endif
    //====================================================================================================================
    uint8_t slot = ICC_SLOT_EMV_IC;
    // cardReader_close(&slot, sizeof(slot), iccReader_close);
    // cardReader_close(NULL, 0, piccReader_close);
    // cardReader_close(NULL, 0, magneticCardReader_close);
    //====================================================================================================================
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UILabelNFC(TIP_PAY_BY_CARD);
    //====================================================================================================================
    Lib_LcdRefresh();
    //====================================================================================================================
    // CardInitForTrade();
    //====================================================================================================================
    cardReader_open(&slot, sizeof(slot), iccReader_open);
    //====================================================================================================================
    cardReader_open(NULL, 0, piccReader_open);
    //====================================================================================================================
    cardReader_open(NULL, 0, magneticCardReader_open);
    //====================================================================================================================
    int16_t sRC;
    uint8_t ucKey;
    //====================================================================================================================
    Timer timer;
    timer_start(timer_timer(&timer, 0, 150000));
    //====================================================================================================================
    while (!timer_isTimeout(&timer)) {
        // ˢ��rtc
        UIShowStatusBar(MAX_COM_LINES - 1);
        ucKey = KbReadKey();
        if (KB_NULL != ucKey) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            if (KB_CANCEL == ucKey) {
                sRC = UI_INPUT_CANCEL;
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                goto QUIT;
            }
            // else if(KB_ENTER == ucKey)
            //{
            //   sRC = TY_OK;
            //   goto QUIT;
            // }
            else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                continue;
            }
        }
        timer_createDelay(50);
        // // sRC = CheckCardForTradeInDefaultUI();
        // sRC = CheckCardForTradeInDefaultUI2();
        sRC = userInterface_cardReader_transmitData(responseApdu, commandApdu, magneticCard);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        if ((MSC_DETECETED == sRC) || (SCI_DETECETED == sRC) || (NFC_DETECETED == sRC)) {
            //====================================================================================================================
            cardReader_close(&slot, sizeof(slot), iccReader_close);
            //====================================================================================================================
            cardReader_close(NULL, 0, piccReader_close);
            //====================================================================================================================
            cardReader_close(NULL, 0, magneticCardReader_close);
            //====================================================================================================================
            return sRC;
        }

        if (sRC < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "Continue 1");
            continue;
        } else if ((MSC_DETECETED != sRC) && (SCI_DETECETED != sRC) && (NFC_DETECETED != sRC)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "Continue 2");
            continue;
        }

        // Lib_McrClose();
        // cardReader_close(NULL, 0, magneticCardReader_close);
        // cardReader_close(&slot, sizeof(slot), iccReader_close);
        // cardReader_close(NULL, 0, piccReader_close);

#if defined(EMV_KERNEL)
        BeepOn();
        sRet = CardDemo(sRC);
        if (sRet == 0) {
            TRACE("Emv Test OK.\n");
            MessageBox("test ok", MB_CENTER | MB_COLOR_GREEN, 0);
        } else {
            TRACE("Emv Test Failed.\n");
            MessageBox("test failed", MB_CENTER | MB_COLOR_RED, 0);
        }
        // UIWaitKey(5000, 1);
#endif
        sRC = TY_OK;
        break;
    }
    //====================================================================================================================
QUIT:
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    cardReader_close(&slot, sizeof(slot), iccReader_close);
    cardReader_close(NULL, 0, piccReader_close);
    cardReader_close(NULL, 0, magneticCardReader_close);
    return sRC;
    //====================================================================================================================
}

bool userInterface_cardReader_transmit(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard) {
    //====================================================================================================================
#if defined(EMV_KERNEL)
    short sRet = 0;
#endif
    //====================================================================================================================
    UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UILabelNFC(/*TIP_PAY_BY_CARD*/ STRING_RESOURCE_PLEASE_SWIPE_CARD);
    Lib_LcdRefresh();
    // timer_createDelay(50);
    //====================================================================================================================
    bool iccReaderStatus = false;
    if (responseApdu && commandApdu) {
        uint8_t slot = ICC_SLOT_EMV_IC;
        cardReader_open(&slot, sizeof(slot), iccReader_open);
        iccReaderStatus = true;
        // timer_createDelay(50);
    }
    //====================================================================================================================
    bool piccReaderStatus = false;
    if (responseApdu && commandApdu) {
        cardReader_open(NULL, 0, piccReader_open);
        piccReaderStatus = true;
        // timer_createDelay(50);
    }
    //====================================================================================================================
    bool magneticReaderStatus = false;
    if (magneticCard) {
        cardReader_open(NULL, 0, magneticCardReader_open);
        magneticReaderStatus = true;
        // timer_createDelay(50);
    }
    //====================================================================================================================
    int16_t sRC;
    uint8_t ucKey;
    //====================================================================================================================
    Timer timer;  //= {.startTime = Lib_SysGetTimer(), .timeout = 15 TIMER_SECONDS};    ;
    timer_start(timer_timer(&timer, 0, 15 TIMER_SECONDS));
    //====================================================================================================================
    while (!timer_isTimeout(&timer)) {
        UIShowStatusBar(MAX_COM_LINES - 1);

        ucKey = KbReadKey();

        if (KB_NULL != ucKey) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            if (KB_CANCEL == ucKey) {
                sRC = UI_INPUT_CANCEL;
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                goto QUIT;
            }
            // else if(KB_ENTER == ucKey)
            //{
            //   sRC = TY_OK;
            //   goto QUIT;
            // }
            else {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                continue;
            }
        }
        // timer_createDelay(50);

        // // sRC = CheckCardForTradeInDefaultUI();
        // sRC = CheckCardForTradeInDefaultUI2();

        sRC = userInterface_cardReader_transmitData(responseApdu, commandApdu, magneticCard);

        switch (sRC) {
            case MSC_DETECETED:
            case SCI_DETECETED:
            case NFC_DETECETED:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "goto QUIT");
                goto QUIT;
                // break;

            default:
                continue;
                // break;
        }

#if defined(EMV_KERNEL)
        BeepOn();
        sRet = CardDemo(sRC);
        if (sRet == 0) {
            TRACE("Emv Test OK.\n");
            MessageBox("test ok", MB_CENTER | MB_COLOR_GREEN, 0);
        } else {
            TRACE("Emv Test Failed.\n");
            MessageBox("test failed", MB_CENTER | MB_COLOR_RED, 0);
        }
        // UIWaitKey(5000, 1);
#endif
        sRC = TY_OK;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd, break fro while(true)", sRC);
        break;
    }
    //====================================================================================================================
QUIT:

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "Into QUIT");
    // //====================================================================================================================
    // if (iccReaderStatus) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     uint8_t slot = ICC_SLOT_EMV_IC;
    //     cardReader_close(&slot, sizeof(slot), iccReader_close);
    // }
    // //====================================================================================================================
    // if (piccReaderStatus) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     cardReader_close(NULL, 0, piccReader_close);
    // }
    // //====================================================================================================================
    // if (magneticReaderStatus) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     cardReader_close(NULL, 0, magneticCardReader_close);
    // }
    //====================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    bool result = (sRC == MSC_DETECETED) || (sRC == NFC_DETECETED) || (sRC == SCI_DETECETED);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
    //====================================================================================================================
}

short UIWireNetTcpRx_new(int socket, uint8_t *recv, uint16_t *recv_size, int timeout, uint8_t close_flag) {
    int ret;
    int len;
    int total_num;
    ret = Net_Read(socket, recv, *recv_size, timeout, Net_ReadCb);
    if (ret < 2) {
        if ((ret != UI_INPUT_CANCEL) && (ret != UI_INPUT_TIMEOUT)) {
            ret = TY_ERR;
        }
        Net_Close(socket);
        socket = -1;
        return ret;
    }
    len = ret;

    total_num = MAKEWORD(recv[0], recv[1]);
    total_num += 2;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "Total Need  recv: %d data, total_num: %d\n", len, total_num);

    while (total_num > len) {
        ret = Net_Read(socket, recv + len, *recv_size - len, timeout, Net_ReadCb);
        if (ret < 0) {
            Net_Close(socket);
            socket = -1;
            return ret;
        }
        len += ret;
    }
    *recv_size = len;
    // ret = TY_OK;
    ret = len;
    if (close_flag == 1) {
        Net_Close(socket);
        socket = -1;
    }
    return ret;
}

int32_t userInterface_network_sendTransaction(Transaction *thisTransaction, uint8_t *domainName, uint16_t port, int64_t timeout) {
    int32_t result = TY_ERR;
    debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "domainName: %s, port: %hu", domainName, port);
    if (!thisTransaction || string_isEmpty(domainName) || port == 0) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "result: %d", result);
        return TY_ERR;
    }
    //====================================================================================================================================
    uint8_t sendingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = {0};
    uint16_t sendingBufferLength = iso8583Message_packTransactionToUint8Array(thisTransaction, sendingBuffer, ARRAY_LENGTH(sendingBuffer));
    if (sendingBufferLength == 0) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "error in packing data, ", "result: %hu", result);
        MessageBox(STRING_RESOURCE_NO_DATA_PREPARATION, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_PACKING_DATA;
        return TY_ERR;
    }
    // =================================================================================================================================================================
    uint8_t socketStatus[200] = {0};
    debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "network_socket_get(): %d means %s", network_socket_get(), userInterface_network_valueOfSocketStatus_toString(socketStatus, sizeof(socketStatus)));
    result = userInterface_network_tcpLink(domainName, sizeof(domainName), port, 3, timeout);
    if (result != TY_OK) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "error in Tcp link establishing, ", "result: %hu", result);
        MessageBox(STRING_RESOURCE_FAILURE_TO_COMMUNICATE, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_NOT_ESTABLISHINING_CONNECTION;
        return TY_ERR;
    }
    debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "network_socket_get(): %d means %s", network_socket_get(), userInterface_network_valueOfSocketStatus_toString(socketStatus, sizeof(socketStatus)));
    //=============================================================================================================================================================
    result = userInterface_network_tcpSend(sendingBuffer, sendingBufferLength, timeout);
    transaction_saveAtLastTransaction(thisTransaction);
    if (result != TY_OK) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "error in sending data, ", "result: %hu", result);
        MessageBox(STRING_RESOURCE_FAILURE_TO_SEND_DATA, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_SENDING_DATA;
        transaction_deleteLastTransaction();
        return TY_ERR;
    }
    debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "network_socket_get(): %d means %s", network_socket_get(), userInterface_network_valueOfSocketStatus_toString(socketStatus, sizeof(socketStatus)));
    thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_DATA;
    //=============================================================================================================================================================
    timer_createDelay(50);
    uint8_t recievingBuffer[ISO_8583_MAXIMUM_BUFFER_LENGTH] = {0};
    uint16_t recievingBufferLength = (uint16_t)ARRAY_LENGTH(recievingBuffer);
    recievingBufferLength = userInterface_network_tcpRecieve(recievingBuffer, &recievingBufferLength, timeout, false /*true*/);
    // recievingBufferLength = network_read(network_socket_get(), recievingBuffer, ARRAY_LENGTH(recievingBuffer), timeout, network_readCallBack);
    // UIWireNetTcpRx_new(network_socket_get(), recievingBuffer, &recievingBufferLength, timeout, false);
    //  recievingBufferLength = userInterface_network_tcpRecieve_new(recievingBuffer, ARRAY_LENGTH(recievingBuffer), timeout, false /*true*/);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "recievingBufferLength: %hu", recievingBufferLength);
    if (recievingBufferLength < 0) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "recievingBufferLength: %hu", recievingBufferLength);
        MessageBox(STRING_RESOURCE_NOT_RECIEVING_DATA, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_TIMEOUT;
        return TY_ERR;
    }
    // debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "recievingBufferLength: %hu, recievingBufferLength: %hu", recievingBufferLength, recievingBufferLength);
    // debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, NULL, "network_socket_get(): %d means %s", network_socket_get(), userInterface_network_valueOfSocketStatus_toString(socketStatus, sizeof(socketStatus)));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "network_socket_get(): %d means %s", network_socket_get(), userInterface_network_valueOfSocketStatus_toString(socketStatus, sizeof(socketStatus)));

    //=============================================================================================================================================================
    result = iso8583Message_unpackUint8ArrayToTransaction(recievingBuffer, recievingBufferLength, thisTransaction);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %d", result);
    if (result < 0) {
        debug_sendToPort(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "error in unpacking, ", "result: %hu", result);
        MessageBox(STRING_RESOURCE_ERROR_IN_RECIEVED_DATA, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);

        thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_IN_UNPACKING_DATA_BAD_FORMAT;
        return TY_ERR;
    }
    thisTransaction->communicationError = TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL;
    // if (thisTransaction->responseCode != 0) {
    //     return TY_ERR;
    // }
    return TY_OK;
}

int16_t userInterface_transaction_getTerminalInformation(Transaction *__this__, int64_t timeout) {
    return userInterface_network_sendTransaction(transaction_init(__this__, isoGetTerminalInformation),
                                                 terminalConfig_netSetting_gprs_getIp(),
                                                 terminalConfig_netSetting_gprs_getPort(),
                                                 timeout /*timeout = NET_MAX_INIT_TIME*/);
}

int16_t userInterface_transaction_getTerminalKey(Transaction *__this__, int64_t timeout) {
    return userInterface_network_sendTransaction(transaction_init(__this__, isoGetTerminalKey),
                                                 terminalConfig_netSetting_gprs_getIp(),
                                                 terminalConfig_netSetting_gprs_getPort(),
                                                 timeout /*timeout = NET_MAX_INIT_TIME*/);
}

int16_t userInterface_transaction_getTerminalConfig(int64_t timeout) {
    Transaction transaction;
    int16_t result = TY_ERR;
    if (((result = userInterface_transaction_getTerminalInformation(&transaction, timeout)) == TY_OK) && (transaction.responseCode == 0)) {
        MessageBox(STRING_RESOURCE_SUCCESSFUL_GETTING_CONFIG, MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
        reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
        if (userInterface_transaction_getTerminalKey(&transaction, timeout) == TY_OK) {
            MessageBox(STRING_RESOURCE_SUCCESSFUL_KEY_INJECTION, MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
            result = reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
            //================================================================================================================================================
            TODOVAR(Adding terminalConfig_transactionSetting_resetCurrentTraceNumber() after successful terminal confg)
            //================================================================================================================================================
            result = userInterface_synchronizeDateTime(timeout);
            //================================================================================================================================================
            DateTime currentGregorianDateTime;
            dateTime_getCurrentDateTime(&currentGregorianDateTime);
            DateTime currentSolarDateTime;
            dateTime_convertDateFromGregorianToPersian(&currentSolarDateTime, &currentGregorianDateTime);
            terminalConfig_lastTerminalConfigDateTime_setGregorian(&currentGregorianDateTime);
            terminalConfig_lastTerminalConfigDateTime_setSolar(&currentSolarDateTime);
            terminalConfig_save();
            dateTime_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "terminalConfig_lastTerminalConfigDateTime_getGregorian(): ", terminalConfig_lastTerminalConfigDateTime_getGregorian(), true);
            dateTime_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "terminalConfig_lastTerminalConfigDateTime_getSolar(): ", terminalConfig_lastTerminalConfigDateTime_getSolar(), true);
            //================================================================================================================================================

        } else {
            MessageBox(STRING_RESOURCE_UNSUCCESSFUL_KEY_INJECTION, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 2 TIMER_SECONDS);
            reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
        }
    } else {
        MessageBox(STRING_RESOURCE_UNSUCCESSFUL_GETTING_CONFIG, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 2 TIMER_SECONDS);
        result = reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
    }
    userInterface_network_closeSocket();
    return result;
}
//=======================================================================================================================================================================================
uint8_t *userInterface_network_valueOfSocketStatus_toString(uint8_t *outputString, size_t outputStringTotalLength) {
    return network_valueOfSocketStatus_toString(outputString, outputStringTotalLength);
}
int16_t userInterface_network_tcpLink(int8_t *domainName, int32_t domainNameTotalCapacity, uint16_t port, uint8_t reLinkTryCount, int32_t timeout) {
    if (!domainName || domainNameTotalCapacity <= 0 || reLinkTryCount <= 0) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_ERR;
    }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "timeout: %d", timeout);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "network_socket_get(): %d", network_socket_get());
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "domainName: %s", domainName);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "port: %hu", port);

    uint8_t reLinkCount = 0;
    int ret;

NET_TRY:
    //// if (Net_Status(fd, 1) == TY_OK) {
    if (network_status(network_socket_get(), true) == TY_OK) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_OK;
    }

    reLinkCount = 0;
    while (true) {
        reLinkCount++;
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "reLinkCount: %d", reLinkCount);
        if (reLinkCount > reLinkTryCount) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            network_reset(timeout);
            break;
        }
        ret = network_open(timeout, network_openCallBack);
        if ((ret == UI_INPUT_CANCEL) || (ret == WLS_NOSIM)) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            return ret;
        } else if (ret == UI_INPUT_TIMEOUT) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            //// UIWireNetReset(timeout);
            // network_close(network_socket_get());
            // network_socket_set(-1);
            // network_reset(timeout);
            network_closeAndReset(network_socket_get(), timeout);
            network_socket_set(-1);
            break;
        } else if (ret == UI_SWITCH_GPRS) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            goto NET_TRY;
        } else if (ret < 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            network_closeAndReset(network_socket_get(), timeout);
            network_socket_set(-1);
            continue;
        }
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "network_socket_get(): %d", network_socket_get());
        network_socket_set(ret);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "network_socket_get(): %d", network_socket_get());
        ret = network_connect(network_socket_get(), domainName, port, timeout, network_connectCallBack);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "network_connect result: %d", ret);
        if (ret == UI_INPUT_CANCEL) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            network_close(network_socket_get());
            network_socket_set(-1);
            return UI_INPUT_CANCEL;
        } else if (ret == UI_SWITCH_GPRS) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            goto NET_TRY;
        } else if (ret < 0) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            network_close(network_socket_get());
            network_socket_set(-1);
            continue;
        } else {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            return TY_OK;
        }
    }

    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    network_close(network_socket_get());
    network_socket_set(-1);
    return TY_ERR;
}

int16_t userInterface_network_tcpSend(uint8_t *inputData, uint16_t inputDataLength, int32_t timeout) {
    int32_t ret = network_write(network_socket_get(), inputData, inputDataLength, network_writeCallBack);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "ret: %hd", ret);
    if (ret < 0) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        network_close(network_socket_get());
        network_socket_set(-1);
        return TY_ERR;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    return TY_OK;
}
// main function that is true
int16_t userInterface_network_tcpRecieve(uint8_t *outputData, uint16_t *outputDataLength, int32_t timeout, bool closeSocket) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "");
    int32_t length = *outputDataLength;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "length: %d", length);
    // int32_t ret = network_read(network_socket_get(), outputData, *outputDataLength, timeout, network_readCallBack);
    int32_t ret = network_read(network_socket_get(), outputData, length, timeout, network_readCallBack);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d, network_socket_get(): %d, network_status: %d", ret, network_socket_get(), network_status(network_socket_get(), true));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
    //=============================================================================================================================================================================
    if (ret < 2) {
        if ((ret != UI_INPUT_CANCEL) && (ret != UI_INPUT_TIMEOUT)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
            ret = TY_ERR;
        }
        network_close(network_socket_get());
        network_socket_set(-1);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
        return ret;
    }
    //=============================================================================================================================================================================
    int32_t len = ret;
    int32_t total_num = MAKEWORD(outputData[0], outputData[1]);
    total_num += 2;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "Total Need outputData:%d data, total_num: %d\n", len, total_num);
    while (total_num > len) {
        ret = network_read(network_socket_get(), outputData + len, length - len, timeout, network_readCallBack);
        if (ret < 0) {
            network_close(network_socket_get());
            network_socket_set(-1);

            return ret;
        }
        len += ret;
    }
    *outputDataLength = (uint16_t)len;
    ret = len;
    if (closeSocket == true) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "");

        network_close(network_socket_get());
        network_socket_set(-1);
    }
    // ret = TY_OK;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
    return ret;
}
// test function for closing socket
int16_t userInterface_network_tcpRecieve_1(uint8_t *outputData, uint16_t *outputDataLength, int32_t timeout, bool closeSocket) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "");
    int32_t length = *outputDataLength;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "length: %d", length);
    // int32_t ret = network_read(network_socket_get(), outputData, *outputDataLength, timeout, network_readCallBack);
    int32_t ret = network_read(network_socket_get(), outputData, length, timeout, network_readCallBack);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d, network_socket_get(): %d, network_status: %d", ret, network_socket_get(), network_status(network_socket_get(), true));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
    //=============================================================================================================================================================================
    if (ret < 2) {
        if ((ret != UI_INPUT_CANCEL) && (ret != UI_INPUT_TIMEOUT)) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
            ret = TY_ERR;
        }
        if (closeSocket) {
            network_close(network_socket_get());
            network_socket_set(-1);
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
        return ret;
    }
    //=============================================================================================================================================================================
    int32_t len = ret;
    int32_t total_num = MAKEWORD(outputData[0], outputData[1]);
    total_num += 2;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "Total Need outputData:%d data, total_num: %d\n", len, total_num);
    while (total_num > len) {
        ret = network_read(network_socket_get(), outputData + len, length - len, timeout, network_readCallBack);
        if (ret < 0) {
            if (closeSocket) {
                network_close(network_socket_get());
                network_socket_set(-1);
            }
            return ret;
        }
        len += ret;
    }
    *outputDataLength = (uint16_t)len;
    ret = len;
    if (closeSocket == true) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "");
        network_close(network_socket_get());
        network_socket_set(-1);
    }
    // ret = TY_OK;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE, "ret: %d", ret);
    return ret;
}

int32_t userInterface_network_getStatus() {
    return network_status(network_socket_get(), false);
}
void userInterface_network_closeSocket() {
    network_close(network_socket_get());
    network_socket_set(-1);
}
int16_t userInterface_network_tcpRecieveEx(uint8_t *outputData, uint16_t *outputDataLength, int32_t timeout, bool closeSocket) {
    int32_t ret = TY_ERR;
    uint16_t recvLen = 0;  // �Ѿ����յ������ݳ���
    int32_t buffLen = *outputDataLength;

    // ѭ����������
    while (true) {
        if (buffLen < SINGLE_RECV_LEN) {
            ret = network_read(network_socket_get(), outputData + recvLen, buffLen, timeout, network_readCallBack);
        } else {
            ret = network_read(network_socket_get(), outputData + recvLen, SINGLE_RECV_LEN, timeout, network_readCallBack);
        }
        if (ret < 0) {
            closeSocket = 1;  // �쳣��������ر�fd
            goto RecvError;
        }

        recvLen += ret;

        if (ret < SINGLE_RECV_LEN) {
            // FUN_IN;
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_COMMUNICATION_VALUE,"ret = %d", ret);
            // ��ȡ�ɹ������Ƕ�ȡ�����ݳ���С��   SINGLE_RECV_LEN�ֽ�
            break;
        }

        buffLen -= SINGLE_RECV_LEN;

        if (buffLen == 0) {
            break;
        }
    }
    *outputDataLength = recvLen;
    ret = TY_OK;

RecvError:
    if (closeSocket == true) {
        network_close(network_socket_get());
        network_socket_set(-1);
    }

    return ret;
}

//====================================================================================================================================================================================

//====================================================================================================================================================================================
// void userInterface_drawTitle(uint8_t* title,uint16_t englishFont) {
//     Lib_LcdParaSet(LCD_W, LINE_HEIGTH, FONT_10X20, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);
//     UITextAlign(ALIGN_M, 0, DISP_MODE_NORMAL | DISP_MODE_TRANSP_R, title);
//     Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
// }

void userInterface_lcd_showMessage(uint16_t lineNumber, uint8_t *message) {
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, FONT_10X20, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);
    UITextAlign(ALIGN_M, lineNumber, DISP_MODE_NORMAL | DISP_MODE_TRANSP_R, message);
    Lib_LcdParaSet(LCD_W, LINE_HEIGTH, DEFAULT_EN, DEFAULT_FORG_COLOR, DEFAULT_BACK_COLOR);
}
int16_t userInterface_console_getDecimalNumericString(uint8_t *outputString, size_t *outputStringLength, size_t userInputMaximumLength, uint8_t *message1, uint8_t *message2, bool pinGettingStatus, bool acceptZeroAtFirst, bool sparateIndexesByCharacter, int64_t indexToIndex, uint8_t separatorCharacter, int32_t iTimeout) {
    if (!outputString || (((int64_t)userInputMaximumLength) <= 0)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_ERR;
    }
    int8_t displayString[200] = {0};
    size_t displayStringLength;
    //============================================================================================================
    int16_t sRC;
    //============================================================================================================
    size_t userInputcount = 0;
    //============================================================================================================
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 140);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 170, 320, 70);
    //============================================================================================================
    outputString[0] = 0;
    //============================================================================================================
    while (true) {
        // DRAW_TITLE(TIP_ENTER_AMOUNT);
        // UILabelShopName(TIP_SHOP_NAME);
        //========================================================================================================
        if (string_hasContent(message1)) {
            DRAW_TITLE(message1);
            // userInterface_drawTitle(message1, FONT_8X16);
            // userInterface_lcd_showMessage(0, message1);
        }
        //========================================================================================================
        if (string_hasContent(message2)) {
            UILabelShopName(message2);
        }
        //========================================================================================================
        memset(displayString, 0, sizeof(displayString));
        displayStringLength = string_length(outputString);
        //========================================================================================================
        if (acceptZeroAtFirst == false) {
            if (displayStringLength < 1) {
                memcpy(displayString, "0", string_length("0"));
                displayStringLength = string_length("0");
            } else {
                memcpy(displayString, outputString, displayStringLength);
            }
        } else {
            (pinGettingStatus == true) ? memset(displayString, '*', displayStringLength)
                                       : memcpy(displayString, outputString, displayStringLength);
        }
        //============================================================================================================
        if (sparateIndexesByCharacter == true && indexToIndex > 0 && separatorCharacter != '\0') {
            uint8_t temp[200] = {0};
            string_separateIndexesByCharacter(temp, ARRAY_LENGTH(temp), displayString, indexToIndex, separatorCharacter);
            memcpy(displayString, temp, string_length(temp));
        }
        //============================================================================================================
        ShowAmount(displayString, 90, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);
        //============================================================================================================
        sRC = UIWaitKey(iTimeout, 1);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "pressedKey: %hd", sRC);
        //============================================================================================================
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
                return UI_INPUT_TIMEOUT;

            case UI_INPUT_ENTER:
                outputString[userInputcount] = 0;
                (outputStringLength) ? (*outputStringLength = userInputcount) : NULL;
                return UI_INPUT_ENTER;

            case UI_INPUT_CANCEL:
                memset(outputString, 0, userInputcount);
                (outputStringLength) ? (*outputStringLength = 0) : NULL;
                userInputcount = 0;
                return UI_INPUT_CANCEL;

            case UI_INPUT_MENU:
                (outputStringLength) ? (*outputStringLength = 0) : NULL;
                return UI_INPUT_MENU;

            case UI_INPUT_CLEAR:
                if (userInputcount > 0) {
                    outputString[--userInputcount] = 0;
                    // UIClearRect(0, 3, LCD_MAX_SEG, 1);
                }
                break;

            default:
                if (('0' <= sRC) && (sRC <= '9')) {
                    if (acceptZeroAtFirst == false) {
                        if ((userInputcount == 0) && ('0' == sRC)) {
                            continue;
                        }
                    }
                    if (userInputcount < userInputMaximumLength) {
                        outputString[userInputcount++] = sRC;
                        outputString[userInputcount] = 0;
                    }
                } else {
                    // do evry thing you want
                }
                break;
        }
    }
}

int16_t userInterface_console_getDecimalNumericString_new(uint8_t *outputString, size_t *outputStringLength, size_t userInputMaximumLength, uint8_t *message1, uint8_t *message2, uint8_t *message3, bool pinGettingStatus, bool acceptZeroAtFirst, bool sparateIndexesByCharacter, int64_t indexToIndex, uint8_t separatorCharacter, int32_t iTimeout) {
    if (!outputString || (((int64_t)userInputMaximumLength) <= 0)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_ERR;
    }
    int8_t displayString[200] = {0};
    size_t displayStringLength;
    //============================================================================================================
    int16_t sRC;
    //============================================================================================================
    size_t userInputcount = 0;
    //============================================================================================================
    Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 140);
    Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 170, 320, 70);
    //============================================================================================================
    outputString[0] = 0;
    //============================================================================================================
    while (true) {
        // DRAW_TITLE(TIP_ENTER_AMOUNT);
        // UILabelShopName(TIP_SHOP_NAME);
        //========================================================================================================
        if (string_hasContent(message1)) {
            userInterface_lcd_showMessage(0, message1);
        }
        //========================================================================================================
        if (string_hasContent(message2)) {
            userInterface_lcd_showMessage(1, message2);
        }

        if (string_hasContent(message3)) {
            UILabelShopName(message3);
        }
        //========================================================================================================
        memset(displayString, 0, sizeof(displayString));
        displayStringLength = string_length(outputString);
        //========================================================================================================
        if (acceptZeroAtFirst == false) {
            if (displayStringLength < 1) {
                memcpy(displayString, "0", string_length("0"));
                displayStringLength = string_length("0");
            } else {
                memcpy(displayString, outputString, displayStringLength);
            }
        } else {
            (pinGettingStatus == true) ? memset(displayString, '*', displayStringLength)
                                       : memcpy(displayString, outputString, displayStringLength);
        }
        //============================================================================================================
        if (sparateIndexesByCharacter == true && indexToIndex > 0 && separatorCharacter != '\0') {
            uint8_t temp[200] = {0};
            string_separateIndexesByCharacter(temp, ARRAY_LENGTH(temp), displayString, indexToIndex, separatorCharacter);
            memcpy(displayString, temp, string_length(temp));
        }
        //============================================================================================================
        ShowAmount(displayString, 90, DEFAULT_BACK_COLOR, DEFAULT_FORG_COLOR);
        //============================================================================================================
        sRC = UIWaitKey(iTimeout, 1);
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "pressedKey: %hd", sRC);
        //============================================================================================================
        switch (sRC) {
            case UI_INPUT_TIMEOUT:
                return UI_INPUT_TIMEOUT;

            case UI_INPUT_ENTER:
                outputString[userInputcount] = 0;
                (outputStringLength) ? (*outputStringLength = userInputcount) : NULL;
                return UI_INPUT_ENTER;

            case UI_INPUT_CANCEL:
                memset(outputString, 0, userInputcount);
                (outputStringLength) ? (*outputStringLength = 0) : NULL;
                userInputcount = 0;
                return UI_INPUT_CANCEL;

            case UI_INPUT_MENU:
                (outputStringLength) ? (*outputStringLength = 0) : NULL;
                return UI_INPUT_MENU;

            case UI_INPUT_CLEAR:
                if (userInputcount > 0) {
                    outputString[--userInputcount] = 0;
                    // UIClearRect(0, 3, LCD_MAX_SEG, 1);
                }
                break;

            default:
                if (('0' <= sRC) && (sRC <= '9')) {
                    if (acceptZeroAtFirst == false) {
                        if ((userInputcount == 0) && ('0' == sRC)) {
                            continue;
                        }
                    }
                    if (userInputcount < userInputMaximumLength) {
                        outputString[userInputcount++] = sRC;
                        outputString[userInputcount] = 0;
                    }
                } else {
                    // do evry thing you want
                }
                break;
        }
    }
}

//====================================================================================================================================================================================
int16_t userInterface_console_getAmountString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout) {
    return userInterface_console_getDecimalNumericString(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_AMOUNT, owner_getName(), false, false, true, 3, ',', iTimeout);
}
//====================================================================================================================================================================================
int16_t userInterface_console_getBillIdString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout) {
    return userInterface_console_getDecimalNumericString(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_BILL_ID, owner_getName(), false, true, false, 0, '\0', iTimeout);
}
//====================================================================================================================================================================================
int16_t userInterface_console_getPayIdString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout) {
    return userInterface_console_getDecimalNumericString(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_BILL_PAY_ID, owner_getName(), true, false, false, 0, '\0', iTimeout);
}
//====================================================================================================================================================================================
int16_t userInterface_console_getMobileNumberString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout) {
    return userInterface_console_getDecimalNumericString(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_MOBILE_NUMBER, owner_getName(), false, true, false, 0, '\0', iTimeout);
}
//====================================================================================================================================================================================
int16_t userInterface_console_getPin1String(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout) {
    return userInterface_console_getDecimalNumericString(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_PIN_1, owner_getName(), true, true, false, 0, '\0', iTimeout);
}
int16_t userInterface_console_getPin1String_new(uint8_t *outputString, size_t userInputMaximumLength, uint8_t *amount, int32_t iTimeout) {
    uint8_t messageFromat[100 + 1] = {0};
    if (string_hasContent(amount)) {
        uint8_t amountTransaction[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        transaction_getAmountWithoutLeftZeroes(amountTransaction, ARRAY_LENGTH(amountTransaction), amount);
        uint8_t amountTransactionWithSeparator[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
        string_separateIndexesByCharacter(amountTransactionWithSeparator, ARRAY_LENGTH(amountTransactionWithSeparator), amountTransaction, 3, ',');
        // sprintf(messageFromat, "%s %s %s",
        //         STRING_RESOURCE_AMOUNT,
        //         amountTransaction,
        //         STRING_RESOURCE_RIALS);
        sprintf(messageFromat, "%s %s %s",
                STRING_RESOURCE_AMOUNT,
                amountTransactionWithSeparator,
                STRING_RESOURCE_RIALS);
    }
    int16_t result = userInterface_console_getDecimalNumericString_new(outputString, NULL, userInputMaximumLength, STRING_RESOURCE_ENTER_PIN_1, messageFromat, owner_getName(), true, true, false, 0, '\0', iTimeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %hd", result);
    return result;
}
//====================================================================================================================================================================================
int16_t userInterface_getAmountFromUser(uint8_t *thisAmountString, int64_t thisAmountStringTotalCapacity) {
    int16_t result = TY_ERR;
    if (!thisAmountString || thisAmountStringTotalCapacity <= 0) {
        return result;
    }
    memset(thisAmountString, 0, thisAmountStringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getAmountString(thisAmountString, thisAmountStringTotalCapacity - 1, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}
int16_t userInterface_getBillIdFromUser(uint8_t *thisBillIdString, int64_t thisBillIdStringTotalCapacity) {
    int16_t result = TY_ERR;
    if (!thisBillIdString || thisBillIdStringTotalCapacity <= 0) {
        return result;
    }
    memset(thisBillIdString, 0, thisBillIdStringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getBillIdString(thisBillIdString, thisBillIdStringTotalCapacity - 1, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}
int16_t userInterface_getPayIdFromUser(uint8_t *thisPayIdString, int64_t thisPayIdStringTotalCapacity) {
    int16_t result = TY_ERR;
    if (!thisPayIdString || thisPayIdStringTotalCapacity <= 0) {
        return result;
    }
    memset(thisPayIdString, 0, thisPayIdStringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getPayIdString(thisPayIdString, thisPayIdStringTotalCapacity - 1, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}
int16_t userInterface_getMobileNumberFromUser(uint8_t *thisMobileString, int64_t thisMobileStringTotalCapacity) {
    int16_t result = TY_ERR;
    if (!thisMobileString || thisMobileStringTotalCapacity <= 0) {
        return result;
    }
    memset(thisMobileString, 0, thisMobileStringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getMobileNumberString(thisMobileString, thisMobileStringTotalCapacity - 1, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}
int16_t userInterface_getPin1FromUser(uint8_t *thisPin1String, int64_t thisPin1StringTotalCapacity) {
    int16_t result = TY_ERR;
    if (!thisPin1String || thisPin1StringTotalCapacity <= 0) {
        return result;
    }
    memset(thisPin1String, 0, thisPin1StringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getPin1String(thisPin1String, thisPin1StringTotalCapacity - 1, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}
int16_t userInterface_getPin1FromUser_new(uint8_t *thisPin1String, int64_t thisPin1StringTotalCapacity, uint8_t *amount) {
    int16_t result = TY_ERR;
    if (!thisPin1String || thisPin1StringTotalCapacity <= 0) {
        return result;
    }
    memset(thisPin1String, 0, thisPin1StringTotalCapacity);
    DispMainTimeSet(true);
    if ((result = userInterface_console_getPin1String_new(thisPin1String, thisPin1StringTotalCapacity - 1, amount, timer_getTimeout(&userInterfaceTimer))) != TY_OK) {
        DispMainTimeSet(false);
        return result;
    }
    DispMainTimeSet(false);
    return result;
}

//====================================================================================================================================================================================
int16_t userInterface_transaction_setAmountTransaction(Transaction *thisTransaction) {
    int16_t sRC = TY_ERR;
    uint8_t amount[12 + 1] = {0};
    if ((sRC = userInterface_getAmountFromUser(amount, ARRAY_LENGTH(amount))) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd, amount: %s", sRC, amount);
        return sRC;
    }
    if (string_isEmpty(amount) || (atoi(amount) <= 0)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "string_isEmpty(amount) || (atoi(amount) <= 0)");
        return UI_INPUT_ENTER_NULL;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "amount: %s", amount);
    transaction_setAmountTransaction(thisTransaction, amount);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getAmountTransaction(thisTransaction): %s", transaction_getAmountTransaction(thisTransaction));
    sRC = TY_OK;
    return (sRC);
}
// main
int16_t userInterface_transaction_setCardData_1(Transaction *thisTransaction) {
    ResponseApdu responseApdu;
    CommandApdu commandApdu;
    MagneticCard magneticCard;
    if (userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
        if (string_isEmpty(magneticCard_getTrack2(&magneticCard))) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success but track 2 is empty");
            // MessageBox(systemLanguage_getString("ناموفق", "Unsuccessfull", "malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 2 TIMER_SECONDS);
            return TY_ERR;
        }
        strcpy(thisTransaction->track2, magneticCard_getTrack2(&magneticCard));
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success, thisTransaction->track2: %s", thisTransaction->track2);
        // MessageBox(systemLanguage_getString("موفق", "Successfull", "bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
        return TY_OK;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader not success");
    return TY_ERR;
}
int16_t userInterface_transaction_setCardData(Transaction *thisTransaction) {
    ResponseApdu responseApdu = {0};
    CommandApdu commandApdu = {0};
    MagneticCard magneticCard = {0};
    if (!userInterface_cardReader_transmit(&responseApdu, &commandApdu, &magneticCard)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader not success");
        return TY_ERR;
    }

    if (string_isEmpty(magneticCard_getTrack2(&magneticCard))) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success but track 2 is empty");
        // MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_NOKEY | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        MessageBox(STRING_RESOURCE_SWIPING_CARD_UNSUCCESSFULL, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        return TY_ERR;
    }
    strcpy(thisTransaction->track2, magneticCard_getTrack2(&magneticCard));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "card reader success, thisTransaction->track2: %s", thisTransaction->track2);
    // MessageBox(systemLanguage_getString("موفق", "Successfull", "bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
    return TY_OK;
}
int16_t userInterface_transaction_setPin1(Transaction *thisTransaction) {
    int16_t sRC = TY_ERR;
    uint8_t pin1[4 + 1] = {0};
    sRC = userInterface_getPin1FromUser(pin1, ARRAY_LENGTH(pin1));

    if (sRC != TY_OK || string_isEmpty(pin1)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        return sRC;
    }
    transaction_setEncryptedPin1(thisTransaction, pin1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getEncryptedPin1(thisTransaction): %s", transaction_getEncryptedPin1(thisTransaction));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    security_getPinBlock(thisTransaction->encryptedPin1, ARRAY_LENGTH(thisTransaction->encryptedPin1), thisTransaction->track2, ARRAY_LENGTH(thisTransaction->track2), '=', terminalConfig_security_getPinKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getEncryptedPin1(thisTransaction): %s", transaction_getEncryptedPin1(thisTransaction));
    sRC = TY_OK;

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    return sRC;
}
int16_t userInterface_transaction_setPin1_new(Transaction *thisTransaction) {
    int16_t sRC = TY_ERR;
    uint8_t pin1[TRANSACTION_LENGTH_OF_PIN_1 + 1] = {0};
    // // sRC = userInterface_getPin1FromUser(pin1, ARRAY_LENGTH(pin1));
    // sRC = userInterface_getPin1FromUser_new(pin1, ARRAY_LENGTH(pin1), thisTransaction->amountTransaction);
    uint8_t *amount = NULL;
    // switch (thisTransaction->cIsoMsgType) {
    //     case isoPurchaseFinancial:
    //     case isoBalanceInquiry:
    //     case isoBillFinancial:
    //         // amount = thisTransaction->amountTransaction;
    //         amount = transaction_getAmountTransaction(thisTransaction);
    //         break;
    //     case isoVoucherFinancial:
    //         amount = transaction_getVoucherAmount(thisTransaction);
    //         break;
    //     default:
    //         break;
    // }
    amount = transaction_getAmount(thisTransaction);
    sRC = userInterface_getPin1FromUser_new(pin1, ARRAY_LENGTH(pin1), amount);

    if (sRC != TY_OK || string_isEmpty(pin1)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        return sRC;
    }
    transaction_setEncryptedPin1(thisTransaction, pin1);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getEncryptedPin1(thisTransaction): %s", transaction_getEncryptedPin1(thisTransaction));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    security_getPinBlock(thisTransaction->encryptedPin1, ARRAY_LENGTH(thisTransaction->encryptedPin1), thisTransaction->track2, ARRAY_LENGTH(thisTransaction->track2), '=', terminalConfig_security_getPinKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getEncryptedPin1(thisTransaction): %s", transaction_getEncryptedPin1(thisTransaction));
    sRC = TY_OK;

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    return sRC;
}
int16_t userInterface_transaction_setBillId(Transaction *thisTransaction) {
    uint8_t billId[TRANSACTION_MAXIMUM_LENGTH_OF_BILL_ID + 1] = {0};
    int16_t sRC = userInterface_getBillIdFromUser(billId, ARRAY_LENGTH(billId));
    if (sRC != TY_OK || string_isEmpty(billId)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        return sRC;
    }

    transaction_setBillId(thisTransaction, billId);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getBillId(thisTransaction): %s", transaction_getBillId(thisTransaction));
    sRC = TY_OK;
    return sRC;
}
int16_t userInterface_transaction_setBillPayId(Transaction *thisTransaction) {
    uint8_t billPayId[TRANSACTION_MAXIMUM_LENGTH_OF_BILL_ID + 1] = {0};
    int16_t sRC = userInterface_getPayIdFromUser(billPayId, ARRAY_LENGTH(billPayId));
    if (sRC != TY_OK || string_isEmpty(billPayId)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        return sRC;
    }
    transaction_setBillPayId(thisTransaction, billPayId);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getBillPayId(thisTransaction): %s", transaction_getBillPayId(thisTransaction));
    sRC = TY_OK;
    return sRC;
}
int16_t userInterface_transaction_setTopupMobileNumber(Transaction *thisTransaction) {
    uint8_t topupMobilenumber[TRANSACTION_MAXIMUM_LENGTH_OF_TOPUP_MOBILE_NUMBER + 1] = {0};
    int16_t sRC = userInterface_getMobileNumberFromUser(topupMobilenumber, ARRAY_LENGTH(topupMobilenumber));
    if (sRC != TY_OK || string_isEmpty(topupMobilenumber)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
        return sRC;
    }
    transaction_setTopupMobileNumber(thisTransaction, topupMobilenumber);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction_getTopupMobileNumber(thisTransaction): %s", transaction_getTopupMobileNumber(thisTransaction));
    sRC = TY_OK;
    return sRC;
}
//====================================================================================================================================================================================
int16_t userInterface_transaction_do_1(int32_t transactionType, int timeout, unsigned long ulOpCode) {
    if (!userInterface_transaction_hasBeenSentLastTransaction(3, timeout)) {
        return TY_ERR;
    }
    //====================================================================================================================
    // MessageBox("UIOnlineTrade() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    if (!transaction_isValidTransactionType(transactionType)) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_ERR;
    }
    //====================================================================================================================
    // unsigned long TradeTime = 0;
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "timeout: %d, ulOpCode: %d", timeout, ulOpCode);
    if ((TT_CONSUMPTION != ulOpCode) && (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) && (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return TY_ERR;
    }
    //====================================================================================================================
    int16_t sRC = CupTradeInit(timeout, ulOpCode);
    if (sRC != TY_OK) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    Transaction transaction;
    transaction_init(&transaction, transactionType);
    //====================================================================================================================
    switch (transactionType) {
        case isoPurchaseFinancial:
            if ((sRC = userInterface_transaction_setAmountTransaction(&transaction)) != TY_OK) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "set amount failed");
                return sRC;
            }
            break;
        default:
            break;
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    // TRACE("Start card detect!!!\r\n");
    // MessageBox("Start card detect!!!", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    //====================================================================================================================

    // sRC = CupOpCardDeal(ulOpCode, false, iTimeout);
    // if (sRC != TY_OK) {
    //     return sRC;
    // }

    //====================================================================================================================
    switch (transactionType) {
        case isoPurchaseFinancial:
        case isoBalanceInquiry:
            if ((sRC = userInterface_transaction_setCardData(&transaction)) != TY_OK) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                return sRC;
            }
            break;
        default:
            break;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //====================================================================================================================
    switch (transactionType) {
        case isoPurchaseFinancial:
        case isoBalanceInquiry:
            if ((sRC = userInterface_transaction_setPin1(&transaction)) != TY_OK) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                return sRC;
            }
            break;
        default:
            break;
    }

    //====================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction is ready to send");
    sRC = (int16_t)userInterface_network_sendTransaction(&transaction,
                                                         // "248.89.147.24",
                                                         // 60345,
                                                         terminalConfig_netSetting_gprs_getIp(),
                                                         terminalConfig_netSetting_gprs_getPort(),
                                                         timeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    // if (sRC == TY_OK) {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
    //     reciept_print(&transaction, RECIEPT_OWNER_CUSTOMER);
    // } else {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    // }
    transaction_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "javad: ", &transaction);

    if (userInterface_transaction_checkResult(&transaction, timeout)) {
        sRC = TY_OK;
    } else {
        sRC = TY_ERR;
    }
    return sRC;
}

int16_t userInterface_transaction_isReady(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode) {
    if (!terminalConfig_security_getStatusOfGettingKey()) {
        MessageBox(systemLanguage_getString("پیکره بندی کامل انجام نشده است", "Uncompleted getting config", "Configuração de obtenção incompleta"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if (!userInterface_transaction_hasBeenSentLastTransaction(3, timeout)) {
        return TY_ERR;
    }
    //====================================================================================================================
    // MessageBox("UIOnlineTrade() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    if (!transaction_isValidTransactionType(transactionType)) {
        return TY_ERR;
    }
    //====================================================================================================================
    // unsigned long TradeTime = 0;
    if ((TT_CONSUMPTION != ulOpCode) && (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) && (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        return TY_ERR;
    }
    //====================================================================================================================
    int16_t sRC = TY_ERR;
    if ((sRC = CupTradeInit(timeout, ulOpCode)) != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    if (transaction_init(thisTransaction, transactionType) == NULL) {
        return TY_ERR;
    }
    //====================================================================================================================
    return TY_OK;
}
int16_t userInterface_transaction_isReadyWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    if (!terminalConfig_security_getStatusOfGettingKey()) {
        MessageBox(STRING_RESOURCE_CONFIGRATION_HAS_NOT_BEEN_COMPLETED, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if (!userInterface_transaction_hasBeenSentLastTransaction(3, timeout)) {
        return TY_ERR;
    }
    //====================================================================================================================
    // MessageBox("UIOnlineTrade() function", MB_ANYKEY| MB_CENTER| MB_YESNO, 15000)
    if (!transaction_isValidTransactionType(transactionType)) {
        return TY_ERR;
    }
    //====================================================================================================================
    // unsigned long TradeTime = 0;
    if ((TT_CONSUMPTION != ulOpCode) && (TT_ZH_CONTACT_CONSUMPTION != ulOpCode) && (TT_ZH_NFC_CONTACT_CONSUMPTION != ulOpCode)) {
        return TY_ERR;
    }
    //====================================================================================================================
    int16_t sRC = TY_ERR;
    if ((sRC = CupTradeInit(timeout, ulOpCode)) != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    if (transaction_initWithAmountAndTrack2(thisTransaction, transactionType, amount, track2) == NULL) {
        return TY_ERR;
    }
    //====================================================================================================================
    return TY_OK;
}
int16_t userInterface_transaction_initForPurchase(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setAmountTransaction(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "set amount failed");
        return sRC;
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(eventManagement_magneticCard_getTrack2())) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        strcpy(thisTransaction->track2, eventManagement_magneticCard_getTrack2());
        eventManagement_magneticCard_resetTrack2();

    } else {
        eventManagement_magneticCard_resetTrack2();
        if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            return sRC;
        }
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
int16_t userInterface_transaction_initForPurchaseWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    if (string_hasContent(amount)) {
        transaction_setAmountTransaction(thisTransaction, amount);
    } else {
        if ((sRC = userInterface_transaction_setAmountTransaction(thisTransaction)) != TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "set amount failed");
            return sRC;
        }
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        strcpy(thisTransaction->track2, track2);
        eventManagement_magneticCard_resetTrack2();
    } else {
        eventManagement_magneticCard_resetTrack2();
        if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            return sRC;
        }
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
int16_t userInterface_transaction_initForBalanceInquiery(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
int16_t userInterface_transaction_initForBalanceInquieryWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        strcpy(thisTransaction->track2, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}

int16_t userInterface_transaction_initForBill(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setBillId(thisTransaction)) != TY_OK) {
        return sRC;
    }
    if (!transaction_checkBillId(thisTransaction)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "bill chack id is false");

        MessageBox(STRING_RESOURCE_INCORRECT_BILL_ID, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setBillPayId(thisTransaction)) != TY_OK) {
        return sRC;
    }
    if (!transaction_checkBillPayId(thisTransaction)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "bill chack id is false");
        MessageBox(STRING_RESOURCE_INCORRECT_BILL_PAY_ID, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if (!transaction_calculateBillAmountFromPayId(thisTransaction)) {
        return TY_ERR;
    }
    // if ((sRC = userInterface_transaction_setAmountTransaction(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "set amount failed");
    //     return sRC;
    // }

    //====================================================================================================================
    uint8_t *p = NULL;
    if (p = transaction_getBillName(thisTransaction)) {
        MessageBox(p, MB_ICONINFORMATION | MB_COLOR_BLUE | MB_CENTER, 2 TIMER_SECONDS);
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
bool userInterface_transaction_confirmBillAmount(Transaction *thisTransaction, int32_t timeout) {
    uint8_t string[200] = {0};
    strcpy(string, transaction_getBillName(thisTransaction));
    strcat(string, ":");
    strcat(string, " ");
    uint8_t outputAmountWithoutZeroes[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    transaction_getAmountWithoutLeftZeroes(outputAmountWithoutZeroes, ARRAY_LENGTH(outputAmountWithoutZeroes), transaction_getAmountTransaction(thisTransaction));
    strcat(string, outputAmountWithoutZeroes);
    strcat(string, " ");
    strcat(string, STRING_RESOURCE_RIALS);
    bool result = (MessageBox(string, MB_ICONINFORMATION | MB_COLOR_BLUE | MB_CENTER | MB_YESNO, timeout) == TY_OK);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
}
int16_t userInterface_transaction_initForBillWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setBillId(thisTransaction)) != TY_OK) {
        return sRC;
    }
    if (!transaction_checkBillId(thisTransaction)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "bill chack id is false");
        MessageBox(STRING_RESOURCE_INCORRECT_BILL_ID, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setBillPayId(thisTransaction)) != TY_OK) {
        return sRC;
    }
    if (!transaction_checkBillPayId(thisTransaction)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "bill chack id is false");
        MessageBox(STRING_RESOURCE_INCORRECT_BILL_PAY_ID, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
        return TY_ERR;
    }
    //====================================================================================================================
    if (!transaction_calculateBillAmountFromPayId(thisTransaction)) {
        return TY_ERR;
    }
    // if ((sRC = userInterface_transaction_setAmountTransaction(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "set amount failed");
    //     return sRC;
    // }

    //====================================================================================================================
    if (!userInterface_transaction_confirmBillAmount(thisTransaction, timeout)) {
        return TY_ERR;
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        transaction_setTrack2(thisTransaction, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
//===============================================================================================================================================================================================
int16_t menu_selectChargeOperator(int32_t timeout) {
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    Menu menu[] = {
        MENU_INIT(STRING_RESOURCE_MCI, NULL, timeout),
        MENU_INIT(STRING_RESOURCE_MTN, NULL, timeout),
        MENU_INIT(STRING_RESOURCE_RIGHTEL, NULL, timeout),
    };
    return UICreatSubMenu(timeout, STRING_RESOURCE_SELECTING_OPERATOR, (STMenu *)&menu, ARRAY_LENGTH(menu));
}
bool userInterface_transaction_getChargeOperator(uint8_t *outputOperator, size_t outputOperatorTotalCapacity, int32_t timeout) {
    bool result = false;
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    if (!outputOperator || (((int64_t)outputOperatorTotalCapacity - 1) < TRANSACTION_MAXIMUM_LENGTH_OF_OPERATOR)) {
        return result;
    }
    memset(outputOperator, 0, outputOperatorTotalCapacity);
    result = true;
    switch (menu_selectChargeOperator(timeout)) {
        case 0:
            strcpy(outputOperator, TRANSACTION_OPERATOR_MCI);
            break;
        case 1:
            strcpy(outputOperator, TRANSACTION_OPERATOR_MTN);
            break;
        case 2:
            strcpy(outputOperator, TRANSACTION_OPERATOR_RIGHTEL);
            break;
        default:
            result = false;
            break;
    }
    return result;
}
//===============================================================================================================================================================================================

//=================================================================================================================================
int16_t menu_selectVoucherChargeAmount(uint8_t *stringArray[], size_t stringArrayLength, int32_t timeout) {
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    Menu menu[20] = {0};
    menuArray_reset(menu, ARRAY_LENGTH(menu));
    size_t menuLength = stringArrayLength;
    for (size_t i = 0; i < stringArrayLength; i++) {
        menu_menu(&menu[i], stringArray[i], NULL, timeout);
    }
    return UICreatSubMenu(timeout, STRING_RESOURCE_SELECTING_AMOUNT, menu, menuLength);
}
bool userInterface_transaction_getVoucherChargeAmount(uint8_t *outputAmount, size_t outputAmountTotalCapacity, uint8_t *stringArray[], size_t stringArrayLength, uint8_t *numericStringArray[], size_t numericSringArrayLength, int32_t timeout) {
    bool result = false;
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    if (!outputAmount || (((int64_t)outputAmountTotalCapacity - 1) < TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return result;
    }
    uint8_t *p = NULL;
    int16_t index = menu_selectVoucherChargeAmount(stringArray, stringArrayLength, timeout);
    if (0 <= index && index < stringArrayLength) {
        p = numericStringArray[index];
    }
    if (string_hasContent(p)) {
        memset(outputAmount, 0, outputAmountTotalCapacity);
        strcpy(outputAmount, p);
        result = true;
    }
    return result;
}
bool userInterface_transaction_selectVoucherChargeAmount(Transaction *thisTransaction, int32_t timeout) {
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    bool result = false;
    uint8_t *stringArray[] = {
        STRING_RESOURCE_0_010_000_RIALS,
        STRING_RESOURCE_0_020_000_RIALS,
        STRING_RESOURCE_0_050_000_RIALS,
        STRING_RESOURCE_0_100_000_RIALS,
        STRING_RESOURCE_0_200_000_RIALS,
        STRING_RESOURCE_0_500_000_RIALS,
        STRING_RESOURCE_1_000_000_RIALS,
    };
    uint8_t *numericStringArray[] = {
        STRING_RESOURCE_0_010_000,
        STRING_RESOURCE_0_020_000,
        STRING_RESOURCE_0_050_000,
        STRING_RESOURCE_0_100_000,
        STRING_RESOURCE_0_200_000,
        STRING_RESOURCE_0_500_000,
        STRING_RESOURCE_1_000_000,
    };
    size_t fromIndex = 0;
    uint8_t chargeAmount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    if (transaction_isVoucherOperatorMci(thisTransaction)) {
        fromIndex = 2;
        uint8_t **mciStringArray = stringArray + fromIndex;
        size_t mciStringArrayLength = 3;  // ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **mciNumericStringArray = numericStringArray + fromIndex;
        size_t mciNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getVoucherChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), mciStringArray, mciStringArrayLength, mciNumericStringArray, mciNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else if (transaction_isVoucherOperatorMtn(thisTransaction)) {
        fromIndex = 3;
        uint8_t **mtnStringArray = stringArray + fromIndex;
        size_t mtnStringArrayLength = ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **mtnNumericStringArray = numericStringArray + fromIndex;
        size_t mtnNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getVoucherChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), mtnStringArray, mtnStringArrayLength, mtnNumericStringArray, mtnNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else if (transaction_isVoucherOperatorRightel(thisTransaction)) {
        fromIndex = 1;
        uint8_t **rightelStringArray = stringArray + fromIndex;
        size_t rightelStringArrayLength = 5;  // ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **rightelNumericStringArray = numericStringArray + fromIndex;
        size_t rightelNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getVoucherChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), rightelStringArray, rightelStringArrayLength, rightelNumericStringArray, rightelNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else {
        return result;
    }
    result = true;
    transaction_setVoucherAmount(thisTransaction, chargeAmount);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "chargeAmount: %s", transaction_getVoucherAmount(thisTransaction));
    return result;
}
//===============================================================================================================================================================================================
int16_t userInterface_transaction_initForVoucherWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    uint8_t operator[TRANSACTION_MAXIMUM_LENGTH_OF_OPERATOR + 1] = { 0 };
    if (!userInterface_transaction_getChargeOperator(operator, ARRAY_LENGTH(operator), timeout) || !string_hasContent(operator)) {
        return sRC;
    }
    transaction_setVoucherOperator(thisTransaction, operator);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "operator: %s", transaction_getVoucherOperator(thisTransaction));
    //====================================================================================================================
    if (!userInterface_transaction_selectVoucherChargeAmount(thisTransaction, timeout)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        transaction_setTrack2(thisTransaction, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
//===============================================================================================================================================================================================

//=======================================================================================================================================================================================================================
int16_t menu_selectTopupChargeAmount(uint8_t *stringArray[], size_t stringArrayLength, int32_t timeout) {
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    Menu menu[20] = {0};
    menuArray_reset(menu, ARRAY_LENGTH(menu));
    size_t menuLength = stringArrayLength;
    for (size_t i = 0; i < stringArrayLength; i++) {
        menu_menu(&menu[i], stringArray[i], NULL, timeout);
    }
    return UICreatSubMenu(timeout, STRING_RESOURCE_SELECTING_AMOUNT, menu, menuLength);
}
bool userInterface_transaction_getTopupChargeAmount(uint8_t *outputAmount, size_t outputAmountTotalCapacity, uint8_t *stringArray[], size_t stringArrayLength, uint8_t *numericStringArray[], size_t numericSringArrayLength, int32_t timeout) {
    bool result = false;
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    if (!outputAmount || (((int64_t)outputAmountTotalCapacity - 1) < TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return result;
    }
    uint8_t *p = NULL;
    int16_t index = menu_selectTopupChargeAmount(stringArray, stringArrayLength, timeout);
    if (0 <= index && index < stringArrayLength) {
        p = numericStringArray[index];
    }
    if (string_hasContent(p)) {
        memset(outputAmount, 0, outputAmountTotalCapacity);
        strcpy(outputAmount, p);
        result = true;
    }
    return result;
}
bool userInterface_transaction_selectTopupChargeAmount(Transaction *thisTransaction, int32_t timeout) {
    timeout = OPERATOR_TERNARY_CONDITIONAL(timeout <= 0, TIMER_TIMEOUT_DEFAULT, timeout);
    bool result = false;
    uint8_t *stringArray[] = {
        STRING_RESOURCE_0_010_000_RIALS,
        STRING_RESOURCE_0_020_000_RIALS,
        STRING_RESOURCE_0_050_000_RIALS,
        STRING_RESOURCE_0_100_000_RIALS,
        STRING_RESOURCE_0_200_000_RIALS,
        STRING_RESOURCE_0_500_000_RIALS,
        STRING_RESOURCE_1_000_000_RIALS,
    };
    uint8_t *numericStringArray[] = {
        STRING_RESOURCE_0_010_000,
        STRING_RESOURCE_0_020_000,
        STRING_RESOURCE_0_050_000,
        STRING_RESOURCE_0_100_000,
        STRING_RESOURCE_0_200_000,
        STRING_RESOURCE_0_500_000,
        STRING_RESOURCE_1_000_000,
    };
    size_t fromIndex = 3;
    uint8_t chargeAmount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
    if (transaction_isTopupOperatorMci(thisTransaction)) {
        // fromIndex = 2;
        uint8_t **mciStringArray = stringArray + fromIndex;
        size_t mciStringArrayLength = ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **mciNumericStringArray = numericStringArray + fromIndex;
        size_t mciNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getTopupChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), mciStringArray, mciStringArrayLength, mciNumericStringArray, mciNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else if (transaction_isTopupOperatorMtn(thisTransaction)) {
        // fromIndex = 3;
        uint8_t **mtnStringArray = stringArray + fromIndex;
        size_t mtnStringArrayLength = ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **mtnNumericStringArray = numericStringArray + fromIndex;
        size_t mtnNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getTopupChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), mtnStringArray, mtnStringArrayLength, mtnNumericStringArray, mtnNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else if (transaction_isTopupOperatorRightel(thisTransaction)) {
        // fromIndex = 1;
        uint8_t **rightelStringArray = stringArray + fromIndex;
        size_t rightelStringArrayLength = ARRAY_LENGTH(stringArray) - fromIndex;
        uint8_t **rightelNumericStringArray = numericStringArray + fromIndex;
        size_t rightelNumericStringArrayLength = ARRAY_LENGTH(numericStringArray) - fromIndex;
        if (!userInterface_transaction_getTopupChargeAmount(chargeAmount, ARRAY_LENGTH(chargeAmount), rightelStringArray, rightelStringArrayLength, rightelNumericStringArray, rightelNumericStringArrayLength, timeout) || !string_hasContent(chargeAmount)) {
            return result;
        }
    } else {
        return result;
    }
    result = true;
    transaction_setTopupAmount(thisTransaction, chargeAmount);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "chargeAmount: %s", transaction_getTopupAmount(thisTransaction));
    return result;
}

//=======================================================================================================================================================================================================================

int16_t userInterface_transaction_initForTopupWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    uint8_t operator[TRANSACTION_MAXIMUM_LENGTH_OF_OPERATOR + 1] = { 0 };
    if (!userInterface_transaction_getChargeOperator(operator, ARRAY_LENGTH(operator), timeout) || !string_hasContent(operator)) {
        return sRC;
    }
    transaction_setTopupOperator(thisTransaction, operator);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "operator: %s", transaction_getTopupOperator(thisTransaction));
    //====================================================================================================================
    if (!userInterface_transaction_selectTopupChargeAmount(thisTransaction, timeout)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    if ((sRC = userInterface_transaction_setTopupMobileNumber(thisTransaction)) != TY_OK) {
        return sRC;
    }
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        transaction_setTrack2(thisTransaction, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
//====================================================================================================================================================================================

int16_t userInterface_transaction_initForThe10LastTransactionsWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        strcpy(thisTransaction->track2, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
//====================================================================================================================================================================================

int16_t userInterface_transaction_initForPinConfirmationWithAmountAndTrack2(Transaction *thisTransaction, int8_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    DeviceSleepEnDisableSet(false);
    //====================================================================================================================
    if (string_hasContent(track2)) {
        strcpy(thisTransaction->track2, track2);
        eventManagement_magneticCard_resetTrack2();
    } else if ((sRC = userInterface_transaction_setCardData(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    // if ((sRC = userInterface_transaction_setPin1(thisTransaction)) != TY_OK) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    //     return sRC;
    // }
    if ((sRC = userInterface_transaction_setPin1_new(thisTransaction)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    sRC = TY_OK;
    return sRC;
}
//====================================================================================================================================================================================

int16_t userInterface_transaction_do(int32_t transactionType, int32_t timeout, unsigned long ulOpCode) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    Transaction transaction = {0};
    //====================================================================================================================
    if ((sRC = userInterface_transaction_isReady(&transaction, transactionType, timeout, ulOpCode)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");

        return sRC;
    }
    //====================================================================================================================
    switch (transactionType) {
        case isoPurchaseFinancial:
            sRC = userInterface_transaction_initForPurchase(&transaction, transactionType, timeout, ulOpCode);
            break;
        case isoBalanceInquiry:
            sRC = userInterface_transaction_initForBalanceInquiery(&transaction, transactionType, timeout, ulOpCode);
            break;
        case isoBillFinancial:
            sRC = userInterface_transaction_initForBill(&transaction, transactionType, timeout, ulOpCode);
            break;
        default:
            sRC = TY_ERR;
            break;
    }
    if (sRC != TY_OK) {
        return sRC;
    }

    //====================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction is ready to send");
    sRC = (int16_t)userInterface_network_sendTransaction(&transaction,
                                                         //  "248.89.147.24",
                                                         //  60345,
                                                         terminalConfig_netSetting_gprs_getIp(),
                                                         terminalConfig_netSetting_gprs_getPort(),
                                                         timeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    // if (sRC == TY_OK) {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 1 TIMER_SECONDS);
    //     reciept_print(&transaction, RECIEPT_OWNER_CUSTOMER);
    // } else {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    // }
    transaction_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "javad: ", &transaction);

    if (userInterface_transaction_checkResult(&transaction, timeout)) {
        sRC = TY_OK;
    } else {
        sRC = TY_ERR;
    }
    return sRC;
}

int16_t userInterface_transaction_doWithAmountAndTrack2(int32_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2) {
    int16_t sRC = TY_ERR;
    //====================================================================================================================
    Transaction transaction = {0};
    //====================================================================================================================
    if ((sRC = userInterface_transaction_isReadyWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2)) != TY_OK) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
        return sRC;
    }
    //====================================================================================================================
    switch (transactionType) {
        case isoPurchaseFinancial:
            // sRC = userInterface_transaction_initForPurchase(&transaction, transactionType, timeout, ulOpCode);
            sRC = userInterface_transaction_initForPurchaseWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoBalanceInquiry:
            // sRC = userInterface_transaction_initForBalanceInquiery(&transaction, transactionType, timeout, ulOpCode);
            sRC = userInterface_transaction_initForBalanceInquieryWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoBillFinancial:
            // sRC = userInterface_transaction_initForBill(&transaction, transactionType, timeout, ulOpCode);
            sRC = userInterface_transaction_initForBillWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoVoucherFinancial:
            sRC = userInterface_transaction_initForVoucherWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoTopupFinancial:
            sRC = userInterface_transaction_initForTopupWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoThe10LastTransactions:
            sRC = userInterface_transaction_initForThe10LastTransactionsWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        case isoPinConfirmation:
            sRC = userInterface_transaction_initForPinConfirmationWithAmountAndTrack2(&transaction, transactionType, timeout, ulOpCode, amount, track2);
            break;
        default:
            sRC = TY_ERR;
            break;
    }
    if (sRC != TY_OK) {
        return sRC;
    }

    //====================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "transaction is ready to send");
    sRC = (int16_t)userInterface_network_sendTransaction(&transaction,
                                                         //  "248.89.147.24",
                                                         //  60345,
                                                         terminalConfig_netSetting_gprs_getIp(),
                                                         terminalConfig_netSetting_gprs_getPort(),
                                                         timeout);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "sRC: %hd", sRC);
    // if (sRC == TY_OK) {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 1 TIMER_SECONDS);
    //     reciept_print(&transaction, RECIEPT_OWNER_CUSTOMER);
    // } else {
    //     MessageBox(STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
    // }
    transaction_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "transaction: ", &transaction);

    if (userInterface_transaction_checkResult(&transaction, timeout)) {
        sRC = TY_OK;
    } else {
        sRC = TY_ERR;
    }
    return sRC;
}

//====================================================================================================================================================================================
/*
mac, pin, data


45
46
26DAE53A0ACC025444E1A40884433AAF
,KCV:
0C8773D7FDCB74F4BDFB302BBFCA499E

46
46
F41FF7AFC24F7741E9D0D36A36FA3C97
,KCV:
9158068F44BAE14C67C28EEB0509F90D

47
46
D286CCE7C8D13188C080427508D5A491
,KCV:
9C34F424CD9F83CE8A7EA9B4BF9E1E31
*/
void userinterface_ped_injectKey_testInjectingMasterKey() {
    cryptoTest_ped_masterKey_inject();
}
void userinterface_ped_injectKey_testInjectingMacKey(uint8_t macKeyIndexInPed, uint8_t *encryptedMacKeyHexString, bool savingPlainKeyStatus, uint8_t *keyCheckValueHexString) {
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "terminalConfig_security_getMasterKey(): %s", terminalConfig_security_getMasterKey());
    int32_t resultOfInjectingMacKey;
    //=========================================================================================================================================================================
    uint8_t keyCheckValueByteArray[16] = {0};
    size_t keyCheckValueByteArrayLength = 0;
    if (string_hasContent(keyCheckValueHexString)) {
        keyCheckValueByteArrayLength = string_convertHexStringToUint8Array(keyCheckValueByteArray, ARRAY_LENGTH(keyCheckValueByteArray), keyCheckValueHexString);
        debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "keyCheckValueByteArray:", keyCheckValueByteArray, keyCheckValueByteArrayLength);
    }
    //=========================================================================================================================================================================
    if (savingPlainKeyStatus) {
        uint8_t decryptedMacKeyHexString[32 + 1] = {0};
        tripleDes_decrypteHexString(decryptedMacKeyHexString, ARRAY_LENGTH(decryptedMacKeyHexString), encryptedMacKeyHexString, terminalConfig_security_getMasterKey());
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedMacKeyHexString: %s", decryptedMacKeyHexString);
        uint8_t decryptedMacKeyByteArray[16] = {0};
        size_t decryptedMacKeyByteArrayLength = string_convertHexStringToUint8Array(decryptedMacKeyByteArray, ARRAY_LENGTH(decryptedMacKeyByteArray), decryptedMacKeyHexString);
        debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedMacKeyByteArray:", decryptedMacKeyByteArray, decryptedMacKeyByteArrayLength);
        if (keyCheckValueByteArrayLength > 0) {
            resultOfInjectingMacKey = ped_injectKey(macKeyIndexInPed, decryptedMacKeyByteArray, decryptedMacKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, keyCheckValueByteArray, keyCheckValueByteArrayLength);
        } else {
            resultOfInjectingMacKey = ped_injectKey(macKeyIndexInPed, decryptedMacKeyByteArray, decryptedMacKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
        }
    } else {
        uint8_t encryptedMacKeyByteArray[16] = {0};
        size_t encryptedMacKeyByteArrayLength = string_convertHexStringToUint8Array(encryptedMacKeyByteArray, ARRAY_LENGTH(encryptedMacKeyByteArray), encryptedMacKeyHexString);
        debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "encryptedMacKeyByteArray:", encryptedMacKeyByteArray, encryptedMacKeyByteArrayLength);
        if (keyCheckValueByteArrayLength > 0) {
            resultOfInjectingMacKey = ped_injectKey(macKeyIndexInPed, encryptedMacKeyByteArray, encryptedMacKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, keyCheckValueByteArray, keyCheckValueByteArrayLength);
        } else {
            resultOfInjectingMacKey = ped_injectKey(macKeyIndexInPed, encryptedMacKeyByteArray, encryptedMacKeyByteArrayLength, PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
        }
    }
    if (resultOfInjectingMacKey == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید مک موفق", "Successful mac key injection", "Injeção de chave Mac bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 3 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید مک ناموفق", "Unsuccessful mac key injection", "injeção de chave mac malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "resultOfInjectingMacKey: %d", resultOfInjectingMacKey);
    }
}

void userinterface_ped_injectKey_testInjectingPinKey() {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "terminalConfig_security_getMasterKey(): %s", terminalConfig_security_getMasterKey());
    uint8_t encryptedPinKeyHexString[32 + 1] = {0};
    strncpy(encryptedPinKeyHexString, "F41FF7AFC24F7741E9D0D36A36FA3C97", string_length("F41FF7AFC24F7741E9D0D36A36FA3C97"));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "encryptedPinKeyHexString: %s", encryptedPinKeyHexString);
    uint8_t decryptedPinKeyHexString[32 + 1] = {0};

    tripleDes_decrypteHexString(decryptedPinKeyHexString, ARRAY_LENGTH(decryptedPinKeyHexString), encryptedPinKeyHexString, terminalConfig_security_getMasterKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedPinKeyHexString: %s", decryptedPinKeyHexString);
    uint8_t decryptedPinKeyByteArray[16] = {0};
    string_convertHexStringToUint8Array(decryptedPinKeyByteArray, ARRAY_LENGTH(decryptedPinKeyByteArray), decryptedPinKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedPinKeyByteArray:", decryptedPinKeyByteArray, ARRAY_LENGTH(decryptedPinKeyByteArray));
    int32_t resultOfInjecting = ped_injectKey(PED_INDEX_OF_TPK_TERMINAL_PIN_KEY, decryptedPinKeyByteArray, ARRAY_LENGTH(decryptedPinKeyByteArray), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjecting == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید پین موفق", "Successful Pin key injection", "Injeção de chave Pin bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید پین ناموفق", "Unsuccessful Pin key injection", "injeção de chave Pin malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 2 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "resultOfInjecting: %d", resultOfInjecting);
    }
}
void userinterface_ped_injectKey_testInjectingDataKey() {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "terminalConfig_security_getMasterKey(): %s", terminalConfig_security_getMasterKey());
    uint8_t encryptedDataKeyHexString[32 + 1] = {0};
    strncpy(encryptedDataKeyHexString, "D286CCE7C8D13188C080427508D5A491", string_length("D286CCE7C8D13188C080427508D5A491"));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "encryptedDataKeyHexString: %s", encryptedDataKeyHexString);

    uint8_t decryptedDataKeyHexString[32 + 1] = {0};
    tripleDes_decrypteHexString(decryptedDataKeyHexString, ARRAY_LENGTH(decryptedDataKeyHexString), encryptedDataKeyHexString, terminalConfig_security_getMasterKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedDataKeyHexString: %s", decryptedDataKeyHexString);
    uint8_t decryptedDataKeyByteArray[16] = {0};
    string_convertHexStringToUint8Array(decryptedDataKeyByteArray, ARRAY_LENGTH(decryptedDataKeyByteArray), decryptedDataKeyHexString);
    debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "decryptedDataKeyByteArray:", decryptedDataKeyByteArray, ARRAY_LENGTH(decryptedDataKeyByteArray));
    int32_t resultOfInjecting = ped_injectKey(PED_INDEX_OF_TDK_TERMINAL_DATA_KEY, decryptedDataKeyByteArray, ARRAY_LENGTH(decryptedDataKeyByteArray), PED_INDEX_OF_TERMINAL_MASTER_KEY, NULL, 0);
    if (resultOfInjecting == TY_OK) {
        MessageBox(systemLanguage_getString("تزریق کلید دیتا موفق", "Successful Data key injection", "Injeção de chave Data bem-sucedida"), MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
    } else {
        MessageBox(systemLanguage_getString("تزریق کلید دیتا ناموفق", "Unsuccessful Data key injection", "injeção de chave Data malsucedida"), MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 2 TIMER_SECONDS);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_MENU_VALUE, "resultOfInjecting: %d", resultOfInjecting);
    }
}
//==============================================================================================================================================================================
bool userInterface_lcd_showPaperHasRanOutOfAndGetApprovalByUser(int32_t timeout) {
    return reciept_showPaperHasRanOutOfAndGetApprovalByUser(timeout);
}
void userInterface_lcd_clearRectangle(Coordinate *coordinate, uint16_t width, uint16_t height) {
    UIClearRect(coordinate->xCoordinate, coordinate->yCoordinate, width, width);
}
void userinterface_lcd_clearExceptMenuBar() {
    Coordinate coordinate;
    userInterface_lcd_clearRectangle(coordinate_coordinate(&coordinate, 0, 1), LCD_MAX_SEG, MAX_COM_LINES - 1);
}
void userInterface_lcd_showText(uint8_t alignMode, uint16_t lineNumber, uint8_t displayMode, uint8_t *string) {
    // UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
    // UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, string);

    // userInterface_lcd_clearRectangle(coordinate, LCD_MAX_SEG, MAX_COM_LINES);
    userinterface_lcd_clearExceptMenuBar();
    // userInterface_lcd_clearRectangle(coordinate, LCD_MAX_SEG, MAX_COM_LINES - 1);
    UITextAlign(alignMode, LCD_LINE_NUMBER(lineNumber), displayMode, string);
}
void userInterface_lcd_showText_demo(int32_t timeout) {
    for (size_t i = 0; i < LCD_MAXIMUM_LINE_NUMBERS; i++) {
        userInterface_lcd_showText(ALIGN_L, i, DISP_MODE_NORMAL, STRING_RESOURCE_DISPLAYING);
        timer_createDelay(timeout);
    }
}
//==============================================================================================================================================================================
TODOVAR(complete this function)
bool userInterface_transaction_sendVerify(Transaction *inputFinancialTransaction, int64_t timeout) {
    timeout = (timeout <= 0) ? NET_MAX_INIT_TIME : timeout;
    bool result = false;
    Transaction verify = {0};
    if (result = transaction_convertFinancialToVerify(inputFinancialTransaction, &verify)) {
        if (TY_OK == userInterface_network_sendTransaction(&verify, terminalConfig_netSetting_gprs_getIp(), terminalConfig_netSetting_gprs_getPort(), timeout)) {
            if (transaction_isOk(&verify)) {
                result = true;
            }
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
}
TODOVAR(complete this function)
bool userInterface_transaction_sendReversal(Transaction *inputFinancialTransaction, int64_t timeout) {
    timeout = (timeout <= 0) ? NET_MAX_INIT_TIME : timeout;
    bool result = false;
    Transaction reversal = {0};
    if (result = transaction_convertFinancialToReversal(inputFinancialTransaction, &reversal)) {
        if (TY_OK == userInterface_network_sendTransaction(&reversal, terminalConfig_netSetting_gprs_getIp(), terminalConfig_netSetting_gprs_getPort(), timeout)) {
            if (transaction_isOk(&reversal)) {
                result = true;
            }
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
}

TODOVAR(complete this function)
bool userInterface_transaction_sendLastTransaction(int64_t timeout) {
    bool result = false;
    Transaction lastTransaction;
    transaction_reset(&lastTransaction);
    if (result = transaction_readLastTransaction(&lastTransaction)) {
        //==================================================================================
        switch (lastTransaction.responseCode) {
            case 0:
                // case 8:
                // case 16:
                TODOVAR(write a message box, with message "sending verify ...")
                if (result = userInterface_transaction_sendVerify(&lastTransaction, timeout)) {
                    transaction_deleteLastTransaction();
                    TODOVAR(show successfull sending verify)
                    result = true;
                } else {
                    TODOVAR(show not successfull sending verify)
                    if (transaction_hasBeenPassedMoreThanOneDay(&lastTransaction)) {
                        transaction_deleteLastTransaction();
                        TODOVAR(must be checkd this below line is it true or not )
                        result = true;
                    }
                }
                return result;
                // break;
            default:
                break;
        }
        //==================================================================================
        switch (transaction_isFinancial(&lastTransaction)) {
            case true:
                TODOVAR(write a message box, with message "sending reversal ...")
                if (result = userInterface_transaction_sendReversal(&lastTransaction, timeout)) {
                    transaction_deleteLastTransaction();
                    TODOVAR(show successfull sending reversal)
                    result = true;
                } else {
                    TODOVAR(show not successfull sending reversal)
                    if (transaction_hasBeenPassedMoreThanOneDay(&lastTransaction)) {
                        transaction_deleteLastTransaction();
                        TODOVAR(must be checkd this below line is it true or not )
                        result = true;
                    }
                }
                return result;
                // break;

            case false:
                break;
        }
        //==================================================================================
        // result = true;
        // transaction_deleteLastTransaction();
        //==================================================================================
    } else {
        transaction_deleteLastTransaction();
        result = true;
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
}

TODOVAR(complete this function)
bool userInterface_transaction_hasBeenSentLastTransaction(int32_t tryCount, int64_t timeout) {
    bool result = true;
    if (transaction_isExistLastTransaction()) {
        result = false;
        tryCount = (tryCount <= 0) ? (3) : (tryCount);
        for (size_t i = 0; i < tryCount; i++) {
            if (result = userInterface_transaction_sendLastTransaction(timeout)) {
                transaction_deleteLastTransaction();
                result = true;
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                break;
            }
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
    return result;
}
//==============================================================================================================================================================================
void userinterface_transaction_showReponseCodeMessage(Transaction *thisTransaction, int64_t timeout) {
    if (!thisTransaction) {
        return;
    }

    switch (transaction_isOk(thisTransaction)) {
        case true:
            MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 1 TIMER_SECONDS);
            break;

        case false:
            if (thisTransaction->communicationError != TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL) {
                TODOVAR(must be defined)
                // define a function with userinterface_transaction_showCommunicationError()
                MessageBox(STRING_RESOURCE_COMMUNICATION_ERROR, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            } else {
                TODOVAR(must be defined)
                // define a function with userinterface_transaction_showResponseCode()
                uint8_t string[100] = {0};
                strcpy(string, STRING_RESOURCE_ERROR_CODE_WITH_QUOTATION_MARKS);
                uint8_t responseCodeString[10] = {0};
                sprintf(responseCodeString, "%02d", thisTransaction->responseCode);
                strcat(string, responseCodeString);

                MessageBox(string, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
            }
            break;
    }
}
//==============================================================================================================================================================================
bool userInterface_transaction_showResult(Transaction *thisTransaction, int32_t successfullDelayTime, int32_t unsuccessfullDelayTime) {
    uint8_t string[150 + 1] = {0};
    uint8_t string2[150 + 1] = {0};
    uint32_t uiType;
    int32_t timeDelay;
    bool result = transaction_isOk(thisTransaction);
    switch (result) {
        case true:
            strcpy(string, STRING_RESOURCE_TRANSACTION_SUCCESSFULL);
            uiType = MB_OK | MB_CENTER | MB_COLOR_GREEN;
            timeDelay = OPERATOR_TERNARY_CONDITIONAL(successfullDelayTime <= 0, 2 TIMER_SECONDS, successfullDelayTime);
            break;
        case false:
            transaction_getStringOfError(thisTransaction, string, ARRAY_LENGTH(string), string2, ARRAY_LENGTH(string2));
            uiType = MB_ICONERROR | MB_CENTER | MB_COLOR_RED;
            timeDelay = OPERATOR_TERNARY_CONDITIONAL(unsuccessfullDelayTime <= 0, 3 TIMER_SECONDS, unsuccessfullDelayTime);
            break;
    }
    MessageBox(string, uiType, timeDelay);
    if (string_hasContent(string2)) {
        userInterface_lcd_showMessage(5, string2);  // must be before message box because of delay time
        timer_createDelay(2 TIMER_SECONDS);
    }

    return result;
}
//==============================================================================================================================================================================
TODO(must be completed)
bool userInterface_transaction_checkResult(Transaction *thisTransaction, int64_t timeout) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    bool result = false;

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
    if (transaction_isReversal(thisTransaction)) {
        switch (transaction_isOk(thisTransaction)) {
            case true:
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                transaction_deleteLastTransaction();
                // MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 1 TIMER_SECONDS);
                userInterface_transaction_showResult(thisTransaction, 1 TIMER_SECONDS, 2 TIMER_SECONDS);

                result = true;
                break;
            case false:
                // if (thisTransaction->communicationError != TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL) {
                //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                //     TODOVAR(must be defined)
                //     // define a function with userinterface_transaction_showCommunicationError()
                //     MessageBox(STRING_RESOURCE_COMMUNICATION_ERROR, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
                // } else {
                //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                //     TODOVAR(must be defined)
                //     // define a function with userinterface_transaction_showResponseCode()
                //     uint8_t string[100] = {0};
                //     strcpy(string, STRING_RESOURCE_ERROR_CODE_WITH_QUOTATION_MARKS);
                //     uint8_t responseCodeString[10] = {0};
                //     sprintf(responseCodeString, "%02d", thisTransaction->responseCode);
                //     strcat(string, responseCodeString);
                //     MessageBox(string, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);
                // }
                // //userinterface_transaction_showReponseCodeMessage(thisTransaction, timeout);
                userInterface_transaction_showResult(thisTransaction, 1 TIMER_SECONDS, 2 TIMER_SECONDS);
                result = false;
                break;
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));
        return result;
    }

    //======================================================================================================================================
    TODOVAR(completed this but at first complete communication error codes for transaction)
    //======================================================================================================================================
    switch (transaction_isOk(thisTransaction)) {
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        case true: {
            if (transaction_isFinancial(thisTransaction)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                BeepOn();
            }
            terminalConfig_saveAtAllTransactions(thisTransaction);
            //======================================================================================================================================
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            TODOVAR(1st, show transaction successful)  // OK
            // MessageBox(STRING_RESOURCE_TRANSACTION_SUCCESSFULL, MB_OK | MB_CENTER | MB_COLOR_GREEN, 2 TIMER_SECONDS);
            userInterface_transaction_showResult(thisTransaction, 1 TIMER_SECONDS, 2 TIMER_SECONDS);
            //======================================================================================================================================
            TODOVAR(2nd, send 220 or same confirmation)  // OK
            userInterface_transaction_sendVerify(thisTransaction, timeout);
            //======================================================================================================================================
            if (transaction_isFinancial(thisTransaction)) {
                //======================================================================================================================================
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");

                TODOVAR(3rd, send 220 or same confirmation in separate thread)
                // bVerThread = true;
                // merchant_threadVerify();
                //======================================================================================================================================
            }
            //======================================================================================================================================
            TODOVAR(4th, implement)
            // reciept_showFirstReciept(lpTran);
            if (reciept_demo(thisTransaction, timeout)) {
                reciept_print(thisTransaction, RECIEPT_OWNER_CUSTOMER);
            }
            //======================================================================================================================================
            TODOVAR(5th, implement)
            // reciept_showSecondReciept(lpTran);
            //======================================================================================================================================
            TODOVAR(6th, implement)
            // if (bVerThread) {
            //     ui_ShowDoingVerify();
            //     pthread_join(_thrVerify, 0);
            //
            //     if (!bVerThread) {
            //         pthread_mutex_destroy(&_mutexVerify);
            //     }
            // }
            //======================================================================================================================================
            if (transaction_isExistLastTransaction()) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                //======================================================================================================================================
                TODOVAR(7th, show 220 not sent)
                //======================================================================================================================================
                TODOVAR(8th, write whatever is need)
                //======================================================================================================================================
            }
        } break;
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        //====================================================================================================================================================================
        case false: {
            // {
            //     uint8_t string[200 + 1] = {0};
            //     strcpy(string, STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL);
            //     strcat(string, " ");
            //     strcat(string, STRING_RESOURCE_ERROR_CODE_WITH_QUOTATION_MARKS);
            //     strcat(string, " ");
            //     uint8_t stringOfErrorCode[2 + 1] = {0};
            //     // communicationError
            //     sprintf(stringOfErrorCode, "%02d", thisTransaction->responseCode);
            //     strcat(string, stringOfErrorCode);
            //     MessageBox(/*STRING_RESOURCE_TRANSACTION_UNSUCCESSFULL*/ string, MB_ICONERROR | MB_CENTER | MB_COLOR_RED, 3 TIMER_SECONDS);

            // }

            bool transactionPrintStatus = true;
            TODOVAR(1st, Beep not ok)
            if (transaction_isFinancial(thisTransaction)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                transactionPrintStatus = true;
            }
            bool printStatus = false;
            if (transaction_shouldBeReversed(thisTransaction)) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                transaction_deleteLastTransaction();
            } else {
                printStatus = true;
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            }
            // if (transaction_hasCommunicationError(thisTransaction)) {
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            //     TODOVAR(2nd, show proper message for communication error)
            // } else {
            //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
            //     TODOVAR(3rd, show reciept xui with response code error)
            // }
            userInterface_transaction_showResult(thisTransaction, 1 TIMER_SECONDS, 2 TIMER_SECONDS);
            if (transactionPrintStatus && printStatus) {
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "");
                TODOVAR(4th, print reciept)
                reciept_print(thisTransaction, RECIEPT_OWNER_CUSTOMER);
            }

        } break;
            //====================================================================================================================================================================
            //====================================================================================================================================================================
            //====================================================================================================================================================================
            //====================================================================================================================================================================
            //====================================================================================================================================================================
    }

    // if (msg_IsTransactionOK(lpTran)) {
    //
    // } else {
    //     bool bPrint = false;
    //     bool bPrintTrans = true;
    //     if (lpTran->CommunicationError) {
    //
    //     } else {
    //         bPrint = bPrint || (2 == ui_showReceiptXUI(lpTran, 100));
    //     }
    //
    //     if (bPrint && bPrintTrans && _bPrinter) {
    //         printform_PrintReceiptHeader(lpTran);
    //         printform_PrintTransactionFailed(lpTran);
    //     }
    // }

    //=============================================================================================================================
    return result;
}

int16_t userinterface_eventManagement_detectKeyPressed(uint8_t *outputObject, size_t outputObjectLength, void *inputObject, size_t inputObjectLength, int32_t timeout) {
    DeviceSleepEnDisableSet(false);
    int16_t result = eventManagement_detectKeyPressed(outputObject, outputObjectLength, inputObject, inputObjectLength, timeout);
    DeviceSleepEnDisableSet(true);
    return result;
}
int16_t userinterface_eventManagement_detectSwipingMagneticCard(uint8_t *outputObject, size_t outputObjectLength, void *inputObject, size_t inputObjectLength, int32_t timeout) {
    return eventManagement_detectSwipingMagneticCard(outputObject, outputObjectLength, inputObject, inputObjectLength, timeout);
}

int16_t userinterface_eventManagement_detectTimeToSynchronizedDateTime(int32_t timeout) {
    DateTime gregorianDateTime;
    dateTime_getCurrentDateTime(&gregorianDateTime);
    int16_t result = TY_ERR;
    if (dateTime_getDay(&gregorianDateTime) >= terminalConfig_lastTerminalConfigDateTime_getGregorian()) {
        result = userInterface_synchronizeDateTime(timeout);
        dateTime_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "terminalConfig_lastTerminalConfigDateTime_getGregorian(): ", terminalConfig_lastTerminalConfigDateTime_getGregorian(), true);
        dateTime_debug(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, __FILE__, __func__, __LINE__, "terminalConfig_lastTerminalConfigDateTime_getSolar(): ", terminalConfig_lastTerminalConfigDateTime_getSolar(), true);
    }
    return result;
}
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
//=====================================================================================================================================================================
