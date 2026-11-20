#include "include_asm.h"

void fn_800B5BF0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E6B4[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    unsigned char *bytes = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
            lbl_8021E6B4[bytes[0x90]](actor);
        } else {
            bytes[0x830] = 0;
        }
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    }
}

void fn_800B5CA0(void *actor) {
}

void fn_800B5CA4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    *(unsigned int *)((unsigned char *)actor + 0x8c) &= ~0x9700u;
    *(unsigned int *)((unsigned char *)actor + 0x8c) &= ~0x40004u;
    *(unsigned int *)((unsigned char *)actor + 0x8c) |= 0x100000u;
    *(float *)((unsigned char *)actor + 0x2e8) = 100.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B5D00(void *actor)
{
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(void **)((unsigned char *)actor + 0x250) != 0) {
        fn_801C8A50(*(float **)((unsigned char *)actor + 0x254),
                    (float *)((unsigned char *)actor + 0x60),
                    (float *)((unsigned char *)actor + 0x60));
        fn_800EA618((unsigned char *)actor + 0x250, 0, 0);
    }
    fn_800FE8C0(actor, 3, 0);
}

void fn_800B5D64(void) {
}

void fn_800B5D68(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FFB0C[], lbl_801FFB10[];
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800FA450(void *, int);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern int fn_800A1DF8(void *, void *, int);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    struct EffectFields {
        unsigned char pad0[0x9c];
        float scale;
        unsigned char pada0[0xd0 - 0xa0];
        unsigned int flags;
    } *effect;

    switch (bytes[0x92]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
            *(void **)(bytes + 0xfe4) = fn_800C513C(0x141, 5, bytes + 0x19c);
            if (*(void **)(bytes + 0xfe4) == 0) {
                *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
            }
            fn_800FA450(player, 2);
            bytes[0x796] = 0;
            *(short *)(bytes + 0xfb2) = -1;
            *(float *)(bytes + 0xa4) = lbl_801FFB0C[0];
            fn_80129D10(0, 0x71);
            fn_8019BF80(10);
            ++bytes[0x92];
        } else {
            effect = fn_800C513C(0x126, 1, bytes + 0x19c);
            if (effect) {
                effect->flags |= 0x2000;
                effect->scale = lbl_801FFB10[0];
            }
            *(unsigned int *)(bytes + 0x8c) &= ~0x9000u;
            fn_80129D10(0, 0x70);
            fn_8019BF80(10);
            *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
        }
        break;
    case 1:
        if (fn_800A1DF8(actor, *(void **)(bytes + 0xfe4), 1)) {
            *(void **)(bytes + 0xfe4) = 0;
            *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
        }
        break;
    }
}

void fn_800B5EBC(void* actor) {
}

void fn_800B5EC0(void *actor) {
}

void fn_800B5EC4(void *actor) {
}

void fn_800B5EC8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E6D0[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    extern unsigned char lbl_80214190[], lbl_802141C8[], lbl_80214270[], lbl_802142A8[];
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2e0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2e0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2e0);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
            lbl_8021E6D0[bytes[0x90]](actor);
        } else {
            bytes[0x830] = 0;
        }
        if (*(unsigned int *)(bytes + 0x7a8) & 1) {
            *(float *)(bytes + 0x60) = 0.0f;
        }
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7a8) & 0x10) == 0) {
            fn_800DD9A0(actor, lbl_80214190);
            fn_800DD9A0(actor, lbl_802141C8);
            fn_800DD9A0(actor, lbl_80214270);
            fn_800DD9A0(actor, lbl_802142A8);
        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 2);
    }
}

void fn_800B6010(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(short *)((unsigned char *)actor + 0x6ea) != 0) {
        fn_800A270C(actor, 100);
        if (*(short *)((unsigned char *)actor + 0xfac) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_800B6068(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_80018CE0(void *);
    extern void fn_80018CF0(void *, int, int);
    extern int fn_800A0740(void *, int);
    extern int fn_8019D630(void);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_80214120[], lbl_802142E0[];
    unsigned char *bytes = actor;
    unsigned char *child;

    if (bytes[0x95] & 0x80) {
        bytes[0x7d0] = 2;
    } else if (bytes[0x95] & 0x40) {
        bytes[0x7d0] = 1;
    } else {
        bytes[0x7d0] = 0;
    }
    bytes[0x95] &= 7;
    *(unsigned int *)(bytes + 0x8c) |= 0x10000u;
    *(float *)(bytes + 0x2e8) = 1000.0f;
    if (bytes[0x95] == 0) {
        bytes[0x95] = 2;
    }
    fn_800DD9A0(actor, lbl_80214120);
    fn_800DD9A0(actor, lbl_802142E0);
    *(short *)(bytes + 0x832) = 50;
    *(float *)(bytes + 0x1048) = 110.0f;
    *(float *)(bytes + 0x104c) = 40.0f;
    fn_800E348C(bytes, 0x8d, 0, 0x80000401, 0);
    fn_80018CE0(actor);
    *(unsigned int *)(bytes + 0x17c) &= ~0x03c00000u;
    *(short *)(bytes + 0xfac) = 1000;
    *(short *)(bytes + 0xfac) += (fn_8019D630() & 3) * 100;
    *(unsigned int *)(bytes + 0x17c) &= ~0xf000u;
    if (bytes[0x95] == 1) {
        *(unsigned int *)(bytes + 0x17c) |= 0x8000;
    }
    if (bytes[0x95] == 2) {
        *(unsigned int *)(bytes + 0x17c) |= 0x2000;
    }
    fn_80018CF0(actor, 1, 1);
    *(unsigned int *)(bytes + 0x7a8) |= 1;
    bytes[0x7d4] = 1;
    fn_800A0740(actor, *(short *)(bytes + 0xfac));
    child = fn_8009F3C4(-1, 0x2b007, 0xbc, 0, 0.0f, 255,
                       0.0f, 0.0f, 0.0f,
                       0x202, bytes[0x831], bytes[0x794]);
    if (child) {
        fn_800EA618(child + 0x250, actor, 0x10);
    }
    *(void **)(bytes + 0x1060) = child;
    *(float *)(bytes + 0x7c8) = *(float *)(bytes + 0x64);
    fn_800FE8C0(actor, 1, 3);
}

void fn_800B6250(void *actor)
{
    extern void (*lbl_8021E6EC[])(void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *linked = *(unsigned char **)((unsigned char *)actor + 0x1060);

    lbl_8021E6EC[((unsigned char *)actor)[0x91]](actor);
    if (linked != 0) {
        if ((*(unsigned int *)(linked + 0x8c) & 1) == 0 || linked[0x90] == 3) {
            *(void **)((unsigned char *)actor + 0x1060) = 0;
            fn_800FE8C0(actor, 3, 1);
        }
    } else {
        *(void **)((unsigned char *)actor + 0x1060) = 0;
        fn_800FE8C0(actor, 3, 1);
    }
}

void fn_800B62E8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0x8d, 0, 1, 4);
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x7c4) += step;
        if (*(float *)(bytes + 0x7c4) >= 96.0f) {
            *(float *)(bytes + 0x7c4) = 0.0f;
            fn_800FE8C0(actor, 1, 2);
        }
        break;
    }
}

void fn_800B63A4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0x8d, 0, 1, 4);
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        *(float *)(bytes + 0x7c4) += delta;
        if (*(float *)(bytes + 0x7c4) >= 96.0f) {
            *(float *)(bytes + 0x7c4) = 0.0f;
            fn_800FE8C0(actor, 1, 2);
        }
        break;
    }
}



void fn_800B6588(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FFB4C[], lbl_801FFB50[], lbl_801FFB54[], lbl_801FFB58[];
    extern void fn_80012538(unsigned char *);
    extern void fn_80015054(unsigned char *, int);
    extern void fn_800A26D0(void *);
    extern int fn_800A28E8(int);
    extern void fn_800FA450(void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A1B68(unsigned char *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *linked = *(unsigned char **)(bytes + 0x1060);
    unsigned int action;

    switch (bytes[0x92]) {
    case 0:
        bytes[0x7d4] = 1;
        if (*(unsigned int *)(bytes + 0x7a8) & 0x200) {
            fn_80012538(bytes);
        }
        fn_80015054(actor, 0);
        if (bytes[0x1041] == 1) {
            fn_800A26D0(actor);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000u) == 0 &&
            bytes[0x1041] == 2) {
            fn_800A26D0(actor);
        }
        if (*(float *)(bytes + 0x7dc) <= lbl_801FFB4C[0]) {
            *(unsigned short *)(bytes + 0xfb4) += fn_800A28E8(150);
        } else {
            fn_800FA450(player, 1);
        }
        if (linked == 0) {
            fn_800E348C(bytes, 0x22, 0, 0x11, 0);
        } else {
            if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) == 0) {
                if (bytes[0x105a] == 0) {
                    action = 0x1d;
                } else {
                    action = 0x1e;
                }
            } else if (bytes[0x105a] == 0) {
                if (*(float *)(bytes + 0x70) <= lbl_801FFB50[0]) {
                    *(float *)(bytes + 0x70) = lbl_801FFB4C[0];
                    if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68)) {
                        action = 0x19;
                    } else {
                        action = 0x1a;
                    }
                } else {
                    *(float *)(bytes + 0x70) = lbl_801FFB54[0];
                    if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68)) {
                        action = 0x1a;
                    } else {
                        action = 0x19;
                    }
                }
            } else {
                if (*(float *)(bytes + 0x70) <= lbl_801FFB50[0]) {
                    *(float *)(bytes + 0x70) = lbl_801FFB4C[0];
                    if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68)) {
                        action = 0x1b;
                    } else {
                        action = 0x1c;
                    }
                } else {
                    *(float *)(bytes + 0x70) = lbl_801FFB54[0];
                    if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68)) {
                        action = 0x1c;
                    } else {
                        action = 0x1b;
                    }
                }
            }
            fn_800E348C(bytes, action, 0, 0x10, 0);
        }
        if ((fn_8019D630() & 3u) > 1) {
            fn_80129E1C(actor, 3, 0);
        }
        bytes[0x830] = 0;
        *(unsigned int *)(bytes + 0x8c) |= 0x8000;
        ++bytes[0x7d8];
        *(unsigned int *)(bytes + 0x17c) &= ~0xf000u;
        if (bytes[0x95] == 1) {
            *(unsigned int *)(bytes + 0x17c) |= 0x8000;
        }
        if (bytes[0x95] == 2) {
            *(unsigned int *)(bytes + 0x17c) |= 0x2000;
        }
        ++bytes[0x92];
    case 1:
        fn_800E9668(actor, (float *)(bytes + 0x268));
        if (fn_800E36CC(bytes)) {
            if (*(short *)(bytes + 0x1050) > 0) {
                bytes[0x830] = 0;
            }
            fn_800FE8C0(actor, 1, 0);
        }
        if (linked != 0) {
            if ((*(unsigned int *)(linked + 0x8c) & 1) == 0 || linked[0x90] == 3) {
                *(void **)(bytes + 0x1060) = 0;
                fn_800FE8C0(actor, 3, 1);
            }
        } else {
            *(void **)(bytes + 0x1060) = 0;
            fn_800FE8C0(actor, 3, 1);
        }
        break;
    }
    if (*(float *)(bytes + 0x7dc) < lbl_801FFB4C[0]) {
        fn_800A1B68(bytes);
        *(float *)(bytes + 0x7dc) = lbl_801FFB4C[0];
        *(unsigned int *)(bytes + 0x7a8) &= ~0x100u;
    } else {
        *(float *)(bytes + 0x7dc) -= lbl_801FFB58[0];
    }
}

void fn_800B6904(void *actor) {
    extern void (*lbl_8021E6FC[])(void *);
    lbl_8021E6FC[((unsigned char *)actor)[0x91]](actor);
}

void fn_800B693C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F947C(int, float *, unsigned char);
    extern void fn_800A1198(void *);
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129D10(int, int);
    extern void *fn_800A2080(void *, void *);
    extern void fn_8019BF80(int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *effect, *linked;
    unsigned int i;
    float v[3];

    if (*(int *)(a + 0x82c) < 0)
        fn_800FA450(player, 2);
    if (((unsigned int)fn_8019D630() & 3) > 1) {
        i = (unsigned int)fn_8019D630() & 3;
        if (i == 0) {
            fn_80129E1C(actor, 0x24, 0);
        } else if (i <= 2) {
            fn_80129E1C(actor, 0x25, 0);
        } else {
            fn_80129E1C(actor, 0x26, 0);
        }
    }
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0x02000000u) {
        if (*(float *)(a + 0x64) >= 400.0f) {
            fn_800F947C(0, (float *)(a + 0x60), a[0x831]);
            fn_800A1198(actor);
        }
    } else {
        fn_800F947C(0, (float *)(a + 0x60), a[0x831]);
        fn_800A1198(actor);
    }
    {
        float fifteen;
        double four;
        for (i = 0; i < 6; i++) {
            effect = 0;
            switch (i) {
            case 0:
                v[0] = fn_8019D6A4() * 10.0f + 5.0f;
                fn_8019D630();
                v[1] = 10.0f;
                v[2] = fn_8019D704() * 10.0f;
                effect = fn_800C513C(0xe3, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 2) + 0xa0);
                break;
            case 1:
                v[0] = fn_8019D6A4() * 20.0f + 5.0f;
                v[1] = (float)((unsigned int)fn_8019D630() & 3) + 17.0f;
                v[2] = fn_8019D704() * 7.0f;
                effect = fn_800C513C(0xe2, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 4) + 0xa0);
                break;
            case 2:
                v[0] = fn_8019D6A4() * 8.0f;
                v[1] = (float)(((unsigned int)fn_8019D630() & 7) * 2) + 8.0f;
                v[2] = -4.0f - (float)(((unsigned int)fn_8019D630() & 3) * 2);
                effect = fn_800C513C(0xe4, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 7) + 0xa0);
                break;
            case 3:
                v[0] = fn_8019D6A4() * 12.0f;
                v[1] = (float)(i * ((unsigned int)fn_8019D630() & 7)) + 8.0f;
                v[2] = (float)(i * ((unsigned int)fn_8019D630() & 3)) + 4.0f;
                effect = fn_800C513C(0xe4, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 11) + 0xa0);
                if (effect)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                break;
            case 4:
                fifteen = 15.0f;
                four = 4.0;
                fn_8019D6A4();
                v[0] = 10.0f;
                v[1] = (float)(((unsigned int)fn_8019D630() & 3) * 4) + fifteen;
                v[2] = fn_8019D704() * (float)four;
                effect = fn_800C513C(0xe5, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 15) + 0xa0);
                break;
            case 5:
                fn_8019D6A4();
                v[0] = 10.0f;
                v[1] = 10.0f - (float)(i * ((unsigned int)fn_8019D630() & 3));
                v[2] = fn_8019D704() * 5.0f;
                effect = fn_800C513C(0xe5, 2, (unsigned char *)fn_8019D610(*(void **)(a + 0x84), 18) + 0xa0);
                if (effect)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                break;
            }
            if (effect) {
                *(float *)(effect + 0xc4) = 0.97f;
                *(float *)(effect + 0x58) = -v[0];
                *(float *)(effect + 0x5c) = v[1];
                *(float *)(effect + 0x60) = v[2] * 1.7f;
                *(float *)(effect + 0x70) = -1.3f;
                *(float *)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
            }
        }
    }
    fn_80129E1C(actor, 8, 0);
    fn_80129D10(0, 0x5c);
    v[0] = 0.0f;
    v[1] = 60.0f;
    v[2] = 0.0f;
    fn_800A2080(actor, v);
    *(unsigned int *)(a + 0x8c) &= ~0x9000u;
    *(unsigned int *)(a + 0x7a8) |= 0x80000000u;
    fn_8019BF80(10);
    linked = *(unsigned char **)(a + 0x1060);
    if (linked) {
        *(float *)(linked + 0x60) = *(float *)(linked + 0x25c) = *(float *)(linked + 0xc);
        *(float *)(linked + 0x64) = *(float *)(linked + 0x260) = *(float *)(linked + 0x1c);
        *(float *)(linked + 0x68) = *(float *)(linked + 0x264) = *(float *)(linked + 0x2c);
        *(float *)(linked + 0x6c) = 0.0f;
        *(float *)(linked + 0x70) = (*(float *)(linked + 0x70) + *(float *)(a + 0x70)) - 1.5707963705062866f;
        *(float *)(linked + 0x74) = 0.0f;
        fn_800EA618(linked + 0x250, 0, -2);
    }
}

void fn_800B6ECC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FFBB8[], lbl_801FFBBC[], lbl_801FFBC0[];
    extern const float lbl_801FFBC4[], lbl_801FFBC8[], lbl_801FFBCC[];
    extern const float lbl_801FFBD0[], lbl_801FFBD4[], lbl_801FFBD8[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
        *(float *)(bytes + 0x7ec) -= step * lbl_801FFBB8[0];
        if (*(float *)(bytes + 0x7ec) < lbl_801FFBBC[0]) {
            *(float *)(bytes + 0x7ec) = lbl_801FFBBC[0];
        }
        *(float *)(bytes + 0x64) += *(float *)(bytes + 0x7ec) * step;
    }
    if (*(float *)(bytes + 0x64) < *(float *)(bytes + 0x2d4) &&
        ((*(unsigned int *)(bytes + 0x7a8) & 0x40) == 0 ||
         (*(unsigned int *)(bytes + 0x2fc) & 0xff000000u) != 0x7f000000u)) {
        *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2d4);
        *(unsigned int *)(bytes + 0x7e8) = 0;
        *(float *)(bytes + 0x7ec) = lbl_801FFBC0[0];
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2d4);
        *(float *)(bytes + 0x7f0) = lbl_801FFBC0[0];
        bytes[0x7e7] = 0;
    }
    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 3, 0, 0x80000000u, 4);
        *(unsigned int *)(bytes + 0x7a8) |= 0x40;
        bytes[0x7e7] = 1;
        if (*(float *)(bytes + 0x70) < lbl_801FFBC4[0]) {
            *(float *)(bytes + 0x70) = lbl_801FFBC0[0];
        } else {
            *(float *)(bytes + 0x70) = lbl_801FFBC8[0];
        }
        *(float *)(bytes + 0x7ec) = lbl_801FFBCC[0];
        *(float *)(bytes + 0x7f0) = lbl_801FFBC0[0];
        *(unsigned int *)(bytes + 0x7e8) = 0x80000000u;
        if (*(float *)(bytes + 0x70) <= lbl_801FFBC4[0]) {
            *(unsigned int *)(bytes + 0x7e8) = 0x82000000u;
        } else {
            *(unsigned int *)(bytes + 0x7e8) = 0x81000000u;
        }
        ++bytes[0x92];
        break;
    case 1:
        if (*(float *)(bytes + 0x7ec) <= step * lbl_801FFBD0[0]) {
            fn_800E348C(bytes, 4, 0, 0, 2);
            bytes[0x92] = 2;
        }
    case 2:
        fn_800E36CC(bytes);
        if (*(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2d4) &&
            bytes[0x7e7] == 0 && *(float *)(bytes + 0x7ec) <= lbl_801FFBC0[0]) {
            fn_800FE8C0(actor, 3, 0);
        } else {
            float acceleration;
            float velocity = *(float *)(bytes + 0x7ec);
            if (velocity > lbl_801FFBC0[0]) {
                acceleration = lbl_801FFBD4[0];
            } else {
                acceleration = lbl_801FFBD8[0];
            }
            *(float *)(bytes + 0x7ec) = velocity + step * acceleration;
        }
        break;
    }
}

void fn_800B7138(void *actor) {
}

void fn_800B713C(void *actor) {
}

void fn_800B7140(void *actor) {
}

void fn_800B7144(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E7E4[])(void *);
    extern void fn_801C8398(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    extern void fn_800A0A24(void *, int);
    unsigned char *bytes = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    lbl_8021E7E4[bytes[0x90]](actor);
    fn_801C8398(bytes + 0x220);
    *(float *)(bytes + 0x22c) = *(float *)(bytes + 0xc);
    *(float *)(bytes + 0x23c) = *(float *)(bytes + 0x1c);
    *(float *)(bytes + 0x24c) = *(float *)(bytes + 0x2c);
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
        if (*(int *)(bytes + 0xa14) >= 0) {
            if (*(unsigned int *)(bytes + 0xa14) & 0x40000000u) {
                fn_800A0A24(actor, 1);
            } else {
                fn_800A0A24(actor, 2);
            }
        }
    }
}

void fn_800B7214(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_801FFBE0[], lbl_801FFBE4[];
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    struct Part {
        unsigned char pad0[0x80];
        void *entries[32];
        unsigned char pad100[2];
        short count;
    };
    unsigned char *bytes = actor;
    struct Part *part = (struct Part *)(bytes + 0x5e8);
    short i;

    if (part->count != 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
            for (i = 0; i < part->count; i++) {
                if (part->entries[i] == *(void **)(bytes + 0x1060)) {
                    float strength = lbl_801FFBE0[0];
                    *(unsigned int *)(bytes + 0xa14) |= 0x80000000u;
                    fn_80005378(2, 30, strength);
                    fn_80129E1C(actor, 4, 0);
                }
            }
        }
        if (*(int *)(bytes + 0xa14) >= 0) {
            fn_80005378(2, 10, lbl_801FFBE4[0]);
        }
    }
}

void fn_800B72E4(void *actor)
{
    struct InitRecords { unsigned int record[3][14]; };
    extern struct InitRecords lbl_801FFBE8;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FFC90[], lbl_801FFC94[];
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    struct InitRecords records = lbl_801FFBE8;

    fn_800DD9A0(actor, records.record[0]);
    fn_800DD9A0(actor, records.record[1]);
    fn_800DD9A0(actor, records.record[2]);
    *(unsigned int *)(bytes + 0x8c) |= 0x18000u;
    *(short *)(bytes + 0xfac) = 200;
    *(void **)(*(unsigned char **)(bytes + 0x304) + 0xc) = bytes + 0x220;
    *(short *)(bytes + 0x1050) = 100;
    *(unsigned int *)(bytes + 0x8c) |= 0x10100000u;
    *(short *)(bytes + 0x1054) = 0;
    bytes[0x830] = 255;
    *(unsigned int *)(bytes + 0x7a8) |= 0x100;
    bytes[0x1041] = 1;
    if (bytes[0x95] & 0x80)
        *(unsigned int *)(bytes + 0xa14) |= 0x40000000u;
    bytes[0x95] &= 0x7f;
    if (*(unsigned int *)(lbl_803381B0 + 0x128) & 0x8000)
        bytes[0x95] = 1;
    else
        bytes[0x95] = 0;
    if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000u) == 0x03040000)
        bytes[0x95] = 1;
    if (bytes[0x95] != 0) {
        if (bytes[0x95] == 1)
            *(unsigned int *)(bytes + 0xa14) |= 0x80000000u;
    }
    if (*(int *)(bytes + 0xa14) >= 0)
        *(float *)(bytes + 0x270) = lbl_801FFC90[0];
    else
        *(float *)(bytes + 0x270) = lbl_801FFC94[0];
    bytes[0x90] = 1;
}

void fn_800B7490(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800EA708(void **, int, int);
    extern unsigned char lbl_8021E73C[], lbl_8021E704[], lbl_8021E7AC[], lbl_8021E774[];
    extern const float lbl_801FFC98[], lbl_801FFC9C[], lbl_801FFCA0[], lbl_801FFCA4[];
    extern const float lbl_801FFCA8[], lbl_801FFCAC[], lbl_801FFCB0[], lbl_801FFCB4[], lbl_801FFCB8[];
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    void *objects[256];
    void *owner;
    int count;
    short i;

    *(float *)(bytes + 0xa4) += lbl_801FFC98[0];
    if (*(int *)(bytes + 0xa14) >= 0) {
        fn_800DD9A0(actor, lbl_8021E73C);
        *(void **)(bytes + 0x1060) = fn_800DD9A0(actor, lbl_8021E704);
        if (*(unsigned int *)(bytes + 0xa14) & 0x40000000u) {
            fn_800DD9A0(actor, lbl_8021E7AC);
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
                if (*(float *)(bytes + 0xa4) > lbl_801FFC9C[0]) {
                    fn_80129E1C(actor, 1, 0);
                    *(float *)(bytes + 0xa4) = lbl_801FFCA0[0];
                }
            } else {
                if (*(float *)(bytes + 0xa4) > lbl_801FFCA4[0]) {
                    fn_80129E1C(actor, 0, 0);
                    *(float *)(bytes + 0xa4) = lbl_801FFCA0[0];
                }
            }
        } else {
            fn_800DD9A0(actor, lbl_8021E774);
            if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
                if (*(float *)(bytes + 0xa4) > lbl_801FFCA8[0]) {
                    fn_80129E1C(actor, 3, 0);
                    *(float *)(bytes + 0xa4) = lbl_801FFCA0[0];
                }
            } else {
                if (*(float *)(bytes + 0xa4) > lbl_801FFCAC[0]) {
                    fn_80129E1C(actor, 2, 0);
                    *(float *)(bytes + 0xa4) = lbl_801FFCA0[0];
                }
            }
        }
    } else {
        *(float *)(bytes + 0x270) = lbl_801FFCA0[0];
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
        *(float *)(bytes + 0x6c) -= *(float *)(bytes + 0x270) * lbl_801FFCB0[0] * step * lbl_801FFCB4[0] / lbl_801FFCB8[0];
    } else {
        *(float *)(bytes + 0x6c) -= *(float *)(bytes + 0x270) * lbl_801FFCB4[0] / lbl_801FFCB8[0];
    }
    owner = *(void **)(bytes + 0x304);
    count = fn_800EA708(objects, 0x2003, 0x80);
    for (i = 0; i < count; i++) {
        unsigned char *object = objects[i];
        if (*(void **)(object + 0x30c) == owner &&
            *(float *)(object + 0x64) <= *(float *)(object + 0x2d4)) {
            *(float *)(object + 0x68) -= *(float *)(bytes + 0x270) * step;
            *(float *)(object + 0x64) -= *(float *)(bytes + 0x270) * step;
        }
        if (*(void **)(object + 0x314) == owner &&
            *(float *)(object + 0x64) >= *(float *)(object + 0x2e0)) {
            *(float *)(object + 0x68) += *(float *)(bytes + 0x270) * step;
            *(float *)(object + 0x64) += *(float *)(bytes + 0x270) * step;
        }
    }
}

void fn_800B7728(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B7734(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B7740(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B774C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E800[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2e0)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2e0);
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2e0);
        }
        if ((*(unsigned int *)(bytes + 0x2fc) & 0xff000000u) != 0x7f000000u &&
            *(float *)(bytes + 0x64) < *(float *)(bytes + 0x2d4)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2d4);
            *(unsigned int *)(bytes + 0x7e8) = 0;
            *(float *)(bytes + 0x7ec) = 0.0f;
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2d4);
            bytes[0x7e7] = 0;
            *(float *)(bytes + 0x7f0) = 0.0f;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
            lbl_8021E800[bytes[0x90]](actor);
        } else {
            bytes[0x830] = 0;
        }
        if (*(unsigned int *)(bytes + 0x7a8) & 1) {
            *(float *)(bytes + 0x60) = 0.0f;
        }
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_800B7880(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *part = (unsigned char *)actor + 0x5e8;

    if (*(short *)(part + 0x102) != 0) {
        unsigned char *record = *(unsigned char **)(part + 0xc0);
        unsigned int flags = *(unsigned int *)(record + 0x38);
        if (flags & 0x880) {
            fn_800FE8C0(actor, 2, 7);
        } else if (flags & 0x40) {
            fn_800FE8C0(actor, 2, 6);
        } else if (flags & 0x10) {
            fn_800FE8C0(actor, 2, 5);
        } else {
            fn_800FE8C0(actor, 2, 4);
        }
    }
}

void fn_800B7908(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern unsigned char lbl_8021E854[];
    unsigned char *bytes = actor;
    unsigned char *child;
    unsigned char *effect;

    *(unsigned int *)(bytes + 0x8c) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8c) &= ~0x8000u;
    *(unsigned int *)(bytes + 0x8c) |= 0x901010u;
    *(float *)(bytes + 0x2e8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021E854);
    *(short *)(bytes + 0xfac) = 5000;
    *(float *)(bytes + 0x7b0) = *(float *)(bytes + 0x7ac) = 0.0f;
    if (bytes[0x95] == 1) {
        *(float *)(bytes + 0x7b4) = 80.0f;
    } else {
        *(float *)(bytes + 0x7b4) = 320.0f;
    }
    bytes[0x796] = 0;
    fn_800FE8C0(actor, 1, 0);
    child = fn_800F47C8(-1, 7, 0xbf, 0, 0.0f, 255, 0.0f, 0.0f, -40.0f, 0x202, 0);
    if (child) {
        fn_800EA618(child + 0x250, actor, 0);
        *(float *)(child + 0x78) *= 2.0f;
        *(float *)(child + 0x7c) *= 2.0f;
        *(float *)(child + 0x80) *= 2.0f;
    }
    effect = fn_800C503C(0x11c, 0, *(void **)(bytes + 0x84), 0);
    if (effect) {
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        *(float *)(effect + 0xb4) = 120.0f;
        *(float *)(effect + 0x98) = 2.5f;
        *(short *)(effect + 0xd4) = -1;
    }
    *(void **)(bytes + 0xfe0) = effect;
    *(float *)(bytes + 0xa4) = 120.0f;
}

void fn_800B7A80(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    extern float fn_800E9124(float *, float *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern const float lbl_801FFCDC[], lbl_801FFCE0[], lbl_801FFCE4[], lbl_801FFCE8[];
    extern const float lbl_801FFCEC[], lbl_801FFCF0[], lbl_801FFCF4[], lbl_801FFCF8[];
    struct Vector { float x, y, z; };
    struct Player { unsigned char pad[0x60]; struct Vector position; };
    struct Player *player = (struct Player *)lbl_802C6280;
    unsigned char *bytes = actor;
    float matrix[12];
    struct Vector target;
    struct Vector rotation;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;
    float desired;

    target = player->position;
    target.y += lbl_801FFCDC[0];
    distance = func_801B5900(fn_800E90A4((float *)(bytes + 0x60), (float *)&target));
    *(float *)(bytes + 0xa4) -= step;
    if (*(float *)(bytes + 0xa4) <= lbl_801FFCE0[0] ||
        *(float *)(bytes + 0x64) >= *(float *)(bytes + 0x2e0) ||
        *(float *)(bytes + 0x64) <= *(float *)(bytes + 0x2d4) ||
        distance < lbl_801FFCE4[0]) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        *(float *)(bytes + 0x7c8) += lbl_801FFCE8[0];
        desired = -fn_800E9124((float *)(bytes + 0x60), (float *)&target);
        *(float *)(bytes + 0x6c) += fn_800E93E8(*(float *)(bytes + 0x6c),
            desired,
            *(float *)(bytes + 0x7c8) * step);
        while (*(float *)(bytes + 0x6c) >= lbl_801FFCEC[0])
            *(float *)(bytes + 0x6c) -= lbl_801FFCF0[0];
        while (*(float *)(bytes + 0x6c) <= lbl_801FFCF4[0])
            *(float *)(bytes + 0x6c) += lbl_801FFCF0[0];
        target.x = lbl_801FFCE0[0];
        target.y = lbl_801FFCE0[0];
        target.z = step * lbl_801FFCF8[0];
        rotation = *(struct Vector *)(bytes + 0x6c);
        fn_800F89C4(matrix, &rotation);
        fn_801C8A50(matrix, (float *)&target, (float *)&target);
        *(float *)(bytes + 0x60) += target.x;
        *(float *)(bytes + 0x64) += target.y;
        *(float *)(bytes + 0x68) += target.z;
    }
}

void fn_800B7CB0(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FFCFC[], lbl_801FFD00[], lbl_801FFD04[];
    extern const float lbl_801FFD08[], lbl_801FFD0C[], lbl_801FFD10[];
    extern const float lbl_801FFD14[], lbl_801FFD18[], lbl_801FFD1C[];
    extern const float lbl_801FFD20[], lbl_801FFD24[];
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *effect;

    switch (bytes[0x91]) {
    case 0:
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x6c) = lbl_801FFCFC[0];
        else
            *(float *)(bytes + 0x6c) = lbl_801FFD00[0];
        break;
    case 1:
        *(float *)(bytes + 0x6c) = lbl_801FFD04[0];
        break;
    case 2: case 3: case 4:
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x6c) = lbl_801FFD08[0];
        else
            *(float *)(bytes + 0x6c) = lbl_801FFD0C[0];
        break;
    case 5:
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x6c) = lbl_801FFCFC[0];
        else
            *(float *)(bytes + 0x6c) = lbl_801FFD00[0];
        break;
    case 6:
        *(float *)(bytes + 0x6c) = lbl_801FFD04[0];
        break;
    case 7:
        if (*(float *)(bytes + 0x828) > *(float *)(bytes + 0x68))
            *(float *)(bytes + 0x6c) = lbl_801FFD10[0];
        else
            *(float *)(bytes + 0x6c) = lbl_801FFD14[0];
        break;
    }
    while (*(float *)(bytes + 0x6c) >= lbl_801FFCFC[0])
        *(float *)(bytes + 0x6c) -= lbl_801FFD18[0];
    while (*(float *)(bytes + 0x6c) <= lbl_801FFD1C[0])
        *(float *)(bytes + 0x6c) += lbl_801FFD18[0];
    *(float *)(bytes + 0xa4) = lbl_801FFD00[0];
    bytes[0x95] = 8;
    bytes[0x830] = 0;
    bytes[0x274] = 255;
    bytes[0x275] = 128;
    bytes[0x796] = 0;
    *(void **)(bytes + 0x7a4) = lbl_802C6280;
    bytes[0x276] = 128;
    bytes[0x277] = 255;
    if (*(void **)(bytes + 0xfe0))
        fn_8019CAC0(*(void **)(bytes + 0xfe0));
    effect = fn_800C503C(0x29f, 1, *(void **)(bytes + 0x84), 0);
    if (effect) {
        *(unsigned int *)(effect + 0xd0) |= 0x4000;
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        *(float *)(effect + 0xb4) = lbl_801FFD20[0];
        *(float *)(effect + 0x98) = lbl_801FFD24[0];
        if (*(float *)(bytes + 0x6c) < lbl_801FFD00[0])
            *(float *)(effect + 0x7c) = -*(float *)(bytes + 0x6c);
        else
            *(float *)(effect + 0x7c) = lbl_801FFD18[0] - *(float *)(bytes + 0x6c);
        while (*(float *)(effect + 0x7c) >= lbl_801FFCFC[0])
            *(float *)(effect + 0x7c) -= lbl_801FFD18[0];
        while (*(float *)(effect + 0x7c) <= lbl_801FFD1C[0])
            *(float *)(effect + 0x7c) += lbl_801FFD18[0];
        *(short *)(effect + 0xd4) = -1;
    }
    *(void **)(bytes + 0xfe0) = effect;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B7FA8(void *actor)
{
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021E88C[];
    unsigned char *bytes = actor;
    struct EffectFields {
        unsigned char pad0[0x98];
        float scale;
        unsigned char pad9c[0xd0 - 0x9c];
        unsigned int flags;
    } *effect;

    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x8c) &= ~4u;
        fn_80129D10(0, 0x70);
        effect = fn_800C513C(0x2fc, 1, bytes + 0x19c);
        if (effect) {
            effect->flags |= 0x2000;
            effect->scale = 1.5f;
        }
        *(float *)(bytes + 0x6c) = 1.5707963705062866f;
    case 1: case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10: case 11:
        fn_800DD9A0(actor, lbl_8021E88C);
        ++bytes[0x92];
        break;
    case 12:
        *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
        break;
    }
}

void fn_800B807C(void *actor) {
}

void fn_800B8080(void *actor)
{
    extern void *fn_800C513C(int, int, void *);
    extern int fn_800DEAA8(float *, float *, float *, float *, float *, float *, int);
    unsigned char *bytes = actor;
    float point[3], a[3], b[3], c[3];
    float height;
    void *effect;

    if (*(unsigned int *)(bytes + 0x174) & 0x20) {
        effect = fn_800C513C(0x12a, 1, bytes + 0x19c);
        if (effect) {
            *(unsigned int *)((unsigned char *)effect + 0xd0) |= 0x2000;
            *(float *)((unsigned char *)effect + 0x9c) = 0.1f;
        }
    } else {
        float y = *(float *)(bytes + 0x64);
        height = *(float *)(bytes + 0x2e0);
        if (y >= height ||
            (height = *(float *)(bytes + 0x2d4)) > -32000.0f) {
            a[0] = 0.0f; a[1] = height; a[2] = 0.0f;
            b[0] = 1.0f; b[1] = height; b[2] = 0.0f;
            c[0] = 0.0f; c[1] = height; c[2] = 1.0f;
            fn_800DEAA8((float *)(bytes + 0x19c), (float *)(bytes + 0x1c0),
                       a, b, c, point, 1);
            effect = fn_800C513C(0x12a, 1, point);
            if (effect) {
                *(unsigned int *)((unsigned char *)effect + 0xd0) |= 0x2000;
                *(float *)((unsigned char *)effect + 0x9c) = 0.1f;
            }
        } else {
            goto done;
        }
    }
done:
    *(unsigned int *)(bytes + 0x8c) &= ~0x1000u;
    *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
}

void fn_800B8188(void *actor) {
}

void fn_800B818C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338174;
    extern void (*lbl_8021E9DC[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;

    unsigned short mode = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338174 = *(float *)(lbl_803381B0 + 0x52484);
    if (mode == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        lbl_8021E9DC[bytes[0x90]](actor);
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800B8240(void *actor) {
}

void fn_800B8244(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);
    struct Vector3 { float x, y, z; };
    unsigned char *bytes = actor;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)(bytes + 0x8c) &= ~0x700u;
    *(unsigned int *)(bytes + 0x8c) &= ~0x3000u;
    *(unsigned int *)(bytes + 0x8c) |= 0x10110000u;
    *(struct Vector3 *)(bytes + 0x7ac) = *(struct Vector3 *)(bytes + 0x60);
    ++bytes[0x90];
}

void fn_800B82C4(void *actor) {
}

void fn_800B82C8(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B8310(void *actor) {
}

void fn_800B8314(void *actor) {
}

void fn_800B8318(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021E9F8[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_8019C5C0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        lbl_8021E9F8[bytes[0x90]](actor);
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        *(unsigned int *)(lbl_803381B0 + 0x128) |= 0x08000000u;
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_800B83CC(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800A270C(void *, int);
    unsigned char *part = (unsigned char *)actor + 0x5e8;

    if (*(short *)((unsigned char *)actor + 0xfac) < 0) {
        fn_800FE8C0(actor, 3, 0);
    } else if (*(short *)(part + 0x102) != 0) {
        fn_800A270C(actor, 100);
    }
}

void fn_800B841C(void *actor) {
    struct ActorFields {
        unsigned char pad0[0x8c];
        unsigned int flags;
        signed char state;
        unsigned char pad91[0x7a8 - 0x91];
        int active;
        unsigned char pad7ac[0x830 - 0x7ac];
        signed char field830;
        unsigned char pad831[0xfac - 0x831];
        short timer;
    } *a = actor;
    int one = 1;
    a->active = one;
    a->field830 = 0;
    a->timer = 400;
    a->flags = (a->flags & ~0x700u) | 0x10100000u;
    a->state = one;
}

void fn_800B844C(void *actor)
{
    struct Record {
        unsigned int prefix[3];
        float offset;
        unsigned char tail[40];
    };
    extern struct Record lbl_801FFD40;
    extern unsigned int lbl_802C6310[];
    extern const float lbl_801FFD78[];
    extern void *fn_800DD9A0(void *, void *);
    struct Record record = lbl_801FFD40;
    short i;

    if ((lbl_802C6310[0] & 0xffff0000u) == 0x010d0000u) {
        for (i = 0; i < 3; i++) {
            fn_800DD9A0(actor, &record);
            record.offset += lbl_801FFD78[0];
        }
    }
}

void fn_800B8528(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B8534(void *actor)
{
    extern int fn_80129D10(int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    float position[3];
    void *effect;

    fn_80129D10(1, 9);
    fn_800067D0(*(signed char *)((unsigned char *)actor + 0x794),
                *(unsigned int *)((unsigned char *)actor + 0x8c) & 0x80000u,
                (unsigned char *)actor + 0x60, (unsigned char *)actor + 0x6c,
                0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float *)((unsigned char *)effect + 0x9c) = 0.2f;
        *(float *)((unsigned char *)effect + 0x98) = 4.0f;
    }
    *(unsigned int *)((unsigned char *)actor + 0x7a8) |= 0x80000000u;
}

void fn_800B85D0(void *actor) {
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800B85DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021EA14[])(void *);
    extern unsigned char lbl_8021EA30[], lbl_8021EA68[], lbl_8021EAA0[];
    extern const float lbl_801FFD84[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0) {
        bytes[0x15b] = 0;
    }
    if (bytes[0x15b] == 0) {
        if ((*(unsigned int *)(bytes + 0x7a8) & 0x40) == 0 &&
            *(float *)(bytes + 0x64) < *(float *)(bytes + 0x2d4)) {
            *(float *)(bytes + 0x260) = *(float *)(bytes + 0x2d4);
            *(unsigned int *)(bytes + 0x7e8) = 0;
            *(float *)(bytes + 0x7ec) = lbl_801FFD84[0];
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x2d4);
            *(float *)(bytes + 0x7f0) = lbl_801FFD84[0];
            bytes[0x7e7] = 0;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000) == 0) {
            lbl_8021EA14[bytes[0x90]](actor);
        } else {
            bytes[0x830] = 0;
        }
        *(float *)(bytes + 0x60) = lbl_801FFD84[0];
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int *)(bytes + 0x7a8) & 0x10) == 0) {
            fn_800DD9A0(actor, lbl_8021EA30);
            fn_800DD9A0(actor, lbl_8021EA68);
            fn_800DD9A0(actor, lbl_8021EAA0);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800B8724(void *actor) {
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(short *)((unsigned char *)actor + 0x6ea) != 0) {
        fn_800A270C(actor, 100);
        if (*(short *)((unsigned char *)actor + 0xfac) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_800B877C(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021EAD8[];

    *(unsigned int *)((unsigned char *)actor + 0x8c) &= ~0x700u;
    *(unsigned int *)((unsigned char *)actor + 0x8c) |= 0x100000u;
    *(unsigned int *)((unsigned char *)actor + 0x7a8) |= 0x40u;
    *(float *)((unsigned char *)actor + 0x2e8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021EAD8);
    *(short *)((unsigned char *)actor + 0xfac) = 1000;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B87F0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_80129E1C(void *, int, int);
    unsigned char *bytes = actor;
    unsigned char *linked = *(unsigned char **)(bytes + 0x250);
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;

    if (linked == 0) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        *(float *)(bytes + 0xb0) += step;
        if (*(float *)(bytes + 0xb0) > 5.0f) {
            effect = fn_800C503C(0x823c, 1, *(void **)(bytes + 0x84), 0);
            if (effect) {
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                *(float *)(effect + 0x40) = -100.0f;
                *(float *)(effect + 0x44) = -20.0f;
                *(float *)(effect + 0x98) = 1.5f;
                *(float *)(effect + 0x5c) = 2.0f;
                *(float *)(effect + 0x9c) = 0.1f;
                if (*(float *)(linked + 0x70) > 1.5707963705062866f) {
                    *(unsigned int *)(effect + 0xd0) |= 4;
                    *(float *)(effect + 0x60) = 5.0f;
                } else {
                    *(float *)(effect + 0x60) = -5.0f;
                }
            }
            *(float *)(bytes + 0xb0) = 0.0f;
            fn_80129E1C(actor, 0, 0);
        }
    }
}

void fn_800B8918(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B8940(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800EA618(void *, void *, int);
    extern int fn_8019D630(void);
    extern float fn_8019D6A4(void);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    unsigned char *bytes = actor;
    unsigned char *linked;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (bytes[0x92]) {
    case 0:
        *(unsigned int *)(bytes + 0x7a8) |= 0x10;
        *(float *)(bytes + 0x60) = *(float *)(bytes + 0xc);
        *(float *)(bytes + 0x64) = *(float *)(bytes + 0x1c);
        *(float *)(bytes + 0x68) = *(float *)(bytes + 0x2c);
        *(float *)(bytes + 0x74) = *(float *)(bytes + 0x6c) = 0.0f;
        linked = *(unsigned char **)(bytes + 0x250);
        if (linked) {
            *(float *)(bytes + 0x2e0) = *(float *)(linked + 0x2e0);
            *(float *)(bytes + 0x2d4) = *(float *)(linked + 0x2d4);
            *(float *)(bytes + 0x25c) = *(float *)(linked + 0x60);
            *(float *)(bytes + 0x260) = *(float *)(linked + 0x64);
            *(float *)(bytes + 0x264) = *(float *)(linked + 0x68);
            *(float *)(bytes + 0x70) = (*(float *)(bytes + 0x70) + *(float *)(linked + 0x70)) - 1.5707963705062866f;
            *(void **)(linked + 0x1060) = 0;
        }
        fn_800EA618(bytes + 0x250, 0, -2);
        *(float *)(bytes + 0xa4) = 6.8f;
        if (fn_8019D630() & 1) {
            float timer = fn_8019D6A4() * 60.0f;
            *(float *)(bytes + 0xa8) = timer + timer;
        } else {
            *(float *)(bytes + 0xa8) = 50.0f;
        }
        bytes[0x93] = 0;
        ++bytes[0x92];
    case 1:
        if (bytes[0x93]) {
            *(unsigned int *)(bytes + 0x7a8) &= ~0x40u;
        } else {
            ++bytes[0x93];
        }
        *(float *)(bytes + 0x74) += step * 0.5f;
        *(float *)(bytes + 0x64) -= step * 0.8f;
        *(float *)(bytes + 0x68) += *(float *)(bytes + 0xa4) * step;
        *(float *)(bytes + 0xa4) -= step * 0.1f;
        *(float *)(bytes + 0xa8) -= step;
        if (*(float *)(bytes + 0xa8) <= 0.0f) {
            ++bytes[0x92];
        }
        break;
    case 2:
        effect = fn_800C513C(0x126, 1, bytes + 0x19c);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x2000;
            *(float *)(effect + 0x98) = 1.5f;
            *(float *)(effect + 0x9c) = 0.1f;
        }
        *(unsigned int *)(bytes + 0x8c) &= ~0x9000u;
        *(unsigned int *)(bytes + 0x7a8) |= 0x80000000u;
        fn_80129E1C(actor, 1, 0);
        fn_8019BF80(10);
        fn_800A1198(actor);
        break;
    }
}

void fn_800B8BB0(void *actor) {
}

void fn_800B8BB4(void *actor) {
}

void fn_800B8BB8(void *actor) {
}

void fn_800B8BBC(void *actor) {
    extern void (*lbl_8021EB10[3])(void *);
    lbl_8021EB10[((unsigned char *)actor)[0x90]](actor);
}

void fn_800B8BF4(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    *(unsigned int *)((unsigned char *)actor + 0x8c) |= 0x10u;
    ((unsigned char *)actor)[0x277] = 100;
    *(float *)((unsigned char *)actor + 0x78) = 0.3f;
    *(float *)((unsigned char *)actor + 0x7c) = 0.3f;
    *(float *)((unsigned char *)actor + 0x80) = 0.3f;
    *(float *)((unsigned char *)actor + 0xa4) = 40.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B8C54(void *actor)
{
    struct EffectRecord {
        unsigned int prefix[3];
        float offset;
        unsigned char tail[40];
    };
    extern unsigned char *lbl_803381B0;
    extern struct EffectRecord lbl_8021EB1C;
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    struct EffectRecord record;

    *(float *)(bytes + 0x78) += step * 0.24f;
    *(float *)(bytes + 0x7c) += step * 0.6f;
    *(float *)(bytes + 0x80) += step * 0.24f;
    if (*(float *)(bytes + 0x7c) >= 1.7f)
        *(float *)(bytes + 0x7c) = 1.0f;
    if (*(float *)(bytes + 0x80) >= 2.1f) {
        fn_800FE8C0(actor, 2, 0);
    } else {
        record = lbl_8021EB1C;
        record.offset = *(float *)(bytes + 0xa4);
        fn_800DD9A0(actor, &record);
        record = lbl_8021EB1C;
        record.offset -= *(float *)(bytes + 0xa4);
        fn_800DD9A0(actor, &record);
        *(float *)(bytes + 0xa4) += step * 10.0f;
    }
}

void fn_800B8E1C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C5C0(void *);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(bytes + 0x7c) += step * 0.6f;
    if (*(float *)(bytes + 0x7c) >= 1.7f) {
        *(float *)(bytes + 0x7c) = 1.0f;
    }
    bytes[0x277] -= step * 8.0f;
    if (bytes[0x277] < 8.0f) {
        fn_8019C5C0(actor);
    }
}

void fn_800B8EF4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void (*lbl_8021EB54[])(void *);
    extern unsigned char lbl_8021EBFC[], lbl_8021EC34[], lbl_8021EC6C[];
    extern unsigned char lbl_8021ECA4[], lbl_8021ECDC[], lbl_8021ED14[];
    extern unsigned char lbl_8021ED4C[], lbl_8021ED84[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *context = lbl_803381B0;
    unsigned char *target = lbl_802C6280;
    unsigned char *bytes = actor;

    *(float *)(bytes + 0x100) = *(float *)(context + 0x52478);
    if (*(unsigned short *)(context + 0x52430) == 0)
        bytes[0x15b] = 0;
    if (bytes[0x15b] == 0) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2e0))
            *(float *)(bytes + 0x64) = *(float *)(bytes + 0x260) =
                *(float *)(bytes + 0x2e0);
        if (!(*(unsigned int *)(target + 0x7a8) & 0x10))
            *(unsigned int *)(bytes + 0x8c) |= 0x8000;
        else
            *(unsigned int *)(bytes + 0x8c) &= ~0x8000;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x2000))
            lbl_8021EB54[bytes[0x90]](actor);
        else
            bytes[0x830] = 0;
        if (*(unsigned int *)(bytes + 0x7a8) & 1)
            *(float *)(bytes + 0x60) = 0.0f;
    } else if (bytes[0x15b] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7a8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(bytes + 0x7a8) & 0x10)) {
            fn_800DD9A0(actor, lbl_8021EBFC);
            fn_800DD9A0(actor, lbl_8021EC34);
            fn_800DD9A0(actor, lbl_8021EC6C);
            fn_800DD9A0(actor, lbl_8021ECA4);
            fn_800DD9A0(actor, lbl_8021ECDC);
            fn_800DD9A0(actor, lbl_8021ED14);
            fn_800DD9A0(actor, lbl_8021ED4C);
            fn_800DD9A0(actor, lbl_8021ED84);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800B90A0(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(short *)((unsigned char *)actor + 0x6ea) != 0) {
        ((unsigned char *)actor)[0x90] = ((unsigned char *)actor)[0xfa8];
        ((unsigned char *)actor)[0x91] = ((unsigned char *)actor)[0xfa9];
        ((unsigned char *)actor)[0x92] = ((unsigned char *)actor)[0xfaa];
        ((unsigned char *)actor)[0x93] = ((unsigned char *)actor)[0xfab];
        fn_800A270C(actor, 20);
        if (*(short *)((unsigned char *)actor + 0xfac) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_800B9118(void *actor)
{
    extern int fn_800A0740(void *, int);
    extern void fn_800A3118(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021EB8C[], lbl_8021EBC4[];

    *(float *)((unsigned char *)actor + 0x2e8) = 2000.0f;
    *(unsigned int *)((unsigned char *)actor + 0x8c) |= 0x10000u;
    fn_800A0740(actor, 6000);
    *(short *)((unsigned char *)actor + 0x832) = 1500;
    fn_800A3118(actor);
    *(short *)((unsigned char *)actor + 0x2ca) = 8;
    fn_800DD9A0(actor, lbl_8021EB8C);
    fn_800DD9A0(actor, lbl_8021EBC4);
    fn_801A8D30(actor, 3.0f);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800B91B8(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void (*lbl_8021EB70[])(void *);
    extern unsigned char lbl_8021EDBC[];
    extern unsigned char lbl_8021EDF4[];
    extern unsigned char lbl_8021EE2C[];
    extern unsigned char lbl_8021EE64[];
    extern unsigned char lbl_8021EE9C[];
    extern unsigned char lbl_8021EED4[];
    extern unsigned char lbl_8021EF0C[];
    extern unsigned char lbl_8021EF44[];

    fn_800DD9A0(actor, lbl_8021EDBC);
    fn_800DD9A0(actor, lbl_8021EDF4);
    fn_800DD9A0(actor, lbl_8021EE2C);
    fn_800DD9A0(actor, lbl_8021EE64);
    fn_800DD9A0(actor, lbl_8021EE9C);
    fn_800DD9A0(actor, lbl_8021EED4);
    fn_800DD9A0(actor, lbl_8021EF0C);
    fn_800DD9A0(actor, lbl_8021EF44);
    lbl_8021EB70[((unsigned char *)actor)[0x91]](actor);
}

void fn_800B927C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float func_801B5D1C(float);
    extern int fn_8019D630(void);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *other = lbl_802C6280;

    *(float *)(bytes + 0x7b0) += step * 0.05f;
    while (*(float *)(bytes + 0x7b0) >= 3.1415927410125732f)
        *(float *)(bytes + 0x7b0) -= 6.2831854820251465f;
    while (*(float *)(bytes + 0x7b0) <= -3.1415927410125732f)
        *(float *)(bytes + 0x7b0) += 6.2831854820251465f;
    *(float *)(bytes + 0x64) += func_801B5D1C(*(float *)(bytes + 0x7b0)) * 1.1f * step;
    *(float *)(bytes + 0x7c4) += step;
    if (*(float *)(bytes + 0x7c4) >= 96.0f) {
        *(float *)(bytes + 0x7c4) = 0.0f;
        if (*(float *)(bytes + 0x68) < *(float *)(other + 0x68) || (fn_8019D630() & 1)) {
            fn_800FE8C0(actor, 1, 2);
        } else {
            fn_800FE8C0(actor, 1, 3);
        }
    }
}

void fn_800B93CC(void *actor) {
    if (((unsigned char *)actor)[0x92] == 0) {
        ((unsigned char *)actor)[0x92]++;
    }
}

void fn_800B93E4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float,
                               unsigned int, int, int);
    extern float func_801B5D1C(float);
    extern void fn_800F89C4(float *, void *);
    extern void fn_800BA6A8(void *, float *, float *, float *);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float change;

    switch (a[0x92]) {
    case 0:
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 5, 0);
        else
            fn_80129E1C(actor, 6, 0);
        if (*(float *)(a + 0x68) < *(float *)(player + 0x68)) {
            *(float *)(a + 0x7b4) = *(float *)(player + 0x68) + 430.0000305175781f;
            *(float *)(a + 0x2ec) = 3.1415927410125732f;
            a[0x92] = 1;
        } else {
            *(float *)(a + 0x7b4) = *(float *)(player + 0x68) - 430.0000305175781f;
            *(float *)(a + 0x2ec) = 0.0f;
            a[0x92] = 2;
        }
        {
            struct ResetFields {
                unsigned char pad[0x93];
                unsigned char substate;
                unsigned char pad94[0x14];
                float speed;
            };
            struct ResetFields *reset = actor;

            reset->substate = 0;
            reset->speed = 14.0f;
        }
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
            *(float *)(a + 0xa8) *= 2.0f;
        break;
    case 1:
        if (a[0x93] == 0) {
            if (*(float *)(a + 0x70) > 1.5707963705062866f &&
                *(float *)(a + 0x68) <= *(float *)(player + 0x68) - 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x93] = 1;
            } else if (*(float *)(a + 0x68) >= *(float *)(player + 0x68) + 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x92] = 3;
            } else {
                fn_800FE808(actor, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
            }
        } else {
            change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
            *(float *)(a + 0x70) += change;
            while (*(float *)(a + 0x70) >= 3.1415927410125732f)
                *(float *)(a + 0x70) -= 6.2831854820251465f;
            while (*(float *)(a + 0x70) <= -3.1415927410125732f)
                *(float *)(a + 0x70) += 6.2831854820251465f;
            if (change <= 0.0f)
                fn_800FE8D8(actor, 1, 3, 4, 0);
        }
        break;
    case 2:
        if (a[0x93] == 0) {
            if (*(float *)(a + 0x70) < 1.5707963705062866f &&
                *(float *)(a + 0x68) >= *(float *)(player + 0x68) + 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x93] = 1;
            } else if (*(float *)(a + 0x68) <= *(float *)(player + 0x68) - 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x92] = 3;
            } else {
                fn_800FE808(actor, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
            }
        } else {
            change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
            *(float *)(a + 0x70) += change;
            while (*(float *)(a + 0x70) >= 3.1415927410125732f)
                *(float *)(a + 0x70) -= 6.2831854820251465f;
            while (*(float *)(a + 0x70) <= -3.1415927410125732f)
                *(float *)(a + 0x70) += 6.2831854820251465f;
            if (change <= 0.0f)
                fn_800FE8D8(actor, 1, 3, 4, 0);
        }
        break;
    case 3:
        change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
        *(float *)(a + 0x70) += change;
        while (*(float *)(a + 0x70) >= 3.1415927410125732f)
            *(float *)(a + 0x70) -= 6.2831854820251465f;
        while (*(float *)(a + 0x70) <= -3.1415927410125732f)
            *(float *)(a + 0x70) += 6.2831854820251465f;
        if (change <= 0.0f) {
            a[0x93] = a[0x7d0] & 1;
            ++a[0x7d0];
            ++a[0x92];
        }
        break;
    case 4:
        *(float *)(a + 0x7b0) += step * 0.02f;
        while (*(float *)(a + 0x7b0) >= 3.1415927410125732f)
            *(float *)(a + 0x7b0) -= 6.2831854820251465f;
        while (*(float *)(a + 0x7b0) <= -3.1415927410125732f)
            *(float *)(a + 0x7b0) += 6.2831854820251465f;
        *(float *)(a + 0x64) += func_801B5D1C(*(float *)(a + 0x7b0)) * 0.8f * step;
        if (a[0x93]) {
            *(float *)(a + 0x64) += step * 12.0f;
            if (*(float *)(a + 0x64) >= *(float *)(a + 0x2d4) + 400.0f + 1050.0f)
                goto advance;
            break;
        } else {
            *(float *)(a + 0x64) -= step * 12.0f;
            if (!(*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 400.0f - 40.0f))
                break;
        }
advance:
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1) {
            fn_80129E1C(actor, 11, 0);
            child = fn_8009F3C4(-1, 0x96b007, 0x54, 0, *(float *)(a + 0x70), 255,
                                *(float *)(a + 0x60) - 120.00000762939453f,
                                *(float *)(a + 0x64) - 40.0f, *(float *)(a + 0x68),
                                0x202, a[0x831], a[0x794]);
            if (child) {
                *(unsigned int *)(child + 0x7a8) &= ~1u;
                *(float *)(child + 0x80) = *(float *)(child + 0x7c) =
                    *(float *)(child + 0x78) = 0.30000001192092896f;
                *(float *)(child + 0x7b0) = 3.0f;
                *(float *)(child + 0x7b4) = 0.10000000149011612f;
                *(float *)(child + 0x7c4) = 2.0f;
                *(float *)(child + 0x6c) = -0.05000000074505806f;
                *(float *)(child + 0x2d4) = *(float *)(a + 0x2d4);
                fn_800FE8D8(child, 1, 1, 2, 0);
            }
            child = fn_8009F3C4(-1, 0x96b007, 0x54, 0, *(float *)(a + 0x70), 255,
                                *(float *)(a + 0x60) + 120.00000762939453f,
                                *(float *)(a + 0x64) - 40.0f, *(float *)(a + 0x68),
                                0x202, a[0x831], a[0x794]);
            if (child) {
                *(unsigned int *)(child + 0x7a8) &= ~1u;
                *(float *)(child + 0x80) = *(float *)(child + 0x7c) =
                    *(float *)(child + 0x78) = 0.30000001192092896f;
                *(float *)(child + 0x7b0) = 3.0f;
                *(float *)(child + 0x7b4) = 0.009999999776482582f;
                *(float *)(child + 0x7c4) = 2.0f;
                *(float *)(child + 0x6c) = -0.05000000074505806f;
                *(float *)(child + 0x2d4) = *(float *)(a + 0x2d4);
                fn_800FE8D8(child, 1, 1, 2, 0);
            }
        }
        ++a[0x92];
        break;
    case 5:
        if (a[0x93]) {
            *(float *)(a + 0x64) -= step * 4.0f;
            if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4) + 400.0f - 40.0f) {
                *(float *)(a + 0x64) = *(float *)(a + 0x2d4) + 400.0f - 40.0f;
                fn_800FE8C0(actor, 1, 0);
            }
        } else {
            *(float *)(a + 0x64) += step * 4.0f;
            if (*(float *)(a + 0x64) >= *(float *)(a + 0x2d4) + 400.0f + 1050.0f) {
                *(float *)(a + 0x64) = *(float *)(a + 0x2d4) + 400.0f + 1050.0f;
                fn_800FE8C0(actor, 1, 0);
            }
        }
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) > 12.0f) {
            struct Vector { float x, y, z; };
            struct Vector first, second;
            float matrix[12];
            struct Vector rotation = *(struct Vector *)(a + 0x6c);
            fn_800F89C4(matrix, &rotation);
            if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) &&
                lbl_803381B0[0x52453])
                fn_80129E1C(actor, 4, 0);
            else
                fn_80129E1C(actor, 3, 0);
            if (*(float *)(a + 0x70) < 1.5707963705062866f)
                first.x = -26.0f;
            else
                first.x = 26.0f;
            first.y = -54.0f;
            first.z = 142.0f;
            second.x = first.x;
            second.y = first.y;
            second.z = first.z + 100.0f;
            fn_800BA6A8(actor, matrix, (float *)&first, (float *)&second);
            *(float *)(a + 0xa4) = 0.0f;
        }
        break;
    }
}

void fn_800B9DBC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float,
                               unsigned int, int, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *child;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float change;

    switch (a[0x92]) {
    case 0:
        if (fn_8019D630() & 1)
            fn_80129E1C(actor, 5, 0);
        else
            fn_80129E1C(actor, 6, 0);
        if (*(float *)(a + 0x68) < *(float *)(player + 0x68)) {
            *(float *)(a + 0x7b4) = *(float *)(player + 0x68) + 430.0000305175781f;
            *(float *)(a + 0x2ec) = 3.1415927410125732f;
            a[0x92] = 1;
        } else {
            *(float *)(a + 0x7b4) = *(float *)(player + 0x68) - 430.0000305175781f;
            *(float *)(a + 0x2ec) = 0.0f;
            a[0x92] = 2;
        }
        {
            struct ResetFields {
                unsigned char pad[0x93];
                unsigned char substate;
                unsigned char pad94[0x14];
                float speed;
            };
            struct ResetFields *reset = actor;

            reset->substate = 0;
            reset->speed = 14.0f;
        }
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
            *(float *)(a + 0xa8) *= 2.0f;
        break;
    case 1:
        if (a[0x93] == 0) {
            if (*(float *)(a + 0x70) > 1.5707963705062866f &&
                *(float *)(a + 0x68) <= *(float *)(player + 0x68) - 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x93] = 1;
            } else if (*(float *)(a + 0x68) >= *(float *)(player + 0x68) + 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x92] = 3;
            } else {
                fn_800FE808(actor, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
            }
        } else {
            change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
            *(float *)(a + 0x70) += change;
            while (*(float *)(a + 0x70) >= 3.1415927410125732f)
                *(float *)(a + 0x70) -= 6.2831854820251465f;
            while (*(float *)(a + 0x70) <= -3.1415927410125732f)
                *(float *)(a + 0x70) += 6.2831854820251465f;
            if (change <= 0.0f)
                fn_800FE8D8(actor, 1, 2, 4, 0);
        }
        break;
    case 2:
        if (a[0x93] == 0) {
            if (*(float *)(a + 0x70) < 1.5707963705062866f &&
                *(float *)(a + 0x68) >= *(float *)(player + 0x68) + 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x93] = 1;
            } else if (*(float *)(a + 0x68) <= *(float *)(player + 0x68) - 430.0000305175781f) {
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(float *)(a + 0x2ec) = 3.1415927410125732f;
                else
                    *(float *)(a + 0x2ec) = 0.0f;
                if (fn_8019D630() & 1)
                    fn_80129E1C(actor, 0, 0);
                else
                    fn_80129E1C(actor, 1, 0);
                a[0x92] = 3;
            } else {
                fn_800FE808(actor, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
            }
        } else {
            change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
            *(float *)(a + 0x70) += change;
            while (*(float *)(a + 0x70) >= 3.1415927410125732f)
                *(float *)(a + 0x70) -= 6.2831854820251465f;
            while (*(float *)(a + 0x70) <= -3.1415927410125732f)
                *(float *)(a + 0x70) += 6.2831854820251465f;
            if (change <= 0.0f)
                fn_800FE8D8(actor, 1, 2, 4, 0);
        }
        break;
    case 3:
        change = fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec),
                                step * 0.05235987901687622f);
        *(float *)(a + 0x70) += change;
        while (*(float *)(a + 0x70) >= 3.1415927410125732f)
            *(float *)(a + 0x70) -= 6.2831854820251465f;
        while (*(float *)(a + 0x70) <= -3.1415927410125732f)
            *(float *)(a + 0x70) += 6.2831854820251465f;
        if (change <= 0.0f)
            ++a[0x92];
        if (*(float *)(player + 0x2d4) + 600.0f > *(float *)(a + 0x64)) {
            *(float *)(a + 0x64) += 4.0f;
            if (*(float *)(player + 0x2d4) + 600.0f <= *(float *)(a + 0x64))
                *(float *)(a + 0x64) = *(float *)(player + 0x2d4) + 600.0f;
        } else if (*(float *)(player + 0x2d4) + 600.0f < *(float *)(a + 0x64)) {
            *(float *)(a + 0x64) -= 4.0f;
            if (*(float *)(player + 0x2d4) + 600.0f >= *(float *)(a + 0x64))
                *(float *)(a + 0x64) = *(float *)(player + 0x2d4) + 600.0f;
        }
        break;
    case 4:
        if (*(float *)(player + 0x2d4) + 600.0f > *(float *)(a + 0x64)) {
            *(float *)(a + 0x64) += 4.0f;
            if (*(float *)(player + 0x2d4) + 600.0f <= *(float *)(a + 0x64)) {
                *(float *)(a + 0x64) = *(float *)(player + 0x2d4) + 600.0f;
                ++a[0x92];
            }
        } else if (*(float *)(player + 0x2d4) + 600.0f < *(float *)(a + 0x64)) {
            *(float *)(a + 0x64) -= 4.0f;
            if (*(float *)(player + 0x2d4) + 600.0f >= *(float *)(a + 0x64)) {
                *(float *)(a + 0x64) = *(float *)(player + 0x2d4) + 600.0f;
                ++a[0x92];
            }
        } else {
            ++a[0x92];
        }
        break;
    case 5:
        fn_80129E1C(actor, 11, 0);
        child = fn_8009F3C4(-1, 0x96b007, 0x54, 0, *(float *)(a + 0x70), 255,
                            *(float *)(a + 0x60) - 120.00000762939453f,
                            *(float *)(a + 0x64) - 40.0f, *(float *)(a + 0x68),
                            0x202, a[0x831], a[0x794]);
        if (child) {
            *(unsigned int *)(child + 0x7a8) &= ~1u;
            *(float *)(child + 0x80) = *(float *)(child + 0x7c) =
                *(float *)(child + 0x78) = 0.30000001192092896f;
            *(float *)(child + 0x7b0) = 3.0f;
            *(float *)(child + 0x7b4) = 0.10000000149011612f;
            *(float *)(child + 0x7c4) = 2.0f;
            *(float *)(child + 0x6c) = -0.05000000074505806f;
            *(float *)(child + 0x2d4) = *(float *)(a + 0x2d4);
            fn_800FE8D8(child, 1, 1, 2, 0);
        }
        child = fn_8009F3C4(-1, 0x96b007, 0x54, 0, *(float *)(a + 0x70), 255,
                            *(float *)(a + 0x60) + 120.00000762939453f,
                            *(float *)(a + 0x64) - 40.0f, *(float *)(a + 0x68),
                            0x202, a[0x831], a[0x794]);
        if (child) {
            *(unsigned int *)(child + 0x7a8) &= ~1u;
            *(float *)(child + 0x80) = *(float *)(child + 0x7c) =
                *(float *)(child + 0x78) = 0.30000001192092896f;
            *(float *)(child + 0x7b0) = 3.0f;
            *(float *)(child + 0x7b4) = 0.009999999776482582f;
            *(float *)(child + 0x7c4) = 2.0f;
            *(float *)(child + 0x6c) = -0.05000000074505806f;
            *(float *)(child + 0x2d4) = *(float *)(a + 0x2d4);
            fn_800FE8D8(child, 1, 1, 2, 0);
        }
        *(float *)(a + 0xa4) = 0.0f;
        ++a[0x92];
    case 6: {
        unsigned char *context = lbl_803381B0;
        *(float *)(a + 0xa4) += step;
        if (*(signed char *)(context + 0xf1) > 1) {
            if (*(float *)(a + 0xa4) > 60.0f) {
                if (++a[0x93] > 9)
                    ++a[0x92];
                else
                    a[0x92] = 4;
            }
        } else {
            if (*(float *)(a + 0xa4) > 120.0f) {
                if (++a[0x93] > 1)
                    ++a[0x92];
                else
                    a[0x92] = 4;
            }
        }
        break;
    }
    case 7:
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) > 120.0f)
            fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_800BA65C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    switch (((unsigned char *)actor)[0x92]) {
    case 0:
        ((unsigned char *)actor)[0x92]++;
    case 1:
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_800BA6A8(void *actor, float *matrix, float *first, float *second)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern float fn_800E9124(float *, float *);
    unsigned char *a = actor;
    unsigned char *child;
    float v[3];
    float angle;

    fn_801C8A50(matrix, first, v);
    fn_801C8CA8(v, v, *(float *)(a + 0x80));
    if ((*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000) &&
        lbl_803381B0[0x52453]) {
        child = fn_8009F4E8(-1, 0x162017, 0x2d, 0, 0.0f, 255,
                        *(float *)(a + 0x60) + v[0],
                        *(float *)(a + 0x64) + v[1],
                        *(float *)(a + 0x68) + v[2],
                        0x202, a[0x831], a[0x794]);
    } else {
        child = fn_8009F4E8(-1, 0x162013, 0x2d, 0, 0.0f, 255,
                        *(float *)(a + 0x60) + v[0],
                        *(float *)(a + 0x64) + v[1],
                        *(float *)(a + 0x68) + v[2],
                        0x202, a[0x831], a[0x794]);
    }
    if (child) {
        *(unsigned int *)(child + 0x7a8) &= ~1U;
        fn_801C8A50(matrix, second, v);
        fn_801C8CA8(v, v, *(float *)(a + 0x80));
        v[0] += *(float *)(a + 0x60);
        v[1] += *(float *)(a + 0x64);
        v[2] += *(float *)(a + 0x68);
        *(void **)(child + 0x7a4) = actor;
        angle = -fn_800E9124((float *)(child + 0x60), v);
        *(float *)(child + 0x6c) = angle;
        *(float *)(child + 0x70) = 0.0f;
        *(float *)(child + 0x74) = 0.0f;
        *(float *)(child + 0x2d4) = -32000.0f;
    }
}

void fn_800BA834(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BA85C(void *actor) {
    extern void (*lbl_8021EB84[])(void *);
    lbl_8021EB84[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BA894(void *actor)
{
    struct Vec3 { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C513C(int, int, void *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE808(void *, float, float);
    extern float fn_8019D704(void);
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    unsigned char *a = actor;
    unsigned char *effect;
    struct Vec3 position;
    unsigned int i;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        fn_80129E1C(actor, 7, 0);
        position = *(struct Vec3 *)(a + 0x19c);
        position.y += 100.0f;
        effect = fn_800C513C(0x126, 0, &position);
        if (effect) {
            fn_800C52FC(effect, 0x8000, 0xfd, 8, 1.0f, 2, 5.0f, 0.0f, 0.0f);
            *(float *)(effect + 0x238) = 120.0f;
        }
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        if (*(float *)(a + 0x70) < 1.5707963705062866f)
            *(float *)(a + 0x2ec) = 0.0f;
        else
            *(float *)(a + 0x2ec) = 3.1415927410125732f;
        *(float *)(a + 0xa4) = 0.0f;
        *(float *)(a + 0xa8) = 10.0f;
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
            *(float *)(a + 0xa8) *= 2.0f;
        for (i = 0; i < 9; ++i) {
            effect = fn_800C503C(0x105, 0, *(void **)(a + 0x84), i);
            if (effect) {
                *(float *)(effect + 0x98) = 2.0f;
                *(float *)(effect + 0x238) = 110.0f;
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                if (*(float *)(a + 0x70) < 1.5707963705062866f)
                    *(unsigned int *)(effect + 0xd0) |= 4;
                *(short *)(effect + 0xd4) = -1;
            }
            *(void **)(a + 0x834 + i * 4) = effect;
            effect = fn_800C503C(0x823c, 1, *(void **)(a + 0x84), 0);
            if (effect) {
                *(float *)(effect + 0x5c) = 2.0f;
                *(float *)(effect + 0x9c) = 0.03f;
                *(unsigned int *)(effect + 0xd0) |= 0x2000;
                if (*(float *)(a + 0x6c) < 0.0f) {
                    if (*(float *)(a + 0x6c) < -1.5707963705062866f)
                        *(unsigned int *)(effect + 0xd0) |= 4;
                } else if (*(float *)(a + 0x6c) > 1.5707963705062866f) {
                    *(unsigned int *)(effect + 0xd0) |= 4;
                }
            }
        }
        ++a[0x92];
        a[0x93] = 0;
    case 1:
        *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70), *(float *)(a + 0x2ec), step * 0.10471975803375244f);
        while (*(float *)(a + 0x70) >= 3.1415927410125732f)
            *(float *)(a + 0x70) -= 6.2831854820251465f;
        while (*(float *)(a + 0x70) <= -3.1415927410125732f)
            *(float *)(a + 0x70) += 6.2831854820251465f;
        *(float *)(a + 0x64) -= step * 4.0f;
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2d4))
            ++a[0x92];
        fn_800FE808(actor, *(float *)(a + 0xa8) * step, *(float *)(a + 0x70));
        *(float *)(a + 0x74) += step * 0.02f;
        if (*(float *)(a + 0x74) >= 0.7853981852531433f)
            *(float *)(a + 0x74) = 0.7853981852531433f;
        *(float *)(a + 0xa4) += step;
        if (*(float *)(a + 0xa4) >= 5.0f) {
            position = *(struct Vec3 *)(a + 0x19c);
            position.y += fn_8019D704() * 100.0f;
            position.z += fn_8019D704() * 200.0f;
            effect = fn_800C513C(0x126, 0, &position);
            if (effect) {
                fn_800C52FC(effect, 0x8000, 0xfd, 8, 1.0f, 2, (float)((fn_8019D630() & 1) + 1), 0.0f, 0.0f);
                *(float *)(effect + 0x238) = 110.0f;
            }
            *(float *)(a + 0xa4) = 0.0f;
        }
        break;
    case 2:
        position = *(struct Vec3 *)(a + 0x19c);
        position.y += 100.0f;
        effect = fn_800C513C(0x126, 0, &position);
        if (effect) {
            fn_800C52FC(effect, 0x8000, 0xfd, 8, 1.0f, 2, 9.0f, 0.0f, 0.0f);
            *(float *)(effect + 0x238) = 90.0f;
        }
        fn_80129D10(0, 0x71);
        *(unsigned int *)(a + 0x8c) &= ~0x9000u;
        *(unsigned int *)(a + 0x7a8) |= 0x80000000u;
        fn_8019BF80(10);
        fn_800A1198(actor);
        break;
    }
}

void fn_800BAE10(void *actor) {
}

void fn_800BAE14(void *actor) {
}

void fn_800BAE18(void *actor) {
}

void fn_800BAE1C(void *actor) {
}


void fn_800B6460(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float distance;

    switch (bytes[0x92]) {
    case 0:
        fn_800E348C(bytes, 0x8d, 0, 1, 4);
        *(float *)(bytes + 0x7c0) = 30.0f;
        *(float *)(bytes + 0x7b4) = *(float *)(bytes + 0x68);
        ++bytes[0x92];
    case 1:
        fn_800E36CC(bytes);
        fn_800FE808(actor, *(float *)(bytes + 0x7c0) * step,
                   *(float *)(bytes + 0x70));
        distance = *(float *)(bytes + 0x68) - *(float *)(bytes + 0x7b4);
        if ((distance < 0.0f ? -distance : distance) >= 500.0f) {
            fn_800FE8C0(actor, 1, 2);
        }
        *(float *)(bytes + 0x7c0) -= step;
        if (*(float *)(bytes + 0x7c0) <= 3.0f) {
            *(float *)(bytes + 0x7c0) = 3.0f;
        }
        break;
    }
}

