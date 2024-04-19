#ifndef _MOBILEPHONEOPERATOR_H
#define _MOBILEPHONEOPERATOR_H
#include <stdbool.h>
#include <stdint.h>
#include "SystemLanguage.h"
#include "StringResource.h"
typedef enum {
    MOBILE_PHONE_OPERATOR_START = 0,
    MOBILE_PHONE_OPERATOR_MCI,
    MOBILE_PHONE_OPERATOR_MTN,
    MOBILE_PHONE_OPERATOR_RIGHTEL,
    MOBILE_PHONE_OPERATOR_END,
} MobilePhoneOperator;


#endif