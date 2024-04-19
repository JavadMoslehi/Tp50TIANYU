#ifndef _CARDREADER_H
#define _CARDREADER_H
//===================================================================================================================================
#include "IccReader.h"
#include "MagneticCardReader.h"
#include "PiccReader.h"
#include "Debug.h"
#include "CommandApdu.h"
#include "ResponseApdu.h"
//===================================================================================================================================
typedef bool (*IsCardPresent)(void* object);
typedef int32_t (*CloseReader)(void* object);
typedef int32_t (*OpenReader)(void* object);
typedef bool (*TransmitReader)(void*outputObject, void* inputObject);
//===================================================================================================================================
int32_t cardReader_close(void* object, int64_t objectSize, CloseReader closeReader);
int32_t cardReader_open(void* object, int64_t objectSize, OpenReader openReader);
bool cardReader_isCardPresent(void* object, int64_t objectSize, IsCardPresent isCardPresent);
bool cardReader_transmit(void* outputObject, int64_t outputObjectSize, void* inputObject, int64_t inputObjectSize, TransmitReader transmitReader);
//===================================================================================================================================




#endif