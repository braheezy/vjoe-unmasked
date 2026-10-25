#include "fn_800D3580.h"
void fn_800D3580(void) {
 DrawNode* n=(DrawNode*)(lbl_803381B0+0x5233c);
 DrawNode* old;
 do {
  old=n--;
  memset_like(old,0,0x10);
  old->next=n;
 } while(old>(DrawNode*)(lbl_803381B0+0x4e1ec));
 old->next=0;
}
