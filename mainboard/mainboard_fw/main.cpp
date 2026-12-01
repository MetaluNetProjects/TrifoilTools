/**
 * Mainboard firmware
 */

#include "fraise.hpp"
#include "fraise_bus.hpp"
#include "ilotopont3.hpp"
#include "lamp.hpp"
#include "barrette.hpp"
#include "control_logic.hpp"
#include "vbatt.hpp"
#include "pico/stdlib.h"
#include "settings_partition.hpp"

#ifdef PICO_DEFAULT_LED_PIN
const uint LED_PIN = PICO_DEFAULT_LED_PIN;
#endif
int ledPeriod = 250;

const uint PIN_MOT_AL = 0;
const uint PIN_MOT_AH = 1;
const uint PIN_MOT_BL = 2;
const uint PIN_MOT_BH = 3;
const uint PIN_LAMP1 = 4;
const uint PIN_LAMP2 = 5;
const uint PIN_LAMP3 = 6;
const uint PIN_LAMP4 = 7;
const uint PIN_MOT_TEMP = 26;
const uint PIN_MOT_CURRENT = 27;
const uint PIN_VBATT = 28;

Ilotopont3 motor(PIN_MOT_AL, PIN_MOT_AH, PIN_MOT_BL, PIN_MOT_BH, PIN_MOT_TEMP, PIN_MOT_CURRENT);

const int LAMPS_COUNT = 4;
Lamp lamps[LAMPS_COUNT]{PIN_LAMP1, PIN_LAMP2, PIN_LAMP3, PIN_LAMP4};

const int barrette_nb_pixels = 36;
Barrette<barrette_nb_pixels> barrette(10);

using Logic = TrifoilLogic<barrette_nb_pixels, LAMPS_COUNT>;

extern const char __settings_start__;
const char *setting_partition_start = &__settings_start__;
SettingsPartition<Logic::settings_slot_size> trifoil_settings(setting_partition_start);

Logic controller(barrette, motor, lamps, trifoil_settings);

VBatt vbatt(PIN_VBATT);

void setup() {
    motor.set_deadtime_ns(400);
    adc_gpio_init(PIN_VBATT);
}

void loop(){

#ifdef PICO_DEFAULT_LED_PIN
    static absolute_time_t nextLed;
    static bool led = false;
    if(time_reached(nextLed)) {
        gpio_put(LED_PIN, led = !led);
        nextLed = make_timeout_time_ms(ledPeriod);
    }
#endif
    if(vbatt.service()) {
        controller.set_vbatt(vbatt.get());
    }
    controller.service();
    motor.service();
    barrette.service();
}

bool decode_uint8(const char *& data, uint8_t &len, uint8_t &res) {
    if(len < 2) return false;
    res = gethexbyte(data);
    len -= 2; data += 2;
    return true;
}

void fraise_receivechars(const char *data, uint8_t len){
    char command = data[0];
    len -= 1; data += 1;
    switch(command) {
    case 'E': // Echo
        fraise_printf("E%s\n", data);
        break;
    case 'B': // barrette
        {
            uint8_t id;
            if(!decode_uint8(data, len, id)) return;
            if(barrette.get_id() == id) {
                barrette.receivechars(data, len);
            }
        }
        break;
    case 'M': // Motor
        motor.receivechars(data, len);
        break;
    case 'L': // Logic
        controller.receivechars(data, len);
        break;
    case 'h': // query barrette Hall
        barrette.query_halls();
        break;
    case 'l': // lamp
        {
            uint8_t n, value;
            if(!decode_uint8(data, len, n)) return;
            if(!decode_uint8(data, len, value)) return;
            if(n < LAMPS_COUNT) lamps[n].set(value / 255.0);
        }
        break;
    case 'S': // settings_partition tests
        {
            char subcommand = data[0];
            len -= 1; data += 1;
            uint8_t buffer[Logic::settings_slot_size];
            if(subcommand == 'W') {
                
                if(len < (int)(2 * sizeof(buffer))) return;
                for(unsigned  i = 0; i < sizeof(buffer); i++) {
                    if(!decode_uint8(data, len, buffer[i])) return;
                }
                trifoil_settings.write((char*)buffer, sizeof(buffer));
            } else if(subcommand == 'R') {
                bool res = trifoil_settings.read((char*)buffer, sizeof(buffer));
                fraise_printf("settings ");
                if(res) for(unsigned i = 0; i < sizeof(buffer); i++) {
                    fraise_printf("%d ", buffer[i]);
                } else {
                    fraise_printf("empty");
                }
                fraise_printf("\n");
            } else if (subcommand == 'E') {
                trifoil_settings.erase_all();
            } else if (subcommand == 'r') {
                uint8_t index;
                if(!decode_uint8(data, len, index)) return;
                uint8_t b = trifoil_settings.read_raw(index);
                fraise_printf("settings raw %d %d\n", index, b);
            } else if (subcommand == 'd') {
                trifoil_settings.set_debug(data[0] != '0');
            }
        }
        break;
    }
}

