//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Power.h
// ����˵������Դ��������
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef _TY_POWER_CONTROL_H_
#define _TY_POWER_CONTROL_H_
#include "ParamManage.h"
#include "StringResource.h"
//-----------------------------------------------------------------------------
//�궨��
//-----------------------------------------------------------------------------

//˯������ʱ�䣨��λ�룩
#define SDK_TIME_SEC_SLEEP_MIN          0//	0��ʾ������
#define SDK_TIME_SEC_SLEEP_MAX          250
#define SDK_TIME_SEC_SLEEP_DEF          60
#define TIME_SEC_SLEEP_DEF              (GetPwrParam(E_SLEEP_TIME))

//LCD����ƣ���λ�룩
#define SDK_TIME_BACKLIGHT_LCD_MIN      0//  0��ʾ���ر���
#define SDK_TIME_BACKLIGHT_LCD_MAX      250
#define SDK_TIME_BACKLIGHT_LCD_DEF      30
#define TIME_BACKLIGHT_LCD_DEF          (GetPwrParam(E_BLACKLIGHT_TIME))

//�ػ�ʱ�䣨��λ�֣�
#define SDK_TIME_MIN_POWER_OFF_MIN      0//	0��ʾ���ػ�
#define SDK_TIME_MIN_POWER_OFF_MAX      250//   //ƽ̨���֧��90s����
#define SDK_TIME_MIN_POWER_OFF_DEF      60

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

void ChargOnly(void);
void DeviceSleepProcess(void);
unsigned char PowerKeyDown(void);
void DeviceSleepEnDisableSet(unsigned char ucF);
unsigned char DeviceSleepEnDisableGet(void);
short PowerOffOp(int iTimeout);
void DeviceSleepTimeReload(unsigned long ulSleep);
void PowerOffDevice(void);
void PowerOnDevice(void);
unsigned char ChargerPresence(void);
unsigned char GetMenuOnFlag(void);
extern unsigned char IsPowerKeyPowerOn(void);
extern void PowerInit(void);

#endif

