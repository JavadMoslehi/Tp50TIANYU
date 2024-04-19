#ifndef _SERVICE_H
#define _SERVICE_H

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

#include "Debug.h"
#include "MobilePhoneOperator.h"
//=============================================================================================================================================
#define SERVICE_PURCHASE_ID_LENGTH 50
#define SERVICE_PURCHASE_AMOUNT_LENGTH 50
typedef struct {
    uint8_t id[SERVICE_PURCHASE_ID_LENGTH + 1];
    uint32_t amount[SERVICE_PURCHASE_AMOUNT_LENGTH + 1];
} PurchaseService;
//=============================================================================================================================================
#define SERVICE_NORMAL_CHARGE_CHARGE_CODE_LENGTH 16
#define SERVICE_NORMAL_CHARGE_SERIAL_CODE_LENGTH 19
#define SERVICE_NORMAL_CHARGE_AMOUNT_LENGTH 19

uint8_t providedNormalChargeAmounts[][SERVICE_NORMAL_CHARGE_AMOUNT_LENGTH+1] = {
    "10000",
    "20000",
    "50000",
    "100000",
};
typedef struct {
    uint8_t chargeCode[SERVICE_NORMAL_CHARGE_CHARGE_CODE_LENGTH + 1];
    uint8_t serialCode[SERVICE_NORMAL_CHARGE_SERIAL_CODE_LENGTH + 1];
    MobilePhoneOperator mobilePhoneOperator;
} NormalChargeService;
//=============================================================================================================================================
#define SERVICE_TOPUP_CHARGE_MOBILE_NUMBER_LENGTH 11
#define SERVICE_TOPUP_CHARGE_AMOUNT_LENGTH 12
uint8_t providedTopupChargeAmounts[][SERVICE_NORMAL_CHARGE_AMOUNT_LENGTH+1] = {
    "10000",
    "20000",
    "50000",
    "100000",
};

typedef struct {
    uint8_t mobileNumber[SERVICE_TOPUP_CHARGE_MOBILE_NUMBER_LENGTH + 1];
    uint8_t amount[SERVICE_TOPUP_CHARGE_MOBILE_NUMBER_LENGTH + 1];
} TopupChargeService;
//=============================================================================================================================================
#define SERVICE_BILL_BILL_ID_LENGTH 18
#define SERVICE_BILL_PAY_ID_LENGTH 18
#define SERVICE_BILL_AMOUNT_LENGTH 12
typedef struct {
    uint8_t id[SERVICE_BILL_BILL_ID_LENGTH + 1];
    uint8_t payId[SERVICE_BILL_PAY_ID_LENGTH + 1];
    uint8_t amount[SERVICE_BILL_AMOUNT_LENGTH + 1];
} BillService;

#endif