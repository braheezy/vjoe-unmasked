#include "fn_8004CA10.h"

void fn_8004CA10(Actor *a) {
    lbl_8021708C[a->action](a);
    if (a->health < 250) a->tier = 2;
    else if (a->health < 666) a->tier = 1;
    else a->tier = 0;
}
