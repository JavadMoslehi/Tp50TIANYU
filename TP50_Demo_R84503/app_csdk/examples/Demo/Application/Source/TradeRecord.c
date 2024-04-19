//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������TradeRecord.c
// ����˵�������׼�¼��ع���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "TradeRecord.h"

#include "Common.h"
#include "Input.h"
#include "Language.h"
#include "MessageBox.h"
#include "Trade.h"

#define RECORD_FILE_NAME "Record/record.bin"

static short g_trade_count = 0;
static int fd_record = -1;

//-----------------------------------------------------------------------------
// ���ƣ�ApiInitRecord
// ���ܣ���ʼ�����׼�¼
// ������
// ���أ����׼�¼����
// ˵����
//-----------------------------------------------------------------------------
short ApiInitRecord(void) {
    int len = 0;

    // FUN_IN;

    if (Lib_FileMkdir(RECORD_FILE_NAME, 0) < 0) {
        // TRACE("ApiInitRecord Lib_FileMkdir error");
        return TY_ERR;
    }
    // ���ļ�����
    fd_record = Lib_FileOpen(RECORD_FILE_NAME, LFS_O_RDWR);
    // TRACE("open fd_record : %d", fd_record);
    if (fd_record <= 0) {
        // TRACE("open fail, create file");
        fd_record = Lib_FileOpen(RECORD_FILE_NAME, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
        if (fd_record <= 0) {
            // TRACE("Lib_FileOpen create  fail,%d", fd_record);
            return TY_ERR;
        }
        g_trade_count = 0;
        return TY_OK;
    }

    len = Lib_FileSeek(fd_record, 0, LFS_SEEK_END);
    if (len <= 0) {
        // TRACE("ApiInitRecord get size fail,%d", len);
        return TY_ERR;
    }

    if (len % sizeof(TradeRecord) == 0) {
        g_trade_count = len / sizeof(TradeRecord);
    }
    // TRACE("g_trade_count: %d", g_trade_count);

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ApiCloseRecord
// ���ܣ��رս��׼�¼
// ������
// ���أ����׼�¼����
// ˵����
//-----------------------------------------------------------------------------
short ApiCloseRecord(void) {
    int ret = 0;

    if (fd_record < 0)
        return TY_ERR;

    // FUN_IN;

    if (fd_record < 0) {
        // TRACE("Lib_FileOpen  fail,%d", fd_record);
        return TY_ERR;
    }

    ret = Lib_FileClose(fd_record);
    if (ret < 0) {
        // TRACE("Lib_FileClose  fail,%d", ret);
        return TY_ERR;
    }
    fd_record = -1;
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ApiAddRec
// ���ܣ�����һ�����׼�¼
// ������
// ���أ����׼�¼����
// ˵����
//-----------------------------------------------------------------------------
short ApiAddRec(TradeRecord *pstTradeRec) {
    // FUN_IN;
    unsigned char aucDispBuffer[64] = {0};
    int ret;
    if (fd_record < 0)
        return TY_ERR;
    if (NULL == pstTradeRec)
        return TY_ERR;
    // �����洢����������ռ�¼
    if (g_trade_count > RECORD_NUM_MAX - 1) {
        sprintf((char *)aucDispBuffer, "%s\n %s", TIP_RECORDS_FULL, TIP_ANY_TO_CONTINUE);
        MessageBox((char *)aucDispBuffer, MB_ANYKEY | MB_CENTER | MB_COLOR_YELLOW, 1000 * 5);
        g_trade_count = 0;
        ret = Lib_FileClose(fd_record);
        if (ret < 0) {
            // TRACE("ApiAddRec close error %d", ret);
            return TY_ERR;
        }
        ret = Lib_FileRemove(RECORD_FILE_NAME);
        if (ret < 0) {
            // TRACE("ApiAddRec delete error %d", ret);
            return TY_ERR;
        }
        fd_record = Lib_FileOpen(RECORD_FILE_NAME, LFS_O_RDWR | LFS_O_CREAT | LFS_O_APPEND);
        if (fd_record <= 0) {
            // TRACE("Lib_FileOpen create fail,%d", fd_record);
            return TY_ERR;
        }
    }
    

    ret = Lib_FileSeek(fd_record, g_trade_count * sizeof(TradeRecord), LFS_SEEK_SET);
    if (ret < 0) {
        // TRACE("ApiAddRec seek1 error %d", ret);
        return TY_ERR;
    }
    ret = Lib_FileWrite(fd_record, (unsigned char *)pstTradeRec, sizeof(TradeRecord));
    if (ret < 0) {
        // TRACE("ApiAddRec write fail,%d", ret);
        return TY_ERR;
    }
    ret = Lib_FileClose(fd_record);
    if (ret < 0) {
        // TRACE("ApiAddRec save fail,%d", ret);
        return TY_ERR;
    }
    g_trade_count++;

    fd_record = Lib_FileOpen(RECORD_FILE_NAME, LFS_O_RDWR);
    if (fd_record < 0) {
        // TRACE("ApiAddRec open fail,%d", fd_record);
        return TY_ERR;
    }
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ApiGetRecNumWithS
// ���ܣ����ݽ���״̬ͳ�ƽ��׼�¼����
// ������
// ���أ����׼�¼����
// ˵����
//-----------------------------------------------------------------------------
short ApiGetRecNum(void) {
    return g_trade_count;
}

//-----------------------------------------------------------------------------
// ���ƣ�ApiGetRecByIndex
// ���ܣ�����������ѯ���׼�¼
// ������pstTradeRecord-�ý�������ṹ��ָ��
//		index��������
// ���أ�TY_OK �ɹ�
// ˵����
//-----------------------------------------------------------------------------
int ApiGetRecByIndex(TradeRecord *pstTradeRec, int index) {
    int ret;
    if (index >= g_trade_count)
        return TY_ERR;

    // FUN_IN;
    ret = Lib_FileSeek(fd_record, index * sizeof(TradeRecord), LFS_SEEK_SET);
    if (ret < 0) {
        // TRACE("ApiGetRecByIndex seek2 error %d", ret);
        return TY_ERR;
    }
    ret = Lib_FileRead(fd_record, (unsigned char *)pstTradeRec, sizeof(TradeRecord));
    if (ret != sizeof(TradeRecord)) {
        // TRACE("ApiGetRecByIndex read error %d, %d", ret, sizeof(TradeRecord));
        return TY_ERR;
    }

    // TRACE("Op Code:0x%x", pstTradeRec->ulOpCode);
    // TRACE("aucDateH��%s:", pstTradeRec->aucDateH);
    // TRACE("aucSum:");

    // TRACEBUF(pstTradeRec->aucSum,6);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�ApiRecordTest
// ���ܣ���¼����
// ������
// ���أ�TY_OK �ɹ�
// ˵����
//-----------------------------------------------------------------------------

void ApiRecordTest() {
    // FUN_IN;

    // ��ʼ�����׼�¼
    ApiInitRecord();

    // ����һ�����׼�¼
    TradeRecord trade1;
    trade1.ulOpCode = TT_CONSUMPTION;
    memcpy(trade1.aucDateH, "\x12\x03", 2);
    memcpy(trade1.aucSum, "\x00\x11\x22\x33\x44\x55", 6);
    ApiAddRec(&trade1);

    TradeRecord trade2;
    trade1.ulOpCode = TT_CONSUMPTION;
    memcpy(trade2.aucDateH, "\x12\x01", 2);
    memcpy(trade2.aucSum, "\x01\x23\x45\x67\x89\x00", 6);
    ApiAddRec(&trade2);

    // ���潻�׼�¼
    ApiCloseRecord();

    // ���³�ʼ�����׼�¼
    ApiInitRecord();

    // ��ȡ���׼�¼
    int tradeCount = 0;
    tradeCount = ApiGetRecNum();
    // TRACE("tradeCount %d", tradeCount);
    for (int i = 0; i < tradeCount; i++) {
        TradeRecord tempTrade;
        ApiGetRecByIndex(&tempTrade, i);
        // TRACE("Op Code:0x%x", tempTrade.ulOpCode);
        // TRACE("aucDateH��%s:", tempTrade.aucDateH);
        // TRACE("aucSum:");

        // TRACEBUF(tempTrade.aucSum,6);
    }

    ApiCloseRecord();
    return;
}
