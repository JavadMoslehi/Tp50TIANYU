//------------------------------------------------------------------------------------------------------------------------------ 
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：Input.h
// 其它说明：用于实现界面相关字母以及特殊字符输入
// 当前版本：   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __INPUT_H__
#define __INPUT_H__

#include "LibTypedef.h"


//-----------------------------------------------------------------------------
//宏定义
//-----------------------------------------------------------------------------

//输入模式
#define INPUT_PWD_MODE       BIT0 /* 输入密码模式时，界面上显示‘*’，正常模式显示输入信息 */
#define INPUT_MATCH_LEN      BIT1 /* 等待输入要求的信息长度 */
#define INPUT_EN_ZERO_LEN    BIT2 /* 允许在INPUT_MATCH_LEN模式下，输入长度为零 */
#define INPUT_DIGIT_MODE     BIT3 /* 输入数字模式，界面显示实际输入数字，只允许输入数字 */
#define INPUT_ZERO_ONE       BIT4 /* 输入数字0或1模式，只允许输入数字0或1 */
#define INPUT_AUTO_RETURN    BIT5 /* 输入数据达到最大长度时，自动退出 */


#define FONT_HZ_WIDTH      	24
#define FONT_ASCII_WIDTH   	12
#define ROW_HEIGTH			32		//每一行显示高度
#define LCD_LINE_CHAR_ML	20		//一行显示字符最大个数21	


//-----------------------------------------------------------------------------
//函数声明
//-----------------------------------------------------------------------------

signed short KbWaitZM(unsigned char *pucKey, int iTimeout, unsigned char ucClewY);
signed short KbWaitAsc(unsigned char *pucKey, int iTimeout, unsigned char ucClewY);


#endif //__INPUT_H__

