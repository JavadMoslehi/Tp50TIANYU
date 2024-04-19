#include "MagneticCard.h"

MagneticCard* const magneticCard_reset(MagneticCard* const thisMagneticCard) {
    thisMagneticCard ? memset(thisMagneticCard, 0, sizeof(MagneticCard)) : NULL;
    return thisMagneticCard;
}
void magneticCard_setTrack1(MagneticCard* const thisMagneticCard, const uint8_t* const track1) {
    (thisMagneticCard && string_hasContent(track1))
        ? (
              memset(thisMagneticCard->track1, 0, sizeof(thisMagneticCard->track1)),
              strncpy(thisMagneticCard->track1, track1, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisMagneticCard->track1, track1)))
        : NULL;
}
const uint8_t* const magneticCard_getTrack1(const MagneticCard* const thisMagneticCard) {
    return thisMagneticCard
               ? thisMagneticCard->track1
               : NULL;
}

void magneticCard_setTrack2(MagneticCard* const thisMagneticCard, const uint8_t* const track2) {
    (thisMagneticCard && string_hasContent(track2))
        ? (
              memset(thisMagneticCard->track2, 0, sizeof(thisMagneticCard->track2)),
              strncpy(thisMagneticCard->track2, track2, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisMagneticCard->track2, track2)))
        : NULL;
}
const uint8_t* const magneticCard_getTrack2(const MagneticCard* const thisMagneticCard) {
    return thisMagneticCard
               ? thisMagneticCard->track2
               : NULL;
}

void magneticCard_setTrack3(MagneticCard* const thisMagneticCard, const uint8_t* const track3) {
    (thisMagneticCard && string_hasContent(track3))
        ? (
              memset(thisMagneticCard->track3, 0, sizeof(thisMagneticCard->track3)),
              strncpy(thisMagneticCard->track3, track3, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisMagneticCard->track3, track3)))
        : NULL;
}
const uint8_t* const magneticCard_getTrack3(const MagneticCard* const thisMagneticCard) {
    return thisMagneticCard
               ? thisMagneticCard->track3
               : NULL;
}

MagneticCard* const magneticCard_magneticCard(MagneticCard* const thisMagneticCard, const uint8_t* const track1, const uint8_t* const track2, const uint8_t* const track3) {
    return thisMagneticCard
               ? (
                     magneticCard_reset(thisMagneticCard),
                     magneticCard_setTrack1(thisMagneticCard, track1),
                     magneticCard_setTrack2(thisMagneticCard, track2),
                     magneticCard_setTrack3(thisMagneticCard, track3),
                     thisMagneticCard )
               : (
                     NULL);
}

uint8_t* magneticCard_getCardNumber(uint8_t* outputCardNumbr, size_t outputCardNumbrTotalCapacity, uint8_t* inputTrack2, uint8_t separatorCharacter) {
    if (!outputCardNumbr) return NULL;
    if ((int64_t)outputCardNumbrTotalCapacity < 0) return outputCardNumbr;
    if (string_isEmpty(inputTrack2)) return outputCardNumbr;
    if (separatorCharacter == '\0') return outputCardNumbr;

    separatorCharacter = (separatorCharacter != '=') ? separatorCharacter : '=';
    int32_t nEqIndex;
    uint8_t* lpEq = strchr(inputTrack2, 'D');
    if (lpEq) {
        nEqIndex = lpEq - inputTrack2;
    } else {
        nEqIndex = 19;
    }
    strncpy(outputCardNumbr, inputTrack2, nEqIndex);
    outputCardNumbr[nEqIndex] = '\0';
     return outputCardNumbr;
}