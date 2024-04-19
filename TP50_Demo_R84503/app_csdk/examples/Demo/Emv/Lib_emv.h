/* lib_emv.h - header file for sdk_emv.c
 */

#ifndef __LIB_EMV_H__
#define __LIB_EMV_H__
#include "EmvDemo.h"

//-----------------------------------------------------------------------------
//EMV API Define
//-----------------------------------------------------------------------------

// EMV kernel callback function
typedef struct
{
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
    short (*pOnEmvGetTerminalCapk)(const unsigned char pucRid[5], unsigned char ucCapkIndex, unsigned char *pucCapk, unsigned short *pusCapkLen, unsigned char *pucExp, unsigned char *pucExpLen);

    /**
      * @method	pOnEmvGetTerminalAID
      * @brief	Get terminal AID parameter callback method
      * @param	uiAidIndex		:AID parameter index, start at 0
      * @param	pucTerAid		:output parameter, AID parameter buffer
      * @param	uiSize		    :AID parameter buffer size
      * @param	puiTerAidLen	:output parameter, the length of returned AID parameter
      * @retval					:0 -success, -1 -there is no AID parameter
      */
    short (*pOnEmvGetTerminalAID)(unsigned int uiAidIndex, unsigned char *pucTerAid, unsigned int uiSize, unsigned int *puiTerAidLen);

    /**
      * @method	pOnEmvCertRevolutionCheck
      * @brief	CA certificate revolution check callback method
      * @param	aucRID  		:RID, form TAG 4F
      * @param	ucCaIndex		:Certification authority public key index, TAG 8F
      * @param	aucCertSerial	:Certification authority public key serial number
      * @retval					:0 -not in the revolution list, -1 -in the revolution list
      */
    short (*pOnEmvCertRevolutionCheck)(const unsigned char aucRID[5], unsigned char ucCaIndex, const unsigned char aucCertSerial[3]);

    /**
      * @method	pOnEmvExceptionFileCheck
      * @brief	Application PAN blacklist check callback method
      * @param	pucPanBcd		:Application PAN, from TAG 5A, BCD format, Fill FF to 10 bytes at the end
      * @param	ucPanSerial		:Application PAN sequence number, TAG 5F34, n2
      * @retval					:0 -not in the blacklist, -1 -in the blacklist
      */
    short (*pOnEmvExceptionFileCheck)(const unsigned char pucPanBcd[10], unsigned char ucPanSerial);

    /**
      * @method	pOnEmvDispMsg
      * @brief	the user interface callback method
      * @param	ucIdentify		:user interface message identifier, refer to chapter 9 of EMV book A
      * @param	ucStatus		:user interface status, refer to chapter 9 of EMV book A
      * @retval					:0 -success, <0 -error code
      */
    short (*pOnEmvDispMsg)(ST_UIRD *ucIdentify, unsigned char ucStatus);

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
    short (*pOnEmvAppConfirm)(unsigned char ucAppNum, unsigned char *pucAppData, unsigned int uiDataLen, unsigned char *pucIndex);

    /**
      * @method	pOnEmvCardNoConfirm
      * @brief	confirm card number callback method
      * @param	pszPAN		    :string card number
      * @retval					:0 -success, -1029 -user cancel
      */
    short (*pOnEmvCardNoConfirm)(char *pszPAN);

    /**
      * @method	pOnEmvInputPIN
      * @brief	PIN input callback method
      * @param	ucPinType		:PIN type,  0 -offline pin, 1 -online pin
      * @param	pucPinBlock		:output 8 bytes PIN block
      * @param	ucLastTimes		:pin retry count
      * @retval					:0 -pin input success, -1013 -PIN bypass, -1029 -user cancel
      */
    short (*pOnEmvInputPIN)(const unsigned char ucPinType, unsigned char *pucPinBlock, const unsigned char ucLastTimes);

} ST_KERNEL_CALLBACK, *PST_KERNEL_CALLBACK;

// Transaction related parameters
typedef struct
{
    unsigned char channelType;      // Card type  0 -contact card, 1 -contactless card
    unsigned char forceOnline;      // Merchant mandatory online identification  0 -not mandatory online, 1 -mandatory online
    unsigned char cardNoConfirm;    // Identification of card number confirmation, 0 -do not perform card number confirmation, 1 -perform card number confirmation

    unsigned char transType;        // Transaction Type  n2  9C
    unsigned char currencyExp;      // Transaction currency expont n1  5F36
    unsigned char transAmt[6];      // Authorised Amount n12  9F02
    unsigned char otherAmt[6];      // Other Amount n12  9F03
    unsigned char countryCode[2];   // Terminal Country Code n3  9F1A
    unsigned char currencyCode[2];  // Transaction Currency Code n3  5F2A
    unsigned char transDate[3];     // Transaction Date n6  YYMMDD  9A
    unsigned char transTime[3];     // Transaction Time n6  hhmmss    9F21

    unsigned char merNameLen;       // Merchant Name Length  b 1B
    unsigned char merName[40];      // Merchant Name ans Var. 9F4E
    unsigned char posSer[3];        // Transaction Sequence Counter n6  9F41
    unsigned char merId[15];        // Merchant Identifier ans15  9F16
    unsigned char termId[8];        // Terminal Identification an8  9F1C

    // 扩展字段 20230825
    unsigned char procType;         // 流程类型  0 -EMV标准，1 -EMV简易，2 -Quick标准，3 -Quick简易（目前终端仅支持接触式EMV，非接触式EMV预留，Quick仅支持非接）
    unsigned char odaFlag;          // 脱机数据认证标识，仅适用于EMV标准模式 0 -不进行脱机数据认证（虚拟），1 -进行脱机数据认证
    unsigned char ecFlag;           // 支持电子现金交易标识，仅适用于EMV标准模式 0 -不支持电子现金交易，1 -支持电子现金交易
    unsigned char forceOnlinePin;   // 强制联机PIN，仅适用于EMV标准模式  0 -不强制，1 -强制联机PIN
    unsigned char restartFlag;      // 内核重启标识  0 -内核第一次启动，1 -内核重启

    unsigned char additionLen;      // 附加数据长度
    unsigned char addition[158];    // 附加数据，附加数据以TLV格式存在
} ST_KERNEL_TRANS, *PST_KERNEL_TRANS;

#define SDK_KERNEL_TYPE_NULL                    0 // no match kernel
#define SDK_KERNEL_TYPE_EMV                     1 // EMV
#define SDK_KERNEL_TYPE_UNIONPAY_QUICK          2 // UnionPay Quick pass
#define SDK_KERNEL_TYPE_VISA                    3 // VISA
#define SDK_KERNEL_TYPE_MASTER                  4 // MASTER Card
#define SDK_KERNEL_TYPE_AMERICA_EXPRESS         6 // America Express
#define SDK_KERNEL_TYPE_DISCOVER                7 // DISCOVER
#define SDK_KERNEL_TYPE_JCB                     8 // Japan Credit Bureau
#define SDK_KERNEL_TYPE_PURE                    0x2D // PURE内核        PURE规范没有定义，MADA(沙特规范)定义为2D
#define SDK_KERNEL_TYPE_MIR                     0x810643 // MIR(俄罗斯) MIR规范《Contactless Terminal Kernel Specification 2.3》
#define SDK_KERNEL_TYPE_RUPAY                   0x0D // RUPAY(印度) RUPAY规范《RuPay Contactless Terminal Specification 2.0.1》


#define SDK_EMV_STATUS_APPROVED                 0x10 // Transaction Approved
#define SDK_EMV_STATUS_DECLINED                 0x20 // Transaction Declined
#define SDK_EMV_STATUS_ONLINE_REQUEST           0x30 // Transaction Online Request
#define SDK_EMV_STATUS_END_APPLICATION          0x40 // end application
#define SDK_EMV_STATUS_SELECT_NEXT              0x50 // choose next
#define SDK_EMV_STATUS_TRY_ANOTHER_INTERFACE    0x60 // Try other interface
#define SDK_EMV_STATUS_TRY_AGAIN                0x70 // Try again
#define SDK_EMV_STATUS_NA                       0xF0 // N/A


// Add by lijingjing 2019.1.16  新增自定义状态
#define SDK_EMV_STATUS_TC_TO_ARQC               0x80 // 卡片返回TC后转联机
#define SDK_EMV_STATUS_TC_TO_AAC                0x90 // 卡片返回TC后转拒绝
#define SDK_EMV_STATUS_ARQC_ODA                 0xA0 // 联机ODA

#define SDK_EMV_STATUS_NON_FINA_TRANS_COMPL     0xB0 // NON_FINANCIAL TRANSACTION COMPLETED_RETRIEVAL
#define SDK_EMV_STATUS_NON_FINA_TRANS_DATA      0xC0 // NON_FINANCIAL TRANSACTION COMPLETED_DATA
#define SDK_EMV_STATUS_COMM_ERR_PAY_NOT_COMP    0xD0 // COMM ERROR PAY NOT COMP
#define SDK_EMV_STATUS_END_SERV_NOT_SUPPORT     0x41 // 结束应用（服务不允许）add at 2022 10 25


#define SDK_EMV_START_A                         0x00 // 启动代码：A
#define SDK_EMV_START_B                         0x10 // 启动代码：B
#define SDK_EMV_START_C                         0x20 // 启动代码：C
#define SDK_EMV_START_D                         0x30 // 启动代码：D
#define SDK_EMV_START_NA                        0xF0 // 启动代码：N/A

#define SDK_EMV_ONLINE_NA                       0xF0 // 联机响应数据：N/A


#define SDK_EMV_CVM_NO_CVM                      0x00 // 无需CVM
#define SDK_EMV_CVM_SIGNATURE                   0x10 // 签名
#define SDK_EMV_CVM_ONLINE_PIN                  0x20 // 联机PIN
#define SDK_EMV_CVM_CONFIRM_CODE_VERIFIED       0x30 // 验证确认码
#define SDK_EMV_CVM_NA                          0xF0 // CVM：N/A

// EMV kernel process result
typedef struct
{
    unsigned char ucKernel;     // Kernel type
    unsigned char ucStatus;     // The EMV kernel status
    unsigned char ucStart;      // 启动代码 add at 2020 09 02 by rjp
    unsigned char ucCvm;        // The CVM method
    unsigned char ucCmd;        // The last APDU command to card
    unsigned char ucErrL1;      // L1
    unsigned char ucErrL2;      // L2
    unsigned char ucErrL3;      // L3
    unsigned char aucSw1Sw2[2]; // SW1SW2
    unsigned char ucIdentify;   // The message Identifier of UIRD
} ST_KERNEL_RESULT, *PST_KERNEL_RESULT;

//-----------------------------------------------------------------------------
// method: Lib_EmvKernelInit
// brief:     EMV Kernel Init
// param[in]: pCallback      :PST_KERNEL_CALLBACK      EMV kernel callback function
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvKernelInit(PST_KERNEL_CALLBACK pCallback);

//-----------------------------------------------------------------------------
// method: Lib_EmvProcess
// brief:      Start EMV process
// param[in]: pstKernelTrans      :PST_KERNEL_TRANS   transaction parameters
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvProcess(const PST_KERNEL_TRANS pstKernelTrans);

//-----------------------------------------------------------------------------
// method: Lib_EmvAfterOnlineProcess
// brief:      Secondary card reading process after online
// param[in]: pucData      :online response data, TLV list format
// param[in]: ulLen      : the data length
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvAfterOnlineProcess(unsigned char ucOnlineRes, unsigned char *pucData, unsigned int ulLen);

//-----------------------------------------------------------------------------
// method: Lib_EmvGetKernelProcessResult
// brief:      Get EMV kernel process result
// param[in]: pstResult      :PST_KERNEL_RESULT
// param[out]: pstResult      : EMV kernel process result
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvGetKernelProcessResult(PST_KERNEL_RESULT pstResult);

//-----------------------------------------------------------------------------
// method: Lib_EmvGetTlv
// brief:      	Getting data from the EMV kernel
// param[in]: uiTag      :TLV-BER format tag
// param[in]: pucValue      :tag data Buffer
// param[in]: uiSize      : data Buffer size
// param[in]: puiLenth      :tag data length Buffer
// param[out]: pucValue      :get tag data
// param[out]: puiLenth      :tag data length
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvGetTlv(unsigned int uiTag, unsigned char *pucValue, unsigned int uiSize, unsigned int *puiLenth);


//-----------------------------------------------------------------------------
// method: Lib_EmvSetTlv
// brief:      	Setting data to the EMV kernel
// param[in]: uiTag      :TLV-BER format tag
// param[in]: pucValue      :tag data Buffer
// param[in]: uiLenth      :tag data length
// retval:  :0 -success, <0 -error code
// remarks:
//-----------------------------------------------------------------------------
short Lib_EmvSetTlv(unsigned int uiTag, unsigned char *pucValue, unsigned int uiLenth);

//-----------------------------------------------------------------------------
// method: Lib_EmvGetKernelHash
// brief:     Get	the EMV kernel hash
// param[out]: pucOut         :get EMV kernel hash
// param[out]: pucOutLen      :the hash length
// retval:  :0 -success, <0 -error code
// remarks:  The first 10 bytes of the hash value
//-----------------------------------------------------------------------------
short Lib_EmvGetKernelHash(unsigned char *pucOut, unsigned char *pucOutLen);


//-----------------------------------------------------------------------------
// method: Lib_EmvGetKernelConfigHash
// brief:     Get	the EMV kernel configuration hash
// param[out]: pucOut         :get EMV kernel configuration hash
// param[out]: pucOutLen      :the hash length
// retval:  :0 -success, <0 -error code
// remarks:  The last 10 bytes of the hash value
//-----------------------------------------------------------------------------
short Lib_EmvGetKernelConfigHash(unsigned char *pucOut, unsigned char *pucOutLen);

// 卡片电子现金余额，获取卡片电子现金余额输出参数
typedef struct
{
    unsigned char aucCurrencyCode1[2]; // 第一电子现金货币代码
    unsigned char aucEcBalance1[6];    // 第一电子现金余额
    unsigned char aucCurrencyCode2[2]; // 第二电子现金货币代码
    unsigned char aucEcBalance2[6];    // 第二电子现金余额
} SDK_ST_EMV_EC;
//-----------------------------------------------------------------------------
// method: Lib_EmvGetEcBalance
// brief:     Get	EC balance
// param[in]: ucChannelType         :  0 -contract，1 -contractless
// param[out]: pucOutLen      :the hash length
// retval:  :0 -success, <0 -error code
// remarks:  The last 10 bytes of the hash value
//-----------------------------------------------------------------------------
short Lib_EmvGetEcBalance(unsigned char ucChannelType, SDK_ST_EMV_EC *pstEmvEc);


//------------------------------------------------------------------------------
// Function     : Lib_EmvGetLibVersion
// Description  : 获取EMV lib库版本
// Param IN     : paucEmvLibVer : EmvLibVer
//              : pusLen        : 缓存数据长度及返回数据长度
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2023/02/28 by ZhC
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
void Lib_EmvGetLibVersion(unsigned char *paucEmvLibVer, unsigned short *pusLen);


#endif
