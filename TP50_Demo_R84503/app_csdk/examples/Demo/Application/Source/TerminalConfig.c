#include "TerminalConfig.h"
//===================================================================================================================================
static GprsSocket* terminalConfig_gprsSocket_getObject() {
    static GprsSocket gprsSocket;
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "gprsSocket.sin_port: %05hd", gprsSocket.sin_port);
    return &gprsSocket;
}
void terminalConfig_gprsSocket_set(GprsSocket* inputGprsSocket) {
    inputGprsSocket ? memcpy(terminalConfig_gprsSocket_getObject(), inputGprsSocket, sizeof(GprsSocket)) : NULL;
}
const GprsSocket* const terminalConfig_gprsSocket_get() {
    return terminalConfig_gprsSocket_getObject();
}
//===================================================================================================================================
TerminalConfig terminalConfig;
const TerminalConfig* const terminalConfig_get() {
    return &terminalConfig;
}
//===================================================================================================================================
uint8_t* terminalConfig_getSerialNumber(uint8_t* outputserialNumber, unsigned long outputserialNumberTotalCapacity) {
    if (!outputserialNumber || (long)outputserialNumberTotalCapacity <= 0) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
        return outputserialNumber ? outputserialNumber : NULL;
    }
    memset(outputserialNumber, 0, outputserialNumberTotalCapacity);
    Lib_ReadSn(outputserialNumber, outputserialNumberTotalCapacity);
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputserialNumber: %s", outputserialNumber);
    return outputserialNumber;
}

static uint8_t* terminalConfig_generateConfigFileName(uint8_t* outputFileName, size_t fileNameTotalCapacity, uint8_t* inputSerialNumber, uint8_t starterCharacter, uint8_t padderCharacter) {
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
    if ((!outputFileName) ||
        (fileNameTotalCapacity <= 0) ||
        (string_isEmpty(inputSerialNumber)) ||
        (32 > starterCharacter || starterCharacter > 126) ||
        (32 > padderCharacter || padderCharacter > 126)) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
        return outputFileName ? outputFileName : NULL;
    }
    //====================================================================================================================
    memset(outputFileName, 0, fileNameTotalCapacity);
    //====================================================================================================================
    outputFileName[0] = starterCharacter;
    //====================================================================================================================
    size_t serialNumberLength = string_length(inputSerialNumber);
    //====================================================================================================================
    if (serialNumberLength < 12) {
        size_t i;
        for (i = 1; i < 12 - serialNumberLength; i++) {
            outputFileName[i] = padderCharacter;
        }
        strcpy(outputFileName + i, inputSerialNumber);
    } else {
        strcpy(outputFileName + 1, inputSerialNumber + (serialNumberLength - 11));
    }
    //====================================================================================================================
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputFileName: %s", outputFileName);
    return outputFileName;
}
int8_t* terminalconfig_getFileName(int8_t* outputFileName, int64_t outputFileNameTotalCapacity) {
    if (!outputFileName || outputFileNameTotalCapacity < 64) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
        return outputFileName ? outputFileName : NULL;
    }
    //=====================================================================================================

    char serialNumber[TERMINAL_CONFIG_SERIAL_LENGTH + 1] = {0};
    terminalConfig_getSerialNumber(serialNumber, ARRAY_LENGTH(serialNumber));
    //=====================================================================================================
    memset(outputFileName, 0, outputFileNameTotalCapacity);
    terminalConfig_generateConfigFileName(outputFileName, outputFileNameTotalCapacity, serialNumber, 'M', '0');
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputFileName: %s", outputFileName);
    //=====================================================================================================
    return outputFileName;
}
bool terminalconfig_load(void) {
    memset(&terminalConfig, 0, sizeof(terminalConfig));
    //=============================================================================================
    uint8_t fileName[64 + 1];
    terminalconfig_getFileName(fileName, ARRAY_LENGTH(fileName));
    //=============================================================================================
    FileManagement* fileManagement;
    bool resultOfLoading = false;
    if (fileManagement = fileManagement_open(fileName)) {
        // if (fileManagement = fileManagement_openOtherwiseCreate(fileName)) {
        if (fileManagement_read(fileManagement, &terminalConfig, sizeof(terminalConfig)) == sizeof(terminalConfig)) {
            // TerminalConfig t;
            // memset(&t, 0, sizeof(TerminalConfig));
            // bool resultOfContent = (memcmp(&terminalConfig, &t, sizeof(TerminalConfig)) == 0);
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfContent: %s", string_boolalpha(resultOfContent));
            resultOfLoading = true;
        }
        fileManagement_close(fileManagement);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfLoading: %s", string_boolalpha(resultOfLoading));
    return resultOfLoading;
}
bool terminalConfig_save(void) {
    char fileName[64 + 1];
    terminalconfig_getFileName(fileName, ARRAY_LENGTH(fileName));
    //=====================================================================================================
    bool resultOfSaving = false;
    FileManagement* fileManagement;
    if (!(fileManagement = fileManagement_open(fileName))) {
        // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "file did not open and it must be created");
        if (!(fileManagement = fileManagement_create(fileName))) {
            // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "file did not create");
        }
    }
    if (fileManagement) {
        if (fileManagement_write(fileManagement, &terminalConfig, sizeof(terminalConfig)) == sizeof(terminalConfig)) {
            resultOfSaving = true;
        }
        fileManagement_close(fileManagement);
    }
    //=====================================================================================================
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfSaving: %s", string_boolalpha(resultOfSaving));
    return resultOfSaving;
}
bool terminalConfig_deleteAllTransactionsByTerminalConfigFileName(uint8_t* terminalConfigFileName) {
    bool resultOfDeletingAllTransactions = false;
    //=============================================================================================================================================
    if (string_hasContent(terminalConfigFileName)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfigFileName: %s", terminalConfigFileName);
        //=============================================================================================================================================
        bool resultOfExistingTerminalConfigFileName = fileManagement_isExistByFileName(terminalConfigFileName);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfExistingTerminalConfigFileName: %s", string_boolalpha(resultOfExistingTerminalConfigFileName));
        if (resultOfExistingTerminalConfigFileName) {
            uint8_t* mainTerminalId = terminalConfig_getMainTerminalId();
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "mainTerminalId: %s", mainTerminalId);
            if (string_hasContent(mainTerminalId)) {
                uint8_t* allTransactionFileName = terminalConfig_getAllTransactionsFileName(mainTerminalId);
                debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "allTransactionFileName: %s", allTransactionFileName);
                if (string_hasContent(allTransactionFileName)) {
                    bool resultOfDeletingAllTransactionsFileName = fileManagement_deleteByFileName(allTransactionFileName);
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfDeletingAllTransactionsFileName: %s", string_boolalpha(resultOfDeletingAllTransactionsFileName));
                    //=====================================================================================
                    resultOfDeletingAllTransactions = resultOfDeletingAllTransactionsFileName;
                    //=====================================================================================
                    bool resultOfExistingAllTransactionsFileName = fileManagement_isExistByFileName(allTransactionFileName);
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfExistingAllTransactionsFileName: %s", string_boolalpha(resultOfExistingAllTransactionsFileName));
                    //=====================================================================================
                }
            }
        } else {
            resultOfDeletingAllTransactions = true;
        }
    }
    //=============================================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfDeletingAllTransactions: %s", string_boolalpha(resultOfDeletingAllTransactions));
    return resultOfDeletingAllTransactions;
}
bool terminalConfig_delete() {
    //=====================================================================================================================
    bool resultOfDeletingTerminalConfigFileName = false;
    //=====================================================================================================================
    uint8_t terminalConfigFileName[64 + 1] = {0};
    terminalconfig_getFileName(terminalConfigFileName, ARRAY_LENGTH(terminalConfigFileName));
    //=====================================================================================================================
    terminalConfig_deleteAllTransactionsByTerminalConfigFileName(terminalConfigFileName);
    fileManagement_deleteByFileName(terminalConfig_getMainAllTransactionsFileName());
    //=====================================================================================================================
    if (string_hasContent(terminalConfigFileName) && fileManagement_isExistByFileName(terminalConfigFileName)) {
        resultOfDeletingTerminalConfigFileName = fileManagement_deleteByFileName(terminalConfigFileName);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfDeletingTerminalConfigFileName: %s", string_boolalpha(resultOfDeletingTerminalConfigFileName));
    } else {
        resultOfDeletingTerminalConfigFileName = true;
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfDeletingTerminalConfigFileName: %s", string_boolalpha(resultOfDeletingTerminalConfigFileName));
    }
    //=====================================================================================================================
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "resultOfDeletingTerminalConfigFileName: %s", string_boolalpha(resultOfDeletingTerminalConfigFileName));
    return resultOfDeletingTerminalConfigFileName;
}
void terminalConfig_initialize(bool (*deleteConfig)()) {
    char fileName[64 + 1] = {0};
    bool existFile = fileManagement_isExistByFileName(terminalconfig_getFileName(fileName, ARRAY_LENGTH(fileName)));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "existFile: %s", string_boolalpha(existFile));
    deleteConfig ? deleteConfig() : NULL;
    existFile = fileManagement_isExistByFileName(terminalconfig_getFileName(fileName, ARRAY_LENGTH(fileName)));
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "existFile: %s", string_boolalpha(existFile));
    if (!terminalconfig_load()) {
        memset(&terminalConfig, 0, sizeof(terminalConfig));
        terminalConfig_netSetting_gprs_setIp(TERMINAL_CONFIG_DEFAULT_IP_TEST);
        terminalConfig_netSetting_gprs_setPort(TERMINAL_CONFIG_DEFAULT_PORT_TEST);
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "ip: %s, port: %hu", terminalConfig_netSetting_gprs_getIp(), terminalConfig_netSetting_gprs_getPort());
        terminalConfig_netSetting_setConnectionType(TERMINAL_CONFIG_CONNECTION_TYPE_DEFAULT);

        terminalConfig_security_setMacKey(security_key_getMac());
        terminalConfig_security_setPinKey(security_key_getPinBlock());
        terminalConfig_security_setDataKey(security_key_getData());
        terminalConfig_security_setMasterKey(security_key_getMaster());
        terminalConfig_security_setTestKey(security_key_getTest());
        terminalConfig_security_setPasswordMerchant(TERMINAL_CONFIG_DEFAULT_PASSWORD_MERCHANT);
        terminalConfig_security_setPasswordSupport(TERMINAL_CONFIG_DEFAULT_PASSWORD_SUPPORT);

        // security_getPinBlock
        // font init
        // keyboard init
        //
        //  	terminalConfig_setKeyBeepStatus(false);
        //  terminalConfig.sleepStatus = true;
        // terminalConfig_setConnectionType(CONNECTION_TYPE_LAN);
        // terminalConfig_setSslStatus(true);
        // net_cleanup();
        // net_init();
        // if (terminalConfig_getMainMerchantId()== NULL) {
        //      terminalConfig.supportSetting.staticPassword = 1356;
        // 		terminalConfig.merchantPassword = 0;
        // 		terminalConfig_setKeyBeepStatus(false);
        // 		terminalConfig.twoLineStatus = false;
        // 		terminalConfig.receiptSignStatus = false;
        // 		terminalConfig.ReceiptSignLines = 12;
        // 		terminalConfig.sleepStatus = true;
        // 		terminalConfig_setAutoChangeConnectionTypeStatus(false);
        // 		terminalConfig_setShiftPrintingStatus(false);
        // 		strcpy(terminalConfig.netSetting.lan.subNetworkMask, "255.255.255.255");
        // 		terminalConfig_setSslStatus(true);
        // 		terminalConfig.pcPosStatus = false;
        // 		terminalConfig_setMerchantRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_MERCHANT_IS_ELIMINATED);
        // 		terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
        // 		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_PRINTING);
        // 		terminalConfig_setMinimumAmountForPrint(minimumAmountToPrint);
        // 		terminalConfig_setShiftStatus(false);
        // 		//terminalConfig_setCustomerRecieptStatus(SETTINGS_OF_PAPER_RECIEPT_CUSTOMER_IS_DISPLAYING);
        // 		terminalConfig.qr.generationReceiptKind = SETTING_OF_QR_GENERATION_RECIEPT_KIND_AUTOMATIC;
        // 		strcpy(terminalConfig.netSetting.gprs.apn, "KICCC");
        // 		terminalConfig_saveFile();
        // 	}
        // terminalConfig_setPinBlockKey("02107A04C8468083");
        // terminalConfig_setMacKey("DB4DA9AC3DBDA94808D869C803DB59C2");
    }
    // 	if (!net_init()) {
    // 	// BUGGY: Handle Error
    // }

    //     terminalConfig_netSetting_gprs_setIp(TERMINAL_CONFIG_DEFAULT_IP_TEST);
    // terminalConfig_netSetting_gprs_setPort(TERMINAL_CONFIG_DEFAULT_PORT_TEST);

    terminalConfig_save();
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getMacKey(): %s", terminalConfig_security_getMacKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getDataKey(): %s", terminalConfig_security_getDataKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getMasterKey(): %s", terminalConfig_security_getMasterKey());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getTestKey(): %s", terminalConfig_security_getTestKey());

    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getPasswordMerchant(): %s", terminalConfig_security_getPasswordMerchant());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalConfig_security_getPasswordSupport(): %s", terminalConfig_security_getPasswordSupport());
}
//==================================================================================================================================
#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS "AllTranOfSub19"

//===================================================================================================================================

#define TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT "ShiftOfMain"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT "ShiftOfSub0"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT "ShiftOfSub1"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT "ShiftOfSub2"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT "ShiftOfSub3"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT "ShiftOfSub4"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT "ShiftOfSub5"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT "ShiftOfSub6"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT "ShiftOfSub7"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT "ShiftOfSub8"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT "ShiftOfSub9"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT "ShiftOfSub10"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT "ShiftOfSub11"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT "ShiftOfSub12"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT "ShiftOfSub13"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT "ShiftOfSub14"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT "ShiftOfSub15"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT "ShiftOfSub16"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT "ShiftOfSub17"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT "ShiftOfSub18"
#define TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT "ShiftOfSub19"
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
//===================================================================================================================================
uint8_t* terminalConfig_getMainAllTransactionsFileName() {  // const char* const terminalConfig_getAllTransactionsFileNameOfMainBusinessId() {
    return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_ALL_TRANSACTIONS;
}
uint8_t* terminalConfig_getSubAllTransactionsFileName(int32_t index) {  // const char* const terminalConfig_getAllTransactionsFileNameOfSubBusinessId(int index) {
    if (index < 0) {
        return NULL;
    }
    switch (index) {
        case 0:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 1:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 2:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 3:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 4:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 5:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 6:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 7:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 8:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 9:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 10:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 11:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 12:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 13:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 14:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 15:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 16:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 17:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 18:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_ALL_TRANSACTIONS;
        case 19:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_ALL_TRANSACTIONS;
        default:
            break;
    }
    return NULL;
}
//===============================================================================================================================================
uint8_t* terminalConfig_getMainShiftFileName() {
    return TERMINAL_CONFIG_BUSINESS_ID_MAIN_FILE_NAME_OF_SHIFT;
}
uint8_t* terminalConfig_getSubShiftFileName(int32_t index) {
    if (index < 0)
        return NULL;
    switch (index) {
        case 0:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_0_FILE_NAME_OF_SHIFT;
        case 1:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_1_FILE_NAME_OF_SHIFT;
        case 2:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_2_FILE_NAME_OF_SHIFT;
        case 3:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_3_FILE_NAME_OF_SHIFT;
        case 4:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_4_FILE_NAME_OF_SHIFT;
        case 5:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_5_FILE_NAME_OF_SHIFT;
        case 6:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_6_FILE_NAME_OF_SHIFT;
        case 7:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_7_FILE_NAME_OF_SHIFT;
        case 8:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_8_FILE_NAME_OF_SHIFT;
        case 9:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_9_FILE_NAME_OF_SHIFT;
        case 10:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_10_FILE_NAME_OF_SHIFT;
        case 11:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_11_FILE_NAME_OF_SHIFT;
        case 12:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_12_FILE_NAME_OF_SHIFT;
        case 13:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_13_FILE_NAME_OF_SHIFT;
        case 14:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_14_FILE_NAME_OF_SHIFT;
        case 15:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_15_FILE_NAME_OF_SHIFT;
        case 16:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_16_FILE_NAME_OF_SHIFT;
        case 17:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_17_FILE_NAME_OF_SHIFT;
        case 18:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_18_FILE_NAME_OF_SHIFT;
        case 19:
            return TERMINAL_CONFIG_BUSINESS_ID_SUB_19_FILE_NAME_OF_SHIFT;
        default:
            break;
    }
    return NULL;
}
int32_t terminalConfig_getTotalSubLengthBusinessId() {
    return (int32_t)ARRAY_LENGTH(terminalConfig.businessId.sub);
}
//===============================================================================================================================================
int32_t terminalConfig_getSubLengthBusinessId() {
    return terminalConfig.businessId.subLength;
}
//===============================================================================================================================================
uint8_t* terminalConfig_getSubTerminalId(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getTerminalId(&terminalConfig.businessId.sub[index]);
}
uint8_t* terminalConfig_getSubMerchantId(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getMerchantId(&terminalConfig.businessId.sub[index]);
}
uint8_t* terminalConfig_getSubMerchantName(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getMerchantName(&terminalConfig.businessId.sub[index]);
}
uint8_t* terminalConfig_getSubMerchantAddress(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getMerchantAddress(&terminalConfig.businessId.sub[index]);
}
uint8_t* terminalConfig_getSubMerchantPhoneNumber(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.sub[index]);
}
uint8_t* terminalConfig_getSubMerchantPostalCode(int32_t index) {
    if (index < 0)
        return (uint8_t*)NULL;
    if (terminalConfig_getSubLengthBusinessId() <= 0)
        return (uint8_t*)NULL;
    if (index > (terminalConfig_getSubLengthBusinessId() - 1))
        return (uint8_t*)NULL;
    return businessId_getMerchantPostalCode(&terminalConfig.businessId.sub[index]);
}
//===============================================================================================================================================
uint8_t* terminalConfig_getMainTerminalId() {
    return businessId_getTerminalId(&terminalConfig.businessId.main);
}
uint8_t* terminalConfig_getMainMerchantId() {
    return businessId_getMerchantId(&terminalConfig.businessId.main);
}
uint8_t* terminalConfig_getMainMerchantName() {
    return businessId_getMerchantName(&terminalConfig.businessId.main);
}
uint8_t* terminalConfig_getMainMerchantAddress() {
    return businessId_getMerchantAddress(&terminalConfig.businessId.main);
}
uint8_t* terminalConfig_getMainMerchantPhoneNumber() {
    return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.main);
}
uint8_t* terminalConfig_getMainMerchantPostalCode() {
    return businessId_getMerchantPostalCode(&terminalConfig.businessId.main);
}
//===============================================================================================================================================
uint8_t* terminalConfig_getChargeTerminalId() {
    return businessId_getTerminalId(&terminalConfig.businessId.charge);
}
uint8_t* terminalConfig_getChargeMerchantId() {
    return businessId_getMerchantId(&terminalConfig.businessId.charge);
}
uint8_t* terminalConfig_getChargeMerchantName() {
    return businessId_getMerchantName(&terminalConfig.businessId.charge);
}
uint8_t* terminalConfig_getChargeMerchantAddress() {
    return businessId_getMerchantAddress(&terminalConfig.businessId.charge);
}
uint8_t* terminalConfig_getChargeMerchantPhoneNumber() {
    return businessId_getMerchantPhoneNumber(&terminalConfig.businessId.charge);
}
uint8_t* terminalConfig_getChargeMerchantPostalCode() {
    return businessId_getMerchantPostalCode(&terminalConfig.businessId.charge);
}
//===============================================================================================================================================

const uint8_t* terminalConfig_getMerchantAdderss(const uint8_t* terminalId) {
    if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0 || strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0)
        return terminalConfig_getMainMerchantAddress();
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            return terminalConfig_getSubMerchantAddress(i);
        }
    }
    return (uint8_t*)NULL;
}
const uint8_t* terminalConfig_getMerchantPostalCode(const uint8_t* terminalId) {
    if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0 || strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0)
        return terminalConfig_getMainMerchantPostalCode();
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            return terminalConfig_getSubMerchantPostalCode(i);
        }
    }
    return (uint8_t*)NULL;
}
const uint8_t* terminalConfig_getMerchantPhoneNumber(const uint8_t* terminalId) {
    if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0 || strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0) {
        return terminalConfig_getMainMerchantPhoneNumber();
    }
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            return terminalConfig_getSubMerchantPhoneNumber(i);
        }
    }
    return (uint8_t*)NULL;
}
const uint8_t* terminalConfig_getMerchantName(const uint8_t* terminalId) {
    if ((strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0) ||
        (strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0)) {
        return terminalConfig_getMainMerchantName();
    }
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            return terminalConfig_getSubMerchantName(i);
        }
    }
    return (uint8_t*)NULL;
}
const uint8_t* terminalConfig_getMerchantId(const uint8_t* terminalId) {
    if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0)
        return terminalConfig_getMainMerchantId();
    if (strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0)
        return terminalConfig_getChargeMerchantId();
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            return terminalConfig_getSubMerchantId(i);
        }
    }
    return (uint8_t*)NULL;
}
const uint8_t* terminalConfig_getAllTransactionsFileName(const uint8_t* terminalId) {
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "terminalId: %s", terminalId);
    if (
        (strcmp(terminalId, terminalConfig_getMainTerminalId()) == 0) ||
        (strcmp(terminalId, terminalConfig_getChargeTerminalId()) == 0)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "%s", terminalConfig_getMainAllTransactionsFileName());
        return terminalConfig_getMainAllTransactionsFileName();
    }
    int i;
    for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
        if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "%s", terminalConfig_getSubAllTransactionsFileName(i));
            return terminalConfig_getSubAllTransactionsFileName(i);
        }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
    return (uint8_t*)NULL;
}
// const uint8_t* terminalConfig_getMerchantShiftsFileName(const uint8_t* terminalId) {
//     if (strcmp(terminalConfig_getMainTerminalId(), terminalId) == 0 ||
//         strcmp(terminalConfig_getChargeTerminalId(), terminalId) == 0) {
//         debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "%s", terminalConfig_getMainShiftFileName());
//         return terminalConfig_getMainShiftFileName();
//     }
//
//     int i;
//     for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
//         if (strcmp(terminalConfig_getSubTerminalId(i), terminalId) == 0) {
//             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "%s", terminalConfig_getSubShiftFileName(i));
//             return terminalConfig_getSubShiftFileName(i);
//         }
//     }
//     return (uint8_t*)NULL;
// }
// Shift* terminalConfig_getMerchantCurrentShift(const char* szTerminalID) {//terminalConfig_getShift
// 	if (*szTerminalID == '\0') {
// 		return (Shift*)NULL;
// 	}
// 	if ((strcmp(terminalConfig_getMainTerminalId(), szTerminalID) == 0) || (strcmp(terminalConfig_getChargeTerminalId(), szTerminalID) == 0)) {
// 		return &mainShift;
// 	}
//
// 	int i;
// 	for (i = 0; i < terminalConfig_getSubLengthBusinessId(); i++) {
// 		if (strcmp(terminalConfig_getSubTerminalId(i), szTerminalID) == 0) {
// 			return &subShift[i];
// 		}
// 	}
// 	return (Shift*)NULL;
// }
//==============================================================================================================================================================

void terminalConfig_resetMainTerminalId() {
    businessId_resetTerminalId(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantId() {
    businessId_resetMerchantId(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantName() {
    businessId_resetMerchantName(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantAddress() {
    businessId_resetMerchantAddress(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantPhoneNumber() {
    businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainMerchantPostalCode() {
    businessId_resetMerchantPostalCode(&terminalConfig.businessId.main);
}
void terminalConfig_resetMainBusinessId() {
    terminalConfig_resetMainTerminalId();
    terminalConfig_resetMainMerchantId();
    terminalConfig_resetMainMerchantName();
    terminalConfig_resetMainMerchantAddress();
    terminalConfig_resetMainMerchantPhoneNumber();
    terminalConfig_resetMainMerchantPostalCode();
}
//===============================================================================================================================================
void terminalConfig_resetChargeTerminalId() {
    businessId_resetTerminalId(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantId() {
    businessId_resetMerchantId(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantName() {
    businessId_resetMerchantName(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantAddress() {
    businessId_resetMerchantAddress(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantPhoneNumber() {
    businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeMerchantPostalCode() {
    businessId_resetMerchantPostalCode(&terminalConfig.businessId.charge);
}
void terminalConfig_resetChargeBusinessId() {
    terminalConfig_resetChargeTerminalId();
    terminalConfig_resetChargeMerchantId();
    terminalConfig_resetChargeMerchantName();
    terminalConfig_resetChargeMerchantAddress();
    terminalConfig_resetChargeMerchantPhoneNumber();
    terminalConfig_resetChargeMerchantPostalCode();
}

//===============================================================================================================================================
void terminalConfig_resetSubTerminalId(int32_t index) {
    index >= 0 ? businessId_resetTerminalId(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubMerchantId(int32_t index) {
    index >= 0 ? businessId_resetMerchantId(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubMerchantName(int32_t index) {
    index >= 0 ? businessId_resetMerchantName(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubMerchantAddress(int32_t index) {
    index >= 0 ? businessId_resetMerchantAddress(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubMerchantPhoneNumber(int32_t index) {
    index >= 0 ? businessId_resetMerchantPhoneNumber(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubMerchantPostalCode(int32_t index) {
    index >= 0 ? businessId_resetMerchantPostalCode(&terminalConfig.businessId.sub[index]) : NULL;
}
void terminalConfig_resetSubBusinessId(int32_t index) {
    index >= 0 ? (
                     terminalConfig_resetSubTerminalId(index),
                     terminalConfig_resetSubMerchantId(index),
                     terminalConfig_resetSubMerchantName(index),
                     terminalConfig_resetSubMerchantPhoneNumber(index),
                     terminalConfig_resetSubMerchantAddress(index),
                     terminalConfig_resetSubMerchantPostalCode(index))
               : NULL;
}
void terminalConfig_resetAllSubBusinessId() {
    int32_t i;
    for (i = 0; i < terminalConfig_getTotalSubLengthBusinessId(); i++) {
        terminalConfig_resetSubBusinessId(i);
    }
}

//===============================================================================================================================================
void terminalConfig_setMainTerminalId(uint8_t* terminalId) {
    businessId_setTerminalId(&terminalConfig.businessId.main, terminalId);
}
void terminalConfig_setMainMerchantId(uint8_t* merchantId) {
    businessId_setMerchantId(&terminalConfig.businessId.main, merchantId);
}
void terminalConfig_setMainMerchantName(uint8_t* merchantName) {
    businessId_setMerchantName(&terminalConfig.businessId.main, merchantName);
}
void terminalConfig_setMainMerchantAddress(uint8_t* merchantAddress) {
    businessId_setMerchantAddress(&terminalConfig.businessId.main, merchantAddress);
}
void terminalConfig_setMainMerchantPhoneNumber(uint8_t* merchantPhoneNumber) {
    businessId_setMerchantPhoneNumber(&terminalConfig.businessId.main, merchantPhoneNumber);
}
void terminalConfig_setMainMerchantPostalCode(uint8_t* merchantPostalCode) {
    businessId_setMerchantPostalCode(&terminalConfig.businessId.main, merchantPostalCode);
}

//===============================================================================================================================================
void terminalConfig_setChargeTerminalId(uint8_t* terminalId) {
    businessId_setTerminalId(&terminalConfig.businessId.charge, terminalId);
}
void terminalConfig_setChargeMerchantId(uint8_t* merchantId) {
    businessId_setMerchantId(&terminalConfig.businessId.charge, merchantId);
}
void terminalConfig_setChargeMerchantName(uint8_t* merchantName) {
    businessId_setMerchantName(&terminalConfig.businessId.charge, merchantName);
}
void terminalConfig_setChargeMerchantAddress(uint8_t* merchantAddress) {
    businessId_setMerchantAddress(&terminalConfig.businessId.charge, merchantAddress);
}
void terminalConfig_setChargeMerchantPhoneNumber(uint8_t* merchantPhoneNumber) {
    businessId_setMerchantPhoneNumber(&terminalConfig.businessId.charge, merchantPhoneNumber);
}
void terminalConfig_setChargeMerchantPostalCode(uint8_t* merchantPostalCode) {
    businessId_setMerchantPostalCode(&terminalConfig.businessId.charge, merchantPostalCode);
}
//===============================================================================================================================================
void terminalConfig_setSubLengthBusinessId(int32_t subLength) {
    terminalConfig.businessId.subLength = subLength;
}
void terminalConfig_setSubTerminalId(uint8_t* terminalId, int32_t index) {
    if (!terminalId)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setTerminalId(&terminalConfig.businessId.sub[index], terminalId);
}
void terminalConfig_setSubMerchantId(uint8_t* merchantId, int32_t index) {
    if (!merchantId)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setMerchantId(&terminalConfig.businessId.sub[index], merchantId);
}
void terminalConfig_setSubMerchantName(uint8_t* merchantName, int32_t index) {
    if (!merchantName)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setMerchantName(&terminalConfig.businessId.sub[index], merchantName);
}
void terminalConfig_setSubMerchantAddress(uint8_t* merchantAddress, int32_t index) {
    if (!merchantAddress)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setMerchantAddress(&terminalConfig.businessId.sub[index], merchantAddress);
}
void terminalConfig_setSubMerchantPhoneNumber(uint8_t* merchantPhoneNumber, int32_t index) {
    if (!merchantPhoneNumber)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setMerchantPhoneNumber(&terminalConfig.businessId.sub[index], merchantPhoneNumber);
}
void terminalConfig_setSubMerchantPostalCode(uint8_t* merchantPostalCode, int32_t index) {
    if (!merchantPostalCode)
        return;
    if (index < 0)
        return;
    if (index > (BUSINESS_ID_MAXIMUM_SUB_COUNT - 1))
        return;
    businessId_setMerchantPostalCode(&terminalConfig.businessId.sub[index], merchantPostalCode);
}
//===============================================================================================================================================
uint8_t* terminalConfig_toStringMainBusinessId(uint8_t* outputString) {
    return businessId_toString(&terminalConfig.businessId.main, outputString);
}
uint8_t* terminalConfig_toStringChargeBusinessId(uint8_t* outputString) {
    return businessId_toString(&terminalConfig.businessId.charge, outputString);
}
uint8_t* terminalConfig_toStringSubBusinessId(uint8_t* outputString, int32_t index) {
    return businessId_toString(&terminalConfig.businessId.sub[index], outputString);
}
//===============================================================================================================================================
int32_t terminalConfig_getCurrentMainAndSubBusinessId(BusinessId outputBusinessId[], int32_t* outputBusinessIdLength) {
    uint8_t toString[200] = {0};
    bool finishedBusinessIdStatus = false;
    int32_t i = 0;
    for (i = 0; i < (1 /*Main*/ + BUSINESS_ID_MAXIMUM_SUB_COUNT); i++) {
        switch (i) {
            case 0: {
                if (terminalConfig_getMainTerminalId()) {
                    businessId_setTerminalId(&outputBusinessId[i], terminalConfig_getMainTerminalId());
                    businessId_setMerchantId(&outputBusinessId[i], terminalConfig_getMainMerchantId());
                    businessId_setMerchantName(&outputBusinessId[i], terminalConfig_getMainMerchantName());
                    businessId_setMerchantAddress(&outputBusinessId[i], terminalConfig_getMainMerchantAddress());
                    businessId_setMerchantPhoneNumber(&outputBusinessId[i], terminalConfig_getMainMerchantPhoneNumber());
                    businessId_setMerchantPostalCode(&outputBusinessId[i], terminalConfig_getMainMerchantPostalCode());
                    //--------------------------------------------------------------------------------------------
                    memset(toString, 0, sizeof(toString));
                    businessId_toString(&outputBusinessId[i], toString);
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputBusinessId[%d]:%s", i, toString);
                    //--------------------------------------------------------------------------------------------

                } else {
                    finishedBusinessIdStatus = true;
                }
            } break;
            default: {
                if (terminalConfig_getSubTerminalId(i - 1)) {
                    businessId_setTerminalId(&outputBusinessId[i], terminalConfig_getSubTerminalId(i - 1));
                    businessId_setMerchantId(&outputBusinessId[i], terminalConfig_getSubMerchantId(i - 1));
                    businessId_setMerchantName(&outputBusinessId[i], terminalConfig_getSubMerchantName(i - 1));
                    businessId_setMerchantAddress(&outputBusinessId[i], terminalConfig_getSubMerchantAddress(i - 1));
                    businessId_setMerchantPhoneNumber(&outputBusinessId[i], terminalConfig_getSubMerchantPhoneNumber(i - 1));
                    businessId_setMerchantPostalCode(&outputBusinessId[i], terminalConfig_getSubMerchantPostalCode(i - 1));
                    //--------------------------------------------------------------------------------------------
                    memset(toString, 0, sizeof(toString));
                    businessId_toString(&outputBusinessId[i], toString);
                    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputBusinessId[%d]:%s", i, toString);
                    //--------------------------------------------------------------------------------------------

                } else {
                    finishedBusinessIdStatus = true;
                }
            } break;
        }
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "-------------------------------------------------------------------");
        if (finishedBusinessIdStatus == true) {
            break;
        }
    }
    *outputBusinessIdLength = i;
    return i;
}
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

void terminalConfig_security_setPinKey(const uint8_t* const pinKey) {
    string_hasContent(pinKey) ? strncpy(terminalConfig.security.key.pin, pinKey, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.key.mac, pinKey)) : NULL;
}
const uint8_t* const terminalConfig_security_getPinKey() {
    return terminalConfig.security.key.pin;
}
void terminalConfig_security_setMacKey(const uint8_t* const macKey) {
    string_hasContent(macKey) ? strncpy(terminalConfig.security.key.mac, macKey, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.key.mac, macKey)) : NULL;
}
const uint8_t* const terminalConfig_security_getMacKey() {
    return terminalConfig.security.key.mac;
}
void terminalConfig_security_setTestKey(const uint8_t* const testKey) {
    string_hasContent(testKey) ? strncpy(terminalConfig.security.key.test, testKey, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.key.test, testKey)) : NULL;
}
const uint8_t* const terminalConfig_security_getTestKey() {
    return terminalConfig.security.key.test;
}
void terminalConfig_security_setMasterKey(const uint8_t* const masterKey) {
    string_hasContent(masterKey) ? strncpy(terminalConfig.security.key.master, masterKey, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.key.master, masterKey)) : NULL;
}
const uint8_t* const terminalConfig_security_getMasterKey() {
    return terminalConfig.security.key.master;
}
void terminalConfig_security_setDataKey(const uint8_t* const dataKey) {
    string_hasContent(dataKey) ? strncpy(terminalConfig.security.key.data, dataKey, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.key.data, dataKey)) : NULL;
}
const uint8_t* const terminalConfig_security_getDataKey() {
    return terminalConfig.security.key.data;
}

void terminalConfig_security_setStatusOfGettingKey(bool statusOfGettingKey) {
    terminalConfig.security.key.statusOfGettingKey = statusOfGettingKey;
}
bool terminalConfig_security_getStatusOfGettingKey() {
    return terminalConfig.security.key.statusOfGettingKey;
}

void terminalConfig_security_setPasswordSupport(const uint8_t* const supportPassword) {
    string_hasContent(supportPassword) ? strncpy(terminalConfig.security.password.support, supportPassword, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.password.support, supportPassword)) : NULL;
}
const uint8_t* const terminalConfig_security_getPasswordSupport() {
    return terminalConfig.security.password.support;
}
void terminalConfig_security_setPasswordMerchant(const uint8_t* const merchantPassword) {
    string_hasContent(merchantPassword) ? strncpy(terminalConfig.security.password.merchant, merchantPassword, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.security.password.merchant, merchantPassword)) : NULL;
}
const uint8_t* const terminalConfig_security_getPasswordMerchant() {
    return terminalConfig.security.password.merchant;
}

//==================================================================================================================================
void terminalConfig_transactionSetting_setCurrentTraceNumber(int32_t traceNumber) {
    traceNumber > 0 ? terminalConfig.transactionSetting.currentTraceNumber = traceNumber : NULL;
}
int32_t terminalConfig_transactionSetting_getCurrentTraceNumber() {
    return terminalConfig.transactionSetting.currentTraceNumber;
}
void terminalConfig_transactionSetting_resetCurrentTraceNumber() {
    terminalConfig_transactionSetting_setCurrentTraceNumber(0);
    terminalConfig_save();
}
//==================================================================================================================================
void terminalConfig_netSetting_setConnectionType(int8_t connectionType) {
    (TERMINAL_CONFIG_CONNECTION_TYPE_BEGIN < connectionType && connectionType < TERMINAL_CONFIG_CONNECTION_TYPE_END)
        ? terminalConfig.netSetting.connectionType = connectionType
        : NULL;
}
int8_t terminalConfig_netSetting_getConnectionType() {
    return terminalConfig.netSetting.connectionType;
}
void terminalConfig_netSetting_setNetworkMode(int8_t networkMode) {
    (TERMINAL_CONFIG_NETWORK_MODE_BEGIN < networkMode && networkMode < TERMINAL_CONFIG_NETWORK_MODE_END)
        ? terminalConfig.netSetting.networkMode = networkMode
        : NULL;
}
int8_t terminalConfig_netSetting_getNetworkMode() {
    return terminalConfig.netSetting.networkMode;
}
void terminalConfig_netSetting_setSslStatus(bool sslStatus) {
    terminalConfig.netSetting.sslStatus = sslStatus;
}
bool terminalConfig_netSetting_getSslStatus() {
    return terminalConfig.netSetting.sslStatus;
}
//==================================================================================================================================
void terminalConfig_netSetting_gprs_setIp(const uint8_t* const ip) {
    // string_hasContent(ip)
    //     ? strncpy(terminalConfig.netSetting.gprs.ip, ip, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(terminalConfig.netSetting.gprs.ip, ip))
    //     : NULL;
    string_hasContent(ip) ? gprs_setIp(&terminalConfig.netSetting.gprs, ip) : NULL;
}
const uint8_t* const terminalConfig_netSetting_gprs_getIp() {
    // return terminalConfig.netSetting.gprs.ip;
    return gprs_getIp(&terminalConfig.netSetting.gprs);
}
void terminalConfig_netSetting_gprs_setPort(uint16_t port) {
    // (port > 0)
    //     ? (terminalConfig.netSetting.gprs.port = port)
    //     : NULL;
    port > 0 ? gprs_setPort(&terminalConfig.netSetting.gprs, port) : NULL;
}
uint16_t terminalConfig_netSetting_gprs_getPort() {
    // return terminalConfig.netSetting.gprs.port;
    return gprs_getPort(&terminalConfig.netSetting.gprs);
}
//==================================================================================================================================

TODOVAR(If you put function header in.h file, it will be not compiiled)
bool terminalConfig_saveAtAllTransactions(Transaction* thisTransaction) {
    bool result = false;
    //=========================================================================================================
    if (!thisTransaction || string_isEmpty(thisTransaction->terminalId)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
        return result;
    }
    //=========================================================================================================
    const uint8_t* fileName = terminalConfig_getAllTransactionsFileName(thisTransaction->terminalId);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "fileName: %s", fileName);
    if (string_isEmpty(fileName)) {
        debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "");
        return result;
    }
    //=========================================================================================================
    // TODO(must be implemented correctly)

    // if (merchant_detectIsDuplicateTransactionByReferenceNumber(thisTransaction) == true) {
    //     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
    //     return true;
    // }
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_FILE_MANAGEMENT_VALUE, __FILE__, __func__, __LINE__, NULL, NULL);
    //====================================================================================================
    if (transaction_isFinancial(thisTransaction)) {
        Transaction transaction = {0};
        transaction_clearEncryptedPin1(&transaction, thisTransaction);
        transaction_debug(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, __FILE__, __func__,__LINE__, "transaction that want to be saved:", &transaction);
        if (fileManagement_addObjectAtTheEndOfFileByName(fileName, &transaction, sizeof(Transaction)) > 0) {
            // TODO(must be implemented correctly)
            //  if (terminalConfig_getShiftStatus()) {
            //      merchant_AddTrans2Shift(transaction);
            //  }
            result = true;
            debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "transaction added to end of file");



            
        }


        // TODO(must be implemented correctly)
        //  if (fileManagement_saveTransactionObjectWithoutPassword(fileManagement, transaction)) {
        //   #ifdef DEBUG_LEVEL_ON_CUSTOMER
        //  communicationPort_usb_string_send("merchant_SaveAllTransaction() 9", "", "");
        //  #endif
        //	merchant_AddTrans2Shift(transaction);
        //	bRes = true;
        //  }
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "result: %s", string_boolalpha(result));
    return result;
}


// size_t terminalConfig_readAllTransactionsByTerminalId(Transaction outputArray[], size_t outputArrayTotalCapacity,uint8_t *terminalId) {
//     size_t outputArrayRealLength = 0;
//     //=================================================================================================================================
//     const uint8_t* fileName = terminalConfig_getAllTransactionsFileName(terminalId);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "fileName: %s", fileName);
//     if (string_isEmpty(fileName)) {
//         return outputArrayRealLength;
//     }
//     //=================================================================================================================================
//     fileManagement_readByFileName()

//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TERMINAL_CONFIG_VALUE, "outputArrayRealLength: %ull", outputArrayRealLength);
//     return outputArrayRealLength;
// }

void terminalConfig_lastTerminalConfigDateTime_setGregorian(const DateTime* const gregorianDateTime) {
    (gregorianDateTime && dateTime_isValidDateTime(gregorianDateTime))
        ? dateTime_copy(&terminalConfig.lastTerminalConfigDateTime.gregorian, gregorianDateTime)
        : NULL;
}
const DateTime* const terminalConfig_lastTerminalConfigDateTime_getGregorian() {
    return &terminalConfig.lastTerminalConfigDateTime.gregorian;
}
void terminalConfig_lastTerminalConfigDateTime_setSolar(const DateTime* const solarDateTime) {
    (solarDateTime && dateTime_isValidDateTime(solarDateTime))
        ? dateTime_copy(&terminalConfig.lastTerminalConfigDateTime.solar, solarDateTime)
        : NULL;
}
const DateTime* const terminalConfig_lastTerminalConfigDateTime_getSolar() {
    return &terminalConfig.lastTerminalConfigDateTime.solar;
}
