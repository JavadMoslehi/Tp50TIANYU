#ifndef _LIBINT8_H
#define _LIBINT8_H

#include <stdbool.h>
#include <stdint.h>



uint8_t uint8_t_getHighNibble(const uint8_t* const thisByte) ;
void uint8_t_setHighNibble(uint8_t* const thisByte, uint8_t nibbleByteValue) ;
uint8_t uint8_t_getLowNibble(const uint8_t* const thisByte);
void uint8_t_setLowNibble(uint8_t* const thisByte, uint8_t nibbleByteValue);

#endif