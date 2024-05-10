#ifndef TERMINALCONFIG_H
#define TERMINALCONFIG_H

#include "BusinessId.h"
#include "Communication.h"
#include "DateTime.h"
#include "Debug.h"
#include "FileManagement.h"
#include "Gprs.h"
#include "Security.h"
#include "Transaction.h"
//==========================================================================================================
#define BUSINESS_ID_MAXIMUM_SUB_COUNT 3
//==========================================================================================================
#define TERMINAL_CONFIG_SERIAL_LENGTH ((uint8_t)32)
//==========================================================================================================
#define TERMINAL_CONFIG_MAXIMUM_MERCHANT_PASSWORD_LENGTH ((uint8_t)20)
#define TERMINAL_CONFIG_MAXIMUM_SUPPORT_PASSWORD_LENGTH ((uint8_t)20)
//==========================================================================================================
#define TERMINAL_CONFIG_DEFAULT_IP_TEST "95.38.244.110"      //"95.38.244.110"//"81.91.146.163"  //"151.240.168.19"
#define TERMINAL_CONFIG_DEFAULT_PORT_TEST ((uint16_t)60332)  //((uint16_t)60332)//((uint16_t)60332)
//==========================================================================================================
#define TERMINAL_CONFIG_DEFAULT_PASSWORD_MERCHANT "1367"
#define TERMINAL_CONFIG_DEFAULT_PASSWORD_SUPPORT "7631"
//==========================================================================================================
typedef enum {
    TERMINAL_CONFIG_NETWORK_MODE_BEGIN,
    TERMINAL_CONFIG_NETWORK_MODE_TCP,
    TERMINAL_CONFIG_NETWORK_MODE_SSL,
    TERMINAL_CONFIG_NETWORK_MODE_END,
} TerminalConfigNetworkMode;
//==========================================================================================================
#define TERMINAL_CONFIG_FILE_NAME_OF_TRANSACTIONS_OF_MAIN_BUSINESS_ID "TerminalConfig/Transactions/mainBusinessId.bin"
//==========================================================================================================
typedef enum {
    TERMINAL_CONFIG_CONNECTION_TYPE_BEGIN,
    TERMINAL_CONFIG_CONNECTION_TYPE_GPRS,
    TERMINAL_CONFIG_CONNECTION_TYPE_WIFI,
    TERMINAL_CONFIG_CONNECTION_TYPE_END,
} TerminalConfigConnectionType;

#define TERMINAL_CONFIG_CONNECTION_TYPE_DEFAULT TERMINAL_CONFIG_CONNECTION_TYPE_GPRS
//==========================================================================================================

// #define TERMINAL_CONFIG_GET_CONFIG_0					0
// #define TERMINAL_CONFIG_GET_CONFIG_1					1
// #define TERMINAL_CONFIG_GET_CONFIG_SHARING				2
// #define TERMINAL_CONFIG_GET_CONFIG_MULTI_BUSINESS_ID	3

typedef enum {
    TERMINAL_CONFIG_MODE_BEGIN,
    TERMINAL_CONFIG_MODE_GET_TERMINAL_INFORMATION,
    TERMINAL_CONFIG_MODE_GET_TERMINAL_KEY,
    TERMINAL_CONFIG_MODE_END,
} TerminalConfigMode;

typedef struct {
    int32_t currentTraceNumber;
    // uint8_t pinBlockKey[16 + 1];
    // uint8_t macKey[32 + 1];

    struct {
        uint8_t getConfig[5];
        uint8_t purchase[5];
        uint8_t inquiery[5];
        uint8_t bill[5];
        uint8_t charge[5];
        uint8_t topup[5];
    } tpdu;
    // bool sendingConfirmationBeforePaperReciptStatus;
} TransactionSetting;
//=======================================================================================================
// typedef struct {
//     char apn[16 + 1];
//     char ip[16 + 1];
//     int16_t port;
//     char localIp[16 + 1];
//     int16_t localPort;
// } Gprs;
//=======================================================================================================
typedef struct {
    int8_t connectionType;
    int8_t networkMode;
    bool simcardExistance;
    bool autoChangeConnectionType;
    bool sslStatus;
    Gprs gprs;
    // Hdlc hdlc;
    // Lan lan;
    // Wifi wifi;
} NetSetting;
//=======================================================================================================
typedef struct {
    struct {
        uint8_t mac[32 + 1];
        uint8_t pin[32 /*16*/ + 1];
        uint8_t data[32 + 1];
        uint8_t master[32 + 1];
        uint8_t test[32 + 1];
        bool statusOfGettingKey;
    } key;
    struct {
        uint8_t support[TERMINAL_CONFIG_MAXIMUM_SUPPORT_PASSWORD_LENGTH + 1];
        uint8_t merchant[TERMINAL_CONFIG_MAXIMUM_MERCHANT_PASSWORD_LENGTH + 1];
    } password;

} Security;
//=======================================================================================================
typedef struct {
    // this can be replace with subLength and if subLength > 0 means multiMerchantStatus
    // is true and if subLength == 0 then multiMerchantStatus is false
    struct {
        //-----------------
        BusinessId main;
        //-----------------
        BusinessId sub[BUSINESS_ID_MAXIMUM_SUB_COUNT];
        size_t subLength;
        //-----------------
        BusinessId charge;
        //-----------------
    } businessId;  // this is for test
    //====================================================================================================================
    struct {
        DateTime gregorian;
        DateTime solar;
    } lastTerminalConfigDateTime;

    //====================================================================================================================
    TransactionSetting transactionSetting;
    //====================================================================================================================
    Security security;
    //====================================================================================================================
    bool menu[9 + 1];
    //====================================================================================================================

    //====================================================================================================================
    NetSetting netSetting;
    //====================================================================================================================
    struct {
        bool recieptPaperHighLight;
    } printer;
    struct {
        bool keyBeep;
    } keypad;
    struct {
        bool powerSavingMode;
    } battery;
    struct {
        uint32_t defaultBackGroundColor;
        uint32_t defaultForeGroundColor;
    } lcd;

    char posId[12 + 1];
} TerminalConfig;
//===================================================================================================================================
//===================================================================================================================================
const TerminalConfig* const terminalConfig_get();
//===================================================================================================================================
//===================================================================================================================================
void terminalConfig_gprsSocket_set(GprsSocket* inputGprsSocket);
const GprsSocket* const terminalConfig_gprsSocket_get();
//===================================================================================================================================
uint8_t* terminalConfig_getMainAllTransactionsFileName();
uint8_t* terminalConfig_getSubAllTransactionsFileName(int32_t index);
//===============================================================================================================================================
uint8_t* terminalConfig_getMainShiftFileName();
uint8_t* terminalConfig_getSubShiftFileName(int32_t index);
const uint8_t* terminalConfig_getMerchantAdderss(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantPostalCode(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantPhoneNumber(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantName(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantId(const uint8_t* terminalId);
const uint8_t* terminalConfig_getAllTransactionsFileName(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantShiftsFileName(const uint8_t* terminalId);
//===================================================================================================================================
void terminalConfig_security_setPinKey(const uint8_t* const pinKey);
const uint8_t* const terminalConfig_security_getPinKey();
void terminalConfig_security_setMacKey(const uint8_t* const macKey);
const uint8_t* const terminalConfig_security_getMacKey();
void terminalConfig_security_setTestKey(const uint8_t* const testKey);
const uint8_t* const terminalConfig_security_getTestKey();
void terminalConfig_security_setMasterKey(const uint8_t* const masterKey);
const uint8_t* const terminalConfig_security_getMasterKey();
void terminalConfig_security_setDataKey(const uint8_t* const dataKey);
const uint8_t* const terminalConfig_security_getDataKey();
void terminalConfig_security_setStatusOfGettingKey(bool statusOfGettingKey);
bool terminalConfig_security_getStatusOfGettingKey();
void terminalConfig_security_setPasswordSupport(const uint8_t* const supportPassword);
const uint8_t* const terminalConfig_security_getPasswordSupport();
void terminalConfig_security_setPasswordMerchant(const uint8_t* const merchantPassword);
const uint8_t* const terminalConfig_security_getPasswordMerchant();
//===================================================================================================================================
void terminalConfig_transactionSetting_setCurrentTraceNumber(int32_t traceNumber);
int32_t terminalConfig_transactionSetting_getCurrentTraceNumber();
void terminalConfig_transactionSetting_resetCurrentTraceNumber();

//===================================================================================================================================
void terminalConfig_netSetting_setConnectionType(int8_t connectionType);
int8_t terminalConfig_netSetting_getConnectionType();
void terminalConfig_netSetting_setNetworkMode(int8_t networkMode);
int8_t terminalConfig_netSetting_getNetworkMode();
void terminalConfig_netSetting_setSslStatus(bool sslStatus);
bool terminalConfig_netSetting_getSslStatus();
//===================================================================================================================================
int8_t* terminalconfig_getFileName(int8_t* outputFileName, int64_t outputFileNameTotalCapacity);
uint8_t* terminalConfig_getSerialNumber(uint8_t* outputserialNumber, unsigned long outputserialNumberTotalCapacity);
bool terminalconfig_load(void);
bool terminalConfig_save(void);
bool terminalConfig_delete();
void terminalConfig_initialize(bool (*deleteConfig)());

//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
uint8_t* terminalConfig_getMainAllTransactionsFileName();
uint8_t* terminalConfig_getSubAllTransactionsFileName(int32_t index);
//===============================================================================================================================================
uint8_t* terminalConfig_getMainShiftFileName();
uint8_t* terminalConfig_getSubShiftFileName(int32_t index);
//===============================================================================================================================================
int32_t terminalConfig_getTotalSubLengthBusinessId();
//===============================================================================================================================================
int32_t terminalConfig_getSubLengthBusinessId();
//===============================================================================================================================================
uint8_t* terminalConfig_getSubTerminalId(int32_t index);
uint8_t* terminalConfig_getSubMerchantId(int32_t index);
uint8_t* terminalConfig_getSubMerchantName(int32_t index);
uint8_t* terminalConfig_getSubMerchantAddress(int32_t index);
uint8_t* terminalConfig_getSubMerchantPhoneNumber(int32_t index);
uint8_t* terminalConfig_getSubMerchantPostalCode(int32_t index);
//===============================================================================================================================================
uint8_t* terminalConfig_getMainTerminalId();
uint8_t* terminalConfig_getMainMerchantId();
uint8_t* terminalConfig_getMainMerchantName();
uint8_t* terminalConfig_getMainMerchantAddress();
uint8_t* terminalConfig_getMainMerchantPhoneNumber();
uint8_t* terminalConfig_getMainMerchantPostalCode();
//===============================================================================================================================================
uint8_t* terminalConfig_getChargeTerminalId();
uint8_t* terminalConfig_getChargeMerchantId();
uint8_t* terminalConfig_getChargeMerchantName();
uint8_t* terminalConfig_getChargeMerchantAddress();
uint8_t* terminalConfig_getChargeMerchantPhoneNumber();
uint8_t* terminalConfig_getChargeMerchantPostalCode();
//===============================================================================================================================================
const uint8_t* terminalConfig_getMerchantAdderss(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantPostalCode(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantPhoneNumber(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantName(const uint8_t* terminalId);
const uint8_t* terminalConfig_getMerchantId(const uint8_t* terminalId);
const uint8_t* terminalConfig_getAllTransactionsFileName(const uint8_t* terminalId);
// const uint8_t* terminalConfig_getMerchantShiftsFileName(const uint8_t* terminalId) ;
// Shift* terminalConfig_getMerchantCurrentShift(const char* szTerminalID) ;
//==============================================================================================================================================================

void terminalConfig_resetMainTerminalId();
void terminalConfig_resetMainMerchantId();
void terminalConfig_resetMainMerchantName();
void terminalConfig_resetMainMerchantAddress();
void terminalConfig_resetMainMerchantPhoneNumber();
void terminalConfig_resetMainMerchantPostalCode();
void terminalConfig_resetMainBusinessId();
//===============================================================================================================================================
void terminalConfig_resetChargeTerminalId();
void terminalConfig_resetChargeMerchantId();
void terminalConfig_resetChargeMerchantName();
void terminalConfig_resetChargeMerchantAddress();
void terminalConfig_resetChargeMerchantPhoneNumber();
void terminalConfig_resetChargeMerchantPostalCode();
void terminalConfig_resetChargeBusinessId();
//===============================================================================================================================================
void terminalConfig_resetSubTerminalId(int32_t index);
void terminalConfig_resetSubMerchantId(int32_t index);
void terminalConfig_resetSubMerchantName(int32_t index);
void terminalConfig_resetSubMerchantAddress(int32_t index);
void terminalConfig_resetSubMerchantPhoneNumber(int32_t index);
void terminalConfig_resetSubMerchantPostalCode(int32_t index);
void terminalConfig_resetSubBusinessId(int32_t index);
void terminalConfig_resetAllSubBusinessId();
//===============================================================================================================================================
void terminalConfig_setMainTerminalId(uint8_t* terminalId);
void terminalConfig_setMainMerchantId(uint8_t* merchantId);
void terminalConfig_setMainMerchantName(uint8_t* merchantName);
void terminalConfig_setMainMerchantAddress(uint8_t* merchantAddress);
void terminalConfig_setMainMerchantPhoneNumber(uint8_t* merchantPhoneNumber);
void terminalConfig_setMainMerchantPostalCode(uint8_t* merchantPostalCode);
//===============================================================================================================================================
void terminalConfig_setChargeTerminalId(uint8_t* terminalId);
void terminalConfig_setChargeMerchantId(uint8_t* merchantId);
void terminalConfig_setChargeMerchantName(uint8_t* merchantName);
void terminalConfig_setChargeMerchantAddress(uint8_t* merchantAddress);
void terminalConfig_setChargeMerchantPhoneNumber(uint8_t* merchantPhoneNumber);
void terminalConfig_setChargeMerchantPostalCode(uint8_t* merchantPostalCode);
//===============================================================================================================================================
void terminalConfig_setSubLengthBusinessId(int32_t subLength);
void terminalConfig_setSubTerminalId(uint8_t* terminalId, int32_t index);
void terminalConfig_setSubMerchantId(uint8_t* merchantId, int32_t index);
void terminalConfig_setSubMerchantName(uint8_t* merchantName, int32_t index);
void terminalConfig_setSubMerchantAddress(uint8_t* merchantAddress, int32_t index);
void terminalConfig_setSubMerchantPhoneNumber(uint8_t* merchantPhoneNumber, int32_t index);
void terminalConfig_setSubMerchantPostalCode(uint8_t* merchantPostalCode, int32_t index);
//===============================================================================================================================================
uint8_t* terminalConfig_toStringMainBusinessId(uint8_t* outputString);
uint8_t* terminalConfig_toStringChargeBusinessId(uint8_t* outputString);
uint8_t* terminalConfig_toStringSubBusinessId(uint8_t* outputString, int32_t index);
//===============================================================================================================================================
int32_t terminalConfig_getCurrentMainAndSubBusinessId(BusinessId outputBusinessId[], int32_t* outputBusinessIdLength);
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
//===================================================================================================================================
void terminalConfig_netSetting_gprs_setIp(const uint8_t* const ip);
const uint8_t* const terminalConfig_netSetting_gprs_getIp();
void terminalConfig_netSetting_gprs_setPort(uint16_t port);
uint16_t terminalConfig_netSetting_gprs_getPort();
//===================================================================================================================================
void terminalConfig_lastTerminalConfigDateTime_setGregorian(const DateTime* const gregorianDateTime);
const DateTime* const terminalConfig_lastTerminalConfigDateTime_getGregorian();
void terminalConfig_lastTerminalConfigDateTime_setSolar(const DateTime* const solarDateTime);
const DateTime* const terminalConfig_lastTerminalConfigDateTime_getSolar();

#endif
