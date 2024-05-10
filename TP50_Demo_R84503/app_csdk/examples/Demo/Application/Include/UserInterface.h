#ifndef _USERINTERFACE_H
#define _USERINTERFACE_H

#include "Card.h"
#include "CardReader.h"
#include "CommandApdu.h"
#include "Common.h"
#include "Coordinate.h"
#include "Crypto.h"
#include "CryptoTest.h"
#include "Debug.h"
#include "EventManagement.h"
#include "Gprs.h"
#include "Idle.h"
#include "Iso14443.h"
#include "Iso7816.h"
#include "Iso8583Message.h"
#include "Kahroba.h"
#include "Key.h"
#include "LanguageEN.h"
#include "Lcd.h"
#include "MagneticCard.h"
#include "MagneticCardReader.h"
#include "Menu.h"
#include "MessageBox.h"
#include "Owner.h"
#include "Power.h"
#include "ResponseApdu.h"
#include "SystemLanguage.h"
#include "TerminalConfig.h"
#include "TextWidget.h"
#include "Timer.h"
#include "Transaction.h"
#include "Ui.h"

#define USER_INTERFACE_ALIGN_LEFT ALIGN_L
#define USER_INTERFACE_ALIGN_MIDDLE ALIGN_M
#define USER_INTERFACE_ALIGN_RIGHT ALIGN_R
#define USER_INTERFACE_ALIGN_JUSTIFY ALIGN_J

int16_t userInterface_magneticCard_demo();
//====================================================================================================================================================================================
int16_t userInterface_transaction_getTerminalInformation(Transaction *__this__, int64_t timeout);
int16_t userInterface_transaction_getTerminalKey(Transaction *__this__, int64_t timeout);
int16_t userInterface_transaction_getTerminalConfig(int64_t timeout);
//====================================================================================================================================================================================
uint8_t *userInterface_network_valueOfSocketStatus_toString(uint8_t *outputString, size_t outputStringTotalLength);
int16_t userInterface_network_tcpLink(int8_t *domainName, int32_t domainNameTotalCapacity, uint16_t port, uint8_t reLinkTryCount, int32_t timeout);
int16_t userInterface_network_tcpSend(uint8_t *data, uint16_t dataLen, int32_t timeout);
int16_t userInterface_network_tcpRecieve(uint8_t *outputData, uint16_t *outputDataLength, int32_t timeout, bool closeSocket);
int16_t userInterface_network_tcpRecieve_new(uint8_t *outputData, int32_t outputDataTotalCapaity, int32_t timeout, bool closeSocket);
int32_t userInterface_network_getStatus();
void userInterface_network_closeSocket();
//====================================================================================================================================================================================
int16_t userInterface_console_getDecimalNumericString(uint8_t *outputString, size_t *outputStringLength, size_t userInputMaximumLength, uint8_t *message1, uint8_t *message2, bool pinGettingStatus, bool acceptZeroAtFirst, bool sparateIndexesByCharacter, int64_t indexToIndex, uint8_t separatorCharacter, int32_t iTimeout);
//====================================================================================================================================================================================
int16_t userInterface_console_getAmountString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout);

//====================================================================================================================================================================================
int16_t userInterface_console_getBillIdString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout);
//====================================================================================================================================================================================
int16_t userInterface_console_getPayIdString(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout);
//====================================================================================================================================================================================
int16_t userInterface_console_getPin1String(uint8_t *outputString, size_t userInputMaximumLength, int32_t iTimeout);
//====================================================================================================================================================================================
// void userInterface_drawTitle(uint8_t* title,uint16_t englishFont);
int16_t userInterface_getAmountFromUser(uint8_t *thisAmountString, int64_t thisAmountStringTotalCapacity);
int16_t userInterface_getBillIdFromUser(uint8_t *thisBillIdString, int64_t thisBillIdStringTotalCapacity);
int16_t userInterface_getPayIdFromUser(uint8_t *thisPayIdString, int64_t thisPayIdStringTotalCapacity);
int16_t userInterface_getPin1FromUser(uint8_t *thisPin1String, int64_t thisPin1StringTotalCapacity);
//====================================================================================================================================================================================
int16_t userInterface_transaction_setAmountTransaction(Transaction *thisTransaction);
int16_t userInterface_transaction_setCardData(Transaction *thisTransaction);
int16_t userInterface_transaction_setPin1(Transaction *thisTransaction);
int16_t userInterface_transaction_do(int32_t transactionType, int32_t timeout, unsigned long ulOpCode);
int16_t userInterface_transaction_doWithAmountAndTrack2(int32_t transactionType, int32_t timeout, unsigned long ulOpCode, uint8_t *amount, uint8_t *track2);
//====================================================================================================================================================================================
int16_t userInterface_cardReader_transmitData(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard);
bool userInterface_cardReader_transmit(ResponseApdu *responseApdu, CommandApdu *commandApdu, MagneticCard *magneticCard);
//====================================================================================================================================================================================
void userinterface_ped_injectKey_testInjectingMasterKey();
void userinterface_ped_injectKey_testInjectingMacKey(uint8_t macKeyIndexInPed, uint8_t *encryptedMacKeyHexString, bool savingPlainKeyStatus, uint8_t *keyCheckValueHexString);
void userinterface_ped_injectKey_testInjectingPinKey();
void userinterface_ped_injectKey_testInjectingDataKey();
//====================================================================================================================================================================================
bool userInterface_lcd_showPaperHasRanOutOfAndGetApprovalByUser(int32_t timeout);
void userInterface_lcd_clearRectangle(Coordinate *coordinate, uint16_t width, uint16_t height);
void userinterface_lcd_clearExceptMenuBar();
void userInterface_lcd_showText(uint8_t alignMode, uint16_t lineNumber, uint8_t displayMode, uint8_t *string);
void userInterface_lcd_showText_demo(int32_t timeout);
//==============================================================================================================================================================================

//==============================================================================================================================================================================
bool userInterface_transaction_sendVerify(Transaction *inputFinancialTransaction, int64_t timeout);
bool userInterface_transaction_sendReversal(Transaction *inputFinancialTransaction, int64_t timeout);
bool userInterface_transaction_sendLastTransaction(int64_t timeout);
bool userInterface_transaction_hasBeenSentLastTransaction(int32_t tryCount, int64_t timeout);
//==============================================================================================================================================================================
bool userInterface_transaction_checkResult(Transaction *thisTransaction, int64_t timeout);
//==============================================================================================================================================================================
int16_t userinterface_eventManagement_detectKeyPressed(uint8_t *outputObject, size_t outputObjectLength, void *inputObject, size_t inputObjectLength, int32_t timeout);
//==============================================================================================================================================================================
int16_t userinterface_eventManagement_detectTimeToSynchronizedDateTime(int32_t timeout);
//==============================================================================================================================================================================
#endif