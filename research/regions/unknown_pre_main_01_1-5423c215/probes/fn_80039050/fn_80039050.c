#include "fn_80039050.h"

void fn_80039050(Actor *a) {
    float scaled = lbl_803381B0->frame * a->timescale;
    a->phase += scaled * 0.10000000149011612f;
    while (a->phase >= 3.1415927410125732f) a->phase -= 6.2831854820251465f;
    while (a->phase <= -3.1415927410125732f) a->phase += 6.2831854820251465f;
    a->y += func_801B5D1C(a->phase) * 0.5f * scaled;
    lbl_80216960[a->stage](a);
    a->reset_timer = 20.0f;
}
