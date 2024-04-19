#include "libInt8.h"

uint8_t uint8_t_getHighNibble(const uint8_t* const thisByte) {
    // return (thisByte) ? ((*thisByte) / 16) : 0xFF;
    return (thisByte) ? ((*thisByte & 0xF0) >> 4) : (0);
}
void uint8_t_setHighNibble(uint8_t* const thisByte, uint8_t nibbleByteValue) {
    //(thisByte) ? (*thisByte = (uint8_t)(nibbleByteValue << 4)) : (0);
    (thisByte) ? (*thisByte = (*thisByte & 0x0F) | (nibbleByteValue << 4)) : (0);
}
uint8_t uint8_t_getLowNibble(const uint8_t* const thisByte) {
    // return (thisByte) ? ((*thisByte) % 16) : 0xFF;
    return (thisByte) ? (*thisByte & 0x0F) : (0);
}
void uint8_t_setLowNibble(uint8_t* const thisByte, uint8_t nibbleByteValue) {
    //(thisByte) ? (*thisByte |= nibbleByteValue) : (0)
    (thisByte) ? (*thisByte = (*thisByte & 0xF0) | (nibbleByteValue & 0x0F)) : (0);
}