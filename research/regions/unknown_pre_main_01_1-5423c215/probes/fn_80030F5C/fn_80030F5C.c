#include "fn_80030F5C.h"


void fn_80030F5C(Actor *a) {
    Effect **p = a->links;
    unsigned int i;
    for (i = 0; i < 32; i++, p++) {
        if (*p) {
            if (fn_800C3358(*p, 0x11C)) fn_8019CAC0(*p);
            *p = 0;
        }
    }
}
