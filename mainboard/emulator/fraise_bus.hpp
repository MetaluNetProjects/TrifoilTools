#pragma once

#include "m_pd.h"

class FraiseBus {
private:
    t_outlet *outlet = nullptr;
public:
    void set_outlet(t_outlet *o) {
        outlet = o;
    }
    t_outlet *get_outlet() {
        return outlet;
    }
    void send_to(int dest_id, const char *data, int len) {
        printf("FraiseBus send_to %d : %s\n", dest_id, data);
    }
    void queue_send_to(int dest_id, const char *data, int len) {
        //printf("FraiseBus queue_send_to %d : %s\n", dest_id, data);
        if(!outlet) return;
        if(dest_id == 10) {
            t_atom atoms[len];
            char command[]{data[0], 0};
            SETSYMBOL(&atoms[0], gensym(command));
            for(int i = 1; i < len; i++) {
                SETFLOAT(&atoms[i], data[i]);
            }
            outlet_anything(outlet, gensym("barrette"), len, atoms);
        }
    }
    int get_ms_since_last_polled() {
        return 1e6;
    }
    int get_ms_since_last_received() {
        return 0;
    }

};

FraiseBus *fraise_main_bus();
