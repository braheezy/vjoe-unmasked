#include "include_asm.h"

struct FacingContext;

struct FacingActor;

extern struct FacingContext *lbl_803381B0;

extern struct FacingActor lbl_802C6280;

void fn_80059ED8(unsigned char *actor, float value, int within)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8005B5F8(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8005D564(void *, int, int);
    extern const float lbl_801FACE0[], lbl_801FACE4[], lbl_801FACE8[], lbl_801FACEC[];
    extern const float lbl_801FACF8[], lbl_801FACFC[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), scale * lbl_801FACE0[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FACE4[0])
        *(float *)(actor + 0x70) -= lbl_801FACE8[0];
    while (*(float *)(actor + 0x70) <= lbl_801FACEC[0])
        *(float *)(actor + 0x70) += lbl_801FACE8[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x7a, frame, 1, 6);
        fn_8005D564(actor, 0, 0);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, scale + scale, *(float *)(actor + 0x70));
        if (fn_8005B5F8(actor, 0) == 0) {
            if (value <= (float)(int)actor[0x1042] * lbl_801FACF8[0] + lbl_801FACFC[0])
                fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

struct FacingContext;
struct FacingActor;
extern struct FacingContext *lbl_803381B0;
extern struct FacingActor lbl_802C6280;

void fn_8005A0A0(unsigned char *actor, float value, int within)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8005B5F8(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800133F8(unsigned char *, int);
    extern const float lbl_801FAD00[], lbl_801FAD04[], lbl_801FAD08[], lbl_801FAD0C[];
    extern const float lbl_801FAD18[], lbl_801FAD1C[], lbl_801FAD20[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                        *(float *)(actor + 0x70), scale * lbl_801FAD00[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FAD04[0])
        *(float *)(actor + 0x70) -= lbl_801FAD08[0];
    while (*(float *)(actor + 0x70) <= lbl_801FAD0C[0])
        *(float *)(actor + 0x70) += lbl_801FAD08[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x7a, frame, 1, 6);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, scale + scale, *(float *)(actor + 0x70));
        if (fn_8005B5F8(actor, 0) == 0) {
            if (value <= (float)(int)actor[0x1042] * lbl_801FAD18[0] + lbl_801FAD1C[0])
                fn_800FE8D8(actor, 1, 1, 3, 0);
        }
        if (*(float *)(actor + 0x7c4) <= lbl_801FAD20[0])
            fn_800133F8(actor, 0);
        break;
    }
}

void fn_8005A27C(unsigned char *actor, float value, int within)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8005B5F8(unsigned char *, int);
    extern int fn_800137E0(void *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8005D564(void *, int, int);
    extern void fn_800133F8(unsigned char *, int);
    extern unsigned int fn_8019D630(void);
    extern const float lbl_801FAD24[], lbl_801FAD28[], lbl_801FAD2C[], lbl_801FAD30[];
    extern const float lbl_801FAD34[], lbl_801FAD38[], lbl_801FAD48[], lbl_801FAD4C[];
    extern const float lbl_801FAD50[], lbl_801FAD54[], lbl_801FAD58[], lbl_801FAD5C[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float timer, limit;
    int level;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), (scale * lbl_801FAD24[0]) + (scale * lbl_801FAD24[0]));
    while (*(float *)(actor + 0x70) >= lbl_801FAD28[0])
        *(float *)(actor + 0x70) -= lbl_801FAD2C[0];
    while (*(float *)(actor + 0x70) <= lbl_801FAD30[0])
        *(float *)(actor + 0x70) += lbl_801FAD2C[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x7b, 0, 1, 2);
        fn_8005D564(actor, 0, 0);
        *(float *)(actor + 0xa4) = lbl_801FAD34[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if ((*(unsigned int *)(target + 0x90) & 0xffff0000U) == 0x01020000) {
            fn_800FE8D8(actor, 1, 1, 3, 0);
            break;
        }
        fn_800FE808(actor, -((scale + scale) + (scale + scale)), *(float *)(actor + 0x70));
        timer = *(float *)(actor + 0xa4) - scale;
        *(float *)(actor + 0xa4) = timer;
        if (*(unsigned int *)(actor + 0x174) & 0x20) {
            if (*(float *)(actor + 0x7c4) <= lbl_801FAD38[0] && within)
                fn_800133F8(actor, 0);
            else
                fn_800FE8C0(actor, 1, 4);
            break;
        }
        level = actor[0x1042];
        limit = (float)level * lbl_801FAD48[0] + lbl_801FAD4C[0];
        if (value > limit + limit) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        } else if (value < lbl_801FAD50[0]) {
            if ((*(unsigned int *)(target + 0x90) & 0xffff0000U) == 0x01100000) {
                fn_800FE8D8(actor, 1, 1, 8, 0);
            } else if (fn_800137E0(actor, 0)) {
                if ((fn_8019D630() & 1) && *(float *)(actor + 0x7c4) <= lbl_801FAD38[0]) {
                    fn_800133F8(actor, 1);
                    break;
                }
                if (actor[0x95] != 0)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                if (actor[0x95] > 1 && (fn_8019D630() & 1))
                    fn_800FE8D8(actor, 1, 1, 8, 0);
            }
        } else if (value >= (float)level * lbl_801FAD54[0] + lbl_801FAD58[0]) {
            if (within) {
                fn_800FE8D8(actor, 1, 1, 3, 0);
            } else if (timer >= lbl_801FAD5C[0]) {
                fn_800FE8D8(actor, 1, 1, 3, 0);
            }
            if (fn_8005B5F8(actor, 0))
                fn_800FE8D8(actor, 1, 1, 6, 0);
        } else if (timer < lbl_801FAD38[0] && level == 0 && within) {
            fn_800133F8(actor, 1);
        }
        break;
    }
}

void fn_8005A660(unsigned char *actor, float value, int within)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8005B5F8(unsigned char *, int);
    extern int fn_800137E0(void *, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8005D564(void *, int, int);
    extern void fn_800133F8(unsigned char *, int);
    extern unsigned int fn_8019D630(void);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_801FAD60[], lbl_801FAD64[], lbl_801FAD68[], lbl_801FAD6C[];
    extern const float lbl_801FAD70[], lbl_801FAD74[], lbl_801FAD80[], lbl_801FAD84[];
    extern const float lbl_801FAD88[], lbl_801FAD8C[], lbl_801FAD90[], lbl_801FAD94[];
    extern const float lbl_801FAD98[], lbl_801FAD9C[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned char *child;
    int level;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
        *(float *)(actor + 0x70), scale * lbl_801FAD60[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FAD64[0])
        *(float *)(actor + 0x70) -= lbl_801FAD68[0];
    while (*(float *)(actor + 0x70) <= lbl_801FAD6C[0])
        *(float *)(actor + 0x70) += lbl_801FAD68[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x77, 0, 1, 3);
        fn_8005D564(actor, 1, 0);
        child = fn_800F47C8(-1, 7, 0x97, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
        if (child)
            fn_800EA618(child + 0x250, actor, -1);
        *(float *)(actor + 0xa4) = lbl_801FAD74[0];
        actor[0x93]++;
        goto advance;
    case 2:
        fn_800E348C(actor, 0x78, 0, 1, 0);
        fn_8005D564(actor, 1, 1);
        actor[0x93]++;
    case 1:
    case 3:
    advance:
        if (fn_800E36CC(actor))
            actor[0x93]++;
        break;
    case 4:
        fn_800E348C(actor, 0x79, 0, 1, 0);
        fn_8005D564(actor, 1, 0);
        *(float *)(actor + 0xa8) = lbl_801FAD70[0];
        actor[0x93]++;
    case 5:
        if (fn_800E36CC(actor))
            actor[0x93] = 0;
        break;
    }
    if ((*(unsigned int *)(target + 0x90) & 0xffff0000U) == 0x01020000)
        return;
    if (*(unsigned int *)(actor + 0x174) & 0x20) {
        if (within && *(float *)(actor + 0x7c4) <= lbl_801FAD70[0]) {
            fn_800133F8(actor, 0);
        } else if (fn_8019D630() & 1) {
            fn_800FE8C0(actor, 1, 0x17);
        } else {
            fn_800FE8C0(actor, 1, 4);
        }
        return;
    }
    level = actor[0x1042];
    if (value > (float)level * lbl_801FAD80[0] + lbl_801FAD84[0] + lbl_801FAD88[0]) {
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) <= lbl_801FAD70[0])
            fn_800FE8D8(actor, 1, 1, 1, 0);
    } else if (value < lbl_801FAD8C[0]) {
        if (fn_8005B5F8(actor, 0))
            return;
        if (within && value < lbl_801FAD90[0]) {
            fn_800FE8C0(actor, 1, 0x21);
            return;
        }
        if (*(float *)(actor + 0x7c4) <= lbl_801FAD70[0]) {
            if (actor[0x7da] <= 2) {
                if (within) {
                    fn_800FE8C0(actor, 1, 0x21);
                    return;
                }
            } else {
                actor[0x7da] = 0;
                fn_800FE8C0(actor, 1, 0x22);
            }
        }
        if (fn_800137E0(actor, 0)) {
            if (actor[0x95])
                fn_800FE8D8(actor, 1, 1, 7, 0);
            if (actor[0x95] > 1 && (fn_8019D630() & 1))
                fn_800FE8D8(actor, 1, 1, 8, 0);
            return;
        }
    } else if (value <= (float)level * lbl_801FAD94[0] + lbl_801FAD98[0] - lbl_801FAD9C[0]) {
        if (fn_800137E0(actor, 0)) {
            fn_800FE8D8(actor, 1, 1, 2, 0);
            return;
        }
    }
    if (*(float *)(actor + 0x7c4) <= lbl_801FAD70[0])
        fn_800133F8(actor, 0);
}

void fn_8005AB44(unsigned char *actor, float value, int within)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8005D564(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FADA0[], lbl_801FADA4[], lbl_801FADA8[];
    extern const float lbl_801FADAC[], lbl_801FADB0[], lbl_801FADB4[], lbl_801FADB8[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 0x14, 4);
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FADA0[0];
        *(float *)(actor + 0x7f0) = lbl_801FADA4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801FADA8[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        if (*(float *)(actor + 0x70) < lbl_801FADA8[0])
            *(float *)(actor + 0x70) = lbl_801FADAC[0];
        else
            *(float *)(actor + 0x70) = lbl_801FADB0[0];
        fn_8005D564(actor, 0, 0);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FADAC[0]) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        } else {
            *(float *)(actor + 0x7ec) += scale * (*(float *)(actor + 0x7ec) > lbl_801FADAC[0] ? lbl_801FADB4[0] : lbl_801FADB8[0]);
        }
        break;
    }
}

struct FacingContext;
struct FacingActor;
extern struct FacingContext *lbl_803381B0;
extern struct FacingActor lbl_802C6280;

void fn_8005ACEC(unsigned char *actor, float value, int within)
{
    extern float fn_800E9358(void *, void *, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8005D564(void *, int, int);
    extern int fn_8005B5F8(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FADBC[], lbl_801FADC0[], lbl_801FADC4[];
    extern const float lbl_801FADC8[], lbl_801FADCC[], lbl_801FADD0[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                            *(float *)(actor + 0x70), scale * lbl_801FADBC[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FADC0[0])
        *(float *)(actor + 0x70) -= lbl_801FADC4[0];
    while (*(float *)(actor + 0x70) <= lbl_801FADC8[0])
        *(float *)(actor + 0x70) += lbl_801FADC4[0];
    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 2, frame, 5, 6);
        fn_8005D564(actor, 0, 0);
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (fn_8005B5F8(actor, 0) == 0) {
            if (value <= lbl_801FADCC[0] || actor[0x1042] != 0) {
                if (within)
                    fn_800FE8D8(actor, 1, 1, 3, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 1, 0);
            }
            fn_800FE808(actor, scale * lbl_801FADD0[0], *(float *)(actor + 0x70));
        }
        break;
    }
}

struct FacingContext;

extern struct FacingContext *lbl_803381B0;

void fn_8005AEBC(unsigned char *actor, float value)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8005D564(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern const float lbl_801FADD4[], lbl_801FADD8[], lbl_801FADDC[], lbl_801FADE0[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned int frame = (*(unsigned short *)(actor + 0x98) & 3) * 4;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 6, frame, 5, 6);
        fn_8005D564(actor, 0, 0);
        *(float *)(actor + 0xa4) = lbl_801FADD4[0];
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, -(scale * lbl_801FADD8[0]), *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) -= scale;
        if (*(float *)(actor + 0xa4) < lbl_801FADDC[0] || value > lbl_801FADE0[0]) {
            fn_800FE8D8(actor, 1, 1, 1, 0);
        }
        break;
    }
}

void fn_8005AFC8(unsigned char *actor, float value, int within)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern float fn_800E9358(void *, void *, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_8005D564(void *, int, int);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern const float lbl_801FADE4[], lbl_801FADE8[], lbl_801FADEC[];
    extern const float lbl_801FADF0[], lbl_801FADF4[], lbl_801FADF8[];
    extern const float lbl_801FADFC[], lbl_801FAE00[], lbl_801FAE04[];
    extern const float lbl_801FAE08[], lbl_801FAE0C[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 3, 0, 0x14, 4);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801FADE4[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801FADE8[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FADEC[0];
        if ((*(unsigned int *)(target + 0x90) & 0xffff0000U) == 0x010a0000)
            *(float *)(actor + 0x7f0) = lbl_801FADF0[0];
        else
            *(float *)(actor + 0x7f0) = lbl_801FADF4[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801FADF8[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 0x3f, 0);
        else
            fn_80129E1C(actor, 0x40, 0);
        fn_8005D564(actor, 0, 0);
        *(short *)(actor + 0xa2) = 0;
        actor[0x93]++;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        *(float *)(actor + 0x70) += fn_800E9358(actor + 0x60, target + 0x60,
                                             *(float *)(actor + 0x70), scale * lbl_801FADFC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FADE8[0])
            *(float *)(actor + 0x70) -= lbl_801FAE00[0];
        while (*(float *)(actor + 0x70) <= lbl_801FAE04[0])
            *(float *)(actor + 0x70) += lbl_801FAE00[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x2ec));
        if (*(unsigned int *)((unsigned char *)lbl_803381B0 + 0xaa4) & 0x40000000)
            *(unsigned int *)(actor + 0x7a8) |= 0x10;
        else
            *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
        if (*(unsigned int *)(actor + 0x174) & 0x20) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
            fn_800FE8C0(actor, 1, 4);
        }
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FADE4[0]) {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
            fn_800FE8D8(actor, 1, 1, 3, 0);
        } else if (*(float *)(actor + 0x7ec) > lbl_801FADE4[0]) {
            *(float *)(actor + 0x7ec) += scale * lbl_801FAE08[0];
        } else {
            *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
            *(float *)(actor + 0x7ec) += scale * lbl_801FAE0C[0];
        }
        break;
    }
}

void fn_8005B2CC(unsigned char *actor, float value, int within)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A26D0(void *);
    extern const float lbl_801FAE10[], lbl_801FAE14[], lbl_801FAE18[], lbl_801FAE1C[];
    extern const float lbl_801FAE20[], lbl_801FAE24[], lbl_801FAE28[], lbl_801FAE2C[];
    register float effectScale asm("fr30");
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    unsigned int i;
    unsigned char *effect;

    switch (actor[0x93]) {
    case 0:
        fn_800E348C(actor, 0x12, 3, 0x14, 4);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FAE10[0];
        else
            *(float *)(actor + 0x70) = lbl_801FAE14[0];
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x93]++;
        /* fall through */
    case 1:
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor))
            actor[0x93]++;
        break;
    case 2:
        fn_800E348C(actor, 0x13, 0, 0x11, 2);
        *(unsigned int *)(actor + 0x8c) &= ~0x8000U;
        actor[0x796] = 0;
        *(float *)(actor + 0xa4) = lbl_801FAE10[0];
        *(float *)(actor + 0xa8) = lbl_801FAE18[0];
        fn_80129E1C(actor, 0xc, 0);
        effectScale = lbl_801FAE1C[0];
        for (i = 0; i < 4; i++) {
            effect = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 2);
            if (effect) {
                *(float *)(effect + 0x9c) = effectScale;
                *(unsigned short *)(effect + 0xd4) = i * 30;
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
            }
        }
        actor[0x93]++;
        /* fall through */
    case 3:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0xa8) * scale, *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += scale;
        *(float *)(actor + 0xa8) -= scale;
        if (*(float *)(actor + 0xa4) >= lbl_801FAE20[0] ||
            *(float *)(actor + 0xa8) <= lbl_801FAE10[0])
            actor[0x93]++;
        break;
    case 4:
        fn_800E348C(actor, 0xa, 0, 5, 2);
        *(float *)(actor + 0xa4) = lbl_801FAE10[0];
        actor[0x93]++;
        /* fall through */
    case 5:
        fn_800E36CC(actor);
        fn_800FE808(actor, scale * lbl_801FAE24[0], *(float *)(actor + 0x70));
        *(float *)(actor + 0xa4) += scale;
        if (*(float *)(actor + 0xa4) >= lbl_801FAE28[0])
            actor[0x93]++;
        break;
    case 6:
        fn_800E348C(actor, 0xb, 0, 0, 6);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x796] = 0;
        actor[0x93]++;
        /* fall through */
    case 7:
        *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
        if (fn_800E36CC(actor)) {
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_800FE8C0(actor, 1, 0);
        }
        fn_800FE808(actor, scale * lbl_801FAE2C[0], *(float *)(actor + 0x70));
        break;
    }
}

int fn_8005B5F8(unsigned char *actor, int mode)
{
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    float height;
    unsigned char *target = (unsigned char *)&lbl_802C6280;

    if (*(float *)(target + 0x64) >= *(float *)(actor + 0x64) + 200.0f) {
        if (mode == 0 && (height = *(float *)(actor + 0xa94)) > *(float *)(actor + 0x64) &&
            height < *(float *)(actor + 0x2e0) &&
            height == *(float *)(target + 0x2d4)) {
            fn_800FE8D8(actor, 1, 0x14, 0, 1);
            return 1;
        }
        if ((height = *(float *)(actor + 0xa50)) > *(float *)(actor + 0x64) &&
            height < *(float *)(actor + 0x2e0) &&
            height != *(float *)(actor + 0x2d4) &&
            height > *(float *)(actor + 0x2d4) + 150.0f) {
            fn_800FE8D8(actor, 1, 0x14, 0, 0);
            return 1;
        }
    } else if (*(float *)(target + 0x64) <= *(float *)(actor + 0x64) - 100.0f &&
               (*(unsigned int *)(actor + 0x2fc) & 0xff000000U) == 0x7f000000) {
        fn_800FE8C0(actor, 1, 0x15);
        return 2;
    }

    if ((height = *(float *)(actor + 0xad8)) <= *(float *)(actor + 0x2d4) + 110.0f &&
        height >= *(float *)(actor + 0x2d4) + 50.0f) {
        if (*(float *)(actor + 0x70) < 1.5707964f) {
            if (*(float *)(target + 0x68) > *(float *)(actor + 0x68)) {
                if (actor[0x94] == 0x14)
                    ++*(short *)(actor + 0xa2);
                if (*(short *)(actor + 0xa2) > 2)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        } else {
            if (*(float *)(target + 0x68) < *(float *)(actor + 0x68)) {
                if (actor[0x94] == 0x14)
                    ++*(short *)(actor + 0xa2);
                if (*(short *)(actor + 0xa2) > 2)
                    fn_800FE8D8(actor, 1, 1, 7, 0);
                else
                    fn_800FE8D8(actor, 1, 1, 4, 0);
                return 1;
            }
        }
    }
    if ((height = *(float *)(actor + 0xa50)) > *(float *)(actor + 0x64) &&
        height < *(float *)(actor + 0x2e0) &&
        height != *(float *)(actor + 0x2d4) &&
        *(float *)(actor + 0x2d4) + 150.0f < height &&
        height < *(float *)(actor + 0x2d4) + 250.0f &&
        *(float *)(actor + 0x2d4) - 60.0f <= *(float *)(target + 0x2d4) &&
        *(float *)(target + 0x2d4) <= *(float *)(actor + 0x2d4) + 60.0f &&
        (*(float *)(actor + 0xad4) != 0.0f || *(int *)(actor + 0xadc) != 0)) {
        fn_800FE8D8(actor, 1, 0x14, 0, 0);
        return 1;
    }
    return 0;
}

struct FacingActor;

extern struct FacingActor lbl_802C6280;

extern int fn_800E36CC(unsigned char *);

extern void fn_800FE8C0(void *, int, int);

extern void (*lbl_80217BE0[])(unsigned char *, float, int);

void fn_8005B8BC(unsigned char *actor)
{
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    float distance;
    int within;

    if (*(int *)((unsigned char *)lbl_803381B0 + 0xaac) < 0 &&
        *(float *)(actor + 0x64) < *(float *)(target + 0x28d0) + 50.0f &&
        *(float *)(actor + 0x64) > *(float *)(target + 0x28d0) - 50.0f &&
        actor[0x1043] == target[0x28e5] &&
        (unsigned int)actor[0x1042] < (unsigned int)target[0x28e4]) {
        fn_800E36CC(actor);
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) + 20.0f &&
        actor[0x7e7] == 0) {
        fn_800FE8C0(actor, 1, 8);
        return;
    }
    distance = *(float *)(actor + 0x68) - *(float *)(target + 0x68);
    if (distance < 0.0f)
        distance = -distance;
    within = 1;
    if (*(float *)(target + 0x64) - 101.0f > *(float *)(actor + 0x64))
        within = 0;
    if (*(float *)(target + 0x64) + 101.0f < *(float *)(actor + 0x64))
        within = 0;
    if (*(unsigned int *)((unsigned char *)lbl_803381B0 + 0xaa8) & 0x40000000)
        *(float *)(actor + 0x7c4) = 0.0f;
    lbl_80217BE0[actor[0x92]](actor, distance, within);
    if (actor[0x92] == 3)
        *(float *)(actor + 0x7c4) -= scale;
}

void fn_8005BA48(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    struct EffectState { Vector position; int zero; unsigned char state[4]; float scale; };
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_80012E44(void *, int);
    extern void fn_800A23F8(void *, void (*)(void *, int), int, unsigned int, float);
    extern void fn_8005D564(void *, int, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800A26D0(void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800A1780(void *, void *, float);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800E9668(void *, float *);
    extern unsigned char lbl_80217C40[], lbl_80217C41[], lbl_80217D28[], lbl_80217E40[];
    extern const float lbl_801FAE64[], lbl_801FAE68[], lbl_801FAE6C[], lbl_801FAE70[];
    extern const float lbl_801FAE74[], lbl_801FAE78[], lbl_801FAE7C[], lbl_801FAE80[];
    extern const float lbl_801FAE88[], lbl_801FAE8C[], lbl_801FAE90[];
    extern const float lbl_801FAE94[], lbl_801FAE98[], lbl_801FAE9C[], lbl_801FAEA0[];
    extern const float lbl_801FAEA4[], lbl_801FAEA8[], lbl_801FAEAC[], lbl_801FAEB0[];
    extern const float lbl_801FAEB4[], lbl_801FAEB8[], lbl_801FAEBC[], lbl_801FAEC0[];
    Vector position __attribute__((aligned(8)));
    unsigned char *effect;
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);

#define F(p,o) (*(float *)((p)+(o)))
#define U(p,o) (*(unsigned int *)((p)+(o)))
#define H(p,o) (*(short *)((p)+(o)))
#define P(p,o) (*(unsigned char **)((p)+(o)))

    if (F(target,0x64) > F(actor,0x64))
        F(actor,0x7ec) = scale * lbl_801FAE64[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor,0x41,0,4,4);
        switch (fn_8019D630() & 3) {
        case 0: fn_80129E1C(actor,0x3c,0); break;
        case 1: fn_80129E1C(actor,0x43,0); break;
        case 2: fn_80129E1C(actor,0x41,0); break;
        case 3: fn_80129E1C(actor,0x3c,0); break;
        }
        if (F(target,0x68) > F(actor,0x68)) F(actor,0x2ec) = lbl_801FAE68[0];
        else F(actor,0x2ec) = lbl_801FAE6C[0];
        actor[0x796] = *(unsigned short *)(actor+0xfb4) = 0;
        actor[0x93] = fn_8019D630() & 3;
        fn_800A23F8(actor,fn_80012E44,12000,0,lbl_801FAE70[0]);
        U(actor,0x7a8) |= 0x1000;
        fn_8005D564(actor,1,1);
        U(actor,0x7a8) |= 0x40;
        F(actor,0x7c4) = fn_8019D704() * lbl_801FAE74[0] + lbl_801FAE78[0];
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor,0x42,0,1,4);
        position.z = position.y = position.x = lbl_801FAE68[0];
        effect = fn_800C513C(0x123,0x15,&position);
        if (effect) {
            struct EffectState *state = (struct EffectState *)(effect + 0x114);
            F(effect,0x238) = lbl_801FAE7C[0];
            F(effect,0x98) = lbl_801FAE80[0];
            U(effect,0x10c) = 0x1040100;
            fn_800EA618(effect + 0x258,actor,0);
            state->position.x = position.x;
            state->position.y = position.y;
            state->position.z = position.z;
            state->zero = 0;
            state->state[0] = actor[0x90];
            state->state[1] = actor[0x91];
            state->state[2] = actor[0x92];
            state->state[3] = actor[0x93];
            state->scale = F(effect,0x98);
        }
        P(actor,0xfe0) = effect;
        fn_80129E1C(actor,0x2e,0);
        H(actor,0x9c) = 0;
        actor[0x92]++;
        /* Fall through. */
    case 3:
        if (U((unsigned char *)lbl_803381B0,0xaa4) & 0x40000000) {
            U(actor,0x8c) &= ~0x10;
            U(actor,0x7a8) &= ~0x10;
            U(actor,0x8c) |= 0x700;
            actor[0x277] = 255;
        } else {
            U(actor,0x8c) |= 0x10;
            U(actor,0x7a8) |= 0x10;
            U(actor,0x8c) &= ~0x700;
            actor[0x277] = 180;
        }
        if (fn_800E36CC(actor)) {
            if (++H(actor,0x9c) > 2) actor[0x92]++;
            else fn_80129E1C(actor,0x2f,0);
        }
        if (F(actor,0xa50) >= F(actor,0x64) || (U(actor,0x174) & 0x20))
            F(actor,0x64) += scale * 10.0f;
        break;
    case 4:
        U(actor,0x8c) |= 0x10;
        U(actor,0x8c) &= ~0x700;
        U(actor,0x8c) &= ~4;
        actor[0x277] = 255;
        U(actor,0x7a8) &= ~0x10;
        effect = P(actor,0xfe0);
        if (effect && fn_800C3358(effect,0x123)) {
            F(effect,0xc4) = lbl_801FAE88[0];
            U(effect,0x10c) = 0x1040100;
            H(effect,0xd4) = 0;
            U(effect,0xd0) &= ~0x3000;
            fn_800EA618(effect + 0x258,0,0);
            F(effect,0xa0) = lbl_801FAE8C[0];
            effect[0xa4] = 3;
        }
        P(actor,0xfe0) = 0;
        fn_8005D564(actor,0,0);
        F(actor,0xa4) = lbl_801FAE68[0];
        F(actor,0xa8) = 10.0f;
        actor[0x92]++;
        /* Fall through. */
    case 5:
        fn_800E36CC(actor);
        if ((U((unsigned char *)lbl_803381B0,0xaa4) & 0x40000000) &&
            ((unsigned char *)lbl_803381B0)[0x52453]) {
            U(actor,0x8c) &= ~0x10;
            U(actor,0x8c) |= 0x704;
            actor[0x277] = 255;
            F(actor,0x70) += fn_800E9358(actor+0x60,target+0x60,F(actor,0x70),scale*lbl_801FAE90[0]*lbl_801FAE94[0]);
            while (F(actor,0x70) >= lbl_801FAE6C[0]) F(actor,0x70) -= lbl_801FAE98[0];
            while (F(actor,0x70) <= lbl_801FAE9C[0]) F(actor,0x70) += lbl_801FAE98[0];
            F(actor,0x60) += (F(target,0x60)-F(actor,0x60))/10.0f*F(actor,0xa4)/10.0f;
            F(actor,0x64) += (F(target,0x64)-F(actor,0x64))/10.0f*F(actor,0xa4)/10.0f;
            if (F(target,0x64) < F(actor,0x64)) {
                if (F(target,0x68) > F(actor,0x68)) { F(actor,0x68) += (F(target,0x68)-lbl_801FAE94[0]-F(actor,0x68))/10.0f*F(actor,0xa4)/10.0f; }
                else { F(actor,0x68) += (F(target,0x68)+lbl_801FAE94[0]-F(actor,0x68))/10.0f*F(actor,0xa4)/10.0f; }
            } else {
                if (F(target,0x68) > F(actor,0x68)) { F(actor,0x68) += (F(target,0x68)-lbl_801FAEA0[0]-F(actor,0x68))/10.0f*F(actor,0xa4)/10.0f; }
                else { F(actor,0x68) += (F(target,0x68)+lbl_801FAEA0[0]-F(actor,0x68))/10.0f*F(actor,0xa4)/10.0f; }
            }
            F(actor,0xa4) += scale * lbl_801FAEA4[0];
            F(actor,0xa8) += scale;
            if (F(actor,0xa8) >= lbl_801FAE70[0]) {
                fn_8009F3C4(-1,0x16b017,250,0,F(actor,0x70),255,F(actor,0x25c),F(actor,0x260),F(actor,0x264),0x202,actor[0x831],actor[0x794]);
                F(actor,0xa8) = lbl_801FAE68[0];
            }
        } else {
            U(actor,0x8c) |= 0x10;
            U(actor,0x8c) &= ~0x700;
            actor[0x277] -= 30;
            if (actor[0x277] <= 30) U(actor,0x8c) &= ~4;
            F(actor,0x70) += fn_800E9358(actor+0x60,target+0x60,F(actor,0x70),scale*lbl_801FAE90[0]*10.0f);
            while (F(actor,0x70) >= lbl_801FAE6C[0]) F(actor,0x70) -= lbl_801FAE98[0];
            while (F(actor,0x70) <= lbl_801FAE9C[0]) F(actor,0x70) += lbl_801FAE98[0];
            F(actor,0x60) += (F(target,0x60)-F(actor,0x60))/10.0f*F(actor,0xa4);
            F(actor,0x64) += (F(target,0x64)-F(actor,0x64))/10.0f*F(actor,0xa4);
            if (F(target,0x64) < F(actor,0x64)) {
                if (F(target,0x68) > F(actor,0x68)) { F(actor,0x68) += (F(target,0x68)-lbl_801FAEA8[0]-F(actor,0x68))/10.0f*F(actor,0xa4); }
                else { F(actor,0x68) += (F(target,0x68)+lbl_801FAEA8[0]-F(actor,0x68))/10.0f*F(actor,0xa4); }
            } else {
                if (F(target,0x68) > F(actor,0x68)) { F(actor,0x68) += (F(target,0x68)-lbl_801FAEAC[0]-F(actor,0x68))/10.0f*F(actor,0xa4); }
                else { F(actor,0x68) += (F(target,0x68)+lbl_801FAEAC[0]-F(actor,0x68))/10.0f*F(actor,0xa4); }
            }
            F(actor,0xa4) += scale;
        }
        if (F(actor,0xa50) >= F(actor,0x64) || (U(actor,0x174) & 0x20))
            F(actor,0x64) += scale * 10.0f;
        if (F(actor,0x64) < F(actor,0x2d4)) F(actor,0x64) = F(actor,0x2d4);
        if (F(actor,0xa4) >= 10.0f) {
            U(actor,0x7a8) &= ~0x1000;
            if (actor[0x1041] == 1) fn_800A26D0(actor);
            actor[0x277] = 40;
            actor[0x92]++;
        }
        break;
    case 6:
        U(actor,0x8c) |= 4;
        if (actor[0x277] < 215) actor[0x277] += 40;
        else {
            U(actor,0x8c) &= ~0x10;
            U(actor,0x8c) |= 0x704;
            actor[0x277] = 255;
            if (F(target,0x68) > F(actor,0x68)) F(actor,0x2ec) = lbl_801FAE68[0];
            else F(actor,0x2ec) = lbl_801FAE6C[0];
            if (F(actor,0x2d4)+lbl_801FAE94[0] < F(actor,0x64)) actor[0x92]++;
            else {
                U(actor,0x7a8) &= ~0x40;
                if (fn_8019D630() & 1) actor[0x93] = 1;
                else actor[0x93] = 2;
                fn_800FE8D8(actor,1,0x21,2,actor[0x93]);
                if ((U((unsigned char *)lbl_803381B0,0xaa4) & 0x40000000) &&
                    ((unsigned char *)lbl_803381B0)[0x52453]) {
                    position.x = lbl_801FAE68[0];
                    if (actor[0x93] & 1) position.y = lbl_801FAEB0[0];
                    else position.y = lbl_801FAE74[0];
                    if (F(actor,0x2ec) > lbl_801FAEB4[0]) position.z = lbl_801FAEB8[0];
                    else position.z = lbl_801FAEBC[0];
                    fn_800A1780(actor,&position,lbl_801FAEC0[0]);
                }
            }
        }
        break;
    case 7:
        fn_80129E1C(actor,0x34,0);
        if (F(actor,0x2ec) < lbl_801FAEB4[0]) F(actor,0x70) = lbl_801FAE68[0];
        else F(actor,0x70) = lbl_801FAE6C[0];
        actor[0x7d0]++;
        fn_800FE664(actor,lbl_80217C40);
        actor[0x796] = *(unsigned short *)(actor+0xfb4) = 0;
        fn_8005D564(actor,1,1);
        actor[0x92]++;
        /* Fall through. */
    case 8:
        if (fn_800FE6DC(actor,lbl_80217C40,actor[0x796])) {
            fn_800DD9A0(actor,lbl_80217D28);
            fn_800DD9A0(actor,lbl_80217E40);
        }
        if ((float)(int)lbl_80217C41[0] < F(actor,0xf4)) actor[0x830] = 0;
        fn_800E9668(actor,(float *)(actor+0x268));
        if (fn_800E36CC(actor)) {
            U(actor,0x7a8) &= ~0x10;
            actor[0x830] = 0;
            actor[0x796] = 0;
            fn_8005D564(actor,0,0);
            U(actor,0x7a8) &= ~0x100;
            F(actor,0x7dc) = lbl_801FAE68[0];
            fn_800FE8D8(actor,1,8,1,8);
        }
        if (actor[0x796] == 0) F(actor,0x7ec) = F(target,0x7ec);
        break;
    }
#undef F
#undef U
#undef H
#undef P
}

void fn_8005C608(unsigned char *actor)
{
    extern unsigned int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8005D564(void *, int, int);
    extern int fn_8005D4C4(struct FacingActor *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800A1780(void *, void *, float);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800FAD58(int, void *);
    extern void fn_800A26D0(void *);
    extern void fn_80018DA8(unsigned char *);
    extern void fn_800A0C40(void *, void *, int, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800E9668(void *, float *);
    extern void fn_80012E44(void *, int);
    extern void fn_800A241C(void *, void (*)(void *, int), int);
    extern void fn_800A1924(void *, float *, float *, int, int);
    struct ActionEntry { unsigned char animation, frame, padding[6]; };
    extern struct ActionEntry lbl_80217C20[];
    extern unsigned char lbl_80217C48[];
    extern const float lbl_801FAED0[], lbl_801FAED4[], lbl_801FAED8[], lbl_801FAEDC[];
    extern const float lbl_801FAEE0[], lbl_801FAEE4[], lbl_801FAEE8[], lbl_801FAEEC[];
    extern const float lbl_801FAEF0[], lbl_801FAEF4[], lbl_801FAEF8[], lbl_801FAEFC[];
    extern const float lbl_801FAF00[], lbl_801FAF04[], lbl_801FAF08[], lbl_801FAF0C[];
    extern const float lbl_801FAF10[], lbl_801FAF14[], lbl_801FAF20[], lbl_801FAF24[], lbl_801FAF28[];
    float values[3] __attribute__((aligned(8)));
    float first[3] __attribute__((aligned(8)));
    float second[3] __attribute__((aligned(8)));
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;
    int result;
    float frame;

    switch (actor[0x92]) {
    case 0:
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x2ec) = lbl_801FAED0[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801FAED4[0];
        if (fn_8019D630() & 1)
            actor[0x93] = 1;
        else
            actor[0x93] = 2;
        if (actor[0x93] & 1) {
            fn_800E348C(actor, 0x7c, 0, 0x10, 4);
            fn_8005D564(actor, 1, 1);
        } else {
            fn_800E348C(actor, 0x85, 0, 0x10, 4);
            fn_8005D564(actor, 0, 0);
        }
        values[0] = lbl_801FAED0[0];
        if (actor[0x93] & 1)
            values[1] = lbl_801FAED8[0];
        else
            values[1] = lbl_801FAEDC[0];
        if (*(float *)(actor + 0x2ec) > lbl_801FAEE0[0])
            values[2] = lbl_801FAEE4[0];
        else
            values[2] = lbl_801FAEE8[0];
        fn_800A1780(actor, values, lbl_801FAEEC[0]);
        if (actor[0x1041] == 1)
            actor[0x830] = 0xff;
        {
            register int zero asm("r0") = 0;
            *(float *)(actor + 0xa8) = lbl_801FAEF0[0];
            *(unsigned short *)(actor + 0xfb4) = zero;
            actor[0x796] = zero;
            actor[0x7d2] = zero;
        }
        if (actor[0x94] == 8)
            actor[0x7d2] = 3;
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor) || fn_8005D4C4((struct FacingActor *)actor))
            actor[0x92]++;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            *(float *)(actor + 0x2ec), scale * lbl_801FAEF4[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FAED4[0])
            *(float *)(actor + 0x70) -= lbl_801FAEF8[0];
        while (*(float *)(actor + 0x70) <= lbl_801FAEFC[0])
            *(float *)(actor + 0x70) += lbl_801FAEF8[0];
        frame = *(float *)(actor + 0xf4);
        if (!(actor[0x93] & 1) &&
            (frame == lbl_801FAF00[0] || frame == lbl_801FAF04[0]))
            fn_80129E1C(actor, 0xf, 0);
        break;
    case 2:
        fn_80129E1C(actor, 0x34, 0);
        if (*(float *)(actor + 0x2ec) < lbl_801FAEE0[0])
            *(float *)(actor + 0x70) = lbl_801FAED0[0];
        else
            *(float *)(actor + 0x70) = lbl_801FAED4[0];
        actor[0x7d0]++;
        fn_800FE664(actor, (unsigned char *)&lbl_80217C20[actor[0x93]]);
        if (actor[0x93] == 2)
            fn_8005D564(actor, 0, 1);
        else
            fn_8005D564(actor, 1, 1);
        {
            register int zero asm("r0") = 0;
            *(unsigned short *)(actor + 0xfb4) = zero;
            actor[0x796] = zero;
        }
        *(float *)(actor + 0x7c4) = fn_8019D704() * lbl_801FAEDC[0] + lbl_801FAF08[0];
        actor[0x92]++;
        /* fall through */
    case 3:
        if (fn_800FE6DC(actor, (unsigned char *)&lbl_80217C20[actor[0x93]], actor[0x796])) {
            result = fn_800FAC90(actor, actor[0x93], lbl_801FAF0C[0]);
            if (result > 0) {
                if (actor[0x796] == 0)
                    fn_800FAD58(result, actor);
                actor[0x796] = 1;
                if (actor[0x1041] == 1)
                    fn_800A26D0(actor);
                fn_80018DA8(actor);
                values[1] = *(float *)(actor + 0x7c) * lbl_801FAF10[0];
                values[0] = lbl_801FAED0[0];
                values[2] = lbl_801FAED0[0];
                fn_800A0C40(actor, values, 1, lbl_801FAF14[0]);
                if (actor[0x95] == 0)
                    actor[0x92] = 4;
            } else {
                fn_800DD9A0(actor, lbl_80217C48 + actor[0x93] * 0x38);
                fn_800DD9A0(actor, lbl_80217C48 + 0x118 + actor[0x93] * 0x38);
            }
        }
        if ((float)(int)lbl_80217C20[actor[0x93]].frame < *(float *)(actor + 0xf4))
            actor[0x830] = 0;
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            actor[0x796] = 0;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_8005D564(actor, 0, 0);
            *(unsigned int *)(actor + 0x7a8) &= ~0x100U;
            *(float *)(actor + 0x7dc) = lbl_801FAED0[0];
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    case 4:
        switch (actor[0x93]) {
        case 0: fn_800E348C(actor, 0x38, 0, 0x10, 1); break;
        case 1: fn_800E348C(actor, 0x36, 0, 0x10, 1); break;
        case 2: fn_800E348C(actor, 0x39, 0, 0x10, 1); break;
        case 3: fn_800E348C(actor, 0x37, 0, 0x10, 1); break;
        }
        if (actor[0x93] != 1)
            fn_8005D564(actor, 1, 1);
        fn_800A241C(actor, fn_80012E44, 0x708);
        actor[0x830] = 0;
        fn_80018DA8(actor);
        values[1] = *(float *)(actor + 0x7c) * lbl_801FAF10[0];
        values[0] = lbl_801FAED0[0];
        values[2] = lbl_801FAED0[0];
        fn_800A0C40(actor, values, 1, lbl_801FAF14[0]);
        if (*(float *)(actor + 0x7dc) <= lbl_801FAED0[0])
            *(float *)(actor + 0x7dc) = lbl_801FAF20[0];
        *(unsigned int *)(actor + 0x7a8) &= ~0x10U;
        first[1] = lbl_801FAF24[0];
        second[0] = lbl_801FAEDC[0];
        first[0] = lbl_801FAED0[0];
        first[2] = lbl_801FAED0[0];
        second[1] = lbl_801FAED0[0];
        second[2] = lbl_801FAF28[0];
        fn_800A1924(actor, first, second, 4, 1);
        actor[0x92]++;
        /* fall through */
    case 5:
        if (fn_800E36CC(actor)) {
            actor[0x796] = 0;
            actor[0x830] = 0;
            fn_800FE8C0(actor, 1, 7);
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void fn_8005CD2C(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8005D564(void *, int, int);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800A1CC4(void *, int);
    extern void *fn_800A031C(int, void *, void *, float);
    extern void fn_800133F8(unsigned char *, int);
    extern const float lbl_801FAF2C[], lbl_801FAF30[], lbl_801FAF34[], lbl_801FAF38[];
    extern const float lbl_801FAF3C[], lbl_801FAF40[], lbl_801FAF44[], lbl_801FAF48[];
    extern const float lbl_801FAF4C[], lbl_801FAF50[], lbl_801FAF54[], lbl_801FAF58[];
    Vector position __attribute__((aligned(8))), target __attribute__((aligned(8)));
    float matrix[12];
    Vector rotation __attribute__((aligned(8)));
    unsigned char *other;
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    float limit;

    fn_800067D0(*(signed char *)(actor + 0x794),
                *(unsigned int *)(actor + 0x8c) & 0x80000u,
                actor + 0x60, actor + 0x6c, 0, &position, &target, 0);
    limit = fn_800E91BC(&position, (unsigned char *)lbl_803381B0 + 0x19e8);
    *(float *)(actor + 0x70) += fn_800E93E8(target.y, limit,
        (scale * lbl_801FAF2C[0]) + (scale * lbl_801FAF2C[0]));
    while (*(float *)(actor + 0x70) >= lbl_801FAF30[0])
        *(float *)(actor + 0x70) -= lbl_801FAF34[0];
    while (*(float *)(actor + 0x70) <= lbl_801FAF38[0])
        *(float *)(actor + 0x70) += lbl_801FAF34[0];
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x81, 0, 0, 4);
        fn_8005D564(actor, 1, 1);
        actor[0x92]++;
        /* fall through */
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x7f, 0, 0, 4);
        fn_8005D564(actor, 0, 1);
        actor[0x92]++;
        /* fall through */
    case 3:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 4:
        *(float *)(actor + 0xa4) += scale;
        if (*(float *)(actor + 0xa4) >= lbl_801FAF3C[0])
            actor[0x92]++;
        break;
    case 5:
        fn_800E348C(actor, 0x80, 0, 0, 4);
        *(float *)(actor + 0x7c4) = fn_8019D704() * lbl_801FAF40[0] + lbl_801FAF44[0];
        fn_8005D564(actor, 1, 1);
        fn_80129E1C(actor, 0x3a, 0);
        fn_80129E1C(actor, 0x3e, 0);
        position.x = *(float *)(actor + 0x78) * lbl_801FAF48[0];
        position.y = *(float *)(actor + 0x7c) * lbl_801FAF4C[0];
        position.z = *(float *)(actor + 0x80) * lbl_801FAF50[0];
        rotation = *(Vector *)(actor + 0x6c);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&position, (float *)&position);
        fn_801C8C60((float *)(actor + 0x60), (float *)&position, (float *)&position);
        other = fn_800A1CC4(actor, 0x89);
        if (other != 0)
            target = *(Vector *)(other + 0x60);
        else
            target = *(Vector *)(actor + 0x60);
        target.y += lbl_801FAF54[0];
        fn_800A031C(0x90, &position, &target, lbl_801FAF58[0]);
        actor[0x92]++;
        /* fall through */
    case 6:
        if (fn_800E36CC(actor)) {
            fn_8005D564(actor, 0, 0);
            fn_800133F8(actor, 0);
        }
        break;
    }
}

void fn_8005D0CC(void *actor) {
}

void fn_8005D0D0(unsigned char *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern float fn_8019D704(void);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800A26D0(void *);
    extern unsigned char lbl_80214510[];
    extern const float lbl_801FAF5C[], lbl_801FAF60[], lbl_801FAF64[], lbl_801FAF68[];
    extern const float lbl_801FAF6C[], lbl_801FAF70[], lbl_801FAF74[], lbl_801FAF78[];
    extern const float lbl_801FAF7C[], lbl_801FAF80[], lbl_801FAF84[], lbl_801FAF88[];
    extern const float lbl_801FAF8C[];
    float scale = *(float *)((unsigned char *)lbl_803381B0 + 0x52484);
    unsigned char *target = (unsigned char *)&lbl_802C6280;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 3, 0, 0x10, 6);
        if (*(float *)(target + 0x68) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FAF5C[0];
        else
            *(float *)(actor + 0x70) = lbl_801FAF60[0];
        actor[0x7e7] = 1;
        *(float *)(actor + 0x7ec) = lbl_801FAF64[0];
        *(float *)(actor + 0x7f0) = lbl_801FAF68[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= lbl_801FAF6C[0])
            *(unsigned int *)(actor + 0x7e8) = 0x82000101;
        else
            *(unsigned int *)(actor + 0x7e8) = 0x81000101;
        if (actor[0x94] == 0x14)
            fn_80129E1C(actor, 0x42, 0);
        actor[0x92]++;
        /* fall through */
    case 1:
        if (*(float *)(actor + 0x7ec) > lbl_801FAF5C[0])
            *(float *)(actor + 0x7ec) += scale * lbl_801FAF70[0];
        else
            *(float *)(actor + 0x7ec) += scale * lbl_801FAF74[0];
        if (*(float *)(actor + 0xf4) > lbl_801FAF78[0])
            actor[0x92]++;
        fn_800E36CC(actor);
        break;
    case 2:
        fn_800E348C(actor, 0x16, 0, 0x11, 6);
        actor[0x92]++;
        /* fall through */
    case 3:
        if (*(float *)(actor + 0x7ec) > lbl_801FAF5C[0])
            *(float *)(actor + 0x7ec) += scale * lbl_801FAF70[0];
        else
            *(float *)(actor + 0x7ec) += scale * lbl_801FAF74[0];
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x7ec) <= scale * lbl_801FAF7C[0])
            actor[0x92]++;
        fn_800E36CC(actor);
        break;
    case 4:
        *(unsigned int *)(actor + 0x7a8) |= 0x40;
        *(float *)(actor + 0x7ec) = scale * lbl_801FAF80[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 5:
        fn_800E348C(actor, 0x17, 0, 0x10, 6);
        fn_80129E1C(actor, 2, 0);
        actor[0x92]++;
        /* fall through */
    case 6:
        *(float *)(actor + 0x7ec) += scale * lbl_801FAF70[0];
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 7:
        fn_800E348C(actor, 0x18, 0, 0x10, 6);
        fn_80129E1C(actor, 0xd, 0);
        *(float *)(actor + 0x7c4) = fn_8019D704() * lbl_801FAF84[0] + lbl_801FAF88[0];
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        actor[0x796] = 0;
        *(float *)(actor + 0x7f0) = lbl_801FAF8C[0];
        actor[0x92]++;
        /* fall through */
    case 8:
        fn_800E36CC(actor);
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80214510);
        else
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
        fn_800FE808(actor, *(float *)(actor + 0x7f0) * scale, *(float *)(actor + 0x70));
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) &&
            actor[0x7e7] == 0 && *(float *)(actor + 0x7ec) <= lbl_801FAF5C[0]) {
            *(unsigned int *)(actor + 0x8c) |= 0x8000;
            *(unsigned int *)(actor + 0x7a8) &= ~0x40;
            if (actor[0x1041] == 1)
                fn_800A26D0(actor);
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

typedef struct FacingActor {
    unsigned char padding[0x60];
    float x;
    float y;
    float z;
    float pitch;
    float heading;
} Actor;

typedef struct FacingContext {
    unsigned char padding[0xAA4];
    unsigned int input;
} Context;

extern Context *lbl_803381B0;

extern Actor lbl_802C6280;

extern float fn_800E90A4(float *, float *);

int fn_8005D4C4(Actor *actor)
{
    Actor *target = &lbl_802C6280;
    float distance2 = fn_800E90A4(&actor->x, &target->x);

    if ((lbl_803381B0->input & 0x40000000U) && distance2 < 32400.0f) {
        if (target->heading < 1.5707964f) {
            if (actor->heading >= 1.5707964f) {
                return 1;
            }
        } else {
            if (actor->heading <= 1.5707964f) {
                return 1;
            }
        }
    }
    return 0;
}

void fn_8005D564(void *actor, int mode4, int mode5)
{
    struct FlagView {
        unsigned char padding[0x17C];
        unsigned int flags;
    } *state = actor;

    if (mode5 == 2) {
        state->flags &= ~0x03000000U;
    } else if (mode5 == 0) {
        state->flags |= 0x02000000U;
        state->flags &= ~0x01000000U;
    } else {
        state->flags &= ~0x02000000U;
        state->flags |= 0x01000000U;
    }

    if (mode4 == 2) {
        state->flags &= ~0x00C00000U;
    } else if (mode4 == 0) {
        state->flags |= 0x00800000U;
        state->flags &= ~0x00400000U;
    } else {
        state->flags &= ~0x00800000U;
        state->flags |= 0x00400000U;
    }

    state->flags &= ~0x0000C000U;
    state->flags &= ~0x00000800U;
    state->flags |= 0x00001000U;
}

void fn_8005D5F4(unsigned char *actor)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    struct Position { float x, y, z; };
    float yBias = 100.0f;
    unsigned int i;
    unsigned char *spawn;

    for (i = 0; i < 5; i++) {
        spawn = fn_8009F3C4(-1, 0x162007, 0x55, 0, 1.5707964f, 255,
                           0.0f, *(float *)(actor + 0x64) + yBias + (float)(i * 200),
                           lbl_802C6280.z - 300.0f + (float)(i * 150),
                           0x202, actor[0x831], actor[0x794]);
        if (spawn != 0) {
            *(float *)(spawn + 0x6c) = -1.5707964f;
            *(struct Position *)(actor + 0x25c) = *(struct Position *)(actor + 0x60);
            *(float *)(spawn + 0x78) = 0.3f;
            *(float *)(spawn + 0x7c) = 0.3f;
            *(float *)(spawn + 0x80) = 0.3f;
            *(float *)(spawn + 0x2d4) = *(float *)((unsigned char *)&lbl_802C6280 + 0x2d4);
            *(float *)(spawn + 0x7f0) = 3.0f;
            fn_800FE8C0(spawn, 1, 1);
        }
    }
}
