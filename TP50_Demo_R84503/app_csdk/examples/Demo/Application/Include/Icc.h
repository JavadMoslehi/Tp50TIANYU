#ifndef _ICC_H
#define _ICC_H


#include "Card.h"
#include "CommandApdu.h"
#include "ResponseApdu.h"
#include"Debug.h"

typedef enum {
    ICC_SLOT_EMV = ICC_SLOT_EMV_IC,
    ICC_SLOT_SAM_1 = ICC_SLOT_SAM1,
    ICC_SLOT_SAM_2 = ICC_SLOT_SAM2,
    ICC_SLOT_NONE_EMV = ICC_SLOT_NON_EMV_IC,
} IccSlot;


#endif