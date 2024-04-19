#ifndef __EMVDEMO_H__
#define __EMVDEMO_H__


#define TRANS_CHN_TYPE_SCI       0x00
#define TRANS_CHN_TYPE_NFC       0x01
#define TRANS_CHN_TYPE_MSC       0x02

#ifndef u8
#define u8   unsigned char
#endif

#ifndef u16
#define u16   unsigned short
#endif

typedef struct _PARAMETER_CONFIG_LIST
{
  unsigned char ucTag;
  unsigned char ucLen;
  unsigned char aucName[4]; //版本信息

  unsigned char ucTrackIns;     //刷卡INS
  unsigned char ucPinIns;       //输密INS
  unsigned char ucMacIns;       // MAC计算INS
  unsigned char ucMasterKeyIns; //主密钥更新INS

  unsigned char ucRandomTag1;      //固定字符Tag1
  unsigned char ucRandomTag2;      //传入字符Tag2
  unsigned char ucRandomTag3;      //内部生成Tag3
  unsigned char aucRandomMode[16]; //随机数格式(由固定字符Tag1,传入字符Tag2,内部生成Tag3,其他TAG四部分组成)

  unsigned char ucInputDegrdTrade; //降级交易(非0-输入有降级交易参数，0-输入无降级交易参数)
  unsigned char ucDegrdTrade;      //降级交易(非0-允许降级交易，0-不允许降级交易)
  unsigned char ucPinTimeOut;      //输密超时时间(非0-输入有超时时间，0-输入无超时时间)
  unsigned char ucBatchAndTrace;   //批次号流水号(非0-返回，0-不返回)

  unsigned char ucTrackPro;     //磁道信息处理方式
  unsigned char ucETrackPro;    //二磁道等效数据处理方式
  unsigned char ucICCardPro;    // IC卡55域处理方式
  unsigned char ucMacPro;       // MAC处理方式
  unsigned char ucMasterKeyPro; //主密钥处理方式
  unsigned char ucWorkKeyPro;   //工作密钥处理方式

  unsigned char ucTrackEncrypKey; //刷卡加密密钥
  unsigned char ucPinEncrypKey;   // PIN加密密钥
  unsigned char ucMacEncrypKey;   // MAC加密密钥

  unsigned char aucTagList[100];    // 55域TAG
  unsigned char aucResver[10];      //保留
  unsigned char ucBatchAndTraceTag; //批次号流水号Tag
  unsigned char ucPanPro;           //主账号处理方式
  unsigned char ucNfcPro;           //非接流程(0-主账户、非0-电子现金)
  unsigned char aucCrc16[2];        // CRC校验值
} ST_PARAMETER_CONFIG_LIST, *PST_PARAMETER_CONFIG_LIST;


typedef struct _PAPAMETER_TRANSACTION_PRESET
{
//	unsigned char DowngradeDeal; //0-Close downgrade deal 1-Open downgrade deal
	unsigned char RandomInput[16]; //cmd input data to generate random data
}ST_PARAMETER_TRANSACTION_PRESET, *PST_PARAMETER_TRANSACTION_PRESET;


extern ST_PARAMETER_CONFIG_LIST stParConlist;
extern ST_PARAMETER_TRANSACTION_PRESET stTrasactionSet;
extern u8 g_aucRandom[16];    //随机数
extern unsigned char g_aucTradeMsgBuf[1024];
extern unsigned short g_usTradeMsgLen;

//-----------------------------------------------------------------------------
// name：		CardDemo
// founction：	card transaction demo
// parameter：	cardMode 0-Contact card, 1-Contacless card, 2-Magnetic stripe cards
// return：		0-success 1-fail
// description:
//-----------------------------------------------------------------------------
short CardDemo(unsigned char cardMode);

//-----------------------------------------------------------------------------
// name：		CardDemoInit
// founction：	init transaction key and parameters
// parameter：	null
// return：		0-success 1-fail
// description:
//-----------------------------------------------------------------------------
extern unsigned char CardDemoInit(void);

//-----------------------------------------------------------------------------
// name：		ReadCardPreProcess
// founction：	Set parameters for each transaction(demo)
// parameter：	pBuf	Pointer to the structure of the parameters of the transaction
// return：		0-success 1-fail
// description:	This function can be executed before each transaction to set transaction parameters, you can implement
//				this function yourself or modify the parameters of _PAPAMETER_TRANSACTION_PRESET structure
//-----------------------------------------------------------------------------
extern unsigned char ReadCardPreProcess(PST_PARAMETER_TRANSACTION_PRESET      pBuf);

//-----------------------------------------------------------------------------
// name：		PosParameterInit
// founction：	Set device parameters(demo)
// parameter：	pBuf	Pointer to the structure of the parameters of pos device
// return：		0-success 1-fail
// description:	This function must be executed every time the device is started, this stParConlist parameter can be
// 				stored in the device to indicate the capabilities and processing mechanism of the device
//-----------------------------------------------------------------------------
extern unsigned char PosParameterInit(unsigned char *pBuf);

//-----------------------------------------------------------------------------
// name：		GetCardData
// founction：	Get the transaction data(PAN、PIN、random and so on)
// parameter：	pBuf	Pointer to the buf to receive transaction data
// return：		0-success 1-fail
// description:	This function must be executed every time the device is started, this stParConlist parameter can be
// 				stored in the device to indicate the capabilities and processing mechanism of the device
//-----------------------------------------------------------------------------
extern unsigned char GetCardData(unsigned char *pBuf, unsigned char *pLen);


short MccDemo(void);

// User Interface Request Data DF8116
typedef struct
{
    unsigned char ucIdentify;       // 消息标识
    unsigned char ucStatus;         // 状态
    unsigned char aucHoldTime[3];   // 保持时间 n6
    unsigned char aucLanguage[8];   // 首选语言 an 5F2D
    unsigned char ucQualifier;      // 金额含义
    unsigned char aucValue[6];      // 金额 n12
    unsigned char aucCurrency[2];   // 货币代码 n3
} ST_UIRD;

// User Interface Request Data DF8116 Value
#define UIRD_MSGID_CARD_READ_OK         0x17 // 卡片读取OK
#define UIRD_MSGID_TRY_AGAIN            0x21 // 重试
#define UIRD_MSGID_APPROVED             0x03 // 交易批准
#define UIRD_MSGID_REMOVE_CARD          0x10 // 移除卡片
#define UIRD_MSGID_WELCOME              0x14 // 空闲欢迎界面
#define UIRD_MSGID_PRESENT_CARD         0x15 // 请挥卡
#define UIRD_MSGID_PROCESSING           0x16 // 处理中
#define UIRD_MSGID_PRESENT_ONE_CARD     0x19 // 卡冲突
#define UIRD_MSGID_APPROVED_SIGN        0x1A // 交易批准-签名
#define UIRD_MSGID_DECLINED             0x07 // 交易拒绝
#define UIRD_MSGID_ERROR_OTHER_CARD     0x1C // 错误-其他卡
#define UIRD_MSGID_INSERT_CARD          0x1D // 插入卡片
#define UIRD_MSGID_SEE_PHONE            0x20 // 看手机
#define UIRD_MSGID_AUTH_PLEASE_WAIT     0x1B // 认证中-请稍等
#define UIRD_MSGID_CLEAR_DISPLAY        0x1E // 清屏
#define UIRD_MSGID_NA                   0xFF // N/A

#define UIRD_MSGID_PIN_OVER_LIMIT       0x80 // PIN尝试次数超限
#define UIRD_MSGID_PIN_LAST_TRY         0x81 // PIN最后一次尝试
#define UIRD_MSGID_PIN_VERIFY_OK        0x82 // PIN验证成功
#define UIRD_MSGID_PIN_VERIFY_ERR       0x83 // PIN验证失败


// Outcome Parameter Set  DF8129 Value
#define OPS_STATUS_APPROVED             0x10 // 批准
#define OPS_STATUS_DECLINED             0x20 // 拒绝
#define OPS_STATUS_ONLINE_REQUEST       0x30 // 联机请求
#define OPS_STATUS_END_APPLICATION      0x40 // 结束应用
#define OPS_STATUS_SELECT_NEXT          0x50 // 选择下一个
#define OPS_STATUS_TRY_ANOTHER_INTERFACE   0x60 // 尝试其他界面
#define OPS_STATUS_TRY_AGAIN            0x70 // 重试
#define OPS_STATUS_NA                   0xF0 // N/A

#define UIRD_STATUS_NOT_READY           0x00 // 未准备好
#define UIRD_STATUS_IDLE                0x01 // 空闲
#define UIRD_STATUS_READY_TO_READ       0x02 // 准备读卡
#define UIRD_STATUS_PROCESSING          0x03 // 处理中
#define UIRD_STATUS_CARD_READ_SUCCESS   0x04 // 读卡成功
#define UIRD_STATUS_PROCESSING_ERROR    0x05 // 处理出错
#define UIRD_STATUS_NA                  0xFF // N/A

// 内核类型
#define KERNEL_TYPE_NULL                0 // 没有匹配的内核
#define KERNEL_TYPE_EMV                 1 // EMV内核
#define KERNEL_TYPE_QUICS               2 // QUICS内核
#define KERNEL_TYPE_VISA                3 // VISA内核
#define KERNEL_TYPE_MASTER              4 // MASTER内核
#define KERNEL_TYPE_PURE                5 // PURE内核
#define KERNEL_TYPE_AXP                 6 // Expresspay内核
#define KERNEL_TYPE_DISCOVER            7 // DISCOVER内核
#define KERNEL_TYPE_JCB                 8 // JCB内核




#define UIRD_MSGID_PLEASE_LOOK                  0x22 // 重试
#define UIRD_MSGID_PLEASE_AUTH                  0x23 // 重试

#define UIRD_MSGID_CARD_ERROR                   0x06 // 卡片数据错误（JCB Bulletin No.012）
#define UIRD_MSGID_PLEASE_ENTER_PIN             0x09 // 请输入PIN  PURE专用  Please Enter your PIN
#define UIRD_MSGID_PLEASE_INSERT_SWIPE_CARD     0x18 // 请插卡或刷卡  PURE专用  Please insert or swipe card



short CbAppDisplayMsg(ST_UIRD *pstUird, unsigned char ucOpsStatus);


#endif
