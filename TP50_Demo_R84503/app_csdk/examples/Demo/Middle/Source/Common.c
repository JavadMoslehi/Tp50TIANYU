//------------------------------------------------------------------------------------------------------------------------------
// ��Ȩ���� (C)2011, �人������Ϣ��ҵ�ɷ����޹�˾
// �ļ��������豸�Զ����㷨�ӿ�
// ����˵����
// ��ǰ�汾��
//------------------------------------------------------------------------------------------------------------------------------

#include "Common.h"

#include "Input.h"
#include "ParamManage.h"
#include "Power.h"

//-----------------------------------------------------------------------------
// ���ƣ�AscToBcd
// ���ܣ�asc��תbcd
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short AscToBcd(char *pcAsc, unsigned char *pucBcd, unsigned short usLen) {
    unsigned char ucAsc;
    unsigned char ucByte = 0;
    unsigned short usCnt;

    for (usCnt = 0; usCnt < usLen; usCnt++) {
        ucAsc = pcAsc[usCnt];
        if (((ucAsc >= '0') && (ucAsc <= '9')) || ((ucAsc >= 'A') && (ucAsc <= 'F')) || ((ucAsc >= 'a') && (ucAsc <= 'f'))) {
            if ((usLen - usCnt) % 2) {
                ucByte += ucAsc & 0x0F;
                if (((ucAsc & 0xF0) == 0x40)     // ����ĸСд����
                    || ((ucAsc & 0xF0) == 0x60)  // ����ĸ��д����
                ) {
                    ucByte += 0x09;
                }
                *pucBcd++ = ucByte;
            } else {
                ucByte = (ucAsc << 4);
                if (((ucAsc & 0xF0) == 0x40)     // ����ĸСд����
                    || ((ucAsc & 0xF0) == 0x60)  // ����ĸ��д����
                ) {
                    ucByte += 0x90;
                }
            }
        } else {
            return TY_ERR;
        }
    }

    return TY_OK;
}
//-----------------------------------------------------------------------------
// ���ƣ�AscToBcd
// ���ܣ�bcdת�ַ�
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short BcdToAsc(unsigned char *pucBcd, char *pcAsc, unsigned short usLen) {
    unsigned short i;
    unsigned char ucTmp;
    for (i = 0; i < usLen; i++) {
        ucTmp = pucBcd[i] >> 4;
        pcAsc[(i * 2) + 0] = (ucTmp > 9) ? (ucTmp - 10 + 'A') : (ucTmp + '0');
        ucTmp = pucBcd[i] & 0xF;
        pcAsc[(i * 2) + 1] = (ucTmp > 9) ? (ucTmp - 10 + 'A') : (ucTmp + '0');
    }
    return TY_OK;
}

//-----------------------------------------------------------------------------
// BcdToInt
// ���ܣ�bcdתint��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
int BcdToInt(unsigned char *pucBcd, unsigned char ucBcdLen) {
    char acTemp[13];

    if ((ucBcdLen > 6) || (pucBcd == NULL)) {
        return TYERR_PARAMETER;
    }
    BcdToAsc(pucBcd, (char *)acTemp, ucBcdLen);
    acTemp[2 * ucBcdLen] = 0;
    return (atoi(acTemp));
}

//-----------------------------------------------------------------------------
// IntToBcd
// ���ܣ�intתbcd��
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
int IntToBcd(unsigned long intDat, unsigned char *bcdDat, unsigned short intLen) {
    int i = 0;
    unsigned long temp = 0;

    for (i = intLen - 1; i >= 0; i--) {
        temp = intDat % 100;
        bcdDat[i] = ((temp / 10) << 4) + ((temp % 10) & 0x0F);
        intDat /= 100;
    }

    return TY_OK;
}

signed long long BcdToLongLong(unsigned char *pucBcd, unsigned char ucBcdLen) {
    uint8_t i;
    int64_t llValue = 0;
    for (i = 0; i < ucBcdLen; i++) {
        llValue *= 10;
        llValue += (pucBcd[i] >> 4) & 0x0F;
        llValue *= 10;
        llValue += (pucBcd[i]) & 0x0F;
    }
    return llValue;
}

unsigned char DateIsLegal(unsigned long year, unsigned char month, unsigned char day) {
    unsigned char m_days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year > 3000) || (year < 2001) || (month < 1) || (month > 12) || (day < 1) || (day > 31)) {
        return false;
    }
    if (((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0)) {
        m_days[1] = 29;
    }
    if (day > m_days[month - 1]) {
        return false;
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
// ���ƣ�BcdSum2AscSum
// ���ܣ�bcd��ʽ���ת����asc�����ⶨ�ƣ�
// ������
// ���أ�
// ˵�����������Ϊ6�ֽڣ������ʽΪ���x.xx��asc��
//-----------------------------------------------------------------------------
void BcdSum2AscSum(unsigned char *pucIn, char *pucOut) {
    unsigned char i;
    char acTemp[20];

    BcdToAsc(pucIn, acTemp, 6);

    // �����'.'
    memmove(acTemp + 11, acTemp + 10, 2);
    acTemp[10] = '.';

    // ȥ����ǰ���0�����ȥ��ǰ��9��0
    for (i = 0; i < 9; i++) {
        if ('0' != acTemp[i]) {
            break;
        }
    }

    memcpy(pucOut, acTemp + i, 13 - i);
    pucOut[13 - i] = 0;
}

//-----------------------------------------------------------------------------
// ���ƣ�IsLeapYear
// ���ܣ�����ԭ�ο���
// ������
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short IsLeapYear(unsigned long ulYear) {
    if (ulYear < 1600 || ulYear >= 10000) {
        return -1;
    } else {
        // �ж������������
        if (((0 == ulYear % 4) && (0 != ulYear % 100)) || (0 == ulYear % 400)) {
            return 0;
        } else {
            return 1;
        }
    }
}

//-----------------------------------------------------------------------------
// ���ƣ�DateCheck
// ����:    У������
// ������pucOut�����12str
// ���أ�
// ˵����
//-----------------------------------------------------------------------------
short DateCheck(unsigned char ucMonth1, unsigned char ucDay1) {
    unsigned char aucRtc[8];
    unsigned short usYear;
    unsigned char ucMonth, ucDay;

    ucMonth = (ucMonth1 >> 4) * 10 + (ucMonth1 & 0x0F);
    ucDay = (ucDay1 >> 4) * 10 + (ucDay1 & 0x0F);

    if (0 == ucDay || ucDay > 31) {
        return TY_ERR;
    }

    if (0 == ucMonth || ucMonth > 12) {
        return TY_ERR;
    } else if (4 == ucMonth || 6 == ucMonth || 9 == ucMonth || 11 == ucMonth) {
        if (ucDay == 31) {
            return TY_ERR;
        }
    } else if (2 == ucMonth) {
        aucRtc[0] = 0x20;
        Lib_GetDateTime(aucRtc + 1);
        usYear = BcdToInt(aucRtc, 2);

        if (0 == IsLeapYear(usYear)) {
            if (ucDay > 28) {
                return TY_ERR;
            }
        } else {
            if (ucDay > 29) {
                return TY_ERR;
            }
        }
    }
    return TY_OK;
}

/*
 *copyright@nciaebupt ת����ע������
 *ԭ�ͣ�size_t strcspn(const char *s1,const char *s2);
 *�÷���#include <string.h>
 *���ܣ����ַ���s1����Ѱs2�������ֵ��ַ���
 *˵�������ص�һ�����ֵ��ַ���s1�е��±�ֵ��
 *   �༴��s1�г��ֶ�s2��û�г��ֵ��Ӵ��ĳ��ȡ�
 *�Լ�ʵ��strcspn
 */
int ty_strcspn(const char *string, const char *control) {
    const unsigned char *str = (const unsigned char *)string;
    const unsigned char *ctrl = (const unsigned char *)control;

    unsigned char map[32];
    int count = 0;

    // clear the bit map
    for (count = 0; count < 32; count++) {
        map[count] = 0;
    }
    // set bit in control map
    while (*ctrl) {
        map[*ctrl >> 3] |= (0x01 << (*ctrl & 7));
        ctrl++;
    }

    count = 0;
    map[0] |= 1; /*null chars not considered*/
    while (!(map[*str >> 3] & (0x01 << (*str & 7)))) {
        count++;
        str++;
    }
    return count;
}

//-----------------------------------------------------------------------------
// ���ƣ�iSplitStr
// ���ܣ�����ַ���
// ��������Σ� pcStr   	���ǰ���ַ���
//       ��Σ� iStr1Len   	��ֵĳ���
//       ���Σ� pcStr1   	����ֳ��Ȳ�ֵ��ַ���
//       ���Σ� pcStr   	��ֺ�ʣ�µ��ַ���
// ���أ��ɹ�����0
//-----------------------------------------------------------------------------
int iSplitStr(const char *pcStr, int iStr1Len, char *pcStr1, char *pcStr2) {
    int iPos, iAdd;
    int iLen = strlen(pcStr);

    // �Ҳ��λ��
    for (iPos = 0, iAdd = 0; iPos < iLen;) {
        if (iAdd >= iStr1Len) {
            break;
        }

        if (((unsigned char)pcStr[iPos]) >= 0x81) {
            if (((unsigned char)pcStr[iPos + 1]) < 0x40) {
                // 18030�ֿ�
                iPos += 4;
                iAdd += 2;
                if (iAdd > iStr1Len) {
                    iPos -= 4;
                    break;
                }
            } else {
                // GBK ����
                iPos += 2;
                iAdd += 2;
                if (iAdd > iStr1Len) {
                    iPos -= 2;
                    break;
                }
            }
        } else {
            // ASC �ַ�
            iPos++;
            iAdd += 1;
        }
    }

    if (iPos <= 0) {
        return -1;
    }

    // ����ֳ��Ȳ�ֵ��ַ���
    memcpy(pcStr1, pcStr, iPos);
    pcStr1[iPos] = 0;

    if (iPos < iLen) {
        // ��ֺ�ʣ�µ��ַ���
        memcpy(pcStr2, &pcStr[iPos], iLen - iPos);
        pcStr2[iLen - iPos] = 0;
    }

    return 0;
}

void itoaw(int n, char s[]) {
    int i, j, k = 0;
    char w[40];
    i = 0;
    do {
        w[i++] = n % 10 + '0';  // ȡ��һ������
    } while ((n /= 10) > 0);    // ɾ��������
    w[i] = '\0';

    for (j = i - 1; j >= 0; j--) {  // ���ɵ�����������ģ�����Ҫ�������
        s[k] = w[j];
        k++;
    }
}
static unsigned char s_ucTraceEnFlag = 0;

void ApiLibTrace(const char *fmt, ...) {
#ifdef DEBUG_TRACE
    if (s_ucTraceEnFlag) {
        //char acBuf[1024];
        uint8_t acBuf[DEBUG_BUFFER_LENGTH] = { 0 };
        va_list args;
        va_start(args, fmt);
        vsprintf(acBuf, fmt, args);
        va_end(args);
        Lib_Trace(acBuf);
    }
#endif
}

void ApiLibTraceBuf(uint8_t *pBuf, uint16_t len) {
#ifdef DEBUG_TRACE
    if (s_ucTraceEnFlag) {
        Lib_TraceBuf(pBuf, len);
    }
#endif
}

void SetTraceLogConfig(unsigned char ucFlag) {
    s_ucTraceEnFlag = ucFlag;
    Lib_TraceLogConfig(ucFlag);
}

unsigned char GetTraceFlag(void) {
    return s_ucTraceEnFlag;
}
