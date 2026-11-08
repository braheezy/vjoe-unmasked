#include "include_asm.h"

void fn_80108C50(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800E9668(void *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_8020354C[], lbl_80203550[], lbl_80203554[];
    extern const float lbl_80203558[], lbl_8020355C[], lbl_80203560[];
    extern const float lbl_80203564[], lbl_80203568[], lbl_8020356C[], lbl_80203570[];
    extern unsigned char lbl_80227198[], lbl_802271D0[];
    typedef struct {
        unsigned int prefix[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail[2];
        unsigned int flags2;
    } Descriptor;
    unsigned int i;
    Descriptor descriptor;
    float movement = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
    switch (actor[0x92]) {
    case 0:
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_8020354C[0] && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7]) fn_800E348C(actor, 0x66, 0, 0x10, 2);
        else fn_800E348C(actor, 0x63, 0, 0x10, 2);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        fn_80129D10(0, 0x2E);
        if (lbl_8026E954[0] & 0x10001)
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_80203550[0];
        else if (lbl_8026E954[0] & 0x20002)
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_80203554[0];
        *(short *)(actor + 0x10D2) = 0;
        *(short *)(actor + 0x10D4) = 0;
        actor[0x796] = 0;
        *(float *)(actor + 0x10D8) = lbl_80203554[0];
        fn_8010F73C(actor, 0xB, 8);
        actor[0x92]++;
        *(short *)(actor + 0x9C) = 0;
        actor[0x93] = 0;
        /* Fall through. */
    case 1:
        if (fn_800FE750(actor, 0xF, 0x11) && !actor[0x796]) {
            for (i = 0; i < 2; i++) {
                if (i) __builtin_memcpy(&descriptor, lbl_80227198, sizeof(descriptor));
                else __builtin_memcpy(&descriptor, lbl_802271D0, sizeof(descriptor));
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    descriptor.x *= lbl_80203558[0];
                    descriptor.y *= lbl_80203558[0];
                    descriptor.z *= lbl_80203558[0];
                } else {
                    descriptor.x *= lbl_8020355C[0];
                    descriptor.y *= lbl_8020355C[0];
                    descriptor.z *= lbl_8020355C[0];
                }
                if (*(short *)(actor + 0x9C) > 1) {
                    descriptor.flags |= 0x800;
                    descriptor.flags2 |= 0x8000;
                }
                fn_800DD9A0(actor, &descriptor);
            }
        }
        if (fn_800E36CC(actor)) actor[0x92]++;
        *(float *)(actor + 0x7EC) = movement * lbl_80203560[0];
        break;
    case 2: {
        int id;
        unsigned char *effect;
        signed char stage;
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_8020354C[0] && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7]) fn_800E348C(actor, 0x67, 0, 0x10, 0);
        else fn_800E348C(actor, 0x64, 0, 0x10, 0);
        fn_80129D10(0, 0x4A);
        stage = *(signed char *)(lbl_803381B0 + 0x160);
        if (stage == 6) id = 0xFC;
        else if (stage == 7) id = 0x11;
        else if (stage == 8) id = 6;
        else id = 0xD;
        effect = fn_800F47C8(-1, 7, id, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
        if (effect) fn_800EA618(effect + 0x250, actor, 1);
        actor[0x796] = 0;
        actor[0x92]++;
    }
        /* Fall through. */
    case 3:
        *(float *)(actor + 0x7EC) = movement * lbl_80203560[0];
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_8020354C[0] && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (fn_800FE750(actor, 0, 3) || fn_800FE750(actor, 0x11, 0x17)) {
            if (!actor[0x796]) {
                for (i = 0; i < 2; i++) {
                    if (i) __builtin_memcpy(&descriptor, lbl_80227198, sizeof(descriptor));
                    else __builtin_memcpy(&descriptor, lbl_802271D0, sizeof(descriptor));
                    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                        descriptor.x *= lbl_80203558[0];
                        descriptor.y *= lbl_80203558[0];
                        descriptor.z *= lbl_80203558[0];
                    } else {
                        descriptor.x *= lbl_8020355C[0];
                        descriptor.y *= lbl_8020355C[0];
                        descriptor.z *= lbl_8020355C[0];
                    }
                    if (*(short *)(actor + 0x9C) > 1) {
                        descriptor.flags |= 0x800;
                        descriptor.flags2 |= 0x8000;
                    }
                    fn_800DD9A0(actor, &descriptor);
                }
            }
        } else if (*(float *)(actor + 0xF4) == lbl_80203564[0] ||
                   *(float *)(actor + 0xF4) == lbl_80203568[0] ||
                   *(float *)(actor + 0xF4) == lbl_8020356C[0]) {
            actor[0x796] = 0;
            ++*(short *)(actor + 0x9C);
        }
        if (*(float *)(actor + 0xF4) == lbl_80203570[0]) fn_80129D10(0, 0x4A);
        if (fn_800E36CC(actor)) {
            if (actor[0x93]) {
                *(short *)(actor + 0x9C) = 1;
                actor[0x92] = 2;
                actor[0x93] = 0;
            } else actor[0x92] = 4;
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 4:
        if (actor[0x7E7]) fn_800E348C(actor, 0x68, 0, 0x10, 0);
        else fn_800E348C(actor, 0x65, 0, 0x10, 0);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7EC) = movement * lbl_80203560[0];
        if (fn_800E36CC(actor)) {
            fn_8010F73C(actor, 0xA, 7);
            *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_8020354C[0]) {
                if (!actor[0x7E7]) fn_800FE8C0(actor, 1, 0xF);
                else fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7]) fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else fn_800FE8C0(actor, 1, 0);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void *fn_80109480(unsigned char *actor, int side)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *effect = fn_800C503C(0x12D, 0, *(void **)(actor + 0x84), 1);
    if (effect) {
        fn_800EA618(effect + 0x258, actor, -1);
        *(unsigned int *)(effect + 0xD0) |= 0x80;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        *(float *)(effect + 0x40) = side ? -100.0f : 100.0f;
        *(float *)(effect + 0x48) = -135.0f;
        *(float *)(effect + 0x74) = 1.5707964f;
        *(float *)(effect + 0x94) = 3.0f;
        *(float *)(effect + 0x98) = 1.6f;
        *(float *)(effect + 0xC4) = 0.93f;
        *(short *)(effect + 0xD4) = -1;
    }
    return effect;
}

void fn_80109558(void) {
}

void fn_8010955C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_802270F0[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_80109480(unsigned char *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern float fn_800E9F74(float, int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80203590[], lbl_80203594[], lbl_80203598[], lbl_8020359C[];
    extern const float lbl_802035A0[], lbl_802035A4[], lbl_802035A8[], lbl_802035AC[];
    extern const float lbl_802035B0[], lbl_802035B4[], lbl_802035B8[], lbl_802035BC[];
    extern const float lbl_802035C0[], lbl_802035C4[], lbl_802035C8[], lbl_802035CC[];
    typedef struct { float x, y, z; } Vector;
    Vector movement;
    float matrix[12];
    Vector rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0x7EC) = step * lbl_80203590[0];
    *(float *)(actor + 0xA8) -= *(float *)(actor + 0x7EC);
    if (*(float *)(actor + 0xA8) < lbl_80203594[0])
        *(float *)(actor + 0xA8) = lbl_80203594[0];
    switch (actor[0x92]) {
    case 0: {
        int effect_id;
        unsigned char *effect;
        signed char stage = *(signed char *)(lbl_803381B0 + 0x160);
        if (stage == 6) effect_id = 0xF9;
        else if (stage == 7) effect_id = 7;
        else if (stage == 8) effect_id = 3;
        else effect_id = 9;
        effect = fn_800F47C8(-1, 7, effect_id, 1, 0.0f, 255,
                            0.0f, -100.0f, 0.0f, 0x202, actor[0x794]);
        if (effect) {
            *(float *)(effect + 0x80) = *(float *)(effect + 0x7C) =
                *(float *)(effect + 0x78) = lbl_802035A0[0];
            *(float *)(effect + 0x64) = lbl_802035A4[0];
            *(float *)(effect + 0x68) = lbl_802035A8[0];
            *(float *)(effect + 0x6C) = lbl_802035AC[0];
            fn_800EA618(effect + 0x250, actor, 1);
        }
        fn_800E348C(actor, 0x5C, 0, 1, 0);
        fn_80129D10(1, 0x28);
        fn_80129D10(1, 0x29);
        fn_80109480(actor, 0);
        fn_80109480(actor, 1);
        if (lbl_8026E954[0] & 0x03080008)
            *(float *)(actor + 0x6C) = lbl_802035B0[0];
        else if (lbl_8026E954[0] & 0x0C040004)
            *(float *)(actor + 0x6C) = lbl_802035B4[0];
        *(float *)(actor + 0xA8) = lbl_802035BC[0];
        *(float *)(actor + 0xA8) += lbl_802035C0[0];
        *(float *)(actor + 0xA4) = lbl_802035B8[0];
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_80203598[0];
        actor[0x92]++;
        actor[0x93] = 0;
    }
        /* Fall through. */
    case 1:
        if (*(float *)(actor + 0xA4) > lbl_80203598[0] &&
            *(float *)(actor + 0xA8) > lbl_80203598[0])
            *(float *)(actor + 0xA8) += step * lbl_802035C4[0];
        else
            *(float *)(actor + 0xA8) += step * lbl_802035C8[0];
        movement.x = lbl_80203598[0];
        movement.y = lbl_80203598[0];
        movement.z = *(float *)(actor + 0xA8);
        rotation = *(Vector *)(actor + 0x6C);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        *(float *)(actor + 0x60) += movement.x * step;
        *(float *)(actor + 0x64) += movement.y * step;
        *(float *)(actor + 0x68) += movement.z * step;
        if (*(float *)(actor + 0xA4) >= lbl_80203598[0])
            *(float *)(actor + 0xA4) = fn_800E9F74(*(float *)(actor + 0xA4) - step, 2);
        if (fn_800E36CC(actor)) {
            fn_80129D10(1, 0x29);
            if (++actor[0x93] > 1)
                actor[0x92]++;
        } else if (*(unsigned int *)(lbl_803381B0 + 0xB4) & 1) {
            fn_800DD9A0(actor, lbl_802270F0);
        }
        break;
    case 2:
        if (*(float *)(actor + 0x6C) < lbl_80203598[0]) {
            *(float *)(actor + 0x6C) += lbl_802035CC[0];
            if (*(float *)(actor + 0x6C) >= lbl_80203598[0])
                goto finish_turn;
        } else if (*(float *)(actor + 0x6C) > lbl_80203598[0]) {
            *(float *)(actor + 0x6C) -= lbl_802035CC[0];
            if (*(float *)(actor + 0x6C) < lbl_80203598[0])
                goto finish_turn;
        } else {
finish_turn:
            *(float *)(actor + 0x6C) = lbl_80203598[0];
            fn_800FE8C0(actor, 1, 0x17);
        }
        break;
    }
}

void fn_80109940(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_8026E940[];
    unsigned char *context = lbl_803381B0;
    unsigned char *input;

    if (context[0x5244E] <= 1) {
        return;
    }
    input = lbl_8026E940;
    if ((*(unsigned int *)(input + 0x18) & 0x400) ||
        ((*(unsigned int *)(context + 0xAA4) & 0x08000000) &&
         (*(unsigned int *)(input + 0x14) & 0x400))) {
        actor[0x90] = 1;
        actor[0x91] = 0x1A;
        actor[0x93] = 1;
    }
}

void fn_80109998(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void *fn_80109480(unsigned char *, int);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80227128[];
    extern const float lbl_802035D0[], lbl_802035D8[], lbl_802035DC[];
    extern const float lbl_802035E0[], lbl_802035E4[], lbl_802035E8[], lbl_802035EC[];
    extern const float lbl_802035F0[], lbl_802035F4[], lbl_802035F8[];
    typedef struct { unsigned int kind; float x, y, z; unsigned int rest[10]; } Descriptor;

    *(float *)(actor + 0x7EC) = *(float *)(lbl_803381B0 + 0x52484) * lbl_802035D0[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x60, 0, 1, 2);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x796] = 0;
        *(float *)(actor + 0x74) = *(float *)(actor + 0x70) =
            *(float *)(actor + 0x2EC) = *(float *)(actor + 0x6C) = 0.0f;
        actor[0x92]++;
        actor[0x93] = 0;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x61, 0, 1, 0);
        fn_80129D10(1, 0x2A);
        fn_80129D10(1, 0x2B);
        fn_80109480(actor, 0);
        fn_80109480(actor, 1);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x796] = 0;
        *(float *)(actor + 0x6C) = *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        actor[0x92]++;
        actor[0x93] = 0;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            if (actor[0x93])
                actor[0x92] = 2;
            else
                actor[0x92] = 4;
            break;
        }
        if (fn_800FE750(actor, 1, 5) || fn_800FE750(actor, 8, 12) || fn_800FE750(actor, 17, 21)) {
            if (actor[0x796] == 0) {
                Descriptor descriptor;
                __builtin_memcpy(&descriptor, lbl_80227128, sizeof(descriptor));
                descriptor.x = lbl_802035D8[0];
                descriptor.y = 0.0f;
                descriptor.z = lbl_802035DC[0];
                fn_800DD9A0(actor, &descriptor);
                __builtin_memcpy(&descriptor, lbl_80227128, sizeof(descriptor));
                descriptor.x = lbl_802035E0[0];
                descriptor.y = 0.0f;
                descriptor.z = lbl_802035DC[0];
                fn_800DD9A0(actor, &descriptor);
            }
        } else if (*(float *)(actor + 0xF4) == lbl_802035E4[0] ||
                   *(float *)(actor + 0xF4) == lbl_802035E8[0] ||
                   *(float *)(actor + 0xF4) == lbl_802035EC[0]) {
            actor[0x796] = 0;
        }
        if (*(float *)(actor + 0xF4) == lbl_802035F0[0] ||
            *(float *)(actor + 0xF4) == lbl_802035F4[0]) {
            int id;
            unsigned char *effect;
            signed char stage = *(signed char *)(lbl_803381B0 + 0x160);
            if (stage == 6)
                id = 0xFC;
            else if (stage == 7)
                id = 0x11;
            else if (stage == 8)
                id = 6;
            else
                id = 0xD;
            effect = fn_800F47C8(-1, 7, id, 0, 0.0f, 255,
                                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (effect) {
                *(float *)(effect + 0x80) = *(float *)(effect + 0x7C) =
                    *(float *)(effect + 0x78) = lbl_802035F8[0];
                fn_800EA618(effect + 0x250, actor, 1);
            }
        }
        break;
    case 4:
        fn_800E348C(actor, 0x62, 0, 1, 2);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor)) {
            *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            *(float *)(actor + 0x6C) = 0.0f;
            fn_800FE8C0(actor, 1, 0x17);
        }
        break;
    }
}

void fn_80109E10(void) {
}

void fn_80109E14(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800D73B8(int);
    extern void fn_800FC564(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0x7EC) = step * 1.8f;
    switch (actor[0x92]) {
    case 0:
        fn_80129D10(1, 0x16);
        fn_80129D10(1, 0x2C);
        fn_80129D10(1, 0x2D);
        fn_800E348C(actor, 0x5C, 0, 1, 0);
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        fn_800D73B8(2);
        if (*(int *)(lbl_803381B0 + 0xF4) >= 0) {
            *(unsigned short *)(actor + 0x293C) = *(unsigned short *)(lbl_803381B0 + 0xE0);
            fn_800FC564(500);
            *(unsigned short *)(actor + 0x293E) = *(unsigned short *)(lbl_803381B0 + 0xE0);
            *(short *)(actor + 0x111E) = 90;
        }
        *(unsigned int *)(actor + 0x7A8) &= ~1U;
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = *(float *)(actor + 0x6C) = 0.0f;
        actor[0x92]++;
        actor[0x93] = 0;
    case 1:
        *(float *)(actor + 0x60) -= step * 10.0f;
        if (fn_800E36CC(actor)) {
            if (++actor[0x93] > 1)
                actor[0x92]++;
        }
        break;
    case 2:
        fn_800E348C(actor, 0x5C, 0, 0x41, 0);
        actor[0x93] = 0;
        actor[0x92]++;
    case 3:
        *(float *)(actor + 0x60) += step * 10.0f;
        if (fn_800E36CC(actor)) {
            if (++actor[0x93] > 1) {
                *(float *)(actor + 0x74) = 0.0f;
                *(unsigned int *)(actor + 0x7A8) |= 0x10;
                actor[0x830] = 0;
                *(short *)(actor + 0x111A) = 120;
                *(short *)(actor + 0x111C) = 190;
                *(unsigned int *)(actor + 0x7A8) |= 0x10000001;
                fn_800FE8C0(actor, 1, 0x17);
            }
        }
        break;
    }
}

void fn_8010A040(void) {
}

void fn_8010A044(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800050EC(int, int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    unsigned char *context = lbl_803381B0;

    *(float *)(actor + 0x7EC) = *(float *)(context + 0x52484) * 1.8f;
    switch (actor[0x92]) {
    case 0: {
        float height = 170.0f;
        float depth = 30235.0f;
        *(unsigned int *)(actor + 0x2C4) |= 0x40000;
        *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
        *(float *)(actor + 0x68) = depth;
        *(float *)(actor + 0x2D4) = *(float *)(actor + 0x64) = height;
        fn_800050EC(0, 0, 0);
        fn_8010F614(actor, 0, 1, 1);
        *(unsigned int *)(actor + 0x8C) |= 0x800000;
        actor[0x95] = 3;
        if (actor[0x94] == 6) {
            fn_80004FF8(-359.5f, 173.72f, 412.8f, 0.04f, -0.74f, 1.0f);
            fn_800E348C(actor, 0x49, 0, 0, 0);
            *(float *)(actor + 0x70) = 0.0f;
        } else if (*(signed char *)(lbl_803381B0 + 0x160) == 7) {
            fn_80004FF8(-196.0f, 220.0f, 113.62f, -0.1f, -1.12f, 320.0f);
            fn_800F93A4(actor, 0x70, 0, 1, 0);
            *(float *)(actor + 0x70) = -0.7853982f;
        } else if (*(signed char *)(lbl_803381B0 + 0x160) == 8) {
            fn_80004FF8(-196.0f, 220.0f, 113.62f, -0.1f, -1.12f, 320.0f);
            fn_800F93A4(actor, 0x71, 0, 1, 0);
            *(float *)(actor + 0x70) = -0.7853982f;
        } else {
            fn_80004FF8(-100.0f, 210.0f, 54.28f, -0.1f, -1.12f, 430.0f);
            fn_800F93A4(actor, 0x82, 0, 1, 0);
            *(float *)(actor + 0x70) = -1.5707964f;
        }
        actor[0x92] = 1;
    }
    case 1:
        fn_800E36CC(actor);
        break;
    }
}

void fn_8010A2A8(unsigned char *actor)
{
    extern unsigned char lbl_8026E940[];
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FF638(void *, int);
    unsigned char *context;
    unsigned char *input;
    unsigned int blocked;

    if (actor[0x92] <= 2)
        return;
    input = lbl_8026E940;
    if (!(*(unsigned int *)(input + 0x18) & 0x100))
        return;
    context = lbl_803381B0;
    blocked = *(unsigned int *)(context + 0xA88) & 0x40000000;
    if (blocked)
        return;
    if (actor[0x7E7] == 0) {
        if ((*(unsigned int *)(input + 0x14) & 0x0C040004) &&
            (*(unsigned int *)(actor + 0x2FC) & 0xFF000000) == 0x7F000000) {
            *(float *)(actor + 0x2D4) = 0.0f;
            fn_800FE8C0(actor, 1, 12);
            actor[0x830] = blocked;
        } else {
            fn_800FF638(actor, 0);
            actor[0x830] = 0;
        }
    } else {
        if (actor[0x10E4] == 0 && context[0x160] != 8)
            return;
        if ((*(unsigned int *)(actor + 0x7E8) & 0x200) && context[0x160] != 7)
            return;
        fn_800FF638(actor, 1);
        actor[0x830] = blocked;
    }
}

void fn_8010A3A8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800D73B8(int);
    extern int fn_800F93F8(int);
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern void fn_800FA450(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_80203664[], lbl_80203668[], lbl_8020366C[];
    extern const float lbl_80203670[], lbl_80203674[], lbl_80203678[], lbl_8020367C[];
    extern const float lbl_80203680[], lbl_80203684[], lbl_80203688[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float movement = step * *(float *)(actor + 0x1100);

    switch (actor[0x92]) {
    case 0:
        fn_80129D10(0, 0x16);
        fn_80129D10(0, 0xB2);
        fn_80129D10(0, 0x79);
        fn_800E348C(actor, 0x53, 0, 0x10, 2);
        if (*(float *)(actor + 0x2EC) < lbl_80203664[0]) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_80203668[0];
        } else {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = lbl_8020366C[0];
        }
        fn_8010F73C(actor, 0xB, 8);
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        *(float *)(actor + 0x7B4) += step * lbl_80203670[0];
        if (*(float *)(actor + 0x7B4) > lbl_80203668[0])
            *(float *)(actor + 0x7B4) = lbl_80203668[0];
        fn_800FE808(actor, *(float *)(actor + 0x7B4) * movement, *(float *)(actor + 0x2EC));
        break;
    case 2:
        fn_800E348C(actor, 0x54, 0, 0x10, 2);
        fn_800D73B8(7);
        fn_800F93F8(1);
        *(float *)(actor + 0x7EC) = lbl_80203674[0];
        *(float *)(actor + 0x7EC) *= lbl_80203678[0];
        *(float *)(actor + 0x7F0) = lbl_8020367C[0];
        *(float *)(actor + 0x7F0) *= lbl_80203678[0];
        *(unsigned int *)(actor + 0x7E8) = 0x80000100;
        actor[0x7E7] = 1;
        actor[0x92]++;
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * movement, *(float *)(actor + 0x2EC));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= lbl_80203668[0]) {
            fn_800F9D48(actor);
            fn_80129D10(0, 0x5A);
            actor[0x92]++;
        } else {
            *(float *)(actor + 0x7EC) += movement *
                (*(float *)(actor + 0x7EC) > lbl_80203668[0] ? lbl_80203680[0] : lbl_80203684[0]);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    case 4:
        fn_800E348C(actor, 0x55, 0, 0x10, 0);
        fn_800FA450(actor, 2);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_80203688[0] &&
            actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_8010F73C(actor, 0xA, 7);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_80203688[0]) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 0xF);
                else
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7] != 0)
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void fn_8010A744(unsigned char *actor) {
}

void fn_8010A748(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802230B8[][28][2];
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800A0430(void);
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern int fn_80192A6C(void);
    extern int fn_8019D630(void);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FA450(void *, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_802036A4[], lbl_802036A8[];
    extern const float lbl_802036AC[], lbl_802036B0[], lbl_802036B4[], lbl_802036B8[];
    extern const float lbl_802036BC[], lbl_802036C0[], lbl_802036C4[], lbl_802036C8[];
    typedef struct { unsigned char pad[0x16]; unsigned char rows[4][0x38]; } Table16;
    typedef struct { unsigned char pad[0x18]; unsigned char rows[4][0x38]; } Table18;
    typedef struct { unsigned char pad[0x1A]; unsigned char rows[4][0x38]; } Table1A;
    typedef struct {
        unsigned char pad0[0x88];
        float radius;
        unsigned char pad8c[0x98 - 0x8C];
        float scale;
        float increment;
        unsigned char pada0[0xB4 - 0xA0];
        float angle;
        unsigned char padb8[0xD4 - 0xB8];
        short lifetime;
        unsigned char padd6[0x10B - 0xD6];
        unsigned char layer;
        unsigned int flags;
        unsigned char pad110[4];
        unsigned int state;
        unsigned char pad118[0x238 - 0x118];
        float z;
    } Effect;
    Effect *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float speed = step * *(float *)(actor + 0x1100);
    float angle;
    float position[3];
    float rotation[3];
    unsigned char *context, *global, *finish_global, *counter_global;
    int level;
    unsigned int random;
    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 6) {
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_800A0430();
        }
        effect = fn_800C503C(0x12F, 1, *(void **)(actor + 0x84), 2);
        if (effect) {
            effect->flags = 0x01040100;
            effect->angle = 180.0f;
            effect->scale = 0.2f;
            effect->layer = 8;
            effect->z = 40.0f;
            effect->radius = 87.890625f;
            effect->increment = 0.4f;
            effect->lifetime = -1;
            effect->state |= 2;
        }
        effect = fn_800C503C(0x12F, 1, *(void **)(actor + 0x84), 2);
        if (effect) {
            effect->flags = 0x01040100;
            effect->angle = 180.0f;
            effect->scale = 0.2f;
            effect->layer = 8;
            effect->z = 40.0f;
            effect->radius = -87.890625f;
            effect->increment = 0.4f;
            effect->lifetime = -1;
            effect->state |= 2;
        }
        fn_80129D10(0, 0x58);
        fn_80129D10(0, 0x68);
        fn_80129D10(0, 0xA8);
        context = lbl_803381B0;
        if (context[0xF1] && !(*(unsigned int *)(context + 0xF4) & 0x80000000)) {
            *(short *)(context + 0xE0) = 0;
            *(short *)(actor + 0x112A) = 0;
        }
        if (*(short *)(actor + 0x2960) < 700) level = 0;
        else if (*(short *)(actor + 0x2960) < 900) level = 1;
        else if (*(short *)(actor + 0x2960) < 1100) level = 2;
        else if (*(short *)(actor + 0x2960) < 1300) level = 3;
        else level = 4;
        switch (level) {
        case 0:
            fn_800E348C(actor, 0x58, 0, 0, 5);
            fn_8010F73C(actor, 12, 9);
            break;
        case 1:
            fn_800E348C(actor, 0x57, 0, 0, 5);
            fn_8010F73C(actor, 12, 8);
            break;
        case 2:
            fn_800E348C(actor, 0x56, 0, 0, 5);
            fn_8010F73C(actor, 12, 8);
            break;
        case 3:
            fn_800E348C(actor, 0x5A, 0, 0, 5);
            fn_8010F73C(actor, 12, 9);
            break;
        case 4:
        default:
            fn_800E348C(actor, 0x59, 0, 0, 5);
            fn_8010F73C(actor, 12, 8);
            break;
        }
        actor[0x2BF] = 1;
        actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
        actor[0x2B4] = ((Table1A *)lbl_802230B8)->rows[fn_80192A6C()][0];
        random = (unsigned char)((unsigned int)fn_8019D630() % 10);
        global = lbl_803381B0;
        *(unsigned int *)(global + 0x524B0) |= 2;
        random += 5;
        *(int *)(global + 0x524AC) = random;
        position[0] = lbl_802036A4[0];
        position[1] = lbl_802036A8[0];
        position[2] = lbl_802036A4[0];
        if (!global[0xF1])
            fn_800FE970(actor, actor, 1, position, lbl_802036AC[0], 0x2800, 30);
        else
            fn_800FE970(actor, actor, 1, position, lbl_802036AC[0], 0x2800, (signed char)((level + 1) * 10));
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x28FA] = 0;
        *(float *)(actor + 0xA4) = lbl_802036A4[0];
        *(float *)(actor + 0xA8) = lbl_802036A4[0];
        actor[0x92]++;
        actor[0x93] = 0;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7EC) = speed * lbl_802036B0[0];
        fn_800E36CC(actor);
        *(float *)(actor + 0xA8) += step;
        if (*(float *)(actor + 0xA8) >= lbl_802036B4[0] && !actor[0x93]) {
            fn_800FA450(actor, 5);
            level = fn_8019D630() & 7;
            switch (level) {
            case 0: fn_80129D10(0, 0x61); break;
            case 3: fn_80129D10(0, 0x66); break;
            case 4: fn_80129D10(0, 0x67); break;
            case 1: case 5: fn_80129D10(0, 0x62); break;
            case 2: case 6: fn_80129D10(0, 0x63); break;
            case 7: fn_80129D10(0, 0x66); break;
            }
            actor[0x93]++;
        }
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8C) & 0x80000,
                     actor + 0x60, actor + 0x6C, 0, position, rotation, 0);
        angle = fn_800E91BC(position, lbl_803381B0 + 0x19E8);
        *(float *)(actor + 0x70) += fn_800E93E8(rotation[1], angle, speed * lbl_802036B8[0]);
        while (*(float *)(actor + 0x70) >= lbl_802036BC[0])
            *(float *)(actor + 0x70) -= lbl_802036C0[0];
        while (*(float *)(actor + 0x70) <= lbl_802036C4[0])
            *(float *)(actor + 0x70) += lbl_802036C0[0];
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) >= lbl_802036A8[0])
            actor[0x92]++;
        break;
    case 2:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)) {
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            *(int *)(lbl_803381B0 + 0x524AC) = 0;
        } else {
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table18 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            random = (unsigned char)((unsigned int)fn_8019D630() % 10);
            finish_global = lbl_803381B0;
            *(unsigned int *)(finish_global + 0x524B0) |= 2;
            random += 5;
            *(int *)(finish_global + 0x524AC) = random;
        }
        counter_global = lbl_803381B0;
        *(unsigned int *)(actor + 0x7A8) |= 0x10000000;
        *(short *)(actor + 0x111A) = 120;
        if (*(short *)(counter_global + 0xE0) <= 0) {
            *(short *)(actor + 0x111C) = 0;
            *(unsigned int *)(actor + 0x8C) = (*(unsigned int *)(actor + 0x8C) | 0x10) & ~0x700u;
        } else {
            *(short *)(actor + 0x111C) = 190;
        }
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        fn_8010F73C(actor, 10, 7);
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_802036C8[0] && !actor[0x7E7])
            actor[0x7E7] |= 1;
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_802036C8[0]) {
            if (!actor[0x7E7])
                fn_800FE8C0(actor, 1, 15);
            else
                fn_800FE8D8(actor, 1, 15, 0, 1);
        } else {
            if (actor[0x7E7])
                fn_800FE8D8(actor, 1, 15, 0, 1);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

int fn_8010AF28(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    if (*(unsigned int *)(context + 0xAA4) & 0x08000000) {
        return 0;
    }
    if ((*(unsigned int *)(context + 0xF4) & 0x2000) &&
        !(*(unsigned int *)(context + 0xA70) & 0x08000000) &&
        actor[0x10E4] && *(short *)(context + 0xFE) > 0 &&
        (lbl_8026E954[0] & 0x400) &&
        ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x011F0000)) {
        *(float *)(actor + 0x1108) += step;
        if (*(float *)(actor + 0x1108) > 30.0f) {
            fn_800FE8C0(actor, 1, 0x1F);
            return 1;
        }
        return 0;
    }
    *(float *)(actor + 0x1108) = 0.0f;
    return 0;
}

extern unsigned int lbl_8026E954[];
extern unsigned char *lbl_803381B0;

void fn_8010B000(unsigned char *actor)
{
    if (actor[0x92] == 3 && !(lbl_8026E954[0] & 0x400)) {
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x200;
    }
}

void fn_8010B030(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *effect;
    unsigned int count;
    int remaining;
    float position[3];

    *(float *)(actor + 0x7EC) = *(float *)(lbl_803381B0 + 0x52484) *
                              *(float *)(actor + 0x1100) * 0.9f;
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x5D, 0, 0, 2);
        fn_80129D10(0, 0x1E);
        fn_80129D10(0, 0x1F);
        if (*(float *)(actor + 0x2EC) < 1.5707964f)
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        else
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 3.1415927f;
        do {
            fn_8010F73C(actor, 0xB, 8);
            effect = fn_8009F3C4(-1, 0x2B707, 0x7E, 3, 0.0f, 255,
                                 0.0f, 0.0f, 0.0f,
                                 0x202, 255, actor[0x794]);
            if (effect) {
                fn_800EA618(effect + 0x250, actor, -1);
                *(unsigned int *)(effect + 0x7A8) &= ~1U;
                *(float *)(effect + 0x80) = *(float *)(effect + 0x7C) =
                    *(float *)(effect + 0x78) = 0.75f;
            }
            *(void **)(actor + 0xFAC) = effect;
        } while (0);
        remaining = --*(short *)(lbl_803381B0 + 0xFE);
        if (remaining <= 0) {
            effect = *(void **)(actor + 0x1080);
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                --*(unsigned short *)(effect + 0x226);
            }
            *(void **)(actor + 0x1080) = 0;
            effect = *(void **)(actor + 0x1084);
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                --*(unsigned short *)(effect + 0x226);
            }
            *(void **)(actor + 0x1084) = 0;
            effect = *(void **)(actor + 0x1088);
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                --*(unsigned short *)(effect + 0x226);
            }
            {
                unsigned char *context = lbl_803381B0;
                *(void **)(actor + 0x1088) = 0;
                *(short *)(context + 0xFE) = 0;
            }
        } else {
            if (remaining > 99)
                count = 99;
            else
                count = remaining;
            effect = *(void **)(actor + 0x1084);
            if (effect && *(unsigned short *)(effect + 0x222) != count / 10 + 0x7F) {
                effect[0xC9] = 1;
                --*(unsigned short *)(effect + 0x226);
                effect[0xA4] = 1;
                position[0] = 124.0f;
                position[1] = 426.0f;
                position[2] = 0.0f;
                effect = fn_800C5228(count / 10 + 0x7F, 8, position, 0xE);
                if (effect) {
                    fn_8010EC3C(effect, 1);
                    *(float *)(effect + 0x98) = 0.5f;
                }
                *(void **)(actor + 0x1084) = effect;
            }
            effect = *(void **)(actor + 0x1088);
            if (effect && *(unsigned short *)(effect + 0x222) != count % 10 + 0x7F) {
                effect[0xC9] = 1;
                --*(unsigned short *)(effect + 0x226);
                effect[0xA4] = 1;
                position[0] = 140.0f;
                position[1] = 426.0f;
                position[2] = 0.0f;
                effect = fn_800C5228(count % 10 + 0x7F, 8, position, 0xE);
                if (effect) {
                    fn_8010EC3C(effect, 1);
                    *(float *)(effect + 0x98) = 0.5f;
                }
                *(void **)(actor + 0x1088) = effect;
            }
        }
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x200U;
        *(float *)(actor + 0x1108) = 0.0f;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x5E, 0, 1, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x200U;
        actor[0x93] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) {
            if (++actor[0x93] == 4) {
                if (actor[0x7E7]) fn_80129D10(0, 0x12);
                else fn_80129D10(0, 0x21);
            }
        }
        if (*(void **)(actor + 0xFAC) == 0) actor[0x92] = 5;
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x200) actor[0x92] = 4;
        break;
    case 4:
        fn_800E348C(actor, 0x5F, 0, 0, 0);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) &= ~0x200U;
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor)) {
            fn_8010F73C(actor, 0xA, 7);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f &&
                actor[0x7E7] == 0)
                actor[0x7E7] |= 1;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0) fn_800FE8C0(actor, 1, 0xF);
                else fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7] != 0) fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8010B58C(unsigned char *actor)
{
    extern unsigned int lbl_8026E958[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FF638(void *, int);
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    unsigned int input = lbl_8026E954[0];

    if (!(input & 0x100) || !actor[0x10E4]) {
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
            if (actor[0x7E7] == 0)
                fn_800FE8C0(actor, 1, 15);
            else
                fn_800FE8D8(actor, 1, 15, 0, 1);
        } else {
            if (actor[0x7E7] != 0)
                fn_800FE8D8(actor, 1, 15, 0, 1);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        return;
    }
    if (input & 0x01010001) {
        *(float *)(actor + 0x2EC) = 3.1415927f;
        *(float *)(actor + 0x7F0) += step * 0.8f;
        if (*(float *)(actor + 0x7F0) >= 8.0f)
            *(float *)(actor + 0x7F0) = 8.0f;
    } else if (input & 0x02020002) {
        *(float *)(actor + 0x2EC) = 0.0f;
        *(float *)(actor + 0x7F0) += step * 0.8f;
        if (*(float *)(actor + 0x7F0) >= 8.0f)
            *(float *)(actor + 0x7F0) = 8.0f;
    }
    *(float *)(actor + 0x7F0) -= step * 0.2f;
    if (*(float *)(actor + 0x7F0) < 0.0f)
        *(float *)(actor + 0x7F0) = 0.0f;
    if ((lbl_8026E958[0] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (actor[0x7E7] == 0) {
            fn_800FF638(actor, 0);
            return;
        } else if ((actor[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                   (!(*(unsigned int *)(actor + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
            fn_800FF638(actor, 1);
            return;
        }
    }
    if (fn_800FFF8C(actor) || fn_80100D68(actor) || fn_80105D04(actor))
        return;
    fn_8010AF28(actor);
}

void fn_8010B7C4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800F9D48(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80203718[], lbl_8020371C[], lbl_80203720[], lbl_80203724[];
    extern const float lbl_80203728[], lbl_8020372C[], lbl_80203730[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);

    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_80203718[0]);
    while (*(float *)(actor + 0x70) >= lbl_8020371C[0])
        *(float *)(actor + 0x70) -= lbl_80203720[0];
    while (*(float *)(actor + 0x70) <= lbl_80203724[0])
        *(float *)(actor + 0x70) += lbl_80203720[0];

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x4A, 0, 1, 4);
        *(short *)(actor + 0x10FC) = 0;
        *(short *)(actor + 0x10FE) = 0;
        fn_800F9D48(actor);
        actor[0x796] = 0;
        actor[0x92] = 1;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7F0), *(float *)(actor + 0x2EC));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) && actor[0x7E7] == 0 &&
            *(float *)(actor + 0x7EC) <= lbl_80203728[0]) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + lbl_8020372C[0])
                fn_800FE8C0(actor, 1, 0xF);
            else
                fn_800FE8C0(actor, 1, 0);
        } else {
            *(float *)(actor + 0x7EC) = step * lbl_80203730[0];
        }
        break;
    }
}

void fn_8010B988(void) {
}

void fn_8010B98C(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x74, 0, 0x10, 2);
        *(short *)(actor + 0x10D2) = 0;
        *(short *)(actor + 0x10D4) = 0;
        *(float *)(actor + 0x10D8) = 0.0f;
        actor[0x796] = 0;
        fn_8010F73C(actor, 0xB, 8);
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            fn_8010F73C(actor, 0xA, 7);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 0xF);
                else
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7] != 0)
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8010BAB0(void) {
}

void fn_8010BAB4(unsigned char *actor)
{
    extern unsigned char lbl_80337690;
    extern unsigned char lbl_802230B8[][28][2];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern int fn_80192A6C(void);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);

    switch (actor[0x92]) {
    case 0:
        if (lbl_80337690 == 0)
            fn_800E348C(actor, 0x4D, 0, 0x10, 1);
        if (lbl_80337690 == 1)
            fn_800E348C(actor, 0x4C, 0, 0x10, 1);
        if (lbl_80337690 == 2)
            fn_800E348C(actor, 0x44, 0, 0x10, 1);
        if (++lbl_80337690 > 2)
            lbl_80337690 = 0;
        *(short *)(actor + 0x10D2) = 0;
        *(short *)(actor + 0x10D4) = 0;
        *(float *)(actor + 0x10D8) = 0.0f;
        actor[0x796] = 0;
        fn_8010F73C(actor, 0xB, 8);
        actor[0x2BF] = 1;
        actor[0x2AC] = lbl_802230B8[fn_80192A6C()][11][0];
        actor[0x2B4] = lbl_802230B8[fn_80192A6C()][13][0];
        {
            unsigned int random = (unsigned char)((unsigned int)fn_8019D630() % 10);
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0x524B0) |= 2;
            *(unsigned int *)(context + 0x524AC) = random + 5;
        }
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            fn_8010F73C(actor, 0xA, 7);
            actor[0x2BF] = 1;
            actor[0x2AC] = lbl_802230B8[fn_80192A6C()][11][0];
            actor[0x2B4] = lbl_802230B8[fn_80192A6C()][11][0];
            *(unsigned int *)(lbl_803381B0 + 0x524AC) = 0;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 0xF);
                else
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7] != 0)
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
            fn_800FE8C0(actor, 1, 0x1E);
        }
        break;
    }
}

void fn_8010BD10(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[0x8C - 0x68];
        unsigned int bits8c;
        unsigned char pad90[2];
        unsigned char state;
        unsigned char pad93[0x2D4 - 0x93];
        float floor;
        unsigned char pad2d8[0x7E7 - 0x2D8];
        unsigned char flag7e7;
        int value7e8;
        float value7ec;
        float value7f0;
        unsigned char pad7f4[0x830 - 0x7F4];
        unsigned char flag830;
        unsigned char pad831[0x10D2 - 0x831];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[2];
        float value10d8;
        unsigned char pad10dc[0x10FC - 0x10DC];
        short value10fc;
        short value10fe;
        float value1100;
        unsigned char pad1104[0x28A0 - 0x1104];
        float value28a0;
        short value28a4;
        signed char flag28a6;
        signed char flag28a7;
        unsigned char pad28a8[0x28F6 - 0x28A8];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * p->value1100;

    switch (p->state) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800E348C(actor, 0xA, 0, 1, 1);
        fn_800FE634(actor, 0);
        p->value28f6 = 1;
        fn_800D73B8(0);
        p->flag7e7 = 0;
        p->value7e8 = 0;
        p->value7f0 = p->value7ec = 0.0f;
        p->value10d4 = p->value10d2 = p->value10fe = p->value10fc = 0;
        p->flag28a7 = p->flag28a6 = p->value28a4 = p->value10d8 = 0;
        p->value28a0 = 1.0f;
        p->flag830 = 0;
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) &= ~0x40000000U;
            *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        }
        p->state = 1;
        p->bits8c &= ~0x02000000U;
        /* Fall through. */
    case 1:
        p->value7ec = step * 1.8f;
        if (fn_800E36CC(actor)) {
            p->flag830 = 0;
            if (p->height > p->floor + 20.0f) {
                if (!p->flag7e7)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                if (p->flag7e7)
                    fn_800FE8D8(actor, 1, 15, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_8010BEC0(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    typedef struct {
        unsigned char pad0[0x8C];
        unsigned int bits8c;
        unsigned char pad90[2];
        unsigned char state;
        unsigned char pad93[0x7EC - 0x93];
        float value7ec;
        float value7f0;
        unsigned char pad7f4[0x830 - 0x7F4];
        unsigned char flag830;
        unsigned char pad831[0x10D2 - 0x831];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[2];
        float value10d8;
        unsigned char pad10dc[0x10FC - 0x10DC];
        short value10fc;
        short value10fe;
        float value1100;
        unsigned char pad1104[0x28A0 - 0x1104];
        float value28a0;
        short value28a4;
        signed char flag28a6;
        signed char flag28a7;
        unsigned char pad28a8[0x28F6 - 0x28A8];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * p->value1100;

    switch (p->state) {
    case 0:
        fn_80129D10(0, 0x1B);
        fn_800E348C(actor, 0xB, 0, 1, 1);
        fn_800FE634(actor, 0);
        p->value28f6 = 1;
        fn_800D73B8(0);
        p->value7f0 = p->value7ec = 0.0f;
        p->value10d4 = p->value10d2 = p->value10fe = p->value10fc = 0;
        p->flag28a7 = p->flag28a6 = p->value28a4 = p->value10d8 = 0;
        p->value28a0 = 1.0f;
        p->flag830 = 0x80;
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) &= ~0x40000000U;
            *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        }
        p->state = 1;
        p->bits8c &= ~0x02000000U;
    case 1:
        p->value7ec = step * 1.8f;
        if (fn_800E36CC(actor)) {
            p->flag830 = 0;
            fn_800FE8D8(actor, 1, 15, 0, 1);
        }
        break;
    }
}

void fn_8010C010(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern void fn_8019BF80(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_80203760[], lbl_80203764[], lbl_80203768[];
    extern const float lbl_8020376C[], lbl_80203770[], lbl_80203774[];
    extern const float lbl_80203778[], lbl_8020377C[], lbl_80203780[];
    extern const float lbl_80203784[], lbl_80203788[];
    typedef struct {
        unsigned char pad0[0x64 - 0x0];
        float y;
        float z;
        unsigned char pad6c[0x70 - 0x6C];
        float angle;
        unsigned char pad74[0x8C - 0x74];
        unsigned int flags;
        unsigned char pad90[0x92 - 0x90];
        unsigned char phase;
        unsigned char pad93[0x94 - 0x93];
        unsigned char kind;
        unsigned char pad95[0x2D4 - 0x95];
        float ground;
        unsigned char pad2d8[0x2EC - 0x2D8];
        float direction;
        unsigned char pad2f0[0x7A8 - 0x2F0];
        unsigned int bits7a8;
        unsigned char pad7ac[0x7B4 - 0x7AC];
        float speed;
        unsigned char pad7b8[0x7E7 - 0x7B8];
        unsigned char airborne;
        unsigned int bits7e8;
        float velocity;
        float value7f0;
        unsigned char pad7f4[0x828 - 0x7F4];
        float target_z;
        unsigned char pad82c[0x830 - 0x82C];
        unsigned char flag830;
        unsigned char pad831[0x10D2 - 0x831];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[0x10D8 - 0x10D6];
        float value10d8;
        unsigned char pad10dc[0x10FC - 0x10DC];
        short value10fc;
        short value10fe;
        float scale;
        unsigned char pad1104[0x111A - 0x1104];
        short value111a;
        short value111c;
        unsigned char pad111e[0x28A0 - 0x111E];
        float value28a0;
        short value28a4;
        signed char flag28a6;
        signed char flag28a7;
        unsigned char pad28a8[0x28F6 - 0x28A8];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * p->scale;

    switch (p->phase) {
    case 0:
        fn_80129D10(0, 0x1B);
        fn_800E348C(actor, 0x45, 0, 4, 1);
        fn_800FE634(actor, 0);
        p->value28f6 = 1;
        fn_800D73B8(0);
        if (p->z >= p->target_z)
            p->direction = lbl_80203760[0];
        else
            p->direction = 0.0f;
        p->bits7e8 = 0x80000100;
        p->value10d4 = p->value10d2 = p->value10fe = p->value10fc = 0;
        p->flag28a7 = p->flag28a6 = p->value28a4 = 0;
        p->velocity = lbl_80203768[0];
        p->airborne = 1;
        p->value10d8 = p->value7f0 = 0.0f;
        p->value28a0 = lbl_8020376C[0];
        p->flag830 = 0x80;
        p->speed = lbl_80203770[0];
        fn_8019BF80(10);
        p->flags &= ~0x02000000U;
        p->phase++;
    case 1:
        p->velocity += step * lbl_80203774[0];
        if (fn_800E36CC(actor))
            p->phase++;
        break;
    case 2:
        fn_800E348C(actor, 0x46, 0, 4, 1);
        p->phase++;
    case 3:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x800) &&
            (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x00800000) &&
            p->y <= p->ground + lbl_80203778[0]) {
            fn_800FE8C0(actor, 1, 0x1D);
            return;
        }
        if (p->y <= p->ground &&
            p->airborne == 0 && p->velocity <= 0.0f) {
            if (p->kind == 4)
                fn_8019BF80(8);
            p->phase++;
        }
        break;
    case 4:
        fn_80129D10(0, 0x4B);
        fn_800E348C(actor, 0x38, 0, 4, 1);
        p->phase++;
    case 5:
        if (fn_800E36CC(actor)) {
            p->value111a = 180;
            p->value111c = 0;
            p->bits7a8 |= 0x10000000;
            p->flags |= 0x10;
            p->flags &= ~0x700U;
            p->bits7a8 |= 0x10;
            fn_800FE8C0(actor, 1, 0x16);
        }
        break;
    }
    p->angle += fn_800E93E8(p->angle, p->direction, step * lbl_8020377C[0]);
    while (p->angle >= lbl_80203760[0])
        p->angle -= lbl_80203780[0];
    while (p->angle <= lbl_80203784[0])
        p->angle += lbl_80203780[0];
    p->speed += step * lbl_80203788[0];
    if (p->speed > 0.0f)
        p->speed = 0.0f;
    fn_800FE808(actor, p->speed * step, p->direction);
}

void fn_8010C3DC(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_8019BF80(int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E958[];
    typedef struct ActionActor {
        unsigned char pad0[0x64];
        float y;
        float z;
        unsigned char pad6c[0x20];
        unsigned int flags;
        unsigned char pad90[0x2];
        unsigned char phase;
        unsigned char timer;
        unsigned int action;
        unsigned char pad98[0xC];
        float angle;
        unsigned char pada8[0x73F];
        unsigned char flag7e7;
        unsigned int bits7e8;
        float value7ec;
        float value7f0;
        unsigned char pad7f4[0x3C];
        signed char flag830;
        unsigned char pad831[0x77F];
        struct ActionActor * link;
        unsigned char padfb4[0x11E];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[0x2];
        float value10d8;
        unsigned char pad10dc[0x4];
        short count;
        unsigned char pad10e2[0x1A];
        short value10fc;
        short value10fe;
        unsigned char pad1100[0x17A0];
        float value28a0;
        short value28a4;
        unsigned char flag28a6;
        unsigned char flag28a7;
        unsigned char pad28a8[0x4E];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    unsigned char *state = actor + 0xCC;
    ActionActor *linked = p->link;
    float dz, dy;
    unsigned int action;

    switch (p->phase) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800E348C(actor, 0x48, 0, 1, 2);
        fn_800FE634(actor, 0);
        p->flag7e7 = 0;
        p->flag830 = p->bits7e8 = p->value10d4 = 0;
        p->value10d8 = p->value7f0 = p->value7ec = 0.0f;
        p->value28f6 = 1;
        p->value10d4 = p->bits7e8 = p->value10d2 = p->value10fe = p->value10fc = 0;
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) &= ~0x40000000U;
            *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        }
        p->count = 10;
        p->angle = 180.0f;
        p->flags |= 0x02000000;
        fn_8019BF80(2);
        p->phase++;
    case 1:
        if (lbl_8026E958[0] & 0x0F0F000F) {
            p->timer = 7;
            (p->count)--;
        }
        if (p->timer) {
            p->timer--;
            *(unsigned short *)(state + 0xC) |= 4;
        } else {
            *(unsigned short *)(state + 0xC) &= ~4;
        }
        if (p->count <= 0)
            p->phase = 2;
        if (fn_800E36CC(actor)) {
            if (p->count <= 0 || !p->flag28a6)
                p->phase = 2;
        }
        if (!linked || (linked->flags & 3) != 3) {
            p->phase = 2;
            break;
        }
        action = linked->action & 0xFF0000FF;
        if (action == 0x10000003 || action == 0x15000003 || action == 0xA4000003)
            break;
        dz = linked->z - p->z;
        if (dz < 0.0f) dz = -dz;
        dy = linked->y - p->y;
        if (dy < 0.0f) dy = -dy;
        if (dz >= 180.0f || dy >= 140.0f) {
            p->phase = 2;
            break;
        }
        p->y = linked->y;
        break;
    case 2:
        fn_800E348C(actor, 0x47, 0, 0, 2);
        p->flags &= ~0x02000000U;
        if (fn_8019D630() & 1)
            fn_80129D10(0, 0x2F);
        p->flag28a7 = p->flag28a6 = p->value28a4 = 0;
        p->value28a0 = 1.0f;
        fn_8019BF80(6);
        p->phase++;
    case 3:
        if (fn_800E36CC(actor)) {
            p->flag830 = 0;
            if (p->flag7e7)
                fn_800FE8D8(actor, 1, 15, 0, 1);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8010C714(unsigned char *actor, int kind)
{
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, float *);
    float position[3];
    unsigned char *effect;
    float *velocity;
    unsigned char variant;
    position[0] = *(float *)(actor + 0x60);
    position[1] = fn_8019D6A4() * 100.0f + *(float *)(actor + 0x64) + 50.0f;
    position[2] = fn_8019D6A4() * 100.0f + *(float *)(actor + 0x68);
    effect = fn_800C513C(kind, 15, position);
    if (effect) {
        velocity = (float *)(effect + 0x114);
        *(unsigned int *)(effect + 0x248) |= 0x40000;
        variant = actor[0x794];
        *(unsigned int *)(effect + 0xd0) |= 0x2000;
        effect[0x24c] = variant;
        *(float *)(effect + 0x5c) = fn_8019D704() * 2.0f + 12.0f;
        if (*(float *)(actor + 0x70) >= 1.5707964f) {
            *(unsigned int *)(effect + 0xd0) |= 4;
            *(float *)(effect + 0x60) = 4.0f;
        } else {
            *(float *)(effect + 0x60) = -4.0f;
        }
        *(float *)(effect + 0x60) += fn_8019D704() * 2.0f;
        if (fn_8019D630() & 1)
            *(float *)(effect + 0x60) = -*(float *)(effect + 0x60);
        *(float *)(effect + 0x98) = 1.1f;
        *(float *)(effect + 0x70) = 1.8f;
        velocity[0] = *(float *)(effect + 0x58);
        velocity[1] = *(float *)(effect + 0x5c);
        velocity[2] = *(float *)(effect + 0x60);
    }
}

void fn_8010C870(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern void fn_8010C714(unsigned char *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct {
        unsigned char pad0[0x6C];
        float rotationX;
        float rotationY;
        unsigned char pad74[0x18];
        unsigned int flags;
        unsigned char pad90[0x2];
        unsigned char state;
        unsigned char pad93[0x259];
        float rotationSaved;
        unsigned char pad2f0[0x4B8];
        unsigned int flags7a8;
        unsigned char pad7ac[0x3B];
        unsigned char flag7e7;
        unsigned int flags7e8;
        float value7ec;
        float value7f0;
        unsigned char pad7f4[0x3C];
        unsigned char flag830;
        unsigned char pad831[0x8A1];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[0x2];
        float value10d8;
        unsigned char pad10dc[0x20];
        short value10fc;
        short value10fe;
        float value1100;
        unsigned char pad1104[0x16];
        short value111a;
        short value111c;
        unsigned char pad111e[0x17D8];
        short value28f6;
    } RecoveryActor;
    RecoveryActor *p = (RecoveryActor *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * p->value1100;

    switch (p->state) {
    case 0:
        fn_80129D10(1, 0x26);
        switch (fn_8019D630() & 3) {
        case 0: fn_80129D10(1, 0x17); break;
        case 1: fn_80129D10(1, 0x18); break;
        case 2: fn_80129D10(1, 0x19); break;
        case 3: fn_80129D10(1, 0x17); break;
        }
        fn_800E348C(actor, 10, 0, 1, 1);
        fn_800FE634(actor, 0);
        p->value28f6 = 1;
        fn_800D73B8(0);
        p->flags7e8 = 0;
        p->value7f0 = p->value7ec = 0.0f;
        p->flag7e7 = 0;
        p->value10d4 = p->value10d2 = p->value10fe = p->value10fc = 0;
        p->value10d8 = 0.0f;
        p->flag830 = 0x80;
        p->rotationY = p->rotationSaved = p->rotationX = 0.0f;
        fn_8010C714(actor, (fn_8019D630() & 3) + 0xC6);
        p->flags &= ~0x02000000U;
        p->state++;
    case 1:
        if (fn_800E36CC(actor)) {
            unsigned int bits = p->flags7a8 | 0x10000010;
            p->flag830 = 0;
            p->value111a = 180;
            p->value111c = 0;
            p->flags |= 0x10;
            p->flags &= ~0x700U;
            p->flags7a8 = bits;
            fn_800FE8C0(actor, 1, 0x17);
        }
        break;
    }
    p->value7ec = step * 1.8f;
}

void fn_8010CA54(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8019BF80(int);
    extern void fn_800F9DD4(int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E958[];
    extern const float lbl_802037C4[], lbl_802037C8[], lbl_802037CC[], lbl_802037D0[];
    extern const float lbl_802037D4[], lbl_802037D8[], lbl_802037DC[], lbl_802037E0[];
    extern const float lbl_802037E4[], lbl_802037E8[];
    typedef union {
        struct { float x, y, z; };
        unsigned int words[3];
    } Vector;
    typedef struct ActionActor {
        unsigned char pad0[0x60];
        float x, y, z;
        Vector rotation;
        unsigned char pad78[0x14];
        unsigned int flags;
        unsigned char state, substate, phase, timer;
        unsigned char pad94[0x1C8];
        Vector origin;
        unsigned char pad268[0x84];
        float direction;
        unsigned char pad2f0[0x4B8];
        unsigned int bits7a8;
        unsigned char pad7ac[8];
        float speed;
        unsigned char pad7b8[0x2F];
        unsigned char airborne;
        unsigned int bits7e8;
        float velocity, value7f0;
        unsigned char pad7f4[0x3C];
        unsigned char flag830;
        unsigned char pad831[0x77F];
        struct ActionActor *link;
        unsigned char padfb4[0x11E];
        short value10d2, value10d4;
        unsigned char pad10d6[2];
        float value10d8;
        unsigned char pad10dc[4];
        short count;
        unsigned char pad10e2[0x1A];
        short value10fc, value10fe;
        unsigned char pad1100[0x17A0];
        float value28a0;
        short value28a4;
        unsigned char flag28a6, flag28a7;
        unsigned char pad28a8[0x4E];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    float matrix[12];
    Vector movement, rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    ActionActor *linked = p->link;

    switch (p->phase) {
    case 0: {
        unsigned int flags;
        do {
            fn_80129D10(0, 0x19);
            {
                register int arg asm("r7") = 0;
                fn_800F93A4(actor, 0x70, 0, 0x400, 0);
            }
            fn_800FE634(actor, 0);
            { register short spanning asm("r0") = 1; }
        } while (0);
        {
            register int zero asm("r3") = 0;
            p->value28f6 = 1;
            fn_800D73B8(0);
        }
        flags = p->flags | 0x02000000;
        p->bits7a8 &= ~1U;
        p->airborne = 0;
        p->bits7e8 = 0;
        p->value7f0 = p->velocity = lbl_802037C4[0];
        p->value10d4 = p->value10d2 = p->value10fe = p->value10fc = 0;
        p->value10d8 = lbl_802037C4[0];
        p->flag28a7 = p->flag28a6 = p->value28a4 = 0;
        p->value28a0 = lbl_802037C8[0];
        p->flags = flags;
        p->flag830 = 0x80;
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xA78) &= ~0x40000000U;
            *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        }
        if (linked->rotation.y < lbl_802037CC[0]) {
            p->rotation.y = p->direction = lbl_802037D0[0];
            linked->rotation.y = lbl_802037C4[0];
        } else {
            p->rotation.y = p->direction = lbl_802037C4[0];
            linked->rotation.y = lbl_802037D0[0];
        }
        fn_8019BF80(12);
        p->count = 10;
        p->z = linked->z;
        p->phase++;
        p->timer = 0;
    }
    case 1:
        goto waiting;
    case 2:
        fn_800F93A4(actor, 0x71, 0, 0x401, 0);
        if (linked->rotation.y < lbl_802037CC[0]) {
            p->rotation.y = p->direction = lbl_802037D0[0];
            linked->rotation.y = lbl_802037C4[0];
        } else {
            p->rotation.y = p->direction = lbl_802037C4[0];
            linked->rotation.y = lbl_802037D0[0];
        }
        p->z = linked->z;
        p->phase++;
    case 3:
        if (lbl_8026E958[0] & 0x0F0F000F)
            p->count--;
        if (fn_800E36CC(actor)) {
            if (p->count <= 0) {
                p->phase++;
            } else {
                p->phase = 2;
                if (++p->timer > 1) {
                    fn_800F9DD4(100);
                    if (*(short *)(lbl_803381B0 + 0xE4) <= 0)
                        p->phase = 4;
                    else
                        p->timer = 0;
                }
            }
        }
        p->y = linked->y;
        p->velocity = step * lbl_802037D4[0];
        if (linked->state == 2) {
            if (linked->rotation.y < lbl_802037CC[0]) {
                p->rotation.y = p->direction = lbl_802037D0[0];
                linked->rotation.y = lbl_802037C4[0];
            } else {
                p->rotation.y = p->direction = lbl_802037C4[0];
                linked->rotation.y = lbl_802037D0[0];
            }
            p->z = linked->z;
            goto release;
        }
        break;
    case 4:
        fn_800F93A4(actor, 0x72, 0, 0x10, 0);
        if (linked->rotation.y < lbl_802037CC[0]) {
            p->rotation.y = p->direction = lbl_802037D0[0];
            linked->rotation.y = lbl_802037C4[0];
        } else {
            p->rotation.y = p->direction = lbl_802037C4[0];
            linked->rotation.y = lbl_802037D0[0];
        }
        p->z = linked->z;
        p->phase++;
    case 5:
waiting:
        if (fn_800E36CC(actor))
            p->phase++;
        p->y = linked->y;
        p->velocity = step * lbl_802037D4[0];
        break;
    case 6:
release:
        do {
            {
                register int a6 asm("r6") = 0x80000400;
                register unsigned int a7 asm("r7") = 3;
                register unsigned int a5 asm("r5") = 0;
                fn_800F93A4(actor, 0x45, 0, 0x80000400, 3);
            }
            movement.x = lbl_802037D8[0];
            movement.y = lbl_802037DC[0];
            movement.z = lbl_802037E0[0];
            {
                const unsigned int *src = linked->rotation.words;
                unsigned int *dst = rotation.words;
                register unsigned int word0 asm("r11");
                unsigned int word1;
                unsigned int word2;
                word0 = src[0];
                word1 = src[1];
                word2 = src[2];
                dst[0] = word0;
                dst[1] = word1;
                dst[2] = word2;
            }
            fn_800F89C4(matrix, &rotation);
        } while (0);
        fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
        p->x = linked->x + movement.x;
        p->y = linked->y + movement.y;
        p->z = linked->z + movement.z;
        p->origin.x = linked->x;
        p->origin.y = linked->y;
        p->origin.z = linked->z;
        p->flags &= ~0x02000000U;
        p->bits7a8 |= 1;
        p->bits7e8 = 0x80000100;
        p->velocity = lbl_802037E4[0];
        p->airborne = 1;
        p->value7f0 = lbl_802037C4[0];
        p->speed = lbl_802037E8[0];
        if (linked->rotation.y < lbl_802037CC[0])
            p->rotation.y = p->direction = lbl_802037C4[0];
        else
            p->rotation.y = p->direction = lbl_802037D0[0];
        fn_8019BF80(12);
        fn_800FE8D8(actor, 2, 2, 1, 0);
        if (*(short *)(lbl_803381B0 + 0xE4) <= 0)
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_8010CFB4(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_800FE634(void *, int);
    extern int fn_800E36CC(unsigned char *);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x48, 0, 1, 2);
        fn_80129D10(0, 0x17);
        *(short *)(actor + 0x10D2) = 0;
        *(short *)(actor + 0x10D4) = 0;
        *(float *)(actor + 0x10D8) = 0.0f;
        fn_800FE634(actor, 0);
        *(short *)(actor + 0x28F6) = 1;
        actor[0x796] = 0;
        actor[0x830] = 0;
        *(float *)(actor + 0x7EC) = 0.0f;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        break;
    }
}

void fn_8010D06C(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE634(void *, int);
    extern void fn_800D73B8(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    typedef struct {
        unsigned char pad0[0x92];
        unsigned char state;
        unsigned char pad93[0x61];
        float frame;
        unsigned char padf8[0x6EF];
        unsigned char flag7e7;
        int bits;
        float value7ec;
        float value7f0;
        unsigned char pad7f4[0x3C];
        unsigned char flag830;
        unsigned char pad831[0x8A1];
        short value10d2;
        short value10d4;
        unsigned char pad10d6[0x2];
        float value10d8;
        unsigned char pad10dc[0x20];
        short value10fc;
        short value10fe;
        unsigned char pad1100[0x17A0];
        float value28a0;
        short value28a4;
        unsigned char flag28a6;
        unsigned char flag28a7;
        unsigned char pad28a8[0x4E];
        short value28f6;
    } ActionActor;
    ActionActor *p = (ActionActor *)actor;
    switch (p->state) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800E348C(actor, 10, 0, 1, 1);
        fn_800FE634(actor, 0);
        p->value28f6 = 1;
        fn_800D73B8(0);
        p->bits = 0;
        p->value7ec = 0.0f;
        p->value7f0 = 0.0f;
        p->flag7e7 = 0;
        p->value10fc = 0;
        p->value10fe = 0;
        p->value10d2 = 0;
        p->value10d4 = 0;
        p->flag28a6 = 0;
        p->flag28a7 = 0;
        p->value10d8 = 0.0f;
        p->value28a4 = 0;
        p->value28a0 = 1.0f;
        p->flag830 = 0;
        p->state++;
    case 1:
        fn_800E36CC(actor);
        if (p->frame >= 14.0f)
            p->state++;
        break;
    case 2:
        fn_800E348C(actor, 0x47, 5, 0x80000010, 2);
        p->flag830 = 0;
        fn_800FE8C0(actor, 2, 6);
        break;
    }
}

void fn_8010D1B8(void) {
}

void fn_8010D1BC(void) {
}

void fn_8010D1C0(void)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80226390[][0x2C];
    extern void fn_8019D3E8(void *);
    extern void *fn_800E2DF8(int, int);
    extern int fn_801A4FD4(void *, void *, void *, void *, void *);
    extern void fn_8010F5F8(void *);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *setup = lbl_80226390[(signed char)lbl_803381B0[0x15D]];
    unsigned char *resource;
    unsigned char *effect;
    unsigned char *context;

    fn_8019D3E8(player);
    resource = fn_800E2DF8(0, *(int *)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0x14));
    *(void **)(player + 0x77C) = resource;
    fn_801A4FD4(player, setup, *(void **)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0x14),
        *(void **)(lbl_803381B0 + 0x5AC), *(void **)(resource + 0xC));
    context = lbl_803381B0;
    *(float *)(player + 0x184) = 0.0f;
    *(float *)(player + 0x188) = *(float *)(context + 0x150);
    *(float *)(player + 0x18C) = *(float *)(context + 0x154);
    *(float *)(player + 0x2D4) = *(float *)(context + 0x150);
    *(float *)(player + 0x190) = 0.0f;
    *(float *)(player + 0x194) = *(float *)(context + 0x14C);
    *(float *)(player + 0x198) = 0.0f;
    *(float *)(player + 0x2EC) = *(float *)(context + 0x14C);
    *(float *)(context + 0x52478) = 1.0f;
    if (context[0x15D] != 4)
        fn_8010F5F8(player);
    if (lbl_803381B0[0x15D] == 0)
        *(void **)(player + 0xB28) = fn_800E6EAC(-1, 7, 0, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    if (lbl_803381B0[0x15D] == 6)
        *(void **)(player + 0xB28) = fn_800E6EAC(-1, 7, 6, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    if (lbl_803381B0[0x15D] == 7)
        *(void **)(player + 0xB28) = fn_800E6EAC(-1, 7, 7, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    if (lbl_803381B0[0x15D] == 8) {
        effect = fn_800F47C8(-1, 7, 0x49, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        if (effect)
            fn_800EA618(effect + 0x250, player, 2);
        effect = fn_800F47C8(-1, 7, 0x4A, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        if (effect)
            fn_800EA618(effect + 0x250, player, 1);
    }
    fn_800FE8C0(player, 0, 0);
}

void fn_8010D424(int mode)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern void (*lbl_802268E8[])(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern unsigned char lbl_80227048[], lbl_80227080[], lbl_802270B8[], lbl_80226FD8[];
    extern unsigned char lbl_80226A98[], lbl_80226A60[], lbl_80226B40[], lbl_80226B78[];
    extern unsigned char lbl_80226B08[], lbl_80226BE8[], lbl_80226BB0[];
    extern const float lbl_80203B38[], lbl_80203B3C[], lbl_80203B40[], lbl_80203B44[];
    extern const float lbl_80203B48[], lbl_80203B4C[], lbl_80203B50[], lbl_80203B54[];
    extern const float lbl_80203B58[], lbl_80203B5C[], lbl_80203B60[], lbl_80203B64[], lbl_80203B68[];
    typedef struct { float x, y, z; } Vector;
    Vector vector;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float scale = step * *(float *)(player + 0x1100);

    if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x02000000)
        return;
    if (mode)
        *(unsigned int *)(player + 0x8C) |= 0x00400000;
    else
        *(unsigned int *)(player + 0x8C) &= ~0x00400000;
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        player[0x15B] = 0;
    if (player[0x15B] == 0) {
        if (!(*(unsigned int *)(player + 0x7A8) & 0x20)) {
            *(unsigned int *)(player + 0x174) &= ~0x00300000;
            if (player[0x7E7]) {
                float ceiling = *(float *)(player + 0x2E0) - lbl_80203B38[0];
                if (*(float *)(player + 0x64) > ceiling) {
                    *(float *)(player + 0x260) = ceiling;
                    *(unsigned int *)(player + 0x174) |= 0x00200000;
                    *(float *)(player + 0x64) = ceiling;
                }
            } else {
                if (*(float *)(player + 0x64) > *(float *)(player + 0x2E0)) {
                    *(float *)(player + 0x260) = *(float *)(player + 0x2E0);
                    *(unsigned int *)(player + 0x174) |= 0x00200000;
                    *(float *)(player + 0x64) = *(float *)(player + 0x2E0);
                }
            }
            if (lbl_803381B0[0x160] == 8 && *(float *)(player + 0x7EC) < lbl_80203B3C[0]) {
                if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) || (lbl_8026E954[0] & 0x0C040004))
                    *(float *)(player + 0x7EC) -= scale * lbl_80203B40[0];
                else if (!player[0x10E4])
                    *(float *)(player + 0x7EC) -= scale * lbl_80203B40[0];
                else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) {
                    if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01020000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B44[0];
                    else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010C0000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B44[0];
                    else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010F0000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B44[0];
                    else
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B40[0];
                } else {
                    if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01020000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B48[0];
                    else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010C0000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B48[0];
                    else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010F0000)
                        *(float *)(player + 0x7EC) -= scale * lbl_80203B48[0];
                    else
                        *(float *)(player + 0x7EC) -= (scale * lbl_80203B40[0]) * lbl_80203B4C[0];
                }
            } else {
                float decrement = scale * lbl_80203B40[0];
                *(float *)(player + 0x7EC) -= decrement;
            }
            if (*(unsigned int *)(player + 0x174) & 0x400) {
                float decrement = scale * lbl_80203B50[0];
                *(float *)(player + 0x7EC) -= decrement;
            }
            if (*(unsigned int *)(player + 0x174) & 0x200) {
                *(float *)(player + 0x7EC) += scale * lbl_80203B54[0];
                if (*(float *)(player + 0x7EC) < lbl_80203B58[0])
                    *(float *)(player + 0x7EC) = lbl_80203B58[0];
            } else {
                if (lbl_803381B0[0x160] == 8 && !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) &&
                    !(lbl_8026E954[0] & 0x0C040004) && player[0x10E4]) {
                    if (*(float *)(player + 0x7EC) < lbl_80203B60[0])
                        *(float *)(player + 0x7EC) = lbl_80203B60[0];
                } else {
                    if (*(float *)(player + 0x7EC) < lbl_80203B5C[0])
                        *(float *)(player + 0x7EC) = lbl_80203B5C[0];
                }
            }
            *(float *)(player + 0x64) += *(float *)(player + 0x7EC) * scale;
            if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) != 0x010C0000)
                *(unsigned int *)(player + 0x7A8) &= ~0x40;
            if (*(float *)(player + 0x64) < *(float *)(player + 0x2D4)) {
                if (*(float *)(player + 0x7EC) <= lbl_80203B3C[0]) {
                    if (!(*(unsigned int *)(player + 0x7A8) & 0x40) ||
                        (*(unsigned int *)(player + 0x2FC) & 0xFF000000) != 0x7F000000)
                        goto land;
                } else if ((*(unsigned int *)(player + 0x2FC) & 0xFF000000) != 0x7F000000) {
land:
                    *(unsigned int *)(player + 0x174) |= 0x00100000;
                    *(unsigned int *)(player + 0x7A8) &= ~0x40;
                    {
                        int zero = 0;
                        *(float *)(player + 0x64) = *(float *)(player + 0x260) = *(float *)(player + 0x2D4);
                        *(unsigned int *)(player + 0x7E8) = zero;
                        *(float *)(player + 0x7F0) = *(float *)(player + 0x7EC) = lbl_80203B3C[0];
                        player[0x7E7] = zero;
                    }
                }
            }
        }
        lbl_802268E8[player[0x90]](player);
        if (*(float *)(player + 0x10D8) > lbl_80203B3C[0])
            *(float *)(player + 0x10D8) = fn_800E9F74(*(float *)(player + 0x10D8) + step, 2);
        if (*(float *)(player + 0x10D8) > lbl_80203B64[0]) {
            fn_800F9D48(player);
            *(float *)(player + 0x10D8) = lbl_80203B3C[0];
        }
        if (*(unsigned int *)(player + 0x7A8) & 1)
            *(float *)(player + 0x60) = lbl_80203B3C[0];
    } else if (player[0x15B] == 2) {
        fn_800A28EC(player, 0);
    }
    *(float *)(player + 0x10C8) = lbl_80203B68[0];
    *(float *)(player + 0x10CC) = *(float *)(player + 0x10C4) = lbl_80203B3C[0];
    fn_800067D0(*(signed char *)(player + 0x794), *(unsigned int *)(player + 0x8C) & 0x80000,
        player + 0x60, player + 0x6C, player + 0x10C4, player + 0x10C4, 0, 0);
    vector = *(Vector *)(player + 0x10C4);
    fn_8019D768(&vector.x, (float *)(player + 0x10C4));
    if (!(*(unsigned int *)(player + 0x7A8) & 0x10) && player[0x95] != 3) {
        if (player[0x95] == 2) {
            fn_800DD9A0(player, lbl_80227048);
            fn_800DD9A0(player, lbl_80227080);
            fn_800DD9A0(player, lbl_802270B8);
            fn_800DD9A0(player, lbl_80226FD8);
        } else {
            if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01050000 ||
                (*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010A0000) {
                fn_800DD9A0(player, lbl_80226A98);
            } else {
                fn_800DD9A0(player, lbl_80226A60);
                fn_800DD9A0(player, lbl_80226B40);
                fn_800DD9A0(player, lbl_80226B78);
            }
            if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) != 0x01060000) {
                fn_800DD9A0(player, lbl_80226B08);
                if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01010000) {
                    unsigned int frame = *(float *)(player + 0xF4);
                    if (frame >= 12 && frame <= 32)
                        fn_800DD9A0(player, lbl_80226BE8);
                    if ((frame >= 33 && frame <= 70) || frame <= 11)
                        fn_800DD9A0(player, lbl_80226BB0);
                } else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01040000) {
                    switch (player[0x10D1] & 3) {
                    case 0:
                    case 2:
                        fn_800DD9A0(player, lbl_80226BB0);
                        break;
                    case 1:
                    case 3:
                        fn_800DD9A0(player, lbl_80226BE8);
                        break;
                    }
                } else if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x010A0000 ||
                           (*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01100000 ||
                           (*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01140000) {
                    fn_800DD9A0(player, lbl_80226BE8);
                } else {
                    fn_800DD9A0(player, lbl_80226BE8);
                    fn_800DD9A0(player, lbl_80226BB0);
                }
            }
        }
    }
    if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x02030000 && player[0x92] <= 1)
        *(unsigned int *)(lbl_803381B0 + 0xAA8) |= 0x40000000;
    else
        *(unsigned int *)(lbl_803381B0 + 0xAA8) &= ~0x40000000;
    fn_800DD4C4(player);
}

void fn_8010DBB8(unsigned char *actor)
{
    extern void fn_800FE184(void);
    extern void fn_800FE634(void *, int);
    extern void fn_800FD5D8(void *);
    extern void fn_800DFFE0(void *, void *, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8010EDCC(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8010F614(void *, int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern unsigned char lbl_80226340[], lbl_802268C0[], lbl_80226AD0[], lbl_80227010[];
    extern const float lbl_80203B78[], lbl_80203B7C[], lbl_80203B80[];
    unsigned char *context = lbl_803381B0;
    unsigned char *effect;

    if (*(unsigned int *)(context + 0xD4) & 0x10000000)
        *(unsigned int *)(context + 0x574) |= 0x20000000;
    else
        *(unsigned int *)(context + 0x574) &= ~0x20000000U;
    *(unsigned int *)(lbl_803381B0 + 0xF4) |= 0x60;
    *(unsigned int *)(actor + 0x7A8) = 1;
    *(unsigned int *)(actor + 0xFA8) = 0;
    *(float *)(actor + 0x2E8) = lbl_80203B78[0];
    *(int *)(actor + 0x2904) = -1;
    fn_800FE184();
    fn_800FE634(actor, 0);
    actor[0x10E4] = 1;
    *(void **)(actor + 0xE4) = lbl_80226340;
    fn_800FD5D8(actor);
    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000)
        actor[0x95] = 2;
    if (lbl_803381B0[0xC8C] == 8)
        actor[0x95] = 3;
    if (actor[0x94] == 0 && !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000))
        fn_800DFFE0(actor, lbl_802268C0, 2, lbl_80203B7C[0]);
    if (actor[0x94] == 4) {
        if (actor[0x95] == 3) {
            fn_800FE8C0(actor, 1, 0x1C);
        } else {
            fn_8010EDCC(actor);
            fn_800DD9A0(actor, lbl_80226AD0);
            fn_801A8D30(actor, lbl_80203B80[0]);
            fn_800FE8C0(actor, 1, 0);
        }
        context = lbl_803381B0;
        *(unsigned int *)(actor + 0x17C) &= ~0x00C00000U;
        *(unsigned int *)(actor + 0x17C) &= ~0x001F8000U;
        if (*(signed char *)(context + 0x160) == 0)
            *(unsigned int *)(actor + 0x17C) |= 0x40000;
        else if (*(signed char *)(context + 0x160) == 6)
            *(unsigned int *)(actor + 0x17C) |= 0x20000;
        else if (*(signed char *)(context + 0x160) == 7)
            *(unsigned int *)(actor + 0x17C) |= 0x8000;
        else if (*(signed char *)(context + 0x160) == 8)
            *(unsigned int *)(actor + 0x17C) |= 0x10000;
        fn_800E348C(actor, 0, 0, 0x80000011, 0);
    } else {
        if (actor[0x95] != 3)
            fn_8010EDCC(actor);
        *(unsigned int *)(actor + 0x17C) &= ~0x400U;
        if (actor[0x95] == 3) {
            fn_8010F614(actor, 0, 0, 0);
            actor[0x95] = 3;
            fn_800E348C(actor, 0, 0, 0x80000011, 0);
            fn_800FE8C0(actor, 1, 0x1C);
        } else if (actor[0x95] == 2) {
            effect = fn_800F47C8(-1, 7, 8, 0, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (effect)
                fn_800EA618(effect + 0x250, actor, 1);
            fn_800DD9A0(actor, lbl_80227010);
            fn_800FE8C0(actor, 1, 0x17);
            if (lbl_803381B0[0x160] == 8)
                lbl_803381B0[0x52432] = 0;
        } else {
            fn_800DD9A0(actor, lbl_80226AD0);
            fn_801A8D30(actor, lbl_80203B80[0]);
            fn_8010F614(actor, 0, 0, 0);
            fn_800E348C(actor, 0, 0, 0x80000011, 0);
            fn_800FE8C0(actor, 1, 0);
        }
    }
}

extern void (*lbl_80226908[])(unsigned char *actor);
extern void (*lbl_80226998[])(unsigned char *actor);
extern void fn_800FD6DC(unsigned char *actor);

void fn_8010DF1C(unsigned char *actor)
{
    lbl_80226908[actor[0x91]](actor);
    lbl_80226998[actor[0x91]](actor);
    fn_800FD6DC(actor);
}

extern void (*lbl_80226A28[])(unsigned char *actor);

void fn_8010DF88(unsigned char *actor)
{
    if (actor[0x95] != 2) {
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
    }
    lbl_80226A28[actor[0x91]](actor);
}

void fn_8010DFD4(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void fn_800FE634(void *, int);
    extern void fn_8019BF80(int);
    extern int fn_800FE1AC(void *, int);
    extern void fn_8010F5F8(void *);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800F93F8(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_80203B88[], lbl_80203B8C[], lbl_80203B90[], lbl_80203B94[];
    extern const float lbl_80203B98[], lbl_80203B9C[], lbl_80203BA0[], lbl_80203BA4[];
    extern const float lbl_80203BA8[], lbl_80203BAC[], lbl_80203BB0[], lbl_80203BB4[];
    extern const float lbl_80203BB8[], lbl_80203BBC[], lbl_80203BC0[], lbl_80203BC4[];
    extern const float lbl_80203BC8[], lbl_80203BCC[], lbl_80203BD0[], lbl_80203BD4[];
    typedef struct {
        unsigned char pad0[0x7B4];
        float speed;
        unsigned char pad7b8[0x2F];
        unsigned char airborne;
        unsigned int motion_flags;
        float velocity;
        float lateral;
        unsigned char pad7f4[0x3C];
        unsigned char flag830;
        unsigned char pad831[0x8A1];
        short counter10d2;
        short counter10d4;
        unsigned char pad10d6[0x2];
        float timer10d8;
        unsigned char pad10dc[0x20];
        short counter10fc;
        short counter10fe;
        unsigned char pad1100[0x17A0];
        float timer28a0;
        short counter28a4;
        signed char flag28a6;
        signed char flag28a7;
    } InitialState;
    float position[3], rotation[3];
    float angle;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float scale = step * *(float *)(actor + 0x1100);

    if (!(*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x4000)) {
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x4000;
        return;
    }
    switch (actor[0x92]) {
    case 0: {
        fn_80129D10(0, 0x1B);
        fn_800E348C(actor, 0x45, 0, 4, 1);
        fn_800FE634(actor, 0);
        *(short *)(actor + 0x28F6) = 1;
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2EC) = lbl_80203B88[0];
        else
            *(float *)(actor + 0x2EC) = lbl_80203B8C[0];
        {
            InitialState *p = (InitialState *)actor;
            p->motion_flags = 0x80000100;
            p->counter10d4 = p->counter10d2 = p->counter10fe = p->counter10fc = 0;
            p->flag28a7 = p->flag28a6 = p->counter28a4 = 0;
            p->velocity = lbl_80203B90[0];
            p->airborne = 1;
            p->timer10d8 = p->lateral = lbl_80203B8C[0];
            p->timer28a0 = lbl_80203B94[0];
            p->flag830 = 0x80;
            p->speed = lbl_80203B98[0];
        }
        fn_8019BF80(10);
        if (actor[0x94] != 4 && actor[0x95] == 2) {
            actor[0x92] = 6;
            break;
        }
        actor[0x92]++;
    }
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7EC) += scale * lbl_80203B9C[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x46, 0, 4, 1);
        actor[0x92]++;
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= lbl_80203B8C[0])
            actor[0x92]++;
        break;
    case 4:
        fn_800E348C(actor, 0x38, 0, 4, 1);
        fn_80129D10(0, 0x4B);
        actor[0x92]++;
        /* Fall through. */
    case 5:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 6:
        *(short *)(lbl_803381B0 + 0xE0) = *(short *)(lbl_803381B0 + 0xE2);
        *(short *)(actor + 0x112A) = 0;
        fn_800FE1AC(actor, 1);
        if (actor[0x10E4])
            fn_800E348C(actor, 0x4E, 0, 0, 2);
        else
            fn_800E348C(actor, 0x39, 0, 0, 2);
        if (actor[0x94] != 4 && actor[0x95] == 2)
            fn_8010F5F8(actor);
        else
            fn_8010F73C(actor, 0xB, 8);
        fn_80129D10(0, 0x23);
        effect = *(unsigned char **)(actor + 0x108C);
        if (effect && fn_800C3358(effect, 0x4B)) {
            effect[0xC9] = 1;
            effect[0xA4] = 1;
        }
        {
            int zero = 0;
            *(void **)(actor + 0x108C) = (void *)zero;
            *(float *)(actor + 0xA8) = lbl_80203BA0[0];
            actor[0x92]++;
            actor[0x93] = zero;
        }
        /* Fall through. */
    case 7:
        *(float *)(actor + 0xA8) += scale;
        if (*(float *)(actor + 0xA8) > lbl_80203BA4[0]) {
            effect = fn_800C503C(0x1E4, 1, *(void **)(actor + 0x84), actor[0x93]);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2008;
                *(float *)(effect + 0x98) = lbl_80203BA8[0];
                *(float *)(effect + 0x9C) = lbl_80203BAC[0];
            }
            if (++actor[0x93] > 19)
                actor[0x93] = 0;
            *(float *)(actor + 0xA8) = lbl_80203B8C[0];
        }
        if (fn_800E36CC(actor)) {
            if (actor[0x94] != 4 && actor[0x95] == 2)
                fn_8010F5F8(actor);
            else
                fn_8010F73C(actor, 0xA, 7);
            actor[0x92]++;
        }
        break;
    case 8:
        fn_800E348C(actor, 0x2C, 0, 0, 2);
        if (actor[0x94] != 4 && actor[0x95] == 2)
            fn_8010F5F8(actor);
        else
            fn_8010F73C(actor, 0xA, 9);
        *(short *)(lbl_803381B0 + 0xE4) = 0;
        fn_80129D10(0, 0x58);
        fn_80129D10(0, 0x67);
        *(float *)(actor + 0xA4) = lbl_80203B8C[0];
        actor[0x92]++;
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8C) & 0x80000,
            actor + 0x60, actor + 0x6C, 0, position, rotation, 0);
        angle = fn_800E91BC(position, lbl_803381B0 + 0x19E8);
        *(float *)(actor + 0x70) += fn_800E93E8(rotation[1], angle, scale * lbl_80203BB0[0]);
        while (*(float *)(actor + 0x70) >= lbl_80203B88[0])
            *(float *)(actor + 0x70) -= lbl_80203BB4[0];
        while (*(float *)(actor + 0x70) <= lbl_80203BB8[0])
            *(float *)(actor + 0x70) += lbl_80203BB4[0];
        *(float *)(actor + 0xA4) += scale;
        if (*(float *)(actor + 0xA4) == lbl_80203BBC[0]) {
            effect = fn_800C503C(0x1E4, 1, *(void **)(actor + 0x84), 7);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x2008;
                *(float *)(effect + 0x238) = lbl_80203BA0[0];
                *(float *)(effect + 0x98) = lbl_80203BC0[0];
                *(float *)(effect + 0x9C) = lbl_80203BC4[0];
            }
        }
        if (*(short *)(lbl_803381B0 + 0xE4) < *(short *)(lbl_803381B0 + 0xE6))
            fn_800F93F8(1);
        if (*(float *)(actor + 0xA4) > lbl_80203BC8[0] &&
            *(short *)(lbl_803381B0 + 0xE4) >= *(short *)(lbl_803381B0 + 0xE6)) {
            actor[0x830] = 0;
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xAA4) &= ~0x00200000;
                *(unsigned int *)(context + 0xF4) &= ~0x4000;
            }
            *(short *)(actor + 0x111A) = 0x78;
            *(short *)(actor + 0x111C) = 0xBE;
            *(unsigned int *)(actor + 0x7A8) |= 0x10000010;
            if (actor[0x95] == 2)
                fn_800FE8C0(actor, 1, 0x17);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    if (actor[0x94] != 4 && actor[0x95] == 2)
        *(float *)(actor + 0x7EC) = step * lbl_80203BCC[0];
    if (actor[0x92] <= 5) {
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), scale * lbl_80203BD0[0]);
        while (*(float *)(actor + 0x70) >= lbl_80203B88[0])
            *(float *)(actor + 0x70) -= lbl_80203BB4[0];
        while (*(float *)(actor + 0x70) <= lbl_80203BB8[0])
            *(float *)(actor + 0x70) += lbl_80203BB4[0];
        *(float *)(actor + 0x7B4) += scale * lbl_80203BD4[0];
        if (*(float *)(actor + 0x7B4) > lbl_80203B8C[0])
            *(float *)(actor + 0x7B4) = lbl_80203B8C[0];
        fn_800FE808(actor, *(float *)(actor + 0x7B4) * scale, *(float *)(actor + 0x2EC));
    }
}

void fn_8010E7CC(void) {
}

void fn_8010E7D0(void) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8010E7D4(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_8010E7F4(unsigned char *actor)
{
    extern void fn_800FA450(void *, int);
    extern void fn_80005108(int, int);
    extern int fn_80005378(int, int, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_80003480(void);
    extern void fn_800050EC(int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_80203BD8[], lbl_80203BDC[], lbl_80203BE0[];
    extern const float lbl_80203BE4[], lbl_80203BE8[], lbl_80203BEC[];
    extern const float lbl_80203BF0[], lbl_80203BF4[], lbl_80203BF8[];
    typedef struct { unsigned int words[16]; } Matrix;
    typedef struct {
        Matrix matrix;
        float x, y, z, rx, ry, rz;
        unsigned char pad[12];
    } Frame;
    typedef struct { unsigned char pad[0x112C]; Frame frames[7]; } Playback;
    typedef struct {
        unsigned char pad0[0x9C];
        float scale;
        unsigned char pada0[0xD0 - 0xA0];
        unsigned int flags;
        unsigned char padd4[0x230 - 0xD4];
        float x, y, z;
    } Effect;
    Playback *playback = (Playback *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Effect *effect;

    *(float *)(actor + 0x7EC) = step * *(float *)(actor + 0x1100) * lbl_80203BD8[0];
    switch (actor[0x92]) {
    case 0:
        actor[0x1115] = 3;
        *(short *)(actor + 0x1116) = 7;
        *(unsigned int *)(actor + 0x8C) &= ~0x8000U;
        *(float *)(actor + 0xB0) = lbl_80203BDC[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0xB0) -= step;
        if (*(float *)(actor + 0xB0) > lbl_80203BE0[0])
            break;
        fn_800FA450(actor, 3);
        fn_80005108(2, 1);
        actor[0x92]++;
        /* Fall through. */
    case 2:
        --*(short *)(actor + 0x1116);
        *(Matrix *)(actor + 0xCC) = *(Matrix *)(actor + 0x112C + *(short *)(actor + 0x1116) * 100);
        *(float *)(actor + 0x60) = playback->frames[*(short *)(actor + 0x1116)].x;
        *(float *)(actor + 0x64) = playback->frames[*(short *)(actor + 0x1116)].y;
        *(float *)(actor + 0x68) = playback->frames[*(short *)(actor + 0x1116)].z;
        *(float *)(actor + 0x70) = playback->frames[*(short *)(actor + 0x1116)].ry;
        fn_800E36CC(actor);
        if (*(short *)(actor + 0x1116) <= 0)
            actor[0x92]++;
        break;
    case 3:
        fn_80005378(1, 10, lbl_80203BE4[0]);
        if (*(float *)(actor + 0x2EC) >= lbl_80203BE8[0]) {
            if (actor[0x1115] > 1) {
                effect = fn_800C503C(0x109, 1, *(void **)(actor + 0x84), 0x13);
                if (effect) {
                    effect->flags |= 0x2000;
                    effect->scale = lbl_80203BEC[0];
                    effect->x = lbl_80203BF0[0];
                    effect->z = lbl_80203BF4[0];
                    effect->flags |= 0x8;
                }
            } else {
                effect = fn_800C503C(0x109, 1, *(void **)(actor + 0x84), 0x13);
                if (effect) {
                    effect->flags |= 0x2000;
                    effect->scale = lbl_80203BEC[0];
                    effect->z = lbl_80203BF4[0];
                    effect->flags |= 0xC;
                }
            }
        } else {
            if (actor[0x1115] > 1) {
                effect = fn_800C503C(0x109, 1, *(void **)(actor + 0x84), 0x13);
                if (effect) {
                    effect->flags |= 0x2000;
                    effect->scale = lbl_80203BEC[0];
                    effect->x = lbl_80203BF0[0];
                    effect->flags |= 0x8;
                }
            } else {
                effect = fn_800C503C(0x109, 1, *(void **)(actor + 0x84), 0x13);
                if (effect) {
                    effect->flags |= 0x2000;
                    effect->scale = lbl_80203BEC[0];
                    effect->flags |= 0xC;
                }
            }
        }
        *(float *)(actor + 0xB0) = lbl_80203BF8[0];
        actor[0x92]++;
        /* Fall through. */
    case 4:
        if (*(float *)(actor + 0xB0) <= lbl_80203BE0[0]) {
            if (--actor[0x1115] == 0) {
                fn_80003480();
                fn_800050EC(0, 3, 0);
                actor[0x92]++;
            } else {
                *(short *)(actor + 0x1116) = 7;
                *(float *)(actor + 0xB0) = lbl_80203BDC[0];
                actor[0x92] = 1;
            }
        }
        *(float *)(actor + 0xB0) -= step;
        break;
    case 5:
        fn_800050EC(0, 3, 1);
        *(unsigned int *)(lbl_803381B0 + 0xA80) &= ~0x800000U;
        *(unsigned int *)(actor + 0x8C) |= 0x8000;
        fn_800FE8D8(actor, 1, 0x14, 4, 0);
        break;
    }
}

extern void (*lbl_80226A4C[])(unsigned char *actor);

void fn_8010EC04(unsigned char *actor)
{
    lbl_80226A4C[actor[0x91]](actor);
}

void fn_8010EC3C(unsigned char *actor, unsigned int flags)
{
    unsigned char *state = actor + 0x114;

    *(unsigned int *)(actor + 0xD0) |= 0x2000;
    if (flags & 1) {
        state[0x10] = 1;
    } else {
        state[0x10] = 0;
    }
    if (flags & 0x80) {
        state[0x11] = 1;
        *(float *)(actor + 0xA8) = 32.0f;
        *(float *)(actor + 0xAC) = 255.0f;
        *(float *)(actor + 0xB0) = 32.0f;
    }
    *(float *)(state + 4) = *(float *)(actor + 0x40);
    *(float *)(state + 8) = *(float *)(actor + 0x44);
    *(float *)(state + 12) = *(float *)(actor + 0x48);
}

void fn_8010ECAC(unsigned char *actor)
{
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    void **effects = (void **)(actor + 0xFB8);
    unsigned int i;
    void **cursor;
    unsigned char *effect;
    float position[3];
    float next_x;

    *(float *)(actor + 0x28A8) = -4.0f;
    position[2] = 0.0f;
    position[0] = 0.0f;
    position[1] = -20.0f;
    i = 0;
    cursor = effects;
    do {
        effect = fn_800C5228(0, 9, position, 2);
        i++;
        if (effect) fn_8010EC3C(effect, 0);
        next_x = position[0] + 256.0f;
        *cursor++ = effect;
        position[0] = next_x;
    } while (i < 3);
    position[0] = 0.0f;
    position[1] = 468.0f;
    i = 0;
    cursor = effects + 3;
    do {
        effect = fn_800C5228(0, 9, position, 2);
        i++;
        if (effect) fn_8010EC3C(effect, 1);
        next_x = position[0] + 256.0f;
        *cursor++ = effect;
        position[0] = next_x;
    } while (i < 3);
}

void fn_8010EDCC(unsigned char *actor)
{
    extern void fn_8010ECAC(unsigned char *);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_800F9C20(void *, int);
    extern void fn_800F97A4(void *);
    extern const unsigned int lbl_80203C70[], lbl_80203C40[], lbl_80203C30[];
    /* Copy the original coordinate words without changing their float bits. */
    union { unsigned int bits; float value; } y;
    /* Preserve the digit-pair coordinate in the observed nonvolatile FPR. */
    register float digit_y asm("fr31");
    union { float value[3]; unsigned int bits[3]; } position;
    unsigned char *effect;
    unsigned int i, count;
    typedef struct {
        unsigned char pad[0xFF8];
        void *slots[(0x1090 - 0xFF8) / 4];
        unsigned char pad2[0x28F8 - 0x1090];
        unsigned char extra;
    } DisplayActor;
    DisplayActor *display = (DisplayActor *)actor;

    fn_8010ECAC(actor);
    position.value[2] = 0.0f;
    position.value[0] = 38.0f;
    position.value[1] = 24.0f;
    effect = fn_800C5228(0xD4, 7, position.value, 0xF);
    if (effect) {
        *(float *)(effect + 0x98) = 0.8f;
        fn_8010EC3C(effect, 0);
    }
    for (i = 0; i < *(short *)(lbl_803381B0 + 0xE6); ) {
        effect = display->slots[i];
        if (effect) fn_8019CAC0(effect);
        position.value[0] = i * 28 + 90;
        position.value[1] = 24.0f;
        effect = fn_800C5228(0xD6, 7, position.value, (unsigned short)(21 - i));
        if (effect) {
            if (i < *(short *)(lbl_803381B0 + 0xE4)) effect[0x10B] = 0;
            fn_8010EC3C(effect, 0);
        }
        display->slots[i] = effect;
        ++i;
    }
    position.value[0] = 38.0f;
    position.bits[1] = lbl_80203C30[0];
    effect = fn_800C5228(0xD5, 7, position.value, 0xF);
    if (effect) {
        *(float *)(effect + 0x98) = 0.8f;
        fn_8010EC3C(effect, 0);
    }
    position.value[0] = 85.0f;
    position.value[1] = 70.0f;
    effect = fn_800C5228(0xD7, 7, position.value, 0xD);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) |= 2;
        fn_8010EC3C(effect, 0);
    }
    position.value[0] = 144.0f;
    position.bits[1] = lbl_80203C30[0];
    effect = fn_800C5228(0xD8, 7, position.value, 0xD);
    if (effect) fn_8010EC3C(effect, 0);
    position.bits[0] = lbl_80203C40[0];
    position.bits[1] = lbl_80203C30[0];
    effect = fn_800C5228(0xD9, 7, position.value, 0xD);
    if (effect) fn_8010EC3C(effect, 0);
    position.bits[0] = lbl_80203C40[0];
    position.bits[1] = lbl_80203C30[0];
    effect = fn_800C5228(0xDA, 7, position.value, 0x10);
    if (effect) fn_8010EC3C(effect, 0);
    position.value[0] = 402.0f;
    position.value[1] = 70.0f;
    effect = fn_800C5228(0xD7, 7, position.value, 0xD);
    if (effect) {
        *(unsigned int *)(effect + 0xD0) |= 6;
        fn_8010EC3C(effect, 0);
    }
    position.value[0] = 452.0f;
    position.value[1] = 94.0f;
    effect = fn_800C5228(0xDB, 7, position.value, 0x10);
    if (effect) {
        effect[0xD7] = 12;
        fn_8010EC3C(effect, 0);
    }
    position.value[0] = 478.0f;
    position.value[1] = 72.0f;
    effect = fn_800C5228(0xDC, 7, position.value, 0xF);
    if (effect) fn_8010EC3C(effect, 0);
    fn_800F9C20(actor, 1);
    position.value[0] = 440.0f;
    position.value[1] = 110.0f;
    effect = fn_800C5228(0xF, 7, position.value, 0x11);
    if (effect) fn_8010EC3C(effect, 0x80);
    position.value[0] = 400.0f;
    position.value[1] = 108.0f;
    effect = fn_800C5228(0xC2, 7, position.value, 0xC);
    if (effect) {
        *(float *)(effect + 0x98) = 0.7f;
        fn_8010EC3C(effect, 0);
    }
    fn_800F97A4(actor);
    position.value[0] = 48.0f;
    position.bits[1] = lbl_80203C70[0];
    effect = fn_800C5228(4, 8, position.value, 0x11);
    if (effect) fn_8010EC3C(effect, 0x81);
    position.value[0] = 30.0f;
    position.value[1] = 442.0f;
    effect = fn_800C5228(0x24, 8, position.value, 0x10);
    if (effect) {
        *(float *)(effect + 0x98) = 0.75f;
        fn_8010EC3C(effect, 1);
    }
    {
        int remaining = *(short *)(lbl_803381B0 + 0xF2);
        if (remaining > 99) count = 99;
        else count = remaining;
    }
    y.bits = lbl_80203C70[0];
    digit_y = y.value;
    position.value[0] = 50.0f;
    position.value[1] = digit_y;
    effect = fn_800C5228(count / 10 + 0x7F, 8, position.value, 0xF);
    if (effect) {
        fn_8010EC3C(effect, 1);
        *(float *)(effect + 0x98) = 0.5f;
    }
    *(void **)(actor + 0x1064) = effect;
    position.value[0] = 66.0f;
    position.value[1] = digit_y;
    effect = fn_800C5228(count % 10 + 0x7F, 8, position.value, 0xF);
    if (effect) {
        fn_8010EC3C(effect, 1);
        *(float *)(effect + 0x98) = 0.5f;
    }
    display->slots[(0x1068 - 0xFF8) / 4] = effect;
    position.value[2] = 0.0f;
    actor[0x28F8] = 0;
    if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 8) && *(short *)(lbl_803381B0 + 0xFC)) {
        position.value[0] = 100.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(0x4F, 8, position.value, 0xF);
        if (effect) {
            *(float *)(effect + 0x98) = 0.7f;
            fn_8010EC3C(effect, 1);
        }
        *(void **)(actor + 0x1074) = effect;
        {
            int remaining = *(short *)(lbl_803381B0 + 0xFC);
            if (remaining > 99) count = 99;
            else count = remaining;
        }
        position.value[0] = 92.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(count / 10 + 0x7F, 8, position.value, 0xE);
        if (effect) {
            fn_8010EC3C(effect, 1);
            *(float *)(effect + 0x98) = 0.5f;
        }
        *(void **)(actor + 0x1078) = effect;
        position.value[0] = 108.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(count % 10 + 0x7F, 8, position.value, 0xE);
        if (effect) {
            fn_8010EC3C(effect, 1);
            *(float *)(effect + 0x98) = 0.5f;
        }
        *(void **)(actor + 0x107C) = effect;
        actor[0x28F8]++;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x2000) && *(short *)(lbl_803381B0 + 0xFE)) {
        position.value[0] = 132.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(0x4A, 8, position.value, 0xF);
        if (effect) {
            *(float *)(effect + 0x98) = 0.7f;
            fn_8010EC3C(effect, 1);
        }
        *(void **)(actor + 0x1080) = effect;
        {
            int remaining = *(short *)(lbl_803381B0 + 0xFE);
            if (remaining > 99) count = 99;
            else count = remaining;
        }
        position.value[0] = 124.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(count / 10 + 0x7F, 8, position.value, 0xE);
        if (effect) {
            fn_8010EC3C(effect, 1);
            *(float *)(effect + 0x98) = 0.5f;
        }
        *(void **)(actor + 0x1084) = effect;
        position.value[0] = 140.0f;
        position.bits[1] = lbl_80203C70[0];
        effect = fn_800C5228(count % 10 + 0x7F, 8, position.value, 0xE);
        if (effect) {
            fn_8010EC3C(effect, 1);
            *(float *)(effect + 0x98) = 0.5f;
        }
        *(void **)(actor + 0x1088) = effect;
        actor[0x28F8]++;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x4000) {
        position.value[0] = 164.0f;
        position.value[1] = 426.0f;
        effect = fn_800C5228(0x4B, 8, position.value, 0xF);
        if (effect) {
            *(float *)(effect + 0x98) = 0.7f;
            fn_8010EC3C(effect, 1);
        }
        *(void **)(actor + 0x108C) = effect;
        actor[0x28F8]++;
    }
}

void fn_8010F5F8(void *actor) {
    if (((unsigned char *)actor)[0x94] != 4) {
        *(unsigned int *)((unsigned char *)actor + 0x17C) &= 0x7FF;
    }
}

void fn_8010F614(void *object, int unused, int first, int second)
{
    extern void fn_8010F5F8(void *);
    typedef struct ActionBitsActor {
        unsigned char pad0[0x94];
        unsigned char state;
        unsigned char motion;
        unsigned char pad96[0x17C - 0x96];
        unsigned int bits[4];
        unsigned char pad18C[0x10E4 - 0x18C];
        unsigned char mode;
    } ActionBitsActor;
    ActionBitsActor *actor = object;
    unsigned char mode;
    if (actor->state == 4) {
        actor->bits[0] |= 0x10000000;
        return;
    }
    fn_8010F5F8(actor);
    mode = actor->mode;
    if (mode) {
        actor->bits[0] |= 0x90000000;
        if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x800)
            actor->bits[0] |= 0x20000000;
        else
            actor->bits[0] |= 0x40000000;
        actor->bits[0] |= 0x0E000000;
        second += 7;
        first += 10;
        if (actor->state == 6) {
            second = 7;
            first = 10;
        }
        actor->motion = 0;
        lbl_803381B0[0x52432] = 1;
    } else {
        actor->motion = 1;
        actor->bits[0] |= 0x00060000;
        second += 15;
        first += 18;
        lbl_803381B0[0x52432] = 0;
    }
    actor->bits[(unsigned int)second >> 5] |= 0x80000000U >> (second & 31);
    actor->bits[(unsigned int)first >> 5] |= 0x80000000U >> (first & 31);
}

void fn_8010F73C(unsigned char *actor, int a, int b)
{
    typedef unsigned int u32;
    typedef unsigned char u8;
    typedef struct {
        u8 p0[0x94];
        u8 kind;
        u8 p95[0x17C - 0x95];
        u32 bits[4];
        u8 p18c[0x10E4 - 0x18C];
        u8 mode;
    } Player;
    Player *p = (Player *)actor;

    if (p->kind == 4)
        return;
    if (a == 10 || a == 18)
        a = 0;
    else if (a == 11 || a == 19)
        a = 1;
    else if (a == 12 || a == 20)
        a = 2;
    if (b == 7 || b == 15)
        b = 0;
    else if (b == 8 || b == 16)
        b = 1;
    else if (b == 9 || b == 17)
        b = 2;

    p->bits[0] &= ~0x01F80000u;
    p->bits[0] &= ~0x0001F800u;
    if (p->mode) {
        b += 7;
        a += 10;
        p->bits[(u32)b >> 5] |= 0x80000000u >> (b & 31);
        p->bits[(u32)a >> 5] |= 0x80000000u >> (a & 31);
    } else {
        b += 15;
        a += 18;
        p->bits[(u32)b >> 5] |= 0x80000000u >> (b & 31);
        p->bits[(u32)a >> 5] |= 0x80000000u >> (a & 31);
    }
    if (p->kind == 6 && p->mode)
        p->bits[0] |= 0x01200000;
}

void fn_8010F878(unsigned char *actor, unsigned int index, unsigned char *effect)
{
    extern float lbl_80227240[][4];
    unsigned char *state;
    if (!effect)
        return;
    state = effect + 0x114;
    *(unsigned int *)(effect + 0x10C) = 0x01040100;
    *(float *)(effect + 0xB4) = 180.0f;
    *(unsigned int *)(effect + 0xD0) |= 0x80000000;
    if (index > 17)
        *(float *)(effect + 0x98) = 2.0f;
    else if (index % 9 == 8)
        *(float *)(effect + 0x98) = 1.8f;
    *(float *)(effect + 0x9C) = 0.02f;
    if (*(float *)(actor + 0x2EC) == 3.1415927f) {
        *(float *)(effect + 0x230) = -lbl_80227240[index][1];
        *(unsigned int *)(effect + 0xD0) |= 4;
    } else {
        *(float *)(effect + 0x230) = lbl_80227240[index][1];
    }
    *(float *)(effect + 0x234) = lbl_80227240[index][2];
    *(float *)(effect + 0x238) = lbl_80227240[index][3];
    *(short *)(effect + 0xD4) = index % 9 == 0 ? 50 : -1;
    if (index >= 9 && index <= 17) {
        *(short *)(effect + 0xD4) = -1;
        *(float *)(effect + 0x98) = 1.6f;
    }
    *(unsigned int *)state = 0;
    state[4] = actor[0x90];
    state[5] = actor[0x91];
    state[6] = actor[0x92];
    state[7] = actor[0x93];
}

void fn_8010F9EC(unsigned char *actor, unsigned int index)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_8010F878(unsigned char *, unsigned int, unsigned char *);
    extern int fn_80129D10(int, int);
    typedef struct {
        unsigned short kind;
        unsigned short flags;
        float x, y, z;
    } SpawnEntry;
    extern SpawnEntry lbl_80227240[];
    unsigned char *effect;
    unsigned int entry;

    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) ||
        (actor[0x10E4] && (*(unsigned short *)(actor + 0x10D2) & 3) == 3)) {
        effect = *(void **)(actor + 0x106C);
        entry = index + 9;
        if (effect && *(int *)(effect + 0xD0) < 0 && fn_800C3358(effect, 0x163))
            fn_8019CAC0(effect);
        effect = fn_800C503C(lbl_80227240[entry].kind, 0x2D,
                            *(void **)(actor + 0x84), lbl_80227240[entry].flags);
        fn_8010F878(actor, entry, effect);
        *(void **)(actor + 0x106C) = effect;
    }
    if (*(int *)(actor + 0x110C)) {
        fn_80129D10(0, 0x43);
        entry = index;
        if (lbl_803381B0[0x52452] > 1)
            entry += 18;
        effect = *(void **)(actor + 0x1040);
        if (effect && *(int *)(effect + 0xD0) < 0)
            fn_8019CAC0(effect);
        effect = fn_800C503C(lbl_80227240[entry].kind, 1,
                            *(void **)(actor + 0x84), lbl_80227240[entry].flags);
        fn_8010F878(actor, entry, effect);
        *(void **)(actor + 0x1040) = effect;
    }
}

void fn_8010FB48(unsigned char *actor, unsigned int mode)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char lbl_80227400[];
    typedef struct {
        unsigned char pad[0x106C];
        void *link;
    } ActorLink;
    ActorLink *links = (ActorLink *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    unsigned char *state;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
        effect = links->link;
        if (effect && fn_800C3358(effect, 0x163))
            fn_8019CAC0(effect);
        links->link = 0;
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) ||
        (actor[0x10E4] && (mode & 3) == 3)) {
        *(float *)(actor + 0x10F0) += step;
        if (*(float *)(actor + 0x10F0) >= 48.0f)
            *(float *)(actor + 0x10F0) = 0.0f;
        effect = fn_800C503C(0x13F, 0x2D, *(void **)(actor + 0x84), lbl_80227400[mode]);
        if (effect) {
            state = effect + 0x114;
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0xB4) = 180.0f;
            *(float *)(effect + 0x98) = 1.25f;
            *(float *)(effect + 0x238) = 20.0f;
            *(unsigned int *)state = 2;
            state[4] = actor[0x90];
            state[5] = actor[0x91];
            state[6] = actor[0x92];
            state[7] = actor[0x93];
        }
    }
}

void fn_8010FC98(unsigned char *actor, unsigned int mode, unsigned char *effect)
{
    extern float lbl_80227440[][4];
    unsigned char *state;
    if (!effect)
        return;
    state = effect + 0x114;
    *(unsigned int *)(effect + 0x10C) = 0x01040100;
    *(float *)(effect + 0xB4) = 180.0f;
    *(unsigned int *)(effect + 0xD0) |= 0x80000000;
    if (mode > 17)
        *(float *)(effect + 0x98) = 2.0f;
    else if (mode == 6 || mode == 15)
        *(float *)(effect + 0x98) = 1.8f;
    *(float *)(effect + 0x9C) = 0.02f;
    if (*(float *)(actor + 0x2EC) == 3.1415927f) {
        float x = lbl_80227440[mode][1];
        *(unsigned int *)(effect + 0xD0) |= 4;
        *(float *)(effect + 0x230) = -x;
    } else {
        *(float *)(effect + 0x230) = lbl_80227440[mode][1];
    }
    *(float *)(effect + 0x234) = lbl_80227440[mode][2];
    *(float *)(effect + 0x238) = lbl_80227440[mode][3];
    if (mode % 9 == 7)
        *(short *)(effect + 0xD4) = 100;
    else if (mode % 9 == 0)
        *(short *)(effect + 0xD4) = 80;
    else
        *(short *)(effect + 0xD4) = -1;
    if (mode >= 9 && mode <= 17) {
        *(short *)(effect + 0xD4) = -1;
        *(float *)(effect + 0x98) = 1.6f;
    }
    *(unsigned int *)state = 1;
    state[4] = actor[0x90];
    state[5] = actor[0x91];
    state[6] = actor[0x92];
    state[7] = actor[0x93];
}

void fn_8010FE0C(unsigned char *actor, int mode)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_8010FC98(unsigned char *, unsigned int, unsigned char *);
    extern int fn_80129D10(int, int);
    typedef struct {
        unsigned short code;
        unsigned short joint;
        float x, y, z;
    } EffectSpec;
    extern EffectSpec lbl_80227440[];
    unsigned char *effect;
    int index;

    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) ||
        (actor[0x10E4] && (*(unsigned short *)(actor + 0x10D4) & 3) == 3)) {
        effect = *(unsigned char **)(actor + 0x1070);
        index = mode + 9;
        if (effect && *(int *)(effect + 0xD0) < 0 && fn_800C3358(effect, 0x163))
            fn_8019CAC0(effect);
        effect = fn_800C503C(lbl_80227440[index].code, 0x2D,
                           *(void **)(actor + 0x84), lbl_80227440[index].joint);
        fn_8010FC98(actor, index, effect);
        *(unsigned char **)(actor + 0x1070) = effect;
    }
    if (*(int *)(actor + 0x110C)) {
        fn_80129D10(0, 0x43);
        index = mode;
        effect = *(unsigned char **)(actor + 0x1044);
        if (effect && *(int *)(effect + 0xD0) < 0)
            fn_8019CAC0(effect);
        if (lbl_803381B0[0x52452] > 1)
            index = mode + 18;
        effect = fn_800C503C(lbl_80227440[index].code, 1,
                           *(void **)(actor + 0x84), lbl_80227440[index].joint);
        fn_8010FC98(actor, index, effect);
        *(unsigned char **)(actor + 0x1044) = effect;
    }
}

void fn_8010FF68(unsigned char *actor, int mode)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char lbl_80227600[];
    typedef struct {
        unsigned int kind;
        unsigned char action[4];
    } EffectState;
    typedef struct Effect {
        unsigned char pad0[0x98];
        float scale;
        unsigned char pad9c[0xB4 - 0x9C];
        float angle;
        unsigned char padb8[0x10C - 0xB8];
        unsigned int flags;
        unsigned char pad110[4];
        EffectState state;
        unsigned char pad11c[0x238 - 0x11C];
        float value;
    } Effect;
    typedef struct {
        unsigned char pad0[0x84];
        void *model;
        unsigned char pad88[8];
        unsigned char action[4];
        unsigned char pad94[0x1070 - 0x94];
        Effect *slot;
        unsigned char pad1074[0x10E4 - 0x1074];
        unsigned char mode;
        unsigned char pad10e5[0x10F0 - 0x10E5];
        float timer;
    } Actor;
    Actor *p = (Actor *)actor;
    Effect *effect;
    EffectState *state;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    if (!(*(unsigned int *)(context + 0xAA4) & 0x40000000)) {
        effect = p->slot;
        if (effect && fn_800C3358(effect, 0x163))
            fn_8019CAC0(effect);
        p->slot = 0;
        if (!( *(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) &&
            (!p->mode || (mode & 3) != 3))
            return;
    }
    {
        p->timer += step;
        if (p->timer >= 48.0f)
            p->timer = 0.0f;
        effect = fn_800C503C(0x13F, 0x2D, *(void **)(actor + 0x84), lbl_80227600[mode]);
        if (effect) {
            state = &effect->state;
            effect->flags = 0x01040100;
            effect->angle = 180.0f;
            effect->scale = 1.25f;
            effect->value = 20.0f;
            state->kind = 2;
            state->action[0] = actor[0x90];
            state->action[1] = actor[0x91];
            state->action[2] = actor[0x92];
            state->action[3] = actor[0x93];
        }
    }
}
