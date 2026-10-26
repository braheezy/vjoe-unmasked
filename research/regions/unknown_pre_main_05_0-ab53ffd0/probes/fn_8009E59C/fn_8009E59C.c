#include "fn_8009E59C.h"
void fn_8009E59C(void* actor) {
    float dt=F(lbl_803381B0,0x52484);
    switch(B(actor,0x92)) {
    case 0:
        F(actor,0x9e4)=F(actor,0x60)/F(actor,0x9e8);
        B(actor,0x92)++;
        U(actor,0x7a8)|=1;
        break;
    case 1:
        F(actor,0x60)-=F(actor,0x9e4)*dt;
        F(actor,0x7ec)+=dt;
        F(actor,0x9e8)-=dt;
        if(F(actor,0x9e8)<0.0f) B(actor,0x92)++;
        break;
    case 2:
        U(actor,0x7a8)&=~1;
        fn_800FE8C0(actor,1,0);
        break;
    }
}
