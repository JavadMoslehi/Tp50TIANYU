//-----------------------------------------------------------------------------
// ��Ȩ���� (C)2018, �人������Ϣ��ҵ�ɷ����޹�˾��
//
// �ļ����ƣ� EmvInterface.c
// �ļ���ʶ��
// ����ժҪ�� EMV�ں˶���ӿ�
// ����˵����
// ��ǰ�汾�� v1.0
// ��    �ߣ� ���/�人����
// ������ڣ� 2018.01.08
//
// �޸ļ�¼1��
// �޸����ڣ�
// �� �� �ţ� v1.x
// �� �� �ˣ�
// ˵����
//-----------------------------------------------------------------------------

/**************************** INCLUDE FILES BEGIN **************************/
#include "Lib_emv.h"
#include "EmvInterface.h"
//#include "PrivateCmd.h"
//#include "sdk_alg.h"
//#include "emv_config.h"
#include "EmvDemo.h"
#include "key.h"
#include "Ui.h"
#include "Lib_emv.h"
#include "EmvType.h"
#include "Common.h"
#include<math.h>
#include "LibDukpt_Api.h"
#include "card.h"
#include "VAN_security.h"
#include "EmvDemo.h"
#include "Idle.h"




#if defined(EMV_KERNEL)
// EMV Kernel ��֤����(���ݲ�ͬ��Ʒ�����޸�)
#if defined(HW_TYMP45V)
#define EMV_KERNEL_HASH             "\x2A\x71\x15\xD5\x66\x16\xE6\xC9\xEC\xA7"
#define EMV_KERNEL_CONFFIG_HASH     "\xC2\xF6\x3A\x8A\xB6\x32\x9A\x08\xB6\xAE"
#else
#define EMV_KERNEL_HASH             "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF"
#define EMV_KERNEL_CONFFIG_HASH     "\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF"
#endif


extern ST_MSC_TRACK astCiTrack[TRACK_NUM];

extern unsigned char aucCiTrackBuf[SDK_TRACK_NUM][MSC_TRACK_BUFSIZE];//����ŵ�����

static unsigned char g_aucPAN[20];
static unsigned char g_ucPANLen;
static unsigned char aucMacPanAscii[30];

#define MSC_TMP_BUF_LEN     1000  //

ST_PARAMETER_CONFIG_LIST stParConlist;
ST_PARAMETER_TRANSACTION_PRESET stTrasactionSet;

unsigned char g_aucTradeMsgBuf[1024];
unsigned short g_usTradeMsgLen = 0;

u8 g_aucRandom[16];    //�����

static unsigned char PanProcess(unsigned char *pucSource, unsigned char ucSourceLen, unsigned char *pucDest, unsigned char *pucDestLen, unsigned char ucCardType);
static unsigned char TrackDataProcess(unsigned char *pucSource, unsigned char ucSourceLen, unsigned char *pucDest, unsigned char *pucDestLen, unsigned char ucTrack, unsigned char ucTrackProcess);

//the default pos parameters
unsigned char aucPosParaDefault[157] =
{
      0xAA,

      0x9B,

      0x4E,
      0x54,
      0x59,
      0x4C,

      0xF0,
      0xF1,
      0xA6,
      0xEB,

      0xFF,0xAA,0xBB,//�̶��ַ�
      0xAA,0xAA,0xAA,0xAA,0xAA,0xAA,0xAA,0xAA,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,//�������ʽ

      0x00,//�������� 00-�޽�������
      0x00,//�������� 00-������
      0x00,//���ܳ�ʱʱ�� 00-�޳�ʱʱ��
      0x00,//������ˮ�� 00-������

      0x02,//�ŵ���Ϣ������ʽ
      0x02,//���ŵ���Ϣ������ʽ
      0x01,//IC��55������ʽ
      0x01,//MAC������ʽ
      0x00,//����Կ������ʽ
      0x01,//������Կ������ʽ

      0x02,//ˢ��������Կ
      0x03,//PIN������Կ
      0x04,//MAC������Կ

	  //55��
      0x9F,0x26,0x9F,0x27,0x9F,0x10,0x9F,0x37,0x9F,0x36,0x00,0x95,0x00,0x9A,0x00,0x9C,0x9F,0x02,0x5F,0x2A,0x00,0x82,0x9F,0x1A,0x9F,0x03,0x9F,0x33,0x9F,0x34,0x9F,0x35,0x9F,0x1E,0x00,0x84,0x9F,0x09,0x9F,0x41,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
      0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,

	  0x07,
	  0x03,//���˺Ŵ�����ʽ03-�������������ģ�IC����䳤�Ⱥ�0�����
	  0x00,//�ǽ�����

      0x00,
      0x00,
      0x00,
};



//
static void GetBatchNoAndTraceNo(u8 *pBuf)
{
    u8 aucbuf[6]={01,02,03,04,05,06};
    memcpy(pBuf,aucbuf,6);
}

short RsaDecrypt(unsigned char *pucDes, unsigned char *pucSrc,
                    unsigned char *pucE, unsigned char ucELen,
                    unsigned char *pucN, unsigned short usNLen)
{
    return 0;
}

/**
 * @method	pOnEmvGetTerminalCapk
 * @brief	Get terminal CA public key parameter callback method
 * @param	pucRid		    :RID, form TAG 4F
 * @param	ucCapkIndex		:Certification authority public key index, TAG 8F
 * @param	pucCapk		    :output parameter, CA public key buffer
 * @param	pusCapkLen  	:output parameter, the length of returned  CA public key
 * @param	pucExp		    :output parameter, CA public key exponent buffer
 * @param	pucExpLen     	:output parameter, the length of returned  CA public key exponent
 * @retval					:0 -success, -1 -there is no matching CA public key
 */
short EmvGetTerminalCapk(const unsigned char pucRid[5], unsigned char ucCapkIndex, unsigned char *pucCapk, unsigned short *pusCapkLen, unsigned char *pucExp, unsigned char *pucExpLen)
{
    return Lib_GetTerminalCapk(pucRid, ucCapkIndex, pucCapk, pusCapkLen, pucExp, pucExpLen);
}


/**
 * @method	pOnEmvGetTerminalAID
 * @brief	Get terminal AID parameter callback method
 * @param	uiAidIndex		:AID parameter index, start at 0
 * @param	pucTerAid		:output parameter, AID parameter buffer
 * @param	uiSize		    :AID parameter buffer size
 * @param	puiTerAidLen	:output parameter, the length of returned AID parameter
 * @retval					:0 -success, -1 -there is no AID parameter
 */
short EmvGetTerminalAID(unsigned int uiAidIndex, unsigned char *pucTerAid, unsigned int uiSize, unsigned int *puiTerAidLen)
{
    return Lib_GetTerminalAID(uiAidIndex, pucTerAid, uiSize, puiTerAidLen);
}

/**
 * @method	pOnEmvCertRevolutionCheck
 * @brief	CA certificate revolution check callback method
 * @param	aucRID  		:RID, form TAG 4F
 * @param	ucCaIndex		:Certification authority public key index, TAG 8F
 * @param	aucCertSerial	:Certification authority public key serial number
 * @retval					:0 -not in the revolution list, -1 -in the revolution list
 */
short EmvCertRevolutionCheck(const unsigned char aucRID[5], unsigned char ucCaIndex, const unsigned char aucCertSerial[3])
{
    return 0;
}

/**
 * @method	pOnEmvExceptionFileCheck
 * @brief	Application PAN blacklist check callback method
 * @param	pucPanBcd		:Application PAN, from TAG 5A, BCD format, Fill FF to 10 bytes at the end
 * @param	ucPanSerial		:Application PAN sequence number, TAG 5F34, n2
 * @retval					:0 -not in the blacklist, -1 -in the blacklist
 */
short EmvExceptionFileCheck(const unsigned char pucPanBcd[10], unsigned char ucPanSerial)
{
    return 0;
}

/**
 * @method	pOnEmvDispMsg
 * @brief	the user interface callback method
 * @param	ucIdentify		:user interface message identifier, refer to chapter 9 of EMV book A
 * @param	ucStatus		:user interface status, refer to chapter 9 of EMV book A
 * @retval					:0 -success, <0 -error code
 */
short EmvDispMsg(ST_UIRD *pstUird, unsigned char ucStatus)
{
    return CbAppDisplayMsg(pstUird, ucStatus);
}

/**
  * @method	pOnEmvAppConfirm
  * @brief	card application confirm callback method
  * @param	ucAppNum		:application total number
  * @param	pucAppData		:application name TLV list, the index start at 1, for example: 0107454d5641505031 0207454d5641505032
                            means there are 2 applications, the first name is "EMVAPP1", the second name is "EMVAPP2".
  * @param	uiDataLen		:pucAppData length
  * @param	pucIndex		:output parameter, the index of selected application
  * @retval					:0 -confirm success, -1029 -user cancel
  */
short EmvAppConfirm(unsigned char ucAppNum, unsigned char *pucAppData, unsigned int uiDataLen, unsigned char *pucIndex)
{
    *pucIndex = 1;

    return 0;
}


/**
 * @method	pOnEmvCardNoConfirm
 * @brief	confirm card number callback method
 * @param	pszPAN		    :string card number
 * @retval					:0 -success, -1029 -user cancel
 */
short EmvCardNoConfirm(char *pszPAN)
{
    return 0;
}

void AscNum2bcdPad(unsigned char *pucHex, unsigned char *pucBcd, unsigned char ucHexLen, unsigned char *pucBcdLen, unsigned char ucAdd)
{

    unsigned char i;
    unsigned char ucBcdLen = 0;
    unsigned char ucHigh = 0;
    unsigned char ucLow = 0;
    for(i = 0; i < ucHexLen; i++)
    {
        if(!(i%2))
        {
            ucHigh = ((*pucHex++ - 0x30) << 4) & 0xf0;
        }
        else
        {
            ucLow = (*pucHex++ - 0x30) & 0x0f;
            *pucBcd++ = ucHigh | ucLow;
            ucBcdLen++;
        }
    }
    if(i%2)
    {
        ucLow = ucAdd;
        *pucBcd++ = ucHigh | ucLow;
        ucBcdLen++;
    }
    *pucBcdLen = ucBcdLen;

}


/**
 * @method	pOnEmvInputPIN
 * @brief	PIN input callback method
 * @param	ucPinType		:PIN type,  0 -offline pin, 1 -online pin
 * @param	pucPinBlock		:output 8 bytes PIN block
 * @param	ucLastTimes		:pin retry count
 * @retval					:0 -pin input success, -1013 -PIN bypass, -1029 -user cancel
 */
short EmvInputPIN(const unsigned char ucPinType, unsigned char *pucPinBlock, const unsigned char ucLastTimes)
{
    unsigned char ucKeyDown = KB_NULL;
    unsigned char ascPin[12] = {0}, ascPinLen = 0;				//�û�����
    unsigned char ucNoPanPinblock[8], ucNoPanPinblockLen = 0;	//�������˺�PinBlock
    unsigned char aucPAN[64], ucPANLen = 0, aucPANBCD[8];		//���˺�
    unsigned char ucPanPinblock[8], i = 0;						//�����˺�PinBlock
    unsigned char aucBuf[50];
    unsigned int uiTimeout = 0;//, ulWaitTime;
    unsigned int uiBufLen = 0;
	unsigned char aucInput[13]={0};
    TRACE("�ֿ�����֤: ��ȡ����.\r\n");
    UIClearRect(0, 2, LCD_MAX_SEG, MAX_COM_LINES-2);

    if (ucPinType == 0)
    {
        UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, "Off-Line Pin:");
    }
    else
    {
        //SdkLcdDisStr(1, 1, 1, "On-Line Pin:");
        UITextAlign(ALIGN_L, 2, DISP_MODE_NORMAL, "On-Line Pin:");
    }

    //SdkLcdDisStr(1, 3, 1, "No Pin Press <Enter>");
    UITextAlign(ALIGN_L, 3, DISP_MODE_NORMAL, "No Pin Press <Enter>");

    uiTimeout = Lib_SysGetTimer() + 60000;  // 60S��ʱ
    //ulWaitTime = Lib_SysGetTimer();
    while (Lib_SysGetTimer() <= uiTimeout)
    {
        //IWDG_ReloadCounter();			//ι��
        #if 0
        //PowerOffDeviceDetect();			//�ػ����
        if (SdkCmdAbort())              	//ȡ��
        {
            ERR_RETURN_CODE(ERR_USER_CANCEL);
        }


        //�����ȴ�֡
        if (SdkSysGetTimer() > ulWaitTime)
        {
            SdkPowerCtrlLed(SDK_LED_LCD_BACKLIGHT, 1);
            ulWaitTime = SdkSysGetTimer() + 1000;
            SdkRspWaitFrame(stSdkCmdBuf.ucId);
        }
        #endif

        ucKeyDown = KbReadKey();
        if (ucKeyDown == KB_NULL)
        {
            continue;
        }
        BeepOn();
        TRACE("%s:KeyScan = %x\r\n", __func__, ucKeyDown);
        if ((KB_DIGIT_ZERO <= ucKeyDown) && (ucKeyDown <= KB_DIGIT_NINE))
        {
            if (ascPinLen < 12)
            {
                ascPin[ascPinLen++] = ucKeyDown;
                aucInput[ascPinLen-1] = '*';
                aucInput[ascPinLen] = '\0';
                //SdkLcdDisStr(6 + ascPinLen, 2, 0, "*");
                UIText(14, 2, DISP_MODE_NORMAL, (void *)aucInput);
            }
            else
            {
                BeepOn();
                Lib_DelayMs(20);
                BeepOn();
            }
        }
        else if (ucKeyDown == KB_CLEAR)
        {
            if (ascPinLen > 0)
            {
                memset(ascPin, 0x00, sizeof(ascPin));
                ascPinLen = 0;
                aucInput[ascPinLen] = '\0';
                //SdkLcdDisStr(0, 2, 1, " ");
                UIText(14, 2, DISP_MODE_NORMAL, (void *)aucInput);
            }
            else
            {
                BeepOn();
                Lib_DelayMs(20);
                BeepOn();
            }
        }
        else if (ucKeyDown == KB_ENTER)
        {
            if (ascPinLen == 0)     //���������������°�ȷ�ϡ�����ȫ00
            {
                memset(pucPinBlock, 0x00, 8);

                //PIN-BYPASS
                if (ucPinType != 0)
                {
                    if (TY_OK != Lib_EmvSetTlv(TAG_FF02, pucPinBlock, 8))
                    {
                    	TRACE("������˱�ʶ��(����)TAG_FF02ʧ��.\r\n");
                    }
                }

                return ERR_OK;
            }
            else if (ascPinLen < 4) // ��������4λ
            {
                BeepOn();
                Lib_DelayMs(20);
                BeepOn();
                continue;
            }
            else
            {
                if (ucPinType == 0) //�ѻ�
                {
                    ucNoPanPinblock[0] = (0x20 | (ascPinLen & 0x0F));
                }
                else
                {
                    ucNoPanPinblock[0] = ascPinLen;
                }
                AscNum2bcdPad(ascPin, ucNoPanPinblock + 1, ascPinLen, &ucNoPanPinblockLen, 0x0f);
                memset(ucNoPanPinblock + 1 + ucNoPanPinblockLen, 0xFF, 8 - 1 - ucNoPanPinblockLen);
                TRACE("�������˺�PinBlock : ");
                TRACEBUF(ucNoPanPinblock, 8);

                if (ucPinType == 0) //�ѻ�
                {
                    memcpy(pucPinBlock, ucNoPanPinblock, 8);
                }
                else                //����
                {
                    //�����˺�PinBlock
                    Lib_EmvGetTlv(TAG_005A, aucBuf, sizeof(aucBuf), &uiBufLen);
                    if(uiBufLen == 0)
                    {
                        Lib_EmvGetTlv(TAG_0057, aucBuf, sizeof(aucBuf), &uiBufLen);
                    }

                    memset(aucPAN, 0, sizeof(aucPAN));
                    BcdToAsc(aucBuf, (char *)aucPAN, uiBufLen);

                    // ȥ��β������F�����ɱ�������֤β�����ܻ����ܶ�F
                    while (aucPAN[strlen((const char *)aucPAN) - 1] > '9')
                    {
                        aucPAN[strlen((const char *)aucPAN) - 1] = '\0';
                    }

                    ucPANLen = strlen((const char *)aucPAN);

                    memset(aucPANBCD, 0, sizeof(aucPANBCD));
                    AscToBcd((char *)(aucPAN + ucPANLen - 13), aucPANBCD + 2, 12);
                    for (i = 0; i < 8; i++)
                    {
                        ucPanPinblock[i] = ucNoPanPinblock[i] ^ aucPANBCD[i];
                    }
                    //PrintStrBuf("�����˺�PinBlock : ", (char *)ucPanPinblock, 8);
                    TRACE("�����˺�PinBlock : ");
                    TRACEBUF(ucPanPinblock, 8);
                    memcpy(pucPinBlock, ucPanPinblock, 8);

                    //�ݲ����м��ܡ����ܲ�������Ӧ�ô���
                    //TAG_FF05���ݼ��ܱ�־����

                    //���˱�ʶ��(����)
                    if (TY_OK != Lib_EmvSetTlv(TAG_FF02, ucPanPinblock, 8))
                    {
                    	TRACE("������˱�ʶ��(����)TAG_FF02ʧ��.\r\n");
                    }

                    // ��ȡ��������
                    Lib_EmvGetTlv(TAG_009C, aucBuf, sizeof(aucBuf), NULL);

                    // ��ȫ������Ϣ(53��)-�����˺�PIN BLOCK��˫������Կ�㷨�����ܱ�־
                    if (0x60 == aucBuf[0])  // ָ���˻�Ȧ��
                    {
                        if (TY_OK != Lib_EmvSetTlv(TAG_FF05, (unsigned char *)"\x26\x00\x00\x00\x00\x00\x00\x00", 8))
                        {
                        	TRACE("���氲ȫ������ϢTAG_FF05ʧ��.\r\n");
                        }
                    }
                    else
                    {
                        //if (TY_OK != EmvSetTlv(TAG_FF05, "\x26\x10\x00\x00\x00\x00\x00\x00", 8))//����
                        if (TY_OK != Lib_EmvSetTlv(TAG_FF05, (unsigned char *)"\x26\x00\x00\x00\x00\x00\x00\x00", 8))//������
                        {
                        	TRACE("���氲ȫ������ϢTAG_FF05ʧ��.\r\n");
                        }
                    }

                    // ����PIN��ʶ TAG_FF06 -- ����PIN
                    if (Lib_EmvSetTlv(TAG_FF06, (unsigned char *)"\x01", 1))
                    {
                    	TRACE("����PIN������ʶTAG_FF06ʧ��.\r\n");
                    }
                }

                return ERR_OK;
            }
        }
        else if (ucKeyDown == KB_CANCEL)	//�û�ȡ��������ȫFF
        {
            memset(pucPinBlock, 0xFF, 8);
            ERR_RETURN_CODE(ERR_USER_CANCEL);
        }
        else
        {
            BeepOn();
        }
        TRACE("ASC PassWord : ");
        TRACE((void *)ascPin, ascPinLen);
    }

    return ERR_USER_CANCEL;

}



ST_KERNEL_CALLBACK stEMVCallback =
{
    EmvGetTerminalCapk,
    EmvGetTerminalAID,
    EmvCertRevolutionCheck,
    EmvExceptionFileCheck,
    EmvDispMsg,
    EmvAppConfirm,
    EmvCardNoConfirm,
    EmvInputPIN,
};


typedef enum
{
    TRADE_INIT,
    TRADE_IC_CARD,
    TRADE_MSC_CARD,
    TRADE_IC_PIN,
    TRADE_MSC_PIN,
    TRADE_IC_RESP,
    TRADE_NONE,
} TRADESTEP;


unsigned char g_ucTradeHoldStatus = 0;           // ���ױ��ֱ�־ 0:δ���� 1:���׽����У��ȴ���һ��ָ��
TRADESTEP g_ucTradeStep = TRADE_INIT; //���ƽ��ײ���
unsigned int ulTradeHoldTime = 0;              //���ױ���ʱ��

static unsigned char g_aucPAN[20];
static unsigned char g_ucPANLen;
//static unsigned char aucMacPanAscii[30];




void SetTradeHoldStatus(unsigned char status)
{
    if (status >= 1)
    {
        ulTradeHoldTime = Lib_SysGetTimer();
        g_ucTradeHoldStatus = status;
    }
    else if ((status == 0) && (g_ucTradeHoldStatus == 1))
    {
        g_ucTradeHoldStatus = 0;
        // LcdDisStr(0, 2, 1, "Transaction Complete!");
    }
    else if ((status == 0) && (g_ucTradeHoldStatus == 2))
    {
        g_ucTradeHoldStatus = 0;
    }
}

TRADESTEP GetTradeStep(void)
{
    TRACE("TradeStep = %d. ", g_ucTradeStep);
    return g_ucTradeStep;
}

void SetTradeStep(TRADESTEP status)
{
    g_ucTradeStep = status;
    TRACE("TradeStep = %d. ", g_ucTradeStep);
}

// �ں˴���ת��Ϊ״̬��
unsigned short KernelErrorConvertSWCode(unsigned char ucErrL1, unsigned char ucErrL2, unsigned char ucErrL3)
{
    unsigned short usSWCode;

    if (ucErrL1 != 0x00)
    {
        usSWCode = 0x8531 + ucErrL1 - 1;
    }
    else if (ucErrL2 != 0x00)
    {
        usSWCode = 0x8535 + ucErrL2 - 1;
    }
    else if (ucErrL3 != 0x00)
    {
        usSWCode = 0x8550 + ucErrL3 - 1;
    }
    else
    {
        usSWCode = 0x8501;
    }

    return usSWCode;
}


/*********************************************************************************************************
 * Function Name  : PanProcess
 * Description    : ���˺Ŵ���
 * Input          : pucSource-Դ����, ucSourceLen-Դ���ݳ���
 * Output         : pucDest-Ŀ������, pucDestLen-Ŀ�����ݳ���
 * Return         : 1-�ɹ�, 0-ʧ��
 **********************************************************************************************************/
static unsigned char PanProcess(unsigned char *pucSource, unsigned char ucSourceLen, unsigned char *pucDest, unsigned char *pucDestLen, unsigned char ucCardType)
{
    unsigned char aucBuf[24], ucLen = 0;
    unsigned char ucKeyIndex = stParConlist.ucTrackEncrypKey;
    if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
    {
        ucKeyIndex = DUKPT_WK_TDK_REQUIRE;
    }
    switch (stParConlist.ucPanPro)
    {
    case 1: //����ֱ�ӷ���
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return 1;
        // break;

    case 2:                                                  //��䳤�Ⱥ�0
        if ((*(pucSource + ucSourceLen - 1) | 0xF0) == 0xFF) //ת����BCD�Ժ���������һλ�����f
        {
            ucLen = 2 * ucSourceLen - 1;
        }
        else
        {
            ucLen = 2 * ucSourceLen;
        }
        aucBuf[0] = ucLen;
        memcpy(aucBuf + 1, pucSource, ucSourceLen);
        ucLen = ucSourceLen + 1;
        while (ucLen % 8)
        {
            aucBuf[ucLen++] = 0x00;
        }
        break;

    case 3: //�������������ģ�IC����䳤�Ⱥ�0�����
        if (ucCardType == 0)
        {
            memcpy(pucDest, pucSource, ucSourceLen);
            *pucDestLen = ucSourceLen;
            return 1;
        }
        else
        {
            if ((*(pucSource + ucSourceLen - 1) | 0xF0) == 0xFF) //ת����BCD�Ժ���������һλ�����f
            {
                ucLen = 2 * ucSourceLen - 1;
            }
            else
            {
                ucLen = 2 * ucSourceLen;
            }
            aucBuf[0] = ucLen;
            memcpy(aucBuf + 1, pucSource, ucSourceLen);
            ucLen = ucSourceLen + 1;
            while (ucLen % 8)
            {
                aucBuf[ucLen++] = 0x00;
            }
        }
        break;

    default: //����
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return 1;
        // break;
    }
    TRACE("��������˺ų��� : %d\r\n", ucLen);
    TRACE("��������˺� : ");
    TRACEBUF(aucBuf, ucLen);

    if (1 != DataEncryptProcess(aucBuf, pucDest, ucLen, ucKeyIndex))
    {
        return 0;
    }
    *pucDestLen = ucLen;
    TRACE("���ܺ�����˺� : ");
    TRACEBUF(pucDest, *pucDestLen);

    return 1;
}

//���55��
static char PackIcCardData(unsigned short *pusTagList, unsigned char *pucBuf, unsigned short *pusBufLen)
{
    unsigned char i;
    unsigned char *pbuf;
    unsigned int TempLen;
    short sRc;

    pbuf = pucBuf;
    for (i = 0; pusTagList[i] != 0xFFFF; i++)
    {
        TRACE("TAG_%4x", pusTagList[i]);
        if ((pusTagList[i] & 0xFF00) != 0)
        {
            *pbuf++ = (unsigned char)((pusTagList[i] >> 8) & 0xFF);
        }
        *pbuf++ = (unsigned char)(pusTagList[i] & 0xFF);

        sRc = Lib_EmvGetTlv(pusTagList[i], pbuf + 1, *pusBufLen, &TempLen);
        if (0 != sRc)
        {
            // TAG_9F27 ��TAG_9F74��TAG_008A���Ǳر����ݣ����ܻ�ȡ�����������ȡ�������Լ���ֵ
            if (pusTagList[i] == 0x9F27)
            {
                *pbuf++ = 0x01;
                *pbuf++ = 0x01;
                continue;
            }

            if (pusTagList[i] == 0x9F74)
            {
                *pbuf++ = 0x06;
                memcpy(pbuf, "\x45\x43\x43\x30\x30\x31", 6);
                pbuf += 6;
                continue;
            }

            if (pusTagList[i] == 0x008A)
            {
                *pbuf++ = 0x02;
                memcpy(pbuf, "\x59\x31", 2);
                pbuf += 2;
                continue;
            }

            if (pusTagList[i] == 0x9F34)
            {
                *pbuf++ = 0x03;
                memcpy(pbuf, "\x00\x00\x00", 6);
                pbuf += 3;
                continue;
            }

            if (pusTagList[i] == 0x9F63)
            {
                pbuf -= 2;
                TRACE("Get TAG_%04X error\r\n", pusTagList[i]);
                continue;
            }
            else
            {
                pbuf--;
                if ((pusTagList[i] & 0xFF00) != 0)
                {
                    pbuf--;
                }

                TRACE("Get TAG_%04X error\r\n", pusTagList[i]);
                continue;
            }
        }
        *pbuf++ = TempLen;
        pbuf += TempLen;
    }

    *pusBufLen = pbuf - pucBuf;
    return 0;
}

/*******************************************************************************
 * Function Name  : ICCardDataProcess
 * Description    : IC��55�����ݴ���
 * Input          : pucSource-55��Դ����, usSourceLen-55��Դ���ݳ���
 * Output        : pucDest-Ŀ������, pucDestLen-Ŀ�����ݳ���
 * Return         : 1-�ɹ�, 0-ʧ��
 *******************************************************************************/
static char ICCardDataProcess(unsigned char *pucSource, unsigned short usSourceLen, unsigned char *pucDest, unsigned short *pusDestLen)
{
    unsigned short usTemBuflen = 0, i = 0;
    unsigned char ucDiff;
    unsigned char ucKeyIndex = stParConlist.ucTrackEncrypKey;
    unsigned int ulLen;
	if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
	{
		ucKeyIndex = DUKPT_WK_TDK_REQUIRE;
	}

    TRACE("55�򳤶� : %d\r\n", usSourceLen);
    TRACE("55������ : ");
    TRACEBUF(pucSource, usSourceLen);
    switch (stParConlist.ucICCardPro)
    {
    case 1: //����ֱ�ӷ���
        memcpy(pucDest, pucSource, usSourceLen);
        *pusDestLen = usSourceLen;
        return 1;
        // break;

    case 2: //��һ��0x80���ٲ�0x00��8�ı���
        *(pucSource + usSourceLen) = 0x80;
        usTemBuflen = usSourceLen + 1;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucSource + usTemBuflen, 0x00, padLen);
            usTemBuflen += padLen;
        }

        break;

    case 3: //��0xFF��8�ı���
        usTemBuflen = usSourceLen;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucSource + usTemBuflen, 0xff, padLen);
            usTemBuflen += padLen;
        }

        break;

    case 4: //��0x80��8�ı���
        usTemBuflen = usSourceLen;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucSource + usTemBuflen, 0x80, padLen);
            usTemBuflen += padLen;
        }

        break;

    case 5: // 2�ֽڳ���+55��+��λ�ֽ�0
        *pucDest = (usSourceLen >> 8) & 0xFF;
        *(pucDest + 1) = usSourceLen & 0xFF;
        memcpy(pucDest + 2, pucSource, usSourceLen);
        usTemBuflen = usSourceLen + 2;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucDest + usTemBuflen, 0x00, padLen);
            usTemBuflen += padLen;
        }

        memcpy(pucSource, pucDest, usTemBuflen);
        break;

    case 6: // PKCS5���
        usTemBuflen = usSourceLen;
        while (usTemBuflen % 8)
        {
            usTemBuflen++;
        }
        ucDiff = usTemBuflen - usSourceLen;
        usTemBuflen = usSourceLen;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucSource + usTemBuflen, ucDiff, padLen);
            usTemBuflen += padLen;
        }

        break;

    case 7: //���Ӵŵ����ݺͳ��Ⱥ����(1�ֽڶ��ŵ�����+���ŵ�����+2�ֽ�55�򳤶�+55������)
        if (0 != Lib_EmvGetTlv(0x0057, pucDest + 1, *pusDestLen, &ulLen))
        {
            return 0;
        }
        TRACE("���ŵ���Ч���� : ");
        TRACEBUF(pucDest + 1, ulLen);

        if ((*(pucDest + ulLen) | 0xF0) == 0xFF) //�ŵ��������һλΪf
        {
            TRACE("�ŵ��������һλΪF\r\n");
            *pucDest = ulLen * 2 - 1;
            usTemBuflen = ulLen;
            *(pucDest + usTemBuflen) &= 0xF0;
            *(pucDest + usTemBuflen) |= (usSourceLen * 2) / 256 / 16;
            usTemBuflen++;

            ulLen = ((((usSourceLen * 2) / 256) % 16) << 4) | (((usSourceLen * 2) % 256) / 16);
            *(pucDest + usTemBuflen) = ulLen;
            usTemBuflen++;

            ulLen = ((((usSourceLen * 2) % 256) % 16) << 4) | (*pucSource / 16);
            *(pucDest + usTemBuflen) = ulLen;
            usTemBuflen++;

            for (i = 0; i < (usSourceLen - 1); i++)
            {
                ulLen = ((*(pucSource + i) % 16) << 4) | (*(pucSource + i + 1) / 16);
                *(pucDest + usTemBuflen) = ulLen;
                usTemBuflen++;
            }

            ulLen = ((*(pucSource + i) % 16) << 4) | 0x0F;
            *(pucDest + usTemBuflen) = ulLen;
            usTemBuflen++;

            if (usTemBuflen % 8)
            {
                unsigned short padLen = 8 - (usTemBuflen % 8);
                memset(pucDest + usTemBuflen, 0x00, padLen);
                usTemBuflen += padLen;
            }

            memcpy(pucSource, pucDest, usTemBuflen);
        }
        else
        {
            TRACE("�ŵ��������һλ��ΪF\r\n");
            *pucDest = ulLen * 2;
            usTemBuflen = ulLen + 1;
            *(pucDest + usTemBuflen) = (usSourceLen * 2) / 256;
            usTemBuflen++;
            *(pucDest + usTemBuflen) = (usSourceLen * 2) % 256;
            usTemBuflen++;
            memcpy(pucDest + usTemBuflen, pucSource, usSourceLen);
            usTemBuflen += usSourceLen;

            if (usTemBuflen % 8)
            {
                unsigned short padLen = 8 - (usTemBuflen % 8);
                memset(pucDest + usTemBuflen, 0x00, padLen);
                usTemBuflen += padLen;
            }

            memcpy(pucSource, pucDest, usTemBuflen);
        }
        break;

    case 8: //���00
    case 9: //���00
        usTemBuflen = usSourceLen;

        if (usTemBuflen % 8)
        {
            unsigned short padLen = 8 - (usTemBuflen % 8);
            memset(pucSource + usTemBuflen, 0x00, padLen);
            usTemBuflen += padLen;
        }

        break;

    default:
        memcpy(pucDest, pucSource, usSourceLen);
        *pusDestLen = usSourceLen;
        return 1;
        // break;
    }
    TRACE("�����55�����ݳ��� : %d\r\n", usTemBuflen);
    TRACE("�����55������ : ");
    TRACEBUF(pucSource, usTemBuflen);

    if (1 != DataEncryptProcess(pucSource, pucDest, usTemBuflen, ucKeyIndex))
    {
        return 0;
    }

    if (stParConlist.ucICCardPro == 8)
    {
        memcpy(pucSource, pucDest, usTemBuflen);
        Lib_Int2Bcd(usSourceLen, pucDest, 2);
        memcpy(pucDest + 2, pucSource, usTemBuflen);
        *pusDestLen = usTemBuflen + 2;
    }
    else
    {
        *pusDestLen = usTemBuflen;
    }
    TRACE("���ܺ��55�����ݳ��� : %d\r\n", *pusDestLen);
    TRACE("���ܺ��55������ : ");
    TRACEBUF(pucDest, *pusDestLen);
    return 1;
}


/*********************************************************************************************************
 * Function Name  : TrackDataProcess
 * Description    : ���ŵ������ŵ������ŵ���Ч���ݴ���
 * Input          : pucSource-Դ����, ucSourceLen-Դ���ݳ���,ucTrack-�ŵ�,ucTrackProcess-�ŵ�������ʽ
 * Output         : pucDest-Ŀ������, pucDestLen-Ŀ�����ݳ���
 * Return         : 1-�ɹ�, 0-ʧ��
 **********************************************************************************************************/
static unsigned char TrackDataProcess(unsigned char *pucSource, unsigned char ucSourceLen, unsigned char *pucDest, unsigned char *pucDestLen, unsigned char ucTrack, unsigned char ucTrackProcess)
{
    unsigned char aucBuf[255];
	unsigned short ucLen = 0;
    unsigned char i = 0;
    unsigned char ucKeyIndex = stParConlist.ucTrackEncrypKey;
	if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
	{
		ucKeyIndex = DUKPT_WK_TDK_REQUIRE;
	}
    TRACE("�ŵ����ݳ��� : %d\r\n", ucSourceLen);
    TRACE("�ŵ����� : ");
    TRACEBUF(pucSource, ucSourceLen);

    switch (ucTrackProcess) //�ŵ����ݴ���
    {
    case 1: //����ֱ�ӷ���
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return 1;
        //break;

    case 2: //��0xFF��8�ı���
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;

        if (ucLen % 8)
        {
            unsigned short padLen = 8 - (ucLen % 8);
            memset(aucBuf + ucLen, 0xFF, padLen);
            ucLen += padLen;
        }

        break;

    case 3: //��0x80��8�ı���
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;

        if (ucLen % 8)
        {
            unsigned short padLen = 8 - (ucLen % 8);
            memset(aucBuf + ucLen, 0x80, padLen);
            ucLen += padLen;
        }

        break;

    case 4: //���ּ���
        memcpy(aucBuf, pucSource + ucSourceLen - 1 - 8, 8);
        ucLen = 8;
        break;

    case 5: //��ʽ��
    case 9: //��ʽ��
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;
        if (SDK_TRACK2 == ucTrack) //���ŵ�,��0xff��24�ֽ�
        {
            if (ucLen < 24)
            {
                memset(aucBuf + ucLen, 0xFF, 24 - ucLen);
                ucLen = 24;
            }
        }
        else //���ŵ�,��0xff��56�ֽ�
        {
            if (ucLen < 56)
            {
                memset(aucBuf + ucLen, 0xFF, 56 - ucLen);
                ucLen = 56;
            }
        }
        break;

    case 6: //��0xFF��80�ֽ�
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;

        if (ucLen < 80)
        {
            memset(aucBuf + ucLen, 0xFF, 80 - ucLen);
            ucLen = 80;
        }

        break;

    case 7:                                                  //��䳤�Ⱥ�0
        if ((*(pucSource + ucSourceLen - 1) | 0xF0) == 0xFF) //ת����BCD�Ժ�Ĵŵ��������һλ�����f
        {
            ucLen = 2 * ucSourceLen - 1;
            *(pucSource + ucSourceLen - 1) &= 0xF0;
        }
        else
        {
            ucLen = 2 * ucSourceLen;
        }

        if (SDK_TRACK2 == ucTrack) //���ŵ��ĳ���ռһ���ֽ�
        {
            IntToBcd(ucLen, aucBuf, 1);
            memcpy(aucBuf + 1, pucSource, ucSourceLen);
            ucLen = ucSourceLen + 1;
        }
        else //���ŵ��ĳ���ռ�����ֽ�
        {
            IntToBcd(ucLen, aucBuf, 2);
            memcpy(aucBuf + 2, pucSource, ucSourceLen);
            ucLen = ucSourceLen + 2;
        }

        if (ucLen % 8)
        {
            unsigned short padLen = 8 - (ucLen % 8);
            memset(aucBuf + ucLen, 0x00, padLen);
            ucLen += padLen;
        }

        break;

    case 8: // ASC�벹0x00��8�ı���
        BcdToAsc(pucSource, (char *)aucBuf, ucSourceLen);
        ucLen = ucSourceLen * 2;
        if (aucBuf[ucLen - 1] > 0x40) //���һλΪ��λ�ֽ�f
        {
            ucLen -= 1;
        }

        for (i = 0; i < ucLen; i++)
        {
            if (aucBuf[i] > 0x40) // Dת����'='
            {
                aucBuf[i] = 0x3D;
            }
        }

        if (ucLen % 8)
        {
            unsigned short padLen = 8 - (ucLen % 8);
            memset(aucBuf + ucLen, 0x00, padLen);
            ucLen += padLen;
        }
        break;

    case 10:                       //���ŵ���0xFF��8�ı�������ܡ����ŵ����ķ���
        if (SDK_TRACK2 == ucTrack) //���ŵ���0xFF��8�ı���
        {
            memcpy(aucBuf, pucSource, ucSourceLen);
            ucLen = ucSourceLen;

            if (ucLen % 8)
            {
                unsigned short padLen = 8 - (ucLen % 8);
                memset(aucBuf + ucLen, 0xFF, padLen);
                ucLen += padLen;
            }
        }
        else //���ŵ����ķ���
        {
            memcpy(pucDest, pucSource, ucSourceLen);
            *pucDestLen = ucSourceLen;
            return 1;
        }
        break;

    case 11: //���ŵ���0xFF��24�ֽں���ܡ����ŵ���0xFF��8�ı��������
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;
        if (SDK_TRACK2 == ucTrack) //���ŵ���0xFF��24�ֽ�
        {
            if (ucLen < 24)
            {
                memset(aucBuf + ucLen, 0xFF, 24 - ucLen);
                ucLen = 24;
            }
        }
        else //���ŵ���0xFF��8�ı���
        {
            if (ucLen % 8)
            {
                unsigned short padLen = 8 - (ucLen % 8);
                memset(aucBuf + ucLen, 0xFF, padLen);
                ucLen += padLen;
            }
        }
        break;

    case 12: //���ŵ���0xFF��24�ֽں���ܡ����ŵ���0xFF��8�ı��������
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;
        if (SDK_TRACK2 == ucTrack) //���ŵ���0xFF��24�ֽ�
        {
            if (ucLen < 24)
            {
                memset(aucBuf + ucLen, 0xFF, 24 - ucLen);
                ucLen = 24;
            }
        }
        else //���ŵ�ASC����Ϊ16�ֽڵı�������8�ֽ�0xFF������0xFF��8�ı��������
        {
            if ((*(pucSource + ucSourceLen - 1) | 0xF0) == 0xFF) //ת����BCD�Ժ�Ĵŵ��������һλ�����f
            {
                if (ucLen % 8)
                {
                    unsigned short padLen = 8 - (ucLen % 8);
                    memset(aucBuf + ucLen, 0xFF, padLen);
                    ucLen += padLen;
                }
            }
            else
            {
                if (ucLen % 8)
                {
                    unsigned short padLen = 8 - (ucLen % 8);
                    memset(aucBuf + ucLen, 0xFF, padLen);
                    ucLen += padLen;
                }
                else
                {
                    memset(aucBuf + ucLen, 0xFF, 8);
                    ucLen += 8;
                }
            }
        }
        break;

    case 13:                                                 //��䳤�Ⱥ�0
        if ((*(pucSource + ucSourceLen - 1) | 0xF0) == 0xFF) //ת����BCD�Ժ�Ĵŵ��������һλ�����f
        {
            i = 2 * ucSourceLen - 1;
            *(pucSource + ucSourceLen - 1) &= 0xF0;
        }
        else
        {
            i = 2 * ucSourceLen;
        }
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;

        if (ucLen % 8)
        {
            unsigned short padLen = 8 - (ucLen % 8);
            memset(aucBuf + ucLen, 0x00, padLen);
            ucLen += padLen;
        }

        break;

    default: //����
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return 1;
        // break;
    }
    TRACE("����Ĵŵ����ݳ��� : %d\r\n", ucLen);
    TRACE("����Ĵŵ����� : ");
    TRACEBUF(aucBuf, ucLen);

    if (1 != DataEncryptProcess(aucBuf, pucDest, ucLen, ucKeyIndex))
    {
        return 0;
    }

    if (4 == ucTrackProcess) //���ּ���
    {
        memcpy(pucSource + ucSourceLen - 1 - 8, pucDest, 8);
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
    }
    else if (13 == ucTrackProcess) //ƴ�ӳ���
    {
        TRACE("i = %d\r\n", i);
        memcpy(pucSource, pucDest, ucLen);
        IntToBcd(i, pucDest, 2);
        memcpy(pucDest + 2, pucSource, ucLen);
        *pucDestLen = ucLen + 2;
    }
    else
    {
        *pucDestLen = ucLen;
    }
    TRACE("���ܺ�Ĵŵ����ݳ��� : %d\r\n", *pucDestLen);
    TRACE("���ܺ�Ĵŵ����� : ");
    TRACEBUF(pucDest, *pucDestLen);

    return 1;
}

u8 GetRandom(u8 *pucRecv, u8 *pucRandom, u8 *pucRandomNum)
{
    u8 i = 0, j = 0, k = 0;
    unsigned long ulSysTime = 0;

    ulSysTime = Lib_SysGetTimer(); //�ڲ�����8�ֽ������
    memmove(pucRandom, (u8 *)&ulSysTime, 4);
    memcpy(pucRandom + 4, pucRandom, 4);

    if (!Lib_AlgDes(NULL, (u8 *)"\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", pucRandom, 8, MODE_ECB|ENCRYPTION|DOUBLE_KEY))
    {
        return 0;
    }
    TRACE("Generate Random : ");
    TRACEBUF(pucRandom, 8);

    for (i = 0; i < 16; i++) //����������ĸ�ʽ���������
    {
        if (stParConlist.ucRandomTag1 == stParConlist.aucRandomMode[i]) //�̶��ַ�
        {
            g_aucRandom[i] = stParConlist.ucRandomTag1;
        }
        else if (stParConlist.ucRandomTag2 == stParConlist.aucRandomMode[i]) //ָ����ַ�
        {
            g_aucRandom[i] = *(pucRecv + j);
            j++;
        }
        else if (stParConlist.ucRandomTag3 == stParConlist.aucRandomMode[i]) //�ڲ������ַ�
        {
            if (k < 8)
            {
                g_aucRandom[i] = *(pucRandom + k);
            }
            else //��Ҫ8�������ڲ����ɵ������ʱ�����ڲ����ɵ�8�ֽ��������ѭ��ȡ
            {
                g_aucRandom[i] = *(pucRandom + (k - 8));
            }
            k++;
        }
        else //�������ʽ�к�����Tag����ʾ�������8�ֽ�Ϊ�����
        {
            if (i >= 8) //����Tagֻ�ܴ������������ʽ�еĺ�8�ֽ�
            {
                g_aucRandom[i] = g_aucRandom[i - 8] ^ 0xFF;
            }
            else
            {
                return 0;
            }
        }
    }
    *pucRandomNum = k;
    TRACE("RandomNum = %d\r\n", *pucRandomNum);
    TRACE("Random :");
    TRACEBUF(g_aucRandom, 16);
    return 1;
}


short EmvDemo(unsigned char cardMode)
{
    ST_KERNEL_TRANS stTrans;
    ST_KERNEL_RESULT stResult;
    short errCode;
    unsigned char ucKeyIndex =0;
    unsigned char aucBuf[512];
    unsigned short uslen = 0, usTemlen;
    unsigned int ulLen;
    unsigned char aucTemBuf[512];
    u16 usTagList[50];
    unsigned char aucDukptKsn[10];
    unsigned char ucBufLen = 0, ucTemBuflen = 0;
    u8 aucProRandom[8], ucParNum = 0; //Internally generates 8-byte random numbers
    unsigned int i;
    //unsigned char aucPinBlock[8];
    //unsigned int uiRemoveTimeout = 0;
    unsigned char aucResponeData[512];
    unsigned short usResponeDataLen = 0;
    g_usTradeMsgLen = 0;

    memset((unsigned char *)&stTrans, 0, sizeof(stTrans));
    if (SCI_DETECETED == cardMode)
    {
        stTrans.channelType = TRANS_CHN_TYPE_SCI;          //   0 -contact��1 -Contacless
    }
    else if (NFC_DETECETED == cardMode)
    {
        stTrans.channelType = TRANS_CHN_TYPE_NFC;          //  0 -contact��1 -Contacless
    }
    stTrans.forceOnline = 1;                 // mandatory online
    stTrans.cardNoConfirm = 0;               // do not perform card number confirmation
    stTrans.transType = 0; // Transaction Type  n2  9C   0-Pay for consumption
    stTrans.currencyExp = 2;
    memcpy(stTrans.transAmt, "\x00\x00\x00\x00\x01\x00", 6); // Amount of the transaction n12  9F02
    memcpy(stTrans.otherAmt, "\x00\x00\x00\x00\x00\x00", 6);
    memcpy(stTrans.countryCode, "\x01\x56", 2);
    memcpy(stTrans.currencyCode, "\x01\x56", 2);
    memcpy(stTrans.transDate, "\x22\x08\x10", 3); // Date of the transaction n8  YYYYMMDD  9A
    memcpy(stTrans.transTime, "\x13\x00\x01", 3); // time of the transaction n6  hhmmss    9F21
    memcpy(stTrans.posSer, "\x00\x00\x01", 3);          // Transaction serial number n6  9F41


    TRACE("EMV kernel init\r\n");
    Lib_EmvKernelInit(&stEMVCallback);

    TRACE("start EMV process\r\n");
    // EMV process
    Lib_EmvProcess(&stTrans);

    TRACE("get EMV process result\r\n");
    // Get EMV process result
    memset((char*)&stResult, 0x00, sizeof(stResult));
    Lib_EmvGetKernelProcessResult(&stResult);

    TRACE("stResult:");
    TRACEBUF((unsigned char *)&stResult, sizeof(stResult));
	TRACE("ETAG trade status %x \r\n", stResult.ucStatus);

#if 1   //������EMV��������
    if (SDK_EMV_STATUS_ONLINE_REQUEST == (stResult.ucStatus & SDK_EMV_STATUS_NA))   // ����
    {
        // ��װ��������
        //PackIcCardData();
        //�������� ȱʡ


        // �����õ�������Ӧ���� ����aucResponeData ����Ӧ�ð���Tag8A��Tag91��Tag71��Tag72
        // ȱʡ
    }

    if (SDK_KERNEL_TYPE_EMV == stResult.ucKernel)
    {
        // 10.����������������ã�
        if (usResponeDataLen)
        {
            Lib_EmvAfterOnlineProcess(1, aucResponeData, usResponeDataLen);
        }
        else
        {
            Lib_EmvAfterOnlineProcess(0, NULL, 0);
        }

        Lib_EmvGetKernelProcessResult(&stResult); // ��ȡ���׽��
    }


    if (SDK_EMV_STATUS_APPROVED == stResult.ucStatus) // ��׼
    {
        return 0;
    }

    if (SDK_EMV_STATUS_DECLINED == stResult.ucStatus) // �ܾ�
    {
        return -1;
    }
#endif

#if 1 //55��ƴװ
    //Get pan��Use for calc PINBLOCK
    if (0 != Lib_EmvGetTlv(0x005A, aucBuf, sizeof(aucBuf), (unsigned int *)&ulLen))
    {
        if(TRANS_CHN_TYPE_NFC == stTrans.channelType)
        {
            Lib_EmvGetTlv(0x0057, aucBuf, sizeof(aucBuf), (unsigned int *)&ulLen);
        }
        else
        {
            TRACE("Get 5A fail");
            errCode = 0x8502;
            g_usTradeMsgLen = 0;
    		return errCode;
		}
    }
    TRACE("PAN:");
    TRACEBUF(aucBuf, ulLen);
    BcdToAsc(aucBuf, (char *)g_aucPAN, ulLen); //�����˺�תΪasc����ȫ�ֱ�������pinblockʱʹ��
    g_aucPAN[ulLen * 2] = '\0';

    // ȥ��β������F�����ɱ�������֤β�����ܻ����ܶ�F
    while (g_aucPAN[strlen((char *)g_aucPAN) - 1] > '9')
    {
        g_aucPAN[strlen((char *)g_aucPAN) - 1] = '\0';
    }

    g_ucPANLen = strlen((char *)g_aucPAN);

    g_aucTradeMsgBuf[0] = stTrans.channelType;
    g_usTradeMsgLen = 1;

    //�����к�
    if (0 != Lib_EmvGetTlv(0x5F34, aucBuf, sizeof(aucBuf), (unsigned int *)&ulLen))
    {
        // TRACE("ȡ�����к�ʧ�� ");
        // pstResp->usSwCode = SW8502;
        // return TY_ERR;
        aucBuf[0] = 0x00;
        ulLen = 1;
    }
    TRACE("Card serial number:");
    TRACEBUF(aucBuf, ulLen);
    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x01;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = ulLen;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucBuf, ulLen);
    g_usTradeMsgLen += ulLen;


    //PAN
    AscNum2bcdPad(g_aucPAN, aucBuf, g_ucPANLen, &ucBufLen, 0x0f);
    PanProcess(aucBuf, ucBufLen, aucTemBuf, &ucTemBuflen, 1);

    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x02;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = ucTemBuflen;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTemBuf, ucTemBuflen);
    g_usTradeMsgLen += ucTemBuflen;


    // 55��
    for (i = 0; i < 50; i++)
    {
        usTagList[i] = (stParConlist.aucTagList[i * 2] << 8) | stParConlist.aucTagList[i * 2 + 1];
    }

    uslen = sizeof(aucBuf);
    if (0 != PackIcCardData((unsigned short *)usTagList, aucBuf, &uslen))
    {
        TRACE("���55��ʧ�� ");
        errCode = 0x8502;
        g_usTradeMsgLen = 0;
        return errCode;
    }

    usTemlen = sizeof(aucTemBuf);
    if (1 != ICCardDataProcess(aucBuf, uslen, aucTemBuf, &usTemlen))
    {
        TRACE("55�����ݴ���ʧ�� ");
        errCode = 0x8025;
        g_usTradeMsgLen = 0;
        return errCode;
    }


    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x03;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = usTemlen / 256;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = usTemlen % 256;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTemBuf, usTemlen);
    g_usTradeMsgLen += usTemlen;


    //���ŵ���Ч����
    if (0 != Lib_EmvGetTlv(0x0057, aucBuf, sizeof(aucBuf), &ulLen))
    {
        TRACE("ȡ���ŵ���Ч����ʧ�� ");
        errCode = 0x8502;
        g_usTradeMsgLen = 0;
		return errCode;
    }

    if (1 != TrackDataProcess(aucBuf, ulLen, aucTemBuf, &ucTemBuflen, SDK_TRACK2, stParConlist.ucETrackPro))
    {
        TRACE("���ŵ���Ч���ݴ���ʧ�� ");
        errCode = 0x8025;
        g_usTradeMsgLen = 0;
        return errCode;
    }

    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x04;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = ucTemBuflen;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTemBuf, ucTemBuflen);
    g_usTradeMsgLen += ucTemBuflen;


    //����Ч������
    if (TRANS_CHN_TYPE_NFC != stTrans.channelType)
    {
        if (0 != Lib_EmvGetTlv(0x5F24, aucBuf, sizeof(aucBuf), &ulLen))
        {
            TRACE("ȡ����Ч��ʧ�� ");
            errCode = 0x8502;
            g_usTradeMsgLen = 0;
            return errCode;
        }
    }
    TRACE("����Ч��: ");
    TRACEBUF(aucBuf, ulLen);
    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x05;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = ulLen;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucBuf, ulLen);
    g_usTradeMsgLen += ulLen;
    //NFC��
    if (TRANS_CHN_TYPE_NFC == stTrans.channelType)
    {
        TRACE("NFC set: \r\n");
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x08;
        g_usTradeMsgLen++;
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 1;
        g_usTradeMsgLen++;
        if (SDK_EMV_CVM_ONLINE_PIN == (stResult.ucCvm & SDK_EMV_CVM_NA)) // ����PIN
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x01;
            TRACE("NFC set1: \r\n");
        }
        else if (SDK_EMV_CVM_SIGNATURE == (stResult.ucCvm & SDK_EMV_CVM_NA)) // ǩ��
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x02;
            TRACE("NFC set2: \r\n");
        }
        else if (SDK_EMV_CVM_CONFIRM_CODE_VERIFIED == (stResult.ucCvm & SDK_EMV_CVM_NA)) // ��֤��
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x04;
            TRACE("NFC set3: \r\n");
        }
        else
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x00;
            TRACE("NFC set4: \r\n");
        }
        g_usTradeMsgLen++;
    }

    //�ǽ����˺������߽��ס�ͨ��PINָ���ȡ��������
    //�Ӵ����˺ŷ����߽���(���߽��׳ɹ�����PIN����)����������(��PIN����)������ת����(����PIN��֤�ɹ�������PIN���ء�ͨ��PINָ���ȡ����)
    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x09;
    g_usTradeMsgLen++;
    if ((SDK_EMV_STATUS_ONLINE_REQUEST == stResult.ucStatus) || (SDK_EMV_STATUS_TC_TO_ARQC == stResult.ucStatus) || (SDK_EMV_STATUS_ARQC_ODA == stResult.ucStatus))
    {
        //�Ӵ�IC��
        if (TRANS_CHN_TYPE_SCI == stTrans.channelType)
        {
            TRACE("Online request.\r\n");
            memset(aucBuf, 0xFF, sizeof(aucBuf));
            if (0 == Lib_EmvGetTlv(0xFF02, aucBuf, sizeof(aucBuf), &ulLen))
            {
                TRACE("Online 1.\r\n");
                if (0 == memcmp(aucBuf, "\x00\x00\x00\x00\x00\x00\x00\x00", 8))
                {
                    TRACE("Online 2.\r\n");
                    memcpy(aucTemBuf, aucBuf, 8);
                }
                else
                {
                    TRACE("Online 3.\r\n");
                    if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
                    {
                        ucKeyIndex = DUKPT_WK_TPK;
                    }
                    else
                    {
                        ucKeyIndex = stParConlist.ucPinEncrypKey;
                    }
                    TRACE("PIN����\r\n ");
                    TRACEBUF(aucBuf,8);

                    if (1 != DataEncryptProcess(aucBuf, aucTemBuf, 8, ucKeyIndex))
                    {
                        TRACE("PIN����ʧ�� ");
                        //ExitICCardTrans();
                        errCode = 0x8025;
                        g_usTradeMsgLen = 0;
                        return errCode;
                    }
                    TRACE("PIN���ܳɹ�\r\n ");
                    TRACEBUF(aucTemBuf,8);
                }
                g_aucTradeMsgBuf[g_usTradeMsgLen] = 8;
                g_usTradeMsgLen++;
                memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTemBuf, 8);
                g_usTradeMsgLen += 8;
            }
            else
            {
                TRACE("Online 4.\r\n");
                g_aucTradeMsgBuf[g_usTradeMsgLen] = 8;
                g_usTradeMsgLen++;
                memset(g_aucTradeMsgBuf + g_usTradeMsgLen, 0xFF, 8);
                g_usTradeMsgLen += 8;
            }
        }
        else //NFC
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 1;
            g_usTradeMsgLen++;
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x80;
            g_usTradeMsgLen++;
        }
    }
    else if (SDK_EMV_STATUS_APPROVED == stResult.ucStatus) // 0-�ѻ���׼
    {
        TRACE("Transaction Approval.\r\n");
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 1;
        g_usTradeMsgLen++;
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x00;
        g_usTradeMsgLen++;
    }
    else //-1-�ܾ�
    {
        TRACE("Transaction Decline.\r\n");
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 1;
        g_usTradeMsgLen++;
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 0xFF;
        g_usTradeMsgLen++;
    }

    //���˺ŷ��������
    {
        //���������
        if (1 != GetRandom(stTrasactionSet.RandomInput , aucProRandom, &ucParNum))
        {
            errCode = 0x6F00;
            g_usTradeMsgLen = 0;
            return errCode;
        }

        if ((0 != ucParNum) && ((stParConlist.ucTrackEncrypKey >= 5) && (stParConlist.ucTrackEncrypKey <= 8))) //���������
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x06;
            g_usTradeMsgLen++;
            g_aucTradeMsgBuf[g_usTradeMsgLen] = ucParNum;
            g_usTradeMsgLen++;
            if (ucParNum > 8)
            {
                memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucProRandom, 8);
                memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen + 8, aucProRandom, ucParNum - 8);
            }
            else
            {
                memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucProRandom, ucParNum);
            }
            g_usTradeMsgLen += ucParNum;
        }
    }

    //�������κ���ˮ��
    if (0 != stParConlist.ucBatchAndTrace)
    {
        if ((0 == memcmp(g_aucTradeMsgBuf, "\x00\x00", 2)) || (g_aucTradeMsgBuf[0] == 0x10))
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x07;
        }
        else
        {
            g_aucTradeMsgBuf[g_usTradeMsgLen] = stParConlist.ucBatchAndTraceTag;
        }
        g_usTradeMsgLen++;
        g_aucTradeMsgBuf[g_usTradeMsgLen] = 6;
        g_usTradeMsgLen++;
        GetBatchNoAndTraceNo(g_aucTradeMsgBuf + g_usTradeMsgLen);
        g_usTradeMsgLen += 6;
    }

	//���˺ŷ���DUPKT KSN
    {
        // if (((stParConlist.ucTrackEncrypKey >= 9) && (stParConlist.ucTrackEncrypKey <= 18)) || ((stParConlist.ucPinEncrypKey >= 9) && (stParConlist.ucPinEncrypKey <= 18)))
        if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
        {
            Lib_DukptCurrenKsn(0, aucDukptKsn);
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x0A;
            g_usTradeMsgLen++;
            g_aucTradeMsgBuf[g_usTradeMsgLen] = 10;
            g_usTradeMsgLen++;
            memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucDukptKsn, 10);
            g_usTradeMsgLen += 10;

            Lib_DukptKsnIncrease(0);
        }
    }
    TRACE("Transaction end\r\n");
    TRACEBUF(g_aucTradeMsgBuf, g_usTradeMsgLen);
#endif
    return 0;
}


unsigned char PosParameterInit(unsigned char *pBuf)
{
    memcpy((u8 *)&stParConlist, pBuf, sizeof(ST_PARAMETER_CONFIG_LIST));
    return TRUE;
}

unsigned char DukptKeyInit(void)
{
    //DUKPT key inject
    unsigned short data_len = 0;
    unsigned char aucBuf[8]={0};
    unsigned char ksn[10]={0xFF,0xFF,0x98,0x76,0x54,0x32,0x10,0x00,0x00,0x00};

    //KSN-FFFF9876543210E10005
    //BDK-C1D0F8FB4958670DBA40AB1F3752EF0D IPEK-74E912996F1245CC1CF6F5C1E02FD05A
    //unsigned char ucIpek[16]={0x31,0x88,0xFB,0xDF,0x7A,0x1B,0x99,0x15,0xC7,0x90,0xA9,0x9B,0x2E,0xFF,0xEA,0x97};//������Կ(0xff ...)���ܺ��
    unsigned char ucBdk[16]={0x95,0xBB,0x5C,0x8A,0x49,0xAE,0xC9,0x71,0x4C,0x3E,0x09,0x65,0xC8,0xF6,0x9C,0x93}; //������Կ(0xff ...)���ܺ��
    unsigned char ucTestPinBlock[8]={0x04,0x12,0x43,0x89,0x99,0x9A,0xAA,0xAB};//04124389999AAAAB
    TRACE("Start test dukpt!!!\r\n");
    //	Lib_DukptKeyInject(0,0,ksn,0,ucIpek,16);//����IPEK
    Lib_DukptKeyInject(0,0,ksn,0,ucBdk,16);//����BDK
    //DUKPT encrypt test
    memcpy(aucBuf,ucTestPinBlock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    data_len = 8;
    Lib_DukptEncryptOrDecrypt(0,0,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);

    return TRUE;
}

unsigned char GetCardData(unsigned char *pBuf, unsigned char *pLen)
{
    *pLen = g_usTradeMsgLen;

    if(g_usTradeMsgLen == 0)
    {
        return 1;
    }
    memcpy(pBuf, g_aucTradeMsgBuf, g_usTradeMsgLen);
    return 0;
}

//trade pre-process
u8 ReadCardPreProcess(PST_PARAMETER_TRANSACTION_PRESET      pBuf)
{
    //�������-������
    memcpy((u8 *)&stTrasactionSet, (u8 *)pBuf, sizeof(ST_PARAMETER_TRANSACTION_PRESET));
    return 1;
}


unsigned char CardDemoInit(void)
{
    SetAlgorithmMode(2);//Switch to dukpt algorithm
    SetEcbOrCbcMode(0);//0- ecb, 1- cbc
    DukptKeyInit();//inject dukpt key
    PosParameterInit(aucPosParaDefault);//
    return TRUE;
}


//card transaction demo
short CardDemo(unsigned char cardMode)
{
    short errCode;

    ST_PARAMETER_TRANSACTION_PRESET pstTradePreset;
    unsigned char ucRandomData[16]={1,2,3,4,5,6,7,8,1,2,3,4,5,6,7,8};   //
    memcpy(pstTradePreset.RandomInput, ucRandomData, 16);
    ReadCardPreProcess(&pstTradePreset);


    //SetAlgorithmMode(0);//Switch to des algorithm

    //SetCipherInitializationVector(iv);//set initial vector
    SetAlgorithmMode(2);//Switch to dukpt algorithm
    SetEcbOrCbcMode(0);//0- ecb, 1- cbc

    switch(cardMode)
    {
    case SCI_DETECETED://Contact card
    case NFC_DETECETED://Contacless card
        TRACE("Start EMV Demo!!!\r\n");
        errCode =  EmvDemo(cardMode);
        break;

    case MSC_DETECETED: //Magnetic stripe cards
        TRACE("Start Mcc Demo!!!\r\n");
        errCode = MccDemo();
        break;

    default:
        errCode = 0x8001;//Invalid card
        break;
    }
    return errCode;
}

static signed short searchChar(unsigned char *pBuf, unsigned char ch, signed short startpos)
{
    signed short pos = startpos;

    if (startpos < 0)
    {
        return -1;
    }

    while (*(pBuf + pos) != 0)
    {
        if (*(pBuf + pos) == ch)
        {
            return pos;
        }
        pos++;
    }
    return -1;
}

// service code
static u8 GetCardSevCode(unsigned char *pucTrackBuf, unsigned char *pucCardSevCode, unsigned char *pucCardSevCodeLen)
{
    signed short sOffSet1;
    unsigned char *pucTrack2Buf;
    unsigned char ucLen;

    pucTrack2Buf = pucTrackBuf;

    sOffSet1 = searchChar(pucTrack2Buf, '=', 0); //�ҵ��Ⱥŵ�λ��
    if (sOffSet1 < 0)
    {
        return false;
    }
    sOffSet1++; //+1��Ϊ��Ч�ڵ���ʼλ

    sOffSet1 += 4; //+4Ϊ����������ʼλ

    Lib_AscNum2bcd(pucTrack2Buf + sOffSet1, pucCardSevCode, 3, &ucLen, 0x0f);
    *pucCardSevCodeLen = ucLen;
    //    Printf_STR_BUF("��Ƭ������� : ", pucCardSevCode, *pucCardSevCodeLen);
    return TRUE;
}

// valide data
u8 GetCardValidity(unsigned char *pucTrackBuf, unsigned char *pucCardValidity, unsigned char *pucCardValidityLen)
{
    signed short sOffSet1;
    unsigned char *pucTrack2Buf;
    unsigned char ucLen;

    pucTrack2Buf = pucTrackBuf;

    sOffSet1 = searchChar(pucTrack2Buf, '=', 0); //�ҵ��Ⱥŵ�λ��
    if (sOffSet1 < 0)
    {
        return false;
    }
    sOffSet1++; //+1��Ϊ��Ч�ڵ���ʼλ

    Lib_AscNum2bcd(pucTrack2Buf + sOffSet1, pucCardValidity, 4, &ucLen, 0x0f);
    *pucCardValidityLen = ucLen;
    //    Printf_STR_BUF("��Ƭ��Ч�� : ", pucCardValidity, *pucCardValidityLen);
    return TRUE;
}


// PAN
static void GetPANfromTrackData(unsigned char *pucTrackBuf, unsigned char *pucCardId, unsigned char *pucCardIdLen)
{
    signed short sOffSet1, sOffSet2;
    unsigned char *pucTrack2Buf;

    pucTrack2Buf = pucTrackBuf;

    sOffSet1 = searchChar(pucTrack2Buf, ';', 0); //�ҵ��ֺŵ�λ��
    if (sOffSet1 < 0)
    {
        return;
    }
    sOffSet2 = searchChar(pucTrack2Buf, '=', sOffSet1); //�ҵ��Ⱥŵ�λ��
    if (sOffSet2 < 0)
    {
        return;
    }
    sOffSet1++;           //+1��Ϊ���˺ŵ���ʼλ
    sOffSet2 -= sOffSet1; //���˺ŵĳ���

    if (sOffSet2 < 13 || sOffSet2 > 19)
    {
        return; //���˺ų��Ȳ���С��13 ���ܴ���19
    }

    //��pinblock��ʱ��Ҫ�õ�pan�����Խ�PAN�ַ�����ȫ�ֱ�����
    memcpy(g_aucPAN, pucTrack2Buf + sOffSet1, sOffSet2);
    g_ucPANLen = sOffSet2;

    memcpy(aucMacPanAscii + 1, g_aucPAN, g_ucPANLen);
    aucMacPanAscii[0] = g_ucPANLen;
    //    Printf_STR_BUF("aucMacPanAscii : ", aucMacPanAscii, aucMacPanAscii[0] + 1);

    // CUT PAN ,change to bcd���PAN����ż�������һλ�Ჹ��F
    Lib_AscNum2bcd(pucTrack2Buf + sOffSet1, pucCardId, sOffSet2, pucCardIdLen, 0x0f);
    //    Printf_STR_BUF("���˺�Ϊ : ", pucCardId, *pucCardIdLen);
}

#if defined(TRACK1_EN)
/*********************************************************************************************************
 * Function Name  : Track1Process
 * Description    : һ�ŵ����ݴ���
 * Input          : pucSource-Դ����, ucSourceLen-Դ���ݳ���,ucProcess-�ŵ�������ʽ,ucKey-��Կ
 * Output         : pucDest-Ŀ������, pucDestLen-Ŀ�����ݳ���
 * Return         : 0-�ɹ�, 1-ʧ��
 **********************************************************************************************************/
void Track1Process(u8 *pucSource, u8 ucSourceLen, u8 *pucDest, u8 *pucDestLen, u8 ucProcess)
{
    u8 aucBuf[128], ucLen = 0;
	u8 ucKeyIndex;
	if(g_ucSubAlgFlag == ALGORITHM_DUKPT)//DUKPT
	{
		ucKeyIndex = DUKPT_WK_TDK_REQUIRE;
	}
	else
	{
		ucKeyIndex = stParConlist.aucResver[2];
	}

    TRACE("Data length of track 1 : %d\r\n", ucSourceLen);
    TRACEBUF((char *)pucSource, ucSourceLen);
    switch (ucProcess) //һ�ŵ����ݴ���
    {
    case 1: //plaintext
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return;
        // break;

    case 2: //padded with 00 to a multiple of 8
        memcpy(aucBuf, pucSource, ucSourceLen);
        ucLen = ucSourceLen;
        while (ucLen % 8)
        {
            aucBuf[ucLen++] = 0x00;
        }
        break;

    default: //plaintext
        memcpy(pucDest, pucSource, ucSourceLen);
        *pucDestLen = ucSourceLen;
        return;
        // break;
    }
    TRACE("Data length of track 1 after padding : %d", ucLen);
    TRACEBUF((char *)aucBuf, ucLen);

    if (0 != DataEncryptProcess(aucBuf, pucDest, ucLen, ucKeyIndex))
    {
        memcpy(pucDest, aucBuf, ucLen);
    }
    *pucDestLen = ucLen;
    TRACE("Data length of track 1 after encryption : %d\r\n", *pucDestLen);
    TRACEBUF((char *)pucDest, *pucDestLen);

    return;
}
#endif


short MccDemo(void)
{
	unsigned char aucBuf[512];
	unsigned char ucLen = 0;
	unsigned char aucPanBuf[24], ucTmpLen = 0;
    short errCode = 0;
    u8 aucTmpBuf[SDK_TRACK_NUM][MSC_TMP_BUF_LEN];

#if defined(TRACK1_EN)
	signed short sOffSet1 = 0, sOffSet2 = 0;
#endif
	g_usTradeMsgLen = 0;
	if (!astCiTrack[SDK_TRACK2].ucTrackValid)
	{
		errCode = 0x8004;
		g_usTradeMsgLen = 0;
		return errCode;
	}

//DO_NEXT:
    TRACE("TRACK2 length = %d, TRACK3 length = %d\r\n", astCiTrack[SDK_TRACK2].ucTrackLen, astCiTrack[SDK_TRACK3].ucTrackLen);
    g_aucTradeMsgBuf[0] = TRANS_CHN_TYPE_MSC;
    g_usTradeMsgLen = 1;

    //get PAN
    GetPANfromTrackData(astCiTrack[SDK_TRACK2].pucTrackBuf, aucBuf, &ucLen);
    PanProcess(aucBuf, ucLen, aucPanBuf, &ucTmpLen, 0);
    g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x01;
    g_usTradeMsgLen++;
    g_aucTradeMsgBuf[g_usTradeMsgLen] = ucTmpLen;
    g_usTradeMsgLen++;
    memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucPanBuf, ucTmpLen);
    g_usTradeMsgLen += ucTmpLen;

    if (0 == memcmp(stParConlist.aucName, "\x47\x48\x4C\x00", 4)) // ����:��������GHL�ŵ����ݸ�ʽtrack1| track2| track3
    {
        ucTmpLen = 0;

#if defined(TRACK1_EN)
    //һ�ŵ�
    if (astCiTrack[SDK_TRACK1].ucTrackValid)
    {
        sOffSet1 = searchChar(astCiTrack[SDK_TRACK1].pucTrackBuf, '%', 0); //�ҵ�%��λ��
        sOffSet2 = searchChar(astCiTrack[SDK_TRACK1].pucTrackBuf, '?', 0); //�ҵ�?��λ��
        if ((sOffSet1 >= 0) && (sOffSet2 >= 0) && (sOffSet2 > sOffSet1))
        {
            sOffSet1++;
            ucLen = sOffSet2 - sOffSet1;
            memcpy(aucTmpBuf[SDK_TRACK2] + ucTmpLen, astCiTrack[SDK_TRACK1].pucTrackBuf + sOffSet1, ucLen);
            ucTmpLen += ucLen;
        }
    }
#endif

		//�ָ���
		aucTmpBuf[SDK_TRACK2][ucTmpLen++] = '|';

		//���ŵ�
		memcpy(aucTmpBuf[SDK_TRACK2] + ucTmpLen, astCiTrack[SDK_TRACK2].pucTrackBuf + 1, astCiTrack[SDK_TRACK2].ucTrackLen - 2);
		ucTmpLen += astCiTrack[SDK_TRACK2].ucTrackLen - 2;

		//�ָ���
		aucTmpBuf[SDK_TRACK2][ucTmpLen++] = '|';

		//���ŵ�
		if (astCiTrack[SDK_TRACK3].ucTrackValid)
		{
			memcpy(aucTmpBuf[SDK_TRACK2] + ucTmpLen, astCiTrack[SDK_TRACK3].pucTrackBuf + 1, astCiTrack[SDK_TRACK3].ucTrackLen - 2);
			ucTmpLen += astCiTrack[SDK_TRACK3].ucTrackLen - 2;
		}
	}
	else
	{
		//���ŵ�,ucTrackLen�ǰ�������? �ĳ���,ucTrackLen-2��ȥ���ˣ���?ֻ������
		Lib_AscNum2bcd(astCiTrack[SDK_TRACK2].pucTrackBuf + 1, aucTmpBuf[SDK_TRACK2], astCiTrack[SDK_TRACK2].ucTrackLen - 2, &ucTmpLen, 0x0f);
	}
	if (1 != TrackDataProcess(aucTmpBuf[SDK_TRACK2], ucTmpLen, aucTmpBuf[SDK_TRACK3], &ucLen, (u8)SDK_TRACK2, stParConlist.ucTrackPro))
	{
		errCode = 0x8025;
		g_usTradeMsgLen = 0;
		return errCode;
	}
	g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x02;
	g_usTradeMsgLen++;
	g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
	g_usTradeMsgLen++;
	memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTmpBuf[SDK_TRACK3], ucLen);
	g_usTradeMsgLen += ucLen;

	//���ŵ�
	if (astCiTrack[SDK_TRACK3].ucTrackValid)
	{
		Lib_AscNum2bcd(astCiTrack[SDK_TRACK3].pucTrackBuf + 1, aucTmpBuf[SDK_TRACK2], astCiTrack[SDK_TRACK3].ucTrackLen - 2, &ucTmpLen, 0x0f);
		if (1 != TrackDataProcess(aucTmpBuf[SDK_TRACK2], ucTmpLen, aucTmpBuf[SDK_TRACK3], &ucLen, (u8)SDK_TRACK3, stParConlist.ucTrackPro))
		{
			errCode = 0x8025;
			g_usTradeMsgLen = 0;
			return errCode;
		}
		g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x03;
		g_usTradeMsgLen++;
		g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
		g_usTradeMsgLen++;
		memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTmpBuf[SDK_TRACK3], ucLen);
		g_usTradeMsgLen += ucLen;
	}
	else
	{
		if (5 == stParConlist.ucTrackPro) //��ʽ��������Ҫ����
		{
			memset(aucTmpBuf[SDK_TRACK2], 0xFF, sizeof(aucTmpBuf[SDK_TRACK2])); // 56�ֽ�0XFF
			if (1 != TrackDataProcess(aucTmpBuf[SDK_TRACK2], 56, aucTmpBuf[SDK_TRACK3], &ucLen, (u8)SDK_TRACK3, stParConlist.ucTrackPro))
			{
				errCode = 0x8025;
				g_usTradeMsgLen = 0;
				return errCode;
			}
			g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x03;
			g_usTradeMsgLen++;
			g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
			g_usTradeMsgLen++;
			memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTmpBuf[SDK_TRACK3], ucLen);
			g_usTradeMsgLen += ucLen;
		}
	}

	// card valid date
	GetCardValidity(astCiTrack[SDK_TRACK2].pucTrackBuf, aucBuf, &ucLen);
	g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x04;
	g_usTradeMsgLen++;
	g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
	g_usTradeMsgLen++;
	memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucBuf, ucLen);
	g_usTradeMsgLen += ucLen;

	//��ȡ�������
	GetCardSevCode(astCiTrack[SDK_TRACK2].pucTrackBuf, aucBuf, &ucLen);
	g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x05;
	g_usTradeMsgLen++;
	g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
	g_usTradeMsgLen++;
	memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucBuf, ucLen);
	g_usTradeMsgLen += ucLen;

#if defined(TRACK1_EN)
	if (astCiTrack[SDK_TRACK1].ucTrackValid) //һ�ŵ�
	{
		sOffSet1 = searchChar(astCiTrack[SDK_TRACK1].pucTrackBuf, '%', 0); //�ҵ�%��λ��
		if (sOffSet1 < 0)
		{
			errCode = 0x8025;
			g_usTradeMsgLen = 0;
			return errCode;
		}

		sOffSet2 = searchChar(astCiTrack[SDK_TRACK1].pucTrackBuf, '?', sOffSet1); //�ҵ�?��λ��
		if (sOffSet2 < 0)
		{
			errCode = 0x8025;
			g_usTradeMsgLen = 0;
			return errCode;
		}
		TRACE("TRACK1 length = %d, sOffSet1 = %d, sOffSet2 = %d\r\n", astCiTrack[SDK_TRACK1].ucTrackLen, sOffSet1, sOffSet2);

		sOffSet1++;
		sOffSet2 -= sOffSet1; //һ�ŵ���Ϣ����
		Track1Process(astCiTrack[SDK_TRACK1].pucTrackBuf + sOffSet1, sOffSet2, aucTmpBuf[SDK_TRACK3], &ucLen, stParConlist.aucResver[1], ucKeyIndex);
		g_aucTradeMsgBuf[g_usTradeMsgLen] = 0x08;
		g_usTradeMsgLen++;
		g_aucTradeMsgBuf[g_usTradeMsgLen] = ucLen;
		g_usTradeMsgLen++;
		memcpy(g_aucTradeMsgBuf + g_usTradeMsgLen, aucTmpBuf[SDK_TRACK3], ucLen);
		g_usTradeMsgLen += ucLen;
	}
#endif
	TRACE("Transaction end\r\n");
	TRACEBUF(g_aucTradeMsgBuf, g_usTradeMsgLen);

	return 0;
}



void DukptTest(void)
{
    unsigned char aucBuf[512];
    unsigned short data_len =0;
    unsigned char ksn[10]={0xFF,0xFF,0x98,0x76,0x54,0x32,0x10,0x00,0x00,0x00};
    //KSN-FFFF9876543210E10005
    //BDK-C1D0F8FB4958670DBA40AB1F3752EF0D IPEK-74E912996F1245CC1CF6F5C1E02FD05A
    //unsigned char ipek[16]={0x31,0x88,0xFB,0xDF,0x7A,0x1B,0x99,0x15,0xC7,0x90,0xA9,0x9B,0x2E,0xFF,0xEA,0x97};//������Կ(0xff ...)���ܺ��
    unsigned char bdk[16]={0x95,0xBB,0x5C,0x8A,0x49,0xAE,0xC9,0x71,0x4C,0x3E,0x09,0x65,0xC8,0xF6,0x9C,0x93};//������Կ(0xff ...)���ܺ��
    unsigned char test_pinblock[8]={0x04,0x12,0x43,0x89,0x99,0x9A,0xAA,0xAB};//04124389999AAAAB
    TRACE("Start test dukpt!!!\r\n");
    SetAlgorithmMode(2);//�л���DUKPT�㷨
    SetEcbOrCbcMode(1);//����ģʽ
    //SetCipherInitializationVector(iv);//���ó�ʼ����
    //Lib_DukptKeyInject(0,0,ksn,0,ipek,16);//����IPEK
    Lib_DukptKeyInject(0,0,ksn,0,bdk,16);//����BDK

    //DUKPT test
    memcpy(aucBuf,test_pinblock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    data_len = 8;
    Lib_DukptEncryptOrDecrypt(0,0,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);

    memcpy(aucBuf,test_pinblock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    Lib_DukptEncryptOrDecrypt(0,1,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);

    memcpy(aucBuf,test_pinblock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    Lib_DukptEncryptOrDecrypt(0,2,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);

    memcpy(aucBuf,test_pinblock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    Lib_DukptEncryptOrDecrypt(0,3,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);

    memcpy(aucBuf,test_pinblock,8);
    TRACE("Start dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
    Lib_DukptEncryptOrDecrypt(0,4,0,aucBuf,&data_len);
    TRACE("End dukpt encrypt\r\n");
    TRACEBUF(aucBuf,8);
}

// ��LedsOnʹ��
#define LED_BIT_BLUE          0x01   // ����λ
#define LED_BIT_YELLOW        0x02   // �Ƶ�λ
#define LED_BIT_GREEN         0x04   // �̵�λ
#define LED_BIT_RED           0x08   // ���λ
// LED����(��Щ�ƿ�,�����Ĺر�)
short LedsControlOn(unsigned char ucLeds)
{
    if(ucLeds & LED_BIT_BLUE)
        Lib_LedControl(LED_TIP1, 1);
    else
        Lib_LedControl(LED_TIP1, 0);

    if(ucLeds & LED_BIT_YELLOW)
        Lib_LedControl(LED_TIP2, 1);
    else
        Lib_LedControl(LED_TIP2, 0);

    if(ucLeds & LED_BIT_GREEN)
        Lib_LedControl(LED_TIP3, 1);
    else
        Lib_LedControl(LED_TIP3, 0);

    if(ucLeds & LED_BIT_RED)
        Lib_LedControl(LED_TIP4, 1);
    else
        Lib_LedControl(LED_TIP4, 0);

    return 0;
}

//------------------------------------------------------------------------------
// Function     : CbAppDisplayMsg
// Description  : ����pstUird->ucIdentify��ʾ��Ӧ����
//                ����ucOpsStatus��pstUird-> ucStatus����LED��������
// Param IN     : pstUird       UIRD
//                ucOpsStatus   OPS ״̬
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2022/11/03 by dw
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
short CbAppDisplayMsg(ST_UIRD *pstUird, uint8 ucOpsStatus)
{
    uint32 ulHoldTime = 0, ulStartTime = 0, ulProcessTime = 0;

    if (NULL != pstUird)
    {
        if (UIRD_MSGID_NA != pstUird->ucIdentify)   // ��Ҫ��ʾ��������
        {
            Lib_LcdClrScreen();
        }

        // LCD
        switch (pstUird->ucIdentify)
        {
        case UIRD_MSGID_CARD_READ_OK:          // ��Ƭ��ȡOK
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Card read OK");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "Please remove card");
            break;

        case UIRD_MSGID_TRY_AGAIN:             // ����
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Present card again");
            break;

        case UIRD_MSGID_PLEASE_LOOK:             // ����
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Please look at your");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "handset to obtain further");
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, "instructions");
            break;

        case UIRD_MSGID_PLEASE_AUTH:             // ����
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Please authenticate");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "yourself to your device");
            UITextAlign(ALIGN_M, 3, DISP_MODE_NORMAL, "and try again");
            break;

        case UIRD_MSGID_APPROVED:              // ������׼
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Approved");
            break;

        case UIRD_MSGID_REMOVE_CARD:           // �Ƴ���Ƭ
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Please remove card");
            break;

        case UIRD_MSGID_WELCOME:               // ���л�ӭ����
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Welcome");
            break;

        case UIRD_MSGID_PRESENT_CARD:          // ��ӿ�
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Present card");
            break;

        case UIRD_MSGID_PROCESSING:            // ������
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Processing");
            break;

        case UIRD_MSGID_PRESENT_ONE_CARD:      // ����ͻ
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Please present");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "one card only");
            break;

        case UIRD_MSGID_APPROVED_SIGN:         // ������׼-ǩ��
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Approved");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "Please sign");
            break;

        case UIRD_MSGID_DECLINED:              // ���׾ܾ�
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Not Authorised");
            break;

        case UIRD_MSGID_ERROR_OTHER_CARD:      // ����-������
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Insert, swipe or try");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "another card");
            break;

        case UIRD_MSGID_INSERT_CARD:           // ���뿨Ƭ
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Please insert card");
            break;

        case UIRD_MSGID_CARD_ERROR:            // ��Ƭ���� JCB Bulletin No.012
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Card Error");
            break;

        case UIRD_MSGID_SEE_PHONE:             // ���ֻ�
            //2021-11-05
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "See your Phone for");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "Instructions");
            break;

        case UIRD_MSGID_AUTH_PLEASE_WAIT:      // ��֤��-���Ե�
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Authorising");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "Please Wait");
            break;

        case UIRD_MSGID_PIN_OVER_LIMIT:       // PIN���Դ�������
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Card read OK");
            break;

        case UIRD_MSGID_PIN_LAST_TRY:         // PIN���һ�γ���
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "PIN Last Try!");
            break;

        case UIRD_MSGID_PIN_VERIFY_OK:        // PIN��֤�ɹ�
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "PIN Ok.");
            break;

        case UIRD_MSGID_PIN_VERIFY_ERR:       // PIN��֤ʧ��
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "PIN Error!");
            break;

        case UIRD_MSGID_PLEASE_ENTER_PIN:
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Enter PIN");
            break;

        case UIRD_MSGID_PLEASE_INSERT_SWIPE_CARD:
            UITextAlign(ALIGN_M, 1, DISP_MODE_NORMAL, "Insert or swipe card");
            UITextAlign(ALIGN_M, 2, DISP_MODE_NORMAL, "Try another interface");
            break;

        case UIRD_MSGID_CLEAR_DISPLAY:         // ����
            break;

        default:                    // N/A
            break;
        }
    }

    // LED
    if ((OPS_STATUS_END_APPLICATION == (ucOpsStatus & OPS_STATUS_NA))      // ����Ӧ��
        || (OPS_STATUS_DECLINED == (ucOpsStatus & OPS_STATUS_NA))      // ���׾ܾ�
        || (OPS_STATUS_TRY_ANOTHER_INTERFACE == (ucOpsStatus & OPS_STATUS_NA)) // ��������
        )
    {
        LedsControlOn(LED_BIT_RED);
    }
    else if (NULL != pstUird)
    {
        // LED
        switch (pstUird->ucStatus)
        {
        case UIRD_STATUS_READY_TO_READ:        // ׼������
            LedsControlOn(LED_BIT_BLUE);
            break;

        case UIRD_STATUS_PROCESSING:           // ������
            LedsControlOn(LED_BIT_BLUE|LED_BIT_YELLOW);
            break;

        case UIRD_STATUS_CARD_READ_SUCCESS:    // �����ɹ�
            LedsControlOn(~LED_BIT_RED);
            break;

        case UIRD_STATUS_PROCESSING_ERROR:     // ��������
            LedsControlOn(LED_BIT_RED);
            break;

        default:                   // N/A
            break;
        }
    }

    // Hold Time
    if (NULL != pstUird)
    {
        ulHoldTime = BcdToInt(pstUird->aucHoldTime, sizeof(pstUird->aucHoldTime)) * 100;  // ��λ��100ms
    }

    ulStartTime = Lib_SysGetTimer();
    TRACE("ulStartTime = 0x%08X\n", ulStartTime);

    if ((NULL != pstUird) && (UIRD_STATUS_CARD_READ_SUCCESS == pstUird->ucStatus))
    {
        Lib_Beep(500);
        BeepOn();
    }
    else
    {
        if (((NULL != pstUird) && (UIRD_STATUS_PROCESSING_ERROR == pstUird->ucStatus))
            || (OPS_STATUS_END_APPLICATION == (ucOpsStatus & OPS_STATUS_NA))       // ����Ӧ��
            || (OPS_STATUS_DECLINED == (ucOpsStatus & OPS_STATUS_NA))              // ���׾ܾ�
            || (OPS_STATUS_TRY_ANOTHER_INTERFACE == (ucOpsStatus & OPS_STATUS_NA)) // ��������
            )
        {
            BeepOn();
        }
    }

    ulProcessTime = Lib_SysGetTimer() - ulStartTime;
    TRACE("ulProcessTime = %d; ulHoldTime = %d\n", ulProcessTime, ulHoldTime);

    if (ulHoldTime > ulProcessTime)
    {
        Lib_DelayMs(ulHoldTime - ulProcessTime);
    }

    LedsControlOn(0);

    return TY_OK;
}

//------------------------------------------------------------------------------
// Function     : CbAppConfirmHolderInfo
// Description  : ��ȡ�ֿ���֤����Ϣ�ȶԽ����
// Param IN     : pucInfo    �ֿ���֤����Ϣ��֤������+֤���ţ�
//                uiInfoLen  ��Ϣ���ݳ���
// Param OUT    : pucRes     �ȶԽ����0��ʶ��ƥ�䣬1��ʶƥ��
// Param IN/OUT :
// Return       :
// Other        : ��CVM��PBOC֧�֣��ʲ���������������ʾ�������
// Create       : 2022/11/03 by dw
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
short CbAppConfirmHolderInfo(uint8 * pucInfo, uint32 uiInfoLen, uint8 *pucRes)
{
    return TY_OK;
}



#endif


