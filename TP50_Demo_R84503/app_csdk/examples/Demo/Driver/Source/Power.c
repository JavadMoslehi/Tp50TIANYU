//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Power.c
// ����˵������Դ��������
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Power.h"

#include "Battery.h"
#include "Common.h"
#include "Drv.h"
#include "Idle.h"
#include "Input.h"
#include "Key.h"
#include "Language.h"
#include "LanguageProcess.h"
#include "LanguageResource.h"
#include "LibApi.h"
#include "ParamManage.h"
#include "Ui.h"

#define SLEEP_TIME 10000

extern const unsigned char IconBigBattery0[];
extern const unsigned char IconBigBattery1[];
extern const unsigned char IconBigBattery2[];
extern const unsigned char IconBigBattery3[];
extern const char testLogoPic[];

static unsigned int s_ulPowerOnDeviceTime = 0, s_ulPowerOffDeviceTime = 0;
static unsigned int s_ulPowerOnDeviceTimeOut = 0, s_ulPowerOffDeviceTimeOut = 0;
static unsigned int ulSleepTime = SLEEP_TIME;
static unsigned char g_SysPowerOnFlag = false;
static unsigned char g_CheckMenuOnFlag = false;

unsigned char g_ucPowerOffChargingFlag = 0;  // �ػ�����ʶ

unsigned char s_ucSleepEnableF = TRUE;  // �豸����ʹ��
//-----------------------------------------------------------------------------
// ���ƣ�DeviceSleepEnDisableSet
// ���ܣ��豸��������
// ������ucF��TRUE ʹ�����ߣ�Ĭ�ϣ���FALSE ��ֹ����
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void DeviceSleepEnDisableSet(unsigned char ucF) {
    s_ucSleepEnableF = ucF;
    
    if (TRUE == ucF) {
        DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�DeviceSleepEnDisableGet
// ���ܣ���ȡ�豸����ʹ�ܽ�ֹģʽ
// ������
// ���أ�TRUE ʹ�ܣ�FALSE ��ֹ
// ˵����
//-----------------------------------------------------------------------------
unsigned char DeviceSleepEnDisableGet(void) {
    return s_ucSleepEnableF;
}

//-----------------------------------------------------------------------------
// ���ƣ�PowerOffOp
// ���ܣ��ػ�����
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short PowerOffOp(int iTimeout) {
    unsigned char ucKey;
    short sRC;
    static unsigned char ucCnt = 0;
    static unsigned long s_ulStartTime = 0;
    unsigned char s_timestatus = DispMainTimeGet();

    // �κ�����£�2s�ڳ�����Դ������ػ�����
    if (PowerKeyDown()) {
        if (!s_ulStartTime) {
            s_ulStartTime = Lib_SysGetTimer();
        }

        if (!IS_TIME_OUT(s_ulStartTime, 2000)) {
            return TY_OK;
        }

        s_ulStartTime = 0;
    } else {
        s_ulStartTime = 0;
        return TY_OK;
    }

    ucCnt++;
    if (ucCnt >= 2) {
        // �ػ�
        Lib_LcdClrScreen();
        PowerOffDevice();
        return TY_OK;
    }

    while (1) {
        DispMainTimeSet(0);
        BeepOn();

        UIClearRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);
        UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, /*TIP_IS_SHUT_DOWN*/STRING_RESOURCE_CONFIRM_SHUTDOWN);
        UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, /*TIP_O_CONFIRM_X_CANCEL*/STRING_RESOURCE_CONFIRM_O_CANCEL_X);
        UIUpdataRect(0, 1, LCD_MAX_SEG, MAX_COM_LINES - 1);

        DeviceSleepEnDisableSet(false);

        while (1) {
            sRC = KbWaitingKey(&ucKey, iTimeout);

            if (KB_RETURN_OK == sRC) {
                if (KB_ENTER == ucKey) {
                    // �ػ�
                    Lib_LcdClrScreen();
                    PowerOffDevice();
                    return TY_OK;
                } else if (KB_CANCEL == ucKey) {
                    DeviceSleepEnDisableSet(TRUE);
                    ucCnt = 0;
                    // ȡ������
                    DispMainTimeSet(s_timestatus);
                    return UI_INPUT_CANCEL;
                }
            } else {
                DeviceSleepEnDisableSet(TRUE);
                ucCnt = 0;
                DispMainTimeSet(s_timestatus);
                return UI_INPUT_CANCEL;
            }
        }
    }
}

void PowerRefreshTimeOut(void) {
    s_ulPowerOnDeviceTime = Lib_SysGetTimer() + s_ulPowerOnDeviceTimeOut;
    s_ulPowerOffDeviceTime = Lib_SysGetTimer() + s_ulPowerOffDeviceTimeOut;
}

unsigned int DevicePowerOnTime(void) {
    return s_ulPowerOnDeviceTime;
}

//-----------------------------------------------------------------------------
// ���ƣ�DeviceSleepTimeReload
// ���ܣ�ˢ������ʱ��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void DeviceSleepTimeReload(unsigned long ulSleep) {
    ulSleepTime = Lib_SysGetTimer() + ulSleep;
    //dateTime_debugCurrentDateTimeInFormatYyyyMmDdHhMmSs(DEBUG_LEVEL_ON_DATE_TIME_VALUE, __FILE__, __func__, __LINE__, "CurrentDateTime: ", NULL);
}

unsigned char PowerKeyDown(void) {
    unsigned char key;
    key = Lib_GetPwrKeyStatus();
    return key;
}

// �Ƿ��ǵ�Դ������
unsigned char IsPowerKeyPowerOn(void) {
    if (Lib_GetPowerOnCause() & POWERON_CAUSE_PWRKEY) {
        return TRUE;
    } else {
        return false;
    }
}

// �Ƿ��Ǹ�λ���¿���
unsigned char IsResetPowerOn(void) {
    if (Lib_GetPowerOnCause() & POWERON_CAUSE_RESET) {
        return TRUE;
    } else {
        return false;
    }
}

unsigned char IsSysPowerOn(void) {
    return g_SysPowerOnFlag;
}

void PowerOffDevice(void) {
    Lib_ShutDown();
}

void PowerOnDevice(void) {
    g_SysPowerOnFlag = TRUE;
    // ulRecordStartTimer = SysGetTimer();     // �ػ����ʱ�䲻��
}

unsigned char GetMenuOnFlag(void) {
    return g_CheckMenuOnFlag;
}

unsigned char PowerOnDeviceDetect(void) {
    // TRACE("enter %s.\r\n", __func__);
    while (1) {
        if (PowerKeyDown()) {
            if (Lib_SysGetTimer() > DevicePowerOnTime()) {
                TRACE_LOG("device has been power on.\r\n");

                PowerOnDevice();

                Lib_Beep(50);
                while (PowerKeyDown()) {
                    if (Lib_KbGetKey() == KB_POWER_AND_ENTER)  // power+enter�����Լ�)
                    {
                        g_CheckMenuOnFlag = TRUE;
                    }
                }
                return 1;
            }
            TRACE_LOG("Hold Power On...");
        } else {
            PowerRefreshTimeOut();
            return 0;
        }
    }

    //    return 0;
}

//-------------------------------------------------------------
// ����:  ChargerPresence
// ����:  ��ȡ�������λ״̬����Ӧ��һ�㲻�ã���1:��λ��0:����λ
// ����:
// ˵��:
//-------------------------------------------------------------
unsigned char ChargerPresence(void) {
    if (IsSysPowerOn() == false) {
        return TRUE;
    }
    if (Lib_ExtPower()) {
        return TRUE;
    }

    return false;
}

//-----------------------------------------------------------------------------
// ���ƣ�PowerOnProtect
// ���ܣ���������
// ������
// ���أ�
// ˵���������������20%��������������gprsģ�鹤��������
//-----------------------------------------------------------------------------
short PowerOnProtect(void) {
    // ��ʾ��ʼ��ͼƬ, ��ʾ��ʼ��
    UIShowBMP(0, 0, "init.zip");
    UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, SYSTEM_INIT);
    // UITextAlign(ALIGN_M, MAX_COM_LINES-1, DISP_MODE_NORMAL, TIP_SYS_INIT);

    unsigned int ulStartTime = Lib_SysGetTimer();
    while (1) {
        Lib_WDGReloadCounter();
        BatteryTimerWork();

        // UIText(2*LCD_FONT_SIZE, 4, DISP_MODE_NORMAL, "CURRENT POWER:%03d", gBatLastCapacity);

        if (IS_TIME_OUT(ulStartTime, 4000)) {
            // TRACE("gBatLastCapacity=%d\n", BatteryGetBatCapacity());

            // ���״̬���͵�����ֵ����Ϊ5%���ŵ�״̬����Ϊ20%
            if ((Lib_ExtPower()) && (Lib_GetBatVoltage() > GetPowerOffVoltage())) {
                return TY_OK;
            } else if ((!(Lib_ExtPower())) && (BatteryGetBatCapacity() > 10)) {
                return TY_OK;
            } else {
                UITextAlign(ALIGN_M, 2, DISP_MODE_REVERSE, TIP_BAT_LOW_TO_CHG);
                Lib_DelayMs(2000);

                // �ػ�
                Lib_ShutDown();

                return TY_ERR;
            }
        }
    }
}

// ���ͼ�궯̬��ʾ
void PowerOffChargingDisplay(void) {
#if 0
//    unsigned char i = 1, ucY = 3, ucStartY = 10;
    unsigned int ulTimerOut = 0;
//	char capacity[100] = {0};

//	ucY = 3;
//	ucStartY = 26;

    // ������Ļ����
    Lib_LcdSetBrightLevel(1);
    // ����
    Lib_LcdClrScreen();

    g_ucPowerOffChargingFlag = 1;

    while(1)
    {
        Lib_WDGReloadCounter();

		//BatteryTimerWork();

        //�������
        if (PowerOnDeviceDetect())
        {
            Lib_LcdClrScreen();

			//���������������������10%��������������gprsģ�鹤��������
			if (TY_OK == PowerOnProtect())
			{
				break;
			}
        }

        if(false == Lib_ExtPower())
        {
            Lib_ShutDown();
        }

        if (Lib_SysGetTimer() >= ulTimerOut)
        {
            if (!Lib_GetBatChargeState())
            {
                //PowerCtrlLedChargeSplash(LED_SPLASH_SLOW);
                //�����ص���������̶���ʾ�����³��ͼƬ
//                i = 4;
//                UITextAlign(ALIGN_M, ucY, DISP_MODE_NORMAL, "CHARGED");
                UIShowBMP(0, 0, "charged.zip");

            }
            else
            {
                UIShowBMP(0, 0, "charge.zip");
//				UITextAlign(ALIGN_M, ucY, DISP_MODE_NORMAL, "CHARGING...");
            }

//			sprintf(capacity, "CURRENT POWER:%03d", gBatLastCapacity);
//			UITextAlign(ALIGN_M, ucY+1, DISP_MODE_NORMAL,capacity);
#if 0
            switch (i)
            {
                case 1:
                    ///LcdClearRect(X, Y*16, 40, 16);
                    ///LcdDrawIcon(X, Y, 40, 16, (unsigned char *)IconBigBattery0);     // �ո�
					UIIconExtend(40, ucStartY, 40, 16, (unsigned char *)IconBigBattery0);     // �ո�
                    break;
                case 2:
                    ///LcdDrawIcon(X, Y, 40, 16, (unsigned char *)IconBigBattery1);     // 1��
					UIIconExtend(40, ucStartY, 40, 16, (unsigned char *)IconBigBattery1);     // 1��
                    break;
                case 3:
                    ///LcdDrawIcon(X, Y, 40, 16, (unsigned char *)IconBigBattery2);     // 2��
					UIIconExtend(40, ucStartY, 40, 16, (unsigned char *)IconBigBattery2);     // 2��
                    break;
                case 4:
                    ///LcdDrawIcon(X, Y, 40, 16, (unsigned char *)IconBigBattery3);     // 3��
					UIIconExtend(40, ucStartY, 40, 16, (unsigned char *)IconBigBattery3);     // 3��
                    break;
                default:
                    break;
            }

            i++;
            if (i == 5)
            {
                i = 1;
            }

            ulTimerOut = SysGetTimer() + 1000;
            SysTimerRefresh();
#endif
        }
    }
#else

    Lib_PowerChargingCtrl();

    DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);
    KbLedSetDelayOff(TIME_BACKLIGHT_LCD_DEF);
    Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);

    // ���������������������10%��������������gprsģ�鹤��������
    if (TY_OK == PowerOnProtect()) {
        return;
    }
#endif
}

//-----------------------------------------------------------------------------
// ���ƣ�ChargOnly
// ���ܣ��ػ�������
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
void ChargOnly(void) {
    // �����ˣ����������豸��Ϊ�˼ӿ�����Э��¼�ֿ⣬ֱ�����������߹̼��������boot��������
    if (IsSysPowerOn()) {
        PowerOnProtect();
        return;
    }

    if (Lib_GetDevState(ID_DEV_IS_NEW)) {
        return;
    }

    // ��ʾ�ػ����ͼ��
    PowerOffChargingDisplay();
}

//-----------------------------------------------------------------------------
// ���ƣ�DeviceSleepProcess
// ���ܣ��豸��������
// ������
// ���أ�
// ˵�������������������������
//-----------------------------------------------------------------------------
void DeviceSleepProcess(void) {
    extern unsigned char s_ucSleepEnableF;

    // �Ƿ������ӵ�Դ
    if (ChargerPresence()) {
        return;
    }

    // ��ֹ����ֱ�ӷ���
    if (false == DeviceSleepEnDisableGet()) {
        return;
    }

    // ����ʱ��Ϊ0����ʾ������
    if (TIME_SEC_SLEEP_DEF == 0) {
        return;
    }

    if (Lib_SysGetTimer() < ulSleepTime) {
        return;
    }

    // TRACE("MCU stop. %d\r\n", ulSleepTime);

    Lib_SysSleep();
    // TRACE("MCU start. %d\r\n", ulSleepTime);

    Lib_WDGReloadCounter();

    PowerRefreshTimeOut();  // �����Դ������ֱ�ӹػ�

    // Refresh Sleep Time & Backlight Time
    DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);
    KbLedSetDelayOff(TIME_BACKLIGHT_LCD_DEF);

    // �ָ���Ļ����
    Lib_LcdSetBrightLevel(g_teminal_param.ucBrightLevel);

    // ���߻���֮������������Ϊ��Դ��
    KbSetKey(KB_POWER_OFF);
}

void PowerInit(void) {
    // Refresh Sleep & Time Backlight Time
    DeviceSleepTimeReload(TIME_SEC_SLEEP_DEF * 1000);
    KbLedSetDelayOff(TIME_BACKLIGHT_LCD_DEF);

    SetBatteryCurve();

    if (Lib_CheckUpgradeFlag()) {
        PowerOnDevice();
        UITextAlign(ALIGN_M, MAX_COM_LINES - 1, DISP_MODE_NORMAL, UPGRADE_SUCCESS);
        UIUpdataRect(0, 0, LCD_MAX_SEG, MAX_COM_LINES);
        Lib_DelayMs(1000);
    }

    // �ж��Ƿ�Ϊ��Դ���������Ǹ�λ���¿���
    if (IsPowerKeyPowerOn() || IsResetPowerOn()) {
        // FUN_IN;
        PowerOnDevice();
        BeepOn();
    }

    // �ػ�������
    ChargOnly();
}