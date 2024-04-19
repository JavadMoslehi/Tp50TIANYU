#ifndef __LIB_TYPEDEF_
#define __LIB_TYPEDEF_

#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "stdarg.h"
#include <stdint.h>

//---------------------------------------------------------------------------
//����
//---------------------------------------------------------------------------
#ifndef NULL
#define NULL (void *)0
#endif



//��������
#ifndef TRUE
#define TRUE 			1
#endif
#ifndef FALSE
#define FALSE 			0
#endif


//����bit
#define BIT0     (1<<0) /**< BIT0 �궨�� */
#define BIT1     (1<<1) /**< BIT1 �궨�� */
#define BIT2     (1<<2) /**< BIT2 �궨�� */
#define BIT3     (1<<3) /**< BIT3 �궨�� */
#define BIT4     (1<<4) /**< BIT4 �궨�� */
#define BIT5     (1<<5) /**< BIT5 �궨�� */
#define BIT6     (1<<6) /**< BIT6 �궨�� */
#define BIT7     (1<<7) /**< BIT7 �궨�� */
#define BIT8     (1<<8) /**< BIT8 �궨�� */
#define BIT9     (1<<9) /**< BIT9 �궨�� */
#define BIT10    (1<<10) /**< BIT10 �궨�� */
#define BIT11    (1<<11) /**< BIT11 �궨�� */
#define BIT12    (1<<12) /**< BIT12 �궨�� */
#define BIT13    (1<<13) /**< BIT13 �궨�� */
#define BIT14    (1<<14) /**< BIT14 �궨�� */
#define BIT15    (1<<15) /**< BIT15 �궨�� */
#define BIT16    (1<<16) /**< BIT16 �궨�� */
#define BIT17    (1<<17) /**< BIT17 �궨�� */
#define BIT18    (1<<18) /**< BIT18 �궨�� */
#define BIT19    (1<<19) /**< BIT19 �궨�� */
#define BIT20    (1<<20) /**< BIT20 �궨�� */
#define BIT21    (1<<21) /**< BIT21 �궨�� */
#define BIT22    (1<<22) /**< BIT22 �궨�� */
#define BIT23    (1<<23) /**< BIT23 �궨�� */
#define BIT24    (1<<24) /**< BIT24 �궨�� */
#define BIT25    (1<<25) /**< BIT25 �궨�� */
#define BIT26    (1<<26) /**< BIT26 �궨�� */
#define BIT27    (1<<27) /**< BIT27 �궨�� */
#define BIT28    (1<<28) /**< BIT28 �궨�� */
#define BIT29    (1<<29) /**< BIT29 �궨�� */
#define BIT30    (1<<30) /**< BIT30 �궨�� */
#define BIT31    (1<<31) /**< BIT31 �궨�� */


#ifndef LONGLONG
typedef long long               LONGLONG;
#endif

#ifndef ULONGLONG
typedef unsigned long long      ULONGLONG;
#endif



//�꺯��
#ifndef MAKEWORD
#define MAKEWORD(HiByte, LoByte)    ((((unsigned short)(HiByte) << 8) & 0xFF00) |\
                                     ((unsigned short)(LoByte) & 0x00FF))
#endif


#ifndef WORD2BUF
#define WORD2BUF(l, buf)                {*(buf) = (unsigned char)((l)>>8)&0xFF; *((buf)+1) = (unsigned char)(l)&0xFF; }
#endif


#ifndef MAKEDWORD
#define MAKEDWORD(FHiByte, SHiByte, FLoByte, SLoByte)   (                                                       \
                                                        (((unsigned long)(FHiByte)<<24)     &   0xFF000000) |   \
                                                         (((unsigned long)(SHiByte)<<16)    &   0xFF0000)   |   \
                                                         (((unsigned long)(FLoByte)<<8)     &   0xFF00)     |   \
                                                         (((unsigned long)(SLoByte))        &   0xFF)           \
                                                        )
#endif





#endif
