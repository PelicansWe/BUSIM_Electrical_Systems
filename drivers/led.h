#ifndef button_h
#define button_h

#include "pico/stdlib.h"

void setup_input_button(int pin);
bool update_button_state(int pin, Input *input);
void configure_button();
void turn_on_button();
void turn_off_button();



#endif // button.h
