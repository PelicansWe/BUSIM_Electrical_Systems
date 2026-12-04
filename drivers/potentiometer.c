#include "potentiometer.h"
#include "hardware/adc.h"

//makes sure the adc pins (gp26 27 or 28) are being used
static bool valid_adc_pin(uint gpio_pin){
    return (gpio_pin == 26u) || (gpio_pin == 27u) || (gpio_pin == 28u);
}

bool pot_init(pot_t *pot, uint gpio_pin, float vref, uint samples, bool invert){
    if (pot == NULL || !valid_adc_pin(gpio_pin)){
        return false;
    }

    pot->gpio_pin = gpio_pin;
    pot->adc_channel = gpio_pin - 26u; //gpio 26 is adc0, 27 is 1, 28 is 2
   
    //if vref is neg or 0 itll default to 3.3V
    if (vref > 0.0f){
        pot->vref = vref;
    }else{
        pot->vref = POT_DEFAULT_VREF;
    }

    //avoid dividing by 0
    if(samples == 0u){
        pot->samples = 1u;
    }else{
        pot_samples = samples;
    }
    
    pot->invert = invert; 

    adc_init();
    adc_gpio_init(gpio_pin);

    return true;

}

uint pot_read_raw(const pot_t *pot){
    if (pot == NULL || !valid_adc_pin(pot->gpio_pin)){
        return 0u;
    }

    adc_select_input(pot->adc_channel);

    //add sample readings 
    uint sum = 0u;
    for(uint i = 0u; i < pot->samples; i++){
        uint reading = adc_read();
        sum = sum + reading; 
    }

    //get avg reading
    uint avg = (uint)(sum / pot->samples);

    //12 bit ceiling bc of 12 bit adc
    if(average > POT_MAX_ADC_VALUE){
        average = POT_MAX_ADC_VALUE;
    }

    if(pot->invert){
        avg = (uint)(POT_MAX_ADC_VALUE - avg);
    }

    return avg;
}

//convert the positon to a decimal btwn 0 and 1
float pot_read_normalized(const pot_t *pot){
    uint raw = pot_read_raw(pot);
    float raw_float = (float)raw;
    float max_float = (float)POT_ADC_MAX_RAW;
    float normalized = raw_float / max_float;
    return normalized;
}

//voltage at potentiometer 
float pot_read_voltage(const pot_t *pot){
    if (pot == NULL) {
        return 0.0f;
    }
    float normalized = pot_read_normalized(pot);
    float voltage = normalized * pot->vref;
    return voltage;
}

//maps the position to a chosen range, good for things like percentage
float pot_read_mapped(const pot_t *pot, float out_min, float out_max) {
    float normalized = pot_read_normalized(pot);
    float span = out_max - out_min;
    float mapped = out_min + (normalized * span);
    return mapped;
}

//estimates resistance
float pot_estimate_ohms(const pot_t *pot) {
    float normalized = pot_read_normalized(pot);
    float ohms = normalized * POT_NOMINAL_OHMS;
    return ohms;
}
