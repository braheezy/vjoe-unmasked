#include "fn_80036B58.h"


void fn_80036B58(Actor *a) {
    Effect **p = a->links;
    unsigned int i;
    for (i = 0; i < 32; i++, p++) {
        if (*p) {
            if ((unsigned int)((*p)->id - 0x11E) <= 1) fn_8019CAC0(*p);
            *p = 0;
        }
    }
}
