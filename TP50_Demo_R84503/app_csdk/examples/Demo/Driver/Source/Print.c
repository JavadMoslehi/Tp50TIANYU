//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：Print.c
// 其它说明：打印机相关功能
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------

#include "Print.h"

#include "Common.h"
#include "Drv.h"
#include "Language.h"
#include "LanguageProcess.h"
#include "LibSysApi.h"
#include "Menu.h"
#include "MessageBox.h"
#include "Trade.h"
#include "TradeRecord.h"

//-----------------------------------------------------------------------------
// 名称：Lib_PrintBuf
// 功能：打印机打印一行字符串
// 参数：ucMode     - in -  打印模式  0:左对齐, 1:居中对齐, 2:右对齐
//       pucBuf     - in -  待打印的字符串
//       uiLen      - in -  待打印的字符串长度，长度为0则打印空行，超出边界则只打印边界内的字符
// 返回：
// 说明：
//-----------------------------------------------------------------------------
#define LTP_MAX_DOT 384

int Lib_PrintBuf(char *buf, unsigned long len) {
    char ucTemp[256] = {0};
    memcpy(ucTemp, buf, len);
    Lib_PrnStr((unsigned char *)ucTemp);
    return 0;
}
//-----------------------------------------------------------------------------
// 名称：tphPrintStr
// 功能：打印机打印一行字符串
// 参数：ucMode     - in -  打印模式  0:左对齐, 1:居中对齐, 2:右对齐
//       pucBuf     - in -  待打印的字符串
//       uiLen      - in -  待打印的字符串长度，长度为0则打印空行，超出边界则只打印边界内的字符
// 返回：
// 说明：
//-----------------------------------------------------------------------------
int Lib_PrintStr(unsigned char ucMode, unsigned char *pucBuf, unsigned long uiLen) {
    return Lib_PrnStrEx(ucMode, (char *)pucBuf, uiLen);
}

int PrintBmp(char *pscFileName) {
    int fd;
    int ulBmpSize;
    unsigned char *pucBmpBuff;

    fd = Lib_FileOpen(pscFileName, LFS_O_RDONLY);
    if (fd < 0) {
        return TY_ERR;
    }
    ulBmpSize = Lib_FileSize(pscFileName);
    pucBmpBuff = (unsigned char *)Lib_malloc(ulBmpSize);
    if (pucBmpBuff == NULL) {
        return TY_ERR;
    }
    memset(pucBmpBuff, 0, ulBmpSize);
    Lib_FileSeek(fd, 0, LFS_SEEK_SET);
    Lib_FileRead(fd, pucBmpBuff, ulBmpSize);
    Lib_FileClose(fd);
    Lib_PrnBmp(pucBmpBuff);
    Lib_free(pucBmpBuff);
    return TY_OK;
}

int PrintBmpEx(unsigned short usStartX, char *pscFileName) {
    int fd;
    int ulBmpSize;
    unsigned char *pucBmpBuff;

    fd = Lib_FileOpen(pscFileName, LFS_O_RDONLY);
    if (fd < 0) {
        return TY_ERR;
    }
    ulBmpSize = Lib_FileSize(pscFileName);
    pucBmpBuff = (unsigned char *)Lib_malloc(ulBmpSize);
    if (pucBmpBuff == NULL) {
        return TY_ERR;
    }
    memset(pucBmpBuff, 0, ulBmpSize);
    Lib_FileSeek(fd, 0, LFS_SEEK_SET);
    Lib_FileRead(fd, pucBmpBuff, ulBmpSize);
    Lib_FileClose(fd);
    Lib_PrnBmpEx(usStartX, pucBmpBuff);
    Lib_free(pucBmpBuff);
    return TY_OK;
}

#define PRINT_ONELINE_BUF_LEN 1024  // 打印单行数据最大值
int PrintReceipt(void) {
    int iRc = 0;
    unsigned char aucPrintBuf[PRINT_ONELINE_BUF_LEN + 1] = {0};  // 打印缓存
    unsigned short usLen = 0;
    unsigned char aucTimeBcd[7];
    unsigned char aucTimeStr[12];

    Lib_PrnOpen();

Again:
    Lib_PrnSetSpace(2);

    PrintBmp("printlogo.bmp");

    Lib_PrnSetFont(FONT24, 2, 2);
    // 签购单标题
    iRc = Lib_PrintStr(ALIGN_M | PRINT_REVERSE, (unsigned char *)TIP_RECEIPT, strlen(TIP_RECEIPT));
    if (TY_OK != iRc) {
        return iRc;
    }
    iRc = Lib_PrintStr(ALIGN_M, (unsigned char *)" ", 1);

    // 走纸1mm
    //  tphPaperForward(1000);

    Lib_PrnSetFont(FONT24, 1, 1);

    // 商户名
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));

    sprintf((char *)aucPrintBuf, "%s %s", TIP_MERCHANT_ID, "Wal_Mart");
    iRc = Lib_PrintStr(ALIGN_L, aucPrintBuf, strlen((char *)aucPrintBuf));
    // 商户编号
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %s", TIP_MERCHANT_NO, "804020101");
    iRc = Lib_PrintStr(ALIGN_L, aucPrintBuf, strlen((char *)aucPrintBuf));
    // 终端编号
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %s", TIP_TERMINAL_ID, "12345678");
    iRc = Lib_PrintStr(ALIGN_L, aucPrintBuf, strlen((char *)aucPrintBuf));
    // 操作员
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    sprintf((char *)aucPrintBuf, "%s %s", TIP_CASHIER_NO, "01");
    iRc = Lib_PrintStr(ALIGN_L, aucPrintBuf, strlen((char *)aucPrintBuf));

    // Lib_PrnSetFont(FONT16, 2, 3);
    // 消费模式
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    switch (globalTradeRecord.ulOpCode) {
        case TT_CONSUMPTION:
            sprintf((char *)aucPrintBuf, "%s %s", TIP_PAY_TYPE, TIP_PAY_CARD);
            break;
        case TT_QR_CONSUMPTION:
            sprintf((char *)aucPrintBuf, "%s %s", TIP_PAY_TYPE, TIP_PAY_SCAN);
            break;
        default:
            sprintf((char *)aucPrintBuf, "%s %s", TIP_PAY_TYPE, TIP_PAY_UNKNOW);
            break;
    }
    iRc = Lib_PrintStr(ALIGN_L, aucPrintBuf, strlen((char *)aucPrintBuf));

    Lib_PrnSetFont(FONT24, 1, 1);
    // 金额
    unsigned char aucTemp[20];
    memset(aucTemp, 0, sizeof(aucTemp));
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, globalTradeRecord.aucSum, 6);
    BcdSum2AscSum(aucPrintBuf, (char *)aucTemp);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_TOTAL, strlen(TIP_TOTAL));
    sprintf((char *)aucPrintBuf, " %s", aucTemp);
    iRc = Lib_PrintStr(ALIGN_M, aucPrintBuf, strlen((char *)aucPrintBuf));

    Lib_PrnSetFont(FONT24, 1, 1);
    // 日期时间 DATE/TIME:
    Lib_GetDateTime(aucTimeBcd);
    BcdToAsc(aucTimeBcd, (char *)aucTimeStr, 6);
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    memcpy(aucPrintBuf, "2020-01-01 00:00:00", strlen("2020-01-01 00:00:00"));
    aucPrintBuf[2] = aucTimeStr[0];
    aucPrintBuf[3] = aucTimeStr[1];

    aucPrintBuf[5] = aucTimeStr[2];
    aucPrintBuf[6] = aucTimeStr[3];

    aucPrintBuf[8] = aucTimeStr[4];
    aucPrintBuf[9] = aucTimeStr[5];

    aucPrintBuf[11] = aucTimeStr[6];
    aucPrintBuf[12] = aucTimeStr[7];

    aucPrintBuf[14] = aucTimeStr[8];
    aucPrintBuf[15] = aucTimeStr[9];

    aucPrintBuf[17] = aucTimeStr[10];
    aucPrintBuf[18] = aucTimeStr[11];

    iRc = Lib_PrintStr(ALIGN_L, (unsigned char *)TIP_DATE_TIME, strlen(TIP_DATE_TIME));
    iRc = Lib_PrintStr(ALIGN_M, aucPrintBuf, strlen((char *)aucPrintBuf));

    // 商户存根
    memset(aucPrintBuf, 0, sizeof(aucPrintBuf));
    usLen = strlen(TIP_PURCHASE);
    iRc = Lib_PrintStr(ALIGN_M, (unsigned char *)TIP_PURCHASE, usLen);
    if (TY_OK != iRc) {
        return iRc;
    }

    // 打印完成关闭打印机
    iRc = Lib_PrnClose();
    if (iRc == TYERR_TPH_NO_PAPER) {
        char aucDispBuffer[128] = {0};

        memset(aucDispBuffer, 0x00, sizeof(aucDispBuffer));
        sprintf((char *)aucDispBuffer, "%s\n %s", TIP_PRN_PAPER_OUT, TIP_PRN_PAPER_ADD);
        iRc = MessageBox(aucDispBuffer, MB_COLOR_YELLOW | MB_CENTER | MB_ICONQUESTION, 60000);
        if (iRc == UI_INPUT_ENTER) {
            UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
            UITextAlign(ALIGN_M, LCD_OP_Y_S, DISP_MODE_NORMAL, TIP_PRINTING);
            Lib_PrnOpen();
            goto Again;
        }
    }

    return TY_OK;
}
