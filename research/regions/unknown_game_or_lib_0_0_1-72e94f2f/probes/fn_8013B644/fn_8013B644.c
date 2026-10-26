#include "fn_8013B644.h"

void fn_8013B644(void *event)
{
    fn_800F49B4(0xBA)->y = -2200.0f;
    lbl_802C6280.flags |= 0x1000;
    lbl_802C6280.flags7a8 &= ~0x20U;
    lbl_803381B0->flags118 |= 0x04000000;
    fn_8018A744(event, 1);
    fn_8019CF9C(event);
}
