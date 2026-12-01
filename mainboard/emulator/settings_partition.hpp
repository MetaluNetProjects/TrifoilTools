// Settings partition emulation

#pragma once
#include "string.h"

template<int slot_size, int flash_size = 4096>
class SettingsPartition {
private:
    char buffer[flash_size];
public:
    SettingsPartition(const char *flash_start){}

    bool read(char *destination, int max_bytes) {
        memcpy(destination, buffer, MIN(slot_size, max_bytes));
        return true;
    }

    void write(char *source, int max_bytes) {
        memcpy(buffer, source, MIN(slot_size, max_bytes));
    }

    void erase_all() {}
};

