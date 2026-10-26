#include "fn_80169848.h"
void fn_80169848(Event *event) {
    Actor *actors[256];
    int count;
    short i;
    switch (event->state) {
    case 0: event->state++; break;
    case 1:
        if (!(lbl_803381B0->flagsab0 & 0x20000)) break;
        count = fn_800EA708(actors,0x22003,0x20100080);
        for (i=0;i<count;i++) {
            Actor *actor = actors[i];
            if (actor->kind97 == 1 || actor->kind97 == 3) {
                if (!(lbl_803381B0->trigger & 0x40000000)) {
                    fn_8018D8C0(actor,-1);
                    fn_8018D8C0(actor,0x11);
                    fn_8018D8C0(actor,0x12);
                }
                if (!(lbl_803381B0->trigger & 0x100000)) {
                    fn_8018D8C0(actor,0xc);
                    fn_8018D8C0(actor,0xf);
                    fn_8018D8C0(actor,0x10);
                }
            }
        }
        break;
    }
}
