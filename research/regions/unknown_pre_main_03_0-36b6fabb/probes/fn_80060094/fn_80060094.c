#include "fn_80060094.h"

void fn_80060094(void *a) {
    if (!P(a,0x834)) {
        void *effect = fn_800C503C(0x105,3,P(a,0x84),0);
        P(a,0x834) = effect;
        if (effect) F(effect,0x98) = 2.5f;
    }
}
