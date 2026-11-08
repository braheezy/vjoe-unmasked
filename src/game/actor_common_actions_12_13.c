#include "include_asm.h"

void fn_8003FCAC(void *actor) {
    typedef struct Vec { float x, y, z; } Vec;
    typedef struct Actor {
        unsigned char pad0[0x60]; Vec position;
        unsigned char pad6c[4]; float heading;
        unsigned char pad74[0x10]; void *model;
        unsigned char pad88[8]; unsigned char major, action, stage, substage, kind;
        unsigned char pad95[0xE7]; unsigned int model_flags;
        unsigned char pad180[0x654]; unsigned char special;
    } Actor;
    typedef struct Context { unsigned char pad[0x52484]; float frame; } Context;
    extern Context *lbl_803381B0;
    extern Actor lbl_802C6280;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_8019D610(void *, int);
    extern float fn_800E90A4(float *, float *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8005D564(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);

    Actor *a = actor;
    float frame = lbl_803381B0->frame;
    Actor *player = &lbl_802C6280;
    Vec point;
    Actor *bone;
    switch (a->stage) {
    case 0:
        fn_800E348C((unsigned char *)a, 0x45, 0, 1, 8);
        a->stage++;
        /* Fall through. */
    case 1:
        fn_800E36CC((unsigned char *)a);
        bone = fn_8019D610(player->model, 1);
        point.x = bone->position.x + player->position.x;
        point.y = bone->position.y + player->position.y;
        point.z = bone->position.z + player->position.z;
        if (fn_800E90A4((float *)&a->position, (float *)&point) <= 96100.0f) {
            a->stage++;
        }
        break;
    case 2:
        fn_800E348C((unsigned char *)a, 0x46, 0, 1, 8);
        a->model_flags &= ~0x01000000;
        a->model_flags |= 0x00800000;
        a->model_flags &= ~0x00400000;
        a->stage++;
        a->model_flags &= ~0x4000;
        a->model_flags |= 0x8000;
        /* Fall through. */
    case 3:
        a->heading += fn_800E9358(&a->position, &player->position, a->heading, frame * 0.10471975803375244f);
        while (a->heading >= 3.1415927410125732f) {
            a->heading -= 6.2831854820251465f;
        }
        while (a->heading <= -3.1415927410125732f) {
            a->heading += 6.2831854820251465f;
        }
        if (fn_800E36CC((unsigned char *)a)) {
            a->stage++;
        }
        break;
    case 4:
        fn_800E348C((unsigned char *)a, 0x47, 0, 1, 4);
        if (a->kind == 0x14) {
            fn_8005D564(a, 0, 0);
        } else {
            fn_80018CF0(a, 2, 0);
            a->model_flags |= 0x4000;
            a->model_flags &= ~0x8000;
        }
        a->special = 1;
        a->stage++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC((unsigned char *)a)) {
            fn_800FE8D8(a, 1, 1, 3, 0);
        }
        break;
    }
}

void fn_8003FF48(void *actor) {
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_802148A0[], lbl_80214580[], lbl_802145B8[], lbl_802145F0[], lbl_802147E8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_8005D564(void *, int, int);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A26D0(void *);
    extern void fn_800133F8(unsigned char *, int);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    unsigned char *a = actor;
    float frame = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    float distance;
    unsigned int anim;
    unsigned char *effect;
    switch (a[0x92]) {
    case 0:
        fn_800E348C(a, 0x4e, 0, 0, 4);
        if (a[0x94] == 0x14) {
            fn_8005D564(a, 0, 0);
            *(unsigned int *)(a + 0x17c) &= ~0x1000;
            *(unsigned int *)(a + 0x17c) |= 0x800;
            fn_80129E1C(a, 0x41, 0);
        } else {
            fn_80018CF0(a, 2, 0);
            *(unsigned int *)(a + 0x17c) |= 0x4000;
            *(unsigned int *)(a + 0x17c) &= ~0x8000;
            fn_80129E1C(a, 0x19, 0);
        }
        if (a[0x93]) *(float *)(a + 0xa4) = 20.0f;
        else *(float *)(a + 0xa4) = 40.0f;
        fn_80129E1C(a, 0x16, 0);
        a[0x830] = 0xff;
        a[0x92]++;
        /* fall through */
    case 1:
        *(float *)(a + 0x70) += fn_800E9358(a + 0x60, player + 0x60, *(float *)(a + 0x70), frame * 0.10471976f * 2.0f);
        while (*(float *)(a + 0x70) >= 3.1415927f) *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f) *(float *)(a + 0x70) += 6.2831855f;
        fn_800E36CC(a);
        *(float *)(a + 0xa4) -= frame;
        if (*(float *)(a + 0xa4) <= 0.0f) a[0x92]++;
        break;
    case 2:
        fn_800FE664(a, lbl_802148A0);
        if (*(float *)(a + 0x70) < 1.5707964f) *(float *)(a + 0x70) = 0.0f;
        else *(float *)(a + 0x70) = 3.1415927f;
        *(float *)(a + 0xa4) = 100.0f;
        *(float *)(a + 0x7b4) = 22.0f;
        a[0x7d0] = 0;
        if (a[0x94] == 0x14) fn_80129E1C(a, 0x36, 0);
        a[0x796] = 0;
        a[0x92]++;
        /* fall through */
    case 3:
        if (fn_800E36CC(a)) {
            a[0x830] = 0;
            if (a[0x796] == 0) fn_800A241C(a, fn_80012E44, 0x708);
            else if (a[0x1041] == 1) fn_800A26D0(a);
            if (a[0x94] == 0x14) fn_800FE8D8(a, 1, 1, 2, 0);
            else {
                *(float *)(a + 0x7c4) = 0.0f;
                distance = *(float *)(a + 0x68) - *(float *)(player + 0x68);
                if (distance < 0.0f) distance = -distance;
                if (distance <= *(float *)(a + 0x80) * 120.00001f && player[0x90] != 2) fn_800133F8(a, 0);
                else fn_800FE8D8(a, 1, 1, 3, 0);
            }
        }
        anim = (unsigned int)*(float *)(a + 0xf4);
        if (anim == 11 || anim == 17 || anim == 23) fn_80129E1C(a, 0x15, 0);
        if (fn_800FE6DC(a, lbl_802148A0, a[0x796])) {
            fn_800DD9A0(a, lbl_80214580);
            fn_800DD9A0(a, lbl_802145B8);
            fn_800DD9A0(a, lbl_802145F0);
            if (a[0x94] == 0x14) fn_800DD9A0(a, lbl_802147E8);
        } else a[0x796] = 0;
        *(float *)(a + 0xa4) += frame;
        if (*(float *)(a + 0xa4) >= 4.0f && *(float *)(a + 0x7b4) > 0.0f) {
            effect = fn_800C503C(0x124, 1, *(void **)(a + 0x84), 0x13);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0xc4) = 0.9f;
                *(float *)(effect + 0x44) = 30.0f;
                if (*(float *)(a + 0x70) == 3.1415927f) *(unsigned int *)(effect + 0xd0) |= 4;
                *(float *)(effect + 0x48) = -50.0f;
                *(float *)(effect + 0x98) = 2.0f;
            }
            *(float *)(a + 0xa4) = 0.0f;
        }
        fn_800FE808(a, *(float *)(a + 0x7b4) * frame, *(float *)(a + 0x70));
        *(float *)(a + 0x7b4) -= frame;
        if (*(float *)(a + 0x7b4) < 0.0f) *(float *)(a + 0x7b4) = 0.0f;
        break;
    }
}
