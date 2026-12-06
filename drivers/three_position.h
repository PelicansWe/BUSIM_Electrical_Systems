// Three Position Switch
// Common (middle) pin connects to 3.3V pin on Pico
// Outer pin A connects to GPIO pin with configured pull-down resistor
// Outer pin B connects to GPIO pin with configured pull-down resistor

#ifndef THREE_POSITION_H
#define THREE_POSITION_H

#define THREE_POSITION_A 0
#define THREE_POSITION_MIDDLE 1
#define THREE_POSITION_B 2

#include "pico/stdlib.h"

void configure_three_position(uint pin);

int read_three_position(uint pin);

bool update_three_position(uint pin);

#endif