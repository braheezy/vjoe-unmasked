#include "fn_800A1D10.h"
void* fn_800A1D10(void* actor) {
    float nearest=9000000.0f;
    void* node=P(lbl_803381B0,0xc78);
    void* found=0;
    for(;node;node=P(node,0x784)) {
        if(node!=actor && (U(node,0x8c)&0x100007)==7) {
            float distance=fn_800E90A4((u8*)actor+0x60,(u8*)node+0x60);
            if(distance<=nearest) { nearest=distance;found=node; }
        }
    }
    return found;
}
