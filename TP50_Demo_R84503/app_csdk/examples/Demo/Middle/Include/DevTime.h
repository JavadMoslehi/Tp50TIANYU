//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ��������豸ʱ��ӿ�
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __DEV_TIME_H__
#define __DEV_TIME_H__

#include "LibTypedef.h"
#include "version.h"
#include "StringResource.h"

typedef struct
{
    const char *name;
    int timeZone;
} stWorldTimeZone;

short UISysTimeSet(int timeout);
void AutoSyncDateTimeFun(void);

#endif
