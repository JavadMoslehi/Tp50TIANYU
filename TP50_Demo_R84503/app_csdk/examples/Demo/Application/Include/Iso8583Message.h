#ifndef _ISO_8583_MESSAGE_H_
#define _ISO_8583_MESSAGE_H_
//==================================================================================================
#include <string.h>
// #include "../Inc/Common.h"
// #include <posapi.h>
// #include "../Inc/Customer.h"
#include <stdbool.h>
#include <stdint.h>

#include "SimpleTlv.h"
#include "Security.h"
#include "Transaction.h"
#include "DateTime.h"
#include "LibString.h"
#include "TerminalConfig.h"
#include "DES.h"
#include "TripleDes.h"
#include "Ped.h"
#include "Crypto.h"
#include "MessageBox.h"
#include "TagCurrencyTypeAmount.h"

//==================================================================================================
#define ISO_8583_MAXIMUM_BUFFER_LENGTH    (DEBUG_BUFFER_LENGTH / 2)
//==================================================================================================


//==================================================================================================
typedef unsigned char uint8;
typedef unsigned char byte;   //< 0x00..0xFF
typedef unsigned short word;  //< 0x0000..0xFFFF*
typedef unsigned long card;
//==================================================================================================






/** \weakgroup SYSBUF Safe buffer structure
 * This structure is used to fill a memory in a safe manner.
 * The memory buffer is reserved before calling the constructor bufInit() function.
 * When filling this memory space a checking is performed whether there is enough space available
 * The structure members should be never accessed directly (treated like private class members).
 * A set of functions are provided to perform the operations on a buffer
 *
 *The parameter convention in the functions below:
 * - buf: pointer to Iso8583Message structure to perform an operation
 * - dat: pointer to data to be copied inside the buffer
 * - len: length of the data to be copied; two values have special meaning:
 *   - len==-1 means: strlen(dat) bytes will be copied
 *   - len==0 means: same as -1 and one more byte set by zero
 *   - pos moved by strlen(dat) bytes in both cases
 * - num: number of bytes to be set (starting from the pos offset)
 *
 * The negative return value means an error (not enough space)
 * otherwise, the current buffer position is returned
 * \test tcab0009.c
 * @{
 */
// buffer descriptor
typedef struct {
    uint8_t* data;  // buffer containing the data
    uint16_t currentDataLength;
    uint16_t totalCapacity;
} Iso8583Message;
//===================================================================================================================================================================================
int bin2hex(char* hex, const unsigned char* bin, int len);
int hex2bin(unsigned char* bin, const char* hex, int len);
void iso8583Message_reset(Iso8583Message* thisIso8583Message);
Iso8583Message* iso8583Message_iso8583Message(Iso8583Message* thisIso8583Message, uint8_t inputArray[], uint16_t inputArrayLength);
uint8_t* iso8583Message_toHexString(Iso8583Message* thisIso8583Message, uint8_t* outputHexString, size_t outputHexStringTotalCapacity);
//===================================================================================================================================================================================
void iso8583Message_packLengthIntoSendingBuffer(Iso8583Message* thisIso8583Message, uint8_t outputSendingBuffer[], uint16_t outputSendingBufferLength);;
void iso8583Message_unpackLengthFromRecievingBuffer(Iso8583Message* thisIso8583Message, uint8_t inputRecievingBuffer[], uint16_t inputRecievingBufferLength);
//===================================================================================================================================================================================
int iso8583Message_pack(Iso8583Message* iso8583Message, Transaction* transaction);
uint16_t iso8583Message_packTransactionToUint8Array(Transaction* thisTransaction, uint8_t outputByteArray[], uint16_t outputByteArrayTotalLength);

void calcualteMacData(unsigned char* _ResultMac, unsigned char* _Data, int _DataLen, unsigned char* _Key);



//check two below functions to ensure iso8583Message source file is true
int32_t iso8583Message_unpack(uint8_t thisByteArray[], uint16_t thisByteArrayLength, Transaction* outputTransaction) ;
int32_t iso8583Message_unpackUint8ArrayToTransaction(uint8_t thisByteArray[], uint16_t thisByteArrayTotalLength, Transaction* outputTransaction) ;


#endif


