#ifndef _EVENTMANAGEMENT_H
#define _EVENTMANAGEMENT_H

#include <stdbool.h>
#include <stdint.h>

#include "CommandApdu.h"
#include "MagneticCardReader.h"
#include "Menu.h"
#include "ResponseApdu.h"

//=====================================================================================================================================================
uint8_t* eventManagement_magneticCard_resetTrack2();
void eventManagement_magneticCard_setTrack2(uint8_t* inputMangneticCardTrack2);
uint8_t* eventManagement_magneticCard_getTrack2();
//=====================================================================================================================================================
int16_t eventManagement_detectKeyPressed(uint8_t* outputObject, size_t outputObjectLength, void* inputObject, size_t inputObjectLength, int32_t timeout);
//=====================================================================================================================================================
int16_t eventManagement_detectSwipingMagneticCard(uint8_t* outputObject, size_t outputObjectLength, void* inputObject, size_t inputObjectLength, int32_t timeout) ;
//=====================================================================================================================================================
#endif
