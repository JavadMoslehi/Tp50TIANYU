#ifndef _TRANSACTIONSREPORTS_H
#define _TRANSACTIONSREPORTS_H


#include "Transaction.h"
#include "TerminalConfig.h"
#include "FileManagement.h"
bool transactionsReports_readCurrentTransaction(Transaction *outputTransaction, FileManagement *inputFileManagement) ;



#endif