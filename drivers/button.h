#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>
#include "pico/stdlib.h"

// How long (ms) a new reading must stay the same before it is accepted.
#define BUTTON_DEBOUNCE_MS 20

// Set up a pin as a debounced, pulled-up button input.
// Call once before using the other button functions.
void configure_button(uint pin);

// Sample the button and run the debounce filter. Call this every pass
// through the main loop. Returns true only on the call where the filtered
// state changes (released->pressed or pressed->released), false otherwise.
bool update_button_state(uint pin);

// Returns the filtered state: true if pressed, false if released.
bool get_button(uint pin);

// Toggle mode: each press flips a latched on/off state, like a push-on /
// push-off switch. Call this every pass through the main loop INSTEAD of
// update_button_state() for the same pin (it calls it internally, so using
// both would make one of them miss events). Returns true on the call where
// the on/off state flipped, false otherwise.
bool update_button_toggle(uint pin);

// Returns the latched on/off state: true = on, false = off.
// Starts off after configure_button(). Only changes via update_button_toggle().
bool get_button_state(uint pin);

#endif // BUTTON_H
