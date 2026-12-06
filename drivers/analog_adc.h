#ifndef ANALOG_ADC_H
#define ANALOG_ADC_H

#include <stdbool.h>
#include <stdint.h>
#include "pico/stdlib.h"

//12 bit adc, 0 to 4095
#define ADC_MAX_RAW 4095u

//pico voltage is 3.3 volts
#define ADC_DEFAULT_VREF 3.3f


typedef struct {
    uint gpio_pin;
    uint adc_channel;
    float vref;
    uint samples;
    bool invert;
    uint latest_raw;
} adc_t;

//configures an analog input pin (26 27 or 28), returns true on success or false if the pointer or pin is invalid
bool configure_adc(adc_t *adc, uint gpio_pin, float vref, uint samples, bool invert);

//updates latest_raw and returns true if reading changed
bool update_adc(adc_t *adc);

//returns the most recent stored reading normalized as a float from 0.0 to 1.0
float get_adc(const adc_t *adc);

#endif
