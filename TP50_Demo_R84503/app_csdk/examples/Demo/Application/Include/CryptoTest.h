#ifndef _CRYPTOTEST_H
#define _CRYPTOTEST_H

#include "Debug.h"
#include "Ped.h"
// #include "LibPinpad.h"
#include "Crypto.h"
#include "LibAlgorithm.h"

int16_t MKTest1(int32_t timeout);
int16_t WKTest(int32_t timeout);
int16_t MKTest2(int32_t timeout);
int16_t MacTest(int timeout) ;
void crypto_doDes_test1();
void cryptoTest_ped_masterKey_inject();
void cryptoTest_calculateMacWithoutApi(uint8_t* inputDataHexString, uint8_t* validMacHexString) ;
void cryptoTest_calculateMackWithApi(uint8_t* inputDataHexString, uint8_t* validMacHexString) ;
void cryptoTest_calculatePinBlockWithoutApi();
void cryptoTest_calculatePinBlockWithApi();

#endif