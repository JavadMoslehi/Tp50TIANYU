/*
 * Copyright: (C)2022-2030, 武汉天喻信息产业股份有限公司.
 * Description: 出厂自检
 * Change Logs:
 * Date           Author         Notes
 * 2022-01-26     leeon          first version
 */

#ifndef _LIB_HARDWARE_DIAGNOSIS_H_
#define _LIB_HARDWARE_DIAGNOSIS_H_

#include "LibApi.h"

typedef enum
{
    SELF_CHECK_MODE_WHOLE,         //整机自检
    SELF_CHECK_MODE_AUTO,          //开机自检，只有新设备才会执行
    SELF_CHECK_MODE_AGING,         //老化自检
    SELF_CHECK_MODE_SINGLE,        //单项自检
    SELF_CHECK_MODE_MANUAL,        //强制手动自检
} enSelfCheckMode;

void SelfCheckTest(enSelfCheckMode mode);


//------------------------------------------------------------------------------
// Function     : GetSelfCheckLibVersion
// Description  : 获取自检 lib库版本
// Param IN     : paucLibVer : 自检LibVer
//              : pusLen     : 缓存数据长度及返回数据长度
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2023/02/28 by ZhC
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
void GetSelfCheckLibVersion(char *paucLibVer, unsigned short *pusLen);

#endif

