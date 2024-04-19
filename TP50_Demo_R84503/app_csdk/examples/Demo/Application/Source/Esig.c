//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������������ϸ˵���˳����ļ���ɵ���Ҫ���ܣ�������ģ������Ľӿڣ����
// ֵ��ȡֵ��Χ�����弰������Ŀ��ơ�˳�򡢶����������ȹ�ϵ
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Esig.h"

#include "Common.h"
#include "Key.h"
#include "Language.h"
#include "Print.h"
#include "UI.h"

#if 0
#define LOG_DEBUG(fmt, ...)                                              \
    do {                                                                 \
        TRACE("[DBG]-->[%s]: " fmt "\r\n", __FUNCTION__, ##__VA_ARGS__); \
    } while (0)
#else
#define LOG_DEBUG(fmt, ...)
#endif

//-----------------------------------------------------------------------------
// ���ƣ�UIEsigTest
// ���ܣ�����ǩ������
// ������iTimeout:��ʱʱ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
int UIEsigTest(void) {
    unsigned char key = KB_NULL;
    unsigned char esignData[1024] = {0};
    char *tipInfo = NULL;
    int timeout = 60000;
    int ret = TY_OK;

    // UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_TOUCH_SCR_CALIB);

    ret = Lib_TsGetESignData(esignData, "12345678", timeout);
    if (ret != TY_OK) {
        tipInfo = TIP_SIGN_ERR;
        goto Result;
    }

    while (true) {
        // ����
        Lib_LcdClrfRect(0, 0, LCD_W, LCD_H);
        ret = Lib_PrnOpen();
        if (ret != TY_OK) {
            tipInfo = TIP_PRN_OPEN_FAIL;
            goto Result;
        }

        UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, TIP_PRN_PRINTING);
        ret = Lib_PrnEsig(esignData);
        if (ret != TY_OK) {
            tipInfo = TIP_SIGN_FAIL;
            Lib_PrnClose();
            goto Result;
        }

        ret = Lib_PrnClose();
        if (ret == TY_OK) {
            tipInfo = TIP_SIGN_SUCC;
            goto Result;
        } else if (ret == TYERR_TPH_NO_PAPER) {
            Lib_LcdClrfRect(0, 0, LCD_W, LCD_H);
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, TIP_PRN_PAPER_OUT);
            UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, TIP_PRN_PAPER_ADD);
            UITextAlign(ALIGN_M, 5, DISP_MODE_NORMAL, TIP_CANCEL_EXIT);
            while (1) {
                key = Lib_KbGetKey();
                if (key == KB_CANCEL) {
                    // ֱ���˳�����ʾ�κ���Ϣ
                    tipInfo = NULL;
                    goto Result;
                } else if (key == KB_ENTER) {
                    Lib_LcdClrfRect(0, 0, LCD_W, LCD_H);
                    UITextAlign(ALIGN_M, 4, DISP_MODE_NORMAL, TIP_PRN_PRINTING);
                    break;
                }
            }
        } else {
            // ��������
            tipInfo = TIP_PRN_ERR;
            break;
        }
    }

Result:
    if (tipInfo != NULL) {
        Lib_LcdClrfRect(0, 0, LCD_W, LCD_H);
        UITextAlign(ALIGN_M, MAX_COM_LINES - 2, DISP_MODE_NORMAL, tipInfo);
        UIWaitKey(2000, 1);
    }
    return ret;
}

//-----------------------------------------------------------------------------
// ���ƣ�UICalibScreen
// ���ܣ���ĻУ׼
// ������timeout:��ʱʱ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UICalibScreen(int timeout) {
    UISetBarRefreshFlag(0);
    Lib_TsCalibrate();
    UISetBarRefreshFlag(1);
    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�UIPrintEsig
// ���ܣ���ӡ��ǩ
// ������timeout:��ʱʱ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short UIPrintEsig(int timeout) {
    UISetBarRefreshFlag(0);
    UIEsigTest();
    UISetBarRefreshFlag(1);
    return TY_OK;
}
