#include "fn_8008BE04.h"

void fn_8008BE04(void* actor) {
    void* matrix=fn_8019D610(P(actor,0x84),0);
    Vec pos;
    void* effect;
    pos.x=F(matrix,0x60);
    pos.y=F(matrix,0x64)+40.0f;
    pos.z=F(matrix,0x68)+40.0f;
    fn_801C8A50(matrix,&pos,&pos);
    effect=fn_800C513C(0x22c,1,&pos);
    if(effect) {
        U(effect,0xd0)|=0x2000;
        F(effect,0x9c)=0.1f;
    }
}
