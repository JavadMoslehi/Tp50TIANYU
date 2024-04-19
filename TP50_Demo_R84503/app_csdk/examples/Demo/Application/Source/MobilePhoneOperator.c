#include "MobilePhoneOperator.h"

uint8_t mobilePhoneOperator_toString(MobilePhoneOperator mobilePhoneOperator) {
    uint8_t* string = "";
    switch (mobilePhoneOperator) {
        case MOBILE_PHONE_OPERATOR_MCI:
        string = STRING_RESOURCE_MCI;
            break;
        case MOBILE_PHONE_OPERATOR_MTN:
        string = STRING_RESOURCE_MTN;
            break;
        case MOBILE_PHONE_OPERATOR_RIGHTEL:
        string = STRING_RESOURCE_RIGHTEL;
            break;
        default:
        string = STRING_RESOURCE_UNKNOWN;
            break;
    }
        return string;
}
