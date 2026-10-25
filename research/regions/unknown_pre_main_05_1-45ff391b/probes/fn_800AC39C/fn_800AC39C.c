#include "fn_800AC39C.h"

void fn_800AC39C(void* actor) {
    void* child = fn_8009F3C4(-1,0x6b707,0x55,0,F(actor,0x70),0xff,F(actor,0x60),F(actor,0x64)+35.0f,F(actor,0x68),2,B(actor,0x831),B(actor,0x794));
    if (child) {
        F(child,0x6c)=-1.5707963705062866f;
        F(child,0x80)=F(child,0x7c)=F(child,0x78)=0.3f;
        F(child,0x2d4)=F(actor,0x2d4);
        F(child,0x7f0)=3.0f;
        fn_800FE8C0(child,1,1);
    }
}
