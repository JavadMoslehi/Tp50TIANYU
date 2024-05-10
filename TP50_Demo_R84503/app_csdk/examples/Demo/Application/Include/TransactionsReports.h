#ifndef _TRANSACTIONSREPORTS_H
#define _TRANSACTIONSREPORTS_H


#include "Transaction.h"
#include "TerminalConfig.h"
#include "FileManagement.h"
#include"Reciept.h"
#include "UserInterface.h"

typedef int32_t(*ReprotFunction)(Transaction*thisTransaction, int32_t recieptOwner);







size_t transactionsReports_getTransactionCount(uint8_t *fileName) ;


int16_t transactionsReports_getReportWithLastTransaction(int32_t timeout) ;

int16_t transactionsReports_getReportWithFullReciept(int32_t timeout);

#endif