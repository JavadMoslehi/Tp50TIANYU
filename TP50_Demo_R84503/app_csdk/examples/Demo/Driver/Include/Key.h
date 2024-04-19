//------------------------------------------------------------------------------------------------------------------------------ 
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������Key.h
// ����˵��������ʵ�ְ�����ع��ܴ���
// ��ǰ�汾��   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __KEY_H__
#define __KEY_H__

#include "LibTypedef.h"


//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

//��������״̬����ֵ
#define KB_RETURN_OK				0
#define KB_RETURN_TIMEOUT			(-1)
#define KB_RETURN_CANCEL			(-2)
#define KB_RETURN_ERR				(-3)

//���ּ�0~9
#define     KB_DIGIT_ZERO           '0' // ���ּ�0
#define     KB_DIGIT_ONE            '1' // ���ּ�1
#define     KB_DIGIT_TWO            '2' // ���ּ�2
#define     KB_DIGIT_THREE          '3' // ���ּ�3
#define     KB_DIGIT_FOUR           '4' // ���ּ�4
#define     KB_DIGIT_FIVE           '5' // ���ּ�5
#define     KB_DIGIT_SIX            '6' // ���ּ�6
#define     KB_DIGIT_SEVEN          '7' // ���ּ�7
#define     KB_DIGIT_EIGHT          '8' // ���ּ�8
#define     KB_DIGIT_NINE           '9' // ���ּ�9

//���ܼ�
#define     KB_UP                   'U' // ���ϼ�/F1
#define     KB_DOWN                 'D' // ���¼�/F2
#define     KB_MENU                 'M' // �˵���/F3
#define     KB_FUN	                'F' // ���ܼ�
#define     KB_CLEAR                'C' // �����
#define     KB_ENTER                'E' // ȷ�ϼ�
#define     KB_CANCEL               'Q' // ȡ����
#define     KB_ZM	                'Z' // ��ĸ��
#define     KB_POWER_OFF            'P' // ��Դ��
#define     KB_POWER_AND_ENTER      'S' // power+enter�����Լ�

#define     KB_TIMEOUT_SIGNAL       0xFE    // �������ж�
#define     KB_NULL                 0xFF    // �ް���

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

uint8_t KbReadKey(void);
void KbSetKey(unsigned char ucKey);
signed short KbWaitingKey(unsigned char *pucKey, int iTimeout);

#endif

