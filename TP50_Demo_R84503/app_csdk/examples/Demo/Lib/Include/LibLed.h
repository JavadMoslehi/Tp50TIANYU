#ifndef __LIB_LED_H__
#define __LIB_LED_H__


//LED ID
typedef enum     
{
    LED_TIP1 = 1,       // POS机前排第一个提示灯
    LED_TIP2,      	// POS机前排第二个提示灯
    LED_TIP3,     	// POS机前排第三个提示灯
    LED_TIP4,   	// POS机前排第四个提示灯
}LED_ID;


//----------------------------------------------------------------------------- 
// 名称：Lib_LedControl
// 功能：控制LED状态(亮与灭)
// 参数：ucLedNo: LED灯的编号
//       ucMode:亮灭
// 返回： 
// 说明：
//----------------------------------------------------------------------------- 
int Lib_LedControl(unsigned char ucLedNo, unsigned char ucMode); 


#endif
