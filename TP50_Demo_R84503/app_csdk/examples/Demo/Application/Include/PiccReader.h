#ifndef _PICCREADER_H
#define _PICCREADER_H

#include <stdbool.h>
#include <stdint.h>
#include "LibCards.h"
#include "Picc.h"

#include "CommandApdu.h"
#include "ResponseApdu.h"

bool piccReader_isCardPresent();
int32_t piccReader_open();
int32_t piccReader_close();
bool piccReader_transmit(ResponseApdu* responseApdu, CommandApdu* commandApdu);
bool piccReader_detectPicc(uint8_t detectMode, uint8_t*outputCardType, uint8_t*outputCardSerialNumber, uint8_t *cardLogicalChannel, uint8_t *outputCardResponseInformation) ;

#endif