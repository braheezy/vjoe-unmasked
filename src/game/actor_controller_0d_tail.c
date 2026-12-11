#include "include_asm.h"

void fn_8004F998(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E8[], lbl_802C62E4[];
    extern unsigned char lbl_8021742C[], lbl_80217544[], lbl_8021757C[];
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_8004DFE0(unsigned char *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_8004D6F4(void *, int, int);
    extern unsigned int fn_8019D630(void);
    extern void fn_800A1780(void *, void *, float);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_8004E598(void *, int, int);
    extern const float lbl_801FA40C[];
    extern const float lbl_801FA410[];
    extern const float lbl_801FA418[];
    extern const float lbl_801FA41C[];
    extern const float lbl_801FA420[];
    extern const float lbl_801FA424[];
    extern const float lbl_801FA428[];
    extern const float lbl_801FA42C[];
    extern const float lbl_801FA430[];
    extern const float lbl_801FA434[];
    extern const float lbl_801FA438[];
    extern const float lbl_801FA43C[];
    extern const float lbl_801FA440[];
    extern const float lbl_801FA444[];
    extern const float lbl_801FA448[];
    extern const float lbl_801FA44C[];
    extern const float lbl_801FA450[];
    extern const float lbl_801FA454[];

    float limit = lbl_801FA40C[0];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float values[3];
    float distance;

    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_8021742C);
        *(short *)(actor + 0x9bc) = 0;
        *(float *)(actor + 0x2e8) = lbl_801FA410[0];
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_800A1B68(actor);
        *(float *)(actor + 0x7dc) = 0.0f;
        *(unsigned int *)(actor + 0x7a8) &= ~0x100;
        actor[0x796] = 0;
        *(short *)(actor + 0x1050) = 50;
        actor[0x1041] = 1;
        fn_8004DFE0(actor, 0);
        fn_800E348C(actor, 12, 0, 1, 2);
        if (lbl_802C62E8[0] > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = 0.0f;
        else
            *(float *)(actor + 0x2ec) = lbl_801FA418[0];
        *(float *)(actor + 0xa4) = 0.0f;
        *(short *)(actor + 0xa2) = 0;
        *(short *)(actor + 0x9c) = 0;
        actor[0x92] = 1;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA41C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA418[0])
            *(float *)(actor + 0x70) -= lbl_801FA420[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA424[0])
            *(float *)(actor + 0x70) += lbl_801FA420[0];
        fn_800FE808(actor, step * lbl_801FA428[0], *(float *)(actor + 0x70));
        distance = *(float *)(actor + 0x68) - lbl_802C62E8[0];
        if (distance < 0.0f)
            distance = -distance;
        if ((actor[0x1042] && distance < lbl_801FA42C[0]) ||
            (!actor[0x1042] && distance < lbl_801FA430[0])) {
            if (*(float *)(actor + 0xa4) > lbl_801FA434[0]) {
                *(short *)(actor + 0x9c) = 0;
                actor[0x92] = 3;
            } else {
                ++actor[0x92];
            }
        }
        break;
    case 2:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA41C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA418[0])
            *(float *)(actor + 0x70) -= lbl_801FA420[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA424[0])
            *(float *)(actor + 0x70) += lbl_801FA420[0];
        distance = *(float *)(actor + 0x68) - lbl_802C62E8[0];
        if (distance < 0.0f)
            distance = -distance;
        if (*(float *)(actor + 0xa4) > lbl_801FA434[0]) {
            if (distance > lbl_801FA42C[0]) {
                fn_8004DFE0(actor, 1);
                fn_8004D6F4(actor, 1, 7);
            } else if (actor[0x1042]) {
                *(float *)(actor + 0xa4) = 0.0f;
            } else {
                ++actor[0x92];
            }
        }
        break;
    case 3:
        fn_800E348C(actor, 12, 0, 1, 2);
        if (actor[0x1042]) {
            *(float *)(actor + 0xa4) = 0.0f;
            --actor[0x92];
            break;
        }
        if (lbl_802C62E8[0] > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = 0.0f;
        else
            *(float *)(actor + 0x2ec) = lbl_801FA418[0];
        *(short *)(actor + 0xa0) = 0;
        *(float *)(actor + 0xa4) = 0.0f;
        *(short *)(actor + 0x9e) = fn_8019D630() & 1;
        values[0] = 0.0f;
        values[1] = *(short *)(actor + 0x9e) ? lbl_801FA438[0] : lbl_801FA434[0];
        if (*(short *)(actor + 0x9c) <= 4) {
            if (*(float *)(actor + 0x68) < lbl_802C62E8[0]) {
                values[2] = *(float *)(actor + 0x70) > lbl_801FA43C[0] ? lbl_801FA440[0] : lbl_801FA444[0];
            } else {
                values[2] = *(float *)(actor + 0x70) > lbl_801FA43C[0] ? lbl_801FA448[0] : lbl_801FA44C[0];
            }
            fn_800A1780(actor, values, lbl_801FA450[0]);
        }
        *(float *)(actor + 0x9e0) = 0.0f;
        if (*(short *)(actor + 0x9c) <= 4) {
            if (*(short *)(actor + 0x9e))
                fn_80129E1C(actor, 7, 0);
            else
                fn_80129E1C(actor, 8, 0);
        }
        fn_800E36CC(actor);
        ++actor[0x92];
        break;
    case 4:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA428[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA418[0])
            *(float *)(actor + 0x70) -= lbl_801FA420[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA424[0])
            *(float *)(actor + 0x70) += lbl_801FA420[0];
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            if (++*(short *)(actor + 0xa0) > 2) {
                actor[0x796] = 0;
                *(short *)(actor + 0xa0) = 0;
                if (*(short *)(actor + 0x9c) > 4) {
                    fn_8004DFE0(actor, 1);
                    if (*(short *)(actor + 0x9bc) == 5) {
                        actor[0x830] = 0;
                        *(short *)(actor + 0x1050) = 0;
                        actor[0x1041] = 0;
                        fn_8004D6F4(actor, 1, 10);
                    } else {
                        fn_8004D6F4(actor, 1, 7);
                    }
                } else {
                    if (*(short *)(actor + 0x9e) & 1) {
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
        if (!(*(float *)(actor + 0xdc) > 0.0f)) {
            if (actor[0x796] && !actor[0x93])
                actor[0x93] = 1;
            if (!actor[0x93]) {
                if (actor[0x92] == 5)
                    fn_800DD9A0(actor, lbl_80217544);
                else if (actor[0x92] == 7)
                    fn_800DD9A0(actor, lbl_8021757C);
                if (actor[0x92] == 5) {
                    if (fn_800FAC90(actor, 1, limit) > 0) {
                        actor[0x92] = 6;
                        ++*(short *)(actor + 0x9bc);
                    }
                    if (*(short *)(actor + 0x9bc) == 5) {
                        *(short *)(actor + 0xa0) = 100;
                        break;
                    }
                } else if (actor[0x92] == 7) {
                    if (fn_800FAC90(actor, 0, limit) > 0) {
                        actor[0x92] = 8;
                        ++*(short *)(actor + 0x9bc);
                    }
                    if (*(short *)(actor + 0x9bc) == 5) {
                        *(short *)(actor + 0xa0) = 100;
                        break;
                    }
                }
            }
            actor[0x796] = 0;
        }
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            ++*(short *)(actor + 0xa0);
            actor[0x93] = 0;
            actor[0x796] = 0;
            if (*(short *)(actor + 0xa0) > 1) {
                distance = *(float *)(actor + 0x68) - lbl_802C62E8[0];
                if (distance < 0.0f)
                    distance = -distance;
                if (distance > lbl_801FA42C[0]) {
                    fn_8004DFE0(actor, 1);
                    fn_8004D6F4(actor, 1, 0);
                } else {
                    actor[0x92] = 3;
                    ++*(short *)(actor + 0x9c);
                }
            } else if (*(short *)(actor + 0x9c) & 1) {
                if (actor[0x95] == 1)
                    fn_8004E598(actor, 2, 0);
                else if (actor[0x95] == 0 && *(float *)(actor + 0x64) + lbl_801FA454[0] < lbl_802C62E4[0])
                    fn_8004E598(actor, 2, 0);
            }
        }
        break;
    }
    if ((*(unsigned short *)(actor + 0x9b6) & 0x40) && *(unsigned int *)(actor + 0xfec)) {
        if ((*(short *)(actor + 0xa2))++ > 15 && !(*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)) {
            fn_80129E1C(actor, 12, 0);
            *(short *)(actor + 0xa2) = 0;
        }
    }
}

void fn_800502A8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_802C62E8[];
    extern float lbl_80217170[];
    extern const float lbl_801FA458[], lbl_801FA45C[], lbl_801FA460[];
    extern const float lbl_801FA464[], lbl_801FA468[], lbl_801FA46C[];
    extern const float lbl_801FA470[], lbl_801FA474[], lbl_801FA478[], lbl_801FA47C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_8004E598(void *, int, int);
    extern void fn_8004D6F4(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    *(float *)(actor + 0xa4) += step;
    ++*(unsigned short *)(actor + 0x9c);
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 9, 0, 4, 4);
        fn_80129E1C(actor, 6, 0);
        actor[0x796] = 0;
        *(float *)(actor + 0x2ec) = *(float *)(actor + 0x68) < lbl_802C62E8[0]
            ? lbl_801FA458[0] : lbl_801FA45C[0];
        *(float *)(actor + 0xa4) = lbl_801FA460[0];
        *(unsigned short *)(actor + 0x9c) = 15;
        ++actor[0x92];
        /* Fall through. */
    case 1:
        if (*(float *)(actor + 0xa4) > lbl_801FA464[0]) {
            effect = fn_800C503C(0x127, 0, *(void **)(actor + 0x84), 3);
            if (effect) {
                *(unsigned int *)(effect + 0x10c) = 0x01040100;
                *(float *)(effect + 0x98) = *(float *)(actor + 0x80) * lbl_801FA468[0];
                *(unsigned short *)(effect + 0xd4) = 100;
                fn_801C8C60((float *)(effect + 0x40), lbl_80217170, (float *)(effect + 0x40));
            }
            ++actor[0x92];
        }
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA46C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA470[0])
            *(float *)(actor + 0x70) -= lbl_801FA474[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA478[0])
            *(float *)(actor + 0x70) += lbl_801FA474[0];
        break;
    case 2:
        if (*(float *)(actor + 0xa4) > lbl_801FA47C[0]) {
            fn_8004E598(actor, 0, 0);
            ++actor[0x92];
        }
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA46C[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA470[0])
            *(float *)(actor + 0x70) -= lbl_801FA474[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA478[0])
            *(float *)(actor + 0x70) += lbl_801FA474[0];
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x70) > lbl_801FA460[0]
                ? lbl_801FA460[0] : lbl_801FA470[0];
            *(float *)(actor + 0x9e0) = lbl_801FA460[0];
            fn_8004D6F4(actor, 1, 1);
        }
        break;
    }
}

void fn_800505D4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FA480[], lbl_801FA484[], lbl_801FA488[];
    extern const float lbl_801FA48C[], lbl_801FA490[], lbl_801FA494[];
    extern unsigned char lbl_802175B4[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8004D6F4(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 7, 0, 0, 4);
        fn_80129E1C(actor, 14, 0);
        actor[0x796] = 0;
        *(float *)(actor + 0xa4) = lbl_801FA480[0];
        actor[0x92] = 1;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0xa4) += step;
        if (*(float *)(actor + 0xa4) >= lbl_801FA484[0] &&
            *(float *)(actor + 0xa4) <= lbl_801FA488[0] && !actor[0x796])
            fn_800DD9A0(actor, lbl_802175B4);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x70) += lbl_801FA48C[0];
            *(float *)(actor + 0x9e0) = lbl_801FA480[0];
            while (*(float *)(actor + 0x70) >= lbl_801FA48C[0])
                *(float *)(actor + 0x70) -= lbl_801FA490[0];
            while (*(float *)(actor + 0x70) <= lbl_801FA494[0])
                *(float *)(actor + 0x70) += lbl_801FA490[0];
            *(unsigned int *)(actor + 0x8c) |= 0x800000;
            fn_800E348C(actor, 0, 0, 0x80000001, 0);
            fn_8004D6F4(actor, 1, 0);
        }
        break;
    }
}

extern void fn_8004E58C(void *actor);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

extern int fn_80129E1C(void *, int, int);

extern void fn_800A1924(void *, float *, float *, int, int);

extern int fn_800E36CC(unsigned char *);

extern void fn_800A1B68(unsigned char *);

extern void fn_8004D6F4(void *, int, int);

void fn_80050788(unsigned char *actor)
{
    float first[3];
    float second[3];
    switch (actor[0x92]) {
    case 0:
        fn_8004E58C(actor);
        *(float *)(actor + 0x9e0) = 30.0f;
        fn_800E348C(actor, 13, 0, 1, 4);
        fn_80129E1C(actor, 9, 0);
        first[0] = 0.0f;
        first[1] = 70.0f;
        first[2] = 0.0f;
        second[0] = 50.0f;
        second[1] = 0.0f;
        second[2] = 100.0f;
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x100)) {
            *(float *)(actor + 0x7dc) = 20.0f;
            *(unsigned short *)(actor + 0x1050) = 0;
            actor[0x1041] = 0;
        }
        fn_800A1924(actor, first, second, 3, 1);
        *(unsigned int *)(actor + 0x7a8) |= 0x100;
        actor[0x92] = 1;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            *(float *)(actor + 0x7dc) -= 1.0f;
            if (*(float *)(actor + 0x7dc) < 0.0f) {
                fn_800A1B68(actor);
                *(unsigned int *)(actor + 0x7a8) &= ~0x100;
                *(float *)(actor + 0x9e0) = 20.0f;
                fn_8004D6F4(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_800508F4(void *actor)
{
}

void fn_800508F8(void *actor)
{
    struct ActorReset
    {
      unsigned char pad000[0x17c];
      unsigned int flags17c;
      unsigned char pad180[0x7a8 - 0x180];
      unsigned int flags7a8;
      unsigned char pad7ac[0x9b4 - 0x7ac];
      unsigned short state9b4;
      unsigned short flags9b6;
      unsigned char pad9b8[0x9d4 - 0x9b8];
      float value9d4;
      unsigned char pad9d8[4];
      float value9dc;
      unsigned char pad9e0[0x1041 - 0x9e0];
      unsigned char state1041;
      unsigned char pad1042[0x1050 - 0x1042];
      unsigned short state1050;
    } *p = actor;
    p->flags17c &= ~0x04000000;
    if (p->value9d4 <= 0.0f)
    {
      p->state9b4 = 0;
    }
    else
    {
      p->state9b4 = 2;
    }
    p->state1050 = 0;
    p->flags9b6 |= 2;
    p->flags7a8 &= ~0x10;
    p->value9dc = 0.0f;
    p->state1041 = 0;
}

void fn_8005095C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8004EEA4(void *, int);
    extern void fn_800508F8(void *);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801FA4B8[], lbl_801FA4BC[], lbl_801FA4C0[];
    extern const float lbl_801FA4C4[], lbl_801FA4C8[], lbl_801FA4CC[];
    extern const float lbl_801FA4D0[], lbl_801FA4D4[], lbl_801FA4D8[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];

    *(float *)(actor + 0x2e8) = lbl_801FA4B8[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 4, 0, 0, 2);
        if (*(float *)(actor + 0x9dc) <= lbl_801FA4BC[0]) {
            fn_8004EEA4(actor, 1);
            fn_800508F8(actor);
            fn_8004D6F4(actor, 1, 0);
        } else {
            /* Retain unused position preparation from the original.
             * fn_80129E1C reads only actor, sound and mode; mode 1 skips
             * its positional path and never reads this caller-local array. */
            position[0] = *(float *)(actor + 0x60);
            position[1] = *(float *)(actor + 0x64) + lbl_801FA4C0[0];
            position[2] = *(float *)(actor + 0x68);
            fn_80129E1C(actor, 13, 1);
        }
        *(float *)(actor + 0x2ec) = fn_80032E28(actor);
        actor[0x92] = 1;
        *(float *)(actor + 0xa4) = lbl_801FA4BC[0];
        fn_800E36CC(actor);
        break;
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA4C4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA4C8[0])
            *(float *)(actor + 0x70) -= lbl_801FA4CC[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA4D0[0])
            *(float *)(actor + 0x70) += lbl_801FA4CC[0];
        *(float *)(actor + 0xa4) += step;
        fn_800E36CC(actor);
        if (*(float *)(actor + 0xa4) > lbl_801FA4D4[0]) {
            *(float *)(actor + 0x9e0) = lbl_801FA4BC[0];
            *(float *)(actor + 0x2e8) = lbl_801FA4D8[0];
            fn_8004D6F4(actor, 1, 0);
        }
        break;
    }
}

void fn_80050B58(void *actor) {
}

extern void (*lbl_8021717C[])(void *actor);

void fn_80050B5C(void *actor)
{
    lbl_8021717C[*((unsigned char *)actor + 0x91)](actor);
}

extern void (*lbl_8021719C[10])(void *actor);

void fn_80050B94(void *actor)
{
    lbl_8021719C[((unsigned char *)actor)[0x91]](actor);
}

void fn_80050BCC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217384[];
    extern float lbl_802C62E8[];
    extern const float lbl_801FA4DC[], lbl_801FA4E0[];
    extern const float lbl_801FA4E4[], lbl_801FA4E8[];
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800A1B68(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80217384);
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 3, 0);
        else
            fn_80129E1C(actor, 5, 0);
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x100)) {
            if (++*(short *)(actor + 0xfb4) > 2) {
                *(short *)(actor + 0xfb4) = 0;
                actor[0x830] = 0;
                *(unsigned int *)(actor + 0x7a8) |= 0x10;
                fn_800FE8C0(actor, 1, 4);
                break;
            }
        }
        if (*(float *)(actor + 0x68) < lbl_802C62E8[0]) {
            *(float *)(actor + 0x70) = lbl_801FA4DC[0];
            *(float *)(actor + 0x68) -= lbl_801FA4E0[0];
        } else {
            *(float *)(actor + 0x70) = lbl_801FA4E4[0];
            *(float *)(actor + 0x68) += lbl_801FA4E0[0];
        }
        if (*(float *)(actor + 0x9e0) <= lbl_801FA4DC[0])
            *(float *)(actor + 0x9e0) = lbl_801FA4E8[0];
        ++actor[0x92];
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x9e0) -= step;
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x7dc) = lbl_801FA4DC[0];
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100;
            actor[0x830] = 0;
            fn_8004D6F4(actor, 1, 0);
        }
        break;
    }
}

void fn_80050D78(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217384[];
    extern float lbl_802C62E8[];
    extern const float lbl_801FA4F0[], lbl_801FA4F4[];
    extern const float lbl_801FA4F8[], lbl_801FA4FC[], lbl_801FA500[];
    extern const float lbl_801FA504[], lbl_801FA508[], lbl_801FA50C[];
    extern void *fn_800DD9A0(void *, void *);
    extern float fn_80032E28(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800DD9A0(actor, lbl_80217384);
        fn_80129E1C(actor, 4, 0);
        fn_800E348C(actor, 14, 0, 0, 0);
        *(float *)(actor + 0x2ec) = fn_80032E28(actor);
        if (!(*(unsigned int *)(actor + 0x7a8) & 0x100)) {
            if (++*(short *)(actor + 0xfb4) > 2) {
                *(short *)(actor + 0xfb4) = 0;
                fn_800FE8C0(actor, 1, 4);
                break;
            }
        }
        if (*(float *)(actor + 0x68) < lbl_802C62E8[0]) {
            *(float *)(actor + 0x70) = 0.0f;
            *(float *)(actor + 0x68) -= lbl_801FA4F0[0];
        } else {
            *(float *)(actor + 0x70) = lbl_801FA4F4[0];
            *(float *)(actor + 0x68) += lbl_801FA4F0[0];
        }
        if (*(float *)(actor + 0x9e0) <= 0.0f)
            *(float *)(actor + 0x9e0) = lbl_801FA4F8[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA4FC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA4F4[0])
            *(float *)(actor + 0x70) -= lbl_801FA500[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA504[0])
            *(float *)(actor + 0x70) += lbl_801FA500[0];
        *(float *)(actor + 0x9e0) -= step;
        if (*(float *)(actor + 0x9e0) <= 0.0f) {
            fn_800FE808(actor, step * lbl_801FA508[0], *(float *)(actor + 0x2ec));
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
            actor[0x830] = 0xff;
            actor[0x92]++;
        }
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x7dc) = 0.0f;
            fn_800A1B68(actor);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100;
            actor[0x830] = 0;
            *(unsigned int *)(actor + 0x7a8) &= ~0x10;
            fn_8004D6F4(actor, 1, 0);
        }
        break;
    case 2:
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), step * lbl_801FA4FC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FA4F4[0])
            *(float *)(actor + 0x70) -= lbl_801FA500[0];
        while (*(float *)(actor + 0x70) <= lbl_801FA504[0])
            *(float *)(actor + 0x70) += lbl_801FA500[0];
        fn_800FE808(actor, step * lbl_801FA50C[0], *(float *)(actor + 0x2ec));
        *(unsigned int *)(actor + 0x7a8) &= ~0x100;
        *(float *)(actor + 0x7dc) = 0.0f;
        fn_800A1B68(actor);
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_8004D6F4(actor, 1, 0);
        break;
    }
}

void fn_80051100(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80217384[0x38];
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8004D6F4(void *, int, int);

    unsigned char *a = actor;
    int stage;
    float frame = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92])
    {
    case 0:
        {
            void *template = lbl_80217384;
            /* Keep template address setup before the actor argument copy. */
            asm("" : : "r"(template));
            fn_800DD9A0(a, template);
        }
        fn_800E348C(a, 14, 0, 0, 0);
        do {
            *(float *)(a + 0x2ec) = 0.0f;
        } while (0);
        do {
            stage = a[0x92];
        } while (0);
        do {
            a[0x830] = 255;
        } while (0);
        a[0x92] = stage + 1;
        /* Fall through to the active reaction update. */
    case 1:
        *(float *)(a + 0x70) += fn_800E93E8(
            *(float *)(a + 0x70), *(float *)(a + 0x2ec),
            frame * 0.10471976f);
        while (*(float *)(a + 0x70) >= 3.1415927f)
            *(float *)(a + 0x70) -= 6.2831855f;
        while (*(float *)(a + 0x70) <= -3.1415927f)
            *(float *)(a + 0x70) += 6.2831855f;
        fn_800FE808(a, frame * -19.5f, *(float *)(a + 0x2ec));
        if (fn_800E36CC(a))
        {
            fn_8004D6F4(a, 1, 10);
            a[0x830] = 0;
        }
        break;
    }
}

void fn_80051270(void *actor)
{
    struct ShakeActor
    {
        unsigned char pad000[0x68];
        float z;
        unsigned char pad06c[0x92 - 0x6c];
        unsigned char stage;
        unsigned char pad093[0x9c - 0x93];
        unsigned short toggle;
        unsigned char pad09e[0xa4 - 0x9e];
        float timer;
        unsigned char pad0a8[0x7e0 - 0xa8];
        float countdown;
    } *a = actor;
    struct ShakeContext
    {
        unsigned char pad000[0xaa4];
        unsigned int input;
        unsigned char pad0aa8[0x52484 - 0xaa8];
        float frame;
    };
    extern struct ShakeContext *lbl_803381B0;
    extern void fn_8004D6F4(void *actor, int state, int action);
    float frame = lbl_803381B0->frame;

    a->timer += frame;
    a->countdown -= frame;
    switch (a->stage)
    {
    case 0:
        a->timer = 0.0f;
        a->toggle = 0;
        a->countdown = 30.0f;
        /* Fall through to the active shake update. */
    case 1:
        if (lbl_803381B0->input & 0x01000000u)
        {
            a->stage = 1;
            a->countdown = 30.0f;
        }
        a->toggle ^= 1;
        if (a->toggle)
            a->z += 5.0f;
        else
            a->z -= 5.0f;
        if (a->countdown <= 0.0f)
            fn_8004D6F4(a, 1, 0);
        break;
    }
}

void fn_80051368(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_800A1198(void *);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern float fn_800E9F74(float, int);
    extern float lbl_801FA550[];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[3];
    unsigned char *effect;
    int i;

    switch (actor[0x92]) {
    case 0:
        fn_800F947C(0, (float *)(actor + 0x60), actor[0x831]);
        fn_800A1198(actor);
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffb;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_80129E1C(actor, 10, 0);
        fn_80129E1C(actor, 17, 0);
        *(float *)(actor + 0xa4) = 0.0f;
        for (i = 0; i < 6; i++) {
            effect = 0;
            switch (i) {
            case 0:
                position[0] = fn_8019D6A4() * 10.0f + 5.0f;
                position[1] = (fn_8019D630() & 0) + 10.0f;
                position[2] = fn_8019D704() * 10.0f;
                effect = fn_800C513C(0x3be, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 1) + 0xa0));
                break;
            case 1:
                position[0] = fn_8019D6A4() * 20.0f + 5.0f;
                position[1] = (float)(fn_8019D630() & 3) + 17.0f;
                position[2] = fn_8019D704() * lbl_801FA550[0];
                effect = fn_800C513C(0x3bd, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 3) + 0xa0));
                break;
            case 2:
                position[0] = fn_8019D6A4() * 8.0f;
                position[1] = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                {
                    int bits = fn_8019D630() & 3;
                    register float neg4 asm("fr13") = -4.0f;
                    position[2] = neg4 - (float)(i * bits);
                }
                effect = fn_800C513C(0x3bf, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 8) + 0xa0));
                break;
            case 3:
                {
                    float random = fn_8019D6A4();
                    register float factor asm("fr0") = 12.0f;
                    register float product asm("fr1") = random * factor;
                    position[0] = product;
                }
                position[1] = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                {
                    int bits = fn_8019D630() & 3;
                    register float factor asm("fr13") = 4.0f;
                    position[2] = (float)(i * bits) + factor;
                }
                effect = fn_800C513C(0x3bf, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 11) + 0xa0));
                if (effect)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                break;
            case 4:
                fn_8019D6A4();
                position[0] = 10.0f;
                position[1] = (float)(i * (fn_8019D630() & 3)) + 5.0f * (i - 1);
                {
                    float random = fn_8019D704();
                    double four = (double)i;
                    /* Preserve the conversion and loop-constant lifetimes. */
                    asm("" : : "f"(four));
                    asm("" : : "f"(8.0f));
                    asm("" : : "f"(5.0f));

                    position[2] = random * (float)four;
                }
                effect = fn_800C513C(0x3c0, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 15) + 0xa0));
                break;
            case 5:
                fn_8019D6A4();
                position[0] = 10.0f;
                position[1] = 10.0f - (float)(i * (fn_8019D630() & 3));
                position[2] = fn_8019D704() * 5.0f;
                effect = fn_800C513C(0x3c0, 2, (float *)((unsigned char *)fn_8019D610(*(void **)(actor + 0x84), 18) + 0xa0));
                if (effect)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                break;
            }
            if (effect) {
                *(float *)(effect + 0xc4) = 0.97f;
                *(float *)(effect + 0x58) = -position[0];
                *(float *)(effect + 0x5c) = position[1];
                *(float *)(effect + 0x60) = position[2] * 1.7f;
                *(float *)(effect + 0x70) = -1.3f;
                *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
            }
        }
        actor[0x92]++;
        /* Fall through. */
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        *(float *)(actor + 0xa4) = fn_800E9F74(*(float *)(actor + 0xa4) - step, 2);
        if (*(float *)(actor + 0xa4) <= 0.0f) {
            *(float *)(actor + 0xa4) = 10.0f;
            actor[0x92] += 1;
        }
        break;
    case 6:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fff;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        break;
    }
}

void fn_80051880(void *actor) {
}

void fn_80051884(void *actor)
{
}

extern void fn_8004DE90(void *actor);

void fn_80051888(void *actor)
{
    fn_8004DE90(actor);
    *(unsigned short *)((unsigned char *)actor + 0x9BE) = 0;
}

void fn_800518BC(void *actor, float unused)
{
    struct ActorMode
    {
        unsigned char pad000[0x94];
        unsigned char kind;
        unsigned char pad095[0x9b4 - 0x95];
        short mode;
        unsigned char pad9b6[0x9d4 - 0x9b6];
        float value9d4;
        unsigned char pad9d8[4];
        float value9dc;
    } *p = actor;

    if (p->kind == 13)
    {
        if (p->value9dc <= 0.0f)
        {
            if (p->value9d4 <= 0.0f)
                p->mode = 0;
            else
                p->mode = 2;
        }
        else
        {
            if (p->value9d4 <= 0.0f)
                p->mode = 1;
            else
                p->mode = 3;
        }
    }
}
