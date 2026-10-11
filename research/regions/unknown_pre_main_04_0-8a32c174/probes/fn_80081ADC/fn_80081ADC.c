#include "fn_80081ADC.h"

void fn_80081ADC(void* actor) {
    if(B(actor,0x95)==0) {
        u32 frames=(u32)F(actor,0xac);
        frames/=60;
        if(frames>=7) {
            float delta=F(lbl_803381B0,0x52484);
            B(actor,0x274)-=delta;
            if(B(actor,0x274)<90) B(actor,0x274)=90;
            B(actor,0x275)-=delta;
            if(B(actor,0x275)<90) B(actor,0x275)=90;
            B(actor,0x276)-=delta;
            if(B(actor,0x276)<90) B(actor,0x276)=90;
        }
    }
    lbl_8021AF88[B(actor,0x91)](actor);
}
