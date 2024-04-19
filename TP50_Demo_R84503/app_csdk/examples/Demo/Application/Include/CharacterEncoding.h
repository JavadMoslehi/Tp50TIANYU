//------------------------------------------------------------------------------------------------------------------------------ 
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：Encoding.h
// 其它说明：编码定义
// 当前版本：   
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __CHARACTER_ENCODING_H__
#define __CHARACTER_ENCODING_H__


//---------------------------------------------------------------------------
// 定义
//---------------------------------------------------------------------------
typedef enum
{
    IBM037          = 37,	    // IBM EBCDIC（美国 - 加拿大）
    IBM437	        = 437,	    // OEM 美国
    IBM500          = 500,      // IBM EBCDIC（国际）
    ASMO_708        = 708,      // 阿拉伯字符 (ASMO 708)
    DOS_720         = 720,      // 阿拉伯字符 (DOS)
    ibm737          = 737,      // 希腊字符 (DOS)
    ibm775          = 775,      // 波罗的海字符 (DOS)
    ibm850          = 850,      // 西欧字符 (DOS)
    ibm852          = 852,      // 中欧字符 (DOS)
    IBM855          = 855,      // OEM 西里尔语
    ibm857          = 857,      // 土耳其字符 (DOS)
    IBM00858        = 858,      // OEM 多语言拉丁语 I
    IBM860          = 860,      // 葡萄牙语 (DOS)
    ibm861          = 861,      // 冰岛语 (DOS)
    DOS_862         = 862,      // 希伯来字符 (DOS)
    IBM863          = 863,      // 加拿大法语 (DOS)
    IBM864          = 864,      // 阿拉伯字符 (864)
    IBM865          = 865,      // 北欧字符 (DOS)
    cp866           = 866,      // 西里尔字符 (DOS)
    ibm869          = 869,      // 现代希腊字符 (DOS)
    IBM870          = 870,      // IBM EBCDIC（多语言拉丁语 2）
    windows_874     = 874,      // 泰语 (Windows)
    cp875           = 875,      // IBM EBCDIC（现代希腊语）
    shift_jis       = 932,      // 日语 (Shift-JIS)
    gb2312          = 936,      // 简体中文 (GB2312)
    ks_c_5601_1987  = 949,      // 朝鲜语
    big5            = 950,      // 繁体中文 (Big5)
    IBM1026         = 1026,     // IBM EBCDIC（土耳其拉丁语 5）
    IBM01047        = 1047,     // IBM 拉丁语 1
    IBM01140        = 1140,     // IBM EBCDIC（美国 - 加拿大 - 欧洲）
    IBM01141        = 1141,     // IBM EBCDIC（德国 - 欧洲）
    IBM01142        = 1142,     // IBM EBCDIC（丹麦 - 挪威 - 欧洲）
    IBM01143        = 1143,     // IBM EBCDIC（芬兰 - 瑞典 - 欧洲）
    IBM01144        = 1144,     // IBM EBCDIC（意大利 - 欧洲）
    IBM01145        = 1145,     // IBM EBCDIC（西班牙 - 欧洲）
    IBM01146        = 1146,     // IBM EBCDIC（英国 - 欧洲）
    IBM01147        = 1147,     // IBM EBCDIC（法国 - 欧洲）
    IBM01148        = 1148,     // IBM EBCDIC（国际 - 欧洲）
    IBM01149        = 1149,     // IBM EBCDIC（冰岛语 - 欧洲）
    utf_16          = 1200,     // Unicode
    UnicodeFFFE     = 1201,     // Unicode (Big-Endian)
    windows_1250    = 1250,     // 中欧字符 (Windows)
    windows_1251    = 1251,     // 西里尔字符 (Windows)
    Windows_1252    = 1252,     // 西欧字符 (Windows)
    windows_1253    = 1253,     // 希腊字符 (Windows)
    windows_1254    = 1254,     // 土耳其字符 (Windows)
    windows_1255    = 1255,     // 希伯来字符 (Windows)
    windows_1256    = 1256,     // 阿拉伯字符 (Windows)
    windows_1257    = 1257,     // 波罗的海字符 (Windows)
    windows_1258    = 1258,     // 越南字符 (Windows)
    Johab           = 1361,     // 朝鲜语 (Johab)
    macintosh       = 10000,    // 西欧字符 (Mac)
    x_mac_japanese  = 10001,    // 日语 (Mac)
    x_mac_chinesetrad   = 10002,// 繁体中文 (Mac)
    x_mac_korean    = 10003,    // 朝鲜语 (Mac)
    x_mac_arabic    = 10004,    // 阿拉伯字符 (Mac)
    x_mac_hebrew    = 10005,    // 希伯来字符 (Mac)
    x_mac_greek     = 10006,    // 希腊字符 (Mac)
    x_mac_cyrillic  = 10007,    // 西里尔字符 (Mac)
    x_mac_chinesesimp   = 10008,// 简体中文 (Mac)
    x_mac_romanian  = 10010,    // 罗马尼亚语 (Mac)
    x_mac_ukrainian = 10017,    // 乌克兰语 (Mac)
    x_mac_thai      = 10021,    // 泰语 (Mac)
    x_mac_ce        = 10029,    // 中欧字符 (Mac)
    x_mac_icelandic = 10079,    // 冰岛语 (Mac)
    x_mac_turkish   = 10081,    // 土耳其字符 (Mac)
    x_mac_croatian  = 10082,    // 克罗地亚语 (Mac)
    x_Chinese_CNS   = 20000,    // 繁体中文 (CNS)
    x_cp20001       = 20001,    // TCA 台湾
    x_Chinese_Eten  = 20002,    // 繁体中文 (Eten)
    x_cp20003       = 20003,    // IBM5550 台湾
    x_cp20004       = 20004,    // TeleText 台湾
    x_cp20005       = 20005,    // Wang 台湾
    x_IA5           = 20105,    // 西欧字符 (IA5)
    x_IA5_German    = 20106,    // 德语 (IA5)
    x_IA5_Swedish   = 20107,    // 瑞典语 (IA5)
    x_IA5_Norwegian = 20108,    // 挪威语 (IA5)
    us_ascii        = 20127,    // US-ASCII
    x_cp20261       = 20261,    // T.61
    x_cp20269       = 20269,    // ISO-6937
    IBM273          = 20273,    // IBM EBCDIC（德国）
    IBM277          = 20277,    // IBM EBCDIC（丹麦 - 挪威）
    IBM278          = 20278,    // IBM EBCDIC（芬兰 - 瑞典）
    IBM280          = 20280,    // IBM EBCDIC（意大利）
    IBM284          = 20284,    // IBM EBCDIC（西班牙）
    IBM285          = 20285,    // IBM EBCDIC（英国）
    IBM290          = 20290,    // IBM EBCDIC（日语片假名）
    IBM297          = 20297,    // IBM EBCDIC（法国）
    IBM420          = 20420,    // IBM EBCDIC（阿拉伯语）
    IBM423          = 20423,    // IBM EBCDIC（希腊语）
    IBM424          = 20424,    // IBM EBCDIC（希伯来语）
    x_EBCDIC_KoreanExtended = 20833,    // IBM EBCDIC（朝鲜语扩展）
    IBM_Thai        = 20838,    // IBM EBCDIC（泰语）
    koi8_r          = 20866,    // 西里尔字符 (KOI8-R)
    IBM871          = 20871,    // IBM EBCDIC（冰岛语）
    IBM880          = 20880,    // IBM EBCDIC（西里尔俄语）
    IBM905          = 20905,    // IBM EBCDIC（土耳其语）
    IBM00924        = 20924,    // IBM 拉丁语 1
    EUC_JP          = 20932,    // 日语（JIS 0208-1990 和 0212-1990）
    x_cp20936       = 20936,    // 简体中文 (GB2312-80)
    x_cp20949       = 20949,    // 朝鲜语 Wansung
    cp1025          = 21025,    // IBM EBCDIC（西里尔塞尔维亚 - 保加利亚语）
    koi8_u          = 21866,    // 西里尔字符 (KOI8-U)
    iso_8859_1      = 28591,    // 西欧字符 (ISO)
    iso_8859_2      = 28592,    // 中欧字符 (ISO)
    iso_8859_3      = 28593,    // 拉丁语 3 (ISO)
    iso_8859_4      = 28594,    // 波罗的海字符 (ISO)
    iso_8859_5      = 28595,    // 西里尔字符 (ISO)
    iso_8859_6      = 28596,    // 阿拉伯字符 (ISO)
    iso_8859_7      = 28597,    // 希腊字符 (ISO)
    iso_8859_8      = 28598,    // 希伯来字符 (ISO-Visual)
    iso_8859_9      = 28599,    // 土耳其字符 (ISO)
    iso_8859_13     = 28603,    // 爱沙尼亚语 (ISO)
    iso_8859_15     = 28605,    // 拉丁语 9 (ISO)
    x_Europa        = 29001,    // 欧罗巴
    iso_8859_8_i    = 38598,    // 希伯来字符 (ISO-Logical)
    iso_2022_jp     = 50220,    // 日语 (JIS)
    csISO2022JP     = 50221,    // 日语（JIS- 允许 1 字节假名）
    iso_2022_jp_2   = 50222,    // 日语（JIS- 允许 1 字节假名 - SO/SI）
    iso_2022_kr     = 50225,    // 朝鲜语 (ISO)
    x_cp50227       = 50227,    // 简体中文 (ISO-2022)
    euc_jp          = 51932,    // 日语 (EUC)
    EUC_CN          = 51936,    // 简体中文 (EUC)
    euc_kr          = 51949,    // 朝鲜语 (EUC)
    hz_gb_2312      = 52936,    // 简体中文 (HZ)
    GB18030         = 54936,    // 简体中文 (GB18030)
    x_iscii_de      = 57002,    // ISCII 梵文
    x_iscii_be      = 57003,    // ISCII 孟加拉语
    x_iscii_ta      = 57004,    // ISCII 泰米尔语
    x_iscii_te      = 57005,    // ISCII 泰卢固语
    x_iscii_as      = 57006,    // ISCII 阿萨姆语
    x_iscii_or      = 57007,    // ISCII 奥里雅语
    x_iscii_ka      = 57008,    // ISCII 卡纳达语
    x_iscii_ma      = 57009,    // ISCII 马拉雅拉姆语
    x_iscii_gu      = 57010,    // ISCII 古吉拉特语
    x_iscii_pa      = 57011,    // ISCII 旁遮普语
    utf_7           = 65000,    // Unicode (UTF-7)
    utf_8           = 65001,    // Unicode (UTF-8)
    utf_32          = 65005,    // Unicode (UTF-32)
    utf_32BE        = 65006,    // 
}E_CHARACTER_ENCODING_COLLECTION;
#endif /*__CHARACTER_ENCODING_H__*/

