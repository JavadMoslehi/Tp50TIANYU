/*
 * libCharacter.c
 *
 *  Created on: ۲۶ سپتامبر ۲۰۲۳
 *      Author: J.Moslehi
 */
#include "libChar.h"

inline bool char_isBinary(char thisCharacter) {
	switch(thisCharacter) {
	case '0':case '1':
		return true;
	default:
		break;
	}
	return false;
}
inline bool char_isDecimal(char thisCharacter) {
	switch(thisCharacter) {
	case '0':case '1':case '2':
	case '3':case '4':case '5':
	case '6':case '7':case '8':
	case '9':
		return true;
	default:
		break;
	}
	return false;
}
inline bool char_isOctal(char thisCharacter) {
	switch(thisCharacter) {
	case '0':case '1':case '2':
	case '3':case '4':case '5':
	case '6':case '7':
		return true;
	default:
		break;
	}
	return false;
}
inline bool char_isHexaDecimal(char thisCharacter) {
	switch(thisCharacter) {
	case '0':case '1':case '2':
	case '3':case '4':case '5':
	case '6':case '7':case '8':
	case '9':
	case 'A':case 'B':case 'C':
	case 'D':case 'E':case 'F':
	case 'a':case 'b':case 'c':
	case 'd':case 'e':case 'f':
		return true;
	default:
		break;
	}
	return false;
}

inline bool char_isAlphabetic(char thisCharacter) {
	if (('a' <= thisCharacter && thisCharacter <= 'z')
		||
		('A' <= thisCharacter && thisCharacter <= 'Z')) {
		return true;
	}
	return false;
}

