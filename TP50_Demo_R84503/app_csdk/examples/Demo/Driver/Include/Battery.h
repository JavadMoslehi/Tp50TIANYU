//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：电池电量管理
// 其它说明：
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------
#ifndef _BATTERY_H_
#define _BATTERY_H_

//-----------------------------------------------------------------------------
//函数声明
//-----------------------------------------------------------------------------

void BattIconRefresh(unsigned short ucX, unsigned short ucY, unsigned char ucMode);
void BatteryTimerWork(void);
unsigned long GetPowerOffVoltage(void);
unsigned char BatteryGetBatCapacity(void);
void SetBatteryCurve(void);

#endif

