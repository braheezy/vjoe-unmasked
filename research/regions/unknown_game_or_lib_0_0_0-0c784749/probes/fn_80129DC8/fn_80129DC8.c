#include "fn_80129DC8.h"

int fn_80129DC8(int bank, unsigned short number) {
    GameState *game = lbl_803381B0;
    SoundControl *sound = &lbl_802D95C0;
    int result;
    if (!(game->flags574 & 0x08000000)) {
        sound->request_mode = 1;
        sound->request_flags = 0x400;
        result = fn_8012032C(bank, number, 0);
    } else {
        result = 0;
    }
    return result;
}
