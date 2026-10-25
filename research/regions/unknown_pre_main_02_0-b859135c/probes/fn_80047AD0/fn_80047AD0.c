#include "fn_80047AD0.h"

void fn_80047AD0(Actor *a) {
    switch (a->stage) {
    case 0:
        fn_800E348C(a, 0x1F, 0, 0, 2);
        a->value7c4 = 0.0f;
        a->stage++;
    case 1:
        if (fn_800E36CC(a)) {
            a->active830 = 0;
            if (a->timer7dc <= 0.0f) fn_800FE8C0(a, 1, 1);
            else fn_800FE8C0(a, 1, 7);
        }
        break;
    }
}
