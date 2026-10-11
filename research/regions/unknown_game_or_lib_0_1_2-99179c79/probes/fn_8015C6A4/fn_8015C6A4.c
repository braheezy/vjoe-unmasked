#include "fn_8015C6A4.h"
void fn_8015C6A4(Event *event) {
    switch (event->state) {
    case 0:
        event->state++;
        break;
    case 1:
        if (!(lbl_803381B0->gate & 0x08000000) && !(lbl_803381B0->flags & 0x08000000)) {
            if (lbl_803381B0->flags & 0x10000000) {
                event->timer += 0.01f;
                if (event->timer > 6.283185307179586f) event->timer -= 6.283185307179586f;
                { Game *out = lbl_803381B0; out->output = func_801B5398(event->timer) / 5.0; }
            } else {
                event->timer += 0.01f;
                if (event->timer > 6.283185307179586f) event->timer -= 6.283185307179586f;
                { Game *out = lbl_803381B0; out->output = func_801B5398(event->timer) / 20.0; }
            }
        }
        break;
    }
}
