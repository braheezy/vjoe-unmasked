#include "fn_8004093C.h"

void fn_8004093C(Actor *a) {
    float frame = lbl_803381B0->frame;
    switch (a->stage) {
    case 0:
        a->active = 0;
        a->counter = a->active;
        fn_800E348C(a, 0x26, 0, 0, 0);
        a->airborne = 1;
        if (a->angle < 1.57079637f) a->angle = 0.0f;
        else a->angle = 3.14159274f;
        a->vy = 11.0f;
        a->motionflags = 0x80000100;
        if (a->angle <= 1.57079637f) a->motionflags = 0x82000100;
        else a->motionflags = 0x81000100;
        a->speed = -6.0f;
        a->timer = 0.0f;
        a->stage++;
    case 1:
        if (a->vy > 0.0f) a->vy += frame * 1.4f;
        else a->vy += frame * 1.5999999f;
        fn_800E36CC(a);
        fn_800FE808(a, a->speed * frame, a->angle);
        a->timer += frame;
        if (a->timer > 20.0f) a->stage++;
        break;
    case 2:
        fn_800E348C(a, 0x17, 0, 0, 6);
        a->stage++;
    case 3:
        a->vy += frame * 1.4f;
        if (fn_800E36CC(a)) a->stage++;
        break;
    case 4:
        fn_800E348C(a, 0x18, 0, 0, 6);
        fn_80129E1C(a, 2, 0);
        fn_80129E1C(a, 0xD, 0);
        if (fn_8019D630() & 1) fn_80129E1C(a, 0x10, 0);
        else fn_80129E1C(a, 0x12, 0);
        a->flags &= ~0x8000;
        a->hit = 0;
        a->speed = 12.0f;
        a->stage++;
    case 5:
        if (a->hit == 0) fn_800DD9A0(a, lbl_80214510);
        else a->flags |= 0x8000;
        fn_800FE808(a, a->speed * frame, a->angle);
        fn_800E36CC(a);
        break;
    }
    if (a->y <= a->floor && a->airborne == 0 && a->vy <= 0.0f) {
        a->flags |= 0x8000;
        a->active = 0;
        if (a->mode == 1) fn_800A26D0(a);
        fn_800FE8D8(a, 1, 1, 3, 0);
    }
}
