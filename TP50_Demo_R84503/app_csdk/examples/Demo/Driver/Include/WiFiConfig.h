//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：WifiConfig.h
// 其它说明：实现WiFi相关功能
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __WIFI_CONFIG_H
#define __WIFI_CONFIG_H

//-----------------------------------------------------------------------------
//宏定义
//-----------------------------------------------------------------------------

#define uiWiFiConnet			    8
#define uiWiFiDisConnet			    9
#define uiWiFiConneting       	    10

#define WIFI_PWD_MAX_LEN	        (32)        // PWD最大长度
#define WIFI_SSID_MAX_LEN	        (32)        // SSID最大长度
#define WIFI_SET_NET_TIMEOUT	    (1000*60)   // WIFI连接AP超时时间
#define WIFI_INPUT_TIMEOUT		    (1000*60)   // WIFI设置输入超时时间
#define WIFI_NET_LIST_MAX_SIZE	    (40)        // WIFI AP列表的最大数量
#define DISP_NET_NUMS               (5)//(3)// 显示WIFI列表时一页的最大行数
#define SSID_MAX_LEN		        (14)        // 一行显示的SSID的最大字符数
#define WIFI_APINFO_LENGTH_POS      (0)         // WIFI AP列表信息长度偏移量
#define WIFI_APINFO_ENC_POS         (1)         // WIFI AP列表信息加密方式偏移量
#define WIFI_APINFO_RSSI_POS        (2)         // WIFI AP列表信息信号强度偏移量
#define WIFI_APINFO_SSID_POS        (3)         // WIFI AP列表信息SSID偏移量

#define QRCODE_WIFI_INFO_STR_A		"WIFI"
#define QRCODE_WIFI_INFO_STR_B		"P:"
#define QRCODE_WIFI_INFO_STR_C		"S:"
#define QRCODE_WIFI_INFO_STR_D		";"



//动态ip时默认的dns
#define WIFI_DNS1_DEF		"114.114.114.114"
#define WIFI_DNS2_DEF		"223.5.5.5"


typedef enum
{
    AUTO_CONN_DIS = 0,
    AUTO_CONN_EN = 1,
}WIFI_AUTO_CONN_YTPE;


//wifi配置信息
typedef struct
{
	unsigned char SsidName[34];      // SSID名称
	unsigned char PassWordBuf[64];   // SSID密码
	unsigned char SsidMacAdd[18];    // SSID MAC地址, ASCII码

	unsigned char StaticIpFlag;       // 是否开启静态IP标记
	unsigned char LocalIpAdd[16];     // 本地IP地址
	unsigned char LocalGateway[16];   // 本地网关
	unsigned char LocalSubnetMask[16];// 本地子网掩码
	unsigned char DNS1[16];
	unsigned char DNS2[16];
	unsigned char MacAdd[18];         // 本地MAC地址

	unsigned char Rev[64];			//预留64个字节，避免以后修改后，影响老的子应用
} WIFI_NET_INFO;


//-----------------------------------------------------------------------------
//函数申明
//-----------------------------------------------------------------------------

short UINetCfgMenu(int iTimeout);
short UIWifiNetList(int iTimeout);


#endif

