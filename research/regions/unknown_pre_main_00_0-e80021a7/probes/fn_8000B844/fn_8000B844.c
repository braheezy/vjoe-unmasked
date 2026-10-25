#include "fn_8000B844.h"
int fn_8000B844(int slot, u32 *first, u32 *second, u32 *third)
{
    int flags = (unsigned char)lbl_802630C0[slot].flags;
    if (flags & 0x80) {
        if (first) *first = lbl_802630C0[slot].first;
        if (second) *second = lbl_802630C0[slot].second;
        if (third) *third = lbl_802630C0[slot].third;
        return 1;
    }
    if (flags & 0x40) return -1;
    return 0;
}
