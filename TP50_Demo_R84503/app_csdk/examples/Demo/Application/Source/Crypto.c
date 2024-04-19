#include "Crypto.h"

uint8_t crypto_doDes(uint8_t vector[], uint8_t vectorLength, uint8_t key[], uint8_t keyLength, uint8_t data[] , uint8_t dataLength, uint8_t mode) {
    return Lib_AlgDes(vector, key, data, dataLength, mode);
}