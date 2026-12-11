#include "include_asm.h"

void fn_8002DDA0(void *actor, int state, int action)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, state, action);
}

void fn_8002DDC0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int lbl_802C738C[];
    extern const float lbl_801F8730[], lbl_801F8734[], lbl_801F8738[];
    extern const float lbl_801F873C[], lbl_801F8740[];
    extern void (*lbl_80215844[])(void *);
    extern unsigned char lbl_802160E4[], lbl_80215C14[], lbl_80215CF4[];
    extern unsigned char lbl_80215C84[], lbl_80215CBC[], lbl_80215D2C[], lbl_80215D64[];
    extern void fn_800A28EC(void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    float step = *(float *)(context + 0x52484);
    unsigned char *effect1, *effect2;

    *(unsigned char **)(player + 0xFA8) = actor;
    *(float *)(actor + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        actor[0x15B] = 0;
    if (actor[0x15B] == 0) {
        if (!(*(unsigned int *)(actor + 0x7A8) & 0x20)) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2E0)) {
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2E0);
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2E0);
            }
            *(float *)(actor + 0x7EC) -= step * lbl_801F8730[0];
            if (*(float *)(actor + 0x7EC) < lbl_801F8734[0])
                *(float *)(actor + 0x7EC) = lbl_801F8734[0];
            *(float *)(actor + 0x64) += *(float *)(actor + 0x7EC) * step;
            if ((*(unsigned int *)(actor + 0x8C) & 0x2000) &&
                *(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4)) {
                *(float *)(actor + 0x260) = *(float *)(actor + 0x2D4);
                *(float *)(actor + 0x64) = *(float *)(actor + 0x2D4);
                *(unsigned int *)(actor + 0x7E8) = 0;
                actor[0x7E7] = 0;
                *(float *)(actor + 0x7EC) = lbl_801F8738[0];
                *(float *)(actor + 0x7F0) = lbl_801F8738[0];
            }
        }
        lbl_80215844[actor[0x90]](actor);
        if (*(unsigned int *)(actor + 0x7A8) & 1)
            *(float *)(actor + 0x60) = lbl_801F8738[0];
    } else if (actor[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(actor + 0x7A8) < 0)
        *(unsigned char **)(player + 0xFA8) = 0;
    effect1 = *(unsigned char **)(actor + 0xFE0);
    if (effect1) {
        effect2 = *(unsigned char **)(actor + 0xFE4);
        if (*(float *)(actor + 0x9D4) <= lbl_801F8738[0]) {
            float value = *(float *)(actor + 0x9D8) - step * lbl_801F873C[0];
            float clamped;
            if (value < lbl_801F8738[0])
                clamped = lbl_801F8738[0];
            else
                clamped = value;
            *(float *)(actor + 0x9D8) = clamped;
        }
        *(float *)(effect1 + 0xB4) = *(float *)(actor + 0x9D8) * lbl_801F8740[0];
        *(float *)(effect2 + 0xB4) = *(float *)(actor + 0x9D8) * lbl_801F8740[0];
        if (*(float *)(effect1 + 0xB4) <= lbl_801F8738[0]) {
            *(unsigned char **)(actor + 0xFE0) = 0;
            *(unsigned char **)(actor + 0xFE4) = 0;
        }
        if (lbl_802C738C[0] <= 0 && *(float *)(actor + 0x9D4) > lbl_801F8738[0])
            fn_800DD9A0(actor, lbl_802160E4);
    }
    if (!(*(unsigned int *)(actor + 0x7A8) & 0x10)) {
        fn_800DD9A0(actor, lbl_80215C14);
        fn_800DD9A0(actor, lbl_80215CF4);
        fn_800DD9A0(actor, lbl_80215C84);
        fn_800DD9A0(actor, lbl_80215CBC);
        fn_800DD9A0(actor, lbl_80215CF4);
        fn_800DD9A0(actor, lbl_80215D2C);
        fn_800DD9A0(actor, lbl_80215D64);
    }
    fn_800DD4C4(actor);
}

void fn_8002E06C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int lbl_802C738C[];
    extern const float lbl_801F8744[], lbl_801F8748[], lbl_801F874C[];
    extern const float lbl_801F8750[], lbl_801F8754[], lbl_801F8758[];
    extern const float lbl_801F875C[], lbl_801F8760[];
    extern void fn_800A270C(void *, int);
    extern void fn_80032268(void *);
    extern void fn_80031868(void *, float);
    extern void fn_8002DDA0(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *part = actor + 0x5E8;
    unsigned char *linked;

    if (actor[0x90] == 3 || *(short *)(part + 0x102) == 0)
        return;
    linked = *(unsigned char **)(part + 0xC0);
    if ((*(unsigned short *)(actor + 0x9B6) & 1) && !(*(unsigned int *)(linked + 0x38) & 0x200) && lbl_802C738C[0] != 0) {
        fn_800A270C(actor, 50);
        fn_80032268(actor);
        fn_80031868(actor, lbl_801F8744[0]);
        fn_8002DDA0(actor, 2, 0);
        return;
    }
    if (*(unsigned short *)(actor + 0x9B6) & 1)
        actor[0x830] = 0xFF;
    if (actor[0x830] == 0xFF) {
        actor[0x90] = actor[0xFA8];
        actor[0x91] = actor[0xFA9];
        actor[0x92] = actor[0xFAA];
        actor[0x93] = actor[0xFAB];
        return;
    }
    fn_80031868(actor, lbl_801F8748[0]);
    *(unsigned int *)(actor + 0x7A8) &= ~0x20U;
    if (*(unsigned short *)(actor + 0x9B6) & 2) {
        if (*(unsigned int *)(*(unsigned char **)(part + 0xC0) + 0x38) & 0x100)
            *(float *)(actor + 0x9DC) -= lbl_801F874C[0];
        else {
            unsigned int mode = *(unsigned int *)(lbl_803381B0 + 0xAA4);
            if ((mode & 0x41000000) == 0x41000000)
                *(float *)(actor + 0x9DC) -= lbl_801F8750[0];
            else if (mode & 0x40000000)
                *(float *)(actor + 0x9DC) -= lbl_801F8754[0];
            else if (mode & 0x01000000)
                *(float *)(actor + 0x9DC) -= lbl_801F8754[0];
            else if (mode & 0x08000000)
                *(float *)(actor + 0x9DC) -= lbl_801F8758[0];
            else
                *(float *)(actor + 0x9DC) -= lbl_801F875C[0];
        }
        if (*(float *)(actor + 0x9DC) < lbl_801F8760[0] && !(*(unsigned short *)(actor + 0x9B6) & 0x80)) {
            *(unsigned short *)(actor + 0x9B6) |= 0x80;
            fn_8002DDA0(actor, 1, 14);
        } else
            fn_8002DDA0(actor, 1, 12);
        return;
    }
    if (*(unsigned int *)(*(unsigned char **)(part + 0xC0) + 0x5C) & 4) {
        actor[0x830] = 0xFF;
        fn_800FE8C0(actor, 1, 2);
        return;
    }
    if (*(short *)(actor + 0x1050) == 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
            fn_8002DDA0(actor, 2, 3);
        else
            fn_8002DDA0(actor, 2, 0);
        if (*(unsigned short *)(actor + 0x9B6) & 0x10)
            fn_800A270C(actor, 10);
        else
            fn_800A270C(actor, 5);
    } else
        fn_800A270C(actor, 5);
    if (*(short *)(actor + 0xFAC) <= 0)
        fn_8002DDA0(actor, 3, 0);
}

extern unsigned char *lbl_803381B0;

extern const float lbl_801F8764[], lbl_801F8768[], lbl_801F876C[], lbl_801F8770[];

extern unsigned char lbl_80215D9C[], lbl_80215DD4[], lbl_80215E0C[];

extern void *fn_800DD9A0(void *, void *);

extern void fn_801A8D30(void *, float);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern void *fn_800318D8(void *);

extern void fn_800A3118(void *);

extern void fn_800FE8C0(void *, int, int);

void fn_8002E330(unsigned char *actor)
{
    struct Health {
        short current;
        short maximum;
    };

    *(unsigned int *)(actor + 0xFE0) = 0;
    *(unsigned int *)(actor + 0xFE4) = 0;
    *(unsigned int *)(actor + 0xFE8) = 0;
    *(unsigned int *)(actor + 0x8C) |= 0x40;
    *(float *)(actor + 0x9DC) = lbl_801F8764[0];
    *(float *)(actor + 0x2E8) = lbl_801F8768[0];
    fn_800DD9A0(actor, lbl_80215D9C);
    fn_800DD9A0(actor, lbl_80215DD4);
    fn_800DD9A0(actor, lbl_80215E0C);
    ((struct Health *)(actor + 0xFAC))->current = 6000;
    if (lbl_803381B0[0xF1] == 2)
        ((struct Health *)(actor + 0xFAC))->current = 9000;
    if (lbl_803381B0[0xF1] == 3)
        *(unsigned short *)(actor + 0xFAC) += ((struct Health *)(actor + 0xFAC))->current / 2;
    *(short *)(actor + 0xFAE) = ((struct Health *)(actor + 0xFAC))->current;
    actor[0x1266] = 100;
    *(short *)(actor + 0x2CA) = 2;
    *(unsigned int *)(actor + 0x7A8) |= 1;
    fn_801A8D30(actor, lbl_801F876C[0]);
    fn_800E348C(actor, 0, 0, 17, 0);
    *(short *)(actor + 0x9B6) = 0;
    actor[0x830] = 0;
    fn_800318D8(actor);
    *(float *)(actor + 0x9D4) = lbl_801F8770[0];
    *(unsigned short *)(actor + 0x9B6) |= 0x22;
    *(short *)(actor + 0x1050) = 100;
    actor[0x1041] = 1;
    *(unsigned int *)(actor + 0x7A8) |= 0x10;
    fn_800A3118(actor);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8002E4B0(void *actor)
{
    extern const float lbl_801F8774[];
    extern void (*lbl_80215864[])(void *);
    extern int lbl_802C738C[];
    extern unsigned char lbl_802161FC[], lbl_8021618C[], lbl_802161C4[];
    extern unsigned char lbl_80216234[], lbl_8021626C[];
    extern void *fn_800DD9A0(void *, void *);
    *(float *)((char *)actor + 0x2e8) = lbl_801F8774[0];
    if (*(unsigned short *)((char *)actor + 0x9b6) & 1)
        *(unsigned char *)((char *)actor + 0x830) = 255;
    lbl_80215864[*(unsigned char *)((char *)actor + 0x91)](actor);
    if (lbl_802C738C[0] <= 0 && (*(unsigned short *)((char *)actor + 0x9b6) & 1)) {
        fn_800DD9A0(actor, lbl_802161FC);
        fn_800DD9A0(actor, lbl_8021618C);
        fn_800DD9A0(actor, lbl_802161C4);
        fn_800DD9A0(actor, lbl_802161FC);
        fn_800DD9A0(actor, lbl_80216234);
        fn_800DD9A0(actor, lbl_8021626C);
    }
    if (*(short *)((char *)actor + 0xfac) < 1500)
        *(short *)((char *)actor + 0x9ba) = 2;
    else if (*(short *)((char *)actor + 0xfac) < 4000)
        *(short *)((char *)actor + 0x9ba) = 1;
    else
        *(short *)((char *)actor + 0x9ba) = 0;
}

void fn_8002E5B8(unsigned char *actor)
{
    extern void fn_80031868(void *, float);
    extern void fn_80032CB8(unsigned char *);
    extern int fn_80031A20(void *);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_80032020(void *);
    extern void fn_8002DDA0(void *, int, int);
    extern const float lbl_801F877C[], lbl_801F8780[];
    extern const float lbl_801F8784[], lbl_801F8788[], lbl_801F878C[], lbl_801F8790[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float delta, limit;

    fn_80031868(actor, 0.0f);
    *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
    if (!(*(unsigned short *)(actor + 0x9B6) & 1))
        actor[0x830] = 0;
    switch (actor[0x92]) {
    case 0:
        fn_80032CB8(actor);
        *(unsigned int *)(actor + 0x7A8) &= ~0x100U;
        if (*(float *)(actor + 0x64) < lbl_801F877C[0]) {
            fn_8002DDA0(actor, 1, 2);
            break;
        }
        if (fn_80031A20(actor))
            break;
    /* Fall through. */
    case 1:
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        limit = lbl_801F8780[0];
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * limit);
        if ((delta < 0.0f ? -delta : delta) < limit) {
            fn_800E348C(actor, 0, 0, 1, 4);
            actor[0x92] = 3;
        } else {
            fn_800E348C(actor, 1, 0, 5, 2);
            actor[0x92] = 2;
        }
        *(float *)(actor + 0xA4) = 0.0f;
    /* Fall through even when state 1 selects state 3. */
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        limit = step * lbl_801F8780[0];
        delta = fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), limit);
        if ((delta < 0.0f ? -delta : delta) < limit) {
            fn_800E348C(actor, 0, 0, 1, 4);
            actor[0x92] = 3;
        } else {
            *(float *)(actor + 0x70) += delta;
            while (*(float *)(actor + 0x70) >= lbl_801F8784[0])
                *(float *)(actor + 0x70) -= lbl_801F8788[0];
            while (*(float *)(actor + 0x70) <= lbl_801F878C[0])
                *(float *)(actor + 0x70) += lbl_801F8788[0];
        }
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) >= lbl_801F8790[0]) {
            *(float *)(actor + 0xA4) = 0.0f;
            fn_80032020(actor);
        }
        break;
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0xA4) += step;
        if (*(float *)(actor + 0xA4) >= lbl_801F8790[0]) {
            *(float *)(actor + 0xA4) = 0.0f;
            fn_80032020(actor);
        }
        break;
    }
}

void fn_8002E8A8(unsigned char *actor)
{
    extern float fn_80032E28(void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_8002DDA0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_80032040(void *);
    extern const float lbl_801F8794[], lbl_801F8798[], lbl_801F879C[];
    extern const float lbl_801F87A0[], lbl_801F87A4[], lbl_801F87A8[], lbl_801F87AC[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0xA4) += step;
    switch (actor[0x92]) {
    default:
    case 0:
        fn_800E348C(actor, 1, 0, 1, 2);
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        *(float *)(actor + 0xA4) = lbl_801F8794[0];
        actor[0x92] = 1;
    case 1:
        if (*(float *)(actor + 0xF4) == lbl_801F8794[0] ||
            *(float *)(actor + 0xF4) == lbl_801F8798[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                fn_80129E1C(actor, 44, 0);
            else
                fn_80129E1C(actor, 37, 0);
        }
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2EC), step * lbl_801F879C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F87A0[0])
            *(float *)(actor + 0x70) -= lbl_801F87A4[0];
        while (*(float *)(actor + 0x70) <= lbl_801F87A8[0])
            *(float *)(actor + 0x70) += lbl_801F87A4[0];
        if (*(unsigned int *)(actor + 0x174) & 4) {
            fn_8002DDA0(actor, 1, 6);
        } else {
            fn_800FE808(actor, step * lbl_801F87AC[0], *(float *)(actor + 0x70));
            if (*(unsigned int *)(actor + 0x174) & 0x10000)
                fn_80032040(actor);
        }
        break;
    }
}

void fn_8002EA7C(unsigned char *actor)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_801F87B0;
    extern const float lbl_801F87BC[], lbl_801F87C0[], lbl_801F87C4[];
    extern const float lbl_801F87C8[], lbl_801F87CC[], lbl_801F87D0[], lbl_801F87D4[];
    extern void fn_80032CB8(unsigned char *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8002DDA0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    Position position;
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_80032CB8(actor);
        *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) |= 0x1000;
        actor[0x830] = 0xFF;
        *(unsigned int *)(actor + 0x7A8) = (*(unsigned int *)(actor + 0x7A8) & ~0x61U) | 0x10;
        *(unsigned int *)(actor + 0x8C) &= ~0x3000U;
        *(short *)(actor + 0x9B6) &= ~0x18;
        actor[0x7E7] = 1;
        position = lbl_801F87B0;
        fn_801C8C60((float *)(actor + 0x19C), (float *)&position, (float *)&position);
        effect = fn_800C513C(0x12E, 1, &position);
        if (effect) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0xC4) = lbl_801F87BC[0];
            *(float *)(effect + 0x98) = lbl_801F87C0[0];
            *(float *)(effect + 0x238) = lbl_801F87C4[0];
        }
        fn_80129E1C(actor, (fn_8019D630() & 1) + 19, 0);
        fn_80129E1C(actor, 40, 0);
        fn_800E348C(actor, 2, 0, 0, 8);
        *(float *)(actor + 0xA4) = lbl_801F87C8[0];
        *(float *)(actor + 0x7EC) = lbl_801F87CC[0];
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x60) += step * lbl_801F87C4[0];
        if (*(float *)(actor + 0xA4) > lbl_801F87CC[0]) {
            *(float *)(actor + 0x60) = lbl_801F87D0[0];
            fn_800E348C(actor, 3, 0, 0, 4);
            actor[0x92] = 2;
        }
        *(float *)(actor + 0xA4) += step;
        break;
    case 2:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) < lbl_801F87D4[0]) {
            fn_80129E1C(actor, 42, 0);
            fn_8002DDA0(actor, 1, 3);
            actor[0x1041] = 0;
            *(unsigned int *)(actor + 0x8C) |= 0x3000;
        }
        break;
    }
}

void fn_8002ECC8(unsigned char *actor)
{
    extern const float lbl_801F87D8[], lbl_801F87DC[], lbl_801F87E0[], lbl_801F87E4[];
    extern const float lbl_801F87E8[], lbl_801F87EC[], lbl_801F87F0[], lbl_801F87F4[], lbl_801F87F8[];
    extern const float lbl_802158A8[];
    extern unsigned char lbl_80216004[];
    extern void fn_80032060(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8019BF80(int);
    extern int fn_80005378(int, int, float);
    extern void fn_8002DDA0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        actor[0x7E7] = 1;
        actor[0x830] = 255;
        *(unsigned int *)(actor + 0x8C) &= ~0x3000U;
        fn_800E348C(actor, 3, 0, 0, 8);
        *(float *)(actor + 0xA4) = lbl_801F87D8[0];
        *(float *)(actor + 0x60) = lbl_801F87DC[0];
        if (*(float *)(actor + 0x9D4) <= lbl_801F87D8[0])
            fn_800318D8(actor);
        *(float *)(actor + 0x9D4) = lbl_801F87E0[0];
        if (!(*(unsigned int *)(actor + 0x17C) & 0x04000000)) {
            *(unsigned int *)(actor + 0x17C) |= 0x04000000;
            *(float *)(actor + 0x9DC) = lbl_801F87E4[0];
            *(short *)(actor + 0x9B6) &= ~0x80;
        }
        fn_800A23F8(actor, fn_80032060, 100, 0, lbl_801F87E8[0]);
        *(unsigned short *)(actor + 0x9B6) |= 3;
        *(unsigned short *)(actor + 0x1050) = 100;
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        actor[0x1041] = 1;
        actor[0x92] = 1;
        /* Fall through into the timed launch state. */
    case 1:
        if (*(float *)(actor + 0xA4) > lbl_801F87EC[0]) {
            *(float *)(actor + 0x68) = lbl_802158A8[fn_8019D630() & 3];
            *(float *)(actor + 0x7EC) = lbl_801F87F0[0];
            *(float *)(actor + 0x64) = lbl_801F87D8[0];
            *(float *)(actor + 0xA4) = lbl_801F87D8[0];
            actor[0x92] = 2;
            fn_80129E1C(actor, (fn_8019D630() & 1) | 0x20, 1);
            fn_80129E1C(actor, 43, 1);
        }
        *(float *)(actor + 0xA4) += step;
        break;
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0x60) += step * lbl_801F87F4[0];
        if (*(float *)(actor + 0x7EC) < lbl_801F87D8[0]) {
            actor[0x92] = 3;
            actor[0x796] = 0;
        }
        if (*(float *)(actor + 0xA4) > lbl_801F87EC[0]) {
            *(float *)(actor + 0x60) = lbl_801F87D8[0];
            fn_800E348C(actor, 3, 0, 0, 4);
            actor[0x92] = 4;
            *(unsigned int *)(actor + 0x8C) |= 0x3000;
        }
        *(float *)(actor + 0xA4) += step;
        break;
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x60) += step * lbl_801F87F4[0];
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80216004);
        if (*(float *)(actor + 0xA4) > lbl_801F87EC[0]) {
            *(float *)(actor + 0x60) = lbl_801F87D8[0];
            fn_800E348C(actor, 3, 0, 0, 4);
            actor[0x92] = 4;
            *(unsigned int *)(actor + 0x8C) |= 0x3000;
        }
        *(float *)(actor + 0xA4) += step;
        break;
    case 4:
        fn_800E36CC(actor);
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80216004);
        if (*(float *)(actor + 0x64) == *(float *)(actor + 0x2D4)) {
            unsigned char *context;
            fn_8019BF80(12);
            context = lbl_803381B0;
            *(unsigned int *)(*(unsigned char **)(actor + 0x774) + 0xD0) &= ~0x1000U;
            if (*(unsigned int *)(context + 0xAA4) & 0x40000000)
                fn_80129E1C(actor, 44, 0);
            else
                fn_80129E1C(actor, 37, 0);
            fn_80129E1C(actor, 37, 0);
            fn_80005378(2, 10, lbl_801F87F8[0]);
            *(unsigned int *)(actor + 0x7A8) |= 0x41;
            if (!(*(unsigned short *)(actor + 0x9B6) & 1))
                actor[0x830] = 0;
            actor[0x796] = 0;
            *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
            fn_8002DDA0(actor, 1, 0);
        }
        break;
    }
}

void fn_8002F080(unsigned char *actor)
{
    typedef struct { float x, y, z; } Position;
    extern const Position lbl_801F87FC;
    extern const float lbl_801F8808[], lbl_801F880C[], lbl_801F8810[], lbl_801F8814[];
    extern const float lbl_801F8818[], lbl_801F881C[], lbl_801F8820[], lbl_801F8824[];
    extern const float lbl_801F8828[], lbl_801F882C[], lbl_801F8830[], lbl_801F8840[];
    extern const float lbl_801F8844[], lbl_801F8848[], lbl_801F884C[];
    extern unsigned char lbl_80215F24[], lbl_802C6280[];
    extern float fn_80032CF8(void *);
    extern float fn_80032E28(void *);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80032060(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800324C0(void *, int, int);
    extern void fn_8002DDA0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance = fn_80032CF8(actor) < lbl_801F8808[0] ? -fn_80032CF8(actor) : fn_80032CF8(actor);
    Position position;

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xA90) |= 0x40000000;
        fn_80129E1C(actor, (fn_8019D630() & 1) | 24, 0);
        if (*(short *)(actor + 0x9BA) == 2)
            fn_800E348C(actor, 8, 0, 5, 4);
        else
            fn_800E348C(actor, 8, 0, 1, 4);
        *(unsigned int *)(actor + 0x7A8) |= 0x20;
        actor[0x796] = 0;
        *(float *)(actor + 0xA4) = lbl_801F880C[0];
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        if (*(unsigned short *)(actor + 0x9B6) & 0x20) {
            *(float *)(actor + 0x2EC) += lbl_801F8810[0];
            while (*(float *)(actor + 0x2EC) >= lbl_801F8810[0])
                *(float *)(actor + 0x2EC) -= lbl_801F8814[0];
            while (*(float *)(actor + 0x2EC) <= lbl_801F8818[0])
                *(float *)(actor + 0x2EC) += lbl_801F8814[0];
            *(short *)(actor + 0x9B6) &= ~0x20;
            fn_800A23F8(actor, fn_80032060, 100, 0, lbl_801F881C[0]);
        }
        fn_800E36CC(actor);
        *(unsigned short *)(actor + 0x9C) = 0;
        actor[0x92]++;
        break;
    case 1:
        if (*(float *)(actor + 0xF4) == lbl_801F8820[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                fn_80129E1C(actor, 45, 0);
            else
                fn_80129E1C(actor, 38, 0);
        }
        if (*(float *)(actor + 0xF4) == lbl_801F8824[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                fn_80129E1C(actor, 44, 0);
            else
                fn_80129E1C(actor, 37, 0);
        }
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F8828[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8810[0])
            *(float *)(actor + 0x70) -= lbl_801F8814[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8818[0])
            *(float *)(actor + 0x70) += lbl_801F8814[0];
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80215F24);
        position = lbl_801F87FC;
        fn_800FE970(lbl_802C6280, actor, 2, (float *)&position, lbl_801F882C[0], 0x02000002, 10);
        if (*(short *)(actor + 0x9BA) != 2) {
            fn_800FE808(actor, step * lbl_801F8830[0], *(float *)(actor + 0x2EC));
            if (*(unsigned short *)(actor + 0x9C) == 0 && (float)*(short *)(actor + 0xD4) >= lbl_801F8840[0]) {
                (*(unsigned short *)(actor + 0x9C))++;
                fn_800324C0(actor, 1, 0);
            } else if (*(unsigned int *)(actor + 0x174) & 0x10000)
                *(unsigned short *)(actor + 0x9C) = 0;
        } else {
            fn_800FE808(actor, step * lbl_801F8844[0], *(float *)(actor + 0x2EC));
            if (*(unsigned short *)(actor + 0x9C) == 0 && (float)*(short *)(actor + 0xD4) >= lbl_801F8840[0]) {
                (*(unsigned short *)(actor + 0x9C))++;
                fn_800324C0(actor, 1, 0);
            } else if (*(unsigned int *)(actor + 0x174) & 0x10000)
                *(unsigned short *)(actor + 0x9C) = 0;
        }
        *(float *)(actor + 0xA4) -= step;
        if (*(float *)(actor + 0xA4) < lbl_801F8808[0] && *(float *)(actor + 0x64) == *(float *)(actor + 0x2D4) &&
            distance > *(float *)(lbl_803381B0 + 0xC9C) * lbl_801F8848[0] * lbl_801F884C[0]) {
            fn_8002DDA0(actor, 1, 0);
            *(unsigned int *)(actor + 0x7A8) &= ~0x20U;
        }
        break;
    }
}

void fn_8002F578(unsigned char *actor)
{
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800FAD58(int, void *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8002DDA0(void *, int, int);
    extern unsigned char lbl_80215E44[], lbl_80215E7C[], lbl_80215EB4[], lbl_80215EEC[];
    extern unsigned char lbl_80217100[], lbl_80217108[];
    extern const float lbl_801F8850[], lbl_801F8854[], lbl_801F8858[];
    extern const float lbl_801F885C[], lbl_801F8860[], lbl_801F8864[];
    extern const float lbl_801F8868[], lbl_801F886C[], lbl_801F8870[];
    float values[3];
    int result;

    *(float *)(actor + 0xA4) += *(float *)(lbl_803381B0 + 0x52484);
    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80215E44);
        if (actor[0x91] == 5) {
            fn_80129E1C(actor, 2, 0);
            fn_800FE664(actor, lbl_80217100);
            values[0] = lbl_801F8850[0];
            values[1] = lbl_801F8854[0];
            values[2] = *(float *)(actor + 0x70) > lbl_801F8858[0] ? lbl_801F885C[0] : lbl_801F8860[0];
            actor[0x93] = 0;
        } else if (actor[0x91] == 6) {
            fn_80129E1C(actor, 0, 0);
            fn_800FE664(actor, lbl_80217108);
            values[0] = lbl_801F8850[0];
            values[1] = lbl_801F8864[0];
            values[2] = *(float *)(actor + 0x70) > lbl_801F8858[0] ? lbl_801F8868[0] : lbl_801F8854[0];
            actor[0x93] = 1;
        }
        fn_80129E1C(actor, 42, 0);
        fn_800A1780(actor, values, lbl_801F886C[0]);
        actor[0x796] = 0;
        *(float *)(actor + 0x2EC) = *(float *)(actor + 0x70);
        actor[0x92]++;
    case 1:
        if (fn_800FE6DC(actor, lbl_80217100 + actor[0x93] * 8, actor[0x796])) {
            float limit = lbl_801F8870[0];
            if (actor[0x93] == 0) {
                result = fn_800FAC90(actor, 1, limit);
                fn_800DD9A0(actor, lbl_80215E7C);
                fn_800DD9A0(actor, lbl_80215EB4);
            } else {
                result = fn_800FAC90(actor, 0, limit);
                fn_800DD9A0(actor, lbl_80215EEC);
            }
            if (result > 0) {
                if (actor[0x796] == 0)
                    fn_800FAD58(result, actor);
                actor[0x796] = 1;
                actor[0x92]++;
            }
        }
    case 2:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800DD9A0(actor, lbl_80215DD4);
            fn_8002DDA0(actor, 1, 0);
        }
        break;
    }
}

void fn_8002F810(void *actor)
{
    extern void fn_8002DDA0(void *, int, int);
    extern void fn_8002F854(void *);

    if (*(float *)((char *)actor + 0x64) < 550.0f) {
        fn_8002DDA0(actor, 1, 2);
    } else {
        fn_8002F854(actor);
    }
}

void fn_8002F854(void *arg)
{
    extern const float lbl_801F8878[], lbl_801F887C[], lbl_801F8880[], lbl_801F8884[];
    extern const float lbl_801F8888[], lbl_801F888C[], lbl_801F8890[], lbl_801F8894[];
    extern const float lbl_801F8898[], lbl_801F889C[], lbl_801F88A0[], lbl_801F88A4[];
    extern const float lbl_801F88A8[], lbl_801F88AC[], lbl_801F88B0[], lbl_801F88B4[];
    extern const float lbl_801F88B8[], lbl_801F88BC[], lbl_801F88C0[];
    extern unsigned char lbl_80217544[], lbl_8021757C[];
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_8004DFE0(void *, int);
    extern float fn_80032E28(void *);
    extern float fn_80032CF8(void *);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern int fn_8019D630(void);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_8002DDA0(void *, int, int);
    unsigned char *actor = arg;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float limit = lbl_801F8878[0];
    float distance;
    float values[3];
    unsigned char *effect;

    *(float *)(actor + 0xA4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_80129E1C(actor, 22, 0);
        *(unsigned int *)(actor + 0x7A8) &= ~0x10U;
        *(short *)(actor + 0x9BC) = 0;
        *(float *)(actor + 0x2E8) = lbl_801F887C[0];
        fn_800A1B68(actor);
        actor[0x796] = 0;
        *(float *)(actor + 0x7DC) = lbl_801F8880[0];
        actor[0x1041] = 1;
        *(unsigned int *)(actor + 0x7A8) &= ~0x100U;
        *(short *)(actor + 0x1050) = 50;
        fn_8004DFE0(actor, 0);
        fn_800E348C(actor, 12, 0, 1, 2);
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        *(short *)(actor + 0xA2) = 0;
        *(short *)(actor + 0x9C) = 0;
        *(float *)(actor + 0xA4) = lbl_801F8880[0];
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F8884[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8888[0])
            *(float *)(actor + 0x70) -= lbl_801F888C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8890[0])
            *(float *)(actor + 0x70) += lbl_801F888C[0];
        fn_800FE808(actor, step * lbl_801F8894[0], *(float *)(actor + 0x70));
        distance = fn_80032CF8(actor) < lbl_801F8880[0] ? -fn_80032CF8(actor) : fn_80032CF8(actor);
        if (distance < lbl_801F8898[0]) {
            if (*(float *)(actor + 0xA4) > lbl_801F889C[0]) {
                *(short *)(actor + 0x9C) = 0;
                actor[0x92] = 3;
            } else
                actor[0x92]++;
        }
        break;
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F8884[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8888[0])
            *(float *)(actor + 0x70) -= lbl_801F888C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8890[0])
            *(float *)(actor + 0x70) += lbl_801F888C[0];
        distance = fn_80032CF8(actor) < lbl_801F8880[0] ? -fn_80032CF8(actor) : fn_80032CF8(actor);
        if (*(float *)(actor + 0xA4) > lbl_801F889C[0]) {
            if (distance > lbl_801F88A0[0]) {
                fn_8004DFE0(actor, 1);
                fn_8002DDA0(actor, 1, 7);
            } else if (actor[0x1042] == 0)
                actor[0x92]++;
            else
                *(float *)(actor + 0xA4) = lbl_801F8880[0];
        }
        break;
    case 3:
        fn_800E348C(actor, 12, 0, 1, 2);
        *(float *)(actor + 0x2EC) = fn_80032E28(actor);
        *(float *)(actor + 0xA4) = lbl_801F8880[0];
        *(short *)(actor + 0xA0) = 0;
        *(short *)(actor + 0x9E) = fn_8019D630() & 1;
        values[0] = lbl_801F8880[0];
        values[1] = *(short *)(actor + 0x9E) ? lbl_801F88A4[0] : lbl_801F889C[0];
        if (*(short *)(actor + 0x9C) <= 4) {
            if (fn_80032CF8(actor) > lbl_801F8880[0])
                values[2] = *(float *)(actor + 0x70) > lbl_801F88A8[0] ? lbl_801F88AC[0] : lbl_801F88B0[0];
            else
                values[2] = *(float *)(actor + 0x70) > lbl_801F88A8[0] ? lbl_801F88B4[0] : lbl_801F88B8[0];
            fn_800A1780(actor, values, lbl_801F88BC[0]);
        }
        *(float *)(actor + 0x9E0) = lbl_801F8880[0];
        if (*(short *)(actor + 0x9C) <= 4) {
            if (*(short *)(actor + 0x9E))
                fn_80129E1C(actor, 2, 0);
            else
                fn_80129E1C(actor, 0, 0);
        }
        fn_800E36CC(actor);
        actor[0x92]++;
        break;
    case 4:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * lbl_801F8894[0]);
        while (*(float *)(actor + 0x70) >= lbl_801F8888[0])
            *(float *)(actor + 0x70) -= lbl_801F888C[0];
        while (*(float *)(actor + 0x70) <= lbl_801F8890[0])
            *(float *)(actor + 0x70) += lbl_801F888C[0];
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            if (++*(short *)(actor + 0xA0) > 1) {
                actor[0x796] = 0;
                *(short *)(actor + 0xA0) = 0;
                if (*(float *)(actor + 0x64) < lbl_801F88C0[0]) {
                    fn_8002DDA0(actor, 1, 2);
                    return;
                }
                if (*(short *)(actor + 0x9C) > 4) {
                    fn_8004DFE0(actor, 1);
                    if (*(short *)(actor + 0x9BC) == 5) {
                        actor[0x830] = 0;
                        *(short *)(actor + 0x1050) = 0;
                        actor[0x1041] = 0;
                        fn_8002DDA0(actor, 1, 10);
                    } else
                        fn_8002DDA0(actor, 1, 0);
                } else {
                    if (*(unsigned short *)(actor + 0x9E) & 1) {
                        fn_800E348C(actor, 10, 0, 1, 6);
                        actor[0x92] = 5;
                    } else {
                        fn_800E348C(actor, 11, 0, 1, 6);
                        actor[0x92] = 7;
                    }
                    actor[0x796] = 0;
                }
            }
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        fn_800E36CC(actor);
        if (!(*(float *)(actor + 0xDC) > lbl_801F8880[0])) {
            if (actor[0x796]) {
                if (!actor[0x93])
                    actor[0x93] = 1;
            }
            if (actor[0x93] == 0) {
                effect = 0;
                if (actor[0x92] == 5)
                    effect = fn_800DD9A0(actor, lbl_80217544);
                else if (actor[0x92] == 7)
                    effect = fn_800DD9A0(actor, lbl_8021757C);
                if (effect && *(short *)(actor + 0x9C) == 4)
                    *(unsigned int *)(effect + 0x5C) &= ~0x100U;
                if (actor[0x92] == 5) {
                    if (fn_800FAC90(actor, 1, limit) > 0) {
                        actor[0x92] = 6;
                        ++*(short *)(actor + 0x9BC);
                    }
                    if (*(short *)(actor + 0x9BC) == 5) {
                        *(short *)(actor + 0xA0) = 100;
                        break;
                    }
                } else if (actor[0x92] == 7) {
                    if (fn_800FAC90(actor, 0, limit) > 0) {
                        actor[0x92] = 8;
                        ++*(short *)(actor + 0x9BC);
                    }
                    if (*(short *)(actor + 0x9BC) == 5) {
                        *(short *)(actor + 0xA0) = 100;
                        break;
                    }
                }
            }
            actor[0x796] = 0;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            actor[0x93] = 0;
            actor[0x796] = 0;
            if (++*(short *)(actor + 0xA0) > 1) {
                distance = fn_80032CF8(actor) < lbl_801F8880[0] ? -fn_80032CF8(actor) : fn_80032CF8(actor);
                if (distance > lbl_801F88A0[0]) {
                    fn_8004DFE0(actor, 1);
                    fn_8002DDA0(actor, 1, 7);
                } else {
                    actor[0x92] = 3;
                    ++*(short *)(actor + 0x9C);
                }
            }
        }
        break;
    }
    if ((*(unsigned short *)(actor + 0x9B6) & 0x40) && *(int *)(actor + 0xFEC)) {
        if ((*(short *)(actor + 0xA2))++ > 15) {
            if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
                fn_80129E1C(actor, 36, 0);
                *(short *)(actor + 0xA2) = 0;
            }
        }
    }
}
