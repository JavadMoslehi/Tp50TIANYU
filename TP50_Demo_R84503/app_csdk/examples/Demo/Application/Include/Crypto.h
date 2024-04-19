#ifndef _CRYPTO_H
#define _CRYPTO_H

#include "LibAlgorithm.h"


//--------------------------------------------------------------------------------------------------------------------------------------------------------------
#define CRYPTO_KEY_SINGLE                   SINGLE_KEY
#define CRYPTO_KEY_DOUBLE                   DOUBLE_KEY
#define CRYPTO_KEY_TRIPLE                   TRIPLE_KEY
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
#define CRYPTO_TYPE_ENCRYPTION              ENCRYPTION
#define CRYPTO_TYPE_DECRYPTION              DECRYPTION
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
#define CRYPTO_MODE_ECB                     MODE_ECB
#define CRYPTO_MODE_CBC                     MODE_CBC
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
#define CRYPTO_DES(keyType, encryptionOrDecryption, cryptoMode)                   (keyType | encryptionOrDecryption | cryptoMode)
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t crypto_doDes(uint8_t vector[], uint8_t vectorLength, uint8_t key[], uint8_t keyLength, uint8_t data[] , uint8_t dataLength, uint8_t mode) ;

#endif