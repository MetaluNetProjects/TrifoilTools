/*
    2026 Antoine Rousseau
*/

#include <vector>

#include "m_pd.h"
#include "math.h"
#include "stdlib.h"
#include "pico.h"

#include "fraise.hpp"
#include "lamp.hpp"
#include "../mainboard_fw/motorcontrol.hpp"
#include "../mainboard_fw/barrette.hpp"
#include "../mainboard_fw/control_logic.hpp"

/* -------------------------- mainboard_emul ------------------------------ */

static t_class *mainboard_emul_class;

const int barrette_nb_pixels = 36;
const int LAMPS_COUNT = 4;

using Logic = TrifoilLogic<barrette_nb_pixels, LAMPS_COUNT>;

class MotorControlEmul : public MotorControl {
private:
    float temperature_C = 0;
    float current_mA = 0;
public:
    virtual void set_speed(float speed) { // speed in [-1.0 ; 1.0]
        fraise_printf("motor speed %f\n", speed);
    }
    virtual int get_temperature_C() {return temperature_C;}
    virtual int get_current_mA() {return current_mA;}
    void set_temperature_C(float t) {temperature_C = t;}
    void set_current_mA(float c) {current_mA = c;}
};


struct MainBoard {
    Barrette<barrette_nb_pixels> barrette{10};
    MotorControlEmul motor;
    Lamp lamps[LAMPS_COUNT];
    SettingsPartition<Logic::settings_slot_size> trifoil_settings{0};
    Logic controller{barrette, motor, lamps, trifoil_settings};
};

struct t_mainboard_emul
{
    t_object x_obj;
    t_float x_f;
    t_outlet *x_msgout;
    MainBoard * board;
};
//t_mainboard_emul *instance;

static void *mainboard_emul_new(void)
{
    t_mainboard_emul *x = (t_mainboard_emul *)pd_new(mainboard_emul_class);
    x->x_msgout = outlet_new(&x->x_obj, &s_anything);
    //instance = x;
    x->board = new MainBoard();
    return (x);
}

static void mainboard_emul_free(t_mainboard_emul *x)
{
}

static bool decode_uint8(const char *& data, uint8_t &len, uint8_t &res) {
    if(len < 2) return false;
    res = gethexbyte(data);
    len -= 2; data += 2;
    return true;
}

static void mainboard_emul_fraise_receivechars(t_mainboard_emul *x, const char *data, uint8_t len){
    char command = data[0];
    len -= 1; data += 1;
    MainBoard *board = x->board;
    switch(command) {
    case 'E': // Echo
        fraise_printf("E%s\n", data);
        break;
    case 'B': // barrette
        {
            uint8_t id;
            if(!decode_uint8(data, len, id)) return;
            if(board->barrette.get_id() == id) {
               board->barrette.receivechars(data, len);
            }
        }
        break;
    case 'M': // Motor
        board->motor.receivechars(data, len);
        break;
    case 'L': // Logic
        board->controller.receivechars(data, len);
        break;
    case 'h': // query barrette Hall
        board->barrette.query_halls();
        break;
    case 'l': // lamp
        {
            uint8_t n, value;
            if(!decode_uint8(data, len, n)) return;
            if(!decode_uint8(data, len, value)) return;
            if(n < LAMPS_COUNT) board->lamps[n].set(value / 255.0);
        }
        break;
    }
}

static void mainboard_emul_anything(t_mainboard_emul *x, t_symbol *s, int argc, t_atom *argv)
{
    //post("mainboard_emul rvc %s", s->s_name);
    fraise_main_bus()->set_outlet(x->x_msgout);
    if(s == &s_bang) {
        x->board->controller.service();
        x->board->motor.service();
        x->board->barrette.service();
    }
    else if(s == gensym("fraise")) {
        char buffer[argc];
        for(int i = 0; i < argc; i++) {
            buffer[i] = atom_getfloat(&argv[i]);
            //printf("mainboard_emul fraise %d %d\n", i, buffer[i]);
        }
        mainboard_emul_fraise_receivechars(x, buffer, argc);
    }
    else if(s == gensym("vbatt")) {
        if(argc < 1) return;
        float vbatt = atom_getfloat(&argv[0]);
        x->board->controller.set_vbatt(vbatt);
    }
    else if(s == gensym("current")) {
        if(argc < 1) return;
        float f = atom_getfloat(&argv[0]);
        x->board->motor.set_current_mA(f);
    }
    else if(s == gensym("temperature")) {
        if(argc < 1) return;
        float f = atom_getfloat(&argv[0]);
        x->board->motor.set_temperature_C(f);
    }
}

/* -------------------------- setup ------------------------------ */

#ifdef __cplusplus
extern "C" {
#endif

void mainboard_emul_setup(void)
{
    mainboard_emul_class = class_new(gensym("mainboard_emul"), (t_newmethod)mainboard_emul_new,
        (t_method)mainboard_emul_free, sizeof(t_mainboard_emul), 0, A_NULL);
    class_addanything(mainboard_emul_class, mainboard_emul_anything);
}

#ifdef __cplusplus
}
#endif

