/**
 * Vbatt measurement
 */

#pragma once
#include "hardware/adc.h"
#include <math.h>
#include <algorithm>

class VBatt {
private:
    const int update_period_ms = 2;
    const float adc_filter_hz = 0.5;
    const float adc_filter = adc_filter_hz * 6.28 * update_period_ms / 1000.0;

    absolute_time_t update_timeout;
    int pin;
    float volts = 0;

    void adc_service() {
        adc_select_input(pin - 26);
        // batt---[10k]---[2k2]---gnd
        //              |
        //             pin
        float temp = adc_read() * 3.3 / 4096.0 * 2.2 / 12.2;
        volts += (temp - volts) * adc_filter;
    }
public:
    VBatt(int p): pin(p) {
        adc_init();
        adc_gpio_init(pin);
    }
    bool service() {
        if(!time_reached(update_timeout)) return false;
        update_timeout = make_timeout_time_ms(update_period_ms);
        adc_service();
        return true;
    }
    float get() {
        return volts;
    }
};

