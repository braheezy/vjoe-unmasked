#include "fn_8012927C.h"

void fn_8012927C(void *unused, AuxEffectRecord *effect, int x, int y) {
    fn_800C2610(x, y, 0, 1, lbl_802060E0, effect->predelay);
    fn_800C2610(x, y + 14, 0, 1, lbl_80206108, effect->time);
    fn_800C2610(x, y + 28, 0, 1, lbl_80206130, effect->coloration);
    fn_800C2610(x, y + 42, 0, 1, lbl_80206158, effect->damping);
    fn_800C2610(x, y + 56, 0, 1, lbl_80206180, effect->crosstalk);
    fn_800C2610(x, y + 70, 0, 1, lbl_802061A8, effect->mix);
}
