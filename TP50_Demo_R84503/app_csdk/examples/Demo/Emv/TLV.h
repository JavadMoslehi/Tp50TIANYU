
//------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司。 
//  
// 文件名称 ：TLV.h
// 文件标识 ：
// 内容摘要 ：
// 其它说明 ：
// 当前版本 ：v1.0
// 作    者 ：廖学龙
// 完成日期 ：2016/5/24
//  
// 修改记录1：
// 修改日期 ：2018/01/08
// 版 本 号 ：V1.1
// 修 改 人 ：李晶晶
// 修改内容 ：返回码由枚举类型修改为宏定义的常量
// 修改记录2：...
//------------------------------------------------------------------------------

#ifndef __TLV_H__
#define __TLV_H__

#include "EmvType.h"
#include "EmvError.h"

#define TAG_UNDEFINED           0xFFFFFF

typedef struct _TLV_LIST {
    uint32 size;        // TLV LIST Buf总大小
    uint32 used;        // 实际使用长度
    uint8 *data;        // TLV LIST数据：T L V T L V ...
} TLV_LIST;

typedef struct _TLV {
    uint32 Tag;
    uint32 Len;
    uint8 *pV;

    uint32 offset;      // TLV HEX数据在TLV LIST中的偏移
    uint32 total;       // TLV HEX数据的总长
} TLV;

// TLV LIST迭代
typedef struct _TLV_LIST_ITERATION {
    TLV_LIST *pTlvList;
    uint32 offset;
} TLV_LIST_ITERATION;


typedef struct _TL_LIST {
    uint32 size;        // TL LIST Buf总大小
    uint32 used;        // 实际使用长度
    uint8 *data;        // TL LIST数据：T L T L ...
} TL_LIST;

typedef struct _TL {
    uint32 Tag;
    uint32 Len;

    uint32 offset;      // TL HEX数据在TLV LIST中的偏移
    uint32 total;       // TL HEX数据的总长
} TL;

// TL LIST迭代
typedef struct _TL_LIST_ITERATION {
    TL_LIST *pTlList;
    uint32 offset;
} TL_LIST_ITERATION;


//------------------------------------------------------------------------------
// Function    : TlvAdd
// Description : 增，在TLV List中增加指定的TLV
// Param       : pTlvList       - IN/OUT  TLV LIST
//               pTlv           - IN      TLV结构体
// Return      : 
// Other       : 若已有该TAG，则改变其值
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvAdd(TLV_LIST *pTlvList, const TLV *pTlv);

//------------------------------------------------------------------------------
// Function    : TlvAddList
// Description : 增，在TLV List中增加指定的TLV List子串
// Param       : pTlvList       - IN/OUT  TLV LIST
//               pSubList       - IN      TLV LIST
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvAddList(TLV_LIST *pSrcList, const TLV_LIST *pSubList);

//------------------------------------------------------------------------------
// Function    : TlvDelete
// Description : 删，在TLV List中删除指定的TLV
// Param       : pTlvList       - IN/OUT  TLV LIST
//               tagToDelete    - IN      TAG
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvDelete(TLV_LIST *pTlvList, uint32 tagToDelete);

//------------------------------------------------------------------------------
// Function    : TlvModify
// Description : 改，在TLV List中修改指定的TLV
// Param       : pTlvList       - IN/OUT  TLV LIST
//               pTlv           - IN      TLV结构体
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvModify(TLV_LIST *pTlvList, const TLV *pTlv);

//------------------------------------------------------------------------------
// Function    : TlvFind
// Description : 查，在TLV List中查找指定的TAG
// Param       : tagToFind      - IN  待查找的TAG
//               pTlvList       - IN  TLV LIST
//               pTlv           - OUT TLV结构体
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvFind(const TLV_LIST *pTlvList, uint32 tagToFind, TLV *pTlv);

//------------------------------------------------------------------------------
// Function    : TlvRead
// Description : 读，在TLV List中读取指定的TAG
// Param       : pTlvList       - IN  TLV LIST
//               tag            - TAG
//               bufSize        - 缓存空间大小
//               pBuf           - TAG值
//               pValueLen      - TAG值长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvRead(const TLV_LIST *pTlvList, uint32 tag, uint8 *pBuf, uint32 bufSize, uint32 *pValueLen);

//------------------------------------------------------------------------------
// Function    : TlvWrite
// Description : 写，在TLV List中写入指定的TAG
// Param       : pTlvList       - IN  TLV LIST
//               tag            - TAG
//               pBuf           - TAG值
//               Len            - TAG值长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvWrite(TLV_LIST *pTlvList, uint32 tag, uint8 *pBuf, uint32 Len);

//------------------------------------------------------------------------------
// Function    : TlvTHex2Int
// Description : 将HEX的TAG转为INT
// Param       : pHex       - IN  HEX
//               pTag       - OUT 得到的INT型TAG
//               pTagLen    - OUT TAG的长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvTHex2Int(const uint8 *pHex, uint32 *pTag, uint32 *pTagLen);

//------------------------------------------------------------------------------
// Function    : TlvTInt2Hex
// Description : 将INT型的TAG转为HEX
// Param       : pHex       - OUT HEX
//               hexSize    - IN  HEX长
//               tag        - IN  INT型TAG
//               pTagLen    - OUT TAG的长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvTInt2Hex(uint8 *pHex, uint32 hexLen, uint32 tag, uint8 *pTagLen);

//------------------------------------------------------------------------------
// Function    : TlvLHex2Int
// Description : 将HEX的LENGTH转为INT
// Param       : pHex       - IN  HEX
//               pLength    - OUT 得到的INT型LENGTH
//               pLengthLen - OUT LENGTH本身的长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvLHex2Int(const uint8 *pHex, uint32 *pLength, uint32 *pLengthLen);

//------------------------------------------------------------------------------
// Function    : TlvLInt2Hex
// Description : 将INT型的TAG转为HEX
// Param       : pHex       - OUT HEX
//               hexSize    - IN  HEX长
//               length     - IN  INT型LENGTH
//               pLengthLen - OUT LENGTH本身的长度
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvLInt2Hex(uint8 *pHex, uint32 hexSize, uint32 length, uint8 *pLengthLen);

//------------------------------------------------------------------------------
// Function    : TlvListCreate
// Description : 通过给定的BUF创建一个TLV_LIST结构体
// Param       : 
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvListCreate(TLV_LIST *pTlvList, uint8 *pBuf, uint32 bufSize, uint32 usedDataLen);

//------------------------------------------------------------------------------
// Function    : TlvCreate
// Description : 通过给定的T、L、V创建TLV结构体
// Param       : 
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvCreate(TLV *pTlv, uint32 t, uint32 l, uint8 *v);

//------------------------------------------------------------------------------
// Function    : TlvCreate
// Description : 通过给定的TLV HEX创建TLV结构体
// Param       : 
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvCreateByHex(TLV *pTlv, uint8 *pTlvHex, uint32 tlvHexLen);

//------------------------------------------------------------------------------
// Function    : TlvTlLen
// Description : TLV结构体转为HEX后T和L的总长度
// Param       : 
// Return      : 
// Other       : 
// Create      : 2018/11/06 by lijingjing
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
uint32 TlvTlLen(const TLV *pTlv);

//------------------------------------------------------------------------------
// Function    : TlvTotalLen
// Description : TLV结构体转为HEX后的总长度
// Param       : 
// Return      : 
// Other       : 
// Create      : 2018/11/06 by lijingjing
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
uint32 TlvTotalLen(const TLV *pTlv);

//------------------------------------------------------------------------------
// Function    : Tlv2Hex
// Description : TLV结构体转为HEX
// Param       : pTlv       - TLV结构体
//               pHex       - HEX
//               hexSize    - HEX的大小
//               pHexLen    - OUT 实际大小
// Return      : 
// Other       : 
// Create      : 2016/5/25 by liaoxl
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR Tlv2Hex(const TLV *pTlv, uint8 *pHex, uint32 hexSize, uint32 *pHexLen);



//------------------------------------------------------------------------------
// Function    : TlvListIterationInit
// Description : TLV LIST迭代初始化，TLV LIST迭代是指，对TLV LIST中的TLV进行遍历
// Param       : pTlvList   - IN TLV LIST
// Return      : TLV_LIST_ITERATION
// Other       : 
// Create      : 
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
TLV_LIST_ITERATION TlvListIterationInit(const TLV_LIST *pTlvList);

//------------------------------------------------------------------------------
// Function    : TlvListIteration
// Description : TLV LIST迭代
// Param       : pTlvListIteration   - IN 
//               pTlv    - OUT
// Return      : ERR_OK 获取到一个TLV，ERR_TLV_LIST_ITERATION_COMPLETE - 获取到最后一个TLV，其他 - 错误
// Other       : 
// Create      : 
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR TlvListIteration(TLV_LIST_ITERATION *pTlvListIteration, TLV *pTlv);




//------------------------------------------------------------------------------
// Function    : GetValueAndLenFromLV
// Description : 从LV列表结构中取出指定V和L
// Param       : LvBuf       - IN  LV列表数组
//               LvLen       - IN  LV数组长度
//               No          - IN  LV结构序号
//				 Len		 - OUT 指定序号LV结果L值
//				 Value		 - OUT 指定序号LV结构V值
// Return      : 
// Other       : 
// Create      : 2017/5/23 by xzr
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR GetValueAndLenFromLV(uint8 *LvBuf, uint32 LvLen, uint32 No, uint8 *Value, uint32 *Len);

//------------------------------------------------------------------------------
// Function    : SetValueAndLenToLV
// Description : 向LV列表结构中写入指定V和L
// Param       : LvBuf       - IN  LV列表数组
//               LvLen       - IN  LV数组长度
//               No          - IN  LV结构序号
//				 Len		 - OUT 指定序号LV结果L值
//				 Value		 - OUT 指定序号LV结构V值
// Return      : 
// Other       : 
// Create      : 2017/5/23 by xzr
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR SetValueAndLenToLV(uint8 *LvBuf, uint32 *LvLen, uint32 No, uint8 *Value, uint32 Len);

//------------------------------------------------------------------------------
// Function    : CombileTlvByDol
// Description : 将DOL列表和V列表组合成TLV列表
// Param       : pTlvList    - IN/OUT  TLV List
//               pucDol      - IN  DOL列表
//               ulDolLen    - IN  DOL列表长度
//               pucValue    - IN  Value集合
//               ulValueLen  - IN  Value集合长度
// Return      : 
// Other       : 
// Create      : 2019/8/30 by Li Jingjing
// Modify 1    : -/-/- by -
//------------------------------------------------------------------------------
ERR CombileTlvByDol(TLV_LIST *pTlvList, uint8 *pucDol, uint32 ulDolLen, uint8 *pucValue, uint32 ulValueLen);

#endif

