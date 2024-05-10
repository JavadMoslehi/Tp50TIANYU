#ifndef _KEYBOARD_H
#define _KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>

#include "Debug.h"
#include "Key.h"
#include "LibSysapi.h"
#include "Timer.h"
#include "ResponseApdu.h"
#include "CommandApdu.h"
#include "MagneticCardReader.h"
#include "EventManagement.h"

#define KEBOARD_RETURN_OK KB_RETURN_OK
#define KEBOARD_RETURN_TIEMOUT KB_RETURN_TIMEOUT
#define KEBOARD_RETURN_CANCEL KB_RETURN_CANCEL
#define KEBOARD_RETURN_ERROR KB_RETURN_ERR

#define KEBOARD_KEY_0 KB_DIGIT_ZERO
#define KEBOARD_KEY_1 KB_DIGIT_ONE
#define KEBOARD_KEY_2 KB_DIGIT_TWO
#define KEBOARD_KEY_3 KB_DIGIT_THREE
#define KEBOARD_KEY_4 KB_DIGIT_FOUR
#define KEBOARD_KEY_5 KB_DIGIT_FIVE
#define KEBOARD_KEY_6 KB_DIGIT_SIX
#define KEBOARD_KEY_7 KB_DIGIT_SEVEN
#define KEBOARD_KEY_8 KB_DIGIT_EIGHT
#define KEBOARD_KEY_9 KB_DIGIT_NINE

#define KEBOARD_KEY_UP KB_UP
#define KEBOARD_KEY_DOWN KB_DOWN
#define KEBOARD_KEY_MENU KB_MENU
#define KEBOARD_KEY_FUN KB_FUN
#define KEBOARD_KEY_CLEAR KB_CLEAR
#define KEBOARD_KEY_ENTER KB_ENTER
#define KEBOARD_KEY_CANCEL KB_CANCEL
#define KEBOARD_KEY_ZM KB_ZM
#define KEBOARD_KEY_OFF KB_POWER_OFF
#define KEBOARD_KEY_POWER_AND_ENTER KB_POWER_AND_ENTER

#define KEBOARD_KEY_TIMEOUT_SIGNAL KB_TIMEOUT_SIGNAL
#define KEBOARD_KEY_NULL KB_NULL


#define KEYBOARD_KEY_NULL_BUT_CARD_SWIPING_IS_TRUE      0xFD

uint8_t keyboard_getKey();
int16_t keyboard_getKeyWithTimeout(uint8_t *outputKeyPressed, int32_t timeout);
int16_t keyboard_waitForPressingKey(int timeout);
bool keyboard_getConfigm(int32_t timeout) ;



#endif