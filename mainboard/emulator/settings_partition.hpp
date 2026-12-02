// Settings partition emulation

#pragma once
#include "string.h"
//#include "../mainboard_fw/control_logic.hpp"

template<int slot_size, int flash_size = 4096>
class SettingsPartition {
private:
    char buffer[flash_size];
public:
    SettingsPartition(const char *flash_start){
        TrifoilSettings settings{
            /*.lamps_maxvalue[4] =*/ {5, 5, 5, 5},
            /*.lamps_upspeed[4] =*/ {1, 1, 1, 1},
            /*.lamps_downspeed[4] =*/ {2, 2, 2, 2},
            /*.motor_speed[4] =*/ {3, 1, 3, 5}, // reverse_full, reverse_slow, forward_slow, forward_full
            /*.brightness =*/ 128
        };
        write((char*)&settings, sizeof(settings));
    }

    bool read(char *destination, int max_bytes) {
        memcpy(destination, buffer, MIN(slot_size, max_bytes));
        return true;
    }

    void write(char *source, int max_bytes) {
        memcpy(buffer, source, MIN(slot_size, max_bytes));
    }

    void erase_all() {}
};

