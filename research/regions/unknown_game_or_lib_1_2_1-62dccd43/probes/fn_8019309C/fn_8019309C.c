#include "fn_8019309C.h"
void fn_8019309C(EventActor *actor) {
 if ((lbl_803381B0->flags100 & 0x10000000) || (lbl_803381B0->flagsA8C & 0x4000)) fn_8019CF9C(actor);
 else if (lbl_803381B0->flagsAB0 & 0x40) lbl_8024A520[actor->state](actor);
}
