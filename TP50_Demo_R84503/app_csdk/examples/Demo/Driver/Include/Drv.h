//------------------------------------------------------------------------------------------------------------------------------
// 版权所有 (C)2011, 武汉天喻信息产业股份有限公司
// 文件描述：设备参数
// 其它说明：
// 当前版本：
//------------------------------------------------------------------------------------------------------------------------------

#ifndef __DRV_H__
#define __DRV_H__

#include "LibApi.h"
#include "version.h"


//-----------------------------------------------------------------------------
//宏定义
//-----------------------------------------------------------------------------
// 设备PN
#define DEV_PN                      "TP50"
// APP版本(SVN版本)
#define INFO_DEV_SVER_MAIN          "V1.xx.xx"
#undef  INFO_DEV_SVER_MAIN
#define INFO_DEV_SVER_MAIN          "V1.00.00"

#define INFO_DEV_SVER               INFO_DEV_SVER_MAIN"."SVN_VER
#define APP_VERSION                 INFO_DEV_SVER//"APP_V01_20220402"//软件版本号

// 设备外设配置
#define HW_GPRS                     1   // 1有gprs，0无gprs
#define HW_TPH                      1   // 1有打印机，0无打印机
#define HW_WIFI                     1   // 1有wifi模块，0无wifi模

// 服务器参数
#define HOST1_IP                    "120.55.38.45"
#define HOST1_PORT                  "29998"

#define HOST2_IP                    "120.55.38.45"
#define HOST2_PORT                  "29998"

//POSP服务域名+端口 （主+备）
#define NET_NAME_POSP               "support.whty.com.cn"
#define NET_NAME_POSP_PORT          "29998"

#define NET_NAME_POSP_2             "support.whty.com.cn"
#define NET_NAME_POSP_PORT_2        "29998"

// TMS服务器参数
#define TMS_HOST1_IP                "101.37.30.113"
#define TMS_HOST1_PORT              "9999"

#define TMS_HOST2_IP                "101.37.30.113"
#define TMS_HOST2_PORT              "9999"

// TMS服务域名+端口 （主+备）
#define TMS_NET_NAME_POSP           "open.whtyglobal.com"
#define TMS_NET_NAME_POSP_PORT      "9999"

#define TMS_NET_NAME_POSP_2         "app.whty.com.cn"
#define TMS_NET_NAME_POSP_PORT_2    "9999"

//TMS 模块升级的服务器参数
#define TMS_MODULE_DOMAIN_1         "open.whtyglobal.com"
#define TMS_MODULE_DOMAIN_PORT_1    "9999"

// NTP 服务器默认
#define NTP_SERVER_DOMAIN           "time.windows.com"

#endif

