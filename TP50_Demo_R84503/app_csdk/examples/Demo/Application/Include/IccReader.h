#ifndef _ICCREADER_H
#define _ICCREADER_H


#include "LibCards.h"
#include"Icc.h"
#include<stdbool.h>
#include<stdint.h>
#include"Debug.h"

int32_t iccReader_open(uint8_t slot);
int32_t iccReader_close(uint8_t slot) ;
bool iccReader_isCardPresent(uint8_t slot);

#endif