#ifndef _MAGNETICCARDREADER_H
#define _MAGNETICCARDREADER_H


#include "MagneticCard.h"

#include"Debug.h"

int32_t magneticCardReader_open() ;
int32_t magneticCardReader_close() ;
int32_t magneticCardReader_transmit_1(MagneticCard* thisMagneticCard);
 bool magneticCardReader_transmit(MagneticCard* thisMagneticCard, void* inputObject) ;
bool magneticCardReader_isCardPresent(MagneticCard* thisMagneticCard);

#endif