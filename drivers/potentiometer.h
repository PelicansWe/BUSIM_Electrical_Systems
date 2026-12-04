#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

#include <stdbool.h>
#include <stdint.h>
#include "pico/stdlib.h"

//12 bit adc, 0 to 4095
#define POT_ADC_MAX_RAW 4095u

//pico voltage is 3.3 volts
#define POT_DEFAULT_VREF 3.3f

//total resistance of 10k linear potentiometer
#define POT_NORMAL_OHMS 10000.0f

typedef struct {
    uint gpio_pin;
    uint adc_channel;
    float vref;
    uint samples;
    bool invert;
} pot_t;

//returns false if gpio pin isnt 26 27 or 28
bool pot_init(pot_t *pot, uint gpio_pin, float vref, uint samples, bool invert);

//reads avg'd raw 12 bit adc val
uint pot_read_raw(const pot_t *pot);

//returns position as decimal 0.0 to 1.0
float pot_read_normalized(const pot_t *pot);

///returns voltage at potentiometer wiper in volts
float pot_read_voltage(const pot_t *pot);

//maps position to a range, such as 0.0 to 100.0 for percentage
float pot_read_mapped(const pot_t *pot, float out_min, float out_max);

//estimates resistance in ohms for 10k linear potentiometer
float pot_estimate_ohms(const pot_t *pot);

#endif
