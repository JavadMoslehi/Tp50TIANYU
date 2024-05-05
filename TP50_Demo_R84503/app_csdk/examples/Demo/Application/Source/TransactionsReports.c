#include "TransactionsReports.h"

bool transactionsReports_readCurrentTransaction(Transaction *outputTransaction, FileManagement *inputFileManagement) {
    return fileManagement_readObjectFromCurrentPositionToBackward(inputFileManagement, outputTransaction, sizeof(Transaction));
}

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
