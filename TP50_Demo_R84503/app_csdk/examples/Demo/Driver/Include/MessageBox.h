//------------------------------------------------------------------------------------------------------------------------------ 
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：MessageBox.h
// 其它说明：消息提示框功能
// 当前版本：   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef  __MESSAGEBOX_H__
#define  __MESSAGEBOX_H__

#include "LibApi.h"
#include "Drv.h"

//-----------------------------------------------------------------------------
//宏定义
//-----------------------------------------------------------------------------

//响应按键：MB_ANYKEY（任意键）、MB_YESNO（确认键 和 取消键）
#define MB_NOKEY                    0x00//无需按键
#define MB_OK                       0x01//暂未使用
#define MB_YESNO                    0x02//暂未使用
#define MB_ANYKEY                   0x04//任意键返回键值
#define MB_KEY0KEY1                 0x08//暂未使用

//暂未使用：消息框类型：MB_ICONERROR（错误框）、MB_ICONQUESTION（提问框）、MB_ICONINFORMATION（信息框）
#define MB_ICONERROR                0x00000010
#define MB_ICONQUESTION             0x00000020
#define MB_ICONINFORMATION          0x00000040

//对齐方式：MB_LEFT（左）、MB_RIGHT（右）、MB_CENTER（中）
#define MB_LEFT				        0x00000100
#define MB_RIGHT                    0x00000200
#define MB_CENTER                   0x00000400

//暂未使用：字符颜色：MB_COLOR_RED（红）、MB_COLOR_GREEN（绿）、MB_COLOR_BLUE（蓝）
#define MB_COLOR_RED                0x00001000
#define MB_COLOR_GREEN              0x00002000
#define MB_COLOR_BLUE               0x00004000
#define MB_COLOR_YELLOW             0x00008000

#define MB_TITLE                    0x00010000

#define IDYES               		6
#define IDNO                		7

//-----------------------------------------------------------------------------
//函数声明
//-----------------------------------------------------------------------------

int MessageBox(char* pcDisp, unsigned int uiType, int iTimeDly);

#endif

