#ifndef _LIBARRAY_H
#define _LIBARRAY_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <stdint.h>
#include <stdbool.h>
#include "Debug.h"

#define ARRAY_LENGTH(inputArray)                ((size_t)(sizeof(inputArray) / sizeof(inputArray[0])))



size_t uint8Array_toHexString(int8_t* outputHexString, size_t outputHexStringTotalCapacity, uint8_t inputArray[], size_t inputArrayLength) ;



#endif