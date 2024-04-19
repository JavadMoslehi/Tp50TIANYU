//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：Power.h
// 其它说明：电源管理功能
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------

#ifndef _TY_POWER_CONTROL_H_
#define _TY_POWER_CONTROL_H_
#include "ParamManage.h"

//-----------------------------------------------------------------------------
//宏定义
//-----------------------------------------------------------------------------

//睡眠设置时间（单位秒）
#define SDK_TIME_SEC_SLEEP_MIN          0//	0表示不休眠
#define SDK_TIME_SEC_SLEEP_MAX          250
#define SDK_TIME_SEC_SLEEP_DEF          60
#define TIME_SEC_SLEEP_DEF              (GetPwrParam(E_SLEEP_TIME))

//LCD背光灯（单位秒）
#define SDK_TIME_BACKLIGHT_LCD_MIN      0//  0表示不关背光
#define SDK_TIME_BACKLIGHT_LCD_MAX      250
#define SDK_TIME_BACKLIGHT_LCD_DEF      30
#define TIME_BACKLIGHT_LCD_DEF          (GetPwrParam(E_BLACKLIGHT_TIME))

//关机时间（单位分）
#define SDK_TIME_MIN_POWER_OFF_MIN      0//	0表示不关机
#define SDK_TIME_MIN_POWER_OFF_MAX      250//   //平台最大支持90s分钟
#define SDK_TIME_MIN_POWER_OFF_DEF      60

//-----------------------------------------------------------------------------
//函数声明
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

