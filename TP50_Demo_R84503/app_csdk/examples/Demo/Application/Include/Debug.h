#ifndef _DEBUG_H
#define _DEBUG_H
//=======================================================================================================================================
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "Common.h"
#include "LibString.h"
#include "LibSysapi.h"
#include "ToDo.h"
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#define DEBUG_BUFFER_LENGTH             20*1024
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#ifndef RELEASE  //========================================================================================================================

#define DEBUG_MOSLEHI_TEST
#define DEBUG_LEVEL
#define DEBUG_ON_LCD
#define DEBUG_TRACE

//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#endif  //=================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#ifdef DEBUG_LEVEL
// #define DEBUG_LEVEL_ON_PORT
//#define DEBUG_LEVEL_ON_CARD_TRADE
//#define DEBUG_LEVEL_ON_GPRS
//#define DEBUG_LEVEL_ON_DATE_TIME
//#define DEBUG_LEVEL_ON_PED
// #define DEBUG_LEVEL_ON_PARAM_MANAGER
// #define DEBUG_LEVEL_ON_MAIN
// #define DEBUG_LEVEL_ON_FILE
// #define DEBUG_LEVEL_ON_TIMER
// #define DEBUG_LEVEL_ON_CARD
//#define DEBUG_LEVEL_ON_CARD_READER
//#define DEBUG_LEVEL_ON_MAGNETIC_CARD
//#define DEBUG_LEVEL_ON_MAGNETIC_CARD_READER
//#define DEBUG_LEVEL_ON_PICC
//#define DEBUG_LEVEL_ON_PICC_READER
//#define DEBUG_LEVEL_ON_ICC
//#define DEBUG_LEVEL_ON_ICC_READER
// #define DEBUG_LEVEL_ON_TRADE
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT
//#define DEBUG_LEVEL_ON_NETWORK
//#define DEBUG_LEVEL_ON_NET_IF
//#define DEBUG_LEVEL_ON_COMMUNICATION
//#define DEBUG_LEVEL_ON_TRANSACTION
// #define DEBUG_LEVEL_ON_COMMAND_APDU
// #define DEBUG_LEVEL_ON_RESPONSE_APDU
// #define DEBUG_LEVEL_ON_TLV
// #define DEBUG_LEVEL_ON_ISO14443
// #define DEBUG_LEVEL_ON_ISO7816
// #define DEBUG_LEVEL_ON_EMV
// #define DEBUG_LEVEL_ON_KAHROBA
//#define DEBUG_LEVEL_ON_LIBARRAY
// #define DEBUG_LEVEL_ON_CRYPTO
//#define DEBUG_LEVEL_ON_PRINTER
//#define DEBUG_LEVEL_ON_PRINTER_FONT



 #define DEBUG_LEVEL_ON_RECIEPT
 //#define DEBUG_LEVEL_ON_ISO8583
 #define DEBUG_LEVEL_ON_MENU
 #define DEBUG_LEVEL_ON_USER_INTERFACE
// #define DEBUG_LEVEL_ON_KEYBOARD
#define DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS

#endif
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#ifdef DEBUG_LEVEL
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PORT
#define DEBUG_LEVEL_ON_PORT_VALUE true
#else
#define DEBUG_LEVEL_ON_PORT_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_CARD_TRADE
#define DEBUG_LEVEL_ON_CARD_TRADE_VALUE true
#else
#define DEBUG_LEVEL_ON_CARD_TRADE_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_GPRS
#define DEBUG_LEVEL_ON_GPRS_VALUE true
#else
#define DEBUG_LEVEL_ON_GPRS_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_DATE_TIME
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE true
#else
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_ISO8583
#define DEBUG_LEVEL_ON_ISO8583_VALUE true
#else
#define DEBUG_LEVEL_ON_ISO8583_VALUE false
#endif
//---------------------------------------------

#ifdef DEBUG_LEVEL_ON_PED
#define DEBUG_LEVEL_ON_PED_VALUE true
#else
#define DEBUG_LEVEL_ON_PED_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PARAM_MANAGER
#define DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE true
#else
#define DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_MAIN
#define DEBUG_LEVEL_ON_MAIN_VALUE true
#else
#define DEBUG_LEVEL_ON_MAIN_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_MENU
#define DEBUG_LEVEL_ON_MENU_VALUE true
#else
#define DEBUG_LEVEL_ON_MENU_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_FILE
#define DEBUG_LEVEL_ON_FILE_VALUE true
#else
#define DEBUG_LEVEL_ON_FILE_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TIMER
#define DEBUG_LEVEL_ON_TIMER_VALUE true
#else
#define DEBUG_LEVEL_ON_TIMER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_USER_INTERFACE
#define DEBUG_LEVEL_ON_USER_INTERFACE_VALUE true
#else
#define DEBUG_LEVEL_ON_USER_INTERFACE_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_CARD
#define DEBUG_LEVEL_ON_CARD_VALUE true
#else
#define DEBUG_LEVEL_ON_CARD_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_CARD
#define DEBUG_LEVEL_ON_CARD_VALUE true
#else
#define DEBUG_LEVEL_ON_CARD_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_MAGNETIC_CARD
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_VALUE true
#else
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_MAGNETIC_CARD_READER
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE true
#else
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_CARD_READER
#define DEBUG_LEVEL_ON_CARD_READER_VALUE true
#else
#define DEBUG_LEVEL_ON_CARD_READER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PICC
#define DEBUG_LEVEL_ON_PICC_VALUE true
#else
#define DEBUG_LEVEL_ON_PICC_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PICC_READER
#define DEBUG_LEVEL_ON_PICC_READER_VALUE true
#else
#define DEBUG_LEVEL_ON_PICC_READER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_ICC
#define DEBUG_LEVEL_ON_ICC_VALUE true
#else
#define DEBUG_LEVEL_ON_ICC_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_ICC_READER
#define DEBUG_LEVEL_ON_ICC_READER_VALUE true
#else
#define DEBUG_LEVEL_ON_ICC_READER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TRADE
#define DEBUG_LEVEL_ON_TRADE_VALUE true
#else
#define DEBUG_LEVEL_ON_TRADE_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TERMINAL_CONFIG
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE true
#else
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_FILE_MANAGEMENT
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE true
#else
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE false
#endif

//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_NETWORK
#define DEBUG_LEVEL_ON_NETWORK_VALUE true
#else
#define DEBUG_LEVEL_ON_NETWORK_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_NET_IF
#define DEBUG_LEVEL_ON_NET_IF_VALUE true
#else
#define DEBUG_LEVEL_ON_NET_IF_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_COMMUNICATION
#define DEBUG_LEVEL_ON_COMMUNICATION_VALUE true
#else
#define DEBUG_LEVEL_ON_COMMUNICATION_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TRANSACTION
#define DEBUG_LEVEL_ON_TRANSACTION_VALUE true
#else
#define DEBUG_LEVEL_ON_TRANSACTION_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_COMMAND_APDU
#define DEBUG_LEVEL_ON_COMMAND_APDU_VALUE true
#else
#define DEBUG_LEVEL_ON_COMMAND_APDU_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_RESPONSE_APDU
#define DEBUG_LEVEL_ON_RESPONSE_APDU_VALUE true
#else
#define DEBUG_LEVEL_ON_RESPONSE_APDU_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TLV
#define DEBUG_LEVEL_ON_TLV_VALUE true
#else
#define DEBUG_LEVEL_ON_TLV_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_ISO14443
#define DEBUG_LEVEL_ON_ISO14443_VALUE true
#else
#define DEBUG_LEVEL_ON_ISO14443_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_ISO7816
#define DEBUG_LEVEL_ON_ISO7816_VALUE true
#else
#define DEBUG_LEVEL_ON_ISO7816_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_EMV
#define DEBUG_LEVEL_ON_EMV_VALUE true
#else
#define DEBUG_LEVEL_ON_EMV_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_KAHROBA
#define DEBUG_LEVEL_ON_KAHROBA_VALUE true
#else
#define DEBUG_LEVEL_ON_KAHROBA_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_LIBARRAY
#define DEBUG_LEVEL_ON_LIBARRAY_VALUE true
#else
#define DEBUG_LEVEL_ON_LIBARRAY_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_CRYPTO
#define DEBUG_LEVEL_ON_CRYPTO_VALUE true
#else
#define DEBUG_LEVEL_ON_CRYPTO_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PRINTER
#define DEBUG_LEVEL_ON_PRINTER_VALUE true
#else
#define DEBUG_LEVEL_ON_PRINTER_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_PRINTER_FONT
#define DEBUG_LEVEL_ON_PRINTER_FONT_VALUE true
#else
#define DEBUG_LEVEL_ON_PRINTER_FONT_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_RECIEPT
#define DEBUG_LEVEL_ON_RECIEPT_VALUE true
#else
#define DEBUG_LEVEL_ON_RECIEPT_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_KEYBOARD
#define DEBUG_LEVEL_ON_KEYBOARD_VALUE true
#else
#define DEBUG_LEVEL_ON_KEYBOARD_VALUE false
#endif
//---------------------------------------------
#ifdef DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS
#define DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE true
#else
#define DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE false
#endif




//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#else  //==================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#define DEBUG_LEVEL_ON_PORT_VALUE false
#define DEBUG_LEVEL_ON_CARD_TRADE_VALUE false
#define DEBUG_LEVEL_ON_GPRS_VALUE false
#define DEBUG_LEVEL_ON_DATE_TIME_VALUE false
#define DEBUG_LEVEL_ON_ISO8583_VALUE false
#define DEBUG_LEVEL_ON_PED_VALUE false
#define DEBUG_LEVEL_ON_PARAM_MANAGER_VALUE false
#define DEBUG_LEVEL_ON_MAIN_VALUE false
#define DEBUG_LEVEL_ON_MENU_VALUE false
#define DEBUG_LEVEL_ON_FILE_VALUE false
#define DEBUG_LEVEL_ON_TIMER_VALUE false
#define DEBUG_LEVEL_ON_USER_INTERFACE_VALUE false
#define DEBUG_LEVEL_ON_CARD_VALUE false
#define DEBUG_LEVEL_ON_MAGNETIC_CARD
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_VALUE false
#define DEBUG_LEVEL_ON_MAGNETIC_CARD_READER_VALUE false
#define DEBUG_LEVEL_ON_CARD_READER_VALUE false
#define DEBUG_LEVEL_ON_PICC_VALUE false
#define DEBUG_LEVEL_ON_PICC_READER_VALUE false
#define DEBUG_LEVEL_ON_ICC_VALUE false
#define DEBUG_LEVEL_ON_ICC_READER_VALUE false
#define DEBUG_LEVEL_ON_TRADE_VALUE false
#define DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE false
#define DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE false
#define DEBUG_LEVEL_ON_NETWORK_VALUE false
#define DEBUG_LEVEL_ON_NET_IF_VALUE false
#define DEBUG_LEVEL_ON_COMMUNICATION_VALUE false
#define DEBUG_LEVEL_ON_TRANSACTION_VALUE false
#define DEBUG_LEVEL_ON_COMMAND_APDU_VALUE false
#define DEBUG_LEVEL_ON_RESPONSE_APDU_VALUE false
#define DEBUG_LEVEL_ON_TLV_VALUE false
#define DEBUG_LEVEL_ON_ISO14443_VALUE false
#define DEBUG_LEVEL_ON_ISO7816_VALUE false
#define DEBUG_LEVEL_ON_EMV_VALUE false
#define DEBUG_LEVEL_ON_KAHROBA_VALUE false
#define DEBUG_LEVEL_ON_LIBARRAY_VALUE false
#define DEBUG_LEVEL_ON_CRYPTO_VALUE false
#define DEBUG_LEVEL_ON_PRINTER_VALUE false
#define DEBUG_LEVEL_ON_PRINTER_FONT_VALUE false
#define DEBUG_LEVEL_ON_RECIEPT_VALUE false
#define DEBUG_LEVEL_ON_KEYBOARD_VALUE false
#define DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE false

#endif  //=================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#ifdef DEBUG_TRACE
//===================================================================================================================================
//===================================================================================================================================

//===================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
#else
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//=======================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
#endif
//=======================================================================================================================================
//=======================================================================================================================================

#define debug_sendToCoolWatcher(booleanValue, formatString, ...)                                                                                   \
    {                                                                                                                                              \
        (booleanValue)                                                                                                                             \
            ? (                                                                                                                                    \
                  formatString != NULL ? NULL : strcpy(formatString, ""),                                                                          \
                  TRACE("@CoolWatcher(file: %s, function: %s(), line: %ld), " formatString "\n", __FILE__, __FUNCTION__, __LINE__, ##__VA_ARGS__)) \
            : NULL;                                                                                                                                \
    }
//=======================================================================================================================================
#define debug_sendToCoolWatcher2(booleanValue, fileName, functionName, lineNumber, title, formatString, ...)                                                                                   \
    {                                                                                                                                              \
        (booleanValue)                                                                                                                             \
            ? (                                                                                                                                    \
                  formatString != NULL ? NULL : strcpy(formatString, ""),                                                                          \
                  TRACE("@CoolWatcher(file: %s, function: %s(), line: %ld), %s " formatString "\n", fileName, functionName, lineNumber, title, ##__VA_ARGS__)) \
            : NULL;                                                                                                                                \
    }
//=======================================================================================================================================
#define debug_uint8Array_sendToCoolWatcher(booleanValue, titleString, thisByteArray, thisByteArrayLength)                    \
    {                                                                                                                        \
        if (booleanValue) {                                                                                                  \
            uint8_t hexString[DEBUG_BUFFER_LENGTH] = {0};                                                                                   \
            uint8Array_toHexString(hexString, ARRAY_LENGTH(hexString), thisByteArray, thisByteArrayLength); \
            debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, hexString);                                          \
        }                                                                                                                    \
    }

//=======================================================================================================================================
void debug_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t* description, ...);
void debug_uint8ArrayAsHexaDecimal_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t inputArray[], size_t inputArrayLength, uint8_t* description, ...);
void debug_uint8ArrayAsDecimal_sendToPort(bool debugLevel, uint8_t* thisFile, uint8_t* thisFunction, long thisLine, uint8_t* title, uint8_t inputArray[], size_t inputArrayLength, uint8_t* description, ...);
//=======================================================================================================================================


#endif