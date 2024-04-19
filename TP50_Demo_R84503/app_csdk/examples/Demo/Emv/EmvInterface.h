//-----------------------------------------------------------------------------
// 版权所有 (C)2018, 武汉天喻信息产业股份有限公司。
//
// 文件名称： EmvInterface.h
// 文件标识：
// 内容摘要： EMV内核对外接口
// 其它说明：
// 当前版本： v1.0
// 作    者： 李晶晶/武汉天喻
// 完成日期： 2018.01.08
//
// 修改记录1：
// 修改日期：
// 版 本 号： v1.x
// 修 改 人：
// 说明：
//-----------------------------------------------------------------------------

#ifndef __EMV_INTERFACE_H__
#define __EMV_INTERFACE_H__

#include "EmvType.h"
#include "EmvError.h"
#include "TLV.h"
//#include "EmvData.h"
//#include "char_convert.h"
#include "Lib_emv.h"


// 内核开关
//#define KERNEL_EMV_OFF      // EMV内核关闭
//#define KERNEL_QUICS_OFF    // QUICS内核关闭
//#define KERNEL_VISA_OFF     // VISA内核关闭
//#define KERNEL_MASTER_OFF   // MASTER内核关闭

// 内核版本
#define KERNEL_VERSION_BASE "1"   // 内核基版本 1~9
#define KERNEL_VERSION_MAIN "00"  // 内核主版本，有大更新时更新此版本号，00~99
#define KERNEL_VERSION_SUB "0001" // 内核分版本，小更新时更新此版本号，0000~9999

// 内核交易卡片通道
#define KERNEL_PROC_STANDRAD 0 // 标准流程
#define KERNEL_PROC_SIMPLE 1   // 简易流程

// 内核交易卡片通道
#define KERNEL_CARD_CONTACT 0     // 接触卡
#define KERNEL_CARD_CONTACTLESS 1 // 非接卡

#define ICC_LOG_NUM_MAX 10 // ICC LOG 最大个数

// 交易参数，EMV内核处理主流程输入参数
typedef struct
{
    unsigned char procType;       // 流程类型  0 -EMV标准，1 -EMV简易，2 -Quick标准，3 -Quick简易（目前终端仅支持接触式EMV，非接触式EMV预留，Quick仅支持非接）
    unsigned char channelType;    // 通道类型  0 -接触式，1 -非接触式
    unsigned char odaFlag;        // 脱机数据认证标识，仅适用于EMV标准模式 0 -不进行脱机数据认证（虚拟），1 -进行脱机数据认证
    unsigned char ecFlag;         // 支持电子现金交易标识，仅适用于EMV标准模式 0 -不支持电子现金交易，1 -支持电子现金交易
    unsigned char forceOnline;    // 强制联机  0 -不强制，1 -强制联机
    unsigned char forceOnlinePin; // 强制联机PIN，仅适用于EMV标准模式  0 -不强制，1 -强制联机PIN
    unsigned char cardNoConfirm;  // 卡号确认，仅适用于EMV标准模式  0 -不执行卡号确认，1 -执行卡号确认
    unsigned char restartFlag;    // 内核重启标识  0 -内核第一次启动，1 -内核重启

    unsigned char transType;       // 交易类型  n2  9C
    unsigned char currencyExp;     // 交易货币指数 n1  5F36
    unsigned char merNameLen;      // 商户名称长度  b 1B
    unsigned char merName[40];     // 商户名称 ans Var.最大长度未知 9F4E
    unsigned char posSer[3];       // 交易流水号 n6  9F41
    unsigned char transAmt[6];     // 交易金额 n12  9F02
    unsigned char otherAmt[6];     // 其他金额 n12  9F03
    unsigned char currencyCode[2]; // 交易货币代码 n3  5F2A
    unsigned char transDate[3];    // 交易日期 n6  YYMMDD  9A
    unsigned char transTime[3];    // 交易时间 n6  hhmmss    9F21
    unsigned char merId[15];       // 商户号 ans15  9F16
    unsigned char termId[8];       // 终端号 an8  9F1C

    unsigned char additionLen;   // 附加数据长度
    unsigned char addition[158]; // 附加数据，附加数据以TLV格式存在
} ST_EMV_TRANS;                  // 256B

// 卡片单条交易日志
typedef struct
{
    unsigned int uiLen;      // 日志长度
    unsigned char *pucvalue; // TLV格式日志数据
} CARD_LOG;

// 卡片交易日志，获取卡片交易日志输出参数
typedef struct
{
    unsigned int uiNum;                    // 日志数量，最大ICC_LOG_NUM_MAX（10）条
    CARD_LOG cardLogList[ICC_LOG_NUM_MAX]; // 卡片日志
} ST_EMV_LOG;

// 卡片电子现金余额，获取卡片电子现金余额输出参数
typedef struct
{
    unsigned char aucCurrencyCode1[2]; // 第一电子现金货币代码
    unsigned char aucEcBalance1[6];    // 第一电子现金余额
    unsigned char aucCurrencyCode2[2]; // 第二电子现金货币代码
    unsigned char aucEcBalance2[6];    // 第二电子现金余额
} ST_EMV_EC;

// 内核处理结果
//typedef struct
//{
//    uint8 ucKernel;         // 内核类型
//    uint8 ucStatus;         // 同OPS中的Status
//    uint8 ucCvm;            // 同OPS中的CVM
//    uint8 ucCmd;            // 最后一条指令类型
//    uint8 ucErrL1;          // L1
//    uint8 ucErrL2;          // L2
//    uint8 ucErrL3;          // L3
//    uint8 aucSw1Sw2[2];     // SW1SW2
//    uint8 ucIdentify;       // 同UIRD中的Message Identifier
//} ST_KERNEL_RESULT;

extern ST_KERNEL_CALLBACK *g_pKernelCallback; // 内核回调接口

//------------------------------------------------------------------------------
// Function     : EmvGetVersion
// Description  : 获取内核版本
// Param IN     : pucVersion        - 内核版本，以’\0’结尾
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        : 版本格式示例为V1.00.0015.0001
//                V1：数字表示内核的基版本，0~9
//                00：表示内核的主版本，有大更新时更新此版本号，00~99
//                0015：bit0~bit11，分别表示支持的内核类型，bit0~bit3依次表示EMV内核，qUICS内核，Visa内核，Master内核
//                0001：表示内核的分版本，小更新时更新此版本号，0000~9999
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
void EmvGetVersion(char *pucVersion);

//------------------------------------------------------------------------------
// Function     : EmvKernelInit
// Description  : 内核初始化
// Param IN     :
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvKernelInit(void);

//------------------------------------------------------------------------------
// Function     : EmvProcess
// Description  : 开始内核处理，内核处理主流程
// Param IN     : pstEmvTrans       - 交易参数
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvProcess(const ST_EMV_TRANS *pstEmvTrans);

//------------------------------------------------------------------------------
// Function     : EmvAfterOnlineProcess
// Description  : 联机处理后的内核处理流程
// Param IN     : pucData           - 后台响应数据
//              : ulLen             - 响应数据长度
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvAfterOnlineProcess(uint8 *pucData, uint32 ulLen);

//------------------------------------------------------------------------------
// Function     : EmvGetKernelProcessResult
// Description  : 获取内核处理结果
// Param IN     :
// Param OUT    : pstResult         - 内核处理结果
// Param IN/OUT :
// Return       :
// Other        : 必须在调用EmvProcess()或EmvAfterOnlineProcess()后调用
// Create       : 2019/01/14 by lijingjign
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvGetKernelProcessResult(ST_KERNEL_RESULT *pstResult);

//------------------------------------------------------------------------------
// Function     : EMVGetCardLog
// Description  : 获取卡片交易日志
// Param IN     : ucChannelType     - 交易通道  0 -接触式，1 -非接触
// Param OUT    : pstEmvLog         - 卡片日志
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EMVGetCardLog(unsigned char ucChannelType, ST_EMV_LOG *pstEmvLog);

//------------------------------------------------------------------------------
// Function     : EmvGetEcBalance
// Description  : 获取卡片电子现金余额
// Param IN     : ucChannelType     - 交易通道  0 -接触式，1 -非接触
// Param OUT    : pstEmvLog         - 卡片电子现金余额
// Param IN/OUT :
// Return       :
// Other        : 电子现金货币代码为0000，代表电子现金不存在
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvGetEcBalance(unsigned char ucChannelType, ST_EMV_EC *pstEmvEc);

//------------------------------------------------------------------------------
// Function     : EmvGetTlv
// Description  : 根据TAG，从内核获取TAG值
// Param IN     : uiTag             - TAG
//              : uiSize            - BUffer大小
// Param OUT    : puiLenth          - TAG值长度
//              : pucValue          - TAG值
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvGetTlv(unsigned int uiTag, unsigned char *pucValue, unsigned int uiSize, unsigned int *puiLenth);

//------------------------------------------------------------------------------
// Function     : EmvSetTlv
// Description  : 根据TAG，向内核设置TAG值
// Param IN     : uiTag             - TAG
//              : uiLenth           - TAG值长度
//              : pucValue          - TAG值
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvSetTlv(unsigned int uiTag, unsigned char *pucValue, unsigned int uiLenth);

//------------------------------------------------------------------------------
// Function     : EmvFindTlv
// Description  : 从内核中查找TLV
// Param IN     : uiTag             - 待查找的TAG
// Param OUT    : pTlv              - 查找到的TLV
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvFindTlv(unsigned int uiTag, TLV *pTlv);

//------------------------------------------------------------------------------
// Function     : EmvAddTlv
// Description  : 向内核中写入TLV
// Param IN     : pTlv              - 待写入的TLV
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvAddTlv(const TLV *pTlv);

//------------------------------------------------------------------------------
// Function     : EmvAddTlvList
// Description  : 向内核中写入TLV LIST
// Param IN     : pSubList              - 待写入的TLV LIST
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2017/12/28 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvAddTlvList(const TLV_LIST *pSubList);

//------------------------------------------------------------------------------
// Function     : EmvAddTlvListData
// Description  : 向内核中写入TLV LIST 数据
// Param IN     : pData             - 待写入的TLV LIST 数据
//              : ulLen             - 数据长度
// Param OUT    :
// Param IN/OUT :
// Return       :
// Other        :
// Create       : 2019/7/20 by lijingjing
// Modify 1     : -/-/- by -
//------------------------------------------------------------------------------
ERR EmvAddTlvListData(uint8 *pData, uint32 ulLen);
#endif
