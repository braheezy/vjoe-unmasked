#include "fn_8007C9D8.h"

void fn_8007C9D8(void *a) {
    void *effect=fn_800C503C(0x22c,1,P(a,0x84),8);
    if (effect) {
        U(effect,0x10c)=0x1040100;
        F(effect,0x98)=1.2f;
        F(effect,0x9c)=0.1f;
        H(effect,0xd4)=-1;
    }
    effect=fn_800C503C(0x22c,1,P(a,0x84),12);
    if (effect) {
        U(effect,0x10c)=0x1040100;
        F(effect,0x98)=1.2f;
        F(effect,0x9c)=0.1f;
        H(effect,0xd4)=-1;
    }
}
