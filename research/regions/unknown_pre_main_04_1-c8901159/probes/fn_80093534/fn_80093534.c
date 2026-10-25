#include "fn_80093534.h"
extern float lbl_80338148;
extern void (*lbl_8021C2D0[])(void*);
void fn_80093534(void* actor) {
 u8* context=lbl_803381B0;
 u16 suspended=HU(context,0x52430);
 lbl_80338148=F(context,0x52484);
 if(!suspended) B(actor,0x15b)=0;
 if(!B(actor,0x15b)) lbl_8021C2D0[B(actor,0x90)](actor);
 else if(B(actor,0x15b)==2) fn_800A28EC(actor,0);
 if((int)U(actor,0x7a8)<0) fn_800A402C(actor);
 else { fn_800A3E60(actor,lbl_8021C260,1); fn_800A3EB0(actor); fn_800DD4C4(actor); }
}
