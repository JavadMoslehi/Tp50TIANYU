//------------------------------------------------------------------------------------------------------------------------------ 
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ�������MessageBox.h
// ����˵������Ϣ��ʾ����
// ��ǰ�汾��   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef  __MESSAGEBOX_H__
#define  __MESSAGEBOX_H__

#include "LibApi.h"
#include "Drv.h"
#include "StringResource.h"
//-----------------------------------------------------------------------------
//�궨��
//-----------------------------------------------------------------------------

//��Ӧ������MB_ANYKEY�����������MB_YESNO��ȷ�ϼ� �� ȡ������
#define MB_NOKEY                    0x00000000//0x00
#define MB_OK                       0x00000001//0x01
#define MB_YESNO                    0x00000002//0x02
#define MB_ANYKEY                   0x00000004//0x04
#define MB_KEY0KEY1                 0x00000008//0x08

//��δʹ�ã���Ϣ�����ͣ�MB_ICONERROR������򣩡�MB_ICONQUESTION�����ʿ򣩡�MB_ICONINFORMATION����Ϣ��
#define MB_ICONERROR                0x00000010
#define MB_ICONQUESTION             0x00000020
#define MB_ICONINFORMATION          0x00000040

//���뷽ʽ��MB_LEFT���󣩡�MB_RIGHT���ң���MB_CENTER���У�
#define MB_LEFT				        0x00000100
#define MB_RIGHT                    0x00000200
#define MB_CENTER                   0x00000400

//��δʹ�ã��ַ���ɫ��MB_COLOR_RED���죩��MB_COLOR_GREEN���̣���MB_COLOR_BLUE������
#define MB_COLOR_RED                0x00001000
#define MB_COLOR_GREEN              0x00002000
#define MB_COLOR_BLUE               0x00004000
#define MB_COLOR_YELLOW             0x00008000

#define MB_TITLE                    0x00010000

#define IDYES               		6
#define IDNO                		7

//-----------------------------------------------------------------------------
//��������
//-----------------------------------------------------------------------------

int32_t MessageBox(uint8_t* pcDisp, uint32_t uiType, int32_t iTimeDly);

#endif

