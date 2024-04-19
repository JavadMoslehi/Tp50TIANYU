#ifndef _LED_H
#define _LED_H

#include <LibLed.h>
#include <stdbool.h>
#include <stdint.h>

int32_t led_on(uint8_t number);
int32_t led_off(uint8_t number);
#endif