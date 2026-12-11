#include "include_asm.h"

extern unsigned char *lbl_803381B0;

extern const float lbl_801F88C4[], lbl_801F88C8[], lbl_801F88CC[], lbl_801F88D0[];

extern const float lbl_801F88D4[], lbl_801F88D8[], lbl_801F88DC[], lbl_801F88E0[];

extern const float lbl_802158B8[];

extern unsigned char lbl_80215FCC[];

extern void fn_8002DDA0(void *, int, int);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E36CC(unsigned char *);

extern float fn_80032CF8(void *);

extern float fn_800E93E8(float, float, float);

extern void *fn_800DD9A0(void *, void *);

extern void fn_800324C0(void *, int, int);

extern int fn_80129E1C(void *, int, int);

extern void fn_80031868(void *, float);

void fn_800300D4(unsigned char *actor)
{
    float facing;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if (*(float *)(actor + 0x64) < lbl_801F88C4[0]) {
        fn_8002DDA0(actor, 1, 2);
        return;
    }
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 9, 0, 0, 4);
        actor[0x796] = 0;
        if (fn_80032CF8(actor) > lbl_801F88C8[0])
            facing = lbl_801F88CC[0];
        else
            facing = lbl_801F88D0[0];
        *(float *)(actor + 0x2ec) = facing;
        *(float *)(actor + 0xa4) = lbl_801F88C8[0];
        *(short *)(actor + 0x9c) = 0;
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801F88D4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F88D8[0])
            *(float *)(actor + 0x70) -= lbl_801F88DC[0];
        while (*(float *)(actor + 0x70) <= lbl_801F88E0[0])
            *(float *)(actor + 0x70) += lbl_801F88DC[0];
        *(float *)(actor + 0xa4) += step;
        if (!actor[0x796])
            fn_800DD9A0(actor, lbl_80215FCC);
        if (*(float *)(actor + 0xa4) > lbl_802158B8[*(short *)(actor + 0x9c)]) {
            fn_800324C0(actor, 0, *(short *)(actor + 0x9c));
            fn_80129E1C(actor, 0x23, 1);
            fn_80031868(actor, lbl_801F88C8[0]);
            ++*(short *)(actor + 0x9c);
        }
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x9e0) = lbl_801F88C8[0];
            fn_8002DDA0(actor, 1, 0);
        }
        break;
    }
}

extern const float lbl_801F88E4[], lbl_801F88E8[], lbl_801F88EC[];
extern const float lbl_801F88F0[], lbl_801F88F4[], lbl_801F88F8[];

void fn_800302F8(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 7, 0, 0, 4);
        actor[0x796] = 0;
        *(float *)(actor + 0xa4) = lbl_801F88E4[0];
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801F88E8[0] &&
            *(float *)(actor + 0xa4) <= lbl_801F88EC[0] &&
            !actor[0x796])
            fn_800DD9A0(actor, lbl_80215FCC);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x9e0) = lbl_801F88E4[0];
            *(float *)(actor + 0x70) += lbl_801F88F0[0];
            while (*(float *)(actor + 0x70) >= lbl_801F88F0[0])
                *(float *)(actor + 0x70) -= lbl_801F88F4[0];
            while (*(float *)(actor + 0x70) <= lbl_801F88F8[0])
                *(float *)(actor + 0x70) += lbl_801F88F4[0];
            *(unsigned int *)(actor + 0x8c) |= 0x800000;
            fn_800E348C(actor, 0, 0, (int)0x80000001u, 0);
            fn_8002DDA0(actor, 1, 0);
        }
        break;
    }
}

extern const float lbl_801F88FC[];

extern const float lbl_801F8900[];

extern const float lbl_801F8904[];

extern const float lbl_801F8908[];

extern const float lbl_801F890C[];

extern const float lbl_801F8910[];

extern const float lbl_801F8914[];

extern const float lbl_801F8918[];

extern int fn_80129E1C(void *, int, int);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_800E36CC(unsigned char *);

extern void fn_800A1924(void *, float *, float *, int, int);

extern void fn_80032CB8(unsigned char *);

extern void fn_8002DDA0(void *, int, int);

void fn_8003049C(unsigned char *actor)
{
    float first[3];
    float second[3];
    switch (actor[0x92]) {
    case 0:
        *(unsigned short *)(actor + 0x9B6) |= 0x10;
        *(float *)(actor + 0x9E0) = lbl_801F88FC[0];
        fn_80129E1C(actor, 0x17, 0);
        fn_800E348C(actor, 0xD, 0, 1, 4);
        first[0] = lbl_801F8900[0];
        first[1] = lbl_801F8904[0];
        first[2] = lbl_801F8900[0];
        second[0] = lbl_801F8908[0];
        second[1] = lbl_801F8900[0];
        second[2] = lbl_801F890C[0];
        *(float *)(actor + 0x7DC) = lbl_801F8910[0];
        *(unsigned int *)(actor + 0x7A8) |= 0x100;
        fn_800A1924(actor, first, second, 3, 1);
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x7DC) -= lbl_801F8914[0];
            if (*(float *)(actor + 0x7DC) < lbl_801F8900[0]) {
                fn_80032CB8(actor);
                *(float *)(actor + 0x9E0) = lbl_801F8918[0];
                fn_8002DDA0(actor, 1, 2);
            }
        }
        break;
    }
}

extern int fn_8019D630(void);

void fn_800305E8(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if (*(float *)(actor + 0x64) < 550.0f) {
        fn_8002DDA0(actor, 1, 2);
        return;
    }
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 9, 0, 0, 4);
        actor[0x92] = 1;
        *(float *)(actor + 0xA4) = 0.0f;
        fn_80129E1C(actor, 0x11, 1);
        fn_800E36CC(actor);
        break;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xA4) += step;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x70) < 0.0f ? -3.1415927f : 3.1415927f,
            step * 24.0f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        if (*(float *)(actor + 0xA4) >= 96.0f) {
            fn_80129E1C(actor, 0x12, 1);
            fn_800324C0(actor, 2, (unsigned char)(fn_8019D630() % 6u));
            fn_80031868(actor, 0.0f);
            *(float *)(actor + 0xA4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0xA4) += step;
        if (*(unsigned int *)(actor + 0x174) & 0x10000)
            fn_8002DDA0(actor, 1, 0);
        break;
    }
}

void fn_80030830(unsigned char *actor)
{
    extern void fn_8004EEA4(void *, int);
    extern float fn_80032E28(void *);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    *(float *)(actor + 0x2e8) = 50.0f;
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 4, 0, 0, 2);
        if (*(float *)(actor + 0x9dc) <= 0.0f) {
            fn_8004EEA4(actor, 0);
            *(unsigned int *)(actor + 0x17c) &= ~0x04000000u;
            fn_80129E1C(actor, 0x2f, 1);
            *(short *)(actor + 0x9b6) &= ~2;
            *(short *)(actor + 0x1050) = 0;
            actor[0x1041] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10u;
            fn_8002DDA0(actor, 1, 0);
        } else {
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + 200.0f;
            position[2] = *(float *)(actor + 0x68);
            fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 5u) + 12, 0);
            fn_80129E1C(actor, 0x27, 1);
            *(short *)(actor + 0x1050) = 60;
            actor[0x1041] = 1;
        }
        *(float *)(actor + 0x2ec) = fn_80032E28(actor);
        actor[0x92] = 1;
        *(float *)(actor + 0xa4) = 0.0f;
        fn_800E36CC(actor);
        break;
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * 12.0f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        *(float *)(actor + 0xa4) += step;
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > 25.0f) {
            *(float *)(actor + 0x9e0) = 0.0f;
            fn_8002DDA0(actor, 1, 0);
        }
        break;
    }
}

void fn_80030AA0(unsigned char *actor)
{
    float facing;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    if (*(float *)(actor + 0x64) < 550.0f) {
        fn_8002DDA0(actor, 1, 2);
        return;
    }
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 9, 0, 0, 4);
        actor[0x796] = 0;
        if (fn_80032CF8(actor) > 0.0f)
            facing = 1.5707964f;
        else
            facing = -1.5707964f;
        *(float *)(actor + 0x2ec) = facing;
        *(float *)(actor + 0xa4) = 0.0f;
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= 96.0f) {
            if (actor[0x91] == 13) {
                fn_800324C0(actor, 3, 0);
                fn_800324C0(actor, 3, 1);
                fn_800324C0(actor, 3, 2);
            } else if (actor[0x91] == 15) {
                fn_800324C0(actor, 4, 0);
                fn_800324C0(actor, 4, 1);
                fn_800324C0(actor, 4, 2);
            } else {
                fn_800324C0(actor, 5, 0);
                fn_800324C0(actor, 5, 1);
                fn_800324C0(actor, 5, 2);
                fn_800324C0(actor, 5, 3);
            }
            fn_80129E1C(actor, 0x23, 1);
            *(float *)(actor + 0xa4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 2:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800E348C(actor, 9, 0, 0, 4);
            actor[0x796] = 0;
            if (fn_80032CF8(actor) < 0.0f)
                facing = 1.5707964f;
            else
                facing = -1.5707964f;
            *(float *)(actor + 0x2ec) = facing;
            *(float *)(actor + 0xa4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step + step);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= 96.0f) {
            if (actor[0x91] == 13) {
                fn_800324C0(actor, 3, 0);
                fn_800324C0(actor, 3, 1);
                fn_800324C0(actor, 3, 2);
            } else if (actor[0x91] == 15) {
                fn_800324C0(actor, 4, 0);
                fn_800324C0(actor, 4, 1);
                fn_800324C0(actor, 4, 2);
            } else {
                fn_800324C0(actor, 5, 0);
                fn_800324C0(actor, 5, 1);
                fn_800324C0(actor, 5, 2);
                fn_800324C0(actor, 5, 3);
            }
            fn_80129E1C(actor, 0x23, 1);
            fn_80031868(actor, 0.0f);
            *(float *)(actor + 0xa4) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 4:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000)
            fn_8002DDA0(actor, 1, 0);
        break;
    }
}

extern int fn_800C3358(void *effect, unsigned short code);

extern void fn_8019CAC0(void *effect);

void fn_80030F5C(void *actor)
{
    void **slot = (void **)((unsigned char *)actor + 0x8B4);
    unsigned int i;
    for (i = 0; i < 32; ++i, ++slot) {
        if (*slot != 0) {
            if (fn_800C3358(*slot, 0x11C)) {
                fn_8019CAC0(*slot);
            }
            *slot = 0;
        }
    }
}

extern void (*lbl_802158D0[])(unsigned char *actor);

void fn_80030FC8(unsigned char *actor)
{
    lbl_802158D0[actor[0x91]](actor);
}

extern unsigned char *lbl_803381B0;

extern unsigned char lbl_80215DD4[];

extern void *fn_800DD9A0(void *, void *);

extern int fn_8019D630(void);

extern void fn_800FE8C0(void *, int, int);

extern float fn_80032CF8(void *);

void fn_80031000(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float angle;
    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80215DD4);
        fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 7u) + 5, 0);
        if (!(*(unsigned int *)(actor + 0x7A8) & 0x100)) {
            if (++*(short *)(actor + 0xFB4) > 5) {
                *(short *)(actor + 0xFB4) = 0;
                fn_800FE8C0(actor, 1, 14);
                break;
            }
        }
        fn_800E348C(actor, 14, 0, 0, 0);
        angle = fn_80032CF8(actor);
        if (angle < 0.0f)
            *(float *)(actor + 0x70) = 3.1415927f;
        else
            *(float *)(actor + 0x70) = 0.0f;
        if (*(float *)(actor + 0x9E0) <= 0.0f)
            *(float *)(actor + 0x9E0) = 20.0f;
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0x9E0) -= step;
        if (*(float *)(actor + 0x9E0) <= 0.0f)
            actor[0x830] = 255;
        if (fn_800E36CC(actor)) {
            fn_800FE8C0(actor, 1, 14);
            fn_80032CB8(actor);
            actor[0x830] = 0;
        }
        break;
    }
}

void fn_800311A8(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800A1B68(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80215DD4);
        fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 7u) + 5, 0);
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x100)) {
            if (++*(short *)(actor + 0xfb4) > 2) {
                *(short *)(actor + 0xfb4) = 0;
                fn_800FE8C0(actor, 1, 14);
                break;
            }
        }
        fn_800E348C(actor, 14, 0, 0, 0);
        *(float *)(actor + 0x2ec) = fn_80032E28(actor);
        if (fn_80032CF8(actor) < 0.0f)
            *(float *)(actor + 0x70) = 3.1415927f;
        else
            *(float *)(actor + 0x70) = 0.0f;
        if (*(float *)(actor + 0x9e0) <= 0.0f)
            *(float *)(actor + 0x9e0) = 20.0f;
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * 0.10471976f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        *(float *)(actor + 0x9e0) -= step;
        if (*(float *)(actor + 0x9e0) <= 0.0f) {
            fn_800FE808(actor, step * -13.0f, *(float *)(actor + 0x2ec));
            actor[0x830] = 255;
            actor[0x92]++;
        }
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x7dc) = 0.0f;
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100u;
            if (actor[0x830] == 255)
                fn_8002DDA0(actor, 1, 2);
            else
                fn_8002DDA0(actor, 1, 0);
            actor[0x830] = 0;
        }
        break;
    case 2:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * 0.10471976f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
        fn_800FE808(actor, step * -19.5f, *(float *)(actor + 0x2ec));
        if (fn_800E36CC(actor)) {
            fn_800FE8C0(actor, 1, 14);
            fn_80032CB8(actor);
            actor[0x830] = 0;
        }
        break;
    }
}

void fn_80031534(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801F89A4[], lbl_801F89A8[], lbl_801F89AC[];
    extern const float lbl_801F89B0[], lbl_801F89B4[], lbl_801F89B8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80215DD4);
        fn_80129E1C(actor, (unsigned char)(fn_8019D630() % 7u) + 5, 0);
        fn_800E348C(actor, 14, 0, 0, 0);
        if (fn_80032CF8(actor) < lbl_801F89A4[0])
            *(float *)(actor + 0x2ec) = lbl_801F89A8[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801F89A4[0];
        actor[0x830] = 255;
        actor[0x92]++;
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801F89AC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F89A8[0])
            *(float *)(actor + 0x70) -= lbl_801F89B0[0];
        while (*(float *)(actor + 0x70) <= lbl_801F89B4[0])
            *(float *)(actor + 0x70) += lbl_801F89B0[0];
        fn_800FE808(actor, step * lbl_801F89B8[0], *(float *)(actor + 0x2ec));
        if (fn_800E36CC(actor)) {
            fn_8002DDA0(actor, 1, 10);
            actor[0x830] = 0;
        }
        break;
    }
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F89BC[];

extern const float lbl_801F89C0[];

extern void fn_80032CB8(unsigned char *entity);

extern float fn_800E9F74(float value, int places);

void fn_80031700(unsigned char *actor)
{
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffbU;
        fn_80032CB8(actor);
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        *(float *)(actor + 0xa4) = lbl_801F89BC[0];
        actor[0x92]++;
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= lbl_801F89BC[0]) {
            *(float *)(actor + 0xa4) = lbl_801F89C0[0];
            actor[0x92]++;
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fffU;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000U;
        break;
    }
}

extern void (*lbl_802158F4[])(void *actor);

void fn_8003180C(void *actor)
{
    lbl_802158F4[((unsigned char *)actor)[0x91]](actor);
}

void fn_80031844(void* actor)
{
}

extern int fn_800E36CC(unsigned char *entity);

void fn_80031848(unsigned char *entity)
{
    fn_800E36CC(entity);
}

extern const float lbl_801F89C4[];
extern const float lbl_801F89C8[];
extern void fn_80032268(void *actor);

void fn_80031868(void *actor, float amount)
{
    unsigned char *entity = actor;
    *(float *)(entity + 0x9D4) -= amount;
    if (*(float *)(entity + 0x9D4) <= lbl_801F89C4[0]) {
        *(float *)(entity + 0x9D4) = lbl_801F89C4[0];
        if (*(unsigned short *)(entity + 0x9B6) & 1) {
            fn_80032268(actor);
        }
    } else if (*(float *)(entity + 0x9D4) < lbl_801F89C8[0]) {
        *(unsigned short *)(entity + 0x9B6) |= 1;
    }
}

extern void *fn_800C503C(int, int, void *, int);

extern void fn_800EA618(void *, void *, int);

extern void fn_80032060(void *, int);

extern const float lbl_801F89CC[];

extern const float lbl_801F89D0[];

extern const float lbl_801F89D4[];

extern const float lbl_801F89D8[];

extern const float lbl_801F89DC[];

extern const float lbl_801F89E0[];

extern const float lbl_801F89E4[];

extern const float lbl_801F89E8[];

void *fn_800318D8(void *actor)
{
    unsigned char *a = actor;
    unsigned char *effect;
    effect = fn_800C503C(0x28D, 3, *(void **)(a + 0x84), 3);
    if (effect != 0) {
        fn_800EA618(effect + 0x258, actor, 3);
        *(unsigned int *)(effect + 0xD0) |= 0x100080;
        *(float *)(effect + 0x44) = lbl_801F89CC[0];
        *(float *)(effect + 0x48) = lbl_801F89D0[0];
        *(float *)(effect + 0x74) = lbl_801F89D4[0];
        *(float *)(effect + 0x78) = lbl_801F89D8[0];
        *(float *)(effect + 0xFC) = lbl_801F89DC[0];
        *(float *)(effect + 0x98) = lbl_801F89E0[0];
        *(void **)(a + 0xFE0) = effect;
    }
    effect = fn_800C503C(0x28D, 3, *(void **)(a + 0x84), 3);
    if (effect != 0) {
        fn_800EA618(effect + 0x258, actor, 3);
        *(unsigned int *)(effect + 0xD0) |= 0x100080;
        *(float *)(effect + 0x44) = lbl_801F89CC[0];
        *(float *)(effect + 0x48) = lbl_801F89D0[0];
        *(float *)(effect + 0x74) = lbl_801F89D8[0];
        *(float *)(effect + 0x78) = lbl_801F89E4[0];
        *(float *)(effect + 0xFC) = lbl_801F89DC[0];
        *(void **)(a + 0xFE4) = effect;
    }
    *(float *)(a + 0x9D8) = lbl_801F89E8[0];
    fn_80032060(actor, 0);
    return effect;
}

extern float fn_8019D6A4(void);

extern int fn_800A1C74(void *, int, unsigned int);

extern int fn_80032F30(void *);

extern int func_801B7E38(const char *, ...);

extern const char lbl_801F89EC[];

extern const float lbl_801F89F8[], lbl_801F89FC[], lbl_801F8A00[], lbl_801F8A20[];

extern const double lbl_801F8A08[], lbl_801F8A10[], lbl_801F8A18[];

extern float lbl_802C62E4[];

int fn_80031A20(void *actor)
{
    unsigned char *a = actor;
    float random = fn_8019D6A4();
    float angle;
    int mode;
    if (fn_80032CF8(actor) < lbl_801F89F8[0])
        angle = -fn_80032CF8(actor);
    else
        angle = fn_80032CF8(actor);
    if (*(float *)(a + 0x64) < lbl_801F89FC[0]) {
        fn_8002DDA0(actor, 1, 2);
        return 1;
    }
    *(unsigned int *)(lbl_803381B0 + 0xA90) &= ~0x40000000u;
    if ((*(unsigned short *)(a + 0x9B6) & 1) && (*(unsigned short *)(a + 0x9B6) & 2))
        mode = 0;
    else if (*(unsigned short *)(a + 0x9B6) & 0x10)
        mode = 3;
    else if (*(unsigned short *)(a + 0x9B6) & 8)
        mode = 2;
    else
        mode = 1;
    if (*(short *)(a + 0x9C0) != mode) {
        *(short *)(a + 0x9C0) = mode;
        *(short *)(a + 0x9C2) = 0;
    }
    func_801B7E38(lbl_801F89EC, mode);
    switch (mode) {
    case 0:
        switch (*(short *)(a + 0x9C2)) {
        case 0:
            if (*(unsigned short *)(a + 0x9B6) & 0x20) {
                fn_8002DDA0(actor, 1, 4);
                ++*(short *)(a + 0x9C2);
                return 1;
            }
            ++*(short *)(a + 0x9C2);
        case 1:
        case 3:
            if (!fn_800A1C74(actor, 0x96, 1))
                fn_8002DDA0(actor, 1, 4);
            else if (angle > (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A08[0])
                fn_8002DDA0(actor, 1, 11);
            else if (angle < (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A10[0])
                fn_8002DDA0(actor, 1, 8);
            else
                fn_8002DDA0(actor, 1, 13);
            ++*(short *)(a + 0x9C2);
            return 1;
        case 2:
            if (!fn_800A1C74(actor, 0x96, 1))
                fn_8002DDA0(actor, 1, 4);
            else if (angle > (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A08[0])
                fn_8002DDA0(actor, 1, 11);
            else if (angle < (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A10[0])
                fn_8002DDA0(actor, 1, 8);
            else
                fn_8002DDA0(actor, 1, 15);
            ++*(short *)(a + 0x9C2);
            return 1;
        case 4:
            if (!fn_800A1C74(actor, 0x96, 1)) {
                fn_8002DDA0(actor, 1, 4);
                *(short *)(a + 0x9C2) = 0;
                return 1;
            }
            if ((angle < lbl_801F89F8[0] ? -angle : angle) > (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A18[0])
                fn_8002DDA0(actor, 1, 4);
            else if (angle < (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A10[0])
                fn_8002DDA0(actor, 1, 8);
            else if (*(signed char *)(lbl_803381B0 + 0xF1) <= 1)
                fn_8002DDA0(actor, 1, 15);
            else
                fn_8002DDA0(actor, 1, 16);
            *(short *)(a + 0x9C2) = 0;
            return 1;
        }
        break;
    case 1:
        switch (*(short *)(a + 0x9C2)) {
        case 0:
            *(short *)(a + 0x9C4) = *(short *)(a + 0xFAC);
        case 1: case 2: case 3: case 4: case 5:
        case 6: case 7: case 8: case 9:
            if (angle > (*(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8A00[0]) * lbl_801F8A08[0]) {
                fn_8002DDA0(actor, 1, 11);
                ++*(short *)(a + 0x9C2);
                return 1;
            }
            if (lbl_802C62E4[0] < lbl_801F89FC[0]) {
                fn_8002DDA0(actor, 1, 2);
                ++*(short *)(a + 0x9C2);
                return 1;
            }
            if (*(short *)(a + 0xFAC) < *(short *)(a + 0x9C4) - 1) {
                *(unsigned short *)(a + 0x9B6) |= 8;
                fn_8002DDA0(actor, 1, 7);
                ++*(short *)(a + 0x9C2);
                return 1;
            }
            if ((angle < lbl_801F89F8[0] ? -angle : angle) < lbl_801F8A20[0]) {
                if (!fn_80032F30(actor))
                    fn_8002DDA0(actor, 1, 9);
                else if (random >= lbl_801F89F8[0] && random < lbl_801F8A00[0])
                    fn_8002DDA0(actor, 1, 5);
                else
                    fn_8002DDA0(actor, 1, 6);
                ++*(short *)(a + 0x9C2);
            } else
                fn_8002DDA0(actor, 1, 1);
            return 1;
        case 10:
        default:
            *(short *)(a + 0x9B6) &= ~8;
            fn_8002DDA0(actor, 1, 2);
            *(short *)(a + 0x9C2) = 0;
            return 1;
        }
        break;
    case 2:
        switch (*(short *)(a + 0x9C2)) {
        case 0: case 1:
            fn_8002DDA0(actor, 1, 7);
            ++*(short *)(a + 0x9C2);
            return 1;
        case 2:
        default:
            fn_8002DDA0(actor, 1, 2);
            *(short *)(a + 0x9C2) = 0;
            *(short *)(a + 0x9B6) &= ~8;
            return 1;
        }
        break;
    case 3:
        fn_8002DDA0(actor, 1, 2);
        *(short *)(a + 0x9C2) = 0;
        *(short *)(a + 0x9B6) &= ~0x18;
        return 1;
    }
    return 0;
}

extern int fn_80031A20(void *actor);

void fn_80032020(void *actor)
{
    fn_80031A20(actor);
}

extern int fn_80031A20(void *actor);

void fn_80032040(void *actor)
{
    fn_80031A20(actor);
}

extern signed char lbl_80215914[];

extern const float lbl_801F8A24[], lbl_801F8A28[], lbl_801F8A2C[];

extern const float lbl_801F8A30[], lbl_801F8A34[], lbl_801F8A38[];

extern const float lbl_801F8A3C[], lbl_801F8A40[], lbl_801F8A44[];

extern void fn_80030F5C(void *);

void fn_80032060(void *actor, int unused)
{
    typedef struct {
        unsigned char pad[0x8B4];
        void *slots[32];
    } ActorSlots;
    unsigned char *a = actor;
    unsigned int i = 0;
    if (!(*(unsigned short *)(a + 0x9B6) & 1)) {
        *(unsigned short *)(a + 0x9B6) |= 1;
        *(short *)(a + 0x1050) = 60;
        a[0x1041] = 1;
        a[0x830] = 255;
        fn_80030F5C(actor);
        while (!(lbl_80215914[i] & 0x80)) {
            int code = lbl_80215914[i];
            unsigned char *effect = fn_800C503C(0x11C, 4, *(void **)(a + 0x84), code);
            if (effect) {
                fn_800EA618(effect + 0x258, actor, code);
                if (code == 1) {
                    *(float *)(effect + 0x98) = lbl_801F8A24[0];
                } else if (code == 12) {
                    *(float *)(effect + 0x44) = lbl_801F8A28[0];
                    *(float *)(effect + 0x98) = lbl_801F8A24[0];
                } else if (code == 4) {
                    *(float *)(effect + 0x44) = lbl_801F8A2C[0];
                    *(float *)(effect + 0x98) = lbl_801F8A30[0];
                } else if (code == 10 || code == 7) {
                    *(float *)(effect + 0x98) = lbl_801F8A34[0];
                } else if (code == 11) {
                    *(float *)(effect + 0x40) = lbl_801F8A28[0];
                    *(float *)(effect + 0x98) = lbl_801F8A38[0];
                } else if (code == 8) {
                    *(float *)(effect + 0x40) = lbl_801F8A3C[0];
                    *(float *)(effect + 0x98) = lbl_801F8A38[0];
                } else if (code == 17 || code == 14) {
                    *(float *)(effect + 0x98) = lbl_801F8A34[0];
                } else if (code == 18 || code == 15) {
                    *(float *)(effect + 0x98) = lbl_801F8A40[0];
                }
                *(float *)(effect + 0xB0) = lbl_801F8A44[0];
                ((ActorSlots *)actor)->slots[i] = effect;
            } else {
                ((ActorSlots *)actor)->slots[i] = 0;
            }
            ++i;
        }
    }
}

extern void fn_800F89C4(float *, void *);
extern void fn_801C8A50(float *, float *, float *);
extern int fn_80129D10(int, int);

void fn_80032268(void *actor)
{
    typedef struct { float x, y, z; } Vec;
    typedef struct { unsigned char pad[0x8b4]; unsigned char *slots[32]; } Actor;
    unsigned char *a = actor;
    unsigned char *effect;
    unsigned int i;
    Vec vector;
    float matrix[12];
    Vec rotation;

    for (i = 0; i < 32; ++i) {
        if (((Actor *)actor)->slots[i]) {
            *(short *)(a + 0x9b6) &= ~1;
            effect = ((Actor *)actor)->slots[i];
            *(short *)(effect + 0xd4) = 1;
            effect[0xa4] = 2;
            *(float *)(effect + 0xb4) = 255.0f;
            ((Actor *)actor)->slots[i] = 0;
        } else {
            effect = fn_800C503C(0x11c, 4, *(void **)(a + 0x84), 0);
            if (!effect)
                continue;
            *(int *)(effect + 0x120) = 1;
        }
        vector.x = *(float *)(a + 0x70) - (i & 7) * 0.7853982f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        while (vector.x >= 3.1415927f)
            vector.x -= 6.2831855f;
        while (vector.x <= -3.1415927f)
            vector.x += 6.2831855f;
        rotation = vector;
        fn_800F89C4(matrix, &rotation);
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 20.0f;
        fn_801C8A50(matrix, (float *)&vector, (float *)(effect + 0x58));
        *(float *)(effect + 0x68) = -(*(float *)(effect + 0x5c) / 20.0f);
        *(float *)(effect + 0x6c) = -(*(float *)(effect + 0x60) / 20.0f);
        *(float *)(effect + 0x98) *= 0.8f;
        *(float *)(effect + 0x9c) = 0.02f;
    }
    fn_80129D10(0, 0x40);
    *(short *)(a + 0x9b6) &= ~1;
    a[0x830] = 0;
    a[0x1041] = 0;
}

extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);

extern void fn_801C85D8(float *, char, float);

extern void fn_801C8C60(float *, float *, float *);

extern void fn_800EA3D0(float *, float *);

typedef struct {
    float x, y;
    int count;
    float (*positions)[3];
} SpawnPattern;

extern SpawnPattern lbl_80215BB4[];

void fn_800324C0(void *actor, int mode, int index)
{
    unsigned char *a = actor;
    unsigned char *child;
    float position[3];
    float matrix[12];
    float speed;
    int i;
    switch (mode) {
    case 0:
        position[0] = 0.0f;
        position[1] = 50.0f;
        position[2] = *(float *)(a + 0x70) > 0.0f ? 140.0f : -140.0f;
        fn_801C8C60(position, (float *)(a + 0x60), position);
        child = fn_8009F4E8(-1, 0x9ab007, 0x91, 0, *(float *)(a + 0x70), 255,
            position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
        if (child) {
            *(float *)(child + 0x2ec) = *(float *)(a + 0x70) + 3.1415927f;
            while (*(float *)(child + 0x2ec) >= 3.1415927f)
                *(float *)(child + 0x2ec) -= 6.2831855f;
            while (*(float *)(child + 0x2ec) <= -3.1415927f)
                *(float *)(child + 0x2ec) += 6.2831855f;
            *(float *)(child + 0x7ec) = -0.0f;
            speed = (float)index + 20.0f;
            if (!(*(float *)(a + 0x70) > 0.0f))
                speed = -speed;
            *(float *)(child + 0x9d4) = speed;
            *(void **)(child + 0x7a4) = actor;
            fn_80129E1C(actor, 0x23, 1);
        }
        break;
    case 1:
        position[0] = 0.0f;
        position[1] = 100.0f;
        position[2] = 100.0f;
        fn_801C85D8(matrix, 'y', *(float *)(a + 0x70));
        fn_801C8A50(matrix, position, position);
        fn_801C8C60(position, (float *)(a + 0x60), position);
        child = fn_8009F4E8(-1, 0x96b007, 0x96, 1, *(float *)(a + 0x70), 255,
            position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
        if (child) {
            *(float *)(child + 0x70) = *(float *)(a + 0x70) - 1.5707964f;
            while (*(float *)(child + 0x70) >= 3.1415927f)
                *(float *)(child + 0x70) -= 6.2831855f;
            while (*(float *)(child + 0x70) <= -3.1415927f)
                *(float *)(child + 0x70) += 6.2831855f;
            *(void **)(child + 0x7a4) = actor;
        }
        break;
    case 2:
        for (i = 0; i < lbl_80215BB4[index].count; i++) {
            position[0] = -100.0f;
            position[1] = 100.0f;
            position[2] = 0.0f;
            fn_801C85D8(matrix, 'y', *(float *)(a + 0x70));
            fn_801C8A50(matrix, position, position);
            fn_801C8C60(position, (float *)(a + 0x60), position);
            child = fn_8009F4E8(-1, 0x96b007, 0x91, 2, *(float *)(a + 0x70), 255,
                position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
            if (child) {
                *(float *)(child + 0x2ec) = *(float *)(a + 0x1ac) + 3.1415927f;
                *(float *)(child + 0x7ac) = lbl_80215BB4[index].x;
                *(float *)(child + 0x7b0) = lbl_80215BB4[index].y;
                *(float *)(child + 0x7b4) = 0.0f;
                fn_800EA3D0((float *)(child + 0x7ac), (float *)(child + 0x7ac));
                *(float *)(child + 0x7ac) = 0.0f;
                *(float *)(child + 0x7b4) = 0.0f;
                *(float *)(child + 0x7c4) = lbl_80215BB4[index].positions[i][0];
                *(float *)(child + 0x7c8) = lbl_80215BB4[index].positions[i][1] + 300.0f;
                *(float *)(child + 0x7cc) = lbl_80215BB4[index].positions[i][2];
                fn_800EA3D0((float *)(child + 0x7c4), (float *)(child + 0x7c4));
                *(float *)(child + 0x70) = *(float *)(a + 0x70) - 1.5707964f;
                while (*(float *)(child + 0x70) >= 3.1415927f)
                    *(float *)(child + 0x70) -= 6.2831855f;
                while (*(float *)(child + 0x70) <= -3.1415927f)
                    *(float *)(child + 0x70) += 6.2831855f;
                *(void **)(child + 0x7a4) = actor;
            }
        }
        break;
    case 3: case 4: case 5:
        position[0] = 0.0f;
        position[1] = 50.0f;
        if (*(float *)(a + 0x70) > 0.0f)
            position[2] = 140.0f;
        else
            position[2] = -140.0f;
        fn_801C8C60(position, (float *)(a + 0x60), position);
        child = fn_8009F4E8(-1, 0x9ab007, 0x91, mode, *(float *)(a + 0x70), 255,
            position[0], position[1], position[2], 0x202, a[0x831], a[0x794]);
        if (child) {
            *(float *)(child + 0x2ec) = *(float *)(a + 0x70) + 3.1415927f;
            while (*(float *)(child + 0x2ec) >= 3.1415927f)
                *(float *)(child + 0x2ec) -= 6.2831855f;
            while (*(float *)(child + 0x2ec) <= -3.1415927f)
                *(float *)(child + 0x2ec) += 6.2831855f;
            speed = (float)index + 20.0f;
            if (!(*(float *)(a + 0x70) > 0.0f))
                speed = -speed;
            *(float *)(child + 0x9d4) = speed;
            *(void **)(child + 0x7a4) = actor;
            if (mode == 3) {
                if (*(float *)(a + 0x70) > 0.0f) {
                    if (index == 0)
                        *(float *)(child + 0x7b0) = 600.0f;
                    else if (index == 1)
                        *(float *)(child + 0x7b0) = 900.0f;
                    else if (index == 2)
                        *(float *)(child + 0x7b0) = 1200.0f;
                    position[2] = 140.0f;
                } else {
                    if (index == 0)
                        *(float *)(child + 0x7b0) = 650.0f;
                    else if (index == 1)
                        *(float *)(child + 0x7b0) = 950.0f;
                    else if (index == 2)
                        *(float *)(child + 0x7b0) = 1250.0f;
                    position[2] = -140.0f;
                }
            } else if (mode == 4) {
                if (index == 0)
                    *(float *)(child + 0x7b0) = 650.0f;
                else if (index == 1)
                    *(float *)(child + 0x7b0) = 950.0f;
                else if (index == 2)
                    *(float *)(child + 0x7b0) = 1250.0f;
                if (*(float *)(a + 0x70) > 0.0f)
                    position[2] = 140.0f;
                else
                    position[2] = -140.0f;
            } else if (mode == 5) {
                if (index == 0)
                    *(float *)(child + 0x7b0) = 600.0f;
                else if (index == 1)
                    *(float *)(child + 0x7b0) = 750.0f;
                else if (index == 2)
                    *(float *)(child + 0x7b0) = 900.0f;
                else if (index == 3)
                    *(float *)(child + 0x7b0) = 1050.0f;
                if (*(float *)(a + 0x70) > 0.0f)
                    position[2] = 140.0f;
                else
                    position[2] = -140.0f;
            }
            fn_80129E1C(actor, 0x23, 0);
        }
        break;
    }
}

extern void fn_800A1B68(unsigned char *entity);

extern const float lbl_801F8AD4[];

void fn_80032CB8(unsigned char *entity)
{
    *(float *)(entity + 0x7DC) = lbl_801F8AD4[0];
    *(unsigned int *)(entity + 0x7A8) &= ~0x100U;
    fn_800A1B68(entity);
}

void fn_80032CF4(void *actor) {
}
