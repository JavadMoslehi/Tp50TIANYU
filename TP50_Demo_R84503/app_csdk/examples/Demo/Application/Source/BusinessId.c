#include "BusinessId.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_resetTerminalId(BusinessId* thisBusinessId) {
	memset(thisBusinessId->terminalId, 0, sizeof(thisBusinessId->terminalId));
}
void businessId_resetMerchantId(BusinessId* thisBusinessId) {
	merchant_resetId(&thisBusinessId->merchant);
}
void businessId_resetMerchantName(BusinessId* thisBusinessId) {
	merchant_resetName(&thisBusinessId->merchant);
}
void businessId_resetMerchantAddress(BusinessId* thisBusinessId) {
	merchant_resetAddress(&thisBusinessId->merchant);
}
void businessId_resetMerchantPhoneNumber(BusinessId* thisBusinessId) {
	merchant_resetPhoneNumber(&thisBusinessId->merchant);
}
void businessId_resetMerchantPostalCode(BusinessId* thisBusinessId) {
	merchant_resetPostalcode(&thisBusinessId->merchant);
}
void businessId_reset(BusinessId* thisBusinessId) {
	businessId_resetTerminalId(thisBusinessId);
	businessId_resetMerchantId(thisBusinessId);
	businessId_resetMerchantName(thisBusinessId);
	businessId_resetMerchantAddress(thisBusinessId);
	businessId_resetMerchantPhoneNumber(thisBusinessId);
	businessId_resetMerchantPostalCode(thisBusinessId);
}
void businessIdArray_reset(BusinessId businessId[], int32_t businessIdLength) {
	int i;
	for (i = 0; i < businessIdLength; i++) {
		businessId_reset(&businessId[i]);
	}
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
void businessId_setTerminalId(BusinessId* thisBusinessId, uint8_t* terminalId) {
	if (!thisBusinessId)
		return;
	if (!string_hasContent(terminalId))
		return;
	strncpy(thisBusinessId->terminalId, terminalId, sizeof(thisBusinessId->terminalId) - 1);
}
uint8_t* businessId_getTerminalId(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return thisBusinessId->terminalId;
}
void businessId_setMerchantId(BusinessId* thisBusinessId, uint8_t* merchantId) {
	if (!thisBusinessId)
		return;
	 merchant_setId(&thisBusinessId->merchant, merchantId);
}
uint8_t* businessId_getMerchantId(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return merchant_getId(&thisBusinessId->merchant);
}

void businessId_setMerchantName(BusinessId* thisBusinessId, uint8_t* merchantName) {
	if (!thisBusinessId)
		return;
	merchant_setName(&thisBusinessId->merchant,merchantName);
}
uint8_t* businessId_getMerchantName(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return merchant_getName(&thisBusinessId->merchant);
}

void businessId_setMerchantAddress(BusinessId* thisBusinessId, uint8_t* merchantAddress) {
	if (!thisBusinessId)
		return;
	merchant_setAddress(&thisBusinessId->merchant, merchantAddress);
}
uint8_t* businessId_getMerchantAddress(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return merchant_getAddress(&thisBusinessId->merchant);
}

void businessId_setMerchantPhoneNumber(BusinessId* thisBusinessId, uint8_t* merchantPhoneNumber) {
	if (!thisBusinessId)
		return;
	 merchant_setPhoneNumber(&thisBusinessId->merchant,merchantPhoneNumber);
}
uint8_t* businessId_getMerchantPhoneNumber(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return merchant_getPhoneNumber(&thisBusinessId->merchant);
}

void businessId_setMerchantPostalCode(BusinessId* thisBusinessId, uint8_t* merchantPostalCode) {
	if (!thisBusinessId)
		return;
	 merchant_setPostalCode(&thisBusinessId->merchant,merchantPostalCode);
}
uint8_t* businessId_getMerchantPostalCode(BusinessId* thisBusinessId) {
	if (!thisBusinessId)
		return(uint8_t*)NULL;
	return merchant_getPostalCode(&thisBusinessId->merchant);
}
//-----------------------------------------------------------------------------------------------------------------------------------------------
uint8_t* businessId_toString(BusinessId* thisBusinessId, uint8_t* outputString) {
	sprintf(outputString,
		"BusinessId[[terminalId: %s], [Merchant[[id: %s], [name: %s], [address: %s], [phoneNumber: %s], [postalCode: %s]]]]",
		businessId_getTerminalId(thisBusinessId),
		businessId_getMerchantId(thisBusinessId),
		businessId_getMerchantName(thisBusinessId),
		businessId_getMerchantAddress(thisBusinessId),
		businessId_getMerchantPhoneNumber(thisBusinessId),
		businessId_getMerchantPostalCode(thisBusinessId));
	return outputString;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------

