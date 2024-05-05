#ifndef _THELASTTRANSACTION_H
#define _THELASTTRANSACTION_H
#include <stdint.h>
#include <stdbool.h>
#include "Debug.h"
#include "Operator.h"
#include "LibString.h"

typedef struct {
    uint8_t dataTime[14 + 1];
    uint8_t title[100 + 1];
    uint8_t operationType1[1 + 1];
    uint8_t operationType1Amount[12 + 1];
    uint8_t operationType2[1 + 1];
    uint8_t operationType2Amount[12 + 1];
    uint8_t rfu[6 + 1];
} TheLastTransaction;


TheLastTransaction* theLastTransaction_reset(TheLastTransaction* __this__) ;

void theLastTransaction_setDateTime(TheLastTransaction* __this__, uint8_t* dateTime) ;
uint8_t* theLastTransaction_getDateTime(TheLastTransaction* __this__) ;

void theLastTransaction_setTitle(TheLastTransaction* __this__, uint8_t* title) ;
uint8_t* theLastTransaction_getTitle(TheLastTransaction* __this__);
void theLastTransaction_setOperationType1(TheLastTransaction* __this__, uint8_t* operationType1);
uint8_t* theLastTransaction_getOperationType1(TheLastTransaction* __this__) ;

void theLastTransaction_setOperationType1Amount(TheLastTransaction* __this__, uint8_t* operationType1Amount) ;
uint8_t* theLastTransaction_getOperationType1Amount(TheLastTransaction* __this__) ;

void theLastTransaction_setOperationType2(TheLastTransaction* __this__, uint8_t* operationType2) ;
uint8_t* theLastTransaction_getOperationType2(TheLastTransaction* __this__) ;
void theLastTransaction_setOperationType2Amount(TheLastTransaction* __this__, uint8_t* operationType2Amount) ;
uint8_t* theLastTransaction_getOperationType2Amount(TheLastTransaction* __this__);
void theLastTransaction_setRFU(TheLastTransaction* __this__, uint8_t* rfu);
uint8_t* theLastTransaction_getRFU(TheLastTransaction* __this__) ;
size_t theLastTransaction_parseHexString(TheLastTransaction outputTheLastTransactionArray[], size_t outputTheLastTransactionArrayTotalCapacity, uint8_t* inputHexString);
uint8_t* theLastTransaction_toString(TheLastTransaction* __this__, uint8_t* outputString, size_t outputStringTotalCapacity, bool simpleFormatStatus) ;



#endif