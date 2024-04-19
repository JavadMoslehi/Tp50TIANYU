/*
 * libCharacter.h
 *
 *  Created on: ۲۶ سپتامبر ۲۰۲۳
 *      Author: J.Moslehi
 */

#ifndef INCLUDE_LIBCHAR_H_
#define INCLUDE_LIBCHAR_H_

#include <stdbool.h>

bool char_isBinary(char thisCharacter);
bool char_isDecimal(char thisCharacter);
bool char_isOctal(char thisCharacter);
bool char_isHexaDecimal(char thisCharacter);
bool char_isAlphabetic(char thisCharacter);

#endif /* INCLUDE_LIBCHAR_H_ */
