#ifndef _VOICE_H
#define _VOICE_H

#include "LibVoice.h"

int32_t voice_initialize();
int32_t voice_play(uint8_t index);
int32_t voice_amount(uint8_t* buffer);

#endif