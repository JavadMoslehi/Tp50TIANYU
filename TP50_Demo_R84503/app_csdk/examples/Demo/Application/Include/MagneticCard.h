#ifndef _MAGNETICCARD_H
#define _MAGNETICCARD_H

#include <stdbool.h>
#include <stdint.h>

#include "Card.h"
#include "LibCards.h"
#include "LibString.h"
#include "Timer.h"

#define MAGNETIC_CARD_TRACK_1_LENGTH 79
#define MAGNETIC_CARD_TRACK_2_LENGTH 40
#define MAGNETIC_CARD_TRACK_3_LENGTH 107

typedef struct {
    uint8_t track1[MAGNETIC_CARD_TRACK_1_LENGTH + 1];
    uint8_t track2[MAGNETIC_CARD_TRACK_2_LENGTH + 1];
    uint8_t track3[MAGNETIC_CARD_TRACK_3_LENGTH + 1];
} MagneticCard;

MagneticCard* const magneticCard_reset(MagneticCard* const thisMagneticCard);
void magneticCard_setTrack1(MagneticCard* const thisMagneticCard, const uint8_t* const track1);
const uint8_t* const magneticCard_getTrack1(const MagneticCard* const thisMagneticCard);
void magneticCard_setTrack2(MagneticCard* const thisMagneticCard, const uint8_t* const track2);
const uint8_t* const magneticCard_getTrack2(const MagneticCard* const thisMagneticCard);
void magneticCard_setTrack3(MagneticCard* const thisMagneticCard, const uint8_t* const track3);
const uint8_t* const magneticCard_getTrack3(const MagneticCard* const thisMagneticCard);
uint8_t* magneticCard_getCardNumber(uint8_t* outputCardNumbr, size_t outputCardNumbrTotalCapacity, uint8_t* inputTrack2, uint8_t separatorCharacter);

#endif