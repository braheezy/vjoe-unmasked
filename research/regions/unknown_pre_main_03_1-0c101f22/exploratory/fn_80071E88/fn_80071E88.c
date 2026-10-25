#include "fn_80071E88.h"
int fn_80071E88(void *a) {
    float ground=F(a,0x2d4)+80.0f;
    int result;
    if (F(a,0x64)>ground) {
        F(a,0x26c)+=0.8f;
        F(a,0x64)-=F(a,0x26c);
        result=0;
    } else {
        F(a,0x64)=ground;
        F(a,0x26c)=0.0f;
        fn_800FE8C0(a,3,0);
        result=1;
    }
    return result;
}
