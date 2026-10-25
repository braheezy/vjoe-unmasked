#include "fn_80070C50.h"
void fn_80070C50(void *a) {
    u8 *context=lbl_803381B0;
    u8 *target=lbl_802C6280;
    void *other=P(context,0xc78);
    float dt=F(context,0x52484);
    s8 count=0;
    while (other) {
        if (U(other,0x30c)==U(a,0x304) && F(other,0x64)==F(other,0x2d4)) count++;
        other=P(other,0x784);
    }
    if (U(target,0x30c)==U(a,0x304) && F(target,0x64)==F(target,0x2d4)) count++;
    if (count>0) {
        if (F(a,0x64)>F(a,0x7b0)-6.0f) F(a,0x64)-=dt*0.3f;
    } else {
        if (F(a,0x64)<F(a,0x7b0)) F(a,0x64)+=dt*0.3f;
    }
}
