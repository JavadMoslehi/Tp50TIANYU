#ifndef WIFI_H
#define WIFI_H

#include <stdint.h>
#include<stdbool.h>

typedef struct {
	char ip[16 + 1];
	unsigned short port;

	char ssid[32];
	char password[64];

	char subnetMask[16 + 1];
	char gateWay[16 + 1];

	char dns1[16 + 1];
	char dns2[16 + 1];
	int encryptedMode;
	int encryptedIndex;
	int dhcpStatus;
	char reseved[30];
} Wifi;


#endif