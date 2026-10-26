#include "fn_8009D08C.h"
void fn_8009D08C(void* actor) {
    u8* context=lbl_803381B0;
    float dt=F(context,0x52484);
    if((U(context,0xaa4)&0x40000000) && B(context,0x52453)) U(actor,0x8c)&=~4;
    else U(actor,0x8c)|=4;
    fn_800E36CC(actor);
    fn_800FE808(actor,dt*3.0f,F(actor,0x70));
    { int alpha=B(actor,0x277);
    if((unsigned)alpha<=20) U(actor,0x7a8)|=0x80000000;
    else B(actor,0x277)=(int)((float)alpha-dt*8.0f);
    }
}
