#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "CardTrade.h"
#include "DateTime.h"
#include "Debug.h"
#include "Iso8583MessageType.h"
#include "LanguageCN.h"
#include "LanguageEN.h"
#include "MagneticCardReader.h"
#include "MessageBox.h"
#include "Operator.h"
#include "SimpleTlv.h"
#include "StringResource.h"
#include "TerminalConfig.h"
#include "TheLastTransaction.h"
#include "Trade.h"
#include "TradeRecord.h"
//===============================================================================================================================================================================
#define TRANSACTION_MAXIMUM_LENGTH_OF_REFERENCE_NUMBER 30
#define TRANSACTION_MAXIMUM_LENGTH_OF_PURCHASE_ID 30
#define TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT 12
#define TRANSACTION_LENGTH_OF_PIN_1 4
#define TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_OPERATOR 4
#define TRANSACTION_MAXIMUM_LENGTH_OF_TOPUP_OPERATOR 4
#define TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_CHARGE_CODE 16
#define TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_SERIAL_CODE 19
#define TRANSACTION_MAXIMUM_LENGTH_OF_TOPUP_MOBILE_NUMBER 11
#define TRANSACTION_MAXIMUM_LENGTH_OF_BILL_ID 13
#define TRANSACTION_MAXIMUM_LENGTH_OF_BILL_PAY_ID 13
//===============================================================================================================================================================================
#define TRANSACTION_MAXIMUM_LENGTH_OF_OPERATOR 4
#define TRANSACTION_OPERATOR_MCI "0091"
#define TRANSACTION_OPERATOR_MTN "0935"
#define TRANSACTION_OPERATOR_RIGHTEL "0921"
//===============================================================================================================================================================================
#define TRANSACTION_RESPONSE_CODE_00 0
#define TRANSACTION_RESPONSE_CODE_01 1
#define TRANSACTION_RESPONSE_CODE_03 3
#define TRANSACTION_RESPONSE_CODE_05 5
#define TRANSACTION_RESPONSE_CODE_07 7
#define TRANSACTION_RESPONSE_CODE_09 9
#define TRANSACTION_RESPONSE_CODE_10 10
#define TRANSACTION_RESPONSE_CODE_12 12
#define TRANSACTION_RESPONSE_CODE_13 13
#define TRANSACTION_RESPONSE_CODE_14 14
#define TRANSACTION_RESPONSE_CODE_15 15
#define TRANSACTION_RESPONSE_CODE_16 16
#define TRANSACTION_RESPONSE_CODE_19 19
#define TRANSACTION_RESPONSE_CODE_23 23
#define TRANSACTION_RESPONSE_CODE_25 25
#define TRANSACTION_RESPONSE_CODE_30 30
#define TRANSACTION_RESPONSE_CODE_31 31
#define TRANSACTION_RESPONSE_CODE_33 33
#define TRANSACTION_RESPONSE_CODE_34 34
#define TRANSACTION_RESPONSE_CODE_38 38
#define TRANSACTION_RESPONSE_CODE_75 75
#define TRANSACTION_RESPONSE_CODE_40 40
#define TRANSACTION_RESPONSE_CODE_41 41
#define TRANSACTION_RESPONSE_CODE_39 39
#define TRANSACTION_RESPONSE_CODE_42 42
#define TRANSACTION_RESPONSE_CODE_43 43
#define TRANSACTION_RESPONSE_CODE_44 44
#define TRANSACTION_RESPONSE_CODE_48 48
#define TRANSACTION_RESPONSE_CODE_51 51
#define TRANSACTION_RESPONSE_CODE_52 52
#define TRANSACTION_RESPONSE_CODE_53 53
#define TRANSACTION_RESPONSE_CODE_54 54
#define TRANSACTION_RESPONSE_CODE_55 55
#define TRANSACTION_RESPONSE_CODE_56 56
#define TRANSACTION_RESPONSE_CODE_57 57
#define TRANSACTION_RESPONSE_CODE_58 58
#define TRANSACTION_RESPONSE_CODE_59 59
#define TRANSACTION_RESPONSE_CODE_61 61
#define TRANSACTION_RESPONSE_CODE_62 62
#define TRANSACTION_RESPONSE_CODE_63 63
#define TRANSACTION_RESPONSE_CODE_64 64
#define TRANSACTION_RESPONSE_CODE_65 65
#define TRANSACTION_RESPONSE_CODE_66 66
#define TRANSACTION_RESPONSE_CODE_71 71
#define TRANSACTION_RESPONSE_CODE_72 72
#define TRANSACTION_RESPONSE_CODE_73 73
#define TRANSACTION_RESPONSE_CODE_74 74
#define TRANSACTION_RESPONSE_CODE_76 76
#define TRANSACTION_RESPONSE_CODE_77 77
#define TRANSACTION_RESPONSE_CODE_78 78
#define TRANSACTION_RESPONSE_CODE_79 79
#define TRANSACTION_RESPONSE_CODE_80 80
#define TRANSACTION_RESPONSE_CODE_84 84
#define TRANSACTION_RESPONSE_CODE_83 83
#define TRANSACTION_RESPONSE_CODE_85 85
#define TRANSACTION_RESPONSE_CODE_86 86
#define TRANSACTION_RESPONSE_CODE_89 89
#define TRANSACTION_RESPONSE_CODE_90 90
#define TRANSACTION_RESPONSE_CODE_96 96
#define TRANSACTION_RESPONSE_CODE_99 99
#define TRANSACTION_RESPONSE_CODE_91 91
#define TRANSACTION_RESPONSE_CODE_92 92
#define TRANSACTION_RESPONSE_CODE_93 93
#define TRANSACTION_RESPONSE_CODE_94 94
#define TRANSACTION_RESPONSE_CODE_95 95
#define TRANSACTION_RESPONSE_CODE_97 97
//===============================================================================================================================================================================
#define TRANSACTION_BALANCE_WAGE "1440"
//===============================================================================================================================================================================
#define TRANSACTION_FILE_NAME_LAST_TRANSACTION "/Transaction/lastTransaction"
//===============================================================================================================================================================================
#define TRANSACTION_COMMUNICATION_ERROR_SUCCESSFUL (0)
#define TRANSACTION_COMMUNICATION_ERROR_BUSY (-101)
#define TRANSACTION_COMMUNICATION_ERROR_NODIALTONE (-102)
#define TRANSACTION_COMMUNICATION_ERROR_IN_NOT_ESTABLISHINING_CONNECTION (-103)
#define TRANSACTION_COMMUNICATION_ERROR_NOSETTING (-104)
#define TRANSACTION_COMMUNICATION_ERROR_IN_SENDING_DATA (-105)
// #define TRANSACTION_COMMUNICATION_ERROR_RECEIVE_TIMEOUT (-106)
#define TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_TIMEOUT (-106)
#define TRANSACTION_COMMUNICATION_ERROR_IN_RECEIVING_DATA (-107)
#define TRANSACTION_COMMUNICATION_ERROR_NOT_IMPLEMENTED (-108)
#define TRANSACTION_COMMUNICATION_ERROR_IN_PACKING_DATA (-109)
#define TRANSACTION_COMMUNICATION_ERROR_IN_UNPACKING_DATA_BAD_FORMAT (-110)
//===============================================================================================================================================================================
#define TRANSACTION_MAXIMUM_LENGTH_OF_THE_LAST_TRANSACTION_ARRAY 10

//===============================================================================================================================================================================
typedef struct {
    //==============================================================================================
    int8_t cIsoMsgType;
    int32_t messageTypeId;
    int32_t processCode;
    //==============================================================================================
    uint8_t merchantId[BUSINESS_ID_MAXIMUM_MERCHANT_ID_LENGTH + 1];
    uint8_t terminalId[BUSINESS_ID_MAXIMUM_TERMINAL_ID_LENGTH + 1];
    //==============================================================================================
    // struct {
    //     uint8_t transaction[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    //     uint8_t settlement[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    //     uint8_t cardholderBilling[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    //     uint8_t balance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    // } amount;
    TODOVAR(must be compact each field in its transaction type and fields 5, 6, 7, 8, 9, ... no need to save)
    uint8_t amountTransaction[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t amountSettlement[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t amountCardholderBilling[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t balance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    //==============================================================================================
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t cardholderBillingFee[8 + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t amountCardholderBillingFee[8 + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t conversionRateSettlement[8 + 1];
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    uint8_t conversionRateCardholderBilling[8 + 1];
    //==============================================================================================
    // unsigned long creditBalance;
    // unsigned long creditCeilSale;
    //==============================================================================================
    int32_t traceNumber;
    uint8_t referenceNumber[TRANSACTION_MAXIMUM_LENGTH_OF_REFERENCE_NUMBER + 1];
    //==============================================================================================
    DateTime gregorianDateTime;
    DateTime solarDateTime;

    //@TODO
    // struct {
    //     DateTime gregorian;
    //     DateTime solar;
    // } dateTime;

    //==============================================================================================
    //@TODO
    // struct {magnet, picc, icc} customer;
    // struct {
    //     uint8_t _4LastDigitsOfCardNumber[4 + 1];
    //     uint8_t randomNumber[8 + 1];
    //     uint8_t applicationLable[16 + 1];
    //     uint8_t applicationId[30 + 1];
    //     uint8_t applicationCryptogram[30 + 1];
    //     bool pinRequirement;
    // } kahroba;

    struct {
        uint8_t bin[6 + 1];
        // uint8_t _4LastDigitsOfCardNumber[4 + 1];
        uint8_t last4DigitsOfPan[4 + 1];
        uint8_t randomNumber[8 + 1];
        uint8_t applicationLable[16 + 1];
        uint8_t applicationId[30 + 1];
        uint8_t applicationCryptogram[30 + 1];
        bool pinRequirement;
    } kahroba;
    char track2[MAGNETIC_CARD_TRACK_2_LENGTH + 1];
    char encryptedPin1[16 + 1];
    //==============================================================================================
    int32_t responseCode;
    int32_t communicationError;
    //==============================================================================================
    // // Operator OperatorType;
    // // ServiceType ServiceType;
    // // PrintType nPrintType;
    // // CharityType charityType;
    // bool bSecondaryPrint;
    // char szPeymentCount[3];
    //==============================================================================================
    // int32_t transactionType;
    //==============================================================================================

    // union {
    //     struct {
    //         uint8_t id[30 + 1];
    //         uint8_t amount[12 + 1];
    //     } purchase;
    //     struct {
    //     } balance;
    // } service;

    

    struct {
        uint8_t accessableBalance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
        uint8_t realBalance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    } balanceInquiery;

    struct {
        uint8_t id[TRANSACTION_MAXIMUM_LENGTH_OF_PURCHASE_ID + 1];
        uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    } purchase;
    //==============================================================================================
    struct {
        uint8_t id[TRANSACTION_MAXIMUM_LENGTH_OF_BILL_ID + 1];
        uint8_t payId[TRANSACTION_MAXIMUM_LENGTH_OF_BILL_PAY_ID + 1];
    } bill;
    //==============================================================================================
    struct {
        uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
        uint8_t operator[TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_OPERATOR + 1];
        uint8_t serialCode[TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_SERIAL_CODE + 1];
        uint8_t chargeCode[TRANSACTION_MAXIMUM_LENGTH_OF_VOUCHER_CHARGE_CODE + 1];
    } voucher;
    //==============================================================================================
    struct {
        uint8_t amount[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
        uint8_t operator[TRANSACTION_MAXIMUM_LENGTH_OF_TOPUP_OPERATOR + 1];
        uint8_t mobileNumber[TRANSACTION_MAXIMUM_LENGTH_OF_TOPUP_MOBILE_NUMBER + 1];
    } topup;
    //==============================================================================================
    struct {
        //TheLastTransaction theLastTransaction[TRANSACTION_MAXIMUM_LENGTH_OF_THE_LAST_TRANSACTION_ARRAY];
        TheLastTransaction theLastTransactionsArray[TRANSACTION_MAXIMUM_LENGTH_OF_THE_LAST_TRANSACTION_ARRAY];        
        size_t theLastTransactionsArrayLength;
        uint8_t accessableBalance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
        uint8_t realBalance[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1];
    } the10LastTransactionsInquiery;

    //==============================================================================================
    TODOVAR(must be deleted from transaction object to decrease size of transaction object)
    char szAutIdRes[6 + 1];
    bool bIsReversal;
    //================================================================================================
    // char FactorNo[7 + 1];
    // char CustomerId[8 + 1];
    // char UserId[8 + 1];
    // char reserved[14 + 1];
    // short nShift;
    //================================================================================================
    TODOVAR(must be deleted because it saves date and there is no need to this field)
    char field46[128];
    TODOVAR(must be deleted because it saves date and there is no need to this field)
    char field07[20];
    TODOVAR(must be deleted because it saves date and there is no need to this field)
    // char field48[1024];
    TODOVAR(must be deleted because it saves date and there is no need to this field)
    char field44[25 + 1];
    char field55[1024];
    char field56[255 + 1];

    //================================================================================================
    // int piccStatus;
    // char posId[12 + 1];
} Transaction;
Transaction* const transaction_init(Transaction* const __this__, int8_t transactionIsoType);
Transaction* const transaction_initWithAmountAndTrack2(Transaction* const __this__, int8_t transactionIsoType, uint8_t* amount, uint8_t* track2);
Transaction* transaction_getSampleTransaction(Transaction* __this__,uint8_t transactionIsoType, DateTime* gregorianDateTime, uint8_t* terminalId, uint8_t* merchantId, uint8_t* amount, uint8_t* track2, int32_t traceNumber, uint8_t* referenceNumber) ;
Transaction* const transaction_getSampleTerminalInformation(Transaction* const __this__);
Transaction* const transaction_reset(Transaction* const __this__);
void transaction_setTransactionType(Transaction* const __this__, int32_t transactionType);
int32_t transaction_getTransactionType(Transaction* const __this__);
void transaction_setMessageTypeId(Transaction* const __this__, int32_t messageTypeId);
int32_t transaction_getMessageTypeId(Transaction* const __this__);
void transaction_setProcessCode(Transaction* const __this__, int32_t processCode);
int32_t transaction_getProcessCode(Transaction* const __this__);
void transaction_setMerchantId(Transaction* const __this__, const uint8_t* const merchantId);
uint8_t* transaction_getMerchantId(Transaction* const __this__);
void transaction_setTerminalId(Transaction* const __this__, const uint8_t* const terminalId);
uint8_t* transaction_getTerminalId(Transaction* const __this__);
void transaction_setAmountTransaction(Transaction* const __this__, const uint8_t* const amount);
uint8_t* transaction_getAmountTransaction(Transaction* const __this__);
void transaction_setTrack2(Transaction* const __this__, const uint8_t* const track2);
uint8_t* transaction_getTrack2(Transaction* const __this__);
void transaction_setEncryptedPin1(Transaction* const __this__, const uint8_t* const encryptedPin1);
uint8_t* transaction_getEncryptedPin1(Transaction* const __this__);
void transaction_setReferenceNumber(Transaction* const __this__, const uint8_t* const referenceNumber);
uint8_t* transaction_getReferenceNumber(Transaction* const __this__);
void transaction_setTraceNumber(Transaction* const __this__, int32_t traceNumber);
int32_t transaction_getTraceNumber(Transaction* const thisTrans__this__action);
void transaction_setGregorianDateTime(Transaction* const __this__, const DateTime* const gregorianDateTime);
const DateTime* const transaction_getGregorianDateTime(Transaction* __this__);
void transaction_setSolarDateTime(Transaction* const __this__, const DateTime* const solarDateTime);
const DateTime* const transaction_getSolarDateTime(Transaction* __this__);
void transaction_setResponseCode(Transaction* const __this__, int32_t responseCode);
int32_t transaction_getResponseCode(Transaction* __this__);
void transaction_setCommunicationError(Transaction* const __this__, int32_t communicationError);
int32_t transaction_getCommunicationError(Transaction* __this__);

bool transaction_bill_checkId(uint8_t* billId);
bool transaction_bill_checkPayId(uint8_t* billId, uint8_t* billPayId);
uint8_t* transaction_bill_calculateAmount(uint8_t* thisBillPayId, uint8_t* outputAmount);

//=================================================================================================================
void transaction_setField55(Transaction* __this__, char* field55);
void transaction_setField56(Transaction* __this__, char* field56);
int transaction_kahroba_setApplicationId(Transaction* __this__, char* applicationId);
void transaction_kahroba_setBin(Transaction* __this__, uint8_t* bin);
uint8_t* transaction_kahroba_getBin(Transaction* __this__);
void transaction_kahroba_setLast4DigitsOfPan(Transaction* __this__, char* last4DigitsOfPan);
char* transaction_kahroba_getLast4DigitsOfPan(Transaction* __this__);
void transaction_kahroba_setApplicationLable(Transaction* __this__, char* applicationLable);
char* transaction_kahroba_getApplicationLable(Transaction* __this__);
int transaction_addField55(Transaction* __this__, char* field55);
bool transaction_isKahroba(Transaction* __this__);
bool transaction_kahroba_getPinRequirement(Transaction* __this__);
void transaction_kahroba_setPinRequirement(Transaction* __this__, bool pinRequirement);
//============================================================================================================================
uint8_t* transaction_getCardNumber(Transaction* __this__, uint8_t* outputCardNumber, size_t outputCardNumberTotalCapacity);
const uint8_t* transaction_getBankName(const Transaction* const __this__);
//=======================================================================================================================================
uint8_t* transaction_toString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity);
void transaction_debug(bool debugLevel, char* thisFile, char* thisFunction, long thisLine, char* title, Transaction* __this__);
Transaction* transaction_clearEncryptedPin1(Transaction* outputTransaction, Transaction* __this__);
bool transaction_isFinancial(Transaction* __this__);
bool transaction_isReversal(Transaction* __this__);
bool transaction_saveAtLastTransaction(Transaction* __this__);
bool transaction_hasCommunicationError(Transaction* __this__);
bool transaction_isVerifyOrReversal(Transaction* __this__);
bool transaction_isOk(Transaction* __this__);
//=======================================================================================================================================
bool transaction_isThereAnythingForSending(uint8_t* fileName);
//=======================================================================================================================================
bool transaction_shouldBeReversed(Transaction* __this__);
//=======================================================================================================================================
bool transaction_deleteLastTransaction();
bool transaction_isExistLastTransaction();
bool transaction_readLastTransaction(Transaction* outputTransaction);
//=======================================================================================================================================
bool transaction_hasBeenPassedMoreThanOneDay(Transaction* __this__);
Transaction* transaction_copy(Transaction* __this__, Transaction* output);
bool transaction_copyFinancial(Transaction* __this__, Transaction* outputTransaction);
bool transaction_convertFinancialToVerify(Transaction* __this__, Transaction* outputVerifyTransaction);
bool transaction_convertFinancialToReversal(Transaction* __this__, Transaction* outputReversalTransaction);
//=======================================================================================================================================
bool transaction_isValidTransactionType(int32_t transactionType);
void transaction_setBillId(Transaction* const __this__, const uint8_t* const billId);
uint8_t* transaction_getBillId(const Transaction* const __this__);
bool transaction_checkBillId(const Transaction* const __this__);
void transaction_setBillPayId(Transaction* const __this__, const uint8_t* const billPayId);
uint8_t* transaction_getBillPayId(const Transaction* const __this__);
bool transaction_checkBillPayId(const Transaction* const __this__);
bool transaction_calculateBillAmountFromPayId(const Transaction* const __this__);
uint8_t* transaction_getBillName(Transaction* __this__);
uint8_t* transaction_getStringOfCommunicationError(Transaction* __this__);
uint8_t* transaction_getStringOfresponseCode(Transaction* __this__);
bool transaction_getStringOfError(Transaction* __this__, uint8_t* outputString1, size_t outputString1TotalCapacity, uint8_t* outputString2, size_t outputString2TotalCapacity);
//=======================================================================================================================================
uint8_t* transaction_getAmountWithSeparator(uint8_t* outputAmountWithSepartor, size_t outputAmountWithSepartorTotalCapacity, const uint8_t* const amountWithoutSepartor);
uint8_t* transaction_getAmountWithoutLeftZeroes(uint8_t* outputAmountWithoutZeroes, size_t outputAmountWithoutZeroesTotalCapacity, const uint8_t* const inputAmountWithZeroes);
uint8_t* transaction_getAmountWithSeparatorWithoutLeftZeroes(uint8_t* outputString, size_t outputStringTotalCapacity, const uint8_t* const amountWithLeftZeroes);
//=======================================================================================================================================
void transaction_setVoucherAmount(Transaction* const __this__, const uint8_t* const amount);
uint8_t* transaction_getVoucherAmount(const Transaction* const __this__);
void transaction_setVoucherOperator(Transaction* const __this__, const uint8_t* const operator);
uint8_t* transaction_getVoucherOperator(const Transaction* const __this__);
uint8_t* transaction_getVoucherOperatorString(const Transaction* const __this__);
bool transaction_isVoucherOperatorMci(Transaction* __this__);
bool transaction_isVoucherOperatorMtn(Transaction* __this__);
bool transaction_isVoucherOperatorRightel(Transaction* __this__);
void transaction_setVoucherSerialCode(Transaction* const __this__, const uint8_t* const serialCode);
uint8_t* transaction_getVoucherSerialCode(const Transaction* const __this__);
void transaction_setVoucherChargeCode(Transaction* const __this__, const uint8_t* const chargeCode);
uint8_t* transaction_getVoucherChargeCode(const Transaction* const __this__);
//=======================================================================================================================================
void transaction_setTopupAmount(Transaction* const __this__, const uint8_t* const amount);
uint8_t* transaction_getTopupAmount(const Transaction* const __this__);
void transaction_setTopupOperator(Transaction* const __this__, const uint8_t* const operator);
uint8_t* transaction_getTopupOperator(const Transaction* const __this__);
uint8_t* transaction_getTopupOperatorString(const Transaction* const __this__);
bool transaction_isTopupOperatorMci(Transaction* __this__);
bool transaction_isTopupOperatorMtn(Transaction* __this__);
bool transaction_isTopupOperatorRightel(Transaction* __this__);
void transaction_setTopupMobileNumber(Transaction* const __this__, const uint8_t* const mobileNumber);
uint8_t* transaction_getTopupMobileNumber(const Transaction* const __this__);
bool transaction_isTopupOperatorMci(Transaction* __this__);
bool transaction_isTopupOperatorMtn(Transaction* __this__);
bool transaction_isTopupOperatorRightel(Transaction* __this__);
//==============================================================================================================================================
void transaction_setBalanceInquieryAccessableBalance(const Transaction* const __this__, uint8_t* accessableBalance);
uint8_t* transaction_getBalanceInquieryAccessableBalance(const Transaction* const __this__);
void transaction_setBalanceInquieryRealBalance(const Transaction* const __this__, uint8_t* realBalance);
uint8_t* transaction_getBalanceInquieryRealBalance(const Transaction* const __this__);
//==============================================================================================================================================
void transaction_setThe10LastTransactionsInquieryAccessableBalance(const Transaction* const __this__, uint8_t* accessableBalance);
uint8_t* transaction_getThe10LastTransactionsInquieryAccessableBalance(const Transaction* const __this__);
void transaction_setThe10LastTransactionsInquieryRealBalance(const Transaction* const __this__, uint8_t* realBalance);
uint8_t* transaction_getThe10LastTransactionsInquieryRealBalance(const Transaction* const __this__);
//==============================================================================================================================================
uint8_t* transaction_getTransactionOwnerAndTitleAndResult(Transaction*__this__, uint8_t*outputString, size_t outputStringTotalCapacity,int32_t recieptOwner) ;
uint8_t* transaction_getCardNumberString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) ;
uint8_t* transaction_getTerminalIdAndTimeString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) ;
uint8_t* transactions_getTraceAndReferencenumberString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) ;
uint8_t* transactions_getAmountString(Transaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity) ;
//==============================================================================================================================================
uint8_t* transaction_getAmount(const Transaction* const __this__);
//==============================================================================================================================================
#endif