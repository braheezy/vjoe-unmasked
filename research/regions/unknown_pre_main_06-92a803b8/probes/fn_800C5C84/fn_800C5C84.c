#include "fn_800C5C84.h"
void fn_800C5C84(void* effect) {
    int remove=0;
    if(U(effect,0xd0)&1) fn_8019CAC0(effect);
    else {
        lbl_8022101C[B(effect,0xa4)](effect);
        fn_800C42C4(effect);
        if (F(effect,0xb4)<1.0f || (F(effect,0xa8)<1.0f && F(effect,0xac)<1.0f && F(effect,0xb0)<1.0f)) remove=1;
        if(remove) fn_8019CAC0(effect);
    }
}
