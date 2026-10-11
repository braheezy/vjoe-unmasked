#include "fn_80153DAC.h"

void fn_80153DAC(void *unused) {
    Actor *player = &lbl_802C6280;
    Actor *lower = fn_800F4A14(0x62, 0);
    Actor *upper = fn_800F4A14(0x62, 1);
    if (!(lbl_803381B0->flags & 0x08000000)) {
        if (player->z > lower->z) player->z = lower->z - 150.0f;
        if (player->z < upper->z) player->z = upper->z + 150.0f;
    }
}
