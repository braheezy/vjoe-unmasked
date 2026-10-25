#include "fn_8004EB24.h"

void fn_8004EB24(Actor *a) {
    a->value2e8 = 800.0f;
    if (a->value9dc > 0.0f && a->timer <= 0.0f) {
        a->countdown = 50;
        a->mode = 1;
    }
    lbl_80217138[a->action](a);
    if (a->health < 1000) a->tier = 2;
    else if (a->health < 2666) a->tier = 1;
    else a->tier = 0;
}
