#include "analog_adc.h"
#include "hardware/adc.h"

//makes sure the adc pins (gp26 27 or 28) are being used
static bool valid_adc_pin(uint gpio_pin){
    return (gpio_pin == 26u) || (gpio_pin == 27u) || (gpio_pin == 28u);
}

bool configure_adc(adc_t *adc, uint gpio_pin, float vref, uint samples, bool invert){
    if (adc == NULL){
        return false;
    }

    adc->latest_raw = 0u;

    if (!valid_adc_pin(gpio_pin)){
        return false;
    }

    adc->gpio_pin = gpio_pin;
    
    adc->adc_channel = gpio_pin - 26u; //gpio 26 is adc0, 27 is 1, 28 is 2
   
    //if vref is neg or 0 itll default to 3.3V
    if (vref > 0.0f){
        adc->vref = vref;
    }else{
        adc->vref = ADC_DEFAULT_VREF;
    }

    //avoid dividing by 0
    if(samples == 0u){
        adc->samples = 1u;
    }else{
        adc->samples = samples;
    }
    
    adc->invert = invert; 

    //initialize ADC hardware and configure the gpio pin for analog use, both from hardware header
    adc_init();
    adc_gpio_init(gpio_pin);

    return true;
}

bool update_adc(adc_t *adc){
    if (adc == NULL || !valid_adc_pin(adc->gpio_pin)){
        return false;
    }

    adc_select_input(adc->adc_channel);

    //add sample readings 
    uint sum = 0u;
    for(uint i = 0u; i < adc->samples; i++){
        uint reading = adc_read();
        sum = sum + reading; 
    }

    //get avg reading
    uint avg = (uint)(sum / adc->samples);

    //12 bit ceiling bc of 12 bit adc
    if(avg > ADC_MAX_RAW){
        avg = ADC_MAX_RAW;
    }

    if(adc->invert){
        avg = (uint)(ADC_MAX_RAW - avg);
    }

    //save previous reading before overwriting
    uint previous_raw = adc->latest_raw;
    adc->latest_raw = avg;

    //return true if value has changed
    if(avg != previous_raw){
        return true;
    }else{
        return false;
    }
}

//convert the positon to a decimal btwn 0 and 1
float get_adc(const adc_t *adc){
    if (adc == NULL || !valid_adc_pin(adc->gpio_pin)){
        return 0.0f;
    }
    
    float raw_float = (float)adc->latest_raw;
    float max_float = (float)ADC_MAX_RAW;
    float normalized = raw_float / max_float;
    return normalized;
}



