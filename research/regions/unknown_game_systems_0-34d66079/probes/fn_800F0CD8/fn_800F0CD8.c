#include "fn_800F0CD8.h"
void fn_800F0CD8(void *obj) {
 void *player=P(lbl_803381B0,0x1dcc);
 B(obj,0x794)=lbl_802C6A14[0];
 if(B(obj,0x95)==0) F(obj,0x68)=F(player,0x68)+650.0f;
 if(B(obj,0x95)==1) F(obj,0x68)=F(player,0x68)-500.0f;
}
