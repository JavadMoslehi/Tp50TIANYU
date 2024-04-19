#ifndef _MERHCANT_H
#define _MERCHANT_H



//-----------------------------------------------------------------------------------------------------------------------------------------------
#include <stdio.h>
#include <string.h>
#include "LibString.h"
#include <stdbool.h>
#include <stdint.h>
//-----------------------------------------------------------------------------------------------------------------------------------------------
#define MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH						15
#define MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH					32
#define MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH				32
#define MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH			18
#define MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH			10
//-----------------------------------------------------------------------------------------------------------------------------------------------
typedef struct Merchant {
	uint8_t id[MERCHANT_MAXIMUM_MERCHANT_ID_LENGTH + 1];
	uint8_t name[MERCHANT_MAXIMUM_MERCHANT_NAME_LENGTH + 1];
	uint8_t address[MERCHANT_MAXIMUM_MERCHANT_ADDRESS_LENGTH + 1];
	uint8_t phoneNumber[MERCHANT_MAXIMUM_MERCHANT_PHONE_NUMBER_LENGTH + 1];
	uint8_t postalCode[MERCHANT_MAXIMUM_MERCHANT_POSTAL_CODE_LENGTH + 1];
} Merchant;
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_reset(Merchant* thisMerchant);
void merchant_resetId(Merchant* thisMerchant);
void merchant_resetName(Merchant* thisMerchant);
void merchant_resetAddress(Merchant* thisMerchant);
void merchant_resetPhoneNumber(Merchant* thisMerchant);
void merchant_resetPostalcode(Merchant* thisMerchant);
//-----------------------------------------------------------------------------------------------------------------------------------------------
void merchant_setId(Merchant* thisMerchant, uint8_t* id);
uint8_t* merchant_getId(Merchant* thisMerchant);
void merchant_setName(Merchant* thisMerchant, uint8_t* name);
uint8_t* merchant_getName(Merchant* thisMerchant);
void merchant_setAddress(Merchant* thisMerchant, uint8_t* address);
uint8_t* merchant_getAddress(Merchant* thisMerchant);
void merchant_setPhoneNumber(Merchant* thisMerchant, uint8_t* phoneNumber);
uint8_t* merchant_getPhoneNumber(Merchant* thisMerchant);
void merchant_setPostalCode(Merchant* thisMerchant, uint8_t* postalCode);
uint8_t* merchant_getPostalCode(Merchant* thisMerchant);
//-----------------------------------------------------------------------------------------------------------------------------------------------
uint8_t* merchant_toString(Merchant* thisMerchant, uint8_t* outputString);
//-----------------------------------------------------------------------------------------------------------------------------------------------


#endif