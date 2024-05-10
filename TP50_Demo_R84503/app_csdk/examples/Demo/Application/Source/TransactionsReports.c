#include "TransactionsReports.h"

void transactionsReports_demoTransactionOwnerAndTitleAndResult(Transaction *transaction, RecieptOwner recieptOwner, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transaction_getTransactionOwnerAndTitleAndResult(transaction, string, ARRAY_LENGTH(string), recieptOwner);
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}
void transactionsReports_demoCardNumberString(Transaction *transaction, uint16_t lineNumber) {
    uint8_t string[LCD_WIDTH + 1] = {0};
    transaction_getCardNumberString(transaction, string, ARRAY_LENGTH(string));
    userInterface_lcd_showText(ALIGN_M, lineNumber, DISP_MODE_NORMAL, string);
}

bool userinter_getConfigm(int32_t timeout) {
    bool result = false;

    switch (UIWaitKey(timeout, false)) {
        //------------------------------------------
        case UI_INPUT_ENTER:
            result = true;
            break;
        //------------------------------------------
        case UI_INPUT_CANCEL:
        case UI_INPUT_TIMEOUT:
        default:
            break;
            //------------------------------------------
    }
    return result;
}
// bool userInterface_transaction_confirmToPrint(Transaction *transaction, RecieptOwner recieptOwner, int32_t timeout) {
//     transactionsReports_demoTransactionOwnerAndTitleAndResult(transaction, recieptOwner, 0);
//     uint8_t string[200] = {0};
//     strcpy(string, transaction_getBillName(thisTransaction));
//     strcat(string, ":");
//     strcat(string, " ");
//     uint8_t outputAmountWithoutZeroes[TRANSACTION_MAXIMUM_LENGTH_OF_AMOUNT + 1] = {0};
//     transaction_getAmountWithoutLeftZeroes(outputAmountWithoutZeroes, ARRAY_LENGTH(outputAmountWithoutZeroes), transaction_getAmountTransaction(thisTransaction));
//     strcat(string, outputAmountWithoutZeroes);
//     strcat(string, " ");
//     strcat(string, STRING_RESOURCE_RIALS);
//     // bool result = (MessageBox(string, MB_ICONINFORMATION | MB_COLOR_BLUE | MB_CENTER | MB_YESNO, timeout) == TY_OK);
//     bool result = (MessageBox(string, MB_COLOR_BLUE | MB_CENTER | MB_YESNO, timeout) == TY_OK);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_USER_INTERFACE_VALUE, "result: %s", string_boolalpha(result));

//     return result;
// }

uint64_t transactionsReports_getTransactionCount(uint8_t *fileName) {
    int64_t fileSize = fileManagement_getSizeByFileName(fileName);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "fileSize: %lld", fileSize);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "transaction Size: %lld", sizeof(Transaction));
    uint64_t transactionCount = fileSize / sizeof(Transaction);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "transactionCount: %llu", transactionCount);
    return transactionCount;
}

int16_t transactionsReports_getReportWithLastTransaction(int32_t timeout) {
    int16_t result = TY_ERR;

    uint8_t *fileName = terminalConfig_getAllTransactionsFileName(terminalConfig_getMainTerminalId());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "fileName: %s", fileName);

    uint64_t transactionCount = transactionsReports_getTransactionCount(fileName);
    uint64_t readTransactions = 0;

    FileManagement *fm = NULL;
    if (fm = fileManagement_open(fileName)) {
        if (fileManagement_isSeeked(fm, 0, FILE_SEEK_FROM_END)) {  // seekToTheEndOfFile
            Transaction transaction = {0};
            if (fileManagement_readToBackward(fm, &transaction, sizeof(Transaction))) {
                readTransactions++;
                result = TY_OK;
                transaction_debug(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, __FILE__, __func__, __LINE__, "transaction read from file: ", &transaction);

                {
                    transactionsReports_demoTransactionOwnerAndTitleAndResult(&transaction, RECIEPT_OWNER_AGAIN, 0);
                    transactionsReports_demoCardNumberString(&transaction, 1);
                }

                // timer_createDelay(5 TIMER_SECONDS);
                if (userinter_getConfigm(timeout)) {
                    reciept_print(&transaction, RECIEPT_OWNER_AGAIN);
                }

                // reciept_print(&transaction, RECIEPT_OWNER_AGAIN);

            } else {
                MessageBox(STRING_RESOURCE_NO_TRANSACTION_FOUND, MB_ICONINFORMATION | MB_COLOR_YELLOW | MB_CENTER, 2 TIMER_SECONDS);
            }
        }
        fileManagement_close(fm);
        // if (result == TY_OK) {
        //     MessageBox(STRING_RESOURCE_OPERATION_SUCCESSFULL, MB_OK | MB_COLOR_GREEN | MB_CENTER, 2 TIMER_SECONDS);
        // }
    } else {
        MessageBox(STRING_RESOURCE_FILE_WAS_NOT_OPENED, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "readTransactions from file: %llu", readTransactions);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "transactionCount in file: %llu", transactionCount);
    return result;
}

int16_t transactionsReports_getReportWithFullReciept(int32_t timeout) {
    int16_t result = TY_ERR;
    uint8_t *fileName = terminalConfig_getAllTransactionsFileName(terminalConfig_getMainTerminalId());
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "fileName: %s", fileName);

    uint64_t transactionCount = transactionsReports_getTransactionCount(fileName);
    uint64_t readTransactions = 0;

    FileManagement *fm = NULL;
    if (fm = fileManagement_open(fileName)) {
        if (fileManagement_isSeeked(fm, 0, FILE_SEEK_FROM_END)) {  // seekToTheEndOfFile
            Transaction transaction = {0};
            while (fileManagement_readToBackward(fm, &transaction, sizeof(Transaction))) {
                readTransactions++;
                result = TY_OK;
                transaction_debug(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, __FILE__, __func__, __LINE__, "transaction read from file: ", &transaction);
                reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
                if (!fileManagement_isSeeked(fm, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
                    // MessageBox(STRING_RESOURCE_NO_TRANSACTION_EXIST, MB_ICONINFORMATION | MB_COLOR_YELLOW | MB_CENTER, 2 TIMER_SECONDS);
                    break;
                }
            }
        }
        fileManagement_close(fm);
        if (result == TY_OK) {
            MessageBox(STRING_RESOURCE_OPERATION_SUCCESSFULL, MB_OK | MB_COLOR_GREEN | MB_CENTER, 2 TIMER_SECONDS);
        }
    } else {
        MessageBox(STRING_RESOURCE_FILE_WAS_NOT_OPENED, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
    }
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "readTransactions from file: %llu", readTransactions);
    debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "transactionCount in file: %llu", transactionCount);
    return result;
}

// int16_t transactionsReports_findTransactionWithTraceNumber(int32_t timeout) {
//     int16_t result = TY_ERR;
//     uint8_t *fileName = terminalConfig_getAllTransactionsFileName(terminalConfig_getMainTerminalId());
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "fileName: %s", fileName);

//     uint64_t transactionCount = transactionsReports_getTransactionCount(fileName);
//     uint64_t readTransactions = 0;

//     FileManagement *fm = NULL;
//     if (fm = fileManagement_open(fileName)) {
//         if (fileManagement_isSeeked(fm, 0, FILE_SEEK_FROM_END)) {  // seekToTheEndOfFile
//             Transaction transaction = {0};
//             while (fileManagement_readToBackward(fm, &transaction, sizeof(Transaction))) {
//                 readTransactions++;
//                 result = TY_OK;
//                 transaction_debug(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, __FILE__, __func__, __LINE__, "transaction read from file: ", &transaction);
//                 reciept_print(&transaction, RECIEPT_OWNER_MERCHANT);
//                 if (!fileManagement_isSeeked(fm, fileManagement_getOffset(DIRECTION_OF_MOVE_IN_FILE_BACKWARD, sizeof(Transaction)), FILE_SEEK_FROM_CURRENT)) {
//                     // MessageBox(STRING_RESOURCE_NO_TRANSACTION_EXIST, MB_ICONINFORMATION | MB_COLOR_YELLOW | MB_CENTER, 2 TIMER_SECONDS);
//                     break;
//                 }
//             }
//         }
//         fileManagement_close(fm);
//         if (result == TY_OK) {
//             MessageBox(STRING_RESOURCE_OPERATION_SUCCESSFULL, MB_OK | MB_COLOR_GREEN | MB_CENTER, 2 TIMER_SECONDS);
//         }
//     } else {
//         MessageBox(STRING_RESOURCE_FILE_WAS_NOT_OPENED, MB_ICONERROR | MB_COLOR_RED | MB_CENTER, 2 TIMER_SECONDS);
//     }
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "readTransactions from file: %llu", readTransactions);
//     debug_sendToCoolWatcher(DEBUG_LEVEL_ON_TRANSACTIONS_REPORTS_VALUE, "transactionCount in file: %llu", transactionCount);
//     return result;
// }

/*

void merchant_ShowTransactionbyNumber(void) {
        BOOL bCheck = FALSE;
        char amttotal_QR[32] = {0};
        char amttotal_Bread[32] = {0};
        char amttotal[32] = {0}, amttotal_charge[32] = {0}, amttotal_bill[32] = {0};
        char sDatePr[64] = {0};
        char szTerminalID[9], szMerchantID[16];
        int nCounter[8] = {0};
        int nNumber;
        int ret;
        int retSum;
        struct DATE_TIME dt1;
        struct DATE_TIME dt2;
        FileManagement* pFs;
        Transaction tran_info;

        memset(&tran_info, 0, sizeof(tran_info)); //MRF_010602

        if (!ui_SelectMerchant(szTerminalID, szMerchantID, 0x00))
                return;

        tran_info.bSecondaryPrint = FALSE;
        if ((nNumber = ui_GetNumberofReport(TRUE)) == 0)
                return;

        if (nNumber > MAX_FILE_COUNT) // BUGGY: CHECK LATER
                nNumber = MAX_FILE_COUNT;

        if (0 >= (retSum = terminalConfig_showAllShiftsTransactions(nNumber, 0, 0, 0, 0, 0, szTerminalID)))
                return;

        pFs = fileManagement_open(terminalConfig_getTransactionsFileNameByTerminalId(szTerminalID));
        if (!pFs) {
            ui_ShowDlg(_DLG_SHOWANYKEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
            return;
        }

        if (!fileManagement_seek(pFs, 0, FILE_SEEK_FROM_END)) {
            fileManagement_close(pFs);
            ui_ShowDlg(_DLG_SHOWANYKEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
            return;
        }

        memset(nCounter, 0, sizeof(nCounter));
        strcpy(tran_info.szTerminalID, szTerminalID);
        strcpy(tran_info.szMerchantID, szMerchantID);
        printform_PrintReportDateHeader2(&tran_info, IDS_MERCHANT_REPORTNUMBER);

        rtc_GetCurrentDateTime(&dt1);
        common_ConvertToPersianDate(&dt1, &dt2);

        sprintf(sDatePr, "%04d/%02d/%02d", dt2.Year, dt2.Month, dt2.Day);
        printform_PrintField(IDS_PRINT_CURRENT_DATE, sDatePr);

        if (retSum == 1)
                printform_PrintLineReverse_new(res_GetString(IDS_MERCHANT_DATETIME_DETAILREPORT));

        strcpy(amttotal, "000000000000");
        strcpy(amttotal_charge, "000000000000");
        strcpy(amttotal_bill, "000000000000");
        strcpy(amttotal_QR, "000000000000");
        strcpy(amttotal_Bread, "000000000000");
        while ((ret = pv_merchant_ReceiveTransaction2(pFs, &tran_info, 0, 0)) > 0) {
                bCheck = TRUE;
                if (retSum == 1) {
                        if (_bPrinter)
                                printform_PrintPrintSettlemnet2(&tran_info);
                        else if (KEYENTER != ui_Print2Screen(&tran_info))
                                        break;
                }

                nCounter[0]++;
                switch (tran_info.cIsoMsgType) {
                        case isoSale:
                        case isoSalewID:
                        case isoOilSale:
                        case isoBuyAsanKharid:
                        case isoBuyTermeh:
                        case isoBreadCardSale: //MRF_010619
                        case isoCouponCommodityPurchase:
                        case isoEmvFinancial:
                                if (tran_info.cIsoMsgType != isoBuyAsanKharid)
                                        nCounter[1]++;
                                else
                                        nCounter[4]++;
                                {
                                        char amttmp[32] = {0};
                                        strcpy(amttmp, amttotal);

//					if (atol(tran_info.AmountMain) <= 0) //MRF_010602
//						common_AddAmounts(tran_info.Amount, amttmp, amttotal);
//					else
//						common_AddAmounts(tran_info.AmountMain, amttmp, amttotal);
                                        if (atol(tran_info.AmountMain) <= 0) {//MRF_010602
                                                if (tran_info.cIsoMsgType == isoCouponCommodityPurchase) {
//							char paidAmount[12 + 1] = { 0 };
//							couponCommodityFactor_getPaidAmount(paidAmount, tran_info.Amount, tran_info.creditAmount);
//							common_AddAmounts(paidAmount, amttmp, amttotal);
                                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal);

                                                } else {
                                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal);
                                                }
                                        } else {
                                                common_AddAmounts(tran_info.AmountMain, amttmp, amttotal);
                                        }
                                }
                                break;
                        case isoCharge:
                        case isoDirectCharge:
                                nCounter[2]++;
                                {
                                        char amttmp[32] = {0};
                                        strcpy(amttmp, amttotal_charge);
                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal_charge);
                                }
                                break;
                        case isoBillPayment:
                                nCounter[3]++;
                                {
                                        char amttmp[32] = {0};
                                        strcpy(amttmp, amttotal_bill);
                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal_bill);
                                }
                                break;
                        case isoRefundAsanKharid:
                                nCounter[5]++;
                                break;
                        case isoQrInquiry:
                                nCounter[6]++;
                                {
                                        char amttmp[32] = {0};
                                        strcpy(amttmp, amttotal_QR);
                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal_QR);
                                }
                                break;
                        case isoSubsidizedItemBuy: //MRF_010527
                                nCounter[7] += tran_info.subsidizedBreadLength;
                                {
                                        char amttmp[32] = {0};
                                        strcpy(amttmp, amttotal_Bread);
                                        common_AddAmounts(tran_info.Amount, amttmp, amttotal_Bread);
                                }
                                break;
                }

                if (retSum == 1)
                        if (!printform_printForce(FALSE, FALSE))
                                break;

                if (--nNumber == 0)
                        break;

                if (!fileManagement_seek(pFs, 0 - sizeof(tran_info), FILE_SEEK_FROM_CURRENT))
                        break;
        }

        //PRINT SAR'JAM
        if (bCheck)
        {
                char sTmp[22] = {0};

                printform_PrintLineReverse_new(res_GetString(IDS_MERCHANT_DATETIME_TOTALREPORT));

                sprintf(sTmp, "%u", nCounter[0]);
                printform_PrintAmount(IDS_REPORTS_ALL_TRANSACTIONS, sTmp, 0);

                sprintf(sTmp, "%d", nCounter[1]);
                printform_PrintAmount(IDS_REPORTS_ALL_SALES, sTmp, 0);

                if(m_MerchantInfo.algorithmType == ALGOTYPE_ASANKHARID) //MRF_010602
                {
                        sprintf(sTmp, "%d", nCounter[4]);
                        printform_PrintAmount(IDS_MENU_SPECIAL_SERVICES_ASAN_KHATID, sTmp, 0);

                        memset(&sTmp, 0, sizeof(sTmp));
                        sprintf(sTmp, "%d", nCounter[5]);
                        printform_PrintAmount(IDS_MENU_SPECIAL_SERVICES_REVERS_FROM_BUY, sTmp, 0);
                }

                printform_PrintAmount(IDS_REPORTS_ALL_SALE_AMOUNTS, amttotal, 0);

                //MRF_010527
                if(m_MerchantInfo.algorithmType == ALGOTYPE_BUY_BREAD_ITEMS) //MRF_010602
                {
                        sprintf(sTmp, "%d", nCounter[7]);
                        printform_PrintAmount(IDS_BREAD_COUNT, sTmp, 0);
                        printform_PrintAmount(IDS_MSG_TOTAL_BREAD_AMOUNT, amttotal_Bread, 0);
                }

                sprintf(sTmp, "%d", nCounter[6]);
                printform_PrintAmount(IDS_MENU_CUSTOMER_QR_PURCHASE, sTmp, 0);
                printform_PrintAmount(IDS_MSG_TOTAL_AMOUNT_QR, amttotal_QR, 0);

                sprintf(sTmp, "%d", nCounter[2]);
                printform_PrintAmount(IDS_REPORTS_ALL_CHARGES, sTmp, 0);
                printform_PrintAmount(IDS_REPORTS_ALL_CHARGE_AMOUNTS, amttotal_charge, 0);

                sprintf(sTmp, "%d", nCounter[3]);
                printform_PrintAmount(IDS_REPORTS_ALL_BIILPAYMENTS, sTmp, 0);
                printform_PrintAmount(IDS_REPORTS_ALL_BILL_AMOUNTS, amttotal_bill, 0);

                //TOTAL BUY + BREAD  //MRF_010527
                common_AddAmounts(amttotal, amttotal_Bread, amttotal);
                printform_PrintAmountNew(IDS_TOTAL_AMOUNT_BUYS, amttotal, 0);

                printer_PrintLogo(0);
                printform_printBrandFooter();
                printform_printForce(TRUE, FALSE);

                if (!printform_printForce(FALSE, FALSE))
                        ui_ShowDlg(_DLG_SHOWNOSLEEP, 1, IDS_PRINTING_FAILED);
        }
        else
        {
                ui_ShowDlg(_DLG_SHOWANYKEY, 2, IDS_TRANSACTION_NOT_FOUND1, IDS_TRANSACTION_NOT_FOUND2);
                printform_PrintLineResource(IDS_MERCHANT_REPORTDATE_NOTFOUND, 'C');
                printform_printBrandFooter();
                printform_printForce(TRUE, FALSE);
                if (!printform_printForce(FALSE, FALSE)) {
                        ui_ShowDlg(_DLG_SHOWNOSLEEP, 1, IDS_PRINTING_FAILED);
                }
        }

        fileManagement_close(pFs);
}

*/
