//-----------------------------------------------------------------------------
// 版权所有 (C)2018, 武汉天喻信息产业股份有限公司。
//
// 文件名称： EmvType.h
// 文件标识：
// 内容摘要： EMV内核类型定义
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

#ifndef _EMV_TYPE_H_
#define _EMV_TYPE_H_

#ifndef NULL
#define NULL      (0)
#endif

#ifndef TRUE
#define TRUE      (1)
#endif

#ifndef FALSE
#define FALSE     (0)
#endif

#ifndef bool
//#define BOOL   unsigned char
typedef unsigned char bool;
#endif

#ifndef BOOL
//#define bool   BOOL
typedef unsigned char BOOL;
#endif

#ifndef uint8
#define uint8   unsigned char
#endif

#ifndef uint16
#define uint16  unsigned short
#endif

#ifndef uint32
#define uint32  unsigned int
#endif

#ifndef int8
#define int8   signed char
#endif

#ifndef int16
#define int16  short
#endif

#ifndef int32
#define int32  int
#endif

//#ifndef BYTE
//typedef unsigned char		BYTE;
//#endif

//#ifndef WORD
//typedef unsigned short		WORD;
//#endif

//#ifndef DWORD
//typedef unsigned long		DWORD;
//#endif

//#ifndef LONGLONG
//typedef long long						LONGLONG;
//#endif

//#ifndef ULONGLONG
//typedef unsigned long long				ULONGLONG;
//#endif

//#define BIT0     (1<<0) /**< BIT0 宏定义 */
//#define BIT1     (1<<1) /**< BIT1 宏定义 */
//#define BIT2     (1<<2) /**< BIT2 宏定义 */
//#define BIT3     (1<<3) /**< BIT3 宏定义 */
//#define BIT4     (1<<4) /**< BIT4 宏定义 */
//#define BIT5     (1<<5) /**< BIT5 宏定义 */
//#define BIT6     (1<<6) /**< BIT6 宏定义 */
//#define BIT7     (1<<7) /**< BIT7 宏定义 */
//#define BIT8     (1<<8) /**< BIT8 宏定义 */
//#define BIT9     (1<<9) /**< BIT9 宏定义 */
//#define BIT10    (1<<10) /**< BIT10 宏定义 */
//#define BIT11    (1<<11) /**< BIT11 宏定义 */
//#define BIT12    (1<<12) /**< BIT12 宏定义 */
//#define BIT13    (1<<13) /**< BIT13 宏定义 */
//#define BIT14    (1<<14) /**< BIT14 宏定义 */
//#define BIT15    (1<<15) /**< BIT15 宏定义 */
//#define BIT16    (1<<16) /**< BIT16 宏定义 */
//#define BIT17    (1<<17) /**< BIT17 宏定义 */
//#define BIT18    (1<<18) /**< BIT18 宏定义 */
//#define BIT19    (1<<19) /**< BIT19 宏定义 */
//#define BIT20    (1<<20) /**< BIT20 宏定义 */
//#define BIT21    (1<<21) /**< BIT21 宏定义 */
//#define BIT22    (1<<22) /**< BIT22 宏定义 */
//#define BIT23    (1<<23) /**< BIT23 宏定义 */
//#define BIT24    (1<<24) /**< BIT24 宏定义 */
//#define BIT25    (1<<25) /**< BIT25 宏定义 */
//#define BIT26    (1<<26) /**< BIT26 宏定义 */
//#define BIT27    (1<<27) /**< BIT27 宏定义 */
//#define BIT28    (1<<28) /**< BIT28 宏定义 */
//#define BIT29    (1<<29) /**< BIT29 宏定义 */
//#define BIT30    (1<<30) /**< BIT30 宏定义 */
//#define BIT31    (1<<31) /**< BIT31 宏定义 */

#ifndef MAX
#define MAX(a,b) (((a)>(b))?(a):(b))
#endif

#ifndef MIN
#define MIN(a,b) (((a)<(b))?(a):(b))
#endif

#ifndef HIBYTE
#define HIBYTE(X) ((unsigned char)((X) >> 8))
#endif
#ifndef LOBYTE
#define LOBYTE(X) ((unsigned char)((X)&0xFF))
#endif
#define HIWORD(l) ((unsigned short)(((unsigned long)(l) >> 16) & 0xFFFF))
#define LOWORD(l) ((unsigned short)(l))

#define MAKEWORD(HiByte, LoByte) ((((unsigned short)(HiByte) << 8) & 0xFF00) | ((unsigned short)(LoByte)&0x00FF))
#define WORD2BUF(l, buf)                \
    {                                   \
        *(buf) = (unsigned char)((l) >> 8) & 0xFF; \
        *((buf) + 1) = (unsigned char)(l)&0xFF;    \
    }



#define TAG_NULL            0xFFFFFFFF
#define LENGTH_NULL         0xFFFFFFFF


//CDOL中的标签
#define TAG_008A            0x008A     //8A 02     授权响应码
#define TAG_0095            0x0095     //95 05     终端验证结果 TVR
#define TAG_9F02            0x9F02     //9F 02 06  授信额度
#define TAG_9F03            0x9F03     //9F 03 06  其它金额
#define TAG_9F1A            0x9F1A     //9F 1A 02  终端国家代码
#define TAG_5F2A            0x5F2A     //5F 2A 02  交易货币代码
#define TAG_009A            0x009A     //9A 03     交易日期
#define TAG_009C            0x009C     //9C 01     交易类型
#define TAG_9F37            0x9F37     //9F 37 04  终端不可预知数据的标签
#define TAG_9F21            0x9F21     //9F 21 03  交易时间
#define TAG_9F4E            0x9F4E     //9F 4E 14  商户名称

//CDOL中的标签
//generate ac 返回标签
#define TAG_9F10            0x9F10   //发卡行应用数据
#define TAG_9F26            0x9F26   //AC 应用密文 8BYTE
#define TAG_9F27            0x9F27   //CID 密文信息数据 1BYTE
#define TAG_9F36            0x9F36   //ATC 应用交易记录 2BYTE
#define TAG_9F4B            0x9F4B   //签名的动态应用数据
#define TAG_9F09            0x9F09   //应用版本号
#define TAG_9F35            0x9F35   //终端类型
#define TAG_9F1B            0x9F1B   //终端限额
#define TAG_9F40            0x9F40   //附加性能终端
#define TAG_9F33            0x9F33   //终端性能
#define TAG_009B            0x009B   //TSI


#define TAG_0083            0x0083  //PDOL Value
#define TAG_0042            0x0042  //行业识别码
#define TAG_004F            0x004F  //ADF名
#define TAG_0050            0x0050  //应用标签
#define TAG_0057            0x0057  //磁条2等效数据
#define TAG_005A            0x005A  //应用主账号（PAN）
#define TAG_0061            0x0061  //标识符
#define TAG_006F            0x006F  //FCI模板
#define TAG_0070            0x0070  //标签
#define TAG_0073            0x0073  //发卡行自定义
#define TAG_0084            0x0084  //DF名
#define TAG_0087            0x0087  //应用优先指示符
#define TAG_0088            0x0088  //目录基本文件的SFI
#define TAG_008C            0x008C  //CDOL1
#define TAG_008D            0x008D  //CDOL2
#define TAG_008E            0x008E  //持卡人验证方法（CVM）列表
#define TAG_008F            0x008F  //CA公钥索引 （PKI）
#define TAG_0090            0x0090  //NCA 发卡行公钥证书  NI
#define TAG_0092            0x0092  //发卡行公钥余数
#define TAG_0093            0x0093  //签名的静态应用数据 NI
#define TAG_009D            0x009D  //DDF名
#define TAG_00A5            0x00A5  //FCI数据专用模板
#define TAG_5F20            0x5F20  //持卡人姓名
#define TAG_5F24            0x5F24  //应用失效日期  YYMMDD
#define TAG_5F25            0x5F25  //应用生效日期
#define TAG_5F28            0x5F28  //发卡行国家代码
#define TAG_5F2D            0x5F2D  //语言选择
#define TAG_5F30            0x5F30  //服务码
#define TAG_5F34            0x5F34  //应用主账号序列号
#define TAG_5F50            0x5F50  //发卡行URL
#define TAG_5F53            0x5F53  //国际银行帐号
#define TAG_5F54            0x5F54  //银行标识符代码
#define TAG_5F55            0x5F55  //发卡行国家代码
#define TAG_5F56            0x5F56  //发卡行国家代码
#define TAG_9F06            0x9F06  //终端应用标识符
#define TAG_9F07            0x9F07  //应用用途控制
#define TAG_9F08            0x9F08  //应用版本号
#define TAG_9F0D            0x9F0D  //发卡行行为代码（IAC）-缺省
#define TAG_9F0E            0x9F0E  //发卡行行为代码（IAC）-拒绝
#define TAG_9F0F            0x9F0F  //发卡行行为代码（IAC）-联机
#define TAG_9F11            0x9F11  //发卡行代码索引
#define TAG_9F12            0x9F12  //应用优先名称
#define TAG_9F14            0x9F14  //连续脱机交易下限
#define TAG_9F1F            0x9F1F  //磁条1自定义数据
#define TAG_9F23            0x9F23  //连续脱机交易上限
#define TAG_9F32            0x9F32  //发卡行公钥指数
#define TAG_9F38            0x9F38  //PDOL
#define TAG_9F42            0x9F42 //应用货币代码                     & APPLICATION CURRENCY CODE (MASTER)
#define TAG_9F46            0X9F46 //签名的静态应用数（SAD） NI
#define TAG_9F47            0x9F47 //IC卡公钥指数
#define TAG_9F49            0x9F49 //DDOL
#define TAG_9F4D            0x9F4D //记录入口
#define TAG_9F7A            0x9F7A //电子现金终端指示器
#define TAG_BF0C            0xBF0C //发卡行自定义
#define TAG_9F61            0x9F61 //持卡人证件号       -Master CVC3(Track2)
#define TAG_9F62            0x9F62 //持卡人证件类型     -Master PCVC3(Track1)
#define TAG_9F3B            0x9F3B //EMV 应用参考货币 n3
#define TAG_9F43            0x9F43 //EMV 应用参考货币指数 n1

#define TAG_9F66            0x9F66 //终端交易属性   -Master PUNATC(Track2)
#define TAG_0080            0x0080 //标签
#define TAG_0077            0x0077 //标签
#define TAG_0094            0x0094 //AFL
#define TAG_0082            0x0082 //AIP
#define TAG_9F5D            0x9F5D //可用脱机消费金额  -Master Application Capabilities Information
#define TAG_9F6C            0x9F6C //卡片交易属性
#define TAG_9F74            0x9F74 //电子现金发卡行授权码
#define TAG_9F4A            0x9F4A //静态数据认证标签列表
#define TAG_9F48            0x9F48 //IC卡公钥余项
#define TAG_9F59            0x9F59 //连续脱机交易上限
#define TAG_9F63            0x9F63 //产品卡标识信息     -Master  PUNATC(Track1)
#define TAG_9F69            0x9F69 //卡认证相关数据 指示FDDA 00/01		//在master中指UDOL
#define TAG_9F76            0x9F76 //第二货币代码
#define TAG_9F77            0x9F77 // Unprotected Data Envelope 3
#define TAG_9F78            0x9F78 // Unprotected Data Envelope 4
#define TAG_9F17            0x9F17 //PIN尝试计数器
#define TAG_9F58            0x9F58 //连续脱机交易下限
#define TAG_9F4F            0x9F4F //交易日志格式
#define TAG_9F13            0x9F13 //上次联机ATC寄存器
#define TAG_9F5A            0x9F5A //发卡行URL2
#define TAG_9F57            0x9F57 //发卡行国家代码
#define TAG_9F56            0x9F56 //发卡行认证指示位
#define TAG_9F4C            0x9F4C //IC卡动态数
#define TAG_9F45            0x9F45 //数据认证码  93的一部分
#define TAG_9F5C            0x9F5C //累计脱机交易金额上限
#define TAG_9F73            0x9F73 //货币转换因子
#define TAG_9F41            0x9F41 //交易序列计数器n 4-8，4个字节，每笔交易增1，有终端维护
#define TAG_9F3D            0x9F3D //交易参考货币指数
#define TAG_9F3C            0x9F3C //交易参考货币代码
#define TAG_9F1C            0x9F1C //终端标识
#define TAG_5F36            0x5F36 //交易货币指数
#define TAG_9F39            0x9F39 //终端销售点输入模式
#define TAG_9F16            0x9F16 //商户标识 ans15
#define TAG_9F15            0x9F15 //商户分类码 n4
#define TAG_9F1E            0x9F1E //接口设备(IFD)
#define TAG_9F22            0x9F22 //认证中心公钥索引
#define TAG_0091            0x0091 //发卡行认证数据
#define TAG_0086            0x0086 //发卡行脚本命令
#define TAG_0097            0x0097 //TDOL
#define TAG_0081            0x0081 //交易金额 HEX格式 4字节
#define TAG_0098            0x0098 //交易证书
#define TAG_0099            0x0099 //联机PIN
#define TAG_9F51            0x9F51 //应用货币代码                      &   SUPPORT RECOVER AC DATA (MASTAR)
#define TAG_9F52            0x9F52 //应用缺省行为
#define TAG_9F05            0x9F05 //应用自定义数据1-32
#define TAG_9F44            0x9F44 //应用货币指数                      &   Application Currency Exponent  (MASTER)
#define TAG_9F0B            0x9F0B //持卡人姓名扩展
#define TAG_9F53            0x9F53 //连续脱机交易限制数(国际-货币)
#define TAG_9F54            0x9F54 //累计脱机交易金额限制数
#define TAG_9F72            0x9F72 //连续脱机交易限制数(国际-国家)
#define TAG_9F75            0x9F75 //累计脱机交易金额限制数(双货币)
#define TAG_9F01            0x9F01 //收单行标识n6-11
#define TAG_9F04            0x9F04 //其他金额 HEX,4字节
#define TAG_9F3A            0x9F3A //参考货币金额 HEX,4字节
#define TAG_9F34            0x9F34 //持卡人验证方法(CVM)结果 B3
#define TAG_5F57            0x5F57 //发卡行国家代码                    &   Account Type  (MASTER)
#define TAG_9F50            0x9F50 //发卡行URL                         &   OFFLINE BALANCE (MASTER)
#define TAG_9F18            0x9F18
#define TAG_9F20            0x9F20 //MASTER中指磁条2中的自有数据
#define TAG_9F1D            0x9F1D //交易货币指数
#define TAG_DF69            0xDF69 //是否支持国密
#define TAG_9F79            0x9F79 //电子现金余额
#define TAG_9F6D            0x9F6D //电子现金重置阈值
#define TAG_9F6F            0x9F6F // DS Slot Management Control
#define TAG_9F70            0x9F70 // Protected Data Envelope 1  (AXP: Card Interface and Payment Capabilities)
#define TAG_9F71            0x9F71 // Protected Data Envelope 2  (AXP: Mobile CVM Results)
#define TAG_0071            0x0071 //发卡行脚本71
#define TAG_0072            0x0072 //发卡行脚本72
#define TAG_0089            0x0089 //授权码
#define TAG_9F7D            0x9F7D //DS Summary 1
#define TAG_9F7F            0x9F7F // DS Unpredictable Number
#define TAG_DF71            0xDF71 // 第二应用货币代码
#define TAG_DF79            0xDF79 // 第二电子现金余额

//PURE增加
#define TAG_DF7F            0xDF7F // 终端支持的AID的值
#define TAG_FF23            0xFF23 // 终端执行选项
#define TAG_FF24            0xFF24 // 当前进程指示器, 0表示NEW,1表示Online Response
#define TAG_FF25            0xFF25 // AID非接触式预处理指标
#define TAG_FF26            0xFF26 // 非接触应用能力
#define TAG_FF27            0xFF27 // GDDOL Resulting Buffer 中TAG的长度
#define TAG_FF28            0xFF28 // Autorun
#define TAG_9F71            0x9F71 // GDDOL Resulting Buffer
#define TAG_BF70			0xBF70 // Memory Slot Update Template
#define TAG_BF71			0xBF71 // Memory Slot Read Template
#define TAG_00C7			0x00C7 // TTPI
#define TAG_00C5			0x00C5 // CCID
#define TAG_00CD            0x00CD  //应用货币代码
#define TAG_DF8400          0xDF8400    // MTOL

//DISCOVER增加
#define TAG_9F29            0x9F29   //ADF扩展名称
#define TAG_FF62            0xFF62   //脱机允许零金额标志
#define TAG_FF63            0xFF63   //允许零金额标志
#define TAG_FF64            0xFF64   //Data Storage
#define TAG_FF65            0xFF65   //Extended Logging
#define TAG_FF66            0xFF66   //Tearing Recovery
#define TAG_FF67            0xFF67   //保存脚本处理的SW
#define TAG_FF68            0xFF68   //保存GPO响应数据
#define TAG_FF69            0xFF69	 //请求随机数的长度
#define TAG_FF70            0xFF70	 //SEL AID
#define TAG_BF10            0xBF10   //Data Storage Update Template
#define TAG_BF11            0xBF11   //Write Data Storage Template
#define TAG_DF3A            0xDF3A   //
#define TAG_DF3B            0xDF3B   //
#define TAG_DF3C            0xDF3C   // 扩展日志
#define TAG_DF3D            0xDF3D	 // Data Storage Directory
#define TAG_DF3E            0xDF3E
#define TAG_DF3F            0xDF3F	// Data Store
#define TAG_00D1            0x00D1	// 脱机余额

//JCB增加
#define TAG_9F25            0x9F25  // Last 4 digits of PAN
#define TAG_9F19            0x9F19  // Token Requestor ID
#define TAG_DF39            0xDF39  // Transaction Mode: 00 UNKNOWN,01 MAG_STRIPE,02 EMV,03 TRANS_MODE_LEGACY
#define TAG_DF40            0xDF40  // USER DEFINE TAG : Implementation Options               1B
#define TAG_DF41            0xDF41  // USER DEFINE TAG ：Combination Options                  2B
#define TAG_DF42            0xDF42  // USER DEFINE TAG ：Online Transaction Context           VAR
#define TAG_DF43            0xDF43  // USER DEFINE TAG ：‘Recovering from Torn EMV Transaction’ Flag   1B
#define TAG_DF44            0xDF44  // USER DEFINE TAG : Recovery Context
#define TAG_DF45            0xDF45  // USER DEFINE TAG : Terminal Interchange Profile (static )   3B
#define TAG_DF46            0xDF46  // USER DEFINE TAG : Torn CDA Hash Data Buffer            VAR UP TO 507
#define TAG_DF47            0xDF47  // USER DEFINE TAG : Torn Track 2 Data                    VAR UP TO 19
#define TAG_DF48            0xDF48  // USER DEFINE TAG ：Removal Timeout                      4n
#define TAG_DF49            0xDF49  // USER DEFINE TAG ：交易类型
#define TAG_FF71            0xFF71  // USER DEFINE TAG ：71 TAG汇总
#define TAG_FF72            0xFF72  // USER DEFINE TAG ：72 TAG汇总

// 自定义TAG
#define TAG_FF01            0xFF01  // 缺省TDOL
#define TAG_FF02            0xFF02  // 发卡行脚本
#define TAG_FF03            0xFF03  // SDA相关的静态应用数据
#define TAG_FF04            0xFF04  // 终端状态检查支持位 (QPBOC)
#define TAG_FF05            0xFF05  // 安全控制信息(8583 F53)
#define TAG_FF06            0xFF06  // PIN包含标识(8583 F22第3位)
#define TAG_FF07            0xFF07  // 闪卡标识 N1 0：未闪卡  1：闪卡  +凭证号
#define TAG_FF08            0xFF08  // 获取TAG_005A的读记录指令
#define TAG_FF09            0xFF09  // 获取TAG_0057的读记录指令
#define TAG_FF0A            0xFF0A  // ARQC，打印时9F26保存TC，FF0A保存ARQC
#define TAG_FF0B            0xFF0B  // 授权金额为0检查
//#define TAG_FF0C            0xFF0C  // Not Used
#define TAG_FF0D            0xFF0D  // 当前读记录指令，5B定长
#define TAG_FF0E            0xFF0E  // 警告状态字处理标识  0或不存在,处理警告状态字  1：不处理警告状态字
#define TAG_FF0F            0xFF0F  // 闪卡时保存时间(相对1970年1月1日的秒数，4字节int)
#define TAG_FF10            0xFF10  // 闪卡时最后一道读记录指令
#define TAG_FF11            0xFF11  // 闪卡时静态认证数据是否有效(读数据标签是否都为70)
#define TAG_FF12            0xFF12  // 3磁道数据  Track 3 data
#define TAG_FF13            0xFF13  // CA 证书序列号
#define TAG_FF14            0xFF14  // 开关信息
#define TAG_FF15            0xFF15  // 数据捕获方式
#define TAG_FF16            0xFF16  // 存放GAC前需要读取的TAG

#define TAG_FF20            0xFF20  // 是否支持银联AID优先，改为可支持任意AID优先，参见FF61
#define TAG_FF21            0xFF21  // 是否将仅卡片支持的AID加入候选列表
#define TAG_FF22            0xFF22  // 是否支持联机PIN为空  0 -联机PIN为空视为已输入 1 -联机PIN为空视为PIN byPass
#define TAG_FF23            0xFF23  // AXP PROFILE 配置信息

#define TAG_FF30            0xFF30  // 候选列表参数，应用优先级处理标识 bin 1B，Bit0：中国银联应用，Bit1：终端支持
#define TAG_FF31            0xFF31  // 候选列表参数，ADF对应的终端AID参数索引
#define TAG_FF32            0xFF32  // Default Dynamic Reader Limits  美运DRL配置参数集，值域包含DF19，DF20，DF21
#define TAG_FF33            0xFF33  // Sets of Dynamic Reader Limits  美运DRL配置参数集，最多包含16个配置，TAG从0x01到0x10，每个TAG值域包含DF19，DF20，DF21

#define TAG_FF40            0xFF40  // 发卡行公钥模
#define TAG_FF41            0xFF41  // IC卡公钥模
#define TAG_FF43            0xFF43  // PDOL组包数据
#define TAG_FF44            0xFF44  // CDOL1组包数据
#define TAG_FF45            0xFF45  // CDOL2组包数据
#define TAG_FF46            0xFF46  // 脱机PIN加密公钥
#define TAG_FF47            0xFF47  // AXP内核伪一磁道数据  Pseudo Track 1
#define TAG_FF48            0xFF48  // AXP内核伪二磁道数据  Pseudo Track 2

//交易参数
#define TAG_FF50            0xFF50	// 强制联机
#define TAG_FF51            0xFF51	// 强制联机PIN，仅适用于EMV标准模式
#define TAG_FF52            0xFF52	// 交易流水号
#define TAG_FF53            0xFF53	// 附加数据

//配置参数
#define TAG_FF60            0xFF60	// 持卡人应用选择方式  1 -自动选择，0或不存在 -手动选择
#define TAG_FF61            0xFF61	// 优先选择的AID
#define TAG_FF62            0xFF62	// 是否执行卡号确认  0 -不执行卡号确认，1或不存在 -默认执行卡号确认

// 银联TAG定义
#define TAG_DF01            0xDF01  // 是否支持AID部分匹配
#define TAG_DF02            0xDF02  // CA 公钥模
#define TAG_DF03            0xDF03  // CA 公钥校验值
#define TAG_DF04            0xDF04  // CA 公钥指数
#define TAG_DF05            0xDF05  // CA 公钥有效期
#define TAG_DF06            0xDF06  // CA 公钥HASH算法标识
#define TAG_DF07            0xDF07  // CA 公钥（签名）算法标识
#define TAG_DF11            0xDF11  // TAC-缺省
#define TAG_DF12            0xDF12  // TAC-联机
#define TAG_DF13            0xDF13  // TAC-拒绝
#define TAG_DF14            0xDF14  // 缺省DDOL
#define TAG_DF15            0xDF15  // 偏置随机选择阈值
#define TAG_DF16            0xDF16  // 偏置随机选择最大目标百分数
#define TAG_DF17            0xDF17  // 随机选择目标百分数
#define TAG_DF18            0xDF18  // 终端联机PIN支持能力
#define TAG_DF19            0xDF19  // 终端非接脱机最低限额
#define TAG_DF20            0xDF20  // 终端非接交易限额, Master -Reader Contactless Transaction Limit
#define TAG_DF21            0xDF21  // 终端非接CVM限额
#define TAG_DF31            0xDF31	// 发卡行脚本结果
#define TAG_DF69            0xDF69  // 终端SM算法支持指示器
#define TAG_9F2D            0x9F2D  // 脱机PIN加密公钥证书
#define TAG_9F2E            0x9F2E  // 脱机PIN加密公钥指数
#define TAG_9F2F            0x9F2F  // 脱机PIN加密公钥余项

// MASTER 新增
#define TAG_9F0A            0x9F0A  //应用选择注册专有数据
#define TAG_9F29            0x9F29  //扩展选择
#define TAG_9F2A            0x9F2A  //内核标识符
#define TAG_9F7E			0x9F7E	//设备支持指示器

#define TAG_9F5E			0x9F5E	// DS ID
#define TAG_9F5F			0x9F5F	// DS Slot Availability
#define TAG_9F60			0x9F60	//CVC3 (Track1)
#define TAG_9F61			0x9F61	//CVC3 (Track2)
#define TAG_9F64			0x9F64	//NATC(Track1)
#define TAG_9F65			0x9F65  //PCVC3(Track2)
#define TAG_9F67			0x9F67	//NATC(Track2)

#define TAG_9F6A			0x9F6A	// Unpredictable Number (Numeric)
#define TAG_9F6B            0x9F6B  //Track 2 Data

#define TAG_0056			0x0056	//Track 1 Data
#define TAG_DF4B			0xDF4B	//PCII
#define TAG_DF60			0xDF60	// DS Input (Card)
#define TAG_DF61			0xDF61	// DS Digest H
#define TAG_DF62			0xDF62	// DS ODS Info DS ODS Term
#define TAG_DF63			0xDF63	// DS ODS Term


#define TAG_00C7            0x00C7  // Master未定义实际含义，用于测试的TAG, unknoow Tag
#define TAG_00D7            0x00D7  // Master未定义实际含义，用于测试的TAG

#define TAG_DF8101          0xDF8101    //DS Summary 2
#define TAG_DF8102          0xDF8102    //DS Summary 3
#define TAG_DF8104          0xDF8104    //Balance Read Before Gen AC
#define TAG_DF8105          0xDF8105    //Balance Read After Gen AC
#define TAG_DF8106          0xDF8106    // Data Needed

#define TAG_DF8108          0xDF8108    // DS AC Type
#define TAG_DF8109          0xDF8109    // DS Input (Term)
#define TAG_DF810A          0xDF810A    // DS ODS Info For Reader
#define TAG_DF810B          0xDF810B    // DS Summary Status
#define TAG_DF810C          0xDF810C    // Kernel ID
#define TAG_DF810D          0xDF810D    // DSVN Term
#define TAG_DF810E          0xDF810E    // Post-Gen AC Put Data Status
#define TAG_DF810F          0xDF810F    // Pre-Gen AC Put Data Status
#define TAG_DF8110			0xDF8110	// Proceed To First Write Flag

#define TAG_DF8112			0xDF8112	// Tags To Read

#define TAG_DF8115			0xDF8115	//错误类型指示器
#define TAG_DF8116			0xDF8116	//用户界面
#define TAG_DF8117          0xDF8117    //Card Data Input Capability            9F33 BYTE1
#define TAG_DF8118          0xDF8118    //CVM Required                          9F33 BYTE2 BIT4
#define TAG_DF8119          0xDF8119    //CVM NO Required                       9F33 BYTE2 BIT4
#define TAG_DF811A          0xDF811A    //Default UDOL
#define TAG_DF811B          0xDF811B    //Kernel Configuration
#define TAG_DF811C          0xDF811C    // Max Lifetime of Torn Transaction Log Record
#define TAG_DF811D          0xDF811D    //保存的闪卡交易记录的最大个数
#define TAG_DF811E			0xDF811E	//磁条卡CVM Required
#define TAG_DF811F          0xDF811F    //Security Capability                   9F33 BYTE3
#define TAG_DF8120			0xDF8120	// Terminal Action Code – Default
#define TAG_DF8121			0xDF8121	// Terminal Action Code – Denial
#define TAG_DF8122			0xDF8122	// Terminal Action Code – Online
#define TAG_DF8123			0xDF8123	//读卡器非接最低限额
#define TAG_DF8124			0xDF8124	//读卡器非接交易限额（NO ON-DEVICE CVM）
#define TAG_DF8125			0xDF8125	//读卡器非接交易限额（ON-DEVICE CVM）
#define TAG_DF8126			0xDF8126	//读卡器CVM限额
#define TAG_DF8127			0xDF8127	// Time Out Value
#define TAG_DF8128			0xDF8128	// IDS Status
#define TAG_DF8129			0xDF8129	//结果参数集
#define TAG_DF812A			0xDF812A	// DD Card (Track1)
#define TAG_DF812B			0xDF812B	// DD Card (Track2)
#define TAG_DF812C			0xDF812C	//磁条卡CVM NO Required
#define TAG_DF812D			0xDF812D	//Message Hold Time
#define TAG_DF8130          0xDF8130    //Hold Time Value
#define TAG_DF8131			0xDF8131	//Phone Message Table
#define TAG_DF8132			0xDF8132	//最小延时阻塞宽限期
#define TAG_DF8133			0xDF8133	//最大延时阻塞宽限期
#define TAG_DF8134			0xDF8134	//用于延迟阻塞C-APDU的终端预期传输时间
#define TAG_DF8135			0xDF8135	//用于延迟阻塞R-APDU的终端预期传输时间
#define TAG_DF8136			0xDF8136	//延时阻塞准确度阈值
#define TAG_DF8137			0xDF8137	//延时阻塞传输时间不匹配阈值
#define TAG_DF8301			0xDF8301	//终端延时阻塞熵
#define TAG_DF8302			0xDF8302	//设备延时阻塞熵
#define TAG_DF8303			0xDF8303	//延时阻塞APDU的最小处理时间
#define TAG_DF8304			0xDF8304	//延时阻塞APDU的最大处理时间
#define TAG_DF8305			0xDF8305	//用于延迟阻塞R-APDU的设备预期传输时间
#define TAG_DF8306			0xDF8306	//延时阻塞处理时间
#define TAG_DF8307			0xDF8307	//RRP Counter
#define TAG_DF8107          0xDF8107    //CDOL1 Related Data
#define TAG_DF8128          0xDF8128    //IDS Status
#define TAG_DF8111          0xDF8111    //PDOL Related Data, Include TAG 83
#define TAG_DF8113          0xDF8113    //DRDOL Related Data
#define TAG_DF8114          0xDF8114    //Reference Control Parameter

#define TAG_FF8101          0xFF8101    // Torn Record
#define TAG_FF8102          0xFF8102    // Tags To Write Before Gen AC
#define TAG_FF8103          0xFF8103    // Tags To Write After Gen AC
#define TAG_FF8104          0xFF8104    // Data To Send
#define TAG_FF8105          0xFF8105    // Data Record
#define TAG_FF8106          0xFF8106    // Discretionary Data

// Master 自定义TAG
#define TAG_FFF001          0xFFF001    // TEI SIGNAL ACK: ResponseCode
#define TAG_FFF002          0xFFF002    // TEI CONFIG SIGNAL: CONF_NAME
#define TAG_FFF003          0xFFF003    // TEI DEK SIGNAL: DEK
#define TAG_FFF004          0xFFF004    // TEI DET SIGNAL: DET
#define TAG_FFF005          0xFFF005    // TEI TEST_INFO SIGNAL: InterfaceVersion
#define TAG_FFF006          0xFFF006    // TEI TEST_INFO SIGNAL: SessionId
#define TAG_FFF007          0xFFF007    // TEI TEST_INFO SIGNAL: TestId
#define TAG_FFF008          0xFFF008    // TEI TEST_INFO SIGNAL: DekDetId
#define TAG_FFF009          0xFFF009    // AC Type
#define TAG_FFF00A          0xFFF00A    // CDA DSV Related Data
#define TAG_FFF00B          0xFFF00B    // Tags of DET Download
#define TAG_FFF00C          0xFFF00C    // Tags To Read Yet
#define TAG_FFF00D          0xFFF00D    // Tags To Write Yet After Gen AC
#define TAG_FFF00E          0xFFF00E    // Tags To Write Yet Before Gen AC
#define TAG_FFF00F          0xFFF00F    // Active AFL
#define TAG_FFF010          0xFFF010    // ODA Status  (MasterCard: Bit7 -CDA), (AXP: Bit7 -CDA, Bit5 -SDA)
#define TAG_FFF011          0xFFF011    // Static Data To Be Authenticated
#define TAG_FFF012          0xFFF012    // Torn Entry  bin 1B
#define TAG_FFF013          0xFFF013    // nUN
#define TAG_FFF014          0xFFF014    // Torn Temp Record
#define TAG_FFF015          0xFFF015    // Final Select AID Response
#define TAG_FFF016          0xFFF016    // DSDOL Related Data
#define TAG_FFF017          0xFFF017    // LOG上送标识
#define TAG_FFF018          0xFFF018    // LOG中卡片APDU指令
#define TAG_FFF019          0xFFF019    // LOG上卡片APDU响应

#define TAG_FFF020          0xFFF020    // DET结束标识

#define TAG_FFF030          0xFFF030    // ICC LOG 1
#define TAG_FFF031          0xFFF031    // ICC LOG 2
#define TAG_FFF032          0xFFF032    // ICC LOG 3
#define TAG_FFF033          0xFFF033    // ICC LOG 4
#define TAG_FFF034          0xFFF034    // ICC LOG 5
#define TAG_FFF035          0xFFF035    // ICC LOG 6
#define TAG_FFF036          0xFFF036    // ICC LOG 7
#define TAG_FFF037          0xFFF037    // ICC LOG 8
#define TAG_FFF038          0xFFF038    // ICC LOG 9
#define TAG_FFF039          0xFFF039    // ICC LOG 10




// @Ljj 2017.03.22 qUICS 新增
#define TAG_9F24            0x9F24 //RAR支付账户参考号
#define TAG_9F68            0x9F68 //卡片附加处理

//2017 06 08 qVSDC新增
#define TAG_9F5B            0x9F5B //Issuer Script Results                       &    DSDOL  (MASTER)
#define TAG_9F6E            0x9F6E //Form Factor Indicator ,return from gpo     Master -Third Party Data
#define TAG_9F7B            0x9F7B //电子现金交易限额
#define TAG_9F7C            0x9F7C //Customer Exclusive Data

#define TAG_DF8129                      0xDF8129     //一磁道数据
#define TAG_DF8137                      0xDF8137     //降级刷磁条卡时，POSEntryMode值
#define TAG_DF8138                      0xDF8138     //Terminal Entry Capability :support connect 5;no support connect 8
#define TAG_DF8139                      0xDF8139     //二磁道数据(从57中获取)

#define TAG_DF8140                      0xDF8140   //DRL开关信息
//BYTE 1  BIT 1~2: ONLINE ODA   : 00 DEACTIVED;  01 ACTIVE
//BYTE 1  BIT 3~4: STATUS CHECK : 00 DEACTIVED;  01 ACTIVE
//BYTE 1  BIT 5~6: ZERO CHECK   : 00 DEACTIVED;  01 ONLINE;   10 NOT ALLOWED
//BYTE 1  BIT 7~8: DRL          : 00 NO       ;  01 YES
//BYTE 2  BIT 1~2: EXCEPTION FILE : 00 DEACTIVED;   01 ACTIVE
//BYTE 2  BIT 3~4: CL SWITCH        :    00 DEACTIVED;  01    ACTIVE
//BYTE 3  BIT 1~2: TERMINAL FLOOR LIMIT : 00 NOT PRESENT; 01 PRESENT
//BYTE 3  BIT 3~4: CL OFFLINE LIMIT     : 00 DEACTIVED  ; 01 ACTIVE & EXIST ; 10 ACTIVE & NOT EXIST
//BYTE 3  BIT 5~6: CL TRANS LIMIT       : 00 DEACTIVED  ; 01 ACTIVE & EXIST ; 10 ACTIVE & NOT EXIST
//BYTE 3  BIT 7~8: CL CVM LIMIT         : 00 DEACTIVED  ; 01 ACTIVE & EXIST ; 10 ACTIVE & NOT EXIST

#define TAG_DF8141                      0xDF8141    //开关信息  DRL   和DF8140基本相同
#define TAG_DF8142                      0xDF8142    //DRL 参数模版
#define TAG_DF8149                      0xDF8149    //三磁道数据

#define TAG_DF8170                      0xDF8170   //脚本TAG 20170509
#define TAG_DF8171                      0xDF8171     //交易结果指示 0x01 应用已经过期  0x02 联机ODA失败  0x03 黑名单卡
#define TAG_DF8172                      0xDF8172     //除了DRL之外的其他开关信息

//BIT0  ODA开关
//BIT1  ODA SDA开关
//BIT2  ODA FDDA开关
//BIT3  CL SWITCH
//BIT4  EXCEPTION FILE SWITCH
//BIT5  PRINT开关
///ODA开关         BIT0 ODA总开关    BIT1 SDA开关     BIT2 FDDA开关
#define TAG_DF8173                      0xDF8173     //联机ODA执行情况 BIT0,0,sda,1,fdda BIT1,0,fail,1,success
#define TAG_DF8174                      0xDF8174     //是否需要签名 add at 2018 01 07


// TAG长度限制
#define TAG_9F4E_MAX                        42       //商户名称，此TAG无最大长度，此处为开BUF自定义的最大长度，卡片交易日志中的推荐长度为40B
#define TAG_0057_MAX                        19       //磁条2等效数据
#define TAG_5F20_MIN                        2        //持卡人姓名
#define TAG_5F20_MAX                        26       //持卡人姓名
#define TAG_9F1F_MAX                        256      //磁条1自定义数据
#define TAG_5F34_MAX                        1        //应用主账号序列号
#define TAG_0090_MAX                        256      //NCA 发卡行公钥证书  NI
#define TAG_9F32_MIN                        1        //发卡行公钥指数
#define TAG_9F32_MAX                        3        //发卡行公钥指数 1或3
#define TAG_0092_MAX                        252      //发卡行公钥余数
#define TAG_9F47_MIN                        1        //IC卡公钥指数
#define TAG_9F47_MAX                        3        //IC卡公钥指数1或3
#define TAG_0093_MAX                        256      //签名的静态应用数据 NI
#define TAG_9F46_MAX                        256      //签名的静态应用数（SAD） NI
#define TAG_008F_MAX                        1        //CA公钥索引 （PKI）
#define TAG_008E_MAX                        252      //持卡人验证方法（CVM）列表
#define TAG_9F0D_MAX                        5        //发卡行行为代码（IAC）-缺省
#define TAG_9F0E_MAX                        5        //发卡行行为代码（IAC）-拒绝
#define TAG_9F0F_MAX                        5        //发卡行行为代码（IAC）-联机
#define TAG_008C_MAX                        252      //（CDOL1）
#define TAG_008D_MAX                        252      //CDOL2
#define TAG_9F49_MAX                        252      //DDOL
#define TAG_9F23_MAX                        1        //连续脱机交易上限
#define TAG_9F14_MAX                        1        //连续脱机交易下限
#define TAG_9F48_MAX                        100      //IC卡公钥余数
#define TAG_9F4A_MAX                        256      //静态数据认证标签列表
#define TAG_9F61_MAX                        40       //持卡人证件号
#define TAG_9F61_MIN                        1        //
#define TAG_9F62_MAX                        1        //持卡人证件类型

#define TAG_005A_MAX                        10     //应用主账号（PAN）
#define TAG_5F24_MAX                        3      //应用失效日期  YYMMDD
#define TAG_5F28_MAX                        2      //发卡行国家代码
#define TAG_9F07_MAX                        2      //应用用途控制
#define TAG_5F25_MAX                        3      //应用生效日期
#define TAG_9F08_MAX                        2      //应用版本号
#define TAG_5F30_MAX                        2      //服务码
#define TAG_9F42_MAX                        2      //应用货币代码

#define TAG_0082_MAX                        2      //
#define TAG_0094_MAX                        252
#define TAG_9F36_MAX                        2
#define TAG_9F26_MAX                        8
#define TAG_9F10_MAX                        32
#define TAG_9F6C_MAX                        2
#define TAG_9F5D_MAX                        6
#define TAG_9F4B_MAX                        252
#define TAG_9F74_MAX                        6
#define TAG_0097_MAX                        252
#define TAG_9F68_MAX                        4
#define TAG_9F24_MAX                        29

#define TAG_0084_MIN                        5
#define TAG_0084_MAX                        16   //5~16
#define TAG_0050_MIN                        1
#define TAG_0050_MAX                        16   //1~16
#define TAG_9F38_MIN                        1
#define TAG_9F38_MAX                        256  //1~256
#define TAG_5F2D_MIN                        2
#define TAG_5F2D_MAX                        8    //2~8
#define TAG_9F06_MAX                        16
#define TAG_9F11_MIN                        1
#define TAG_9F12_MIN                        1
#define TAG_9F12_MAX                        20//可能超过16字节
#define TAG_0073_MIN                        1
#define TAG_0073_MAX                        252  //1~252
#define TAG_BF0C_MIN                        1
#define TAG_BF0C_MAX                        222
#define TAG_9F27_MAX                        1
#define TAG_FF02_MAX                        256

#define	TAG_9F01_LEN						6
#define TAG_9F02_LEN						6
#define TAG_9F03_LEN						6
#define TAG_9F04_LEN						4
#define TAG_9F08_LEN                        2
#define TAG_9F09_LEN                        2
#define TAG_9F36_LEN                        2
#define TAG_9F37_LEN                        4
#define TAG_9F33_LEN                        3   //终端性能参数长度

//MASTER
#define TAG_9F60_LEN						2
#define TAG_9F61_LEN						2
#define TAG_9F62_LEN						6
#define TAG_9F64_LEN						1
#define	TAG_9F60_LEN						2
#define TAG_9F65_LEN						2
#define TAG_9F67_LEN						1
#define	TAG_DF4B_LEN						3
#define TAG_9F20_MAX						16
#define TAG_9F7D_MAX                        16  //DS Summary 1
#define TAG_DF8126_LEN						6

#define TSI_LEN                             2
#define TVR_LEN                             5
#define TRANS_SUM_LEN                       6

#define DATE_LEN                            3 //日期长度
#define TIME_LEN                            3 //时间长度
#define DATE_TIME_LEN                       6 //日期时间长度
#define AUTH_RES_CODE_LEN                   2
#define DDOL_LEN                            252
#define TAC_LEN                             5
#define RID_LEN                             5
#define COUNTRY_CODE_LEN                    2
#define TERMINAL_NO_MAX_LEN                 8
#define BUSINESSMAN_NO_MAX_LEN              15
#define BUSINESSMAN_NAME_MAX_LEN            20
#define BUSINESSMAN_TYPE_LEN                2
#define HASH_RESULT_LEN                     20
#define CAPK_HASH_LEN                       20
#define IFD_LEN                             8
#define MAC_LEN_MAX                         16
#define LEN_MAC                             8

#define TAG_DF8115_MAX						6	//错误指示器长度
#define TAG_DF8116_MAX						22	//UI Request Data
#define TAG_DF8129_MAX						8	//OUT PARAM长度


#define SW1SW2_6283                     0x6283
#define SW1SW2_6983                     0X6983
#define SW1SW2_6984                     0X6984
#define SW1SW2_6985                     0X6985
#define SW1SW2_6986                     0X6986
#define SW1SW2_6A81                     0x6A81
#define SW1SW2_6A82                     0x6A82
#define SW1SW2_6A83                     0x6A83
#define SW1SW2_SENDCMD_SUCC             0x9000

//---------------------------------------------------------------------------
//数据认证类型
//---------------------------------------------------------------------------
#define    TerIC_FDDA           4
#define    TerIC_CDA            3
#define    TerIC_DDA            2
#define    TerIC_SDA            1

#define    ICC_NO_IDS_NO_RRP    0
#define    ICC_NO_IDS_RRP       1
#define    ICC_IDS_NO_RRP       2
#define    ICC_IDS_RRP          3



#define TRANS_TYPE_CASH                     0x8000 //现金
#define TRANS_TYPE_GOODS                    0x4000 //商品
#define TRANS_TYPE_SERVICES                 0x2000 //服务
#define TRANS_TYPE_CASHBACK                 0x1000 //返现
#define TRANS_TYPE_QUERY                    0x0800 //查询
#define TRANS_TYPE_TRANSFER_ACCOUNTS        0x0400 //转账
#define TRANS_TYPE_PAY_MONEY                0x0200 //付款
#define TRANS_TYPE_MANAGE                   0x0100 //管理
#define TRANS_TYPE_DEPOSIT_MONEY            0x0080 //存款交易

#define TRANS_9C_PAYMENT                    0x00 //支付消费
#define TRANS_9C_CASH                       0x01 //现金
#define TRANS_9C_PURCHASE_CASHBACK          0x09 //返现购买
#define TRANS_9C_CASH_DISBURSEMENT          0x17 //现金支付
#define TRANS_9C_REFUND                     0x20 //退货



//-----------------------------------------------------------------------------
//宏定义 状态码
//-----------------------------------------------------------------------------
#define SW9000            0x9000                // <all> 命令执行成功
#define SW6200            0x6200                // <AB><PCU> 无信息提供
#define SW6281            0x6281                // <AB><GR><IA><PCU><RB><RR> 回送的数据可能有错
#define SW6282            0x6282                // <RB> 文件长度 < Le
#define SW6283            0x6283                // <AB><S> 选择的文件无效
#define SW6284            0x6284                // <S> FCI 格式与 P2 指定的不符
#define SW6300            0x6300                //
#define SW6400            0x6400                // <AB><AU><CB><IA><PCU><RR><S><V> 标志状态位没变
#define SW6581            0x6581                // <AB><AU><CB><CFL><CP><DFPCW><DFU><GB><GTP><IFCW><IFL><IFP><IFU><IFUP><PCU><RP><UB><UOL><UR> 内存错误（修改失败）
#define SW6700            0x6700                // <CFL><DFPCW><DFU><EA><GR><IA><IFL><IFU><IFUP><RB><RP><RR><S><UB><UOL><UR> 长度错误（Lc 或 Le 不正确）
#define SW6882            0x6882                // <IA> 安全报文不支持
#define SW6900            0x6900                // <UOL> 不能处理
#define SW6901            0x6901                // <CFL><DFPCW><DFU><UOL> 命令不接受（无效状态）
#define SW6981            0x6981                // <RB><RR><UB><UR> 命令与文件结构不相容
#define SW6982            0x6982                // <AB><AU><PCU><RB><UB><UR> 安全状态不满足
#define SW6983            0x6983                // <CP><EA><V> 验证方法（个人密码）锁定
#define SW6984            0x6984                // <AB><PCU><V> 引用数据无效
#define SW6985            0x6985                // <CFL><CP><DFPCW><GB><GTP><IA><IFCW><IFL><IFP><IFU><IFUP><RP><UOL> 使用条件不满足
#define SW6986            0x6986                // <RB><UB><UR> 命令执行的条件不满足（不是当前的 EF）
#define SW6987            0x6987                // <AB><AU><CB><PCU> 安全报文数据项丢失
#define SW6988            0x6988                // <AB><AU><CB><PCU><RP> 安全报文数据项不正确
#define SW6A80            0x6A80                // <CP><IA> 数据域参数不正确
#define SW6A81            0x6A81                // <GC><IFL><RB><RR><S><UB><UR> 功能不支持
#define SW6A82            0x6A82                // <RB><RR><S><UB><UR> 文件未找到
#define SW6A83            0x6A83                // <RR><UR> 记录未找到
#define SW6A84            0x6A84                // <UR> 文件存储空间不够
#define SW6A86            0x6A86                // <AB><CP><EA><GB><GC><GR><IA><IFL><IFU><IFUP><PCU><RP><S><V> 参数 P1 P2 不正确
#define SW6A88            0x6A88                // <AB><PCU><RP><V> 引用数据找不到
#define SW6B00            0x6B00                // <RB><UB> 参数错误（偏移地址超出了 EF）
#define SW6D00            0x6D00                // 扩展状态码：INS 不对
#define SW6E00            0x6E00                // 扩展状态码：CLA 不对
#define SW6F00            0x6F00                // <GR> 数据无效
#define SW9302            0x9302                // <CFL><DFPCW><DFU><GB><UOL> MAC 无效
#define SW9303            0x9303                // <AU><PCU><RP> 应用已被永久锁定
#define SW9401            0x9401                // <IFCW><IFP><IFU> 金额不足
#define SW9403            0x9403                // <IFCW><IFL><IFP><IFU><IFUP> 密钥索引不支持
#define SW9406            0x9406                // <GTP> 所需 MAC 和 TAC 不可用
#define SW6989            0x6989
#define SW6EFE            0x6EFE                // 扩展状态码：状态码不返回
#define SW0000            0x0000                // 扩展状态码：状态码不返回

#endif






