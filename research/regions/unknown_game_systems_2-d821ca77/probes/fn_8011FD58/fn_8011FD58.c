#include "fn_8011FD58.h"

int fn_8011FD58(int bus, int effect) {
    AuxEffectState *state = &lbl_802D9664[bus];
    SoundControl *control = &lbl_802D95C0;
    int result;
    if (effect == 0) {
        fn_8011FED4(state);
    } else if (effect == 6) {
        fn_8011FF98(state);
    } else {
        control->allocation_size = 0;
        if (state->flags & 1) {
            if (effect == state->effect) {
                result = fn_801201AC(state, effect);
            } else {
                result = fn_8012005C(state, effect);
                fn_8012024C(state, state->effect);
            }
        } else {
            result = fn_8012005C(state, effect);
        }
        if (result == 1) {
            debug_printf(lbl_80205220, effect);
            state->flags = 0;
            state->allocation_size = control->allocation_size;
            state->effect = 7;
            return 1;
        }
        state->flags = 1;
        state->effect = effect;
        state->allocation_size = effect == 3 ? 0x1680 : control->allocation_size;
        debug_printf(lbl_80205244, lbl_80337830[state->bus]);
        debug_printf(lbl_80205244, lbl_8023B804[state->effect]);
        debug_printf(lbl_80205248, state->allocation_size, state->allocation_size);
    }
    return 0;
}
