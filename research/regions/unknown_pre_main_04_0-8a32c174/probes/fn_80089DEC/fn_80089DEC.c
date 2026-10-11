#include "fn_80089DEC.h"

void fn_80089DEC(void* actor) {
    void* linked=P(actor,0x250);
    switch(B(actor,0x92)) {
    case 0:
        if((U(actor,0x7d8)&0xffff0000)!=(U(linked,0x90)&0xffff0000)) ++B(actor,0x92);
        break;
    case 1:
        ++B(actor,0x92);
        U(actor,0x8c)=(U(actor,0x8c)&~0x700)|0x10;
    case 2:
        B(actor,0x277)-=8;
        if(B(actor,0x277)<=7) fn_800FE8C0(actor,3,0);
        break;
    }
}
