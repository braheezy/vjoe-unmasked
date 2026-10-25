#include "fn_8007D898.h"
void fn_8007D898(void *a,int mode,float distance) {
    float dt=F(lbl_803381B0,0x52484);
    int variant=(HU(a,0x98)&3)*4;
    switch (B(a,0x93)) {
    case 0:
        fn_800E348C(a,6,variant,5,6);
        F(a,0xa4)=15.0f;
        B(a,0x93)++;
    case 1:
        fn_800E36CC(a);
        F(a,0xa4)-=dt;
        if (F(a,0xa4)<0.0f || distance>450.0f)
            fn_800FE8D8(a,1,1,1,0);
        fn_800FE808(a,-(dt*4.0f),F(a,0x70));
        break;
    }
}
