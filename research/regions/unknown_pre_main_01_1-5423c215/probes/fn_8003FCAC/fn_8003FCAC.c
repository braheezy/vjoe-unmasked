#include "fn_8003FCAC.h"

void fn_8003FCAC(Actor *a) {
    float frame = lbl_803381B0->frame;
    Actor *player = &lbl_802C6280;
    Vec point;
    Actor *bone;
    switch (a->stage) {
    case 0:
        fn_800E348C(a, 0x45, 0, 1, 8);
        a->stage++;
    case 1:
        fn_800E36CC(a);
        bone = fn_8019D610(player->model, 1);
        point.x = bone->position.x + player->position.x;
        point.y = bone->position.y + player->position.y;
        point.z = bone->position.z + player->position.z;
        if (fn_800E90A4(&a->position, &point) <= 96100.0f) a->stage++;
        break;
    case 2:
        fn_800E348C(a, 0x46, 0, 1, 8);
        a->model_flags &= ~0x01000000;
        a->model_flags |= 0x00800000;
        a->model_flags &= ~0x00400000;
        a->stage++;
        a->model_flags &= ~0x4000;
        a->model_flags |= 0x8000;
    case 3:
        a->heading += fn_800E9358(&a->position, &player->position, a->heading, frame * 0.10471975803375244f);
        while (a->heading >= 3.1415927410125732f) a->heading -= 6.2831854820251465f;
        while (a->heading <= -3.1415927410125732f) a->heading += 6.2831854820251465f;
        if (fn_800E36CC(a)) a->stage++;
        break;
    case 4:
        fn_800E348C(a, 0x47, 0, 1, 4);
        if (a->kind == 0x14) fn_8005D564(a, 0, 0);
        else {
            fn_80018CF0(a, 2, 0);
            a->model_flags |= 0x4000;
            a->model_flags &= ~0x8000;
        }
        a->special = 1;
        a->stage++;
    case 5:
        if (fn_800E36CC(a)) fn_800FE8D8(a, 1, 1, 3, 0);
        break;
    }
}
