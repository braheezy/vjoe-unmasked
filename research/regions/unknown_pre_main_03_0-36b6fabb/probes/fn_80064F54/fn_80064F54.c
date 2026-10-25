#include "fn_80064F54.h"

void fn_80064F54(void *a) {
    void *child;
    lbl_80218520[B(a,0x91)](a);
    child=P(a,0x1068); lbl_80218540[B(child,0x91)](a,child);
    child=P(a,0x106c); lbl_80218550[B(child,0x91)](a,child);
    child=P(a,0x1078); lbl_80218560[B(child,0x91)](a,child);
    child=P(a,0x1074); lbl_80218570[B(child,0x91)](a,child);
    F(a,0x9d8)-=lbl_8033810C;
    if(F(a,0x9d8)<=0.0f) F(a,0x9d8)=0.0f;
    F(a,0x9dc)-=lbl_8033810C;
    if(F(a,0x9dc)<=0.0f) F(a,0x9dc)=0.0f;
    F(a,0x9e0)-=lbl_8033810C;
    if(F(a,0x9e0)<=0.0f) F(a,0x9e0)=0.0f;
    fn_8019D93C(a);
}
