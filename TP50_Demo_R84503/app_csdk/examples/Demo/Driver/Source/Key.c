//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Key.c
// ����˵��������ʵ�ְ�����ع��ܴ���
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Key.h"

#include "Common.h"
#include "Drv.h"
#include "Idle.h"
#include "Input.h"
#include "ParamManage.h"
#include "Power.h"

unsigned long s_ulDelayStart = 0;   // ����Ƴ�ʼ��ʱ
unsigned long s_ulDelaySetCnt = 0;  // ����Ƽ�ʱʱ��

static unsigned char s_KbSetKey = KB_NULL;
unsigned char s_ucLcdBacklightAllOn = false;  // lcd��������Ĭ�Ϲر�

//-----------------------------------------------------------------------------
// ���ƣ�KbInit
// ���ܣ���ȡ����
// ��������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
uint8_t KbReadKey(void) {
    uint8_t ucTemp;
    uint8_t ucCode;
    int16_t sRC;
    
    Lib_WDGReloadCounter();

    // ����ⲿ�������ð���ֵ��ֱ�ӷ��أ�����ƴ����Ӣ�����뷨������
    if (KB_NULL != s_KbSetKey) {
        ucTemp = s_KbSetKey;
        s_KbSetKey = KB_NULL;
        return ucTemp;
    } else {
        ucTemp = Lib_KbGetKey();
    }

    if (KB_NULL != ucTemp && ucTemp != 0xff) {
        //======================================================================================
        BeepOn();
        //======================================================================================
        DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);
        //======================================================================================
        Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
        //======================================================================================
        s_ulDelayStart = Lib_SysGetTimer();
    } else {
        // �����ػ����������ػ�����
        sRC = PowerOffOp(60000);
        if (sRC < 0) {
            Lib_LcdDrowArea(DEFAULT_FORG_COLOR, 0, 30, 320, 140);
            Lib_LcdDrowArea(DEFAULT_BACK_COLOR, 0, 170, 320, 70);
            return KB_CANCEL;
        }

        // �����豸���ߴ���
        DeviceSleepProcess();

        // ����������ѯ����
        KbOtherQueryOp();
    }
    if (0 == Lib_SecCheck(&ucCode)) {
        Lib_MaintenanceMode();
        // Clear screen, Return to the Home menu
        // UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES-1);
        // return KB_CANCEL;
    }
    return ucTemp;
}

//-----------------------------------------------------------------------------
// ���ƣ�KbSetKey
// ���ܣ��������ð���ֵ
// ������ucKey�������õİ���ֵ
// ���أ�
// ˵��������Ӣ�ġ������������ʼ��������
//-----------------------------------------------------------------------------
void KbSetKey(unsigned char ucKey) {
    s_KbSetKey = ucKey;
}

//-----------------------------------------------------------------------------
// ���ƣ�KbWaitingKey
// ���ܣ���ȡ�������룬��ʱ�˳�
// ������unsigned int *pucSumBcd:��ȡ�İ���ֵ
//       int iTimeout:��ʱ�趨����λms
// ���أ�KB_RETURN_OK
//		 KB_RETURN_TIMEOUT
// ˵����
//-----------------------------------------------------------------------------
signed short KbWaitingKey(unsigned char *pucKey, int iTimeout) {
    if (0 == iTimeout) {
        return KB_RETURN_TIMEOUT;
    }

    unsigned long ulStartTime = Lib_SysGetTimer();
    uint8_t ucKey;

    while (true) {
        // ��ȡ��������
        ucKey = KB_NULL;
        ucKey = KbReadKey();

        if (ucKey > 0 && ucKey != 0xff) {
            if (pucKey != NULL) {
                *pucKey = ucKey;
            }
            return KB_RETURN_OK;
        }

        if (IS_TIME_OUT(ulStartTime, iTimeout)) {
            return KB_RETURN_TIMEOUT;
        }
    }
}
