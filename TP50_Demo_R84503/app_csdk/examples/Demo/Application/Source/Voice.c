#include "Voice.h"



int32_t voice_initialize() {
    return Lib_VoiceInit();
}
int32_t voice_play(uint8_t index) {
    return Lib_VoicePlay(index);
}
int32_t voice_amount(uint8_t* buffer) {
    return Lib_VoiceAmount(buffer);
}