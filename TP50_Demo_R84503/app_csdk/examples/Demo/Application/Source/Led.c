#include "Led.h"

int32_t led_on(uint8_t number) {
    int32_t result = -2;
    switch (number) {
        case 1:
        case 2:
        case 3:
        case 4:
            result = Lib_LedControl(number, true);
            break;
        default:
            break;
    }
    return result;
}
int32_t led_off(uint8_t number) {
    int32_t result = -2;
    switch (number) {
        case 1:
        case 2:
        case 3:
        case 4:
            result = Lib_LedControl(number, false);
            break;
        default:
            break;
    }
    return result;
}