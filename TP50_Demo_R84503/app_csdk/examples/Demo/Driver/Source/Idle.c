//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Idle.c
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Idle.h"

#include "Battery.h"
#include "Common.h"
#include "DevTime.h"
#include "Drv.h"
#include "LibApi.h"
#include "LibHardwareDiagnosis.h"
#include "ParamManage.h"
#include "Power.h"

#define BEEP_TIME_DEF 25

static unsigned char s_TimeOn = 0;

extern unsigned long s_ulDelayStart;   // ����Ƴ�ʼ��ʱ
extern unsigned long s_ulDelaySetCnt;  // ����Ƽ�ʱʱ��

extern unsigned char s_ucLcdBacklightAllOn;  // lcd��������Ĭ�Ϲر�

void DispMainTimeSet(unsigned char mode) {
    if (!mode) {
        s_TimeOn = 0;
    } else {
        s_TimeOn = 1;
    }
}

unsigned char DispMainTimeGet(void) {
    return s_TimeOn;
}

//-----------------------------------------------------------------------------
// ���ƣ�SetLcdBacklightAllOn
// ���ܣ�����lcd����Ƴ���
// ������ucF FALSE �������عرգ�Ĭ�ϣ���TRUE �������ش�
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short SetLcdBacklightAllOn(unsigned char ucF) {
    if (false == ucF) {
        s_ulDelayStart = Lib_SysGetTimer();
    }
    if ((true == ucF) || (false == ucF)) {
        s_ucLcdBacklightAllOn = ucF;
    }

    return TY_OK;
}

//-----------------------------------------------------------------------------
// ���ƣ�KbLedSetDelayOff
// ���ܣ�����LCD��������ʱ��
// ������usDelaySec����λ��
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void KbLedSetDelayOff(unsigned short usDelaySec) {
    if (!usDelaySec) {
        s_ulDelaySetCnt = 0;
        return;
    }
    s_ulDelayStart = Lib_SysGetTimer();
    if (usDelaySec > SDK_TIME_BACKLIGHT_LCD_MAX) {
        s_ulDelaySetCnt = SDK_TIME_BACKLIGHT_LCD_MAX * 1000;
    } else {
        s_ulDelaySetCnt = usDelaySec * 1000;
    }
}

//
void BeepOn(void) {
    uint8_t en = 0;
    uint8_t len = sizeof(en);
    TerminalParamGet(BEEP_BIT, &en, &len);
    if (en == 0) {
        return;
    }
    //  TRACE("beep on");
    Lib_Beep(BEEP_TIME_DEF);
    return;
}

//-----------------------------------------------------------------------------
// ���ƣ�KbOtherQueryOp
// ���ܣ�����������ѯ����
// ������
// ���أ�
// ˵����ͨ����Ӧ��Ϊ����ʽ����Щ��ѵ������������������棬
//		 ������״̬����ʾ��led��״̬���ƣ��͵�������������ʱ�ȵȣ�
//-----------------------------------------------------------------------------
void KbOtherQueryOp(void) {
    static unsigned long ulUiRefreshTime = 0;
    extern unsigned char GprsIconFreshNow;
    unsigned long ulRefreTime = 2000;
    ST_TOPBAR_TIME_PARAM st_TopBar_Time = {0};
    unsigned long ucTimeSize = sizeof(ST_TOPBAR_TIME_PARAM);

    if (s_TimeOn) {
        TimeHook(0);
        AutoSyncDateTimeFun();
    }

    Lib_GetInfo(E_TIME_DISPLAY, &st_TopBar_Time, &ucTimeSize);
    if (st_TopBar_Time.uc_Switch == TOPBAR_DISP_TIME_ENABLE) {
        // When the time is displayed in the status bar, the refresh time is changed to 1s
        ulRefreTime = 1000;
    }

    if (GprsIconFreshNow) {
        ulUiRefreshTime = Lib_SysGetTimer() + ulRefreTime;
        UiRefreshNow();

        GprsIconFreshNow = 0;
    } else {
        // ״̬��ˢ��
        if (Lib_SysGetTimer() > ulUiRefreshTime) {
            ulUiRefreshTime = Lib_SysGetTimer() + ulRefreTime;
            UiRefreshNow();
        }
    }

    // ����� ���ⲿ��Դʱ�������ó�����־, �򲻹ر���
    if ((!ChargerPresence()) && (!s_ucLcdBacklightAllOn)) {
        // s_ulDelaySetCnt=0����ʾ���ر���
        if (s_ulDelaySetCnt) {
            if (IS_TIME_OUT(s_ulDelayStart, s_ulDelaySetCnt)) {
                Lib_LcdSetBrightLevel(1);  // ��������Ϊ�������
            }
        }
    } else  {// usb���ӻ���lcd�������ش�
        // ˢ������ʱ��
        DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);

        Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);
        // ˢ�±���ʱ��
        KbLedSetDelayOff(TIME_BACKLIGHT_LCD_DEF);
    }

    // ��������ѭ��
    BatteryTimerWork();
}

//-----------------------------------------------------------------------------
// ���ƣ�DevFactoryCheck
// ���ܣ�������δͨ�����豸�����ڳ���ģʽ
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void DevFactoryCheck(void) {
#if 1
    unsigned int time = Lib_SysGetTimer();
    // �ȼ��Ӳ��״̬
    while (1) {
        if ((Lib_GetHardState() & 0x01) == 0) {
            // seͨѶ�ɹ�
            break;
        }
        if (Lib_SysGetTimer() - time > 3000) {
            // SEͨѶʧ��  ֱ�ӽ���ά��ģʽ
            Lib_MaintenanceMode();
        }
    }

    // ������Ϊ���豸����ϼ���������ǿ���ڲ��Լ�
    if (GetMenuOnFlag() || (Lib_GetDevState(ID_DEV_IS_NEW) && Lib_CheckUpgradeFlag())) {
        SelfCheckTest(SELF_CHECK_MODE_MANUAL);
    } else {
        SelfCheckTest(SELF_CHECK_MODE_AUTO);
    }

#if !defined(SKD_PROD)
    if (TRUE == Lib_GetDevState(ID_DEV_IS_AGING_TEST)) {
        SelfCheckTest(SELF_CHECK_MODE_AGING);
    }
#endif
    Lib_LcdClrScreen();

    while (true) {
        if (Lib_GetDevState(ID_DEV_IS_ENTER_APP)) {
            break;
        }
        Lib_MaintenanceMode();
    }
#endif
}
