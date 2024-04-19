//-----------------------------------------------------------------------------
// 版权所有 (C)2018, 武汉天喻信息产业股份有限公司。
//
// 文件名称： EmvError.h
// 文件标识：
// 内容摘要： EMV内核错误码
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

#ifndef __EMV_ERROR_H__
#define __EMV_ERROR_H__

//#include "EmvTrace.h"

#if !defined(__NOTRACE)
#define RELEASE_TEST    0
#else
#define RELEASE_TEST    1
#endif

#if !(RELEASE_TEST)
#define EMV_TRACE_ERR(...)         //do{EMV_TRACE("ERROR   %s %d : ", __FUNCTION__, __LINE__);EMV_TRACE(__VA_ARGS__);}while(0)
#else
#define EMV_TRACE_ERR(...)
#endif


#define ERR_LIST(_) \
    _(ERR_REDUNDANCY,                1) /**< 数据冗余 */                    \
    _(ERR_OK,                        0) /**< 正确 */                        \
    _(ERR_NORMAL,                   -1) /**< 一般错误 */                    \
    _(ERR_PARAMETER,                -2) /**< 参数错误 */                    \
    _(ERR_OUT_OF_MEMORY,            -3) /**< 内存不足 */                    \
    _(ERR_TIMEOUT,                  -4) /**< 超时 */                        \
    _(ERR_NONE_DATA,                -5) /**< 无数据 */                      \
    _(ERR_TLV_ITERATION_COMPLETE,   -6) /**< TLV List解析到最后一个TAG  */  \
    _(ERR_KERNEL_NEXT,              -7) /**< 选择次级应用  */               \
    _(ERR_KERNEL_RESTART,           -8) /**< 重启内核  */                   \
    _(ERR_KERNEL_EXIT,              -9) /**< 退出内核  */                   \
    _(ERR_L1_TIME_OUT,              -10)    /* 超时错误                 */  \
    _(ERR_L1_TRANSMISSION,          -11)    /* 传输错误                 */  \
    _(ERR_L1_PROTOCOL,              -12)    /* 协议错误                 */  \
    _(ERR_L1_COLLISION,             -13)    /* 卡片冲突                 */  \
    _(ERR_SELECT_AIDS,              -14)    /* 进入AID列表选择          */  \
    _(ERR_OTHER_INTERFACE,          -1001)  /* 请尝试其他通信界面       */  \
    _(ERR_QPBOC_OFFLINE,            -1002)  /* 非接触QPBOC交易脱机接受  */  \
    _(ERR_QPBOC_ONLINE,             -1003)  /* 非接触QPBOC交易联机      */  \
    _(ERR_PBOC_ONLINE,              -1004)  /* 非接触PBOC交易联机       */  \
    _(ERR_MSD_ONLINE,               -1005)  /* 非接触MSD交易联机        */  \
    _(ERR_EC_ACCEPT,                -1006)  /* 电子现金脱机接受         */  \
    _(ERR_OFFLINE_ACCEPT,           -1007)  /* 标准流程脱机接受         */  \
    _(ERR_CARD_REMOVED,             -1008)  /* 交易中卡片被移开         */  \
    _(ERR_COMMAND_FAIL,             -1009)  /* 读卡失败                 */  \
    _(ERR_CARD_BLOCK,               -1010)  /* 卡片已锁定               */  \
    _(ERR_CABDIDATELIST_EMPTY,      -1011)  /* 无共同应用               */  \
    _(ERR_APP_BLOCK,                -1012)  /* 应用已锁定               */  \
    _(ERR_FALLBACK,                 -1013)  /* 交易fallback             */  \
    _(ERR_AUTH_FAIL,                -1014)  /* 数据认证失败             */  \
    _(ERR_APP_INEFFECT,             -1015)  /* 应用尚未生效             */  \
    _(ERR_APP_EXPIRED,              -1016)  /* 应用已失效               */  \
    _(ERR_CVM_FAIL,                 -1017)  /* 持卡人验证失败           */  \
    _(ERR_ARPC_FAIL,                -1018)  /* 发卡行认证失败           */  \
    _(ERR_SCRIPT_FAIL,              -1019)  /* 发卡行脚本执行失败       */  \
    _(ERR_APP_NOACCEPT,             -1020)  /* 应用不接受，可重新选择   */  \
    _(ERR_EC_DECLINED,              -1021)  /* 电子现金脱机拒绝         */  \
    _(ERR_ICC_DATA_ERROR,         	-1022) 	/* IC卡数据模板错误		    */	\
	_(ERR_ICC_DATA_REDUNDANCY,    	-1023) 	/* IC卡数据冗余				*/	\
	_(ERR_ICC_DATA_LACK,          	-1024) 	/* IC卡数据缺失             */  \
	_(ERR_ICC_NO_RECCORD,          	-1025) 	/* IC卡无记录，读SFI TAG_88 */  \
    _(ERR_CHECK_DATE,            	-1026) 	/* 处理限制出错             */  \
    _(ERR_KERNEL_NOT_SUPPORT,      	-1027) 	/* 没有支持的内核类型       */  \
    _(ERR_CDCVM_TRY_AGAIN,      	-1028) 	/* CDCVM二次挥卡            */  \
    _(ERR_USER_CANCEL,      	    -1029) 	/* 用户取消                 */  \
    _(ERR_CVM_PIN_VERIFY_FAIL,      -1030) 	/* CVM校验PIN失败           */  \
    _(ERR_CVM_PIN_BYPASS,           -1031) 	/* CVM跳过PIN输入           */  \
    _(ERR_CVM_PIN_EXCEED,           -1032) 	/* CVMPIN重试次数超限       */  \
    _(ERR_SCRIPT_FORMAT,            -1033) 	/* 脚本格式错误             */  \
    _(ERR_ICC_CID_ABNORMAL,         -1034) 	/* 卡片响应CID异常          */  \
	_(ERR_ICC_MSD_ABNORMAL,         -1035) 	/* 磁条卡响应异常           */  \
    _(ERR_TORN_TRANSACTION,         -1036) 	/* 闪卡                     */  \
    _(ERR_MULTIPLE_NFC_CARD,        -1037) 	/* 多张卡冲突               */  \
    _(ERR_MAGNETIC_FAIL,            -1038)  /* 磁条卡刷卡失败           */  \
	_(ERR_ONLINE_FAIL,              -1039)  /* 联机失败                 */  \
    _(ERR_HASH_CHECK,               -1040)  /* HASH校验错误             */  \
    _(ERR_DATA_INVALID,             -1041)  /* 数据无效                 */  \
    _(ERR_UNREALIZED,               -1042)  /* 暂未实现                 */  \
    _(ERR_OTHER_ERROR,              -1043)  /* 其他错误异常             */  \
	_(ERR_AUTH_FAIL_SWNO9000,       -1044)  /* 内部认证命令，返回SW非9000             */  \
    _(ERR_IC_F062,                  -3998)  /* 数据认证 fDDA失败，9F6Cbit6-5=01且终端支持接触PBOC 交易失败F062数据认证失败    */  \
    _(ERR_IC_F061,                  -3999)  /* 数据认证 fDDA失败而拒绝 交易失败F061数据认证失败                               */  \
    _(ERR_IC_F060,                  -4000)  /* 读记录 读记录卡响应的记录模板长度错误、不是70模板 交易失败F060卡片模板格式异常 */  \
    _(ERR_IC_F059,                  -4007)  /* 读记录 57（磁道2等效数据）重复 交易失败F059卡片磁道2等效数据重复               */  \
    _(ERR_IC_F058,                  -4008)  /* 读记录 5F24（应用失效日期）重复 交易失败F058卡片应用失效日期重复               */  \
    _(ERR_IC_F057,                  -4009)  /* 读记录 PAN（主账号）重复交易失败F057卡片主账号重复                             */  \
    _(ERR_IC_F056,                  -4010)  /* 读记录 读记录卡响应9001 交易失败F056卡片响应异常                               */  \
    _(ERR_IC_F055,                  -4011)  /* 读记录 读记录卡响应6500 交易失败F055卡片响应异常                               */  \
    _(ERR_IC_F054,                  -4012)  /* 读记录 读记录卡响应6400 交易失败F054卡片响应异常                               */  \
    _(ERR_IC_F053,                  -4013)  /* 读记录 读记录卡响应6A88 交易失败F053卡片未找到引用数据                         */  \
    _(ERR_IC_F052,                  -4014)  /* 读记录 读记录卡响应6A83 交易失败F052卡片未找到记录                             */  \
    _(ERR_IC_F051,                  -4015)  /* 读记录 读记录卡响应6A82 交易失败F051卡片未找到该文件                           */  \
    _(ERR_IC_F050,                  -4016)  /* 读记录 读记录卡响应6A81 交易失败F050卡片锁定                                   */  \
    _(ERR_IC_F049,                  -4023)  /* 读记录 读记录卡响应6985 交易失败F049卡片使用条件不满足                         */  \
    _(ERR_IC_F048,                  -4024)  /* 读记录 读记录卡响应6984 交易失败F048卡片验证失败                               */  \
    _(ERR_IC_F047,                  -4025)  /* 读记录 读记录卡响应6983 交易失败F047卡片验证失败                               */  \
    _(ERR_IC_F046,                  -4026)  /* 读记录 读记录卡响应63C1 交易失败F046卡片验证失败                               */  \
    _(ERR_IC_F045,                  -4027)  /* 读记录 读记录卡响应6300 交易失败F045卡片验证失败                               */  \
    _(ERR_IC_F044,                  -4028)  /* 读记录 读记录卡响应6283 交易失败F044卡片应用锁定                               */  \
    _(ERR_IC_F043,                  -4029)  /* 读记录 异常文件 交易失败F043该卡被列入黑名单                                   */  \
    _(ERR_IC_F042,                  -4030)  /* 读记录 终端日期大于应用失效日期 交易失败F042卡片过期                           */  \
    _(ERR_IC_F041,                  -4031)  /* 初始化 GPO命令返回9408 交易失败F041休眠卡，请进行联机交易                      */  \
    _(ERR_IC_F040,                  -4032)  /* 初始化 AFL包含不正确的SFI（包含值为0或31、SFI起始记录号异常、SFI结束记录号异常、参与数据认证的记录号异常） 交易失败F040卡片短文件标识符异常  */  \
    _(ERR_IC_F039,                  -4039)  /* 初始化 GPO响应错误的模板、模板长度错、AFL的TAG错误，AIP的长度错误 交易失败F039卡片模板格式异常  */  \
    _(ERR_IC_F038,                  -4040)  /* 初始化 卡片9F10返拒绝 交易失败F038卡片拒绝                                     */  \
    _(ERR_IC_F037,                  -4041)  /* 初始化 GPO响应不含发卡行数据（9F26） 交易失败F037卡片缺必备数据（9F26）        */  \
    _(ERR_IC_F036,                  -4042)  /* 初始化 GPO响应不含发卡行数据（9F10） 交易失败F036卡片缺必备数据（9F10）        */  \
    _(ERR_IC_F035,                  -4043)  /* 初始化 GPO响应不含强制数据（57） 交易失败F035卡片缺必备数据（57）              */  \
    _(ERR_IC_F034,                  -4044)  /* 初始化 GPO响应不含强制数据（9F36） 交易失败F034卡片缺必备数据（ATC）           */  \
    _(ERR_IC_F033,                  -4045)  /* 初始化 GPO响应不含强制数据（82） 交易失败F033缺必备数据（AIP）                 */  \
    _(ERR_IC_F032,                  -4046)  /* 初始化 GPO命令返回6985 交易失败F032卡片不满足使用条件                          */  \
    _(ERR_IC_F031,                  -4047)  /* 初始化 GPO命令返回6984 交易失败F031卡片验证失败                                */  \
    _(ERR_IC_F030,                  -4048)  /* 初始化 GPO命令返回6400 交易失败F030卡片响应异常                                */  \
    _(ERR_IC_F029,                  -4055)  /* 初始化 GPO命令返回6500 提示其他界面                                            */  \
    _(ERR_IC_F028,                  -4056)  /* 初始化 GPO命令返回6A88 交易失败F028卡片未找到引用数据                          */  \
    _(ERR_IC_F027,                  -4057)  /* 初始化 GPO命令返回6A83 交易失败F027卡片内记录不存在                            */  \
    _(ERR_IC_F026,                  -4058)  /* 初始化 GPO命令返回6A82 交易失败F026卡片未找到此文件                            */  \
    _(ERR_IC_F025,                  -4059)  /* 初始化 GPO命令返回6A81 交易失败F025卡片锁定                                    */  \
    _(ERR_IC_F024,                  -4060)  /* 初始化 GPO命令返回9001 交易失败F024卡片响应异常                                */  \
    _(ERR_IC_F023,                  -4061)  /* 初始化 GPO命令返回6986 交易失败F023卡片不支持此命令                            */  \
    _(ERR_IC_F022,                  -4062)  /* 初始化 GPO命令返回6983 交易失败F022卡片验证失败                                */  \
    _(ERR_IC_F021,                  -4063)  /* 初始化 GPO命令返回63C1 交易失败F021卡片验证失败                                */  \
    _(ERR_IC_F020,                  -4064)  /* 初始化 GPO命令返回6300 交易失败F020卡片验证失败                                */  \
    _(ERR_IC_F019,                  -4071)  /* 初始化 GPO命令返回6283 交易失败F019卡片应用锁定                                */  \
    _(ERR_IC_F018,                  -4072)  /* 初始化 GPO响应异常 交易失败F018卡片GPO异常                                     */  \
    _(ERR_IC_F017,                  -4073)  /* 应用选择 最终应用选择卡响应6A82 交易失败F017卡片不存在该应用文件               */  \
    _(ERR_IC_F016,                  -4074)  /* 应用选择 最终应用选择卡响应9001 交易失败F016卡片响应异常                       */  \
    _(ERR_IC_F015,                  -4075)  /* 应用选择 最终应用选择卡响应6500 交易失败F015卡片响应异常                       */  \
    _(ERR_IC_F014,                  -4076)  /* 应用选择 最终应用选择卡响应6400 交易失败F014卡片响应异常                       */  \
    _(ERR_IC_F013,                  -4077)  /* 应用选择 最终应用选择卡响应6283 交易失败F013卡片应用锁定                       */  \
    _(ERR_IC_F012,                  -4078)  /* 应用选择 最终应用选择卡响应6A88 交易失败F012卡片未找到引用数据                 */  \
    _(ERR_IC_F011,                  -4079)  /* 应用选择 最终应用选择卡响应6A83 交易失败F011卡片不存在此记录                   */  \
    _(ERR_IC_F010,                  -4080)  /* 应用选择 最终应用选择卡响应6985 交易失败F010卡片不满足使用条件                 */  \
    _(ERR_IC_F009,                  -4087)  /* 应用选择 最终应用选择卡响应6984 交易失败F009卡片验证失败                       */  \
    _(ERR_IC_F008,                  -4088)  /* 应用选择 最终应用选择卡响应6983 交易失败F008卡片验证失败                       */  \
    _(ERR_IC_F007,                  -4089)  /* 应用选择 最终应用选择卡响应63C1 交易失败F007卡片验证失败                       */  \
    _(ERR_IC_F006,                  -4090)  /* 应用选择 最终应用选择卡响应6300 交易失败F006卡片验证失败                       */  \
    _(ERR_IC_F005,                  -4091)  /* 应用选择 选择AID的PDOL无9F66 交易失败F005卡片不存在9F66                        */  \
    _(ERR_IC_F004,                  -4092)  /* 应用选择 选择AID未返回PDOL 交易失败F004卡片不存在PDOL                          */  \
    _(ERR_IC_F003,                  -4093)  /* 预处理 大于非接脱机限额 交易失败F003超过非接脱机限额                           */  \
    _(ERR_IC_F002,                  -4094)  /* 预处理 交易金额为0 交易失败F002交易金额错                                      */  \
    _(ERR_IC_F001,                  -4095)  /* 预处理 交易金额大于非接交易限额 交易失败F001金额超过非接限额                   */

#define ERR_DEFINE_ENUM(err,num)    err = num,

typedef enum _ERR
{
    ERR_LIST(ERR_DEFINE_ENUM)
}ERR;



// 传入一条函数调用语句，若函数返回不为ERR_OK，则从当前函数返回
// 如：ERR_RETURN(Foo());
// 需当前函数定义有INT型变量err
#define ERR_RETURN(func)                                        \
    do{ ERR err_code = func;                                    \
        if (err_code != ERR_OK) {                               \
        EMV_TRACE_ERR(" Return %s.\r\n", ErrString(err_code));  \
        return err_code;}                                       \
    }while(0)

#if !(RELEASE_TEST)

#define ERR_SHOW(func)  func
#else
#define ERR_SHOW(func)  func
#endif



// 传入一个错误码，若不为ERR_OK，则从当前函数返回
// 定义局部变量err_code，防止和ERR_RETURN用混淆之后影响效率和意外错误
#define ERR_RETURN_CODE(errCode)                                \
    do{ ERR err_code = errCode;                                 \
        if (err_code != ERR_OK) {                               \
        EMV_TRACE_ERR(" Return %s.\r\n", ErrString(err_code));  \
        return err_code;}                                       \
    }while(0)


void SortErrString(void);
const char *ErrString(ERR err);

#endif
