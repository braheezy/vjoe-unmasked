#include "include_asm.h"

struct EntityLookupRecord;

extern struct EntityLookupRecord *findActiveEntityById(int id);

void fn_80161128(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8018E4FC(int, int);
    unsigned char *actor, *parent, *object;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x90]) {
    case 0:
        actor = fn_800F47C8(-1, 0x40047, 0x5c, 0, 0.0f, 255, 748.0f, 110.0f, 10202.0f, 0x1000202, 0);
        if (actor) {
            *(float *)(actor + 0x1b0) = 1.5707964f;
            *(float *)(actor + 0x198) = 1.5707964f;
            *(float *)(actor + 0x74) = 1.5707964f;
        }
        actor = fn_800F47C8(-1, 0x40007, 0xd1, 2, 0.0f, 255, 0.0f, 0.0f, 4480.0f, 0x202, 0);
        if (actor) {
            *(float *)(actor + 0xa4) = 500.0f;
            *(float *)(actor + 0xa8) = 800.0f;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0x124) & 4)
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x800;
        if (*(unsigned int *)(lbl_803381B0 + 0x124) & 2)
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x400;
        if (*(unsigned int *)(lbl_803381B0 + 0x124) & 1)
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x200;
        if (!(*(unsigned int *)(lbl_803381B0 + 0x124) & 4)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 3, 0.0f, 255, 100.0f, -124.0f, 7536.0f, 0x1000202, 255, 0);
            if (parent) *(short *)(parent + 0xa2) = 20;
            actor = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (actor) {
                fn_800EA618(actor + 0x250, parent, -1);
                *(unsigned int *)(actor + 0x8c) |= 0x10;
                actor[0x277] = 0x80;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0x124) & 2)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 2, 0.0f, 255, 100.0f, 325.0f, 6455.0f, 0x1000202, 255, 0);
            if (parent) {
                *(short *)(parent + 0xa2) = 21;
                *(float *)(parent + 0x1a8) = 3.1415927f;
                *(float *)(parent + 0x190) = 3.1415927f;
                *(float *)(parent + 0x6c) = 3.1415927f;
            }
            actor = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (actor) {
                fn_800EA618(actor + 0x250, parent, -1);
                *(unsigned int *)(actor + 0x8c) |= 0x10;
                actor[0x277] = 0x80;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0x124) & 1)) {
            parent = fn_8009F3C4(-1, 0x10160007, 0xb6, 2, 0.0f, 255, 100.0f, 325.0f, 9051.0f, 0x1000202, 255, 0);
            if (parent) {
                *(short *)(parent + 0xa2) = 22;
                *(float *)(parent + 0x1a8) = 3.1415927f;
                *(float *)(parent + 0x190) = 3.1415927f;
                *(float *)(parent + 0x6c) = 3.1415927f;
            }
            actor = fn_800F47C8(-1, 7, 0x16, 0, 0.0f, 255, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (actor) {
                fn_800EA618(actor + 0x250, parent, -1);
                *(unsigned int *)(actor + 0x8c) |= 0x10;
                actor[0x277] = 0x80;
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0x124) & 0x40)
            delta = 11785.0f;
        else
            delta = 12900.0f;
        fn_8009F3C4(-1, 0x10140007, 0x5d, 3, 0.0f, 255, 0.0f, -1700.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 2, 0.0f, 255, 0.0f, -1100.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 1, 0.0f, 255, 0.0f, -500.0f, 12900.0f, 0x202, 255, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5d, 0, 0.0f, 255, 0.0f, 100.0f, delta, 0x202, 255, 0);
        actor = fn_800F47C8(-1, 0x40007, 0xd1, 0, 0.0f, 255, 0.0f, 400.0f, 12100.0f, 0x202, 0);
        if (actor) {
            *(float *)(actor + 0xa4) = 400.0f;
            *(float *)(actor + 0xa8) = 90.0f;
        }
        actor = fn_800F47C8(-1, 0x40007, 0xd1, 0, 0.0f, 255, 0.0f, 400.0f, 12900.0f, 0x202, 0);
        if (actor) {
            *(float *)(actor + 0xa4) = 100.0f;
            *(float *)(actor + 0xa8) = 90.0f;
        }
        actor = fn_800F47C8(-1, 0x40007, 0xd1, 0, 0.0f, 255, 0.0f, 400.0f, 13700.0f, 0x202, 0);
        if (actor) {
            *(float *)(actor + 0xa4) = 400.0f;
            *(float *)(actor + 0xa8) = 90.0f;
        }
        *(float *)(event + 0xa4) = 0.0f;
        event[0x90]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x8000) {
            if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
                if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x40000000)
                    *(float *)(lbl_803381B0 + 0x1b24) = 1000.0f;
                if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x02000000)
                    *(float *)(lbl_803381B0 + 0x1b24) = 560.0f;
            }
            fn_8018E4FC(1, 0);
            fn_8018E4FC(3, 1);
        }
        fn_8018E4FC(2, 0);
        if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x800)
            *(unsigned int *)(lbl_803381B0 + 0x124) |= 4;
        if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x400)
            *(unsigned int *)(lbl_803381B0 + 0x124) |= 2;
        if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x200)
            *(unsigned int *)(lbl_803381B0 + 0x124) |= 1;
        object = (unsigned char *)findActiveEntityById(0xaf);
        *(unsigned int *)(object + 0x8c) &= ~4u;
        object = (unsigned char *)findActiveEntityById(0xb0);
        *(unsigned int *)(object + 0x8c) &= ~4u;
        object = (unsigned char *)findActiveEntityById(0xb1);
        *(unsigned int *)(object + 0x8c) &= ~4u;
        object = (unsigned char *)findActiveEntityById(0xb2);
        *(unsigned int *)(object + 0x8c) &= ~4u;
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 30.0f) {
            if (!(*(unsigned int *)(lbl_803381B0 + 0x124) & 0x40)) {
                object = (unsigned char *)findActiveEntityById(0xaf);
                *(unsigned int *)(object + 0x8c) |= 4;
                object = (unsigned char *)findActiveEntityById(0xb1);
                *(unsigned int *)(object + 0x8c) |= 4;
            } else {
                object = (unsigned char *)findActiveEntityById(0xb0);
                *(unsigned int *)(object + 0x8c) |= 4;
                object = (unsigned char *)findActiveEntityById(0xb2);
                *(unsigned int *)(object + 0x8c) |= 4;
            }
            if (*(float *)(event + 0xa4) >= 60.0f)
                *(float *)(event + 0xa4) = 0.0f;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000)
            *(unsigned int *)(lbl_803381B0 + 0x128) |= 1;
        break;
    }
}

void fn_80161938(void *event)
{
    extern void *fn_8009F844(int kind);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *actor = fn_8009F844(0xb7);

    if (actor == 0) {
        actor = fn_8009F3C4(-1, 0x6b707, 0xb7, 0, 0.0f, 255,
                             250.0f, -400.0f, 10149.0f, 0x202, 255, 0);
        if (actor != 0) {
            *(unsigned int *)(actor + 0xa14) |= 0x20000000u;
            *(float *)(actor + 0x9f0) = -300.0f;
        }
    } else {
        *(float *)(actor + 0x184) -= 4.0f;
        if (*(float *)(actor + 0x184) <= 0.0f)
            *(float *)(actor + 0x184) = 0.0f;
    }
}

extern void (*lbl_80244190[])(unsigned char *event);

void fn_801619FC(unsigned char *event)
{
    lbl_80244190[event[0x90]](event);
}

void fn_80161A34(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8019CF9C(void *event);
    unsigned char *actor;
    int variant;

    if (event[0x91] == 0) {
        variant = 1;
        if (*(unsigned int *)(lbl_803381B0 + 0x124) & 0x40)
            variant = 2;
        *(void **)(event + 0xdc) = fn_8009F3C4(-1, 0x10160007, 0x9f, variant,
            0.0f, 255, 0.0f, -4400.0f, 16720.0f, 0x1000202, 255, 0);
        *(void **)(event + 0xe0) = fn_8009F3C4(-1, 0x10160007, 0x9f, variant,
            0.0f, 255, 0.0f, -4400.0f, 16870.0f, 0x1000202, 255, 0);
        *(void **)(event + 0x118) = fn_8009F3C4(-1, 0x160047, 0x45, 0,
            0.0f, 255, 0.0f, -2746.0f, 15540.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x11c) = fn_8009F3C4(-1, 0x160047, 0x45, 1,
            0.0f, 255, 0.0f, -3132.0f, 15540.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x120) = fn_8009F3C4(-1, 0x160047, 0x45, 2,
            0.0f, 255, 0.0f, -3343.0f, 15540.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x124) = fn_8009F3C4(-1, 0x160047, 0x45, 3,
            3.1415927f, 255, 0.0f, -3537.0f, 15860.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x128) = fn_8009F3C4(-1, 0x160047, 0x45, 4,
            0.0f, 255, 0.0f, -2938.0f, 15940.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x12c) = fn_8009F3C4(-1, 0x160047, 0x45, 5,
            0.0f, 255, 0.0f, -3344.0f, 15940.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x130) = fn_8009F3C4(-1, 0x160047, 0x45, 6,
            3.1415927f, 255, 0.0f, -3344.0f, 16260.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x134) = fn_8009F3C4(-1, 0x160047, 0x45, 7,
            3.1415927f, 255, 0.0f, -3536.0f, 16260.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x138) = fn_8009F3C4(-1, 0x160047, 0x45, 8,
            0.0f, 255, 0.0f, -2843.0f, 16340.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x13c) = fn_8009F3C4(-1, 0x160047, 0x45, 9,
            0.0f, 255, 0.0f, -3036.0f, 16340.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x140) = fn_8009F3C4(-1, 0x160047, 0x45, 10,
            0.0f, 255, 0.0f, -3631.0f, 16340.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x144) = fn_8009F3C4(-1, 0x160047, 0x45, 11,
            3.1415927f, 255, 0.0f, -2940.0f, 16650.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x148) = fn_8009F3C4(-1, 0x160047, 0x45, 12,
            3.1415927f, 255, 0.0f, -3344.0f, 16650.0f, 0x1200202, 255, 0);
        *(void **)(event + 0x14c) = fn_8009F3C4(-1, 0x160047, 0x45, 13,
            3.1415927f, 255, 0.0f, -3536.0f, 16650.0f, 0x1200202, 255, 0);
        actor = fn_800F47C8(-1, 0x40047, 0x5c, 0,
            0.0f, 255, 0.0f, -4455.0f, 15711.0f, 0x1000202, 0);
        *(void **)(event + 0xe4) = actor;
        if (actor)
            *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = fn_800F47C8(-1, 0x40047, 0x5c, 0,
            0.0f, 255, 0.0f, -4455.0f, 16115.0f, 0x1000202, 0);
        *(void **)(event + 0xe8) = actor;
        if (actor)
            *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = fn_800F47C8(-1, 0x40047, 0x5c, 0,
            0.0f, 255, 0.0f, -4455.0f, 16517.0f, 0x1000202, 0);
        *(void **)(event + 0xec) = actor;
        if (actor)
            *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = fn_800F47C8(-1, 0x40007, 0x5c, 1,
            0.0f, 255, 0.0f, -2060.0f, 15086.0f, 0x1000202, 0);
        *(void **)(event + 0xf0) = actor;
        if (actor) {
            *(unsigned int *)(actor + 0x804) |= 0x40000000u;
            *(float *)(actor + 0x1b0) = 3.1415927f;
            *(float *)(actor + 0x198) = 3.1415927f;
            *(float *)(actor + 0x74) = 3.1415927f;
        }
        fn_800F47C8(-1, 0x40007, 0x5c, 2,
            0.0f, 255, 0.0f, -2450.0f, 16815.0f, 0x1000202, 0);
        event[0x91] = 0;
        event[0x90]++;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x124) & 0x40)
        fn_8019CF9C(event);
}

void fn_801620A8(unsigned char *event)
{
    extern void *fn_8009F844(int kind);
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int id, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018A744(void *event, int flag);
    extern const float lbl_8020A354[], lbl_8020A358[], lbl_8020A35C[];
    extern const float lbl_8020A360[], lbl_8020A364[], lbl_8020A368[];
    void *actor = fn_8009F844(0x45);

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x40000000u) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x45, 3, 6);
            fn_800A0094(0x11c, 6);
            fn_800A0094(0x11f, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020A354[0], lbl_8020A358[0], lbl_8020A35C[0],
                        lbl_8020A360[0], lbl_8020A364[0], lbl_8020A368[0]);
            fn_80129E1C(actor, 2, 5);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        if (++*(short *)(event + 0x9c) > 120) {
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x40000000u;
            event[0x91]++;
        }
        break;
    case 2:
        fn_8018A744(event, 0);
        event[0x91] = 0;
        event[0x90]++;
        break;
    }
}

void fn_80162208(unsigned char *event)
{
    struct Context { unsigned char pad[0xa90]; unsigned int flags[0]; };
    extern unsigned char *lbl_803381B0;
    extern void fn_8012A688(int *handle, int sound, void *actor, int mode, int flags);
    extern void fn_800FE8C0(void *actor, int state, int action);
    unsigned char *first = *(unsigned char **)(event + 0xdc);
    unsigned char *second = *(unsigned char **)(event + 0xe0);

    if (((struct Context *)lbl_803381B0)->flags[0] & 0x8000) {
        if ((((struct Context *)lbl_803381B0)->flags[*(short *)(event + 0x1a0) >> 5] &
             (0x80000000u >> (*(short *)(event + 0x1a0) & 31))) &&
            (((struct Context *)lbl_803381B0)->flags[*(short *)(event + 0x1a2) >> 5] &
             (0x80000000u >> (*(short *)(event + 0x1a2) & 31))) &&
            (((struct Context *)lbl_803381B0)->flags[*(short *)(event + 0x1a4) >> 5] &
             (0x80000000u >> (*(short *)(event + 0x1a4) & 31)))) {
            fn_800FE8C0(event, 5, 0);
            return;
        }
        if (((struct Context *)lbl_803381B0)->flags[0] & 0x4000) {
            ((struct Context *)lbl_803381B0)->flags[0] &= ~0x4000u;
            fn_800FE8C0(event, 6, 0);
            return;
        }
        {
            unsigned char *sound_actor = *(unsigned char **)(event + 0xe4);
            fn_8012A688((int *)(sound_actor + 0x848), 0, sound_actor, 5, 0);
            fn_8012A688((int *)(sound_actor + 0x84c), 1, sound_actor, 5, 0);
        }
    }
    if ((*(unsigned int *)(first + 0xa14) & 0x20000000u) ||
        (*(unsigned int *)(second + 0xa14) & 0x20000000u)) {
        fn_800FE8C0(event, 4, 0);
    } else if (!(((struct Context *)lbl_803381B0)->flags[0] & 0x8000) &&
               (*(unsigned int *)(first + 0xa14) & 0x40000000u) &&
               (*(unsigned int *)(second + 0xa14) & 0x40000000u)) {
        fn_800FE8C0(event, 3, 0);
    }
}

void fn_80162378(unsigned char *event)
{
    struct Vector { float x, y, z; };
    struct Event { unsigned char pad[0xd8]; unsigned char *work[0]; };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8019D768(float *, float *);
    extern void fn_8018A744(void *, int);
    extern void fn_801636C0(unsigned char *);
    extern int fn_8019D630(void);
    extern const float lbl_8020A36C[], lbl_8020A370[], lbl_8020A374[];
    extern const float lbl_8020A378[], lbl_8020A37C[], lbl_8020A380[];
    extern const float lbl_8020A384[], lbl_8020A388[], lbl_8020A38C[], lbl_8020A390[];
    extern const float lbl_8020A394[], lbl_8020A398[], lbl_8020A39C[];
    extern const float lbl_8020A3A0[], lbl_8020A3A4[], lbl_8020A3A8[], lbl_8020A3AC[];
    extern const float lbl_8020A3B0[], lbl_8020A3B4[], lbl_8020A3B8[];
    extern const float lbl_8020A3BC[], lbl_8020A3C0[], lbl_8020A3C4[], lbl_8020A3C8[];
    unsigned char *first = *(unsigned char **)(event + 0xdc);
    unsigned char *second = *(unsigned char **)(event + 0xe0);
    unsigned char *player = lbl_802C6280;

    switch (event[0x91]) {
    case 0:
        fn_800FE8C0(first, 1, 3);
        fn_800FE8C0(second, 1, 3);
        fn_80129E1C(first, 5, 5);
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x9f, 3, 6);
        fn_8009FEC0(0xce, 4, 6);
        fn_8009FEC0(0x5c, 4, 6);
        fn_800A0094(0x11c, 6);
        fn_800A0094(0x11f, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A36C[0], lbl_8020A370[0], lbl_8020A374[0],
                    lbl_8020A378[0], lbl_8020A37C[0], lbl_8020A380[0]);
        *(float *)(event + 0xa4) = lbl_8020A384[0];
        event[0x91]++;
        break;
    case 1: {
        struct Vector position = *(struct Vector *)(player + 0x19c);
        struct Vector projected;
        unsigned char *camera = lbl_80338248;
        unsigned char *context;
        position.y += lbl_8020A388[0];
        *(unsigned int *)camera |= 1;
        projected = position;
        fn_8019D768(&projected.x, (float *)(camera + 4));
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa98) |= 0x100;
        *(float *)(event + 0xa4) += lbl_8020A38C[0];
        if (*(float *)(event + 0xa4) >= lbl_8020A390[0]) {
            *(unsigned int *)lbl_80338248 &= ~1u;
            *(unsigned int *)(context + 0xa98) &= ~0x100u;
            if (!(*(unsigned int *)(context + 0xa90) & 0x8000)) {
                event[0x91]++;
            } else {
                fn_8018A744(event, 0);
                fn_800FE8C0(event, 2, 0);
            }
        }
        break;
    }
    case 2: {
        unsigned char *actor;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A394[0], lbl_8020A398[0], lbl_8020A39C[0],
                    lbl_8020A3A0[0], lbl_8020A3A4[0], lbl_8020A3A8[0]);
        actor = *(unsigned char **)(event + 0xe4);
        *(unsigned int *)(actor + 0x804) &= ~0x40000000u;
        actor = *(unsigned char **)(event + 0xe8);
        *(unsigned int *)(actor + 0x804) &= ~0x40000000u;
        actor = *(unsigned char **)(event + 0xec);
        *(unsigned int *)(actor + 0x804) &= ~0x40000000u;
        actor = *(unsigned char **)(event + 0xf0);
        *(unsigned int *)(actor + 0x804) &= ~0x40000000u;
        fn_80129E1C(actor, 2, 5);
        *(float *)(event + 0xa4) = lbl_8020A384[0];
        event[0x91]++;
        break;
    }
    case 3: {
        unsigned int random;
        unsigned char *actor;
        unsigned char *context;
        *(float *)(event + 0xa4) += lbl_8020A38C[0];
        if (*(float *)(event + 0xa4) > lbl_8020A3AC[0]) {
            fn_801636C0(event);
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x8000;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020A3B0[0], lbl_8020A3B4[0], lbl_8020A3B8[0],
                        lbl_8020A3BC[0], lbl_8020A3C0[0], lbl_8020A3C4[0]);
            *(short *)(event + 0x1a0) = fn_8019D630() & 3;
            *(short *)(event + 0x1a2) = (fn_8019D630() & 3) | 4;
            random = (unsigned int)fn_8019D630();
            context = lbl_803381B0;
            *(short *)(event + 0x1a4) = (unsigned char)(random % 6) + 8;
            actor = ((struct Event *)event)->work[*(short *)(event + 0x1a0) + 16];
            *(unsigned int *)(actor + 0xa14) |= 0x40000000u;
            actor = ((struct Event *)event)->work[*(short *)(event + 0x1a2) + 16];
            *(unsigned int *)(actor + 0xa14) |= 0x40000000u;
            actor = ((struct Event *)event)->work[*(short *)(event + 0x1a4) + 16];
            *(unsigned int *)(actor + 0xa14) |= 0x40000000u;
            *(unsigned int *)(context + 0xa90) |= 0x2000;
            *(float *)(event + 0xa4) = lbl_8020A384[0];
            event[0x91]++;
        }
        break;
    }
    case 4:
        *(float *)(event + 0xa4) += lbl_8020A38C[0];
        if (*(float *)(event + 0xa4) > lbl_8020A3C8[0]) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) &= ~0x2000u;
            fn_8018A744(event, 0);
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

void fn_801627F8(unsigned char *event)
{
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int id, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_801636C0(unsigned char *event);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020A3CC[], lbl_8020A3D0[], lbl_8020A3D4[];
    extern const float lbl_8020A3D8[], lbl_8020A3DC[], lbl_8020A3E0[];
    extern const float lbl_8020A3E4[], lbl_8020A3E8[], lbl_8020A3EC[];
    extern const float lbl_8020A3F0[], lbl_8020A3F4[], lbl_8020A3F8[];
    extern const float lbl_8020A3FC[], lbl_8020A400[], lbl_8020A404[];
    unsigned char *first = *(unsigned char **)(event + 0xdc);
    unsigned char *second = *(unsigned char **)(event + 0xe0);

    switch (event[0x91]) {
    case 0:
        fn_800FE8C0(first, 1, 2);
        fn_800FE8C0(second, 1, 2);
        fn_80129E1C(first, 4, 5);
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x9f, 3, 6);
        fn_8009FEC0(0xce, 4, 6);
        fn_8009FEC0(0x5c, 4, 6);
        fn_800A0094(0x11c, 6);
        fn_800A0094(0x11f, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A3CC[0], lbl_8020A3D0[0], lbl_8020A3D4[0],
                    lbl_8020A3D8[0], lbl_8020A3DC[0], lbl_8020A3E0[0]);
        *(float *)(event + 0xa4) = lbl_8020A3E4[0];
        event[0x91]++;
        break;
    case 1:
        *(float *)(event + 0xa4) += lbl_8020A3E8[0];
        if (*(float *)(event + 0xa4) >= lbl_8020A3EC[0]) {
            if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x8000) {
                event[0x91]++;
            } else {
                fn_8018A744(event, 0);
                fn_800FE8C0(event, 2, 0);
            }
        }
        break;
    case 2: {
        unsigned char *actor;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A3F0[0], lbl_8020A3F4[0], lbl_8020A3F8[0],
                    lbl_8020A3FC[0], lbl_8020A400[0], lbl_8020A404[0]);
        actor = *(unsigned char **)(event + 0xe4);
        *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = *(unsigned char **)(event + 0xe8);
        *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = *(unsigned char **)(event + 0xec);
        *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        actor = *(unsigned char **)(event + 0xf0);
        *(unsigned int *)(actor + 0x804) |= 0x40000000u;
        fn_80129E1C(actor, 3, 5);
        *(float *)(event + 0xa4) = lbl_8020A3E4[0];
        event[0x91]++;
        break;
    }
    case 3:
        *(float *)(event + 0xa4) += lbl_8020A3E8[0];
        if (*(float *)(event + 0xa4) > lbl_8020A3EC[0]) {
            fn_801636C0(event);
            fn_8018A744(event, 0);
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

void fn_80162A94(unsigned char *event)
{
    struct Vector { float x, y, z; };
    struct Positions { struct Vector v[4]; };
    extern const struct Positions lbl_8020A408[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8019D768(float *, float *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_801636C0(unsigned char *);
    extern void fn_801A8898(int);
    extern void *fn_8009F8A4(int, int);
    extern void fn_8008626C(void *);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern void fn_80003480(void), fn_80003FEC(void);
    extern void fn_800D75D4(int);
    extern void fn_8018A744(void *, int), fn_8019CF9C(void *);
    extern const float lbl_8020A438[], lbl_8020A43C[], lbl_8020A440[], lbl_8020A444[], lbl_8020A448[], lbl_8020A44C[];
    extern const float lbl_8020A450[], lbl_8020A454[], lbl_8020A458[], lbl_8020A45C[];
    extern const float lbl_8020A460[], lbl_8020A464[], lbl_8020A468[], lbl_8020A46C[], lbl_8020A470[];
    extern const float lbl_8020A474[], lbl_8020A478[], lbl_8020A490[], lbl_8020A494[];
    unsigned char *player = lbl_802C6280;
    struct Positions positions = lbl_8020A408[0];
    unsigned char *actor;
    short i;

    switch (event[0x91]) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x5d, 3, 4);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x5c, 4, 6);
        fn_800A0094(0x11c, 6);
        fn_800A0094(0x11f, 6);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020A438[0], lbl_8020A43C[0], lbl_8020A440[0],
                    lbl_8020A444[0], lbl_8020A448[0], lbl_8020A44C[0]);
        *(float *)(event + 0xa4) = lbl_8020A450[0];
        event[0x91]++;
        break;
    case 1: {
        struct Vector position = *(struct Vector *)(player + 0x19c);
        struct Vector projected;
        unsigned char *camera;
        unsigned char *context;
        position.y += lbl_8020A454[0];
        camera = lbl_80338248;
        *(unsigned int *)camera |= 1;
        projected = position;
        fn_8019D768(&projected.x, (float *)(camera + 4));
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xa98) |= 0x100;
        *(float *)(event + 0xa4) += lbl_8020A458[0];
        if (*(float *)(event + 0xa4) >= lbl_8020A45C[0]) {
            *(unsigned int *)lbl_80338248 &= ~1u;
            *(unsigned int *)(context + 0xa98) &= ~0x100u;
            *(short *)(event + 0x9c) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
            event[0x91]++;
        }
        break;
    }
    case 2:
        if (fn_800E2A20(*(short *)(event + 0x9c))) {
            unsigned char *flag_actor;
            fn_800E2A5C(*(short *)(event + 0x9c));
            fn_800E28FC(0x14000000, 255, 0, 30, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020A438[0], lbl_8020A460[0], lbl_8020A464[0],
                        lbl_8020A468[0], lbl_8020A46C[0], lbl_8020A470[0]);
            flag_actor = *(unsigned char **)(event + 0xe4);
            *(unsigned int *)(flag_actor + 0x804) |= 0x40000000u;
            flag_actor = *(unsigned char **)(event + 0xe8);
            *(unsigned int *)(flag_actor + 0x804) |= 0x40000000u;
            flag_actor = *(unsigned char **)(event + 0xec);
            *(unsigned int *)(flag_actor + 0x804) |= 0x40000000u;
            flag_actor = *(unsigned char **)(event + 0xf0);
            *(unsigned int *)(flag_actor + 0x804) |= 0x40000000u;
            fn_801636C0(event);
            fn_801A8898(4);
            *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x80000;
            for (i = 0; i < 4; i++) {
                actor = fn_8009F8A4(0x5d, i);
                if (actor != 0) {
                    *(struct Vector *)(actor + 0x184) = positions.v[i];
                    fn_8008626C(actor);
                }
            }
            fn_80129D10(1, 13);
            *(short *)(event + 0x9c) = 0;
            *(float *)(event + 0xa4) = lbl_8020A474[0];
            event[0x91]++;
        }
        break;
    case 3: {
        actor = fn_8009F8A4(0x5d, 0);
        *(float *)(actor + 0x18c) -= *(float *)(event + 0xa4);
        if (*(short *)(event + 0x9c) > 60) {
            unsigned int divisor;
            *(float *)(event + 0xa4) -= lbl_8020A478[0];
            if (*(float *)(event + 0xa4) < lbl_8020A450[0])
                *(float *)(event + 0xa4) = lbl_8020A450[0];
            divisor = (unsigned int)*(float *)(event + 0xa4) >> 1;
            if (divisor == 0)
                divisor = 1;
            if (*(float *)(event + 0xa4) > lbl_8020A450[0])
                *(float *)(actor + 0x194) = (float)((unsigned int)fn_8019D630() % divisor) * lbl_8020A490[0] / lbl_8020A494[0];
        }
        if (++*(short *)(event + 0x9c) > 240) {
            *(short *)(event + 0x9c) = fn_800E28FC(0x04000000, 0, 255, 30, 0);
            event[0x91]++;
        }
        break;
    }
    case 4:
        if (fn_800E2A20(*(short *)(event + 0x9c))) {
            fn_800E2A5C(*(short *)(event + 0x9c));
            fn_800E28FC(0x14000000, 255, 0, 30, 0);
            *(unsigned int *)(lbl_803381B0 + 0xa70) &= ~0x80000u;
            fn_800050EC(0, 2, 0);
            fn_80003480();
            fn_80003FEC();
            event[0x91]++;
        }
        break;
    case 5:
        fn_800D75D4(13);
        *(unsigned int *)(lbl_803381B0 + 0x124) |= 0x40;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80163018(unsigned char *event)
{
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800A0094(int id, unsigned int mask);
    extern void fn_800FE8C0(void *actor, int state, int action);

    switch (event[0x91]) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x5c, 4, 6);
        fn_800A0094(0x11c, 6);
        fn_800A0094(0x11f, 6);
        *(float *)(event + 0xa4) = 0.0f;
        event[0x91]++;
        break;
    case 1:
        *(float *)(event + 0xa4) += 1.0f;
        if (*(float *)(event + 0xa4) >= 60.0f) {
            fn_800FE8C0(event, 4, 0);
        }
        break;
    }
}

void fn_801630F0(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A220(int, int, int, float, float, float);

    if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u) == 0 &&
        *(int *)(lbl_803381B0 + 0xab0) < 0) {
        fn_8018A220(3, 1, 1, 0.0f, 738.0f, 4000.0f);
    }
}

void fn_80163150(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800E99CC(void *, void *, int);
    extern int fn_80005378(int, int, float);
    extern int fn_80129D10(int, int);
    extern int fn_80129E1C(void *, int, int);
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;
    unsigned char *gate = *(unsigned char **)(event + 0xd8);
    unsigned char *other = *(unsigned char **)(event + 0xdc);
    unsigned char *platform = *(unsigned char **)(event + 0xe0);
    unsigned char *effect;
    int contact;
    float t, target;

    switch (event[0x91]) {
    case 0:
        gate = fn_800F47C8(-1, 0x40007, 0xd3, 0, 0.0f, 255,
            100.0f, -955.0f, 9790.0f, 0x1000202, 0);
        *(void **)(event + 0xd8) = gate;
        if (gate) {
            *(float *)(gate + 0x188) -= 450.0f;
            *(float *)(gate + 0x6c) = 3.1415927f;
        }
        effect = fn_800F47C8(-1, 0x40007, 0x94, 0, 0.0f, 255,
            100.0f, -955.0f, 9790.0f, 0x1000202, 0);
        if (effect)
            *(float *)(effect + 0x190) = 3.1415927f;
        gate = fn_800F47C8(-1, 0x40007, 0xd3, 0, 0.0f, 255,
            100.0f, -955.0f, 9510.0f, 0x1000202, 0);
        *(void **)(event + 0xd8) = gate;
        if (gate) {
            *(float *)(gate + 0xa4) = *(float *)(gate + 0x188);
            *(float *)(gate + 0x6c) = 3.1415927f;
        }
        effect = fn_800F47C8(-1, 0x40007, 0x94, 0, 0.0f, 255,
            100.0f, -955.0f, 9510.0f, 0x1000202, 0);
        if (effect)
            *(float *)(effect + 0x190) = 3.1415927f;
        other = fn_8009F3C4(-1, 0x6b707, 0x8a, 0, 0.0f, 255,
            0.0f, -850.0f, 9228.0f, 0x202, 255, 0);
        *(void **)(event + 0xdc) = other;
        *(unsigned int *)(other + 0x8c) &= ~0x1000u;
        platform = fn_8009F3C4(-1, 0x6b707, 0xb8, 0, 0.0f, 255,
            0.0f, -720.0f, 9320.0f, 0x202, 255, 0);
        *(void **)(event + 0xe0) = platform;
        if (platform)
            *(float *)(platform + 0x190) = 3.1415927f;
        *(short *)(event + 0x9c) = 0;
        event[0x91]++;
        break;
    case 1:
        if (*(float *)(other + 0x188) <= -1000.0f) {
            *(float *)(other + 0x18c) = *(float *)(other + 0x9ec) = 9150.0f;
            *(float *)(other + 0x9e0) = 0.0f;
        }
        if (*(float *)(other + 0x188) > -1000.0f &&
            *(float *)(other + 0x188) < -900.0f) {
            t = (*(float *)(other + 0x188) - -900.0f) / -100.0f;
            *(float *)(other + 0x9ec) = t * -78.0f + 9228.0f;
            *(float *)(other + 0x9e0) = t * -100.0f + 100.0f;
        }
        if (*(float *)(other + 0x188) >= -900.0f) {
            *(float *)(other + 0x9ec) = 9228.0f;
            *(float *)(other + 0x9e0) = 100.0f;
        }
        contact = 0;
        if ((*(unsigned int *)(other + 0x174) & 0x200000) &&
            fn_800E99CC(*(void **)(platform + 0x304), other, 1)) contact = 1;
        if ((*(unsigned int *)(player + 0x174) & 0x200000) &&
            fn_800E99CC(*(void **)(platform + 0x304), player, 1)) contact = 1;
        if (contact)
            *(float *)(platform + 0x188) += delta * 0.4f;
        else
            *(float *)(platform + 0x188) -= delta * 0.4f;
        if (*(float *)(platform + 0x188) > -710.0f) {
            unsigned char *context = lbl_803381B0;
            *(float *)(platform + 0x188) = -710.0f;
            if (!(*(unsigned int *)(context + 0xa90) & 0x1000)) {
                fn_80005378(2, 10, 10.0f);
                fn_80129D10(1, 5);
            }
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x1000;
        } else
            *(unsigned int *)(lbl_803381B0 + 0xa90) &= ~0x1000u;
        if (*(float *)(platform + 0x188) < -720.0f)
            *(float *)(platform + 0x188) = -720.0f;
        if (*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x1000) {
            target = *(float *)(gate + 0xa4) - 450.0f;
            if (*(float *)(gate + 0x188) != target) {
                *(float *)(gate + 0x188) -= delta * 10.0f;
                if (*(float *)(gate + 0x188) <= target) {
                    *(float *)(gate + 0x188) = target;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(gate, 2, 5);
                }
            }
            if (*(short *)(event + 0x9c) != 1)
                fn_80129E1C(gate, 0, 5);
            *(short *)(event + 0x9c) = 1;
        } else {
            float current = *(float *)(gate + 0x188);
            target = *(float *)(gate + 0xa4);
            if (current != target) {
                *(float *)(gate + 0x188) = current + delta * 30.0f;
                if (*(float *)(gate + 0x188) >= target) {
                    *(float *)(gate + 0x188) = target;
                    fn_80005378(2, 20, 20.0f);
                    fn_80129E1C(gate, 2, 5);
                }
            }
            if (*(short *)(event + 0x9c) != 0)
                fn_80129E1C(gate, 0, 5);
            *(short *)(event + 0x9c) = 0;
        }
        break;
    }
}

void fn_801636C0(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    struct Context { unsigned char pad[0xa90]; unsigned int flags[4]; };
    struct Event { unsigned char pad[0xd8]; unsigned char *work[32]; };
    struct Context *context = (struct Context *)lbl_803381B0;
    struct Event *record = (struct Event *)event;
    short i;

    context->flags[0] &= ~0xe000u;
    for (i = 0; i < 14; i++) {
        context->flags[i >> 5] &= ~(0x80000000u >> (i & 31));
        *(unsigned int *)(record->work[i + 16] + 0xa14) &= ~0x40000000u;
    }
}

void fn_80163728(unsigned char *event)
{
    extern void (*lbl_802441AC[])(unsigned char *event);
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *event);

    lbl_802441AC[event[0x90]](event);
    if (*(unsigned int *)(lbl_803381B0 + 0x128) & 0x8000u) {
        fn_8019CF9C(event);
    }
}

void fn_80163784(unsigned char *event)
{
    struct Context {
        unsigned char pad0[0x128];
        unsigned int input;
        unsigned char pad12c[0x144 - 0x12c];
        int flags;
        unsigned char pad148[0x57c - 0x148];
        unsigned char selection;
    };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020A508[], lbl_8020A50C[], lbl_8020A510[];
    extern const float lbl_8020A514[], lbl_8020A518[], lbl_8020A51C[], lbl_8020A520[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *actor, int state, int action);

    struct Context *context = (struct Context *)lbl_803381B0;

    if (context->input & 0x8000u) {
        context->selection = 0;
        context->flags |= 0x80000000u;
    }
    context = (struct Context *)lbl_803381B0;
    if (context->input & 1) {
        context->selection = 1;
        context->flags |= 0x40000000u;
    }
    if (*(int *)(lbl_803381B0 + 0x144) >= 0) {
        if (*(void **)(event + 0xd8) == 0)
            *(void **)(event + 0xd8) = fn_800F47C8(-1, 0x40007, 0xd3, 0, lbl_8020A508[0], 255,
                lbl_8020A508[0], lbl_8020A50C[0], lbl_8020A510[0], 0x4202, 0);
        if (*(void **)(event + 0xe0) == 0)
            *(void **)(event + 0xe0) = fn_800F47C8(-1, 0x40007, 0xd3, 0, lbl_8020A508[0], 255,
                lbl_8020A514[0], lbl_8020A50C[0], lbl_8020A510[0], 0x202, 0);
        if (*(void **)(event + 0xdc) == 0)
            *(void **)(event + 0xdc) = fn_8009F3C4(-1, 0x6b707, 0xb, 1, lbl_8020A508[0], 255,
                lbl_8020A508[0], lbl_8020A518[0], lbl_8020A51C[0], 0x2202, 255, 0);
        if (*(void **)(event + 0xd8) && *(void **)(event + 0xe0) && *(void **)(event + 0xdc)) {
            fn_800FE8C0(*(void **)(event + 0xdc), 1, 13);
            event[0x90] = 1;
        }
    } else {
        if (*(void **)(event + 0xd8) == 0)
            *(void **)(event + 0xd8) = fn_800F47C8(-1, 0x40007, 0xd3, 0, lbl_8020A508[0], 255,
                lbl_8020A508[0], lbl_8020A520[0], lbl_8020A510[0], 0x4202, 0);
    }
}

void fn_80163988(void *event)
{
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    extern unsigned char *lbl_803381B0;

    fn_8018A744(event, 0);
    *(unsigned int *)(lbl_803381B0 + 0x128) |= 0x8000u;
    fn_8019CF9C(event);
}

void fn_801639D0(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020A524[], lbl_8020A528[], lbl_8020A52C[];
    extern const float lbl_8020A530[], lbl_8020A534[], lbl_8020A538[];
    extern const float lbl_8020A53C[], lbl_8020A540[], lbl_8020A544[];
    extern const float lbl_8020A548[], lbl_8020A54C[], lbl_8020A550[], lbl_8020A554[];
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xe0);

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(first + 0x790) & 0x40000u) {
            fn_8018A344(3, 0);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020A524[0], lbl_8020A528[0], lbl_8020A52C[0],
                        lbl_8020A530[0], lbl_8020A534[0], lbl_8020A538[0]);
            fn_8009FEC0(0xd3, 4, 6);
            fn_8009FEC0(0xaf, 3, 6);
            fn_8009FEC0(0x75, 3, 6);
            *(struct Vector *)(event + 0xb4) = *(struct Vector *)(first + 0x60);
            *(float *)(event + 0xb8) += lbl_8020A53C[0];
            *(float *)(event + 0xa4) = lbl_8020A540[0];
            fn_80005378(2, 60, lbl_8020A544[0]);
            fn_80129E1C(first, 0, 0);
            event[0x91]++;
        }
        break;
    case 1:
        *(float *)(first + 0x188) += *(float *)(event + 0xa4);
        *(float *)(second + 0x188) += *(float *)(event + 0xa4);
        if (*(float *)(first + 0x188) >= *(float *)(event + 0xb8)) {
            fn_80129E1C(first, 1, 0);
            fn_80005378(2, 15, lbl_8020A548[0]);
            *(float *)(event + 0xa8) = lbl_8020A54C[0];
            event[0x91]++;
        }
        break;
    case 2:
        *(float *)(event + 0xa8) -= lbl_8020A550[0];
        if (*(float *)(event + 0xa8) < lbl_8020A554[0])
            fn_800FE8C0(event, 2, 0);
        break;
    }
}

void fn_80163BE0(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80244894[];
    extern unsigned char lbl_80244814[];

    fn_8018D1FC(event, 16, lbl_80244894, lbl_80244814, 0);
}

void fn_80163C18(void *event) {
    extern unsigned char lbl_8024495C[];
    extern unsigned char lbl_80244954[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    fn_8018D1FC(event, 1, lbl_8024495C, lbl_80244954, 1);
}

void fn_80163C50(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern const struct Vector lbl_8020A558[], lbl_8020A564[];
    extern unsigned char *lbl_803381B0;
    extern void fn_80164230(void *, float, float, float);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129D10(int, int);
    extern void fn_80003568(void);
    struct Vector first = lbl_8020A558[0];
    struct Vector second = lbl_8020A564[0];
    struct Vector position;
    int done = 0;

    switch (event[0x90]) {
    case 0:
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1) {
            position = first;
            fn_80164230(&position, 60.0f, -11100.0f, 2800.0f);
            position = second;
            fn_80164230(&position, 60.0f, -10800.0f, 3295.0f);
            position = first;
            fn_80164230(&position, 60.0f, -10500.0f, 2800.0f);
            position = second;
            fn_80164230(&position, 60.0f, -10200.0f, 3295.0f);
        }
        position = first;
        fn_80164230(&position, 0.0f, -4770.0f, 1500.0f);
        position = second;
        fn_80164230(&position, 0.0f, -4130.0f, 2330.0f);
        position = first;
        fn_80164230(&position, 0.0f, -3800.0f, 1705.0f);
        position = second;
        fn_80164230(&position, 0.0f, -3400.0f, 2324.0f);
        position = second;
        fn_80164230(&position, 0.0f, -3100.0f, 2324.0f);
        position = first;
        fn_80164230(&position, 0.0f, -2810.0f, 1704.0f);
        position = second;
        fn_80164230(&position, 0.0f, -2570.0f, 2324.0f);
        position = first;
        fn_80164230(&position, 0.0f, -2190.0f, 1520.0f);
        position = first;
        fn_80164230(&position, 0.0f, -1870.0f, 1700.0f);
        position = first;
        fn_80164230(&position, 0.0f, -1500.0f, 1510.0f);
        position = second;
        fn_80164230(&position, 0.0f, -1311.0f, 2600.0f);
        position = first;
        fn_80164230(&position, 0.0f, -790.0f, 1500.0f);
        position = second;
        fn_80164230(&position, 0.0f, -616.0f, 2325.0f);
        position = first;
        fn_80164230(&position, 0.0f, -278.0f, 1700.0f);
        event[0x90]++;
        break;
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08004000u)) {
            if (!fn_8012A0C4(1, 10))
                fn_80129D10(1, 10);
            if (!fn_8012A0C4(1, 11))
                fn_80129D10(1, 11);
        }
        {
            unsigned char *context = lbl_803381B0;
            if (*(signed char *)(context + 0xf1) > 1 &&
                (*(unsigned int *)(context + 0xab0) & 0x02000000u)) {
                *(float *)(context + 0x1ba8) = 100.0f;
                *(float *)(context + 0x1bc8) = 100.0f;
                done = 1;
            }
        }
        {
            unsigned char *context = lbl_803381B0;
            if (*(unsigned int *)(context + 0xab0) & 0x08000000u) {
                *(float *)(context + 0x1ba8) = 125.0f;
                *(float *)(context + 0x1bc8) = 150.0f;
                done = 1;
            }
        }
        if (!done)
            fn_80003568();
        break;
    }
}

void fn_80164160(unsigned char *event)
{
    extern int fn_80190A04(void *actor, int, int, int, int);

    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        event[0x91] = 2;
        break;
    case 1:
        fn_80190A04(event, 4, 0, 255, 0);
        break;
    }
}

void fn_801641C0(void *event)
{
    extern unsigned char lbl_80244C14[];
    extern unsigned char lbl_80244BFC[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 3, lbl_80244C14, lbl_80244BFC, 0);
}

void fn_801641F8(void *event) {
    extern unsigned char lbl_80244C40[];
    extern unsigned char lbl_80244C38[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    fn_8018D1FC(event, 1, lbl_80244C40, lbl_80244C38, 1);
}

void fn_80164230(void *vector, float x, float y, float z)
{
    struct Vector { float x, y, z; };
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern float lbl_8020A5FC[];
    unsigned char *actor = fn_8009F3C4(-1, 0x10140047, 0x86, 1, lbl_8020A5FC[0], 11,
                                     x, y, z, 0x202, 255, 0);
    if (actor != 0) {
        *(struct Vector *)(actor + 0x6c) = *(struct Vector *)vector;
        *(struct Vector *)(actor + 0x1a8) = *(struct Vector *)(actor + 0x6c);
        *(struct Vector *)(actor + 0x190) = *(struct Vector *)(actor + 0x1a8);
    }
}

extern void (*lbl_80244C4C[])(void *event);

void fn_801642E8(unsigned char *event)
{
    lbl_80244C4C[event[0x90]](event);
}

void fn_80164320(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(unsigned short sound);
    extern void fn_800D75D4(int group);
    extern void fn_8009F65C(int flag);
    extern void fn_8018A344(int, int);

    if (*(int *)(lbl_803381B0 + 0xab0) < 0) {
        fn_8012A478();
        if (fn_8012A4B0()) {
            fn_8012A368(14);
            fn_800D75D4(13);
            *(unsigned int *)(lbl_803381B0 + 0xa8c) |= 0x01000000u;
            fn_8009F65C(0);
            fn_8018A344(1, 0);
            event[0x90] = 1;
        }
    }
}

extern void fn_8019CF9C(void *event);

void fn_801643A4(void *event) {
    fn_8019CF9C(event);
}

void fn_801643C4(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char lbl_8020A600[];
    extern const struct Vector lbl_8020A60C[];
    extern const struct Vector lbl_8020A618[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_801649FC(unsigned char *);
    extern float fn_800E9F74(float, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_8019CAC0(void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8009E47C(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020A624[], lbl_8020A628[], lbl_8020A62C[];
    extern const float lbl_8020A630[], lbl_8020A634[], lbl_8020A638[];
    extern const float lbl_8020A63C[], lbl_8020A640[], lbl_8020A644[], lbl_8020A648[];
    extern const float lbl_8020A64C[], lbl_8020A650[], lbl_8020A654[];
    extern const float lbl_8020A658[], lbl_8020A65C[], lbl_8020A660[];
    extern const float lbl_8020A664[], lbl_8020A668[], lbl_8020A66C[];
    extern const float lbl_8020A670[], lbl_8020A674[], lbl_8020A678[], lbl_8020A67C[];
    extern const float lbl_8020A680[], lbl_8020A684[], lbl_8020A688[], lbl_8020A68C[];
    extern const float lbl_8020A690[], lbl_8020A694[];
    struct Vector rotation = *(struct Vector *)lbl_8020A600;
    struct Vector position;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    struct Vector start = lbl_8020A60C[0];
    struct Vector end = lbl_8020A618[0];
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    unsigned char *player = lbl_802C6280;

    switch (event[0x91]) {
    case 0: {
        int handle = fn_800E28FC(0x04000000, 0, 255, 20, 0);
        unsigned char *context = lbl_803381B0;
        *(int *)(event + 0x198) = handle;
        *(unsigned int *)(context + 0xa80) |= 0x02000000u;
        event[0x91]++;
        break;
    }
    case 1:
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020A624[0], lbl_8020A628[0], lbl_8020A62C[0],
                        lbl_8020A630[0], lbl_8020A634[0], lbl_8020A638[0]);
            actor = fn_8009F3C4(-1, 0x6b747, 0x79, 0, 0.0f, 255,
                               lbl_8020A640[0], lbl_8020A644[0], lbl_8020A648[0], 0x202, 255, 0);
            if (actor != 0) {
                *(struct Vector *)(actor + 0x190) = rotation;
                *(unsigned int *)(actor + 0x8c) |= 0x00800000u;
                *(void **)(event + 0xd8) = actor;
                *(struct Vector *)(actor + 0x7ac) = *(struct Vector *)(actor + 0x184);
            }
            fn_800F47C8(-1, 0x47, 0x6b, 0, 0.0f, 255,
                        0.0f, 0.0f, lbl_8020A64C[0], 0x202, 0);
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_8009FEC0(0x79, 3, 6);
            fn_8009FEC0(0x6b, 4, 6);
            *(float *)(event + 0xa4) = lbl_8020A650[0];
            event[0x91]++;
        }
        break;
    case 2:
        *(float *)(event + 0xa4) -= lbl_8020A654[0];
        if (*(float *)(event + 0xa4) < 0.0f) {
            unsigned char *context;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020A658[0], lbl_8020A65C[0], lbl_8020A660[0],
                        lbl_8020A664[0], lbl_8020A668[0], lbl_8020A66C[0]);
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xa78) |= 0x08000000u;
            *(float *)(context + 0x1bfc) = lbl_8020A670[0];
            *(float *)(context + 0x1c00) = lbl_8020A670[0];
            event[0x91]++;
        }
        break;
    case 3:
        *(float *)(event + 0xa8) += lbl_8020A654[0];
        if (*(float *)(event + 0xa8) > lbl_8020A674[0]) {
            *(float *)(event + 0xa8) = lbl_8020A674[0];
            event[0x91]++;
        }
        fn_801649FC(event);
        break;
    case 4:
        *(float *)(actor + 0xb0) = fn_800E9F74(*(float *)(actor + 0xb0) - dt, 2);
        if (*(float *)(actor + 0xb0) <= 0.0f) {
            unsigned char *effect;
            position.x = lbl_8020A678[0];
            position.y = 0.0f;
            position.z = 0.0f;
            fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000u,
                        actor + 0x60, actor + 0x6c, &position, &position, 0, 0);
            effect = fn_800C513C(*(short *)(event + 0x9c) + 0x141, 0, &position);
            if (effect != 0) {
                ++*(short *)(event + 0x9c);
                *(float *)(effect + 0x98) = lbl_8020A67C[0];
                fn_8019CAC0(*(void **)(event + 0x158));
                *(void **)(event + 0x158) = effect;
                *(float *)(actor + 0xb0) = lbl_8020A680[0];
                if (*(short *)(event + 0x9c) > 12) {
                    *(float *)(effect + 0x228) = lbl_8020A680[0];

                    {
                        
                        *(float *)(player + 0xb0) = 0.0f;
                        *(struct Vector *)(player + 0x184) = start;
                        *(struct Vector *)(player + 0x7ac) = start;
                        *(struct Vector *)(player + 0x7c4) = end;
                        *(float *)(player + 0xa8) = 1.0f / lbl_8020A684[0];
                        *(float *)(player + 0x9dc) = lbl_8020A688[0];
                        *(unsigned int *)(lbl_803381B0 + 0xa80) &= ~0x02000000u;
                        {
                            unsigned char *call_arg = player;
                            /* Keep the call-local pointer live through argument setup. */
                            asm("" : "+r"(call_arg));
                            fn_800F93A4(call_arg, 6, 0, 0, 0);
                        }
                    }
                    *(float *)(player + 0x194) = 0.0f;
                    *(float *)(player + 0x104) = lbl_8020A68C[0];
                    fn_8018B500(0x9d, 3, 1);
                    {
                    unsigned char *context = lbl_803381B0;
                    *(unsigned int *)(context + 0xa70) |= 0x40;
                    *(float *)(player + 0x104) = 1.0f;
                    *(float *)(context + 0x52478) = lbl_8020A690[0];
                    }
                    event[0x91]++;
                }
            }
        }
        fn_801649FC(event);
        *(float *)(actor + 0x188) = (*(float *)(actor + 0x7b0) = (*(float *)(actor + 0x188) - lbl_8020A680[0]));
        break;
    case 5:
        fn_801649FC(event);
        *(float *)(actor + 0x188) = (*(float *)(actor + 0x7b0) = (*(float *)(actor + 0x188) - lbl_8020A680[0]));
        *(float *)(player + 0x184) += (*(float *)(player + 0x7c4) - *(float *)(player + 0x7ac)) / lbl_8020A684[0] * dt;
        fn_8009E47C(player);
        if (*(float *)(player + 0xb0) >= lbl_8020A654[0]) {
            *(float *)(player + 0x104) = lbl_8020A654[0];
            fn_800FE8C0(player, 1, 15);
            *(unsigned int *)(player + 0x7a8) &= ~1u;
            event[0x91] = 255;
        }
        break;
    case 255:
        *(struct Vector *)(player + 0x184) = *(struct Vector *)(player + 0x1b4);
        if (*(float *)(player + 0x7ec) < 0.0f)
            *(float *)(player + 0x7ec) += dt * lbl_8020A694[0];
        break;
    }
}

void fn_801649FC(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E9F74(float, int);
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_8019BF80(int);
    extern const float lbl_8020A698[], lbl_8020A69C[], lbl_8020A6A0[], lbl_8020A6A4[];
    extern const float lbl_8020A6A8[], lbl_8020A6AC[], lbl_8020A6B0[];
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    float position[3];
    unsigned char *effect;

    *(float *)(event + 0xac) = fn_800E9F74(*(float *)(event + 0xac) - *(float *)(lbl_803381B0 + 0x52484), 2);
    if (*(float *)(event + 0xac) <= lbl_8020A698[0]) {
        position[0] = lbl_8020A69C[0];
        position[1] = fn_8019D704() * lbl_8020A6A0[0] * lbl_8020A6A4[0];
        position[2] = fn_8019D6A4() * lbl_8020A6A0[0];
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000u,
                    actor + 0x60, actor + 0x6c, position, position, 0, 0);
        effect = fn_800C513C(0x126, 1, position);
        if (effect != 0) {
            *(void **)(actor + 0x908) = effect;
            *(float *)(effect + 0x9c) = lbl_8020A6A8[0];
        }
        *(float *)(event + 0xac) = lbl_8020A6AC[0];
        fn_8019BF80(12);
    }
    if (fn_8019D630() & 1)
        *(float *)(actor + 0x184) = fn_8019D704() * (*(float *)(event + 0xa8) / lbl_8020A6B0[0] * lbl_8020A6AC[0]) + *(float *)(actor + 0x7ac);
    if (fn_8019D630() & 1)
        *(float *)(actor + 0x188) = fn_8019D704() * (*(float *)(event + 0xa8) / lbl_8020A6B0[0] * lbl_8020A6AC[0]) + *(float *)(actor + 0x7b0);
    if (fn_8019D630() & 1)
        *(float *)(actor + 0x18c) = fn_8019D704() * (*(float *)(event + 0xa8) / lbl_8020A6B0[0] * lbl_8020A6AC[0]) + *(float *)(actor + 0x7b4);
}

void fn_80164BAC(unsigned char *record) {
    if (record[0x90] == 0) {
        record[0x90]++;
    }
}

void fn_80164BC4(unsigned char *event)
{
    struct Vector { float x, y, z; };
    struct StageCueActor;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern int fn_8012A4FC(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_800D7A54(void *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A1C0(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern int fn_8012A200(int);
    extern void fn_8012A368(int);
    extern void fn_8012A5D0(int, float);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8012A0E4(int, int);
    extern float fn_8019D704(void);
    extern int fn_80005378(int, int, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A548(int, int);
    extern int fn_8012A584(int, int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern const float lbl_8020A6B8[], lbl_8020A6BC[], lbl_8020A6C0[], lbl_8020A6C4[], lbl_8020A6C8[], lbl_8020A6CC[];
    extern const float lbl_8020A6D0[], lbl_8020A6D4[], lbl_8020A6D8[], lbl_8020A6DC[], lbl_8020A6E0[], lbl_8020A6E4[], lbl_8020A6E8[];
    extern const float lbl_8020A6EC[], lbl_8020A6F0[], lbl_8020A6F4[], lbl_8020A6F8[], lbl_8020A6FC[];
    extern const float lbl_8020A700[], lbl_8020A704[], lbl_8020A708[], lbl_8020A70C[], lbl_8020A710[], lbl_8020A714[], lbl_8020A718[];
    extern const float lbl_8020A71C[], lbl_8020A720[], lbl_8020A724[], lbl_8020A728[], lbl_8020A72C[], lbl_8020A730[];
    extern const float lbl_8020A734[], lbl_8020A738[], lbl_8020A73C[], lbl_8020A740[];
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    unsigned char *work = *(unsigned char **)(lbl_803381B0 + 0x18);
    unsigned char *player = lbl_802C6280;

    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x12c) & 0x20000000u) {
            fn_8012A4FC(0, 0);
            fn_8019CF9C(event);
            return;
        }
        *(unsigned int *)(lbl_803381B0 + 0x12c) |= 0x20000000u;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x26, 4, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A6B8[0], lbl_8020A6BC[0], lbl_8020A6C0[0], lbl_8020A6C4[0], lbl_8020A6C8[0], lbl_8020A6CC[0]);
        *(float *)(player + 0x2d4) = lbl_8020A6D0[0];
        *(float *)(player + 0x1b8) = lbl_8020A6D0[0];
        *(float *)(player + 0x188) = lbl_8020A6D0[0];
        *(float *)(work + 0x18) = lbl_8020A6D4[0];
        actor = fn_800F47C8(-1, 0x47, 0x26, 0, lbl_8020A6D8[0], 255, lbl_8020A6DC[0], lbl_8020A6E0[0], lbl_8020A6E4[0], 0x1000202, 0);
        *(void **)(event + 0xd8) = actor;
        if (actor != 0)
            *(struct Vector *)(actor + 0x7ac) = *(struct Vector *)(actor + 0x60);
        event[0x90]++;
    case 1:
        if (fn_800D7A54(event)) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_8012A1C0(0);
            fn_8012A478();
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if (!fn_8012A4B0())
            return;
        if (fn_8012A200(0)) {
            fn_8012A368(24);
            fn_8012A5D0(24, lbl_8020A6E8[0]);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(8));
            fn_8012A0E4(0, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 30) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 4: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020A6B8[0], lbl_8020A6EC[0], lbl_8020A6C0[0], lbl_8020A6F0[0], lbl_8020A6F4[0], lbl_8020A6F8[0]);
        context = lbl_803381B0;
        *(float *)(context + 0x1bfc) = lbl_8020A6FC[0];
        *(float *)(context + 0x1c00) = lbl_8020A6FC[0];
        *(float *)(actor + 0x68) = fn_8019D704() * lbl_8020A700[0] + *(float *)(actor + 0x7b4);
        *(float *)(actor + 0x60) = fn_8019D704() * lbl_8020A700[0] + *(float *)(actor + 0x7ac);
        if ((*(short *)(event + 0x9c))++ > 90) {
            unsigned char *context = lbl_803381B0;
            *(float *)(actor + 0x7ac) = (*(float *)(context + 0x19e8) + lbl_8020A704[0] - *(float *)(actor + 0x60)) / lbl_8020A708[0];
            *(float *)(actor + 0x7b0) = (*(float *)(context + 0x19ec) + lbl_8020A70C[0] - *(float *)(actor + 0x64)) / lbl_8020A708[0];
            *(float *)(actor + 0x7b4) = (*(float *)(context + 0x19f0) - lbl_8020A710[0] - *(float *)(actor + 0x68)) / lbl_8020A708[0];
            fn_80005378(2, 5, lbl_8020A714[0]);
            fn_800F93A4(player, 0x30, 0, 1, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 20;
        }
        break;
    }
    case 20:
        *(float *)(player + 0x188) += lbl_8020A708[0];
        if (*(float *)(player + 0x188) > lbl_8020A710[0]) {
            *(float *)(player + 0x7ec) = lbl_8020A718[0];
            event[0x90]++;
        }
        break;
    case 21:
        if (*(float *)(player + 0x7ec) < lbl_8020A6D8[0]) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020A6B8[0], lbl_8020A71C[0], lbl_8020A6C0[0], lbl_8020A720[0], lbl_8020A724[0], lbl_8020A728[0]);
            fn_800F93A4(player, 0x102, 0, 0, 8);
            *(float *)(event + 0xa4) = *(float *)(player + 0x64);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        *(float *)(player + 0x7ec) += lbl_8020A72C[0];
        break;
    case 22:
        *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x100;
        *(float *)(player + 0x7ec) = lbl_8020A730[0];
        if ((*(short *)(event + 0x9c))++ > 9) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 23:
        *(float *)(player + 0x7ec) = lbl_8020A730[0];
        if (!(*(unsigned int *)(player + 0x174) & 0x20000u)) {
            fn_800F93A4(player, 0x104, 0, 0, 8);
            *(unsigned int *)(player + 0x17c) &= ~0x1000000u;
            *(unsigned int *)(player + 0x17c) |= 0x800000u;
            *(unsigned int *)(player + 0x17c) &= ~0x600000u;
            *(unsigned int *)(player + 0x17c) |= 0x100000u;
            *(unsigned int *)(player + 0x17c) &= ~0x80000u;
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 24:
        *(float *)(player + 0x7ec) = lbl_8020A730[0];
        if (!(*(unsigned int *)(player + 0x174) & 0x20000u)) {
            fn_800F93A4(player, 9, 0, 0, 8);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 25:
        if ((*(short *)(event + 0x9c))++ > 8) {
            fn_800F93A4(player, 0, 0, 0, 8);
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A548(0, 0);
        event[0x90]++;
        break;
    case 101:
        if (!fn_8012A584(0, 0))
            return;
        if (fn_8018AF60(event, 4))
            return;
        actor = *(unsigned char **)(event + 0xd8);
        fn_8019C7CC(actor);
        fn_8012A4FC(0, 0);
        fn_8018AB50(player, 1, lbl_8020A734[0], lbl_8020A738[0], lbl_8020A6D8[0]);
        fn_8018A744(event, 4);
        event[0x90]++;
        break;
    case 102:
        if (!fn_8012A4B0())
            return;
        fn_8019CF9C(event);
        return;
    }
    if ((unsigned int)(event[0x90] - 20) < 80) {
        unsigned char *context = lbl_803381B0;
        *(float *)(actor + 0x74) -= lbl_8020A73C[0];
        *(float *)(actor + 0x60) += *(float *)(actor + 0x7ac);
        *(float *)(actor + 0x64) += *(float *)(actor + 0x7b0);
        *(float *)(actor + 0x68) += *(float *)(actor + 0x7b4);
        *(float *)(context + 0x1bfc) = lbl_8020A740[0];
        *(float *)(context + 0x1c00) = lbl_8020A740[0];
        *(float *)(context + 0x1af4) = *(float *)(player + 0x19c);
        *(float *)(context + 0x1af8) = *(float *)(player + 0x1a0) + lbl_8020A70C[0];
        *(float *)(context + 0x1afc) = *(float *)(player + 0x1a4);
    }
}

void fn_801652F0(unsigned char *event)
{
    extern void fn_8018A220(int, int, int, float, float, float);

    fn_8018A220(4, 1, 0, 0.0f, 0.0f, 0.0f);
}

extern void (*lbl_80244C58[])(unsigned char *event);

void fn_8016532C(unsigned char *event)
{
    lbl_80244C58[event[0x90]](event);
}

void fn_80165364(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80166A88(void *event);
    extern void fn_800FE8C0(void *actor, int state, int action);

    void *object;

    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x02000000u) {
        *(void **)(event + 0xec) = fn_8009F3C4(-1, 0x10940007, 0x36, 0,
            -1.5707963705062866f, 255, 0.0f, 950.0f, 13521.0f,
            0x01000202, 255, 0);
        fn_80166A88(event);
        fn_800FE8C0(event, 5, 0);
    } else {
        *(void **)(event + 0xe8) = fn_8009F3C4(-1, 0x50940007, 0x35, 0,
            -1.55f, 255, 400.0f, 950.0f, 13513.0f,
            0x01000202, 255, 0);
        *(void **)(event + 0xec) = fn_8009F3C4(-1, 0x50940003, 0x36, 0,
            -1.5707963705062866f, 255, 0.0f, 950.0f, 13521.0f,
            0x01000202, 255, 0);
        object = fn_800F47C8(-1, 0x40040047, 0xbd, 0,
            -1.55f, 255, 0.0f, 950.0f, 13513.0f,
            0x01000202, 0);
        event[0x91] = 0;
        *(void **)(event + 0xf0) = object;
        event[0x90]++;
    }
}

void fn_801654F0(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F844(int);
    extern const float lbl_8020A764[], lbl_8020A768[], lbl_8020A76C[];
    extern const float lbl_8020A770[], lbl_8020A774[], lbl_8020A778[];
    extern const float lbl_8020A77C[], lbl_8020A780[], lbl_8020A784[], lbl_8020A788[];
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_8009F65C(int flag);
    struct EventFields {
        unsigned char pad[0x90];
        unsigned char state, phase;
        unsigned char pad92[0xa];
        short timer;
    };
    void *actor;

    switch (event[0x91]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0xab0) < 0) {
            fn_8018B180(0xf05, 1);
            fn_8009F65C(1);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x17, 3, 6);
            fn_8009FEC0(0x67, 3, 6);
            fn_8009FEC0(0x68, 3, 6);
            fn_8009FEC0(0x69, 3, 6);
            fn_8009FEC0(0x57, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xbd, 4, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020A764[0], lbl_8020A768[0], lbl_8020A76C[0],
                        lbl_8020A770[0], lbl_8020A774[0], lbl_8020A778[0]);
            actor = fn_8009F3C4(-1, 0x6b707, 0x17, 0, lbl_8020A77C[0], 255,
                               lbl_8020A780[0], lbl_8020A784[0], lbl_8020A788[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            fn_800FE8D8(actor, 6, 1, 0, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 2:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800FE8D8(*(void **)(event + 0xd8), 6, 0, 0, 0);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x02000000u;
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_800FE8C0(*(void **)(event + 0xd8), 1, 0);
            fn_8018A744(event, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 4:
        if (fn_8009F844(0x17) == 0) {
            ((struct EventFields *)event)->timer = 0;
            event[0x91] = 0;
            event[0x90]++;
            if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1)
                event[0x90]++;
        }
        break;
    }
}

void fn_8016579C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void *fn_8009F844(int);
    extern const float lbl_8020A78C[], lbl_8020A790[], lbl_8020A794[];
    extern const float lbl_8020A798[], lbl_8020A79C[], lbl_8020A7A0[];
    extern const float lbl_8020A7A4[], lbl_8020A7A8[], lbl_8020A7AC[];
    void *actor;

    switch (event[0x91]) {
    case 0:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x17, 3, 6);
            fn_8009FEC0(0x67, 3, 6);
            fn_8009FEC0(0x68, 3, 6);
            fn_8009FEC0(0x69, 3, 6);
            fn_8009FEC0(0x57, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xbd, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020A78C[0], lbl_8020A790[0], lbl_8020A794[0],
                        lbl_8020A798[0], lbl_8020A79C[0], lbl_8020A7A0[0]);
            actor = fn_8009F3C4(-1, 0x6b707, 0x17, 0, lbl_8020A7A4[0], 255,
                               lbl_8020A7A4[0], lbl_8020A7A8[0], lbl_8020A7AC[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            fn_800FE8D8(actor, 6, 1, 0, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800FE8D8(*(void **)(event + 0xd8), 6, 0, 0, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 2:
        if ((*(short *)(event + 0x9c))++ > 0) {
            fn_800FE8C0(*(void **)(event + 0xd8), 1, 0);
            fn_8018A744(event, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 3:
        if (fn_8009F844(0x17) == 0) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
            event[0x91] = 0;
        }
        break;
    }
}

void fn_80165A04(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern const float lbl_8020A7B0[], lbl_8020A7B4[], lbl_8020A7B8[], lbl_8020A7BC[];
    extern const float lbl_8020A7C0[], lbl_8020A7C4[], lbl_8020A7C8[], lbl_8020A7CC[];
    extern const float lbl_8020A7D0[], lbl_8020A7D4[], lbl_8020A7D8[], lbl_8020A7DC[];
    extern const float lbl_8020A7E0[], lbl_8020A7E4[], lbl_8020A7E8[], lbl_8020A7EC[];
    extern const float lbl_8020A7F0[], lbl_8020A7F4[];
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;

    switch (event[0x91]) {
    case 0:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x97, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xbd, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020A7B0[0], lbl_8020A7B4[0], lbl_8020A7B8[0],
                        lbl_8020A7BC[0], lbl_8020A7C0[0], lbl_8020A7C4[0]);
            actor = fn_8009F3C4(-1, 0x6b707, 0x97, 0, lbl_8020A7C8[0], 255,
                               lbl_8020A7CC[0], lbl_8020A7D0[0], lbl_8020A7D4[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            fn_800FE8D8(actor, 6, 1, 0, 0);
            fn_8012A478();
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(6);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 2:
        actor = *(unsigned char **)(event + 0xd8);
        *(float *)(actor + 0x188) += lbl_8020A7D8[0];
        if (*(float *)(actor + 0x188) >= lbl_8020A7DC[0]) {
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 3:
        if (++*(short *)(event + 0x9c) > 59) {
            fn_80005378(2, 30, lbl_8020A7D8[0]);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 4:
        actor = *(unsigned char **)(event + 0xd8);
        *(float *)(actor + 0x184) -= lbl_8020A7E0[0];
        *(float *)(actor + 0x188) += lbl_8020A7E4[0];
        if (*(float *)(actor + 0x184) <= lbl_8020A7E8[0]) {
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 5:
        if (fn_8012A4B0()) {
            actor = *(unsigned char **)(event + 0xd8);
            fn_800FE8C0(actor, 1, 0);
            *(float *)(actor + 0x184) = lbl_8020A7EC[0];
            *(float *)(actor + 0x188) = lbl_8020A7F0[0];
            *(float *)(actor + 0x18c) = lbl_8020A7F4[0];
            *(float *)(actor + 0x2d4) = *(float *)(player + 0x188);
            *(float *)(actor + 0x194) = lbl_8020A7EC[0];
            fn_8018A744(event, 0);
            event[0x91] = *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    }
}

void fn_80165CE4(unsigned char *event)
{
    struct Vector { float x, y, z; };
    struct Focus { unsigned int flags; float x, y; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8009F65C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern int fn_80005378(int, int, float);
    extern void fn_8019C7CC(void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_800C513C(int, int, void *);
    extern int fn_8019D630(void);
    extern void fn_80166A88(void *);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *player = lbl_802C6280;
    struct Focus *focus = (struct Focus *)(lbl_803381B0 + 0xdf20);
    unsigned char *actor;
    unsigned char *effect;
    struct Vector position;
    short i;

    switch (event[0x91]) {
    case 0:
        actor = *(unsigned char **)(event + 0xd8);
        if (actor[0x90] == 3 || fn_8009F844(0x97) == 0) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0x97, 3, 6);
            fn_8009FEC0(0x35, 3, 6);
            fn_8009FEC0(0x36, 3, 6);
            fn_8009FEC0(0xbd, 4, 6);
            fn_8009FEC0(0x4d, 3, 6);
            fn_8009FEC0(0x4e, 3, 6);
            fn_8009FEC0(0x4f, 3, 6);
            fn_8009F65C(1);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7201.0f, 1280.0f, 7903.0f,
                        0.29f, 6.6f, 880.0f);
            fn_8012A478();
            *(float *)(actor + 0x184) = 0.0f;
            *(float *)(actor + 0x188) = 1700.0f;
            *(float *)(actor + 0x18c) = 13522.0f;
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(7);
            event[0x91]++;
        }
        break;
    case 2:
        if (fn_8009F844(0x97) == 0) {
            fn_80005378(2, 60, 10.0f);
            actor = *(unsigned char **)(event + 0xe8);
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
            fn_8019C7CC(*(void **)(event + 0xf0));
            actor = *(unsigned char **)(event + 0xec);
            *(unsigned int *)(actor + 0x8c) |= 4;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7194.0f, 1015.0f, 7903.0f,
                        0.6f, 0.03f, 1610.0f);
            *(unsigned int *)(lbl_803381B0 + 0xa80) &= ~0xc0000u;
            fn_800F93A4(player, 6, 0, 0, 6);
            *(unsigned int *)(player + 0x7a8) &= ~0x20u;
            *(float *)(player + 0x7ec) = 34.0f;
            *(float *)(player + 0x184) = 0.0f;
            *(float *)(player + 0x188) = 1000.0f;
            *(float *)(player + 0x18c) = 13515.0f;
            *(float *)(player + 0x194) = 0.0f;
            for (i = 0; i < 5; i++) {
                position = *(struct Vector *)(actor + 0x19c);
                effect = fn_800C513C(0x128, 0, &position);
                if (effect != 0) {
                    *(float *)(effect + 0x98) = 10.0f;
                    *(float *)(effect + 0x9c) = 0.3f;
                    *(float *)(effect + 0xa0) = 1.0f;
                    effect[0x10b] = (unsigned int)fn_8019D630() % 5 + 5;
                    *(float *)(effect + 0xb4) = 240.0f;
                    *(unsigned int *)(effect + 0x10c) = 0x1040500;
                    *(float *)(effect + 0xc4) = 0.98f;
                    if (fn_8019D630() & 1)
                        *(unsigned int *)(effect + 0xd0) |= 4;
                    *(unsigned int *)(effect + 0xd0) |= 0x8000;
                }
            }
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80005078(*(float *)(player + 0x19c),
                    *(float *)(player + 0x1a0) + *(float *)(*(unsigned char **)(player + 0x84) + 0x64),
                    *(float *)(player + 0x1a4),
                    *(float *)(lbl_803381B0 + 0x19e8), *(float *)(lbl_803381B0 + 0x19ec),
                    *(float *)(lbl_803381B0 + 0x19f0));
        if (*(float *)(player + 0x64) <= *(float *)(player + 0x2d4)) {
            fn_800F93A4(player, 1, 0, 0, 6);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 4:
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(7223.0f, 110.0f, 7902.0f,
                        -0.06f, 6.25f, 180.0f);
            fn_800F93A4(player, 0, 0, 1, 60);
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 5:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800F93A4(player, 0x74, 0, 1, 6);
            *(float *)(player + 0x194) = 0.0f;
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 6:
        fn_80166A88(event);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(7230.0f, 350.0f, 7712.0f,
                    0.08f, 6.25f, 180.0f);
        *(short *)(event + 0x9c) = 0;
        event[0x91]++;
        break;
    case 7:
        actor = *(unsigned char **)(event + 0xd8);
        *(float *)(actor + 0x18c) += 30.0f;
        actor = *(unsigned char **)(event + 0xdc);
        *(float *)(actor + 0x18c) += 30.0f;
        actor = *(unsigned char **)(event + 0xe0);
        *(float *)(actor + 0x18c) += 30.0f;
        actor = *(unsigned char **)(event + 0xe4);
        *(float *)(actor + 0x18c) += 30.0f;
        actor = *(unsigned char **)(event + 0xd8);
        if (*(float *)(actor + 0x18c) >= 23100.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(7219.0f, 200.0f, 7693.0f,
                        0.15f, 6.28f, 400.0f);
            {
                unsigned char *context = lbl_803381B0;
                *(float *)(context + 0x1bfc) = 0.1f;
                *(float *)(context + 0x1c00) = 0.1f;
            }
            fn_800F93A4(player, 0x76, 0, 0, 3);
            *(float *)(player + 0x194) = 1.5707964f;
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xa80) |= 0x03000000u;
                focus->flags |= 1;
                focus->x = *(unsigned int *)(context + 0xac) / 2;
                focus->y = *(unsigned int *)(context + 0xb0) / 2;
                *(unsigned int *)(context + 0xa98) |= 0x100;
            }
            *(short *)(event + 0x9c) = 0;
            event[0x91]++;
        }
        break;
    case 8:
        if ((*(short *)(event + 0x9c))++ > 100) {
            fn_8018A744(event, 4);
            fn_800FE8C0(event, 5, 0);
        }
        break;
    }
}

void fn_8016640C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern const float lbl_8020A8A8[], lbl_8020A8AC[], lbl_8020A8B0[], lbl_8020A8B4[];
    extern const float lbl_8020A8B8[], lbl_8020A8BC[], lbl_8020A8C0[], lbl_8020A8C4[];
    extern const float lbl_8020A8C8[], lbl_8020A8CC[], lbl_8020A8D0[], lbl_8020A8D4[], lbl_8020A8D8[];
    unsigned char *player = lbl_802C6280;
    unsigned char *actor;
    unsigned char *context;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x91]) {
    case 0:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u)) {
            float movement = delta * lbl_8020A8A8[0];
            actor = *(unsigned char **)(event + 0xd8);
            *(float *)(actor + 0x18c) += movement;
            actor = *(unsigned char **)(event + 0xdc);
            *(float *)(actor + 0x18c) += movement;
            actor = *(unsigned char **)(event + 0xe0);
            *(float *)(actor + 0x18c) += movement;
            actor = *(unsigned char **)(event + 0xe4);
            *(float *)(actor + 0x18c) += movement;
            if (*(float *)(actor + 0x18c) >= lbl_8020A8AC[0]) {
                *(float *)(actor + 0x18c) = lbl_8020A8AC[0];
                *(short *)(event + 0x9c) = 0;
                event[0x91]++;
            }
        }
        break;
    case 1:
        if (++*(short *)(event + 0x9c) > 0) {
            actor = *(unsigned char **)(event + 0xd8);
            *(float *)(actor + 0x18c) = lbl_8020A8B0[0];
            actor = *(unsigned char **)(event + 0xdc);
            *(float *)(actor + 0x18c) = lbl_8020A8B4[0];
            actor = *(unsigned char **)(event + 0xe0);
            *(float *)(actor + 0x18c) = lbl_8020A8B8[0];
            actor = *(unsigned char **)(event + 0xe4);
            *(float *)(actor + 0x18c) = lbl_8020A8BC[0];
            event[0x91] = 0;
        }
        break;
    }
    *(unsigned int *)(lbl_803381B0 + 0xa78) |= 0x00400000u;
    fn_800050EC(0, 0, 1);
    fn_80004FF8(lbl_8020A8C0[0], lbl_8020A8C4[0], lbl_8020A8C8[0],
                lbl_8020A8CC[0], lbl_8020A8D0[0], lbl_8020A8D4[0]);
    context = lbl_803381B0;
    *(float *)(context + 0x1af8) += *(float *)(player + 0x64);
    if (*(unsigned int *)(context + 0xa90) & 0x00400000u) {
        event[0x91] = 0;
        event[0x90]++;
    }
    if (*(float *)(player + 0x188) > lbl_8020A8D8[0])
        *(float *)(player + 0x188) = lbl_8020A8D8[0];
}

void fn_801665E4(unsigned char *event)
{
    struct Vector {
        float x;
        float y;
        float z;
    };
    struct PlayerView {
        unsigned char pad0[0x84];
        void *node;
        unsigned char pad88[4];
        unsigned int flags;
        unsigned char pad90[0x184 - 0x90];
        float x;
        float y;
        float z;
        unsigned char pad190[4];
        float x194;
        unsigned char pad198[0x2d4 - 0x198];
        float y2d4;
        unsigned char pad2d8[0x7a8 - 0x2d8];
        unsigned int flags7a8;
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float,
                    float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_8019D768(float *, float *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8018A744(void *, int);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern const float lbl_8020A8DC[];
    extern const float lbl_8020A8E0[];
    extern const float lbl_8020A8E4[];
    extern const float lbl_8020A8E8[];
    extern const float lbl_8020A8EC[];
    extern const float lbl_8020A8F0[];
    extern const float lbl_8020A8F4[];
    extern const float lbl_8020A8F8[];
    extern const float lbl_8020A8FC[];
    extern const float lbl_8020A900[];
    extern const float lbl_8020A904[];
    extern const float lbl_8020A908[];
    extern const float lbl_8020A90C[];
    extern const float lbl_8020A910[];
    extern const float lbl_8020A914[];
    extern const float lbl_8020A918[];
    extern const float lbl_8020A91C[];
    extern const float lbl_8020A920[];
    extern const float lbl_8020A924[];
    extern const float lbl_8020A928[];
    extern const float lbl_8020A92C[];
    extern const float lbl_8020A930[];
    extern const float lbl_8020A934[];
    struct PlayerView *player = (struct PlayerView *)lbl_802C6280;
    unsigned char *actor;
    float delta = *((float *)(lbl_803381B0 + 0x52484));
    switch (event[0x91]) {
    case 0:
        fn_8018A344(1, 3);
        fn_8009FEC0(0x35, 3, 6);
        fn_8009FEC0(0x36, 3, 6);
        fn_8009FEC0(0xbd, 4, 6);
        fn_8009FEC0(0x4d, 3, 6);
        fn_8009FEC0(0x4e, 3, 6);
        fn_8009FEC0(0x4f, 3, 6);
        actor = *((unsigned char **)(event + 0xd8));
        *((float *)(actor + 0x18c)) = lbl_8020A8DC[0];
        *((unsigned int *)(actor + 0x8c)) &= ~0x8000u;
        actor = *((unsigned char **)(event + 0xdc));
        *((float *)(actor + 0x18c)) = lbl_8020A8E0[0];
        *((unsigned int *)(actor + 0x8c)) &= ~0x8000u;
        actor = *((unsigned char **)(event + 0xe0));
        *((float *)(actor + 0x18c)) = lbl_8020A8E4[0];
        *((unsigned int *)(actor + 0x8c)) &= ~0x8000u;
        actor = *((unsigned char **)(event + 0xe4));
        *((float *)(actor + 0x18c)) = lbl_8020A8E8[0];
        *((unsigned int *)(actor + 0x8c)) &= ~0x8000u;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020A8EC[0], lbl_8020A8F0[0], lbl_8020A8F4[0],
                    lbl_8020A8F8[0], lbl_8020A8FC[0], lbl_8020A900[0]);
        do {
            fn_800F93A4((unsigned char *)player, 1, 0, 0, 0);
            {
                float *px = &player->x194;
                float *py = &player->y2d4;
                register float y asm("fr12") = 585.0f;
                float x = 0.0f;
                float z = 24639.0f;
                register unsigned int flags7 asm("r11") = player->flags7a8;
                register unsigned int flags asm("r0") = player->flags;
                player->x = x;
                player->y = y;
                player->z = z;
                *py = y;
                *px = x;
                player->flags7a8 = flags7 | 0x20;
                player->flags = flags & ~0x8000u;
            }
        } while (0);
        fn_8012A478();
        *((short *)(event + 0x9c)) = 0;
        event[0x91]++;
        break;

    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(8);
            *((short *)(event + 0x9c)) = 0;
            event[0x91]++;
        }
        break;

    case 2: {
        unsigned char *joint = fn_8019D610(player->node, 4);
        unsigned char *camera = lbl_80338248;
        struct Vector position;
        unsigned char *context;
        *((unsigned int *)camera) |= 1;
        position = *((struct Vector *)(joint + 0xa0));
        fn_8019D768(&position.x, (float *)(camera + 4));
        context = lbl_803381B0;
        *((unsigned int *)(context + 0xa98)) |= 0x100;
        if ((++(*((short *)(event + 0x9c)))) > 90) {
            *((unsigned int *)(context + 0xa98)) &= ~0x100u;
            *((short *)(event + 0x9c)) = 0;
            event[0x91]++;
        }
        break;
    }

    case 3: {
        float movement;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020A8EC[0], lbl_8020A910[0], lbl_8020A8F4[0],
                    lbl_8020A8F8[0], lbl_8020A914[0], lbl_8020A918[0]);
        movement = delta * lbl_8020A91C[0];
        actor = *((unsigned char **)(event + 0xd8));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xdc));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xe0));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xe4));
        *((float *)(actor + 0x18c)) += movement;
        player->z += movement;
        actor = *((unsigned char **)(event + 0xd8));
        if ((*((float *)(actor + 0x18c))) >= lbl_8020A920[0]) {
            *((int *)(event + 0x198)) = fn_800E28FC(0x04000000, 0, 255, 160, 0);
            *((short *)(event + 0x9c)) = 0;
            event[0x91]++;
        }
        break;
    }

    case 4: {
        float movement;
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020A8EC[0], lbl_8020A924[0], lbl_8020A8F4[0],
                    lbl_8020A928[0], lbl_8020A92C[0], lbl_8020A930[0]);
        context = lbl_803381B0;
        *((float *)(context + 0x1bfc)) = lbl_8020A934[0];
        *((float *)(context + 0x1c00)) = lbl_8020A934[0];
        movement = delta * lbl_8020A91C[0];
        actor = *((unsigned char **)(event + 0xd8));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xdc));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xe0));
        *((float *)(actor + 0x18c)) += movement;
        actor = *((unsigned char **)(event + 0xe4));
        *((float *)(actor + 0x18c)) += movement;
        player->z += movement;
        if (fn_800E2A20(*((unsigned int *)(event + 0x198)))) {
            fn_8018A744(event, 0);
            fn_8018A220(4, 1, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(event);
        }
        break;
    }
    }
}

void fn_80166A88(unsigned char *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_80005378(int duration, int mode, float value);
    extern int fn_80129D10(int group, int sound);

    *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x10140007, 0x4f, 0, 3.1415927f, 255,
        0.0f, 233.0f, 20800.0f, 0x202, 255, 0);
    *(void **)(event + 0xdc) = fn_8009F3C4(-1, 0x10140007, 0x4e, 1, 3.1415927f, 255,
        0.0f, 233.0f, 19400.0f, 0x202, 255, 0);
    *(void **)(event + 0xe0) = fn_8009F3C4(-1, 0x10140007, 0x4e, 2, 3.1415927f, 255,
        0.0f, 233.0f, 18000.0f, 0x202, 255, 0);
    *(void **)(event + 0xe4) = fn_8009F3C4(-1, 0x10140007, 0x4d, 3, 3.1415927f, 255,
        0.0f, 233.0f, 16600.0f, 0x202, 255, 0);
    *(int *)(event + 0xd0) = fn_80005378(2, -1, 3.0f);
    *(int *)(event + 0x1c0) = fn_80129D10(1, 4);
}

void fn_80166BE4(unsigned char *event)
{
    struct CallbackTable {
        void (*callbacks[7])(void *, int);
    };
    extern const struct CallbackTable lbl_8020A958;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020A974[], lbl_8020A978[], lbl_8020A97C[], lbl_8020A980[];
    extern const float lbl_8020A984[], lbl_8020A988[], lbl_8020A98C[], lbl_8020A990[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    struct CallbackTable table = lbl_8020A958;
    unsigned char *player = lbl_802C6280;
    short i;
    short count = 7;

    switch (event[0x90]) {
    case 0: {
        unsigned char *actor = fn_800F47C8(-1, 7, 0xd8, 0, lbl_8020A974[0], 0,
            lbl_8020A978[0], lbl_8020A97C[0], lbl_8020A980[0], 0x202, 0);
        *(void **)(event + 0xe8) = actor;
        if (actor != 0)
            *(float *)(actor + 0xb0) = lbl_8020A984[0];
        event[0x90]++;
        break;
    }
    case 1:
        if (*(float *)(player + 0x18c) >= lbl_8020A988[0] &&
            *(float *)(player + 0x18c) <= lbl_8020A98C[0])
            *(float *)(lbl_803381B0 + 0x1bb4) = lbl_8020A990[0];
        else
            *(float *)(lbl_803381B0 + 0x1bb4) = lbl_8020A974[0];
        break;
    }
    for (i = 0; i < count; i++) {
        if (!(*(unsigned int *)(event + 0x198 + (i >> 5) * 4) & (0x80000000u >> (i & 31))))
            table.callbacks[i](event, i);
    }
}

void fn_80166D78(void *object, int index)
{
    unsigned char *event = object;
    struct Event { unsigned char pad[0x1a0]; short counters[0]; };
    struct SpawnPair { unsigned int words[22]; };
    struct SpawnTriple { unsigned int words[33]; };
    struct Group { int count; void *spawns; };
    struct Condition {
        unsigned char type, index, first, second;
        short delay, unused;
        unsigned short flags;
        unsigned char kind, condition;
    };
    extern const struct SpawnPair lbl_8020A994, lbl_8020A9EC, lbl_8020AB4C;
    extern const struct SpawnTriple lbl_8020AA44, lbl_8020AAC8;
    extern void *memset_like(void *, int, int, ...);
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int);
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    struct SpawnPair pair0 __attribute__((aligned(8))) = lbl_8020A994;
    struct SpawnPair pair1 __attribute__((aligned(8))) = lbl_8020A9EC;
    struct SpawnTriple triple0 __attribute__((aligned(8))) = lbl_8020AA44;
    struct SpawnTriple triple1 __attribute__((aligned(8))) = lbl_8020AAC8;
    struct SpawnPair pair2 __attribute__((aligned(8))) = lbl_8020AB4C;
    struct Group groups[5] = {{2, &pair0}, {2, &pair1}, {3, &triple0}, {3, &triple1}, {2, &pair2}};
    struct Condition conditions[5];
    void *actor;

    memset_like(&conditions[0], 0, 12);
    conditions[0].type = 3;
    conditions[0].index = index;
    conditions[0].first = 3;
    conditions[0].second = 3;
    conditions[0].delay = 10;
    conditions[0].flags = 1;
    conditions[0].kind = 2;
    memset_like(&conditions[1], 0, 12);
    conditions[1].type = 3;
    conditions[1].index = index;
    conditions[1].first = 2;
    conditions[1].second = 2;
    conditions[1].delay = 20;
    conditions[1].flags = 1;
    conditions[1].kind = 1;
    memset_like(&conditions[2], 0, 12);
    conditions[2].type = 3;
    conditions[2].index = index;
    conditions[2].first = 3;
    conditions[2].second = 4;
    conditions[2].delay = 20;
    conditions[2].flags = 1;
    conditions[2].kind = 1;
    memset_like(&conditions[3], 0, 12);
    conditions[3].type = 3;
    conditions[3].index = index;
    conditions[3].first = 3;
    conditions[3].second = 4;
    conditions[3].delay = 20;
    conditions[3].flags = 1;
    conditions[3].kind = 1;
    memset_like(&conditions[4], 0, 12);
    conditions[4].type = 3;
    conditions[4].index = index;
    conditions[4].first = 2;
    conditions[4].second = 2;
    conditions[4].delay = 20;
    conditions[4].flags = 1;
    conditions[4].kind = 1;

    if ((*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x40000000u) ||
        (*(unsigned int *)(lbl_803381B0 + 0xc5c) & 0x40000000u))
        return;
    switch (event[0x91]) {
    case 0:
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
            fn_8018D1FC(event, 1, &conditions[0], groups, 0);
        else
            fn_8018D1FC(event, 2, &conditions[0], groups, 0);
        if (((struct Event *)event)->counters[index] > 2) {
            actor = fn_8009F844(0);
            if (actor == 0) {
                ((struct Event *)event)->counters[index] = 0;
                *(int *)(event + 0xd4) = 0;
                event[0x91] = 2;
            }
        }
        break;
    case 2:
        if (fn_8009F844(0) == 0) {
            if (*(signed char *)(lbl_803381B0 + 0xf1) > 1)
                fn_8018D1FC(event, 1, &conditions[3], &groups[3], 0);
            else
                fn_8018D1FC(event, 1, &conditions[2], &groups[2], 0);
            if (*(int *)(event + 0xd4)) {
                *(int *)(event + 0xd4) = 0;
                event[0x91]++;
            }
        }
        break;
    case 3:
        if (*(signed char *)(lbl_803381B0 + 0xf1) > 1) {
            actor = fn_8009F844(15);
            if (actor == 0) {
                fn_8018D1FC(event, 1, &conditions[4], &groups[4], 0);
                if (*(int *)(event + 0xd4)) {
                    *(int *)(event + 0xd4) = 0;
                    event[0x91]++;
                }
            }
        }
        break;
    }
}

void fn_80167320(void *arg, int index)
{
    struct Actor {
        unsigned char pad0[0x8c];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char kind;
        unsigned char pad95[0x178 - 0x95];
        unsigned int flags178;
        unsigned char tail[0x1270 - 0x17c];
    };
    struct Context {
        unsigned char pad0[4];
        struct Actor *actors;
        unsigned char pad8[0x38 - 8];
        unsigned int actor_count;
    };
    struct Event {
        unsigned char pad0[0x9c];
        short timer;
        unsigned char pad9e[0xe0 - 0x9e];
        unsigned char *first, *second;
        unsigned char pade8[0x198 - 0xe8];
        unsigned int completed[2];
        short states[0];
    };
    extern unsigned char *lbl_803381B0;
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8009F65C(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_8019C7CC(void *);
    unsigned char *event = arg;
    void *stored_first = ((struct Event *)event)->first;
    void *stored_second = ((struct Event *)event)->second;
    unsigned char *first = stored_first, *actor = stored_second;
    short i;

    switch (((struct Event *)event)->states[index]) {
    case 0:
        if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000u) &&
            (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x40000000u)) {
            fn_8012A478();
            ((struct Event *)event)->states[index]++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(0);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x17, 3, 6);
            fn_8009FEC0(0x64, 3, 6);
            fn_8009FEC0(0x65, 3, 6);
            fn_8009FEC0(0x66, 3, 6);
            fn_8009FEC0(0x67, 3, 6);
            fn_8009FEC0(0x68, 3, 6);
            fn_8009FEC0(0x69, 3, 6);
            fn_8009FEC0(0x57, 3, 6);
            fn_8009FEC0(0x2f, 3, 6);
            fn_8009FEC0(0, 3, 6);
            fn_8009FEC0(0xd8, 4, 6);
            fn_8009FEC0(0xd7, 4, 6);
            ((struct Event *)event)->timer = 0;
            {
                struct Context *context = (struct Context *)lbl_803381B0;
                for (i = 0; i < context->actor_count; i++) {
                    actor = (unsigned char *)&context->actors[i];
                    if ((((struct Actor *)actor)->flags & 1) &&
                        (((struct Actor *)actor)->kind == 0 ||
                         ((struct Actor *)actor)->kind == 9 ||
                         ((struct Actor *)actor)->kind == 15))
                        ((struct Actor *)actor)->flags178 |= 0x10000;
                    context = (struct Context *)lbl_803381B0;
                }
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2766.0f, 70.0f, 986.0f,
                        -0.31f, 5.84f, 340.0f);
            ((struct Event *)event)->first = fn_800F47C8(-1, 7, 0xd8, 0, 0.0f, 0,
                2766.0f, -100.0f, 986.0f, 0x202, 0);
            fn_80005378(2, 100, 20.0f);
            ((struct Event *)event)->states[index]++;
        }
        break;
    case 2:
        if (++((struct Event *)event)->timer > 50) {
            *(float *)(lbl_803381B0 + 0x1af8) = *(float *)(first + 0x64);
            *(float *)(first + 0x64) += 20.0f;
            if (*(float *)(first + 0x64) >= 1200.0f) {
                fn_8009F65C(1);
                ((struct Event *)event)->states[index]++;
            }
        }
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3373.0f, 90.0f, 2242.0f,
                    0.04f, 3.98f, 590.0f);
        actor = fn_8009F3C4(-1, 0x6b707, 0x17, 0, 3.1415927f, 255,
            0.0f, 0.0f, 5600.0f, 0x300201, 255, 0);
        *(void **)(event + 0xd8) = actor;
        fn_800FE8D8(actor, 6, 1, 0, 0);
        actor = fn_8009F3C4(-1, 0x6b707, 0, 0, 3.1415927f, 255,
            0.0f, 0.0f, 4992.0f, 0x100201, 255, 0);
        *(void **)(event + 0xdc) = actor;
        fn_800FE8D8(actor, 1, 24, 0, 0);
        ((struct Actor *)actor)->flags178 |= 0x10000;
        *(short *)(actor + 0xfac) = 1;
        ((struct Event *)event)->timer = 0;
        ((struct Event *)event)->states[index]++;
        break;
    case 4:
        actor = *(unsigned char **)(event + 0xd8);
        if (*(float *)(actor + 0x18c) <= 5500.0f) {
            *(float *)(actor + 0x18c) = 5500.0f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->states[index]++;
        }
        break;
    case 5:
        if ((((struct Event *)event)->timer)++ > 60) {
            fn_800FE8C0(*(void **)(event + 0xd8), 1, 3);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->states[index]++;
        }
        break;
    case 6:
        if ((((struct Event *)event)->timer)++ > 180) {
            ((struct Event *)event)->second = fn_800F47C8(-1, 7, 0xd8, 0, 0.0f, 0,
                3276.0f, 1200.0f, 3027.0f, 0x202, 0);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x40000000u;
            fn_8018A744(event, 1);
            ((struct Event *)event)->states[index]++;
        }
        break;
    case 7:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000u) {
            *(float *)(first + 0x64) -= 5.0f;
            *(float *)(actor + 0x64) -= 5.0f;
            if (*(float *)(actor + 0x64) <= -300.0f) {
                fn_8019C7CC(first);
                fn_8019C7CC(actor);
                *(unsigned int *)(event + 0x198 + (index >> 5) * 4) |= 0x80000000u >> (index & 31);
            }
        }
        break;
    }
}

void fn_801678A4(unsigned char *event, int index)
{
    struct Position { float x, y, z; };
    struct Event { unsigned char pad[0x198]; unsigned int completed[2]; short state[32]; };
    extern const struct Position lbl_8020AC04[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018AC50(void *, void *, void *);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int);
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8009F65C(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8018A744(void *, int);
    extern int fn_8009F7C4(int);
    extern void fn_8019C7CC(void *);
    extern const float lbl_8020AC10[];
    extern const float lbl_8020AC14[];
    extern const float lbl_8020AC18[];
    extern const float lbl_8020AC1C[];
    extern const float lbl_8020AC20[];
    extern const float lbl_8020AC24[];
    extern const float lbl_8020AC28[];
    extern const float lbl_8020AC2C[];
    extern const float lbl_8020AC30[];
    extern const float lbl_8020AC34[];
    extern const float lbl_8020AC38[];
    extern const float lbl_8020AC3C[];
    extern const float lbl_8020AC40[];
    extern const float lbl_8020AC44[];
    extern const float lbl_8020AC48[];
    extern const float lbl_8020AC4C[];
    extern const float lbl_8020AC50[];
    extern const float lbl_8020AC54[];
    extern const float lbl_8020AC58[];
    extern const float lbl_8020AC5C[];
    extern const float lbl_8020AC60[];
    extern const float lbl_8020AC64[];
    extern const float lbl_8020AC68[];
    extern const float lbl_8020AC6C[];
    extern const float lbl_8020AC70[];
    extern const float lbl_8020AC74[];
    extern const float lbl_8020AC78[];
    extern const float lbl_8020AC7C[];
    extern const float lbl_8020AC80[];
    extern const float lbl_8020AC84[];
    extern const float lbl_8020AC88[];
    extern const float lbl_8020AC8C[];
    extern const float lbl_8020AC90[];
    extern const float lbl_8020AC94[];
    extern const float lbl_8020AC98[];
    extern const float lbl_8020AC9C[];
    extern const float lbl_8020ACA0[];
    extern const float lbl_8020ACA4[];
    extern const float lbl_8020ACA8[];
    extern const float lbl_8020ACAC[];
    extern const float lbl_8020ACB0[];
    extern const float lbl_8020ACB4[];
    extern const float lbl_8020ACB8[];
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    struct Position rotation = lbl_8020AC04[0];
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *player = lbl_802C6280;
    struct Event *record = (struct Event *)event;

    if ((unsigned int)(unsigned short)record->state[index] - 2 <= 3) {
        if (fn_8018AC50(event, 0, &rotation))
            record->state[index] = 7;
    }
    switch (record->state[index]) {
    case 0:
        if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000u) &&
            (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x20000000u)) {
            fn_8012A478();
            record->state[index]++;
            break;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(4);
            do {
                fn_8018A344(1, 3);
                fn_800F93A4(player, 0x77, 0, 1, 6);
                fn_8009FEC0(0x97, 3, 6);
            } while (0);
            {
                /* Keep the original camera-call argument scheduling. */
                register int zero asm("r4") = 0;
                fn_800050EC(zero, 0, 1);
            }
            fn_80004FF8(lbl_8020AC10[0], lbl_8020AC14[0], lbl_8020AC18[0], lbl_8020AC1C[0], lbl_8020AC20[0], lbl_8020AC24[0]);
            fn_8009F65C(1);
            actor = fn_8009F3C4(-1, 0x6b707, 0x97, 0, lbl_8020AC28[0], 255, lbl_8020AC2C[0], lbl_8020AC30[0], lbl_8020AC34[0], 0x300201, 255, 0);
            *(unsigned char **)(event + 0xd8) = actor;
            *(unsigned char **)(event + 0xdc) = fn_800F47C8(-1, 7, 0xd8, 0, lbl_8020AC38[0], 0, lbl_8020AC3C[0], lbl_8020AC40[0], lbl_8020AC44[0], 0x202, 0);
            fn_800FE8D8(actor, 6, 1, 0, 0);
            *(unsigned int *)(actor + 0x7a8) |= 0x20;
            *(short *)(event + 0x9c) = 0;
            record->state[index]++;
            break;
        }
        break;
    case 2:
        if (++*(short *)(event + 0x9c) > 50) {
            struct Position position;
            unsigned char *camera = lbl_80338248;
            *(unsigned int *)(camera + 0) |= 1;
            position = *(struct Position *)(actor + 0x19c);
            fn_8019D768(&position.x, (float *)(camera + 4));
            *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x100;
        }
        if (*(short *)(event + 0x9c) > 110) {
            unsigned char *context = lbl_803381B0;
            *(short *)(event + 0x9c) = 0;
            *(unsigned int *)(context + 0xa98) &= ~0x100u;
            record->state[index]++;
            break;
        }
        break;
    case 3:
        *(struct Position *)(actor + 0x7ac) = *(struct Position *)(actor + 0x7b8) = *(struct Position *)(actor + 0x7c4) = *(struct Position *)(actor + 0x184);
        *(float *)(actor + 0x7b8) = lbl_8020AC48[0];
        *(float *)(actor + 0x7bc) = lbl_8020AC4C[0];
        *(float *)(actor + 0x7c4) = lbl_8020AC50[0];
        *(float *)(actor + 0x7c8) = lbl_8020AC54[0];
        *(float *)(event + 0xa8) = lbl_8020AC58[0];
        *(short *)(event + 0x9c) = 0;
        record->state[index]++;
        break;
    case 4:
        *(float *)(actor + 0x188) = (lbl_8020AC5C[0]-*(float *)(event + 0xb0))*(lbl_8020AC5C[0]-*(float *)(event + 0xb0)) * *(float *)(actor + 0x7b0)
            + (*(float *)(event + 0xb0)+*(float *)(event + 0xb0))*(lbl_8020AC5C[0]-*(float *)(event + 0xb0)) * *(float *)(actor + 0x7bc)
            + *(float *)(event + 0xb0) * *(float *)(event + 0xb0) * *(float *)(actor + 0x7c8);
        *(float *)(actor + 0x184) = (lbl_8020AC5C[0]-*(float *)(event + 0xb0))*(lbl_8020AC5C[0]-*(float *)(event + 0xb0)) * *(float *)(actor + 0x7ac)
            + (*(float *)(event + 0xb0)+*(float *)(event + 0xb0))*(lbl_8020AC5C[0]-*(float *)(event + 0xb0)) * *(float *)(actor + 0x7b8)
            + *(float *)(event + 0xb0) * *(float *)(event + 0xb0) * *(float *)(actor + 0x7c4);
        *(float *)(actor + 0x68) += lbl_8020AC60[0];
        *(float *)(event + 0xb0) += *(float *)(event + 0xa8)*delta;
        if (*(float *)(event + 0xb0) > lbl_8020AC5C[0]) {
            *(float *)(actor + 0x194) = lbl_8020AC38[0];
            *(float *)(actor + 0x18c) = lbl_8020AC64[0];
            *(float *)(actor + 0x188) = lbl_8020AC68[0];
            *(float *)(actor + 0x184) = lbl_8020AC38[0];
            *(float *)(player + 0x194) = lbl_8020AC6C[0];
            *(short *)(event + 0x9c) = 0;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020AC70[0], lbl_8020AC74[0], lbl_8020AC78[0], lbl_8020AC7C[0], lbl_8020AC80[0], lbl_8020AC84[0]);
            record->state[index]++;
            break;
        }
        break;
    case 5: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020AC88[0], lbl_8020AC8C[0], lbl_8020AC90[0], lbl_8020AC94[0], lbl_8020AC80[0], lbl_8020AC98[0]);
        context = lbl_803381B0;
        *(float *)(context + 0x1bfc) = lbl_8020AC60[0];
        *(float *)(context + 0x1c00) = lbl_8020AC60[0];
        *(unsigned int *)(context + 0xa78) |= 0x08000000u;
        if (*(float *)(actor + 0x188) < lbl_8020AC9C[0])
            *(unsigned int *)(context + 0xc5c) |= 0x20000000u;
        *(float *)(actor + 0x188) -= lbl_8020ACA0[0];
        if (*(float *)(actor + 0x188) < lbl_8020AC74[0]) {
            *(short *)(event + 0x9c) = 0;
            record->state[index]++;
            break;
        }
        break;
    }
    case 6:
        if (++*(short *)(event + 0x9c) > 30)
            record->state[index] = 7;
        break;
    case 7: {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(context + 0xc5c) |= 0x20000000u;
        *(unsigned int *)(context + 0xac0) &= ~0x1000u;
        *(unsigned int *)(context + 0xa98) &= ~0x100u;
        fn_800FE8C0(actor, 1, 0);
        *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
        *(float *)(actor + 0x184) = *(float *)(actor + 0x194) = lbl_8020AC38[0];
        *(float *)(actor + 0x188) = lbl_8020ACA4[0];
        *(float *)(actor + 0x18c) = lbl_8020ACA8[0];
        *(float *)(player + 0x194) = lbl_8020ACAC[0];
        *(float *)(player + 0x2ec) = lbl_8020ACAC[0];
        fn_8018A744(event, 0);
        record->state[index]++;
        break;
    }
    case 8:
        if (fn_8009F7C4(0x97)) {
            fn_8009F3C4(0, 0x6b707, 0x75, 0, 0.0f, 255, 0.0f,
                *(float *)(player + 0x188)+lbl_8020AC54[0], lbl_8020ACB0[0], 0x1202, 255, player[0x794]);
            record->state[index]++;
        }
        break;
    case 9:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000u) {
            *(float *)(second + 0x64) -= lbl_8020ACB4[0];
            if (*(float *)(second + 0x64) <= lbl_8020ACB8[0]) {
                fn_8019C7CC(second);
                *(unsigned int *)(event + 0x198 + (index >> 5) * 4) |= 0x80000000u >> (index & 31);
            }
        }
        break;
    }
}

void fn_80167FB0(void *object, int index)
{
    struct Event { unsigned char pad[0x1a0]; short counters[0]; };
    struct SpawnPair { unsigned int words[22]; };
    struct SpawnTriple { unsigned int words[33]; };
    struct SpawnQuad { unsigned int words[44]; };
    struct SpawnSix { unsigned int words[66]; };
    struct Group { int count; void *spawns; };
    struct Condition {
        unsigned char type, index, first, second;
        short delay, unused;
        unsigned short flags;
        unsigned char kind, condition;
    };
    extern const struct SpawnTriple lbl_8020ACBC, lbl_8020AD40, lbl_8020AF24;
    extern const struct SpawnPair lbl_8020ADC4;
    extern const struct SpawnSix lbl_8020AE1C;
    extern const struct SpawnQuad lbl_8020AFA8;
    extern void *memset_like();
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    unsigned char *event = object;
    struct SpawnTriple spawns0 __attribute__((aligned(8))) = lbl_8020ACBC;
    struct SpawnTriple spawns1 __attribute__((aligned(8))) = lbl_8020AD40;
    struct SpawnPair spawns2 __attribute__((aligned(8))) = lbl_8020ADC4;
    struct Group groups[4] = {{8, &spawns0}, {5, &spawns1}, {2, &spawns2}, {2, groups}};
    struct Condition conditions[4];

    memset_like(&conditions[0], 0, 12);
    conditions[0].type = 6;
    conditions[0].index = index;
    conditions[0].first = 4;
    conditions[0].second = 6;
    conditions[0].delay = 30;
    conditions[0].flags = 1;
    conditions[0].kind = 2;
    memset_like(&conditions[1], 0, 12);
    conditions[1].type = 6;
    conditions[1].index = index;
    conditions[1].first = 3;
    conditions[1].second = 3;
    conditions[1].delay = 30;
    conditions[1].flags = 1;
    conditions[1].kind = 2;
    memset_like(&conditions[2], 0, 12);
    conditions[2].type = 6;
    conditions[2].index = index;
    conditions[2].flags = 1;
    conditions[2].kind = 1;
    memset_like(&conditions[3], 0, 12);
    conditions[3].type = 6;
    conditions[3].index = 2;
    conditions[3].flags = 1;
    conditions[3].kind = 2;
    {
        struct SpawnSix spawns3 __attribute__((aligned(8))) = lbl_8020AE1C;
        struct SpawnTriple spawns4 __attribute__((aligned(8))) = lbl_8020AF24;
        struct SpawnQuad spawns5 __attribute__((aligned(8))) = lbl_8020AFA8;
        struct Group hard_groups[3] = {{6, &spawns3}, {3, &spawns4}, {4, &spawns5}};
        struct Condition hard_conditions[3];
        /* Pointer allocation hints for the original ProDG stack-table setup. */
        register struct Condition *hard_first asm("r14") = &hard_conditions[0];
        register struct Condition *hard_second asm("r16") = &hard_conditions[1];
        void *first, *second;
        int done;

        memset_like(hard_first, 0, 12);
        hard_conditions[0].type = 6;
        hard_conditions[0].index = index;
        hard_conditions[0].first = 4;
        hard_conditions[0].second = 6;
        hard_conditions[0].delay = 30;
        hard_conditions[0].flags = 0x1009;
        hard_conditions[0].kind = 2;
        memset_like(hard_second, 0, 12);
        hard_conditions[1].type = 6;
        hard_conditions[1].index = index;
        hard_conditions[1].first = 2;
        hard_conditions[1].second = 3;
        hard_conditions[1].delay = 30;
        hard_conditions[1].flags = 1;
        hard_conditions[1].kind = 2;
        memset_like(&hard_conditions[2], 0, 12);
        hard_conditions[2].type = 6;
        hard_conditions[2].index = index;
        hard_conditions[2].flags = 1;
        hard_conditions[2].kind = 1;

        switch (event[0x92]) {
        case 0:
            if (!(*(unsigned int *)(lbl_803381B0 + 0x144) & 0x04000000u) &&
                (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x02000000u)) {
                fn_8018B180(0xf00, 1);
                *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x04000000u;
                *(int *)(event + 0xd4) = 0;
                event[0x92]++;
            }
            break;
        case 1:
            if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1)
                fn_8018D1FC(event, 1, &conditions[0], groups, 0);
            else
                fn_8018D1FC(event, 1, hard_first, hard_groups, 0);
            if (((struct Event *)event)->counters[index] > 5) {
                done = 0;
                if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1) {
                    done = fn_8009F844(0) == 0;
                } else {
                    first = fn_8009F844(15);
                    second = fn_8009F844(129);
                    if (first == 0 && second == 0)
                        done = 1;
                }
                if (done) {
                    ((struct Event *)event)->counters[index] = 0;
                    *(int *)(event + 0xd4) = 0;
                    event[0x92]++;
                }
            }
            break;
        case 2:
            if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1)
                fn_8018D1FC(event, 1, &conditions[1], &groups[1], 0);
            else
                fn_8018D1FC(event, 1, hard_second, &hard_groups[1], 0);
            if (((struct Event *)event)->counters[index] > 2) {
                if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1)
                    first = fn_8009F844(15);
                else
                    first = fn_8009F844(11);
                if (first == 0) {
                    ((struct Event *)event)->counters[index] = 0;
                    *(int *)(event + 0xd4) = 0;
                    event[0x92]++;
                }
            }
            break;
        case 3:
            if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1)
                fn_8018D1FC(event, 1, &conditions[2], &groups[2], 0);
            else
                fn_8018D1FC(event, 1, &hard_conditions[2], &hard_groups[2], 0);
            if (*(int *)(event + 0xd4)) {
                *(unsigned int *)(event + 0x198 + (index >> 5) * 4) |= 0x80000000u >> (index & 31);
                event[0x92]++;
            }
            break;
        case 4:
            break;
        }
    }
}

void fn_80168710(void *event_ptr, int index)
{
    struct Position { float v[3]; };
    struct Event {
        unsigned char pad[0x198];
        unsigned int completed[2];
        short state[32];
    };
    extern const struct Position lbl_8020B058[];
    extern const float lbl_8020B064[], lbl_8020B068[], lbl_8020B06C[], lbl_8020B070[];
    extern const float lbl_8020B074[], lbl_8020B078[], lbl_8020B07C[], lbl_8020B080[];
    extern const float lbl_8020B084[], lbl_8020B088[], lbl_8020B08C[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8009F65C(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A368(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800050EC(int, int, int);
    extern void fn_80003480(void);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    unsigned char *event = event_ptr;
    struct Position position = lbl_8020B058[0];
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    struct Event *record = (struct Event *)event;

    switch (record->state[index]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x04000000u) &&
            (*(unsigned int *)(((index - 1) >> 5) * 4 + (unsigned int)event + 0x198) & (0x80000000u >> ((index - 1) & 31))))
            record->state[index]++;
        break;
    case 1: {
        int ready = 0;
        if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1) {
            ready = fn_8009F844(0xb) == 0;
        } else {
            unsigned char *first = fn_8009F844(0x81);
            unsigned char *second = fn_8009F844(0xf);
            if (first == 0 && second == 0)
                ready = 1;
        }
        if (ready && (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x800)) {
            fn_8012A478();
            record->state[index]++;
            *(short *)(event + 0xa0) = 0;
        }
        break;
    }
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x800)
            ++*(short *)(event + 0xa0);
        if (*(short *)(event + 0xa0) > 60 && fn_8012A4B0()) {
            fn_8018A344(1, 3);
            *(float *)(player + 0x2ec) = lbl_8020B064[0];
            *(float *)(player + 0x194) = lbl_8020B064[0];
            fn_8009FEC0(0, 3, 4);
            fn_8009FEC0(9, 3, 4);
            fn_8009FEC0(0xe, 3, 4);
            fn_8009FEC0(0x52, 3, 4);
            fn_8009FEC0(0x55, 3, 4);
            fn_8009FEC0(0xb, 3, 4);
            fn_8009FEC0(0xa7, 3, 4);
            fn_8009FEC0(0xf, 3, 4);
            fn_8009FEC0(0x81, 3, 4);
            fn_8009FEC0(0x7f, 3, 4);
            fn_8009FEC0(0x8d, 3, 4);
            fn_8009FEC0(0x7e, 3, 4);
            fn_8009FEC0(0x97, 3, 6);
            fn_8009FEC0(0xd7, 4, 6);
            fn_8009FEC0(0xd8, 4, 6);
            fn_8009F65C(1);
            if (*(float *)(player + 0x2d4) != *(float *)(player + 0x188))
                fn_800F93A4(player, 5, 0, 0, 10);
            else
                fn_800F93A4(player, 0x77, 0, 1, 6);
            event[0x92]++;
            record->state[index]++;
        }
        break;
    case 3:
        *(float *)(player + 0x7ec) += lbl_8020B068[0];
        if (*(float *)(player + 0x188) <= *(float *)(player + 0x2d4)) {
            unsigned char *context;
            float *offset;
            do {
                offset = (float *)(player + 0x19c);
                fn_8012A368(5);
            } while (0);
            fn_800F93A4(player, 0x77, 0, 1, 6);
            fn_800067D0(*(signed char *)(player + 0x794), *(unsigned int *)(player + 0x8c) & 0x80000u,
                        player + 0x184, player + 0x190, &position, &position, 0, 0);
            fn_800050EC(0, 0, 1);
            fn_80003480();
            fn_801C8C60((float *)(lbl_803381B0 + 0x1af4), offset, (float *)(lbl_803381B0 + 0x1af4));
            fn_801C8C60((float *)(lbl_803381B0 + 0x1b00), offset, (float *)(lbl_803381B0 + 0x1b00));
            context = lbl_803381B0;
            *(float *)(context + 0x1b2c) = lbl_8020B06C[0];
            *(float *)(context + 0x1b30) = lbl_8020B070[0];
            *(float *)(context + 0x1b10) -= lbl_8020B074[0];
            *(float *)(context + 0x1b24) = lbl_8020B078[0];
            actor = fn_8009F3C4(-1, 0x6b707, 0x97, 0, lbl_8020B084[0], 255,
                        lbl_8020B064[0], *(float *)(player + 0x188) + lbl_8020B07C[0],
                        *(float *)(player + 0x18c) + lbl_8020B080[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            fn_800FE8D8(actor, 6, 1, 0, 0);
            *(unsigned int *)(actor + 0x7a8) |= 0x20;
            *(short *)(event + 0x9c) = 0;
            record->state[index]++;
        }
        break;
    case 4:
        *(float *)(actor + 0x188) -= lbl_8020B088[0];
        if (*(float *)(actor + 0x188) < *(float *)(actor + 0x2d4) + lbl_8020B08C[0]) {
            record->state[index]++;
        }
        break;
    case 5:
        fn_800FE8C0(actor, 1, 0);
        *(unsigned int *)(actor + 0x7a8) &= ~0x20u;
        *(float *)(player + 0x194) = lbl_8020B064[0];
        *(float *)(player + 0x2ec) = lbl_8020B064[0];
        *(unsigned int *)((index >> 5) * 4 + (unsigned int)event + 0x198) |= 0x80000000u >> (index & 31);
        fn_8018A744(event, 0);
        break;
    }
}

void fn_80168C50(unsigned char *event, int index)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C7CC(void *entity);
    struct Event {
        unsigned char pad[0x198];
        unsigned int completed[2];
        short state[32];
    };
    struct Event *record = (struct Event *)event;
    unsigned char *actor = *(unsigned char **)(event + 0xe8);

    switch (record->state[index]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x04000000u)
            record->state[index]++;
        break;
    case 1:
        if (actor != 0 && actor[0x94] == 0xd8) {
            *(float *)(actor + 0x64) -= 3.0f;
            if (*(float *)(actor + 0x64) < 800.0f)
                record->state[index]++;
        }
        break;
    case 2:
        fn_8019C7CC(actor);
        *(unsigned int *)(((index >> 5) << 2) + (unsigned int)event + 0x198) |= 0x80000000u >> (index & 31);
        break;
    }
}

void fn_80168D40(void *event, int index)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int id);

    if ((*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x20000000u) &&
        fn_8009F844(0x97) == 0) {
        *(unsigned int *)(lbl_803381B0 + 0xac0) |= 0x1000u;
    }
}

void fn_80168D8C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *actor;

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x10000000u)
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0xc0000000u;
        event[0x90]++;
        break;
    case 1:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x80008000u) == 0x80000000u) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x8000;
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                0.0f, 9, 0.0f, -5078.0f, 29200.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                3.1415927f, 9, 0.0f, -5440.0f, 29660.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                3.1415927f, 9, 0.0f, -5250.0f, 29800.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                0.0f, 9, 0.0f, -5200.0f, 30000.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                3.1415927f, 9, 0.0f, -5240.0f, 30200.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 1,
                0.0f, 9, 0.0f, -5160.0f, 30400.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 180.0f;
            }
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x40004000u) == 0x40000000u) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x4000;
            fn_8009F3C4(-1, 0x10140007, 0xc1, 0,
                0.0f, 10, 0.0f, -4770.0f, 32660.0f, 0x1000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0xc1, 0,
                0.0f, 10, 0.0f, -4200.0f, 32660.0f, 0x1000202, 255, 0);
            fn_8009F3C4(-1, 0x10140007, 0xc1, 0,
                0.0f, 10, 0.0f, -3700.0f, 32660.0f, 0x1000202, 255, 0);
            actor = fn_8009F3C4(-1, 0x10140007, 0x8a, 3,
                0.0f, 10, 0.0f, -5200.0f, 31200.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 180.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0x8a, 3,
                0.0f, 10, 0.0f, -5200.0f, 31800.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 0.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0x8a, 3,
                0.0f, 10, 0.0f, -5200.0f, 32400.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 180.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0xa6, 3,
                0.0f, 10, 0.0f, -5200.0f, 33000.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 0.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0x8a, 3,
                0.0f, 10, 0.0f, -4000.0f, 33600.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 180.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0xa6, 0,
                0.0f, 10, 0.0f, -4000.0f, 36100.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 0.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0x8a, 0,
                0.0f, 10, 0.0f, -4500.0f, 35050.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 180.0f;
                *(unsigned int *)(actor + 0xa14) |= 0x20000000u;
                *(float *)(actor + 0x9f0) = -3800.0f;
            }
            actor = fn_8009F3C4(-1, 0x10140007, 0xa6, 0,
                0.0f, 10, 0.0f, -3100.0f, 35050.0f, 0x202, 255, 0);
            if (actor) {
                *(float *)(actor + 0x218) = 0.01f;
                *(float *)(actor + 0x9d4) = 180.0f;
                *(unsigned int *)(actor + 0xa14) |= 0x10000000u;
                *(float *)(actor + 0x9f4) = -3600.0f;
                *(unsigned int *)(actor + 0x8c) |= 0x40;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                0.0f, 10, 10.0f, -3950.0f, 35400.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 16;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                3.1415927f, 10, 0.0f, -3800.0f, 35600.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 16;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                0.0f, 10, 0.0f, -3900.0f, 35800.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 16;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                0.0f, 10, 0.0f, -5100.0f, 36300.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 15;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                3.1415927f, 10, 0.0f, -5000.0f, 36600.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 15;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                0.0f, 10, 0.0f, -5050.0f, 36900.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 15;
            }
            actor = fn_800F47C8(-1, 0x40003, 0x75, 2,
                3.1415927f, 10, 0.0f, -5020.0f, 37200.0f, 0x1000202, 0);
            if (actor) {
                *(float *)(actor + 0xb0) = 100.0f;
                *(short *)(actor + 0xa2) = 15;
            }
        }
        {
            unsigned char *context = lbl_803381B0;

            if ((*(unsigned int *)(context + 0xa90) & 0x102000u) == 0x100000u) {
                *(unsigned int *)(context + 0xa90) |= 0x2000;
                if (*(signed char *)(context + 0xf1) > 1) {
                    actor = fn_800F47C8(-1, 0x40003, 0x75, 3,
                        3.1415927f, 11, 0.0f, -4953.0f, 37600.0f, 0x1000202, 0);
                    if (actor) {
                        *(float *)(actor + 0xb0) = 100.0f;
                    }
                    actor = fn_800F47C8(-1, 0x40003, 0x75, 3,
                        0.0f, 11, 0.0f, -4655.0f, 37700.0f, 0x1000202, 0);
                    if (actor) {
                        *(float *)(actor + 0xb0) = 100.0f;
                    }
                    actor = fn_800F47C8(-1, 0x40003, 0x75, 3,
                        0.0f, 11, 0.0f, -4645.0f, 38190.0f, 0x1000202, 0);
                    if (actor) {
                        *(float *)(actor + 0xb0) = 100.0f;
                    }
                    actor = fn_800F47C8(-1, 0x40003, 0x75, 3,
                        3.1415927f, 11, 0.0f, -4976.0f, 38390.0f, 0x1000202, 0);
                    if (actor) {
                        *(float *)(actor + 0xb0) = 100.0f;
                    }
                }
            }
        }
        break;
    }
}

void fn_80169848(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800EA708(void **output, int required, int excluded);
    extern void fn_8018D8C0(void *object, int index);
    void *objects[256];
    int count;
    short i;

    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        break;
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x20000u))
            break;
        count = fn_800EA708(objects, 0x22003, 0x20100080);
        for (i = 0; i < count; i++) {
            unsigned char *actor = objects[i];
            if (actor[0x97] == 1 || actor[0x97] == 3) {
                if (!(*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x40000000u)) {
                    fn_8018D8C0(actor, -1);
                    fn_8018D8C0(actor, 0x11);
                    fn_8018D8C0(actor, 0x12);
                }
                if (!(*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x100000u)) {
                    fn_8018D8C0(actor, 0xc);
                    fn_8018D8C0(actor, 0xf);
                    fn_8018D8C0(actor, 0x10);
                }
            }
        }
        break;
    }
}

extern void (*lbl_80244C74[])(unsigned char *event);

void fn_80169964(unsigned char *event)
{
    lbl_80244C74[event[0x90]](event);
}

void fn_8016999C(unsigned char *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8000583C(unsigned int, float, float, float, float, float);
    extern unsigned char *lbl_803381B0;
    unsigned char *object;
    unsigned int *camera;

    if (event[0x91] == 0) {
        object = fn_800F47C8(-1, 0x40007, 0xc6, 0, 0.0f, 255,
                            -150.0f, -5100.0f, 37454.0f, 0x1000202, 0);
        *(void **)(event + 0xd8) = object;
        camera = fn_8000583C(0, *(float *)(object + 0x18c), 1000.0f, 1000.0f,
                            *(float *)(object + 0x188) + 500.0f,
                            *(float *)(object + 0x188) - 500.0f);
        *(void **)(object + 0x780) = camera;
        *(float *)(object + 0xa4) = *(float *)(object + 0x188);
        *(float *)(object + 0x188) += 450.0f;
        *camera &= ~2u;
        event[0x91] = 0;
        event[0x90]++;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x08000000u) {
        fn_8019CF9C(event);
    }
}

void fn_80169A9C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern int fn_80005378(int, int, float);
    unsigned char *object = *(unsigned char **)(event + 0xd8);

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x400) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xc6, 4, 6);
            fn_8009FEC0(0x89, 3, 6);
            fn_8009FEC0(0xbe, 4, 6);
            fn_8009FEC0(0xd8, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(13388.0f, -5080.0f, 14662.0f, 0.04f, 7.16f, 750.0f);
            fn_80129E1C(object, 0, 0);
            fn_8012A478();
            event[0x91]++;
        }
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(1);
            event[0x91]++;
        }
        break;
    case 2:
        *(float *)(object + 0x188) -= 10.0f;
        if (*(float *)(object + 0x188) <= *(float *)(object + 0xa4)) {
            *(float *)(object + 0x188) = *(float *)(object + 0xa4);
            fn_80005378(2, 20, 20.0f);
            fn_80129E1C(object, 2, 0);
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 3:
        *(float *)(event + 0xa4) += 1.0f;
        if (*(float *)(event + 0xa4) >= 30.0f) {
            unsigned char *context = lbl_803381B0;
            **(unsigned int **)(object + 0x780) |= 2;
            *(unsigned int *)(context + 0xaf0) |= 0x200000;
            *(unsigned int *)(context + 0xa90) |= 0x100000;
            event[0x91] = 0;
            event[0x90]++;
        }
        break;
    }
}

void fn_80169CB4(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F4A80(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_801A8898(int);
    extern void fn_801A8904(int);
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8018F640(void *, int, int, int, int, float, float, float);
    unsigned char *first = *(unsigned char **)(event + 0xdc);
    unsigned char *second = *(unsigned char **)(event + 0xe0);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x91]) {
    case 0: {
        unsigned char *object;
        first = fn_800F47C8(-1, 0x40007, 0xd8, 0, 0.0f, 255,
                              0.0f, 1200.0f, 8005.0f, 0x202, 0);
        *(void **)(event + 0xdc) = first;
        if (first != 0) {
            *(float *)(first + 0xa4) = *(float *)(first + 0x64);
            *(float *)(first + 0x78) = 2.0f;
            *(float *)(first + 0x80) = 2.0f;
        }
        *(void **)(event + 0xe0) = fn_8009F3C4(-1, 0x40007, 0x89, 0, 0.0f, 11,
            *(float *)(first + 0x184), *(float *)(first + 0x188) - -40.0f,
            *(float *)(first + 0x18c), 0x202, 255, 0);
        object = fn_800F4A80(0xd8, 1);
        if (object != 0)
            *(unsigned int *)(object + 0x8c) &= ~4u;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(3412.0f, 1064.0f, 4857.0f,
                    0.5f, 5.3f, 1820.0f);
        fn_801A8898(0);
        fn_801A8904(1);
        *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x80000;
        *(int *)(event + 0xd0) = fn_80005378(2, -1, 10.0f);
        *(float *)(event + 0xa4) = 0.0f;
        event[0x91]++;
        break;
    }
    case 1:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 10.0f) {
            fn_80005378(2, 30, 60.0f);
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 2:
        *(float *)(first + 0x188) -= 20.0f;
        *(float *)(second + 0x188) -= 20.0f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3412.0f, 134.0f, 4857.0f,
                    -0.76f, 6.3f, 1310.0f);
        *(float *)(lbl_803381B0 + 0x1c00) =
            *(float *)(lbl_803381B0 + 0x1bfc) = 0.99f;
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 60.0f) {
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 3:
        *(float *)(first + 0x188) -= 20.0f;
        *(float *)(second + 0x188) -= 20.0f;
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            *(float *)(first + 0x184) = 0.0f;
            *(float *)(first + 0x188) = -3930.0f;
            *(float *)(first + 0x18c) = 38044.0f;
            *(float *)(second + 0x184) = 0.0f;
            *(float *)(second + 0x188) = -3890.0f;
            *(float *)(second + 0x18c) = 38044.0f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(13944.0f, -4570.0f, 14868.0f,
                        0.99f, 7.02f, 1430.0f);
            *(unsigned int *)(lbl_803381B0 + 0xa70) &= ~0x80000u;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 4: {
        unsigned char *object;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(13944.0f, -4930.0f, 14868.0f,
                    -0.96f, 5.8f, 820.0f);
        *(float *)(lbl_803381B0 + 0x1c00) =
            *(float *)(lbl_803381B0 + 0x1bfc) = 0.99f;
        *(float *)(first + 0x188) -= 20.0f;
        *(float *)(second + 0x188) -= 20.0f;
        if (*(float *)(first + 0x188) < -5240.0f) {
            *(float *)(first + 0x188) = -5240.0f;
            *(float *)(second + 0x188) = -5200.0f;
            fn_80005490(*(short *)(event + 0xd2));
            fn_80005378(2, 20, 60.0f);
            *(unsigned int *)(first + 0x7a8) |= 0x80000000;
            *(unsigned int *)(second + 0x7a8) |= 0x80000000;
            object = fn_800F4A80(0xd8, 1);
            if (object != 0)
                *(unsigned int *)(object + 0x8c) |= 4;
            fn_8018F640(event, 4, 11, -3, 2, -5200.0f, 38046.0f, 3.1415927f);
            event[0x91] = 0;
            event[0x90]++;
        }
        break;
    }
    }
}

void fn_8016A1C4(void *event)
{
    extern int fn_8018F640(void *event, int flag, int kind, int mode, int count,
                          float x, float y, float angle);

    fn_8018F640(event, 4, 11, -3, 2, -5200.0f, 38046.0f, 3.1415927410125732f);
}

extern void (*lbl_80244C84[])(unsigned char *event);

void fn_8016A20C(unsigned char *event)
{
    lbl_80244C84[event[0x90]](event);
}

void fn_8016A244(unsigned char *event)
{
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);

    if (event[0x91] == 0) {
        unsigned char *object = fn_800F47C8(-1, 0x40007, 0xd8, 0, 0.0f, 255,
                                           0.0f, -5240.0f, 38044.0f, 0x202, 0);
        *(void **)(event + 0xdc) = object;
        if (object != 0) {
            *(float *)(object + 0xa4) = *(float *)(object + 0x64);
            *(float *)(object + 0x78) = 1.0f;
            *(float *)(object + 0x80) = 1.0f;
        }
        event[0x91] = 0;
        event[0x90]++;
    }
}

void fn_8016A2EC(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80189E50(int index, float *position);
    extern int fn_80005378(int duration, int mode, float value);
    extern void fn_800FE8C0(void *actor, int state, int action);
    short i;

    if (event[0x91] == 0) {
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); i++) {
            unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
            if ((*(unsigned int *)(actor + 0x8c) & 3) == 3 &&
                actor[0x94] == 0x7e && actor[0x90] == 3 &&
                fn_80189E50(13, (float *)(actor + 0x19c))) {
                if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000u) {
                    fn_80005378(2, 60, 40.0f);
                    *(float *)(event + 0xac) = 20.0f;
                    *(float *)(event + 0xb0) = 100.0f;
                } else {
                    fn_80005378(2, 20, 20.0f);
                    *(float *)(event + 0xac) = 10.0f;
                    *(float *)(event + 0xb0) = 20.0f;
                }
                fn_800FE8C0(event, 2, 0);
                break;
            }
        }
    }
}

void fn_8016A420(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_8009F844(int kind);
    extern void fn_800E9730(void *, float *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8012A1C0(int);
    extern void fn_800D75D4(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern const float lbl_8020B274[], lbl_8020B278[], lbl_8020B27C[];
    extern const float lbl_8020B280[], lbl_8020B284[], lbl_8020B288[], lbl_8020B28C[];
    unsigned char *first = *(unsigned char **)(event + 0xdc);
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *second = fn_8009F844(0x89);
    unsigned char *player = lbl_802C6280;
    float offset[3];

    switch (event[0x91]) {
    case 0:
        *(float *)(event + 0xa8) = *(float *)(event + 0xa4) = lbl_8020B274[0];
        event[0x91]++;
        break;
    case 1:
        if (player[0x15b] == 0) {
            *(float *)(first + 0x80) = *(float *)(first + 0x78) = lbl_8020B278[0];
            *(float *)(event + 0xa8) += delta * lbl_8020B27C[0];
            if (*(float *)(event + 0xa8) > *(float *)(event + 0xac))
                *(float *)(event + 0xa8) = *(float *)(event + 0xac);
            if (first)
                *(float *)(first + 0x188) += *(float *)(event + 0xa8) * delta;
            if (second) {
                *(float *)(second + 0x188) += *(float *)(event + 0xa8) * delta;
                offset[0] = lbl_8020B274[0];
                offset[1] = *(float *)(second + 0x64) - *(float *)(second + 0x260);
                offset[2] = lbl_8020B274[0];
                fn_800E9730(*(void **)(second + 0x304), offset, 0, 0);
            }
            *(float *)(event + 0xa4) += delta;
            if (*(float *)(event + 0xa4) >= *(float *)(event + 0xb0)) {
                *(float *)(event + 0xa4) = lbl_8020B274[0];
                event[0x91]++;
            }
        }
        break;
    case 2:
        *(float *)(event + 0xa8) -= delta * lbl_8020B27C[0];
        if (*(float *)(event + 0xa8) < -*(float *)(event + 0xac))
            *(float *)(event + 0xa8) = -*(float *)(event + 0xac);
        if (first)
            *(float *)(first + 0x188) += *(float *)(event + 0xa8) * delta;
        if (second)
            *(float *)(second + 0x188) += *(float *)(event + 0xa8) * delta;
        if (*(float *)(first + 0x188) <= lbl_8020B280[0]) {
            fn_80005378(2, 30, lbl_8020B284[0]);
            *(float *)(first + 0x188) = lbl_8020B280[0];
            *(float *)(second + 0x188) = lbl_8020B288[0];
            fn_800FE8C0(event, 1, 0);
            *(float *)(first + 0x80) = *(float *)(first + 0x78) = lbl_8020B28C[0];
        }
        break;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x00100000u) {
        fn_8018A344(1, 3);
        fn_8009FEC0(0xd8, 4, 6);
        *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0x02000000u;
        fn_8012A1C0(0);
        fn_800D75D4(13);
        *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 255, 20, 0);
        *(short *)(event + 0x9c) = 0;
        fn_800FE8C0(event, 3, 0);
    }
}

void fn_8016A6D0(void *event)
{
    extern unsigned char lbl_802454E8[];
    extern unsigned char lbl_802454A8[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 8, lbl_802454E8, lbl_802454A8, 0);
}

void fn_8016A708(void *event)
{
    extern unsigned char lbl_80245550[];
    extern unsigned char lbl_80245548[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80245550, lbl_80245548, 1);
}

void fn_8016A740(unsigned char *event)
{
    struct Record { unsigned char data[0x7c8]; };
    struct Object {
        unsigned char pad0[0x68];
        float y;
        unsigned char pad6c[0x8c - 0x6c];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char kind;
        unsigned char pad95[0xa88 - 0x95];
    };
    struct Enemy {
        unsigned char pad0[0x68];
        float y;
        unsigned char pad6c[0x8c - 0x6c];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char kind;
        unsigned char pad95[0x1270 - 0x95];
    };
    struct CameraEntryTail { float doubled_duration; unsigned char pad[0x40]; };
    struct Context {
        unsigned char pad0[4];
        struct Enemy *enemies;
        struct Object *objects;
        struct Record *records;
        unsigned char pad10[0x38-0x10];
        unsigned int enemy_count, object_count, record_count;
        unsigned char pad44[0xa70 - 0x44];
        unsigned int flags;
        unsigned char pada74[0x1cf0 - 0xa74];
        struct CameraEntryTail camera_entries[0];
        unsigned char pad1cf0[0x1e34 - 0x1cf0];
        short speed;
    };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80005378(int, int, float);
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_8012A0C4(unsigned short, int);
    extern int fn_80129D10(int, int);
    extern const float lbl_8020B290[], lbl_8020B2A0[];
    unsigned char *player = lbl_802C6280;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    short i;

    switch (event[0x90]) {
    case 0:
        {
            struct Record *record;
            *(int *)(event + 0xd0) = fn_80005378(2, -1, lbl_8020B290[0]);
            for (record = ((struct Context *)lbl_803381B0)->records;
                 record < ((struct Context *)lbl_803381B0)->records + ((struct Context *)lbl_803381B0)->record_count;
                 record++) {
                unsigned char *actor = record->data;
                if ((*(unsigned int *)(actor + 0x8c) & 3) == 3 && *(unsigned short *)(actor + 0x7b8) == 2) {
                    unsigned char *effect = fn_800C503C(0x11c, 4, *(void **)(actor + 0x84), 0);
                    if (effect != 0) {
                        *(unsigned int *)(effect + 0xd0) |= 0x80;
                        *(float *)(effect + 0x78) += 1.5707964f;
                        *(float *)(effect + 0x98) = 3.3f;
                        *(float *)(effect + 0x40) += 10.0f;
                        *(short *)(effect + 0xd4) = -1;
                    }
                }
            }
            ((struct Context *)lbl_803381B0)->speed = 35;
            event[0x90]++;
        }
        break;
    case 1:
        if (++*(short *)(event + 0x9c) > 120)
            *(short *)(event + 0x9c) = 0;
        ((struct Context *)lbl_803381B0)->camera_entries[*(int *)(event + 0xd0)].doubled_duration = lbl_8020B2A0[0] + lbl_8020B2A0[0];
        if (*(short *)(event + 0x9c) == 30 || *(short *)(event + 0x9c) == 60)
            fn_80005378(2, 10, 10.0f);
        for (i = 0; i < ((struct Context *)lbl_803381B0)->object_count; i++) {
            struct Object *object = &((struct Context *)lbl_803381B0)->objects[i];
            if ((object->flags & 3) == 3 && object->kind == 0x5f) {
                object->y -= (float)(((struct Context *)lbl_803381B0)->speed * 3) * delta;
                if (*(float *)(player + 0x1a4) - 2500.0f > object->y)
                    object->y += 5000.0f;
            }
        }
        for (i = 0; i < ((struct Context *)lbl_803381B0)->enemy_count; i++) {
            struct Enemy *enemy = &((struct Context *)lbl_803381B0)->enemies[i];
            if ((enemy->flags & 3) == 3 && enemy->kind == 0x4b) {
                enemy->y -= (float)(((struct Context *)lbl_803381B0)->speed * 3) * delta;
                if (*(float *)(player + 0x1a4) - 2500.0f > enemy->y)
                    enemy->y += 5000.0f;
            }
        }
        if (!(((struct Context *)lbl_803381B0)->flags & 0x08004000) && !fn_8012A0C4(1, 2))
            fn_80129D10(1, 2);
        break;
    }
}

void fn_8016AAC0(void) {
}

void fn_8016AAC4(void) {
}

extern void (*lbl_8024555C[])(unsigned char *event);

void fn_8016AAC8(unsigned char *event)
{
    lbl_8024555C[event[0x91]](event);
}

void fn_8016AB00(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern int fn_80120964(void);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800D75D4(int group);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(unsigned short sound);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018B2E8(int code, int duration);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern const float lbl_8020B2C0[];
    unsigned char *player = lbl_802C6280;

    switch (event[0x92]) {
    case 0:
        fn_8018A344(1, 3);
        fn_80120964();
        fn_8009FEC0(0x81, 3, 4);
        fn_8009FEC0(0x0f, 3, 4);
        fn_8009FEC0(0x37, 3, 6);
        fn_8009FEC0(0x4b, 3, 6);
        fn_8009FEC0(0x63, 4, 6);
        fn_8009FEC0(0x5f, 4, 6);
        fn_800D75D4(13);
        fn_8012A478();
        fn_800F93A4(player, 0x74, 0, 0, 6);
        event[0x92]++;
        break;
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(17);
            fn_8018B2E8(0x42f, 0x180);
            *(short *)(event + 0x9c) = 0;
            event[0x92]++;
        }
        break;
    case 2:
        ++*(short *)(event + 0x9c);
        if (*(unsigned int *)(player + 0x174) & 0x10000u)
            fn_800F93A4(player, 0, 0, 1, 6);
        if (*(short *)(event + 0x9c) == 400)
            fn_8018B2E8(0x430, 0x85);
        if ((float)*(short *)(event + 0x9c) >= lbl_8020B2C0[0]) {
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 255, 360, 0);
            event[0x92]++;
        }
        break;
    case 3:
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            lbl_803381B0[0xc97] = 1;
            lbl_803381B0[0x158] = 4;
            lbl_803381B0[0x159] = 2;
        }
        break;
    }
}

void fn_8016AD10(unsigned char *event)
{
    extern void *fn_8009F844(int kind);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020B2C4[], lbl_8020B2C8[], lbl_8020B2CC[];
    extern const float lbl_8020B2D0[], lbl_8020B2D4[];
    extern int fn_80129D10(int group, int sound);
    extern int fn_8012A0C4(unsigned short group, int sound);
    extern int fn_80005378(int duration, int mode, float value);
    extern void fn_80005490(short index);
    unsigned char *actor = fn_8009F844(0x37);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    if (*(int *)(lbl_803381B0 + 0xa90) < 0 && *(float *)(actor + 0x64) <= lbl_8020B2C4[0]) {
        if (event[0x91] == 0) {
            fn_80129D10(1, 9);
            event[0x91] = 1;
        }
        *(float *)(event + 0x6c) -= delta * lbl_8020B2C8[0];
        if (*(float *)(event + 0x6c) <= lbl_8020B2CC[0]) {
            *(float *)(event + 0x6c) = lbl_8020B2CC[0];
            if (fn_8012A0C4(1, 10) == 0)
                fn_80129D10(1, 10);
            if (*(short *)(event + 0x9c) <= 0 && event[0x95] == 0)
                *(short *)(event + 0x9c) = fn_80005378(2, -1, lbl_8020B2D0[0]);
        }
    } else {
        event[0x91] = 0;
        if (*(short *)(event + 0x9c) != 0) {
            fn_80005490(*(short *)(event + 0x9c));
            *(short *)(event + 0x9c) = 0;
        }
        *(float *)(event + 0x6c) += delta * lbl_8020B2C8[0];
        if (*(float *)(event + 0x6c) > lbl_8020B2D4[0])
            *(float *)(event + 0x6c) = lbl_8020B2D4[0];
    }
}

void fn_8016AE64(unsigned char *event)
{
    extern void *fn_8009F844(int kind);
    extern void *fn_800F4A14(int kind, int subtype);
    extern void fn_8016AD10(unsigned char *event);
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020B2E0[], lbl_8020B2E4[], lbl_8020B2E8[];
    extern const float lbl_8020B2EC[], lbl_8020B2F0[], lbl_8020B2F4[];
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *actor = fn_8009F844(0x37);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x92]) {
    case 0: {
        unsigned char *context;
        void *object;
        *(void **)(event + 0xd8) = fn_800F4A14(0x63, 0);
        object = fn_800F4A14(0x63, 1);
        context = lbl_803381B0;
        *(void **)(event + 0xdc) = object;
        *(float *)(event + 0xa4) = *(short *)(context + 0x1e34);
        event[0x92]++;
        break;
    }
    case 1:
        if (*(int *)(lbl_803381B0 + 0xa90) < 0) {
            if (*(float *)(actor + 0x64) > lbl_8020B2E0[0])
                *(float *)(actor + 0x64) -= delta;
        } else {
            if (*(float *)(actor + 0x64) < lbl_8020B2E4[0])
                *(float *)(actor + 0x64) += delta;
        }
        fn_8016AD10(first);
        fn_8016AD10(second);
        if (*(short *)(first + 0x9c) > 0) {
            unsigned char *context;
            struct Event {
                unsigned char pad[0xa4];
                float value;
            };
            ((struct Event *)event)->value -= delta * lbl_8020B2E8[0];
            context = lbl_803381B0;
            *(float *)(context + *(short *)(first + 0x9c) * 0x44 + 0x1cf0) =
                ((struct Event *)event)->value - lbl_8020B2EC[0];
        } else {
            *(float *)(event + 0xa4) += delta * lbl_8020B2F0[0];
        }
        {
            unsigned char *context = lbl_803381B0;
            if ((float)(*(short *)(context + 0x1e34) =
                        *(float *)(event + 0xa4)) > lbl_8020B2F4[0]) {
                *(short *)(context + 0x1e34) = 35;
                *(float *)(event + 0xa4) = lbl_8020B2F4[0];
            }
        }
        if ((float)*(short *)(lbl_803381B0 + 0x1e34) < lbl_8020B2EC[0]) {
            *(short *)(lbl_803381B0 + 0x1e34) = 5;
            *(float *)(event + 0xa4) = lbl_8020B2EC[0];
            fn_800FE8C0(event, event[0x90], ++event[0x91]);
        }
        break;
    }
}

void fn_8016B090(unsigned char *event)
{
    struct Object {
        unsigned char pad0[0x6c];
        float z;
        unsigned char pad70[0x8c - 0x70];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char kind;
        unsigned char pad95[0xa88 - 0x95];
    };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void *fn_8009F844(int);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8012A0C4(unsigned short, int);
    extern void fn_80005490(short);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020B2F8[], lbl_8020B2FC[], lbl_8020B300[];
    extern const float lbl_8020B304[], lbl_8020B308[], lbl_8020B30C[];
    extern const float lbl_8020B310[], lbl_8020B314[], lbl_8020B318[];
    extern const float lbl_8020B31C[], lbl_8020B320[], lbl_8020B324[];
    extern const float lbl_8020B328[], lbl_8020B32C[], lbl_8020B330[];
    extern const float lbl_8020B334[], lbl_8020B338[], lbl_8020B348[];
    unsigned char *player = lbl_802C6280;
    struct Object *actor;
    unsigned char *object;
    float position[3];

    switch (event[0x92]) {
    case 0:
        if (*(int *)(lbl_803381B0 + 0xa90) < 0) {
            do {
                fn_8018A344(1, 3);
                fn_800F93A4(player, 0, 0, 1, 5);
                fn_8009FEC0(0x81, 3, 4);
            } while (0);
            fn_8009FEC0(0xf, 3, 4);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x4b, 3, 6);
            fn_8009FEC0(0x63, 4, 6);
            fn_8009FEC0(0x5f, 4, 6);
            event[0x92]++;
        }
        break;
    case 1:
        object = fn_8009F844(0x37);
        *(float *)(object + 0x64) -= lbl_8020B2F8[0];
        if (*(float *)(object + 0x64) <= lbl_8020B2FC[0]) {
            fn_80129D10(1, 8);
            *(float *)(object + 0x64) = lbl_8020B2FC[0];
            fn_80005378(2, 10, lbl_8020B300[0]);
            *(short *)(event + 0x9c) = 0;
            event[0x92]++;
        }
        break;
    case 2:
        if (++*(short *)(event + 0x9c) > 30) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020B304[0], lbl_8020B308[0], lbl_8020B30C[0],
                        lbl_8020B310[0], lbl_8020B314[0], lbl_8020B318[0]);
            *(float *)(event + 0xa4) = lbl_8020B31C[0];
            fn_80129D10(1, 9);
            event[0x92]++;
        }
        break;
    case 3:
        *(float *)(event + 0xa4) -= lbl_8020B320[0];
        if (*(float *)(event + 0xa4) <= lbl_8020B324[0]) {
            *(short *)(event + 0x9c) = 0;
            *(int *)(event + 0xd0) = fn_80005378(2, -1, lbl_8020B300[0]);
            event[0x92]++;
        } else {
            for (actor = *(struct Object **)(lbl_803381B0 + 8);
                 actor < *(struct Object **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3c);
                 actor++) {
                if ((actor->flags & 3) == 3 && actor->kind == 0x63)
                    actor->z = *(float *)(event + 0xa4);
            }
        }
        break;
    case 4:
        if ((*(short *)(event + 0x9c) & 7) == 0) {
            for (actor = *(struct Object **)(lbl_803381B0 + 8);
                 actor < *(struct Object **)(lbl_803381B0 + 8) + *(int *)(lbl_803381B0 + 0x3c);
                 actor++) {
                if ((actor->flags & 3) == 3 && actor->kind == 0x63) {
                    position[0] = lbl_8020B328[0];
                    position[1] = lbl_8020B31C[0];
                    position[2] = lbl_8020B32C[0];
                    object = fn_800C513C(0x264, 0, position);
                    if (object) {
                        fn_800C52FC(object, 0x8000, 0xf8, 0x10, lbl_8020B2F8[0], 0, lbl_8020B330[0], lbl_8020B31C[0], lbl_8020B31C[0]);
                        *(unsigned int *)(object + 0x10c) = 0x02000007;
                        *(float *)(object + 0xb4) = lbl_8020B334[0];
                    }
                    position[0] = lbl_8020B338[0];
                    position[1] = lbl_8020B31C[0];
                    position[2] = lbl_8020B32C[0];
                    object = fn_800C513C(0x264, 0, position);
                    if (object) {
                        fn_800C52FC(object, 0x8000, 0xf8, 0x10, lbl_8020B2F8[0], 0, lbl_8020B330[0], lbl_8020B31C[0], lbl_8020B31C[0]);
                        *(unsigned int *)(object + 0x10c) = 0x02000007;
                        *(float *)(object + 0xb4) = lbl_8020B334[0];
                    }
                }
            }
        }
        if (!fn_8012A0C4(1, 10))
            fn_80129D10(1, 10);
        if ((float)++*(short *)(event + 0x9c) > lbl_8020B348[0]) {
            fn_80005490(*(short *)(event + 0xd2));
            fn_8018A744(event, 0);
            fn_800FE8C0(event, event[0x90], ++event[0x91]);
        }
        break;
    }
}

void fn_8016B53C(void *event)
{
    extern void fn_8018A220(int, int, int, float, float, float);

    fn_8018A220(4, 2, 0, 0.0f, 0.0f, 0.0f);
}

void fn_8016B578(void *event)
{
    extern unsigned char lbl_80245570[];
    extern unsigned char lbl_80245568[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80245570, lbl_80245568, 1);
}

void fn_8016B5B0(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_8018A344(int, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_8018A744(void *, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *work = *(unsigned char **)(context + 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = context + 0xdf20;

    switch (event[0x91]) {
    case 0: {
        unsigned char *current;
        fn_8018A344(1, 0);
        current = lbl_803381B0;
        *(float *)(work + 0x18) = -2.34f;
        *(unsigned int *)(current + 0xa80) |= 0x800000;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-418.0f, 520.0f, -10392.0f,
                    0.46f, 3.84f, 270.0f);
        *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0x81, 0,
            3.1415927f, 255, -300.0f, 550.0f, 2980.0f, 0x100211, 255, 0);
        *(void **)(event + 0xdc) = fn_8009F3C4(-1, 0x6b707, 0x81, 0,
            3.1415927f, 255, -300.0f, 710.0f, 3160.0f, 0x100211, 255, 0);
        fn_8009FEC0(0x81, 3, 6);
        fn_8009FEC0(0x4b, 3, 6);
        fn_8009FEC0(0x5f, 4, 6);
        if (*(float *)(player + 0x2d4) != *(float *)(player + 0x188))
            fn_800F93A4(player, 5, 0, 0, 10);
        else
            fn_800F93A4(player, 0, 0, 1, 15);
        event[0x91]++;
        fn_8012A478();
        break;
    }
    case 1:
        *(float *)(player + 0x7ec) += 0.8f;
        if (*(float *)(player + 0x2d4) == *(float *)(player + 0x188) && fn_8012A4B0()) {
            fn_8012A368(18);
            fn_800F93A4(player, 0, 0, 1, 5);
            event[0x91]++;
        }
        break;
    case 2:
        *(float *)(event + 0xa4) += 1.0f;
        if (*(float *)(event + 0xa4) > 30.0f) {
            *(unsigned int *)(context + 0xa80) &= ~0x800000u;
            event[0x91]++;
        }
        break;
    case 3: {
        unsigned char *actor = *(unsigned char **)(event + 0xd8);
        if (*(float *)(actor + 0x7ec) < 0.0f) {
            struct Vector position;
            *(unsigned int *)camera |= 1;
            position.x = 256.0f;
            position.y = 224.0f;
            position.z = 0.0f;
            *(struct Vector *)(camera + 4) = position;
            *(unsigned int *)(context + 0xa98) |= 0x100;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-294.0f, 760.0f, -9965.0f,
                        0.46f, 3.84f, 300.0f);
        }
        if (*(float *)(actor + 0x188) == *(float *)(actor + 0x2d4)) {
            actor = *(unsigned char **)(event + 0xd8);
            actor[0x105e] = 0;
            fn_800FE8D8(actor, 6, 0, 0, 0);
            fn_800E348C(actor, 0x44, 0, 1, 10);
            *(float *)(actor + 0x194) = 3.1415927f;
            actor = *(unsigned char **)(event + 0xdc);
            actor[0x105e] = 0;
            fn_800FE8D8(actor, 6, 0, 0, 0);
            fn_800E348C(actor, 0x44, 0, 1, 10);
            *(float *)(actor + 0x194) = 3.1415927f;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    }
    case 5: {
        unsigned char *current;
        fn_800FE8C0(*(void **)(event + 0xd8), 1, 0);
        fn_800FE8C0(*(void **)(event + 0xdc), 1, 0);
        current = lbl_803381B0;
        *(float *)(event + 0xa4) = 0.0f;
        *(unsigned int *)(current + 0xa98) &= ~0x100u;
        event[0x91]++;
        break;
    }
    case 4:
        *(float *)(event + 0xa4) += 1.0f;
        if (*(float *)(event + 0xa4) > 60.0f)
            event[0x91]++;
        break;
    case 6:
        *(unsigned int *)(context + 0xc5c) |= 0x4000000;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8016BA3C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8024557C[])(unsigned char *event);

    if (*(unsigned int *)(lbl_803381B0 + 0x12C) & 0x8000u) {
        event[0x90] = 2;
    }
    lbl_8024557C[event[0x90]](event);
}

void fn_8016BA8C(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern void fn_8012A368(int sound);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800FE8C0(void *actor, int state, int action);
    extern const float lbl_8020B3B0[], lbl_8020B3B4[], lbl_8020B3B8[];
    extern const float lbl_8020B3BC[], lbl_8020B3C0[], lbl_8020B3C4[], lbl_8020B3C8[];
    unsigned char *shared_actor = lbl_802C6280;

    switch (event[0x91]) {
    case 0:
        fn_8012A478();
        event[0x91]++;
        /* fall through */
    case 1:
        if (fn_8012A4B0()) {
            fn_8012A368(16);
            fn_8018A344(1, 1);
            fn_8009FEC0(0x64, 4, 6);
            fn_8009FEC0(0, 3, 4);
            fn_8009FEC0(0x81, 3, 4);
            fn_8009FEC0(0x0f, 3, 4);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x4b, 3, 6);
            fn_8009FEC0(0x63, 4, 6);
            fn_8009FEC0(0x5f, 4, 6);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020B3B0[0], lbl_8020B3B4[0], lbl_8020B3B8[0],
                        lbl_8020B3BC[0], lbl_8020B3C0[0], lbl_8020B3C4[0]);
            *(float *)(shared_actor + 0x2ec) = lbl_8020B3C8[0];
            *(float *)(shared_actor + 0x194) = lbl_8020B3C8[0];
            fn_800FE8C0(event, 1, 0);
        }
        break;
    }
}

void fn_8016BBE8(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800E2A5C(int index);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern void fn_8012A0E4(int channel, int sound);
    extern void fn_8019CF9C(void *event);

    switch (event[0x91]) {
    case 0: {
        unsigned char *context;
        if (*(int *)(event + 0x198) != 0)
            fn_800E2A5C(*(int *)(event + 0x198));
        if (!(*(unsigned int *)(lbl_803381B0 + 0x12c) & 0x8000u))
            fn_8018A744(event, 0);
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xc5c) |= 0xc0000000u;
        *(unsigned int *)(context + 0x12c) |= 0x8000u;
        if (*(short *)(event + 0x1a2) == 0)
            fn_8012A1C0(0);
        event[0x91]++;
        break;
    }
    case 1:
        if (*(short *)(event + 0x1a2) == 0) {
            if (fn_8012A200(0)) {
                fn_8012A0E4(0, 5);
                fn_8019CF9C(event);
            }
        } else {
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_8016BCD0(unsigned char *event)
{
    extern int fn_8018AC50(void *event, void *position, void *rotation);
    extern void fn_800FE8C0(void *event, int state, int action);
    extern void (*lbl_80245588[])(unsigned char *event);

    if (fn_8018AC50(event, 0, 0)) {
        fn_800FE8C0(event, 2, 0);
    } else {
        lbl_80245588[event[0x91]](event);
    }
}

void fn_8016BD40(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_8018B2E8(int, int);
    extern void fn_8012A0E4(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern const float lbl_8020B3CC[], lbl_8020B3D0[], lbl_8020B3D4[];
    extern const float lbl_8020B3D8[], lbl_8020B3DC[], lbl_8020B3E0[];
    extern const float lbl_8020B3E4[], lbl_8020B3E8[];
    extern const float lbl_8020B3EC[], lbl_8020B3F0[], lbl_8020B3F4[];
    extern const float lbl_8020B3F8[], lbl_8020B3FC[], lbl_8020B400[];
    extern const float lbl_8020B404[], lbl_8020B408[], lbl_8020B40C[];
    extern const float lbl_8020B410[], lbl_8020B414[], lbl_8020B418[];
    unsigned char *player = lbl_802C6280;
    unsigned char *context;

    switch (event[0x92]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xa8c) |= 0x02000000u;
        fn_800F93A4(player, 1, 0, 1, 6);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020B3CC[0], lbl_8020B3D0[0], lbl_8020B3D4[0],
                    lbl_8020B3D8[0], lbl_8020B3DC[0], lbl_8020B3E0[0]);
        context = lbl_803381B0;
        *(float *)(context + 0x1bfc) = lbl_8020B3E4[0];
        *(float *)(context + 0x1c00) = lbl_8020B3E4[0];
        *(unsigned int *)(context + 0xa78) |= 0x08000000u;
        event[0x92]++;
        break;
    case 1:
        if (*(short *)(event + 0x9c) == 110) {
            fn_80004FF8(lbl_8020B3CC[0], lbl_8020B3D0[0], lbl_8020B3D4[0],
                        lbl_8020B3D8[0], lbl_8020B3DC[0], lbl_8020B3E0[0]);
            context = lbl_803381B0;
            *(float *)(context + 0x1bfc) = lbl_8020B3E8[0];
            *(float *)(context + 0x1c00) = lbl_8020B3E8[0];
        }
        if (++*(short *)(event + 0x9c) > 260) {
            *(short *)(event + 0x1a0) = 1;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020B3EC[0], lbl_8020B3F0[0], lbl_8020B3F4[0],
                        lbl_8020B3F8[0], lbl_8020B3FC[0], lbl_8020B400[0]);
            event[0x92]++;
        }
        break;
    case 2:
        fn_8018B2E8(0x42d, 0x100);
        *(short *)(event + 0x9c) = 0;
        event[0x92]++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(lbl_8020B404[0], lbl_8020B3F0[0], lbl_8020B408[0],
                    lbl_8020B40C[0], lbl_8020B410[0], lbl_8020B414[0]);
        context = lbl_803381B0;
        *(float *)(context + 0x1bfc) = lbl_8020B418[0];
        *(float *)(context + 0x1c00) = lbl_8020B418[0];
        if (*(short *)(event + 0x9c) == 253)
            fn_8018B2E8(0x42e, 0x210);
        if (++*(short *)(event + 0x9c) > 528) {
            fn_8012A0E4(0, 5);
            *(short *)(event + 0x1a2) = 1;
            event[0x91]++;
        }
        break;
    }
    if (*(short *)(event + 0x1a0)) {
        switch (event[0x93]) {
        case 0:
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 0x40000080, 20, 0);
            event[0x93]++;
            break;
        case 1:
            if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
                fn_800E2A5C(*(int *)(event + 0x198));
                *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0x40000080, 0, 40, 0);
                event[0x93]++;
            }
            break;
        case 2:
            if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
                fn_800E2A5C(*(int *)(event + 0x198));
                *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, 0x40000080, 40, 0);
                event[0x93] = 1;
            }
            break;
        }
    }
}

void fn_8016C08C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020B41C[], lbl_8020B420[], lbl_8020B424[];
    extern unsigned char lbl_80245E68[], lbl_80245DA0[];
    extern void (*lbl_80245E74[])(unsigned char *event);
    extern void fn_80006D98(float position, float radius, float strength);
    extern void fn_8018B180(unsigned int mask, int enabled);
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    short i;

    fn_80006D98(lbl_8020B41C[0], lbl_8020B420[0], lbl_8020B424[0]);
    if (*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x10000000u)
        fn_8018B180(1, 1);
    if (*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x08000000u)
        fn_8018B180(2, 1);
    if (*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x04000000u)
        fn_8018B180(4, 1);
    switch (event[0x90]) {
    case 0:
        fn_8018D1FC(event, 1, lbl_80245E68, lbl_80245DA0, 0);
        event[0x90]++;
        break;
    case 1:
        for (i = 0; i < 4; i++)
            lbl_80245E74[i](event);
        break;
    }
}

void fn_8016C19C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_80245DA8[], lbl_80245D20[];
    extern float lbl_8020B428[], lbl_8020B42C[], lbl_8020B430[];
    extern float lbl_8020B434[], lbl_8020B438[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern void *fn_8009F844(int kind);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    int ready;
    void *first, *second;

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xc58) & 0x20000000u) {
            *(int *)(event + 0xd4) = 0;
            event[0x91]++;
        }
        break;
    case 1:
        fn_8018D1FC(event, 4, lbl_80245DA8, lbl_80245D20, 0);
        if (*(short *)(event + 0x1a0) > 5)
            event[0x91]++;
        break;
    case 2:
        ready = 0;
        if (*(signed char *)(lbl_803381B0 + 0xf1) <= 1) {
            ready = fn_8009F844(0) == 0;
        } else {
            first = fn_8009F844(0);
            second = fn_8009F844(0x4c);
            if (first == 0 && second == 0)
                ready = 1;
        }
        if (ready) {
            if (*(signed char *)(lbl_803381B0 + 0xf1) > 1) {
                fn_8009F3C4(-1, 0x6b707, 0xd, 3, lbl_8020B428[0], 255,
                           lbl_8020B42C[0], lbl_8020B430[0], lbl_8020B434[0], 0x102211, 255, 0);
            } else {
                fn_8009F3C4(-1, 0x6b707, 0xc, 0, lbl_8020B428[0], 0,
                           lbl_8020B42C[0], lbl_8020B430[0], lbl_8020B438[0], 0x100211, 255, 0);
                fn_8009F3C4(-1, 0x6b707, 0xc, 0, lbl_8020B428[0], 255,
                           lbl_8020B42C[0], lbl_8020B430[0], lbl_8020B434[0], 0x102211, 255, 0);
            }
            *(int *)(event + 0xd4) = 0;
            event[0x91]++;
        }
        break;
    }
}

void fn_8016C3A4(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80245DD8[];
    extern unsigned char lbl_80245D40[];

    fn_8018D1FC(event, 12, lbl_80245DD8, lbl_80245D40, 0);
}

void fn_8016C3DC(unsigned char *event) {
}

void fn_8016C3E0(void) {
}

void fn_8016C3E4(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_801C86F8(void *matrix, float x, float y, float z);
    struct Context {
        unsigned char pad[0xa70];
        unsigned int status;
        unsigned char pad2[0x24];
        unsigned int flags;
        unsigned char pad3[0x14];
        unsigned int control;
    };
    float step = *(float *)(lbl_803381B0 + 0x52484);
    struct Work {
        unsigned char pad[0x10a];
        short state;
    };
    struct Work *work = (struct Work *)(lbl_803381B0 + 0xdf20);
    unsigned char *object;

    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        break;
    case 1:
        for (object = *(unsigned char **)(lbl_803381B0 + 0xc);
             object < *(unsigned char **)(lbl_803381B0 + 0xc) + *(int *)(lbl_803381B0 + 0x40) * 0x7c8;
             object += 0x7c8) {
            if (*(unsigned short *)(object + 0x7b8) == 0x10 ||
                *(unsigned short *)(object + 0x7b8) == 0x5b) {
                *(unsigned int *)(object + 0x178) |= 0x10;
                *(float *)(object + 0xa4) += step * 0.05f;
                if (*(float *)(object + 0xa4) > 1.0f)
                    *(float *)(object + 0xa4) = 0.0f;
                fn_801C86F8(object + 0x27c, 0.0f, -*(float *)(object + 0xa4), 1.0f);
            }
        }
        if (!(((struct Context *)lbl_803381B0)->status & 0x08000000u)) {
            ((struct Context *)lbl_803381B0)->flags &= ~0x40000000u;
            if (((struct Context *)lbl_803381B0)->control & 0x10000000u) {
                work->state = 0x40;
                ((struct Context *)lbl_803381B0)->flags |= 0x40000000u;
            }
            if (((struct Context *)lbl_803381B0)->control & 0x20000000u) {
                work->state = 0x80;
                ((struct Context *)lbl_803381B0)->flags |= 0x40000000u;
            }
        }
        break;
    }
}

void fn_8016C560(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020B44C[];
    extern int fn_800EA708(void **output, int required, int excluded);
    extern void fn_8018E65C(void *object, int kind, int index, int flags);
    extern void fn_8018D8C0(void *object, int index);
    extern void fn_8018DCA4(void *object, int index);
    void *objects[256];
    int count;
    short i;

    switch (event[0x90]) {
    case 0:
        *(float *)(lbl_803381B0 + 0x52424) = lbl_8020B44C[0];
        event[0x90]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u)
            break;
        count = fn_800EA708(objects, 0x22003, 0x20100080);
        for (i = 0; i < count; i++) {
            unsigned char *actor = objects[i];
            if (actor[0x97] == 1 || actor[0x97] == 3) {
                fn_8018E65C(actor, 3, 4, 1);
                fn_8018E65C(actor, 2, 0, 1);
                fn_8018E65C(actor, 2, 1, 1);
                fn_8018D8C0(actor, 4);
                fn_8018DCA4(actor, 0);
                fn_8018DCA4(actor, 1);
            }
        }
        break;
    }
}

void fn_8016C688(void *event)
{
    extern void fn_8018A220(int, int, int, float, float, float);

    fn_8018A220(5, 0, 0, 0.0f, 0.0f, 0.0f);
}

void fn_8016C6C4(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80245E8C[];
    extern unsigned char lbl_80245E84[];

    fn_8018D1FC(event, 1, lbl_80245E8C, lbl_80245E84, 0);
}

void fn_8016C6FC(void *event)
{
    extern unsigned char lbl_80245EA0[];
    extern unsigned char lbl_80245E98[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80245EA0, lbl_80245E98, 1);
}

struct StageCueActor;

void fn_8016C734(unsigned char *event)
{
    extern void fn_8019CF9C(void *event);
    struct SceneVec {
        float x, y, z;
    };
    struct SceneIDs {
        int v[4];
    };
    struct SceneAngles3 {
        short v[3][3][2];
    };
    struct SceneAngles2 {
        short v[3][2][2];
    };
    struct SceneAngles6 {
        short v[3][6][2];
    };
    struct ScenePlayerBits {
        unsigned int hi : 7, a : 2, b : 3, c : 1, lo : 19;
    };
    struct SceneActorBits {
        unsigned int hi : 9, a : 2, b : 3, c : 1, lo : 17;
    };
    extern const struct SceneIDs lbl_8020B454[];
    extern const struct SceneAngles3 lbl_8020B464[];
    extern const struct SceneAngles2 lbl_8020B488[];
    extern const struct SceneAngles6 lbl_8020B4A0[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern double func_801B5398(double);
    extern int fn_8018ADAC(void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80192A6C(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801894D8(int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_80005C8C(void);
    extern void fn_8012A368(int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8018996C(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern int fn_801710E8(float *, int, float, float);
    extern void *fn_800B1444(void *, void *, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8019D610(void *, int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8012A5D0(int, float);
    extern void fn_801920D0(int, void *, unsigned int);
    extern int fn_8012A650(void);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern const float lbl_8020B59C[];
    extern unsigned char lbl_80245EAC[];
    extern unsigned char lbl_80245EC4[];
    extern unsigned char lbl_80245ED0[];
    extern unsigned char lbl_80245EDC[];
    extern unsigned char lbl_80245F00[];
    extern unsigned char lbl_80245F0C[];
    extern unsigned char lbl_80245F48[];
    extern unsigned char lbl_80245F54[];
    extern unsigned char lbl_80245F78[];
    extern unsigned char lbl_80245F84[];

    unsigned char *scene = (*(unsigned char **)(lbl_803381B0 + 0x18));
    unsigned char *actor = (*(unsigned char **)(event + 0xd8));
    unsigned char *other;
    unsigned char *player = lbl_802C6280;
    struct SceneVec position, target;
    struct SceneIDs ids = lbl_8020B454[0];

    other = (*(unsigned char **)(event + 0xdc));
    if (actor) {
        double y;
        (*(float *)(event + 0xa4)) += 4.0f;
        if ((*(float *)(event + 0xa4)) >= 360.0f)
            (*(float *)(event + 0xa4)) -= 360.0f;
        y = (*(float *)(actor + 0x64));
        (*(float *)(actor + 0x64)) =
            y +
            func_801B5398((*(float *)(event + 0xa4)) * 3.1415927410125732f / 180.0f) * 0.30000001192092896;
    }
    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0: {
        unsigned char *context;
        actor = fn_8009F3C4(-1, 0x6b707, 0xa9, 0, 3.1415927410125732f, 255, 0.0f, 300.0f, 4160.0f, 0x300201,
                            255, 0);
        (*(unsigned char **)(event + 0xd8)) = actor;
        other = fn_800F47C8(-1, 7, ids.v[fn_80192A6C()], 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        context = lbl_803381B0;
        (*(unsigned char **)(event + 0xdc)) = other;
        if ((*(unsigned int *)(context + 0x130)) & 0x40000000) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_801894D8(1);
            event[0x90] = 110;
            break;
        }
        (*(unsigned int *)(context + 0x130)) |= 0x40000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0xa9, 3, 6);
        fn_8009FEC0(0x6c, 4, 6);
        fn_8009FEC0(0xe4, 4, 6);
        fn_8009FEC0(0xef, 4, 6);
        fn_8009FEC0(0xf0, 4, 6);
        (*(unsigned int *)(lbl_803381B0 + 0xa70)) |= 0x2000;
        (*(float *)(player + 0x188)) = 400.0f;
        (*(float *)(player + 0x18c)) = 1965.0f;
        (*(float *)(player + 0x194)) = 1.5707963705062866f;
        (*(unsigned int *)(player + 0x7a8)) &= ~1u;
        (*(float *)(player + 0x184)) = 0.0f;
        { /* Prepare the animation arguments before resetting the player flags. */
            register int a6 asm("r6") = 1;
            register int a7 asm("r7") = 0;
            register int a5 asm("r5") = 0;
            register unsigned char *call_arg asm("r3") = player;
            register int mode asm("r4") = 1;
            asm("" : "+r"(mode), "+r"(a6), "+r"(a7), "+r"(a5), "+r"(call_arg));
            fn_800F93A4(call_arg, mode, a5, a6, a7);
        }
        (*(unsigned int *)(player + 0x8c)) &= ~4u;
        fn_8018A6A0(actor, 1, 580.0f, 20700.0f, 0.0f, 3.1415927410125732f, 1.0f);
        (*(short *)(actor + 0x9d2)) = 1;
        (*(unsigned int *)(actor + 0x8c)) &= ~6u;
        other[0x277] = 0;
        (*(unsigned int *)(other + 0x8c)) = ((*(unsigned int *)(other + 0x8c)) & ~4u) | 0x10;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-714.4199829101562f, 308.55999755859375f, -6.039999961853027f, 0.5299999713897705f,
                    7.300000190734863f, 880.0f);
        (*(float *)(scene + 0x18)) = 0.8399999737739563f;
        fn_8012A368(25);
        fn_800D8464((struct StageCueActor *)actor, fn_8011825C(8));
        fn_800D8464((struct StageCueActor *)player, fn_8011825C(10));
        (*(short *)(event + 0x9c)) = 0;
        (*(float *)(event + 0xa4)) = 0.0f;
        event[0x90]++;
        break;
    }
    case 1:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800F93A4(player, 2, 0, 1, 6);
            (*(unsigned int *)(player + 0x8c)) |= 4;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        (*(float *)(player + 0x184)) += 5.0f;
        if ((*(float *)(player + 0x184)) >= 140.0f) {
            (*(float *)(player + 0x184)) = 140.0f;
            fn_800F93A4(player, 0x74, 0, 1, 30);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 120) {
            unsigned char *camera, *context;
            fn_800050EC(0, 0, 0);
            fn_80005078(1714.3199462890625f, 88.55999755859375f, -1300.0f, -558.97998046875f,
                        556.5800170898438f, 0.0f);
            fn_800F93A4(player, 0, 0, 1, 30);
            camera = lbl_80338248;
            context = lbl_803381B0;
            (*(short *)(camera + 0x10a)) = 160;
            (*(unsigned int *)(context + 0xa98)) |= 0x40000000;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 4: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        (*(float *)(context + 0x1afc)) += 10.0f;
        if ((*(float *)(context + 0x1afc)) > 1300.0f) {
            (*(float *)(context + 0x1afc)) = 1300.0f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    }
    case 5:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800050EC(0, 0, 1);
            fn_80005078(1714.3199462890625f, 88.55999755859375f, 0.0f, -558.97998046875f,
                        556.5800170898438f, 0.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 6:
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_800050EC(0, 0, 1);
            fn_80005C8C();
            fn_80004FF8(1714.3199462890625f, 88.55999755859375f, 0.0f, (*(float *)(lbl_803381B0 + 0x1b4c)),
                        -1.5707963705062866f, 800.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 7:
        if ((*(short *)(event + 0x9c)) > 30) {
            unsigned char *camera = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            (*(unsigned int *)(camera + 0)) |= 1;
            (*(float *)(camera + 4)) = (float)((*(unsigned int *)(context + 0xac)) >> 1);
            (*(float *)(camera + 8)) = (float)((*(unsigned int *)(context + 0xb0)) >> 1);
            (*(unsigned int *)(context + 0xa98)) |= 0x100;
        }
        if ((*(short *)(event + 0x9c))++ > 120) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-571.1900024414062f, 460.70001220703125f, 39.08000183105469f, 0.5699999928474426f,
                        7.260000228881836f, 250.0f);
            {
                unsigned char *context = lbl_803381B0;
                (*(unsigned int *)(context + 0xa98)) &= ~0x100u;
                (*(unsigned int *)(context + 0xa98)) &= ~0x40000000u;
            }
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 8:
        fn_8018996C(player, 0);
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800050EC(0, 0, 1);
            fn_80005078((*(float *)(*(unsigned char **)(player + 0x84) + 0xa0)),
                        (*(float *)(*(unsigned char **)(player + 0x84) + 0xa4)),
                        (*(float *)(*(unsigned char **)(player + 0x84) + 0xa8)), 161.89999389648438f,
                        109.94999694824219f, 533.5700073242188f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 9:
        if ((*(short *)(event + 0x9c))++ > 30) {
            do {
                fn_800F93A4(player, 6, 0, 0, 6);
            } while (0);
            {
                register const float *speed asm("r11") = lbl_8020B59C;
                register unsigned char *p asm("r3") = player;
                register float speed_value asm("fr0");
                asm("" : "+r"(p));
                speed_value = *speed;
                asm("" : "+f"(speed_value) : "r"(p));
                (*(float *)(player + 0x7ec)) = speed_value;
                fn_8018996C(p, 11);
            }
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 10:
        if ((*(float *)(player + 0x7ec)) > 0.0f)
            (*(float *)(player + 0x7ec)) += 1.399999976158142f;
        else
            (*(float *)(player + 0x7ec)) += 0.699999988079071f;
        (*(float *)(player + 0x184)) += 5.0f;
        fn_800050EC(0, 0, 1);
        fn_80005078((*(float *)(*(unsigned char **)(player + 0x84) + 0xa0)),
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa4)),
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa8)), 161.89999389648438f,
                    109.94999694824219f, 533.5700073242188f);
        (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) = 0.30000001192092896f;
        if ((*(float *)(player + 0x64)) <= 0.0f) {
            (*(float *)(player + 0x64)) = 0.0f;
            fn_800F93A4(player, 1, 0, 0, 6);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 11:
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_800F93A4(player, 2, 0, 1, 6);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 12:
        (*(float *)(player + 0x184)) += 5.0f;
        fn_800050EC(0, 0, 1);
        fn_80005078((*(float *)(*(unsigned char **)(player + 0x84) + 0xa0)),
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa4)) + 200.0f,
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa8)), -306.5f, 0.0f,
                    277.6400146484375f);
        (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) = 1.0f;
        if ((*(float *)(player + 0x184)) >= 900.0f) {
            (*(float *)(player + 0x184)) = 900.0f;
            position.x = 384.0f;
            position.y = 600.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                int random = fn_8019D630() & 1;
                fn_800C52FC(other, 0x8000, 0xfe, 8, 0.9599999785423279f, 0, (float)random + 4.0f, 0.0f,
                            0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x80000000;
            fn_801710E8(&position.x, 30, 0.6981317400932312f, 0.0f);
            fn_801710E8(&position.x, 30, 0.9599310755729675f, 2.094395160675049f);
            fn_801710E8(&position.x, 30, 0.5235987901687622f, 4.188790321350098f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 13:
        if ((*(short *)(event + 0x9c))++ > 5) {
            fn_800F93A4(player, 0x79, 0, 0, 0);
            (*(unsigned int *)(player + 0x17c)) =
                ((*(unsigned int *)(player + 0x17c)) & ~0x1000000u) | 0x800000;
            (*(unsigned int *)(player + 0x17c)) =
                ((*(unsigned int *)(player + 0x17c)) & ~0x600000u) | 0x100000;
            (*(unsigned int *)(player + 0x17c)) &= ~0x80000u;
            (*(short *)(event + 0x9c)) = 0;
            (*(short *)(event + 0x9e)) = 0;
            event[0x90]++;
        }
        break;
    case 14:
        if ((*(short *)(event + 0x9c))++ > 80) {
            unsigned char *context;
            (*(float *)(player + 0x184)) = 600.0f;
            (*(float *)(player + 0x188)) = 0.0f;
            {
                register int a6 asm("r6") = 1;
                register int a7 asm("r7") = 30;
                unsigned char *call_arg = player;
                asm("" : "+r"(a6), "+r"(a7), "+r"(call_arg) : "m"((*(float *)(player + 0x184))));
                fn_800F93A4(call_arg, 0x77, 0, a6, a7);
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-113.05000305175781f, 102.43000030517578f, 19.420000076293945f,
                        0.28999999165534973f, 6.949999809265137f, 180.0f);
            context = lbl_803381B0;
            (*(float *)(scene + 0x18)) = 0.9300000071525574f;
            (*(unsigned int *)(context + 0xa98)) &= ~0x80000000u;
            (*(short *)(event + 0x9c)) = 0;
            (*(short *)(event + 0x9e)) = 0;
            event[0x90]++;
        }
        break;
    case 15:
        fn_8018996C(player, 12);
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-120.70999908447266f, 160.0f, 25.850000381469727f, 1.0199999809265137f,
                        5.480000019073486f, 330.0f);
            fn_800F93A4(player, 0x74, 0, 1, 30);
            (*(short *)(event + 0x9c)) = 60;
            (*(short *)(event + 0x9e)) = 0;
            event[0x90]++;
        }
        break;
    case 16:
        if ((*(short *)(event + 0x9c))++ > 30) {
            struct SceneAngles3 angles = lbl_8020B464[0];
            position.x = 384.0f;
            position.y = 600.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                int random = fn_8019D630() & 1;
                fn_800C52FC(other, 0x8000, 0xfe, 8, 0.9599999785423279f, 0, (float)random + 6.0f, 0.0f,
                            0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_801710E8(&position.x, 40,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 40,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 40,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x80000000;
            (*(short *)(event + 0x9c)) = 0;
            if (++(*(short *)(event + 0x9e)) > 2) {
                (*(unsigned short *)(player + 0xd8)) &= ~1;
                (*(short *)(event + 0x9c)) = 0;
                event[0x90]++;
            }
        }
        break;
    case 17:
        if ((*(short *)(event + 0x9c))++ > 90) {
            fn_800F93A4(player, 0x77, 0, 1, 20);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 18:
        fn_8018996C(player, 12);
        if ((*(short *)(event + 0x9c))++ > 20) {
            position.x = 384.0f;
            position.y = 600.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                int random = fn_8019D630() & 1;
                fn_800C52FC(other, 0x8000, 0xfe, 8, 0.9599999785423279f, 0, (float)random + 4.0f, 0.0f,
                            0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 60, 0);
            target = *(struct SceneVec *)(player + 0x19c);
            fn_800B1444(&position, &target, 35.0f);
            target = *(struct SceneVec *)(player + 0x19c);
            target.x -= 200.0f;
            target.z += 400.0f;
            fn_800B1444(&position, &target, 40.0f);
            target = *(struct SceneVec *)(player + 0x19c);
            target.x -= 100.0f;
            target.z -= 60.0f;
            fn_800B1444(&position, &target, 30.0f);
            target = *(struct SceneVec *)(player + 0x19c);
            target.x -= 260.0f;
            target.z -= 300.0f;
            fn_800B1444(&position, &target, 40.0f);
            target = *(struct SceneVec *)(player + 0x19c);
            target.x -= 200.0f;
            target.z += 200.0f;
            fn_800B1444(&position, &target, 30.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 19:
        if ((*(short *)(event + 0x9c))++ > 10) {
            {
                register int a7 asm("r7") = 6;
                register int a6 asm("r6") = 0;
                unsigned char *call_arg = player;
                asm("" : "+r"(call_arg) : "r"(a7), "r"(a6));
                fn_800F93A4(call_arg, 6, 0, a6, a7);
            }
            (*(float *)(player + 0x7ec)) = 17.0f;
            (*(unsigned int *)(player + 0x8c)) &= ~0x1000u;
            fn_800050EC(0, 0, 1);
            fn_80005078((*(float *)(*(unsigned char **)(player + 0x84) + 0xa0)),
                        (*(float *)(*(unsigned char **)(player + 0x84) + 0xa4)),
                        (*(float *)(*(unsigned char **)(player + 0x84) + 0xa8)), 45.58000183105469f,
                        38.630001068115234f, 247.50999450683594f);
            (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) =
                0.20000000298023224f;
            (*(unsigned int *)(player + 0x8c)) &= ~0x40000u;
            (*(float *)(player + 0x60)) = -113.0f;
            (*(float *)(player + 0x64)) = 0.0f;
            (*(float *)(player + 0x68)) = -5.5f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 20:
        if ((*(float *)(player + 0x7ec)) > 0.0f)
            (*(float *)(player + 0x7ec)) += 1.399999976158142f;
        else
            (*(float *)(player + 0x7ec)) += 0.699999988079071f;
        (*(float *)(player + 0x60)) -= 5.0f;
        (*(float *)(player + 0x68)) += 5.599999904632568f;
        fn_80005078((*(float *)(*(unsigned char **)(player + 0x84) + 0xa0)),
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa4)),
                    (*(float *)(*(unsigned char **)(player + 0x84) + 0xa8)), 45.58000183105469f,
                    38.630001068115234f, 247.50999450683594f);
        (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) = 0.30000001192092896f;
        if ((*(float *)(player + 0x64)) <= 0.0f) {
            (*(float *)(player + 0x64)) = 0.0f;
            fn_800F93A4(player, 1, 0, 0, 6);
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) &= ~0x80000000u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 40;
        }
        break;
    case 40:
        if ((*(short *)(event + 0x9c))++ > 70) {
            do {
                {
                    register int a6 asm("r6") = 1;
                    register int a7 asm("r7") = 60;
                    unsigned char *call_arg = player;
                    asm("" : "+r"(a6), "+r"(a7), "+r"(call_arg));
                    fn_800F93A4(call_arg, 0x77, 0, a6, a7);
                }
                (*(unsigned int *)(player + 0x8c)) |= 0x41000;
                (*(float *)(player + 0x184)) = 0.0f;
                (*(float *)(player + 0x188)) = 0.0f;
                (*(float *)(player + 0x18c)) = 3000.0f;
                (*(float *)(player + 0x194)) = 1.5707963705062866f;
                fn_800050EC(0, 0, 0);
                fn_80004FF8(-79.30999755859375f, 90.0f, 727.2999877929688f, 0.2199999988079071f,
                            7.820000171661377f, 150.0f);
                (*(float *)(scene + 0x18)) = 2.319999933242798f;
                (*(short *)(event + 0x9c)) = 0;
                event[0x90]++;
            } while (0);
        }
        break;
    case 41:
        if ((*(short *)(event + 0x9c))++ > 100) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(145.0399932861328f, 320.0f, 541.3499755859375f, 0.6399999856948853f,
                        5.71999979019165f, 560.0f);
            (*(float *)(scene + 0x18)) = -0.17000000178813934f;
            (*(short *)(event + 0x9c)) = 60;
            (*(short *)(event + 0x9e)) = 0;
            event[0x90]++;
        }
        break;
    case 42:
        if ((*(short *)(event + 0x9c))++ > 30) {
            struct SceneAngles2 angles = lbl_8020B488[0];
            position.x = 580.0f;
            position.y = 730.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                int random = fn_8019D630() & 3;
                fn_800C52FC(other, 0x8000, 0xfe, 8, 0.9599999785423279f, 0, (float)random + 6.0f, 0.0f,
                            0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x80000000;
            (*(short *)(event + 0x9c)) = 0;
            if (++(*(short *)(event + 0x9e)) > 1)
                event[0x90]++;
        }
        break;
    case 43:
        if ((*(short *)(event + 0x9c))++ > 60) {
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 44:
        if ((*(short *)(event + 0x9c))++ > 15) {
            struct SceneAngles6 angles = lbl_8020B4A0[0];
            position.x = 580.0f;
            position.y = 730.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                int random = fn_8019D630() & 3;
                fn_800C52FC(other, 0x8000, 0xfe, 8, 0.9599999785423279f, 0, (float)random + 6.0f, 0.0f,
                            0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[0][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[1][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            fn_801710E8(&position.x, 20,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][0] * 3.1415927410125732f / 180.0f,
                        (float)angles.v[2][(*(short *)(event + 0x9e))][1] * 3.1415927410125732f / 180.0f);
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x80000000;
            (*(short *)(event + 0x9c)) = 0;
            if (++(*(short *)(event + 0x9e)) > 5)
                event[0x90]++;
        }
        break;
    case 45:
        if ((*(short *)(event + 0x9c))++ > 15) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(580.0f, 780.0f, 0.0f, 0.5699999928474426f, -0.6600000262260437f, 140.0f);
            (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) =
                0.30000001192092896f;
            position.x = 580.0f;
            position.y = 730.0f;
            position.z = 0.0f;
            other = fn_800C513C(0x2b7, 0, &position.x);
            if (other) {
                fn_800C52FC(other, 0x8000, 0xfe, 4, 0.9599999785423279f, 0, 10.0f, 0.0f, 0.0f);
                if (fn_8019D630() & 1)
                    (*(unsigned int *)(other + 0xd0)) |= 4;
            }
            fn_800E28FC(0x14000000, -1, 0, 210, 0);
            fn_801710E8(&position.x, 60, -1.0471975803375244f, 1.5707963705062866f);
            fn_801710E8(&position.x, 80, -0.6981317400932312f, 3.1415927410125732f);
            fn_801710E8(&position.x, 40, -0.3490658700466156f, 3.83972430229187f);
            fn_801710E8(&position.x, 50, 0.3490658700466156f, 0.0f);
            fn_801710E8(&position.x, 60, 0.8726646304130554f, 3.1415927410125732f);
            fn_801710E8(&position.x, 40, 0.1745329350233078f, 5.235988140106201f);
            (*(unsigned int *)(actor + 0x8c)) = ((*(unsigned int *)(actor + 0x8c)) | 6) & ~0x40000u;
            (*(float *)(actor + 0x60)) = 580.0f;
            (*(float *)(actor + 0x68)) = 0.0f;
            (*(float *)(actor + 0x70)) = -1.0f;
            (*(float *)(actor + 0x2d4)) = (*(float *)(actor + 0x64)) = 670.0f;
            fn_800A42C4(actor, 0x8000000a, 0, 2, 0);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x180000u) | 0x40000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x20000u;
            fn_8018996C(actor, 17);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 46:
        if ((*(short *)(event + 0x9c))++ > 1) {
            unsigned char *node = fn_8019D610((*(unsigned char **)(actor + 0x84)), 4);
            struct SceneVec projected;
            unsigned char *camera = lbl_80338248;
            (*(unsigned int *)(camera + 0)) |= 1;
            projected = *(struct SceneVec *)(node + 0xa0);
            fn_8019D768(&projected.x, (float *)(camera + 4));
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 47:
        if ((*(short *)(event + 0x9c))++ > 94) {
            (*(float *)(actor + 0x70)) += 0.01666666753590107f;
            if ((*(float *)(actor + 0x70)) > 0.0f)
                (*(float *)(actor + 0x70)) = 0.0f;
        }
        if (!((*(unsigned int *)(actor + 0x174)) & 0x20000)) {
            fn_800A42C4(actor, 0x80000001, 0, 2, 30);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 48:
        (*(float *)(actor + 0x70)) += 0.01666666753590107f;
        if ((*(float *)(actor + 0x70)) > 0.0f)
            (*(float *)(actor + 0x70)) = 0.0f;
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_8018B3E4(0x484, 120, 0, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 49:
        if ((*(short *)(event + 0x9c))++ > 120) {
            unsigned char *context = lbl_803381B0;
            (*(float *)(actor + 0x70)) = 0.0f;
            (*(unsigned int *)(context + 0xa98)) &= ~0x100u;
            (*(unsigned int *)(context + 0xa98)) &= ~0x80000000u;
            (*(float *)(actor + 0x70)) = 0.0f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 60;
        }
        break;
    case 60:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(570.0399780273438f, 780.0f, -4.079999923706055f, 0.7400000095367432f,
                    -0.41999998688697815f, 140.0f);
        (*(float *)(lbl_803381B0 + 0x1c00)) = (*(float *)(lbl_803381B0 + 0x1bfc)) = 2.0f;
        (*(short *)(event + 0x9c)) = 0;
        event[0x90]++;
        break;
    case 61:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800A42C4(actor, 0x8000000f, 0, 0, 30);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x180000u) | 0x40000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x20000u;
            fn_8012A5D0(0, 6.521999835968018f);
            fn_801920D0(2, lbl_80245EAC, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 62:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-75.30999755859375f, 100.0f, 733.3200073242188f, 0.15000000596046448f,
                        7.889999866485596f, 130.0f);
            (*(float *)(scene + 0x18)) = 2.619999885559082f;
            fn_800F93A4(player, 0x95, 0, 0, 0);
            fn_8012A5D0(1, 1.3700000047683716f);
            fn_801920D0(1, lbl_80245EC4, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 63:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(570.0399780273438f, 780.0f, -4.079999923706055f, 0.7400000095367432f,
                        -0.41999998688697815f, 140.0f);
            (*(float *)(scene + 0x18)) = -0.17000000178813934f;
            fn_800A42C4(actor, 0x80000010, 0, 0, 0);
            fn_8012A5D0(2, 4.126999855041504f);
            fn_801920D0(1, lbl_80245ED0, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 64:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-75.30999755859375f, 100.0f, 733.3200073242188f, 0.15000000596046448f,
                        7.889999866485596f, 130.0f);
            (*(float *)(scene + 0x18)) = 2.619999885559082f;
            fn_800F93A4(player, 0x96, 0, 0, 0);
            fn_8012A5D0(3, 7.431000232696533f);
            fn_801920D0(3, lbl_80245EDC, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 65:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(570.0399780273438f, 780.0f, -4.079999923706055f, 0.7400000095367432f,
                        -0.41999998688697815f, 140.0f);
            (*(float *)(scene + 0x18)) = -0.17000000178813934f;
            fn_800A42C4(actor, 0x80000011, 0, 0, 0);
            fn_8012A5D0(4, 6.52400016784668f);
            fn_801920D0(1, lbl_80245F00, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 66:
        if (!((*(unsigned int *)(actor + 0x174)) & 0x20000)) {
            fn_800A42C4(actor, 0x80000012, 0, 0, 6);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x100000u) | 0x80000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x60000u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 80;
        }
        break;
    case 80:
        (*(short *)(event + 0x9c))++;
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(570.0399780273438f, 780.0f, -4.079999923706055f, 0.7400000095367432f,
                        -0.41999998688697815f, 140.0f);
            (*(float *)(scene + 0x18)) = -0.17000000178813934f;
            fn_800A42C4(actor, 0x80000013, 0, 1, 30);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x180000u) | 0x40000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x20000u;
            fn_8012A5D0(5, 21.7810001373291f);
            fn_801920D0(5, lbl_80245F0C, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 81: {
        int alpha;
        (*(unsigned int *)(other + 0x8c)) |= 4;
        fn_800EA618(other + 0x250, actor, 7);
        alpha = other[0x277] + 16;
        if (alpha > 254)
            alpha = 255;
        other[0x277] = alpha;
        {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x1b0c)) -= 0.0010000000474974513f;
            (*(float *)(context + 0x1b10)) -= 0.002400000113993883f;
            if ((*(float *)(context + 0x1b0c)) <= -1.2217305898666382f)
                (*(float *)(context + 0x1b0c)) = -1.2217305898666382f;
        }
        (*(float *)(scene + 0x18)) -= 0.0020000000949949026f;
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-75.30999755859375f, 100.0f, 733.3200073242188f, 0.15000000596046448f,
                        7.889999866485596f, 130.0f);
            (*(float *)(scene + 0x18)) = 2.619999885559082f;
            fn_800F93A4(player, 0x97, 0, 0, 0);
            fn_8012A5D0(6, 4.2270002365112305f);
            fn_801920D0(1, lbl_80245F48, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    }
    case 82:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(265.6700134277344f, 440.0f, 372.94000244140625f, -0.5799999833106995f,
                        8.130000114440918f, 1060.0f);
            (*(float *)(scene + 0x18)) = 2.619999885559082f;
            fn_800A42C4(actor, 0x80000013, 0, 1, 0);
            fn_8012A5D0(7, 11.223999977111816f);
            fn_801920D0(3, lbl_80245F54, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 83: {
        unsigned char *context = lbl_803381B0;
        (*(float *)(context + 0x1b10)) += 0.0012000000569969416f;
        if ((*(float *)(context + 0x1b10)) > 9.149999618530273f)
            (*(float *)(context + 0x1b10)) = 9.149999618530273f;
    }
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-75.30999755859375f, 100.0f, 733.3200073242188f, 0.15000000596046448f,
                        7.889999866485596f, 130.0f);
            (*(float *)(scene + 0x18)) = 2.619999885559082f;
            fn_800F93A4(player, 0x98, 0, 0, 0);
            fn_8012A5D0(8, 3.3440001010894775f);
            fn_801920D0(1, lbl_80245F78, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 84:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(570.0399780273438f, 780.0f, -4.079999923706055f, 0.7400000095367432f,
                        -0.41999998688697815f, 140.0f);
            (*(float *)(scene + 0x18)) = -0.17000000178813934f;
            fn_800A42C4(actor, 0x80000014, 0, 0, 0);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x180000u) | 0x40000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x20000u;
            fn_8012A5D0(9, 15.95300006866455f);
            fn_801920D0(4, lbl_80245F84, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 85:
        if (++(*(short *)(event + 0x9c)) == 160)
            (*(unsigned int *)(other + 0x8c)) &= ~4u;
        if (!((*(unsigned int *)(actor + 0x174)) & 0x20000)) {
            fn_800A42C4(actor, 0x80000015, 0, 0, 6);
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x400000u) | 0x200000;
            (*(unsigned int *)(actor + 0x17c)) =
                ((*(unsigned int *)(actor + 0x17c)) & ~0x100000u) | 0x80000;
            (*(unsigned int *)(actor + 0x17c)) &= ~0x60000u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 86:
        if (fn_8012A650()) {
            do {
                (*(short *)(event + 0x9c)) = 0;
                event[0x90] = 100;
            } while (0);
        }
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (!fn_8012A200(0))
            break;
        if (fn_8018AF60(event, 0))
            break;
        fn_8018B500(0xb9, 3, 1);
        event[0x90] = 110;
        /* fall through */
    case 110:
        fn_8019C7CC(other);
        (*(unsigned int *)(actor + 0x17c)) = ((*(unsigned int *)(actor + 0x17c)) & ~0x200000u) | 0x400000;
        (*(unsigned int *)(actor + 0x17c)) = ((*(unsigned int *)(actor + 0x17c)) & ~0x100000u) | 0x80000;
        (*(unsigned int *)(actor + 0x17c)) &= ~0x60000u;
        fn_8012A0E4(0, 2);
        fn_8018AB50(player, 1, 0.0f, 3000.0f, 0.0f);
        fn_8018AB50(actor, 1, 300.0f, 4176.0f, 3.1415927410125732f);
        (*(unsigned int *)(lbl_803381B0 + 0xc5c)) |= 0x80000000;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8016F14C(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *object, int state);
    extern int fn_80188E78(void *event, int index);
    extern int fn_8018AF60(void *object, int flags);
    extern void fn_8019C7CC(void *entity);
    extern void fn_801894D8(int enabled);
    extern void fn_8018AB50(void *object, int mode, float x, float y, float z);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    void *shared_actor = lbl_802C6280;
    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        /* fall through */
    case 1:
        if (fn_80188E78(event, 4))
            event[0x90] = 100;
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8018AF60(event, 4))
            break;
        event[0x90] = 110;
        /* fall through */
    case 110:
        fn_8019C7CC(*(void **)(event + 0xd8));
        fn_8019C7CC(*(void **)(event + 0xdc));
        fn_801894D8(1);
        fn_8018AB50(shared_actor, 1, 0.0f, 3000.0f, 0.0f);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

struct StageCueActor;

void fn_8016F25C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern int fn_8009F7C4(int);
    extern void fn_8018A344(int,int);
    extern void fn_800D75D4(int);
    extern int fn_80190B90(void *,int,int), fn_80190FA4(void *,int,int);
    extern void fn_80191B7C(unsigned char *,float,float,float,float);
    extern int fn_801911D0(void *,int);
    extern int fn_80191DDC(unsigned char *,float,float,float,float,float,float,float);
    extern void fn_8009FEC0(int,int,unsigned int);
    extern int fn_800F93A4(unsigned char *,unsigned int,unsigned int,int,unsigned int);
    extern void fn_8018A634(void *,int);
    extern void *fn_8009F3C4(int,int,int,int,float,int,float,float,float,unsigned int,int,int);
    extern void fn_8018A6A0(void *,int,float,float,float,float,float);
    extern int fn_800A42C4(unsigned char *,unsigned int,unsigned int,int,unsigned int);
    extern void *fn_8019D610(void *,int);
    extern void fn_800050EC(int,int,int);
    extern void fn_80004FF8(float,float,float,float,float,float);
    extern void fn_8012A5D0(int,float);
    extern void fn_801920D0(int,void *,unsigned int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *,int *);
    extern void fn_800D8528(struct StageCueActor *,int);
    extern int fn_800E348C(unsigned char *,unsigned int,unsigned int,int,unsigned int);
    extern int fn_8012A650(void);
    extern int fn_800E28FC(int,unsigned int,unsigned int,unsigned int,unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8018996C(void *,int);
    extern int fn_80005378(int,int,float);
    extern void fn_8019D768(float *,float *);
    extern void *fn_800C5228(int,int,float *,int);
    extern void fn_800C52FC(void *,unsigned int,unsigned int,int,float,int,float,float,float);
    extern void fn_80005490(short);
    extern int fn_8019D630(void);
    extern int fn_801711C8(unsigned char *,unsigned int,int);
    extern int fn_8012A4B0(void),fn_801915AC(void *,int),fn_80192A6C(void);
    extern void fn_8012A478(void), fn_8018A744(void *,int),fn_8019CAC0(void *);
    extern void fn_8012A368(int),fn_8012A0E4(int,int),fn_8012A1C0(int);
    extern int fn_8018AF60(void *,int),fn_8012A4FC(int,int),fn_80191928(unsigned char *,int,int);
    extern unsigned char lbl_80245FB4[];
    extern unsigned char lbl_80245FC0[];
    extern unsigned char lbl_80245FCC[];
    extern unsigned char lbl_80245FD8[];
    extern unsigned char lbl_80245FE4[];
    extern unsigned char lbl_80245FF0[];
    extern unsigned char lbl_80246008[];
    extern unsigned char lbl_80246020[];
    struct Vector { float x,y,z; } projected __attribute__((aligned(8))), position __attribute__((aligned(8)));
    struct Actor {
        unsigned char pad0[0x60];
        float field60;
        float field64;
        float field68;
        unsigned char pad6c[0x4];
        float field70;
        unsigned char pad74[0x10];
        unsigned char * field84;
        unsigned char pad88[0x4];
        unsigned int field8c;
        unsigned char pad90[0x74];
        float field104;
        unsigned char pad108[0x6c];
        unsigned int field174;
        unsigned char pad178[0x4];
        unsigned int field17c;
        unsigned char pad180[0x4];
        float field184;
        float field188;
        float field18c;
        unsigned char pad190[0x4];
        float field194;
        unsigned char pad198[0x12c];
        int field2c4;
        short field2c8;
        unsigned char pad2ca[0x2];
        unsigned char * field2cc;
        unsigned char pad2d0[0x4];
        float field2d4;
        unsigned char pad2d8[0x4d0];
        unsigned int field7a8;
        unsigned char pad7ac[0x40];
        float field7ec;
        unsigned char pad7f0[0x1e2];
        short field9d2;
        unsigned char pad9d4[0x6a0];
        unsigned char * field1074;
        unsigned char * field1078;
    };
    struct Event { unsigned char pad[0x90]; unsigned char state,sub,index; unsigned char pad93[9]; short timer,random; };
    struct Event *e=(struct Event *)event;
    unsigned char *actor=(*(unsigned char **)((unsigned char *)(event)+(0xd8)));
    unsigned char *work=(*(unsigned char **)((unsigned char *)(lbl_803381B0)+(0x18)));
    unsigned char *player=lbl_802C6280;
    unsigned char *camera=lbl_803381B0+0xdf20;
    unsigned char *effect;
    unsigned char *node;
    unsigned char *context0;
    unsigned char *context1;
    unsigned char *context2;
    unsigned char *context3;
    unsigned char *context4;
    unsigned char *context5;
    unsigned char *context6;
    unsigned char *context7;
    unsigned char *context8;
    unsigned char *context9;
    unsigned char *context10;
    unsigned int tail_state; unsigned int tail_zero;
    fn_8018ADAC(event,0);
    switch(e->state) {
    case 0:
        if(fn_8009F7C4(0xa9)) {
            fn_8018A344(3,3);
            fn_800D75D4(11);
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa98)))&=~0x40000000u;
            e->state++;
            e->timer=0;
            e->index=e->sub=0;
        }
        break;
    case 1:
        if(fn_80190B90(event,0xa9,0)) { e->state++; e->index=e->sub=0; };
        break;
    case 2:
        if(fn_80190FA4(event,0xa9,1)) { e->state++; e->index=e->sub=0; };
        break;
    case 3:
        fn_80191B7C(event,418.0f,32.0f,-32.0f,-1.5707963705062866f);
        if(fn_801911D0(event,0)) {
            e->state++; e->timer=0; e->index=e->sub=0;
        }
        break;
    case 4:
        if(fn_80191DDC(event,416.0f,96.0f,-29.0f,0.15000000596046448f,208.0f,0.10646508634090424f,4.329999923706055f)) {
            e->timer=0; e->state=10;
        }
        break;
    case 10:
        if(e->timer++>140) {
            fn_8018A344(1,3);
            fn_8009FEC0(0xa9,3,6);
            fn_8009FEC0(0x6c,4,6);
            fn_8009FEC0(0xe4,4,6);
            fn_8009FEC0(0xef,4,6);
            fn_8009FEC0(0xf0,4,6);
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa80)))&=~0x2000000u;
            {
                register int a5 asm("r5")=0;
                register int a6 asm("r6")=1;
                register int a7 asm("r7")=10;
                unsigned char *call_arg=player;
                asm("" : "+r"(call_arg) : "r"(a5), "r"(a6), "r"(a7));
                fn_800F93A4(call_arg,0,a5,a6,a7);
            }
            fn_8018A634(player,1);
            ((struct Actor *)player)->field8c|=0xb000;
            ((struct Actor *)player)->field7a8&=~0x20u;
            ((struct Actor *)player)->field2c8=-1;
            ((struct Actor *)player)->field7ec=0.0f;
            context0=lbl_803381B0;
            (*(short *)((unsigned char *)((*(unsigned char **)((unsigned char *)(context0)+(0))))+(0x2c8)))=-1;
            ((struct Actor *)player)->field2c4=0;
            (*(int *)((unsigned char *)((*(unsigned char **)((unsigned char *)(context0)+(0))))+(0x2c4)))=0;
            (*(unsigned int *)((unsigned char *)(context0)+(0xa8c)))&=~0x2000000u;
            (*(unsigned int *)((unsigned char *)(context0)+(0xa8c)))&=~0x10000u;
            actor=fn_8009F3C4(-1,0x2b707,0xa9,0,2.7799999713897705f,255,-47.0f,0.0f,43.0f,0x100201,255,0);
            (*(unsigned char **)((unsigned char *)(event)+(0xd8)))=actor;
            fn_8018A6A0(actor,1,-47.0f,0.0f,43.0f,2.7799999713897705f,1.0f);
            fn_800A42C4(actor,0x80000016,0,1,0);
            ((struct Actor *)actor)->field9d2=1;
            ((struct Actor *)actor)->field17c&=~0x400000u;
            ((struct Actor *)actor)->field17c|=0x200000u;
            ((struct Actor *)actor)->field17c&=~0x180000u;
            ((struct Actor *)actor)->field17c|=0x40000u;
            ((struct Actor *)actor)->field17c&=~0x20000u;
            ((struct Actor *)actor)->field2cc=(unsigned char *)fn_8019D610(((struct Actor *)actor)->field84,4)+0xa0;
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa70)))|=0x2000;
            fn_800050EC(0,0,1);
            fn_80004FF8(25.049999237060547f,52.869998931884766f,-20.959999084472656f,0.25f,4.610000133514404f,160.0f);
            context1=lbl_803381B0;
            (*(float *)((unsigned char *)(context1)+(0x1c00)))=(*(float *)((unsigned char *)(context1)+(0x1bfc)))=1.0f;
            { fn_8012A5D0(10,4.614999771118164f); fn_801920D0(1,lbl_80245FB4,0); };
            fn_800D8464((struct StageCueActor *)player,fn_8011825C(14));
            fn_800D8464((struct StageCueActor *)actor,fn_8011825C(12));
            fn_800D8528((struct StageCueActor *)player,0x300);
            fn_800D8528((struct StageCueActor *)actor,0x300);
            { e->state++; e->timer=0; };
        }
        break;
    case 11:
        if(((struct Actor *)actor)->field1074) fn_800E348C(((struct Actor *)actor)->field1074,1,0,1,0);
        if(((struct Actor *)actor)->field1078) fn_800E348C(((struct Actor *)actor)->field1078,1,0,1,0);
        { e->state++; e->timer=0; };
        break;
    case 12:
        (*(float *)((unsigned char *)(work)+(0x18)))-=0.10000000149011612f;
        if((*(float *)((unsigned char *)(work)+(0x18)))<-2.16) (*(float *)((unsigned char *)(work)+(0x18)))=-2.1600000858306885f;
        if(fn_8012A650()) {
            fn_800050EC(0,0,0);
            fn_80004FF8(-18.229999542236328f,52.869998931884766f,-9.710000038146973f,0.2199999988079071f,2.930000066757202f,120.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=-2.7899999618530273f;
            { fn_8012A5D0(18,3.99399995803833f); fn_801920D0(1,lbl_80245FC0,0); };
            { e->state++; e->timer=0; };
        }
        break;
    case 13:
        if(fn_8012A650()) {
            { int handle=fn_800E28FC(0x4000000,0,255,10,0); context2=lbl_803381B0; (*(int *)((unsigned char *)(event)+(0x198)))=handle; }
            (*(unsigned int *)((unsigned char *)(context2)+(0xa70)))|=0x20;
            (*(unsigned int *)((unsigned char *)(context2)+(0xa98)))|=0xc0;
            camera[0xd6]=2;
            e->timer=0; e->state=20;
        }
        break;
    case 20:
        if(fn_800E2A20((*(int *)((unsigned char *)(event)+(0x198))))) {
            context10=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context10)+(0xa80)))|=0x8000;
            (*(unsigned int *)((unsigned char *)(context10)+(0xa80)))|=0xf0000;
            { e->state++; e->timer=0; };
        }
        break;
    case 21:
        if(e->timer++>10) {
            fn_800E2A5C((*(int *)((unsigned char *)(event)+(0x198))));
            context3=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context3)+(0xa80)))|=0x8000;
            (*(unsigned int *)((unsigned char *)(context3)+(0xa80)))&=~0xc0000u;
            (*(unsigned int *)((unsigned char *)(context3)+(0xa80)))|=0x30000;
            fn_800050EC(0,0,0);
            fn_80004FF8(-9.329999923706055f,75.0f,14.300000190734863f,0.18000000715255737f,6.239999771118164f,100.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=0.0f;
            ((struct Actor *)player)->field60=0.0f; ((struct Actor *)player)->field64=0.0f; ((struct Actor *)player)->field68=0.0f;
            ((struct Actor *)player)->field8c&=~0x40000u;
            ((struct Actor *)player)->field70=0.0f; ((struct Actor *)player)->field2d4=0.0f;
            {
                register int a5 asm("r5")=0;
                register int a6 asm("r6")=0;
                register int a7 asm("r7")=0;
                unsigned char *call_arg=player;
                asm("" : "+r"(call_arg) : "r"(a5), "r"(a6), "r"(a7));
                fn_800F93A4(call_arg,12,a5,a6,a7);
            }
            ((struct Actor *)player)->field104=0.10000000149011612f;
            fn_8018996C(player,9);
            ((struct Actor *)actor)->field2d4=((struct Actor *)actor)->field70=((struct Actor *)actor)->field64=((struct Actor *)actor)->field60=0.0f;
            ((struct Actor *)actor)->field68=1000.0f;
            ((struct Actor *)actor)->field8c&=~0x40000u;
            fn_800E28FC(0x14000000,255,0,60,0);
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; (*(float *)((unsigned char *)(camera)+(4)))=256.0f; (*(float *)((unsigned char *)(camera)+(8)))=224.0f;
            context4=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context4)+(0xa98)))|=0x500;
            (*(unsigned int *)((unsigned char *)(context4)+(0xa98)))&=~0xc0u;
            (*(unsigned int *)((unsigned char *)(context4)+(0xa70)))&=~0x20u;
            { e->state++; e->timer=0; };
        }
        break;
    case 22:
        if((float)e->timer==50.0f) {
            fn_800E28FC(0x14000000,-1,0,20,0);
            fn_80005378(2,20,10.0f);
            node=fn_8019D610(((struct Actor *)player)->field84,11);
            position=*(struct Vector *)(node+0xa0);
            fn_8019D768(&position.x,&projected.x);
            effect=fn_800C5228(0x107,0,&projected.x,0x16);
            if(effect) fn_800C52FC(effect,0x8000,0xfe,5,1.0f,0,10.0f,0.0f,0.0f);
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; *(struct Vector *)(camera+4)=projected;
        }
        if((float)e->timer++>110.0f) {
            fn_800F93A4(player,13,0,0,1);
            ((struct Actor *)player)->field104=0.10000000149011612f;
            { e->state++; e->timer=0; };
        }
        break;
    case 23:
        if((float)e->timer==60.0f) {
            fn_800E28FC(0x14000000,-1,0,20,0);
            fn_80005378(2,20,10.0f);
            node=fn_8019D610(((struct Actor *)player)->field84,7);
            position=*(struct Vector *)(node+0xa0);
            fn_8019D768(&position.x,&projected.x);
            effect=fn_800C5228(0x107,0,&projected.x,0x16);
            if(effect) fn_800C52FC(effect,0x8000,0xfe,5,1.0f,0,10.0f,0.0f,0.0f);
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; *(struct Vector *)(camera+4)=projected;
        }
        if((float)e->timer++>120.0f) {
            do{fn_800F93A4(player,27,0,0,1);}while(0);
            fn_8018996C(player,13);
            ((struct Actor *)player)->field104=0.10000000149011612f;
            { e->state++; e->timer=0; };
        }
        break;
    case 24:
        if((float)e->timer==120.0f) {
            fn_800E28FC(0x14000000,-1,0,20,0);
            fn_80005378(2,20,10.0f);
            projected.x=384.0f; projected.y=112.0f;
            effect=fn_800C5228(0x107,0,&projected.x,0x16);
            if(effect) fn_800C52FC(effect,0x8000,0xfe,5,1.0f,0,10.0f,0.0f,0.0f);
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; *(struct Vector *)(camera+4)=projected;
        }
        if((float)e->timer++>180.0f) {
            fn_800F93A4(player,15,1,0,1);
            ((struct Actor *)player)->field104=0.10000000149011612f; ((struct Actor *)player)->field70=-0.1745329350233078f;
            { e->state++; e->timer=0; };
        }
        break;
    case 25:
        if((float)e->timer==50.0f) {
            fn_800E28FC(0x14000000,-1,0,40,0);
            fn_80005378(2,40,20.0f);
            node=fn_8019D610(((struct Actor *)player)->field84,7);
            position=*(struct Vector *)(node+0xa0);
            fn_8019D768(&position.x,&projected.x);
            effect=fn_800C5228(0x107,0,&projected.x,0x16);
            if(effect) fn_800C52FC(effect,0x8000,0xfe,3,1.0f,0,10.0f,0.0f,0.0f);
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; *(struct Vector *)(camera+4)=projected;
        }
        if((float)e->timer++>150.0f) {
            context5=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context5)+(0xa80)))|=0x8000;
            (*(unsigned int *)((unsigned char *)(context5)+(0xa80)))|=0xd0000;
            (*(unsigned int *)((unsigned char *)(context5)+(0xa80)))&=~0x20000u;
            fn_800050EC(0,0,0);
            fn_80004FF8(10.15999984741211f,92.87000274658203f,-22.989999771118164f,0.49000000953674316f,3.240000009536743f,100.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=-3.8399999141693115f;
            fn_8018996C(player,11);
((struct Actor *)player)->field70=0.0f; ((struct Actor *)player)->field68=1000.0f; ((struct Actor *)player)->field60=0.0f; ((struct Actor *)player)->field64=0.0f;
            ((struct Actor *)player)->field8c&=~0x40000u;
((struct Actor *)actor)->field70=3.1415927410125732f; ((struct Actor *)actor)->field8c&=~0x40000u; ((struct Actor *)actor)->field2d4=((struct Actor *)actor)->field68=((struct Actor *)actor)->field64=((struct Actor *)actor)->field60=0.0f;
            fn_800F93A4(actor,11,10,0,0);
            ((struct Actor *)actor)->field104=0.10000000149011612f;
            { fn_8012A5D0(19,2.184999942779541f); fn_801920D0(1,lbl_80245FCC,0); };
            (*(unsigned int *)((unsigned char *)(camera)+(0)))|=1; (*(float *)((unsigned char *)(camera)+(4)))=256.0f; (*(float *)((unsigned char *)(camera)+(8)))=224.0f;
            { e->state++; e->timer=0; };
        }
        break;
    case 26:
        if(e->timer++>48) {
            (*(int *)((unsigned char *)(event)+(0x198)))=fn_800E28FC(0x4000000,0,255,120,0);
            (*(int *)((unsigned char *)(event)+(0xd0)))=fn_80005378(2,-1,10.0f);
            e->timer=0; e->state=30;
        }
        break;
    case 30:
        if(fn_800E2A20((*(int *)((unsigned char *)(event)+(0x198)))) && fn_8012A650()) {
            fn_800E2A5C((*(int *)((unsigned char *)(event)+(0x198))));
            fn_80005490((*(short *)((unsigned char *)(event)+(0xd2))));
            context6=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context6)+(0xa98)))&=~0x400u;
            (*(unsigned int *)((unsigned char *)(context6)+(0xa98)))&=~0x100u;
            (*(unsigned int *)((unsigned char *)(context6)+(0xa80)))&=~0xf8000u;
            fn_800050EC(0,0,0);
            fn_80004FF8(223.5399932861328f,52.869998931884766f,-67.16000366210938f,0.03999999910593033f,3.2899999618530273f,500.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=-3.490000009536743f;
            ((struct Actor *)player)->field8c|=0x40000;
            ((struct Actor *)player)->field184=1133.0f; ((struct Actor *)player)->field188=27.6200008392334f; ((struct Actor *)player)->field18c=1945.0f; ((struct Actor *)player)->field194=-1.5707963705062866f;
            {
                unsigned char *call_arg=player;
                asm("" : "+r"(call_arg));
                fn_800F93A4(call_arg,0,0,1,60);
            }
            {
                float player_speed=1.0f;
                ((struct Actor *)player)->field104=player_speed;
                {
                    register unsigned flags asm("r0")=((struct Actor *)actor)->field8c;
                    register float vx asm("fr12")=760.0f;
                    register float vzero asm("fr11")=0.0f;
                    register float vz asm("fr13")=2046.0f;
                    register float vyaw asm("fr0")=1.5707963705062866f;
                    ((struct Actor *)actor)->field8c=flags|0x40000;
                    ((struct Actor *)actor)->field184=vx;
                    ((struct Actor *)actor)->field18c=vz;
                    ((struct Actor *)actor)->field194=vyaw;
                    ((struct Actor *)actor)->field2d4=((struct Actor *)actor)->field188=vzero;
                }
            }
            fn_800A42C4(actor,0x80000017,0,0,0);
            ((struct Actor *)actor)->field104=1.0f;
            fn_800E28FC(0x14000000,255,0,60,0);
            { fn_8012A5D0(20,3.9609999656677246f); fn_801920D0(1,lbl_80245FD8,0); };
            { e->state++; e->timer=0; };
        }
        break;
    case 31:
        if(!(((struct Actor *)actor)->field174&0x20000)) {
            fn_800A42C4(actor,0x80000018,0,1,6);
            { e->state++; e->timer=0; };
        }
        break;
    case 32:
        if(fn_8012A650()) {
            fn_800050EC(0,0,0);
            fn_80004FF8(412.30999755859375f,92.87000274658203f,-34.47999954223633f,0.10999999940395355f,4.400000095367432f,170.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=-2.094395160675049f;
            fn_800F93A4(player,0x99,0,0,0);
            ((struct Actor *)player)->field17c&=~0x1000000u;
            ((struct Actor *)player)->field17c|=0x800000;
            ((struct Actor *)player)->field17c&=~0x600000u;
            ((struct Actor *)player)->field17c|=0x100000;
            ((struct Actor *)player)->field17c&=~0x80000u;
            { fn_8012A5D0(11,4.066999912261963f); fn_801920D0(1,lbl_80245FE4,0); };
            { e->state++; e->timer=0; };
        }
        break;
    case 33:
        if(fn_8012A650() && !(((struct Actor *)player)->field174&0x20000)) {
            fn_800F93A4(player,0x2d,0,0,10);
            ((struct Actor *)player)->field104=0.699999988079071f;
            { fn_8012A5D0(21,3.7360000610351562f); fn_801920D0(2,lbl_80245FF0,0); };
            { e->state++; e->timer=0; };
        }
        break;
    case 34:
        if(e->timer++>40) {
            ((struct Actor *)player)->field104=1.0f;
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa98)))|=0x100500;
            fn_800E28FC(0x14000000,-1,0,60,0);
            { e->state++; e->timer=0; };
        }
        break;
    case 35:
        if(e->timer++>72) {
            context7=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context7)+(0xa98)))&=~0x400u;
            (*(unsigned int *)((unsigned char *)(context7)+(0xa98)))&=~0x100u;
            fn_800F93A4(player,0x2e,0,0,10);
            ((struct Actor *)player)->field104=0.699999988079071f;
            { e->state++; e->timer=0; };
        }
        break;
    case 36:
        if(e->timer++>70) {
            ((struct Actor *)player)->field104=1.0f;
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa98)))|=0x100500;
            fn_800E28FC(0x14000000,-1,0,60,0);
            { e->state++; e->timer=0; };
        }
        break;
    case 37:
        if(fn_8012A650()) { e->state++; e->timer=0; };
        break;
    case 38:
        if(e->timer++>60) {
            context8=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context8)+(0xa98)))&=~0x400u;
            (*(unsigned int *)((unsigned char *)(context8)+(0xa98)))&=~0x100u;
            e->timer=0; e->state=40;
        }
        break;
    case 40:
        fn_800050EC(0,0,0);
        fn_80004FF8(-6.699999809265137f,72.87000274658203f,25.81999969482422f,-0.4099999964237213f,1.8899999856948853f,130.0f);
        (*(float *)((unsigned char *)(work)+(0x18)))=3.1415927410125732f;
        {
            register float vx asm("fr12")=660.0f;
            register float vzero asm("fr11")=0.0f;
            register float vz asm("fr13")=2046.0f;
            register float vyaw asm("fr0")=1.7999999523162842f;
            ((struct Actor *)actor)->field8c|=0x40000;
            ((struct Actor *)actor)->field184=vx;
            ((struct Actor *)actor)->field18c=vz;
            ((struct Actor *)actor)->field194=vyaw;
            ((struct Actor *)actor)->field2d4=((struct Actor *)actor)->field188=vzero;
        }
        fn_800A42C4(actor,0x80000019,0,0,0);
        if(((struct Actor *)actor)->field1074) fn_800E348C(((struct Actor *)actor)->field1074,2,0,1,0);
        if(((struct Actor *)actor)->field1078) fn_800E348C(((struct Actor *)actor)->field1078,2,0,1,0);
        ((struct Actor *)actor)->field104=1.0f;
        { fn_8012A5D0(12,4.806000232696533f); fn_801920D0(2,lbl_80246008,0); };
        if(1) { { tail_state=e->state+1; tail_zero=0; (*(short *)((unsigned char *)(event)+(0x9e)))=tail_zero; goto shared_update;} }
        break;
    case 41:
        if(e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%20)+30;
            fn_801711C8(event,e->random,0);
        }
        if(fn_8012A650()) { { tail_state=e->state+1; tail_zero=0; (*(short *)((unsigned char *)(event)+(0x9e)))=tail_zero; goto shared_update;} }
        break;
    case 42:
        if(e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%10)+20;
            fn_801711C8(event,e->random,0);
        }
        if(e->timer++>30) {
            fn_800050EC(0,0,0);
            fn_80004FF8(412.30999755859375f,92.87000274658203f,-34.47999954223633f,0.10999999940395355f,4.400000095367432f,170.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=-2.094395160675049f;
            fn_800E28FC(0x14000000,-1,0,60,0);
            ((struct Actor *)player)->field8c|=0x40000;
            ((struct Actor *)player)->field184=1133.0f; ((struct Actor *)player)->field188=27.6200008392334f; ((struct Actor *)player)->field18c=1945.0f; ((struct Actor *)player)->field194=-1.5707963705062866f;
            fn_800F93A4(player,0x79,0,1,0);
            ((struct Actor *)player)->field104=1.0f;
            { e->state++; e->timer=0; };
        }
        break;
    case 43:
        if(e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%5)+10;
            fn_801711C8(event,e->random,0);
        }
        if(e->timer++>30) {
            fn_800050EC(0,0,0);
            fn_80004FF8(-3.4000000953674316f,52.869998931884766f,3.700000047683716f,0.25f,2.4100000858306885f,160.0f);
            fn_800A42C4(actor,0x8000001a,0,0,0);
            if(((struct Actor *)actor)->field1074) fn_800E348C(((struct Actor *)actor)->field1074,1,0,1,0);
            if(((struct Actor *)actor)->field1078) fn_800E348C(((struct Actor *)actor)->field1078,1,0,1,0);
            (*(float *)((unsigned char *)(work)+(0x18)))=3.1415927410125732f;
            actor[0x277]=255;
            ((struct Actor *)actor)->field8c|=0x10;
            fn_8012A5D0(23,11.760000228881836f);
            { e->state++; e->timer=0; };
        }
        break;
    case 44:
        if(e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%5)+10;
            fn_801711C8(event,e->random,0);
        }
        if(e->timer++>429) {
            {int handle=fn_800E28FC(0x4000000,0,-1,120,0); tail_state=e->state+1; tail_zero=0; (*(int *)((unsigned char *)(event)+(0x198)))=handle;}
            goto shared_update;
        }
        break;
    case 45:
        if(e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%5)+10;
            fn_801711C8(event,e->random,0);
        }
        actor[0x277]-=2;
        if(actor[0x277]<=15) actor[0x277]=0;
        if(fn_800E2A20((*(int *)((unsigned char *)(event)+(0x198))))) {
            actor[0x277]=0;
            ((struct Actor *)actor)->field8c&=~0x4u;
            { e->state++; e->timer=0; };
        }
        break;
    case 46:
        if(fn_8012A650()) { e->timer=0; e->state=50; }
        break;
    case 50:
        if(e->timer++>0) {
            fn_800050EC(0,0,0);
            fn_80004FF8(31.93000030517578f,112.87000274658203f,-96.19999694824219f,-0.550000011920929f,4.190000057220459f,750.0f);
            fn_800E2A5C((*(int *)((unsigned char *)(event)+(0x198))));
            fn_800E28FC(0x14000000,-1,0,60,0);
            { e->state++; e->timer=0; };
        }
        break;
    case 51:
        if(e->timer<90 && e->random--<=0) {
            e->random=(unsigned char)((unsigned int)fn_8019D630()%20)+20;
            fn_801711C8(event,e->random,0);
        }
        if(e->timer++>180) {
            {int handle=fn_800E28FC(0x4000000,0,255,60,0); tail_state=e->state+1; tail_zero=0; (*(int *)((unsigned char *)(event)+(0x198)))=handle;}
            shared_update: e->state=tail_state; e->timer=tail_zero;
        }
        break;
    case 52:
        if(fn_800E2A20((*(int *)((unsigned char *)(event)+(0x198))))) { e->timer=0; e->state=60; }
        break;
    case 60:
        if(fn_8012A4B0()) {
            (*(unsigned int *)((unsigned char *)(lbl_803381B0)+(0xa80)))|=0x20f8400;
            { e->state++; e->index=e->sub=0; };
        }
        break;
    case 61:
        if(fn_801915AC(event,0)) { fn_8012A478(); { e->state++; e->index=e->sub=0; }; }
        break;
    case 62:
        if(fn_800E2A20((*(int *)((unsigned char *)(event)+(0x198)))) && fn_8012A4B0()) {
            if(fn_80192A6C()) { e->state=100; break; }
            fn_8018A744(event,0);
            fn_8018A344(1,3);
            fn_8009FEC0(0xa9,3,6);
            fn_8019CAC0((*(unsigned char **)((unsigned char *)(event)+(0x158))));
            context9=lbl_803381B0;
            (*(unsigned int *)((unsigned char *)(context9)+(0xa80)))|=0x8000;
            (*(unsigned int *)((unsigned char *)(context9)+(0xa80)))|=0xc0000;
            (*(unsigned int *)((unsigned char *)(context9)+(0xa80)))&=~0x30000u;
            fn_800050EC(0,0,0);
            fn_80004FF8(0.0f,100.0f,0.0f,-0.09000000357627869f,-0.7699999809265137f,100.0f);
            (*(float *)((unsigned char *)(work)+(0x18)))=1.7453292608261108f;
((struct Actor *)actor)->field2d4=((struct Actor *)actor)->field70=((struct Actor *)actor)->field68=((struct Actor *)actor)->field64=((struct Actor *)actor)->field60=0.0f;((struct Actor *)actor)->field8c&=~0x40000u;
            fn_800A42C4(actor,0x8000001b,0,0,0);
            ((struct Actor *)actor)->field8c&=~0x10u;
            ((struct Actor *)actor)->field8c|=4;
            actor[0x277]=255;
            ((struct Actor *)actor)->field104=1.0f;
            fn_800E2A5C((*(int *)((unsigned char *)(event)+(0x198))));
            fn_800E28FC(0x14000000,255,0,60,0);
            fn_8012A5D0(22,11.682000160217285f);
            fn_8012A368(22);
            fn_801920D0(3,lbl_80246020,0);
            fn_800D8464((struct StageCueActor *)actor,fn_8011825C(16));
            { e->state++; e->timer=0; };
        }
        break;
    case 63:
        (*(float *)((unsigned char *)(lbl_803381B0)+(0x1b24)))+=0.5f;
        if(e->timer++>249) {
            fn_800E28FC(0x4000000,0,255,180,0);
            fn_8012A0E4(1,11);
            { e->state++; e->timer=0; };
        }
        break;
    case 64:
        (*(float *)((unsigned char *)(lbl_803381B0)+(0x1b24)))+=0.5f;
        if(fn_8012A650()) {
            fn_800E28FC(0x4000000,0,255,180,0);
            e->timer=0; e->state=100; e->index=e->sub=0;
        }
        break;
    case 100:
        if(fn_8018AF60(event,4)) break;
        if(fn_8012A4FC(1,11)) fn_8012A1C0(0);
        e->state++;
    case 101:
        fn_80191928(event,5,1);
        break;
    }
}

int fn_801710E8(float *position, int value, float x_angle, float y_angle)
{
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800B1444(void *, void *, float);
    float output[3];
    float input[3];
    float x_rotation[12];
    float y_rotation[12];
    float rotation[12];

    input[0] = 0.0f;
    input[1] = 0.0f;
    input[2] = 800.0f;
    fn_801C85D8(x_rotation, 'x', x_angle);
    fn_801C85D8(y_rotation, 'y', y_angle);
    fn_801C83C4(y_rotation, x_rotation, rotation);
    fn_801C8A50(rotation, input, output);
    fn_801C8C60(position, output, output);
    fn_800B1444(position, output, (float)value);
    return 0;
}

int fn_801711C8(unsigned char *event, unsigned int duration, int variant)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_8019D630(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_801710E8(float *, int, float, float);
    struct AngleTable { short values[3][6][2]; };
    extern const struct AngleTable lbl_8020B920;
    struct AngleTable angles = lbl_8020B920;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    void *effect;
    int result;
    unsigned char index;
    int random;

    effect = fn_800C513C(0x2b7, 0, *(unsigned char **)(actor + 0x84) + 0xa0);
    if (effect != 0) {
        random = fn_8019D630() & 1;
        fn_8019D630();
        fn_800C52FC(effect, 0x8000, 0xfe, 14, 0.96f, random, 2.0f, 0.0f, 0.0f);
    }
    if (variant != 0)
        result = fn_800E28FC(0x04000000, -1, 0, duration, 0);
    else
        result = fn_800E28FC(0x14000000, -1, 0, duration, 0);
    index = (unsigned int)fn_8019D630() % 6;
    fn_801710E8((float *)(*(unsigned char **)(actor + 0x84) + 0xa0), 20,
                (float)angles.values[0][index][0] * 3.1415927f / 180.0f,
                (float)angles.values[0][index][1] * 3.1415927f / 180.0f);
    fn_801710E8((float *)(*(unsigned char **)(actor + 0x84) + 0xa0), 10,
                (float)angles.values[1][index][0] * 3.1415927f / 180.0f,
                (float)angles.values[1][index][1] * 3.1415927f / 180.0f);
    fn_801710E8((float *)(*(unsigned char **)(actor + 0x84) + 0xa0), 15,
                (float)angles.values[2][index][0] * 3.1415927f / 180.0f,
                (float)angles.values[2][index][1] * 3.1415927f / 180.0f);
    return result;
}

void fn_80171460(unsigned char *event) {
    if (event[0x90] == 0) {
        event[0x90]++;
    }
}

void fn_80171478(void) {
}

void fn_8017147C(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_8024604C[];
    extern unsigned char lbl_80246044[];

    fn_8018D1FC(event, 1, lbl_8024604C, lbl_80246044, 0);
}

void fn_801714B4(void *event)
{
    extern unsigned char lbl_80246060[];
    extern unsigned char lbl_80246058[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80246060, lbl_80246058, 1);
}

void fn_801714EC(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020B988[], lbl_8020B98C[], lbl_8020B990[];
    extern void fn_801C86F8(void *matrix, float x, float y, float z);
    unsigned char *object;

    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        break;
    case 1:
        for (object = *(unsigned char **)(lbl_803381B0 + 0xc);
             object < *(unsigned char **)(lbl_803381B0 + 0xc) + *(int *)(lbl_803381B0 + 0x40) * 0x7c8;
             object += 0x7c8) {
            switch (*(unsigned short *)(object + 0x7b8)) {
            case 0x126: case 0x127: case 0x128: case 0x129:
            case 0x12a: case 0x12b: case 0x12c: case 0x12d:
                *(unsigned int *)(object + 0x178) |= 0x10;
                *(float *)(object + 0xa4) -= lbl_8020B988[0];
                if (*(float *)(object + 0xa4) > lbl_8020B98C[0])
                    *(float *)(object + 0xa4) = lbl_8020B990[0];
                fn_801C86F8(object + 0x27c, lbl_8020B990[0], *(float *)(object + 0xa4), lbl_8020B98C[0]);
                break;
            }
        }
        break;
    }
}

struct StageCueActor;

void fn_801715E8(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_8018ADAC(void *, int);
    extern int fn_8012A4FC(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800D7A54(void *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A368(int);
    extern void fn_8012A5D0(int, float);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_801920D0(int, void *, unsigned int);
    extern int fn_8012A650(void);
    extern void fn_8012A548(int, int);
    extern int fn_8012A584(int, int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern unsigned char lbl_8024606C[], lbl_80246078[];
    extern const float lbl_8020B994[];
    extern const float lbl_8020B998[];
    extern const float lbl_8020B99C[];
    extern const float lbl_8020B9A0[];
    extern const float lbl_8020B9A4[];
    extern const float lbl_8020B9A8[];
    extern const float lbl_8020B9AC[];
    extern const float lbl_8020B9B0[];
    extern const float lbl_8020B9B4[];
    extern const float lbl_8020B9B8[];
    extern const float lbl_8020B9BC[];
    extern const float lbl_8020B9C0[];
    extern const float lbl_8020B9C4[];
    extern const float lbl_8020B9C8[];
    extern const float lbl_8020B9CC[];
    extern const float lbl_8020B9D0[];
    extern const float lbl_8020B9D4[];
    extern const float lbl_8020B9D8[];
    extern const float lbl_8020B9DC[];
    extern const float lbl_8020B9E0[];
    extern const float lbl_8020B9E4[];
    extern const float lbl_8020B9E8[];
    extern const float lbl_8020B9EC[];
    extern const float lbl_8020B9F0[];
    extern const float lbl_8020B9F4[];
    extern const float lbl_8020B9F8[];
    extern const float lbl_8020B9FC[];
    extern const float lbl_8020BA00[];
    extern const float lbl_8020BA04[];
    extern const float lbl_8020BA08[];
    extern const float lbl_8020BA0C[];
    unsigned char *player = lbl_802C6280;

    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x130) & 0x4000) {
            fn_8012A4FC(0, 0);
            *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x1000;
            fn_8019CF9C(event);
            break;
        }
        *(unsigned int *)(lbl_803381B0 + 0x130) |= 0x4000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x66, 4, 6);
        fn_8009FEC0(0x67, 4, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020B994[0], lbl_8020B998[0], lbl_8020B99C[0],
                    lbl_8020B9A0[0], lbl_8020B9A4[0], lbl_8020B9A8[0]);
        *(float *)(player + 0x184) = *(float *)(player + 0x1b4) = lbl_8020B9AC[0];
        *(float *)(player + 0x188) = *(float *)(player + 0x1b8) = *(float *)(player + 0x2d4) = lbl_8020B9B0[0];
        *(float *)(player + 0x18c) = *(float *)(player + 0x1bc) = lbl_8020B9B4[0];
        *(unsigned int *)(player + 0x7a8) |= 0x20;
        *(unsigned int *)(player + 0x8c) &= ~4u;
        *(short *)(event + 0x9c) = 0;
        event[0x90]++;
        /* fall through */
    case 1:
        if (fn_800D7A54(event)) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_8012A1C0(0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            {
                struct Context { unsigned char pad[0xa98]; unsigned int flags; };
                register struct Context *ctx = (struct Context *)lbl_803381B0;
                ctx->flags |= 0x1000;
                {
                    register unsigned char *call_arg asm("r3") = player;
                    /* Keep the call-local pointer live through argument setup. */
                    asm("" : "+r"(call_arg));
                    fn_800F93A4(call_arg, 6, 0, 0, 6);
                }
            }
*(unsigned int *)(player + 0x7a8) &= ~0x20u;
*(float *)(player + 0x7ec) = lbl_8020B9B8[0];
*(unsigned int *)(player + 0x8c) |= 4;
fn_8012A368(0);
*(short *)(event + 0x9c) = 0;
event[0x90]++;
        }
        break;
    case 3:
        if (*(float *)(player + 0x7ec) > lbl_8020B9BC[0])
            *(float *)(player + 0x7ec) += lbl_8020B9C0[0];
        else
            *(float *)(player + 0x7ec) += lbl_8020B9C4[0];
        *(float *)(player + 0x184) += lbl_8020B9C8[0];
        *(float *)(player + 0x18c) += lbl_8020B9CC[0];
        if (*(float *)(player + 0x184) > lbl_8020B9BC[0])
            *(float *)(player + 0x184) = lbl_8020B9BC[0];
        if (*(float *)(player + 0x188) <= lbl_8020B9B0[0]) {
            fn_800F93A4(player, 1, 0, 0, 6);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 4:
        if ((*(short *)(event + 0x9c))++ > 60) {
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 20;
        }
        break;
    case 20:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020B9D0[0], lbl_8020B9D4[0], lbl_8020B9D8[0],
                    lbl_8020B9DC[0], lbl_8020B9E0[0], lbl_8020B9E4[0]);
        fn_800F93A4(player, 0, 0, 1, 30);
        *(short *)(event + 0x9c) = 0;
        event[0x90]++;
        break;
    case 21:
        if ((*(short *)(event + 0x9c))++ > 30) {
            fn_8012A5D0(0, lbl_8020B9E8[0]);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(8));
            fn_801920D0(1, lbl_8024606C, 1);
            fn_800F93A4(player, 0, 0, 1, 60);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 22:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020B9EC[0], lbl_8020B9F0[0], lbl_8020B9F4[0],
                        lbl_8020B9F8[0], lbl_8020B9FC[0], lbl_8020BA00[0]);
            fn_800F93A4(player, 0x74, 0, 1, 60);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 23: {
        unsigned char *context;
        fn_800050EC(0, 0, 1);
        context = lbl_803381B0;
        *(float *)(context + 0x1afc) += lbl_8020BA04[0];
        *(float *)(context + 0x1c00) = *(float *)(context + 0x1bfc) = lbl_8020B9CC[0];
        if (*(float *)(context + 0x1afc) > lbl_8020BA08[0]) {
            *(float *)(context + 0x1afc) = lbl_8020BA08[0];
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    }
    case 24:
        if ((*(short *)(event + 0x9c))++ > 60) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020B9D0[0], lbl_8020B9D4[0], lbl_8020B9D8[0],
                        lbl_8020B9DC[0], lbl_8020B9E0[0], lbl_8020B9E4[0]);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(10));
            fn_801920D0(1, lbl_80246078, 1);
            fn_800F93A4(player, 0, 0, 1, 60);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A548(0, 0);
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A584(0, 0)) {
            if (fn_8018AF60(event, 0))
                break;
            fn_8012A4FC(0, 0);
            *(unsigned int *)(lbl_803381B0 + 0xa98) |= 0x1000;
            fn_8018AB50(player, 1, lbl_8020B9B0[0], lbl_8020BA0C[0], lbl_8020B9BC[0]);
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80171C40(void) {
}

void fn_80171C44(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8012A1C0(int);
    extern int fn_80129D10(int, int);
    extern int fn_8012A200(int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    extern const float lbl_8020BA10[], lbl_8020BA14[], lbl_8020BA18[], lbl_8020BA1C[], lbl_8020BA20[], lbl_8020BA24[];
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x134) & 0x80000000u) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0xb2, 0,
                lbl_8020BA10[0], 255, lbl_8020BA14[0], lbl_8020BA18[0], lbl_8020BA1C[0], 0x300201, 255, 0);
            event[0x90] = 100;
        } else if (*(float *)(player + 0x18c) >= lbl_8020BA20[0]) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0x66, 4, 6);
            fn_8009FEC0(0x67, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0x134) |= 0x80000000u;
            actor = fn_8009F3C4(-1, 0x6b707, 0xb2, 0,
                lbl_8020BA10[0], 255, lbl_8020BA14[0], lbl_8020BA18[0], lbl_8020BA1C[0], 0x300201, 255, 0);
            *(unsigned char **)(event + 0xd8) = actor;
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        if (fn_8012A200(0) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0) && !fn_8018AF60(event, 0)) {
            fn_8012A0E4(0, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x1000u;
            fn_8018AB50(actor, 1, lbl_8020BA18[0], lbl_8020BA1C[0], lbl_8020BA24[0]);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80171F18(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern int fn_8009F7C4(int kind);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8012A1C0(int channel);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_8009F844(int kind);
    extern void fn_80191B0C(float *, void *, float);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800D75D4(int group);
    extern void fn_800E2A5C(int index);
    extern int fn_8012A200(int channel);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern const float lbl_8020BA28[], lbl_8020BA2C[];

    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(0xb2)) {
            unsigned char *actor;
            fn_8018A344(3, 3);
            fn_8009FEC0(0x66, 4, 6);
            fn_8009FEC0(0x67, 4, 6);
            fn_8012A1C0(0);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            actor = fn_8009F844(0xb2);
            *(struct Vector *)(event + 0xb4) = *(struct Vector *)(*(unsigned char **)(actor + 0x84) + 0xa0);
            *(float *)(event + 0xa4) = lbl_8020BA28[0];
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        fn_80191B0C((float *)(event + 0xa4), event + 0xb4, lbl_8020BA2C[0]);
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800D75D4(11);
            fn_800E2A5C(*(int *)(event + 0x198));
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, -1, 255, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) &&
            fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 29) {
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0)) {
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            fn_8018A220(5, 2, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80172158(void *event)
{
    extern unsigned char lbl_802460B8[];
    extern unsigned char lbl_802460B0[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802460B8, lbl_802460B0, 0);
}

void fn_80172190(void *event)
{
    extern unsigned char lbl_802460CC[];
    extern unsigned char lbl_802460C4[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802460CC, lbl_802460C4, 1);
}

void fn_801721C8(unsigned char *event)
{
    if (event[0x90] == 0) {
        event[0x90]++;
    }
}

void fn_801721E0(void) {
}

void fn_801721E4(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int);
    extern int fn_80129D10(int, int);
    extern int fn_8012A200(int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    extern const float lbl_8020BA30[], lbl_8020BA34[], lbl_8020BA38[], lbl_8020BA3C[], lbl_8020BA40[];
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x134) & 0x40000000u) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0xb3, 0,
                lbl_8020BA30[0], 255, lbl_8020BA34[0], lbl_8020BA38[0], lbl_8020BA3C[0], 0x300201, 255, 0);
            event[0x90] = 100;
        } else if (*(float *)(player + 0x18c) >= lbl_8020BA40[0]) {
            fn_8018A344(1, 3);
            *(unsigned int *)(lbl_803381B0 + 0x134) |= 0x40000000u;
            actor = fn_8009F3C4(-1, 0x6b707, 0xb3, 0,
                lbl_8020BA30[0], 255, lbl_8020BA34[0], lbl_8020BA38[0], lbl_8020BA3C[0], 0x300201, 255, 0);
            *(unsigned char **)(event + 0xd8) = actor;
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        if (fn_8012A200(0) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0) && !fn_8018AF60(event, 0)) {
            fn_8012A0E4(0, 7);
            fn_8018AB50(actor, 1, lbl_8020BA38[0], lbl_8020BA3C[0], lbl_8020BA30[0]);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80172488(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern int fn_8009F7C4(int kind);
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int channel);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_8009F844(int kind);
    extern void fn_80191B0C(float *, void *, float);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800D75D4(int group);
    extern void fn_800E2A5C(int index);
    extern int fn_8012A200(int channel);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern const float lbl_8020BA44[], lbl_8020BA48[];

    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(0xb3)) {
            unsigned char *actor;
            fn_8018A344(3, 3);
            fn_8012A1C0(0);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            actor = fn_8009F844(0xb3);
            *(struct Vector *)(event + 0xb4) = *(struct Vector *)(*(unsigned char **)(actor + 0x84) + 0xa0);
            *(float *)(event + 0xa4) = lbl_8020BA44[0];
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        fn_80191B0C((float *)(event + 0xa4), event + 0xb4, lbl_8020BA48[0]);
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800D75D4(11);
            fn_800E2A5C(*(int *)(event + 0x198));
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, -1, 255, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) &&
            fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 29) {
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0)) {
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            fn_8018A220(5, 3, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_801726A8(void *event)
{
    extern unsigned char lbl_80246214[];
    extern unsigned char lbl_8024620C[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80246214, lbl_8024620C, 0);
}

void fn_801726E0(void *event)
{
    extern unsigned char lbl_80246228[];
    extern unsigned char lbl_80246220[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80246228, lbl_80246220, 1);
}

void fn_80172718(unsigned char *event) {
    if (event[0x90] == 0) {
        event[0x90]++;
    }
}

void fn_80172730(void) {
}

void fn_80172734(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020BA4C[], lbl_8020BA50[], lbl_8020BA54[];
    extern const float lbl_8020BA58[], lbl_8020BA5C[], lbl_8020BA60[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern int fn_80129D10(int, int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x134) & 0x20000000u) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0xb4, 0,
                lbl_8020BA4C[0], 255, lbl_8020BA50[0], lbl_8020BA54[0], lbl_8020BA58[0], 0x300201, 255, 0);
            event[0x90] = 100;
        } else if (*(float *)(player + 0x18c) <= lbl_8020BA5C[0]) {
            fn_8018A344(1, 3);
            *(unsigned int *)(lbl_803381B0 + 0x134) |= 0x20000000u;
            actor = fn_8009F3C4(-1, 0x6b707, 0xb4, 0,
                lbl_8020BA4C[0], 255, lbl_8020BA50[0], lbl_8020BA54[0], lbl_8020BA58[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        if (fn_8012A200(0) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0) && !fn_8018AF60(event, 0)) {
            fn_8012A0E4(0, 8);
            fn_8018AB50(actor, 1, lbl_8020BA50[0], lbl_8020BA60[0], lbl_8020BA4C[0]);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801729D8(unsigned char *event)
{
    struct PositionCopy { unsigned int x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020BA64[], lbl_8020BA68[];
    extern int fn_8009F7C4(int kind);
    extern void *fn_8009F844(int kind);
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_80129D10(int group, int sound);
    extern void fn_80191B0C(float *countdown, void *position, float reset);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800D75D4(int group);
    extern void fn_800E2A5C(int index);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8018A220(int, int, int, float, float, float);

    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(0xb4)) {
            unsigned char *actor;
            fn_8018A344(3, 3);
            fn_8012A1C0(0);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            actor = fn_8009F844(0xb4);
            *(struct PositionCopy *)(event + 0xb4) = *(struct PositionCopy *)(*(unsigned char **)(actor + 0x84) + 0xa0);
            *(float *)(event + 0xa4) = lbl_8020BA64[0];
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        fn_80191B0C((float *)(event + 0xa4), event + 0xb4, lbl_8020BA68[0]);
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800D75D4(11);
            fn_800E2A5C(*(int *)(event + 0x198));
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, -1, 255, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 29) {
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0)) {
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            fn_8018A220(5, 4, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80172BF8(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_802462EC[];
    extern unsigned char lbl_802462E4[];

    fn_8018D1FC(event, 1, lbl_802462EC, lbl_802462E4, 0);
}

void fn_80172C30(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80246300[];
    extern unsigned char lbl_802462F8[];

    fn_8018D1FC(event, 1, lbl_80246300, lbl_802462F8, 1);
}

void fn_80172C68(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8015E410(float *position);
    extern void fn_8015E5D8(void *actor);
    extern int fn_800EA708(void **output, int required, int excluded);
    extern int fn_8018A114(float *position, int index);
    extern void fn_8018E1F4(void *actor, int state);
    float position[3];
    void *actors[256];
    int first, second, count;
    short i;
    unsigned char *actor;

    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xb4) %
            (unsigned int)(10.0f / *(float *)(lbl_803381B0 + 0x52478)) == 0) {
            position[0] = 600.0f;
            position[1] = -50.0f;
            position[2] = 1300.0f;
            fn_8015E410(position);
            position[0] = 1600.0f;
            position[1] = -50.0f;
            position[2] = 1300.0f;
            fn_8015E410(position);
        }
        first = second = 0;
        count = fn_800EA708(actors, 0x20003, 0x80);
        for (i = 0; i < count; i++) {
            actor = actors[i];
            if (actor[0x97] == 1 || actor[0x97] == 3) {
                if (fn_8018A114((float *)(actor + 0x19c), 1))
                    first = 1;
                if (fn_8018A114((float *)(actor + 0x19c), 2))
                    second = 1;
                if (fn_8018A114((float *)(actor + 0x19c), 1) ||
                    fn_8018A114((float *)(actor + 0x19c), 2)) {
                    fn_8015E5D8(actor);
                    if (actor[0x97] == 1)
                        fn_8018E1F4(actor, 3);
                    if ((*(unsigned int *)(actor + 0x94) & 0xff0000ffu) == 0x04000003u)
                        fn_8018E1F4(actor, 3);
                    if ((*(unsigned int *)(actor + 0x94) & 0xff0000ffu) == 0xb5000003u)
                        fn_8018E1F4(actor, 3);
                }
            }
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xb4) %
            (unsigned int)(3.0f / *(float *)(lbl_803381B0 + 0x52478)) == 0) {
            if (first) {
                position[0] = 600.0f;
                position[1] = -50.0f;
                position[2] = 1300.0f;
                fn_8015E410(position);
            }
            if (second) {
                position[0] = 1600.0f;
                position[1] = -50.0f;
                position[2] = 1300.0f;
                fn_8015E410(position);
            }
        }
        break;
    }
}

void fn_80172F5C(void) {
}

void fn_80172F60(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020BA94[], lbl_8020BA98[], lbl_8020BA9C[];
    extern const float lbl_8020BAA0[], lbl_8020BAA4[], lbl_8020BAAC[], lbl_8020BAA8[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern int fn_80129D10(int, int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8019CF9C(void *);
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);

    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x134) & 0x10000000u) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(void **)(event + 0xd8) = fn_8009F3C4(-1, 0x6b707, 0xb5, 0,
                lbl_8020BA94[0], 255, lbl_8020BA98[0], lbl_8020BA9C[0], lbl_8020BAA0[0], 0x300201, 255, 0);
            event[0x90] = 100;
        } else if (*(float *)(player + 0x18c) <= lbl_8020BAA4[0] ||
                   *(float *)(player + 0x18c) >= lbl_8020BAA8[0]) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xa9, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0x134) |= 0x10000000u;
            actor = fn_8009F3C4(-1, 0x6b707, 0xb5, 0,
                lbl_8020BA94[0], 255, lbl_8020BA98[0], lbl_8020BA9C[0], lbl_8020BAA0[0], 0x300201, 255, 0);
            *(void **)(event + 0xd8) = actor;
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        if (fn_8012A200(0) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800E2A5C(*(int *)(event + 0x198));
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0) && !fn_8018AF60(event, 0)) {
            fn_8012A0E4(0, 9);
            fn_8018AB50(actor, 1, lbl_8020BA98[0], lbl_8020BAAC[0], lbl_8020BA94[0]);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80173228(unsigned char *event)
{
    struct PositionCopy { unsigned int x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020BAB0[], lbl_8020BAB4[];
    extern int fn_8009F7C4(int kind);
    extern void *fn_8009F844(int kind);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_8019CF9C(void *event);
    extern void fn_8012A1C0(int channel);
    extern int fn_8012A200(int channel);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_80129D10(int group, int sound);
    extern void fn_80191B0C(float *countdown, void *position, float reset);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800D75D4(int group);
    extern void fn_800E2A5C(int index);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8018A220(int, int, int, float, float, float);

    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(4) || fn_8009F7C4(0xb5)) {
            unsigned char *actor;
            int kind = 0xb5;
            if (fn_8009F7C4(4))
                kind = 4;
            fn_8018A344(3, 3);
            fn_8009FEC0(0xa9, 4, 6);
            fn_8012A1C0(0);
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            actor = fn_8009F844(kind);
            *(struct PositionCopy *)(event + 0xb4) = *(struct PositionCopy *)(*(unsigned char **)(actor + 0x84) + 0xa0);
            *(float *)(event + 0xa4) = lbl_8020BAB0[0];
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 1:
        fn_80191B0C((float *)(event + 0xa4), event + 0xb4, lbl_8020BAB4[0]);
        if (fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            fn_800D75D4(11);
            fn_800E2A5C(*(int *)(event + 0x198));
            *(int *)(event + 0x198) = fn_800E28FC(0x04000000, -1, 255, 20, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) && fn_800E2A20(*(unsigned int *)(event + 0x198))) {
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if ((*(short *)(event + 0x9c))++ > 29) {
            *(short *)(event + 0x9c) = 0;
            event[0x90] = 100;
        }
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8012A200(0)) {
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            fn_8018A220(5, 5, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80173480(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_802464A0[];
    extern unsigned char lbl_80246498[];

    fn_8018D1FC(event, 1, lbl_802464A0, lbl_80246498, 0);
}

void fn_801734B8(void *event)
{
    extern unsigned char lbl_802464E0[];
    extern unsigned char lbl_802464D8[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802464E0, lbl_802464D8, 1);
}

void fn_801734F0(unsigned char *event)
{
    struct Positions { float v[2][3]; } __attribute__((aligned(8)));
    struct Ids { int v[2]; };
    extern const struct Positions lbl_8020BAB8[];
    extern const struct Ids lbl_8020BAD0[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F49B4(int);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_800E9730(void *, float *, int, int);
    extern double func_801B5398(double);
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float matrix[12];
    float offset[3];
    struct Positions positions = lbl_8020BAB8[0];
    struct Ids ids = lbl_8020BAD0[0];
    unsigned char *player = lbl_802C6280;
    unsigned char *object;
    unsigned char *context;
    unsigned char *context1;
    unsigned char *context2;
    float previous;
    double y;
    short i;

    switch (event[0x90]) {
    case 0:
        *(float *)(event + 0xa4) = 0.0f;
        *(float *)(event + 0xa8) = 0.0f;
        *(float *)(event + 0xac) = 0.0f;
        event[0x90]++;
        break;
    case 1:
        *(float *)(event + 0xa4) += delta * 0.1f;
        if (*(float *)(event + 0xa4) >= 360.0f)
            *(float *)(event + 0xa4) -= 360.0f;
        fn_801C85D8(matrix, 'y', *(float *)(event + 0xa4) * 3.1415927f / 180.0f);
        previous = *(float *)(event + 0xa8);
        *(float *)(event + 0xa8) += delta;
        if (*(float *)(event + 0xa8) >= 360.0f)
            *(float *)(event + 0xa8) -= 360.0f;
        if ((*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x40000000u) &&
            previous <= 180.0f && *(float *)(event + 0xa8) > 180.0f)
            *(float *)(event + 0xa8) = 180.0f;
        object = fn_800F49B4(0x78);
        context1 = lbl_803381B0;
        *(float *)(object + 0x60) = *(float *)(context1 + 0x1e08);
        *(float *)(object + 0x64) = *(float *)(context1 + 0x1e18);
        *(float *)(object + 0x68) = *(float *)(context1 + 0x1e28);
        *(float *)(object + 0x70) += 0.008726646f;
        if (!(*(unsigned int *)(context1 + 0xa70) & 0x08000000u)) {
            for (i = 0; i < 2; i++) {
                object = fn_800F49B4(ids.v[i]);
                fn_801C8A50(matrix, positions.v[i], (float *)(object + 0x60));
                *(float *)(object + 0x70) = *(float *)(event + 0xa4) * 3.1415927f / 180.0f;
                y = *(float *)(event + 0xac);
                *(float *)(object + 0x64) = y +
                    func_801B5398(*(float *)(event + 0xa8) * 3.1415927f / 180.0f) * 150.0;
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = 1.4371976f;
                fn_800E9730(*(void **)(object + 0x304), offset, 1, 0);
            }
            context = lbl_803381B0;
            *(unsigned int *)(context + 0xa98) &= ~0x40000000u;
            if (*(float *)(player + 0x64) < 500.0f) {
                *(short *)(lbl_80338248 + 0x10a) = 64;
                *(unsigned int *)(context + 0xa98) |= 0x40000000u;
            }
            if (*(float *)(player + 0x64) < 200.0f) {
                context2 = lbl_803381B0;
                *(short *)(lbl_80338248 + 0x10a) = 128;
                *(unsigned int *)(context2 + 0xa98) |= 0x40000000u;
            }
            context = lbl_803381B0;
            if (*(int *)(context + 0xab0) < 0 || *(float *)(player + 0x64) < 540.0f) {
                *(float *)(context + 0x1af8) = 100.0f;
                *(float *)(context + 0x1b0c) = -0.251647f;
            } else {
                *(float *)(context + 0x1af8) = 200.0f;
                *(float *)(context + 0x1b0c) = 0.148353f;
            }
        }
        break;
    }
}

void fn_80173850(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_8020BB14[];
    extern int fn_800EA708(void **output, int required, int excluded);
    extern void fn_8018E65C(void *object, int kind, int index, int flags);
    extern void fn_8018D8C0(void *object, int index);
    void *objects[256];
    int count;
    short i;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u)) {
        switch (event[0x90]) {
        case 0:
            *(float *)(lbl_803381B0 + 0x52424) = lbl_8020BB14[0];
            event[0x90]++;
            break;
        case 1:
            count = fn_800EA708(objects, 0x22003, 0x20100080);
            for (i = 0; i < count; i++) {
                unsigned char *actor = objects[i];
                if (actor[0x97] == 1 || actor[0x97] == 3) {
                    fn_8018E65C(actor, 3, -1, 1);
                    fn_8018D8C0(actor, -1);
                }
            }
            break;
        }
    }
}

void fn_80173934(void) {
}

void fn_80173938(void *event)
{
    extern unsigned char lbl_802464F4[];
    extern unsigned char lbl_802464EC[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802464F4, lbl_802464EC, 0);
}

void fn_80173970(void *event)
{
    extern unsigned char lbl_80246508[];
    extern unsigned char lbl_80246500[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80246508, lbl_80246500, 1);
}

void fn_801739A8(unsigned char *event)
{
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern int fn_80192AA0(int), fn_80192C20(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801894D8(int);
    extern void fn_8018A744(void *, int);
    extern void fn_8018A344(int, int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A368(int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_800D8528(struct StageCueActor *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern float fn_8018D474(int, int, float, float);
    extern void fn_8012A5D0(int, float);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_800A4308(void *);
    extern void fn_8000365C(void *), fn_800036B8(int, float), fn_800036DC(int);
    extern int fn_8012A650(void);
    extern int fn_80005378(int, int, float);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int), fn_8018AF60(void *, int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8019CF9C(void *);
    extern unsigned char lbl_80246514[], lbl_80246520[], lbl_80246538[], lbl_80246550[], lbl_8024655C[], lbl_80246568[], lbl_8024658C[], lbl_80246598[], lbl_802465A4[], lbl_802465E0[], lbl_80246604[], lbl_80246628[];
    struct Event {
        unsigned char pad0[0x90];
        unsigned char state;
        unsigned char pad91[11];
        short timer;
        unsigned char pad9e[6];
        float x, y, z;
    };
    unsigned char *actor = (*(unsigned char * *)(event + 0xd8));
    unsigned char *work = (*(unsigned char * *)(lbl_803381B0 + 0x18));
    unsigned char *player = lbl_802C6280;
    unsigned char *second = (*(unsigned char * *)(event + 0xdc));
    int kind, variant;
    unsigned char *context;

    fn_8018ADAC(event, 0);
    switch (((struct Event *)event)->state) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6b707, 5, 1, 3.1415927410125732f, 255,
            0.0f, 550.0f, 2157.0f, 0x300201, 0, 0);
        (*(unsigned char * *)(event + 0xd8)) = actor;
        kind = fn_80192AA0(0);
        variant = fn_80192C20(0);
        second = fn_8009F3C4(-1, 0x747, kind, variant, 0.0f, 255,
            18.0f, 0.0f, 30.0f, 0x202, 255, 0);
        context = lbl_803381B0;
        (*(unsigned char * *)(event + 0xdc)) = second;
        if ((*(unsigned int *)(context + 0x134)) & 0x4000) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            fn_801894D8(1);
            ((struct Event *)event)->state = 110;
            break;
        }
        (*(unsigned int *)(context + 0x134)) |= 0x4000;
        fn_8018A744(event,0);
        fn_8018A344(1,3);
        fn_800A0094(0x28d,6);
        fn_8009FEC0(5,3,6);
        fn_8009FEC0(0x84,3,6);
        fn_8009FEC0(0xde,3,6);
        fn_8009FEC0(0xdf,3,6);
        fn_8009FEC0(0x6d,4,6);
        fn_8009FEC0(0x6e,4,6);
        fn_8009FEC0(0x6f,4,6);
        fn_8009FEC0(0x70,4,6);
        fn_8009FEC0(0x71,4,6);
        fn_8009FEC0(0x72,4,6);
        fn_8009FEC0(0x78,4,6);
        fn_8009FEC0(0x79,4,6);
        {
            register unsigned char *motion_player asm("r3") = player;
            *(unsigned int *)(lbl_803381B0 + 0xa70) |= 0x2000;
            *(unsigned int *)(player + 0x178) |= 0x2000000;
            asm("" : "+r"(motion_player) : "m"(*(unsigned int *)(player + 0x178)));
            fn_8018A6A0(motion_player, 1, -699.75f, 2000.0f, -35.310001373291016f, 0.0f, 1.0f);
        }
        {
            register unsigned int flags asm("r0") = *(unsigned int *)(player + 0x7a8);
            flags &= ~32u;
            asm("" : "+r"(flags) : : "r4");
            *(unsigned int *)(player + 0x7a8) = flags;
            fn_800F93A4(player, 6, 0, 0, 6);
        }
        (*(unsigned int *)(player + 0x17c)) &= ~0x1000000u;
        (*(unsigned int *)(player + 0x17c)) |= 0x800000;
        (*(unsigned int *)(player + 0x17c)) &= ~0x600000u;
        (*(unsigned int *)(player + 0x17c)) |= 0x100000;
        (*(unsigned int *)(player + 0x17c)) &= ~0x80000u;
        (*(float *)(player + 0x7ec)) = 34.0f;
        fn_8018A6A0(actor,1,0.0f,0.0f,0.0f,0.0f,1.0f);
        (*(unsigned int *)(actor + 0x8c)) &= ~6u;
        fn_800E348C(actor,0x10,0,0x80,0);
        fn_8018A6A0(second,1,18.0f,0.0f,30.0f,0.0f,1.0f);
        fn_800E348C(second,2,0,0x80,0);
        (*(unsigned int *)(second + 0x17c)) &= ~0x4000000u;
        (*(unsigned int *)(second + 0x17c)) |= 0x9000000;
        (*(unsigned int *)(second + 0x17c)) &= ~0x800000u;
        fn_8012A368(3);
        fn_800D8464((struct StageCueActor *)player,fn_8011825C(8));
        fn_800D8464((struct StageCueActor *)second,fn_8011825C(0x12));
        fn_800D8528((struct StageCueActor *)player,5);
        fn_800D8528((struct StageCueActor *)second,5);
        fn_800050EC(0,0,0);
        fn_80005078((*(float *)(player + 0x60)),(*(float *)(player + 0x64)),(*(float *)(player + 0x68)),-1019.8099975585938f,741.0399780273438f,-313.7099914550781f);
        (*(float *)(work + 0x18)) = -1.0471975803375244f;
        ((struct Event *)event)->timer = 0;
        ((struct Event *)event)->state++;
        break;
    case 1:
        fn_800050EC(0,0,1);
        fn_80005078((*(float *)(player + 0x60)),(*(float *)(player + 0x64)),(*(float *)(player + 0x68)),-1019.8099975585938f,741.0399780273438f,-313.7099914550781f);
        {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x1bfc)) = 0.20000000298023224f;
            (*(float *)(context + 0x1c00)) = 0.20000000298023224f;
        }
        if ((*(float *)(player + 0x64)) <= (*(float *)(player + 0x2d4))) {
            fn_800F93A4(player,1,0,0,6);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 2:
        if (((struct Event *)event)->timer++ > 35) {
            fn_800F93A4(player,0x74,0,1,30);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 3:
        if (((struct Event *)event)->timer++ > 30) {
            (*(float *)(event + 0xa4)) = -0.6899999976158142f;
            (*(float *)(event + 0xa8)) = 6.139999866485596f;
            (*(float *)(event + 0xac)) = 990.0f;
            fn_800050EC(0,0,0);
            fn_80004FF8(-807.75f,640.0f,0.6800000071525574f,(*(float *)(event + 0xa4)),(*(float *)(event + 0xa8)),(*(float *)(event + 0xac)));
            (*(unsigned int *)(player + 0x7a8)) |= 0x20;
            (*(float *)(player + 0x64)) += 8.0f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 4:
        (*(float *)(event + 0xa4)) = fn_8018D474(((struct Event *)event)->timer,180,0.2199999988079071f,-0.6899999976158142f);
        (*(float *)(event + 0xa8)) = fn_8018D474(((struct Event *)event)->timer,180,11.100000381469727f,6.139999866485596f);
        (*(float *)(event + 0xac)) = fn_8018D474(((struct Event *)event)->timer,180,130.0f,990.0f);
        fn_800050EC(0,0,1);
        fn_80004FF8(-807.75f,640.0f,0.6800000071525574f,(*(float *)(event + 0xa4)),(*(float *)(event + 0xa8)),(*(float *)(event + 0xac)));
        if (((struct Event *)event)->timer++ > 180) {
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state = 20;
        }
        break;
    case 20:
        if (((struct Event *)event)->timer++ > 0) {
            fn_8012A5D0(2,1.2920000553131104f);
            fn_801920D0(1,lbl_80246514,0);
            fn_800A4308(player);
            fn_800F93A4(player,0x9a,0,0x801,30);
            (*(float *)(work + 0x18)) = -1.0471975803375244f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 21:
        if (((struct Event *)event)->timer++ > 59) {
            fn_800F93A4(player,0x9b,0,0,0);
            ((struct Event *)event)->state++;
        }
        break;
    case 22:
        if (((struct Event *)event)->timer++ > 99) {
            fn_8000365C(fn_8011825C(30));
            fn_800036B8(1,1.0f);
            fn_800036DC(150);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 23:
        if (((struct Event *)event)->timer++ > 179 && fn_8012A650()) {
            fn_8012A5D0(3,4.609000205993652f);
            fn_801920D0(2,lbl_80246520,0);
            fn_800F93A4(player,0x9c,0,0,0);
            fn_8000365C(fn_8011825C(32));
            (*(float *)(work + 0x18)) = 1.2200000286102295f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 24:
        if (fn_8012A650()) {
            fn_8012A5D0(4,7.468999862670898f);
            fn_801920D0(2,lbl_80246538,0);
            fn_800E348C(second,2,0,0,0);
            fn_8000365C(fn_8011825C(34));
            (*(float *)(work + 0x18)) = -1.100000023841858f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 25:
        if (fn_8012A650()) {
            fn_8012A5D0(5,2.4089999198913574f);
            fn_801920D0(1,lbl_80246550,0);
            fn_800F93A4(player,0x9d,0,0,0);
            fn_8000365C(fn_8011825C(36));
            (*(float *)(work + 0x18)) = 1.2200000286102295f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state = 60;
        }
        break;
    case 60:
        if (fn_8012A650()) {
            (*(unsigned int *)(actor + 0x8c)) |= 6;
            fn_800E348C(actor,0x10,0,0,0);
            fn_800F93A4(player,0x9e,0,0,0);
            fn_8000365C(fn_8011825C(38));
            (*(float *)(work + 0x18)) = -1.0471975803375244f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 61:
        if (++((struct Event *)event)->timer == 20)
            fn_80005378(2,20,50.0f);
        if (!((*(unsigned int *)(player + 0x174)) & 0x20000)) {
            fn_8012A5D0(6,2.5739998817443848f);
            fn_800E348C(actor,0x11,0,0,0);
            fn_8000365C(fn_8011825C(40));
            (*(float *)(work + 0x18)) = -3.2300000190734863f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 62:
        if (((struct Event *)event)->timer++ > 30) {
            unsigned char *camera = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            (*(unsigned int *)(camera + 0)) |= 1;
            (*(float *)(camera + 4)) = (*(unsigned int *)(context + 0xac)) >> 1;
            (*(float *)(camera + 8)) = (*(unsigned int *)(context + 0xb0)) >> 1;
            (*(unsigned int *)(context + 0xa98)) |= 0x100;
            fn_8018B3E4(0x485,250,0,0);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 63:
        if (((struct Event *)event)->timer++ > 220 && fn_8012A650()) {
            unsigned char *context = lbl_803381B0;
            (*(unsigned int *)(context + 0xa98)) &= ~0x100u;
            (*(unsigned int *)(context + 0xa98)) &= ~0x80000000u;
            fn_8012A5D0(26,3.8239998817443848f);
            fn_801920D0(1,lbl_8024655C,0);
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 64:
        if (fn_8012A650()) {
            fn_8012A5D0(7,14.630999565124512f);
            fn_801920D0(3,lbl_80246568,0);
            fn_800F93A4(player,159,5,0,0);
            fn_8000365C(fn_8011825C(44));
            (*(float *)(work + 0x18)) = 0.6600000262260437f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 65:
        if (fn_8012A650()) {
            fn_8012A5D0(8,1.600000023841858f);
            fn_801920D0(1,lbl_8024658C,0);
            fn_800E348C(second,3,0,0,0);
            fn_8000365C(fn_8011825C(46));
            (*(float *)(work + 0x18)) = -1.100000023841858f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 66:
        if (fn_8012A650()) {
            fn_8012A5D0(9,1.7999999523162842f);
            fn_801920D0(1,lbl_80246598,0);
            fn_800F93A4(player,160,0,0,0);
            fn_8000365C(fn_8011825C(48));
            (*(float *)(work + 0x18)) = -0.49000000953674316f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 67:
        if (fn_8012A650()) {
            fn_8012A5D0(10,18.8799991607666f);
            fn_801920D0(5,lbl_802465A4,0);
            fn_800E348C(actor,18,0,0,0);
            fn_8000365C(fn_8011825C(50));
            (*(float *)(work + 0x18)) = -3.2300000190734863f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 68:
        if (fn_8012A650()) {
            fn_8012A5D0(11,10.026000022888184f);
            fn_801920D0(3,lbl_802465E0,0);
            fn_800F93A4(player,161,0,0,0);
            fn_8000365C(fn_8011825C(52));
            (*(float *)(work + 0x18)) = 0.6600000262260437f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 69:
        if (fn_8012A650()) {
            fn_8012A5D0(12,12.930000305175781f);
            fn_801920D0(3,lbl_80246604,0);
            fn_800E348C(actor,19,0,0,0);
            fn_8000365C(fn_8011825C(54));
            (*(float *)(work + 0x18)) = -3.2300000190734863f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 70:
        if (fn_8012A650()) {
            fn_8012A5D0(13,6.159999847412109f);
            fn_801920D0(2,lbl_80246628,0);
            fn_800F93A4(player,162,5,0,0);
            fn_8000365C(fn_8011825C(56));
            (*(float *)(work + 0x18)) = 0.6600000262260437f;
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state++;
        }
        break;
    case 71:
        if (fn_8012A650()) {
            ((struct Event *)event)->timer = 0;
            ((struct Event *)event)->state = 100;
        }
        break;
    case 100:
        fn_8012A1C0(0);
        ((struct Event *)event)->state++;
        break;
    case 101:
        if (!fn_8012A200(0) || fn_8018AF60(event,0))
            break;
        fn_8018B500(0xdf,3,1);
        ((struct Event *)event)->state = 110;
        /* fall through */
    case 110:
        fn_8012A0E4(0,2);
        fn_8018AB50(player,1,550.0f,1587.0f,0.0f);
        fn_8018AB50(actor,1,550.0f,2157.0f,3.1415927410125732f);
        (*(unsigned int *)(second + 0x8c)) |= 6;
        fn_800A4308(second);
        fn_800E348C(second,2,0,0x80,0);
        (*(float *)(second + 0x60)) = 18.0f;
        (*(float *)(second + 0x64)) = 0.0f;
        (*(float *)(second + 0x68)) = 30.0f;
        (*(unsigned int *)(second + 0x17c)) &= ~0x4000000u;
        (*(unsigned int *)(second + 0x17c)) |= 0x9000000;
        (*(unsigned int *)(second + 0x17c)) &= ~0x800000u;
        (*(unsigned int *)(lbl_803381B0 + 0xc5c)) |= 0x80000000u;
        fn_8018A744(event,0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80174944(unsigned char *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *object, int state);
    extern int fn_80188E78(void *event, int index);
    extern int fn_8018AF60(void *object, int flags);
    extern void fn_8019C7CC(void *entity);
    extern void fn_801894D8(int enabled);
    extern void fn_8018AB50(void *object, int mode, float x, float y, float z);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    extern const float lbl_8020BBDC[], lbl_8020BBE0[], lbl_8020BBE4[];
    void *shared_actor = lbl_802C6280;
    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        event[0x90]++;
        /* fall through */
    case 1:
        if (fn_80188E78(event, 5))
            event[0x90] = 100;
        break;
    case 100:
        event[0x90]++;
        break;
    case 101:
        if (fn_8018AF60(event, 4))
            break;
        event[0x90] = 110;
        /* fall through */
    case 110:
        fn_8019C7CC(*(void **)(event + 0xd8));
        fn_8019C7CC(*(void **)(event + 0xdc));
        fn_801894D8(1);
        fn_8018AB50(shared_actor, 1, lbl_8020BBDC[0], lbl_8020BBE0[0], lbl_8020BBE4[0]);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80174A58(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern int fn_80192AA0(int);
    extern void *fn_8009F844(int);
    extern int fn_8018ADAC(void *, int);
    extern int fn_8009F7C4(int);
    extern void fn_8018A344(int, int);
    extern void fn_800D75D4(int);
    extern void fn_800A011C(int, int);
    extern int fn_80190B90(void *, int, int);
    extern int fn_80190FA4(void *, int, int);
    extern void fn_80191B7C(unsigned char *, float, float, float, float);
    extern int fn_801911D0(void *, int);
    extern int fn_80191DDC(unsigned char *, float, float, float, float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018A634(void *, int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void *fn_8011825C(unsigned int);
    extern void fn_8000365C(void *);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A5D0(int, float);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern int fn_8012A650(void);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern int fn_801915AC(void *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F49B4(int);
    extern int fn_80005378(int, int, float);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800E0744(int);
    extern void fn_80005490(short);
    extern void *fn_8019D610(void *, int);
    extern void fn_8019D768(float *, float *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern int fn_8018AF60(void *, int);
    extern int fn_80191928(unsigned char *, int, int);
    extern unsigned char lbl_80246640[];
    extern unsigned char lbl_8024664C[];
    extern unsigned char lbl_80246694[];
    extern unsigned char lbl_802466A0[];
    extern unsigned char lbl_80246658[];
    extern unsigned char lbl_80246670[];
    extern unsigned char lbl_8024667C[];
    unsigned char *context0;
    unsigned char *context1;
    unsigned char *context2;
    unsigned char *context3;
    unsigned char *context4;
    unsigned char *context5;
    unsigned char *context6;
    struct Vector position, projected;
    unsigned char *player = lbl_802C6280;
    unsigned char *attachment = (*(unsigned char * *)(player + 0xb28));
    unsigned char *actor = fn_8009F844(fn_80192AA0(0));
    unsigned char *camera = lbl_803381B0 + 0xdf20;
    unsigned char *stage = (*(unsigned char * *)(lbl_803381B0 + 0x18));
    unsigned char *first = (*(unsigned char * *)(event + 0xe0));
    unsigned char *second = (*(unsigned char * *)(event + 0xe4));

    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(5)) {
            fn_8018A344(3, 3);
            fn_800D75D4(11);
            context0 = lbl_803381B0;
            (*(unsigned int *)(context0 + 0xa98)) &= ~0x40000000u;
            (*(unsigned int *)(context0 + 0xa8c)) |= 0x400;
            fn_800A011C(0x91, 1);
            fn_800A011C(0x96, 1);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
            event[0x92] = event[0x91] = 0;
        }
        break;
    case 1:
        if (fn_80190B90(event, 5, 0)) {
            event[0x90]++;
            event[0x92] = event[0x91] = 0;
        }
        break;
    case 2:
        if (fn_80190FA4(event, 5, 3)) {
            event[0x90]++;
            event[0x92] = event[0x91] = 0;
        }
        break;
    case 3:
        fn_80191B7C(event, -778.0f, 550.0f, 0.0f, 1.5700000524520874f);
        if (fn_801911D0(event, 0)) {
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
            event[0x92] = event[0x91] = 0;
        }
        break;
    case 4:
        if (fn_80191DDC(event, -770.0f, 614.0f, -14.0f, 0.14000000059604645f, 231.0f, 0.10646508634090424f, 1.1100000143051147f)) {
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 20;
        }
        break;
    case 20:
        if ((*(short *)(event + 0x9c))++ > 139) {
            first = fn_800F47C8(-1, 7, 8, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
            (*(unsigned char * *)(event + 0xe0)) = first;
            second = fn_8009F3C4(-1, 0x747, 0x20, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
            (*(unsigned char * *)(event + 0xe4)) = second;
            fn_8018A344(1, 3);
            fn_8009FEC0(5, 3, 6);
            fn_8009FEC0(0x84, 3, 6);
            fn_8009FEC0(0xde, 3, 6);
            fn_8009FEC0(0xdf, 3, 6);
            fn_8009FEC0(0x20, 3, 6);
            fn_8009FEC0(8, 4, 6);
            fn_8009FEC0(0x6d, 4, 6);
            fn_8009FEC0(0x6e, 4, 6);
            fn_8009FEC0(0x6f, 4, 6);
            fn_8009FEC0(0x70, 4, 6);
            fn_8009FEC0(0x71, 4, 6);
            fn_8009FEC0(0x72, 4, 6);
            fn_8009FEC0(0x78, 4, 6);
            fn_8009FEC0(0x79, 4, 6);
            fn_800A0094(0x295, 6);
            if ((*(unsigned char * *)(player + 0xb28)))
                (*(float *)((*(unsigned char * *)(player + 0xb28)) + 0x104)) = 0.10000000149011612f;
            (*(unsigned int *)(player + 0x178)) |= 0x2000000;
            context1 = lbl_803381B0;
            (*(unsigned int *)(context1 + 0xa70)) |= 0x2000;
            (*(unsigned int *)(context1 + 0xa80)) &= ~0x2000000u;
            {
                register unsigned char *action_player asm("r3") = player;
                register int arg5 asm("r5") = 0;
                register int arg6 asm("r6") = 1;
                register int arg7 asm("r7") = 60;
                asm("" : "+r"(action_player) : "m"(*(unsigned int *)(player + 0x178)),
                    "r"(arg5), "r"(arg6), "r"(arg7));
                fn_800F93A4(action_player, 0, arg5, arg6, arg7);
            }
            fn_8018A634(player, 1);
            (*(unsigned int *)(player + 0x8c)) |= 0xb000;
            (*(unsigned int *)(player + 0x7a8)) &= ~0x20u;
            (*(short *)(player + 0x2c8)) = -1;
            (*(float *)(player + 0x7ec)) = 0.0f;
            context2 = lbl_803381B0;
            (*(short *)((*(unsigned char * *)(context2 + 0)) + 0x2c8)) = -1;
            (*(unsigned int *)(player + 0x2c4)) = 0;
            (*(unsigned int *)((*(unsigned char * *)(context2 + 0)) + 0x2c4)) = 0;
            (*(unsigned int *)(context2 + 0xa8c)) &= ~0x2000000u;
            (*(unsigned int *)(context2 + 0xa8c)) &= ~0x10000u;
            fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_800F93A4(player, 0xf8, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x3a));
            (*(unsigned int *)(player + 0x17c)) = (((((*(unsigned int *)(player + 0x17c)) & ~0x1000000u) | 0x800000u) & ~0x600000u) | 0x100000u) & ~0x80000u;
            fn_8018A6A0(actor, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_800E348C(actor, 2, 0, 0x80, 0);
            (*(unsigned int *)(actor + 0x17c)) = (((*(unsigned int *)(actor + 0x17c)) & ~0x4000000u) | 0x9000000u) & ~0x800000u;
            fn_8018A6A0(first, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            (*(unsigned int *)(first + 0x8c)) &= ~4u;
            fn_8018A6A0(second, 1, 0.0f, 0.0f, 0.0f, 4.71238899230957f, 1.0f);
            (*(unsigned int *)(second + 0x17c)) = ((*(unsigned int *)(second + 0x17c)) | 0xc0000000u) & ~0x20000000u;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
            fn_8012A5D0(22, 3.8540000915527344f);
            fn_801920D0(1, lbl_80246640, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(10));
            (*(float *)(stage + 0x18)) = 3.140000104904175f;
            (*(float *)(event + 0xb0)) = 2.4800000190734863f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 21:
        if (++(*(short *)(event + 0x9c)) > 239 && fn_8012A650()) {
            fn_800E348C(actor, 14, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x3c));
            (*(unsigned int *)(actor + 0x7a8)) |= 0x20;
            (*(float *)(event + 0xa4)) = 4.0f;
            (*(float *)(stage + 0x18)) = 5.199999809265137f;
            fn_8012A5D0(23, 3.694999933242798f);
            fn_801920D0(1, lbl_8024664C, 0);
            fn_800D8464((struct StageCueActor *)actor, fn_8011825C(20));
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 22:
        if (++(*(short *)(event + 0x9c)) > 239 && fn_8012A650()) {
            fn_8000365C(fn_8011825C(0x3e));
do {
            fn_800F93A4(player, 0xf9, 0, 0, 0);
} while (0);
            fn_800E348C(actor, 15, 0, 0, 0);
            (*(float *)(stage + 0x18)) = 3.799999952316284f;
            if (attachment) {
                unsigned char *model = (*(unsigned char * *)(attachment + 0x770));
                (*(float *)(model + 0x1c)) = (*(float *)(player + 0x60)) - (*(float *)(player + 0x25c));
                (*(float *)(model + 0x20)) = (*(float *)(player + 0x64)) - (*(float *)(player + 0x260));
                (*(float *)(model + 0x24)) = (*(float *)(player + 0x68)) - (*(float *)(player + 0x264));
            }
            (*(unsigned int *)(camera + 0)) |= 1;
            (*(float *)(camera + 4)) = 256.0f;
            (*(float *)(camera + 8)) = 224.0f;
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 23:
        if (++(*(short *)(event + 0x9c)) > 59) {
            (*(unsigned int *)(event + 0x198)) = fn_800E28FC(0x4000000, 0, -1, 120, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 24:
        if (fn_800E2A20((*(unsigned int *)(event + 0x198)))) {
            fn_800E2A5C((*(unsigned int *)(event + 0x198)));
            (*(unsigned int *)(event + 0x198)) = fn_800E28FC(0x4000000, -1, 0, 60, 0);
            context3 = lbl_803381B0;
            (*(unsigned int *)(context3 + 0xa80)) |= 0x20f8400;
            (*(unsigned int *)(context3 + 0xa98)) &= ~0x100u;
            if ((*(unsigned char * *)(player + 0xb28)))
                (*(float *)((*(unsigned char * *)(player + 0xb28)) + 0x104)) = 1.0f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
            event[0x93] = event[0x92] = event[0x91] = 0;
        }
        break;
    case 25:
        if (fn_801915AC(event, 2)) {
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 26:
        if (fn_800E2A20((*(unsigned int *)(event + 0x198))) && fn_8012A650()) {
            fn_8019CAC0((*(unsigned char * *)(event + 0x158)));
            fn_8012A1C0(0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 40;
        }
        break;
    case 40:
        if ((*(short *)(event + 0x9c))++ > 59 && fn_8012A200(0)) {
            (*(unsigned int *)(lbl_803381B0 + 0xa80)) &= 0xfdf07bbf;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 470.0f, 0.0f, -0.5099999904632568f, 2.8299999237060547f, 361.0f);
            (*(float *)(player + 0x60)) = -46.0f;
            (*(float *)(player + 0x64)) = 400.0f;
            (*(float *)(player + 0x68)) = 0.0f;
            (*(float *)(player + 0x70)) = 1.5707963705062866f;
            fn_800F93A4(player, 0x38, 0, 0, 0);
            (*(unsigned short *)(player + 0xd8)) |= 0x100;
            fn_800E2A5C((*(unsigned int *)(event + 0x198)));
            fn_800E28FC(0x14000000, 255, 0, 120, 0);
            {
                unsigned char *other;
                other = fn_800F49B4(0x79);
                (*(unsigned int *)(other + 0x8c)) &= ~4u;
                other = fn_800F49B4(0x79);
                context4 = lbl_803381B0;
                (*(unsigned int *)(other + 0x8c)) &= ~4u;
                (*(unsigned int *)(context4 + 0xa98)) &= ~0x100u;
            }
            fn_80005378(2, 60, 20.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 41:
        if ((*(short *)(event + 0x9c))++ > 119) {
            fn_800F93A4(player, 0x39, 0, 0, 10);
            (*(unsigned short *)(player + 0xd8)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 42:
        if ((*(short *)(event + 0x9c))++ > 59) {
            fn_800F93A4(player, 0x76, 0, 0, 10);
            (*(unsigned short *)(player + 0xd8)) |= 0x100;
            fn_8012A5D0(15, 2.640000104904175f);
            fn_800D8464((struct StageCueActor *)actor, fn_8011825C(22));
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 43:
        if (fn_8012A650()) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-33.81999969482422f, 600.0f, -64.0f, 1.340000033378601f, 4.789999961853027f, 281.0f);
            fn_800F93A4(player, 0x77, 0, 1, 10);
            (*(unsigned short *)(player + 0xd8)) |= 0x100;
            fn_8012A5D0(19, 3.0460000038146973f);
            fn_801920D0(1, lbl_80246694, 0);
            fn_800D8464((struct StageCueActor *)actor, fn_8011825C(24));
            (*(unsigned int *)(second + 0x8c)) |= 0x14;
            { register int a7 asm("r7")=0; unsigned char *call_arg=second; asm("" : "+r"(a7), "+r"(call_arg)); fn_800F93A4(call_arg,0x70,0,0,a7); }
            (*(float *)(second + 0x60)) = 120.0f;
            (*(float *)(second + 0x64)) = 1600.0f;
            (*(float *)(second + 0x68)) = -390.0f;
            (*(float *)(second + 0x70)) = 1.9199999570846558f;
            (*(short *)(second + 0x2ca)) = 30;
            (*(float *)(stage + 4)) = -45.0f;
            (*(float *)(stage + 8)) = -120.0f;
            (*(float *)(stage + 12)) = 118.0f;
            (*(float *)(stage + 0x18)) = 5.230000019073486f;
            fn_800E348C(actor, 13, 0, 1, 0);
            fn_800EA618(actor + 0x250, second, 2);
            (*(unsigned int *)(actor + 0x8c)) |= 0x10;
            (*(float *)(actor + 0x60)) = -150.0f;
            (*(float *)(actor + 0x6c)) = -1.5700000524520874f;
            (*(float *)(actor + 0x70)) = (*(float *)(actor + 0x68)) = (*(float *)(actor + 0x64)) = 0.0f;
            (*(float *)(actor + 0x74)) = 3.140000104904175f;
            (*(unsigned int *)(lbl_803381B0 + 0xa80)) |= 0x8000;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 44:
        if (second[0x274] > 16) {
            second[0x274]--;
        }
        if (second[0x274] <= 16) {
            second[0x274] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        } else {
            second[0x275]--;
        }
        if (second[0x275] <= 16) {
            second[0x275] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        }
        if (second[0x274] > 16)
            second[0x276]--;
        if (second[0x276] <= 16) {
            second[0x276] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        }
        if (actor[0x274] > 16) {
            actor[0x274]--;
        }
        if (actor[0x274] <= 16) {
            actor[0x274] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        } else {
            actor[0x275]--;
        }
        if (actor[0x275] <= 16) {
            actor[0x275] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        }
        if (actor[0x274] > 16)
            actor[0x276]--;
        if (actor[0x276] <= 16) {
            actor[0x276] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        }
        if (fn_8012A650()) {
            fn_8012A5D0(20, 2.434999942779541f);
            fn_801920D0(1, lbl_802466A0, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(14));
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 45:
        if (second[0x274] > 16) {
            second[0x274]--;
        }
        if (second[0x274] <= 16) {
            second[0x274] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        } else {
            second[0x275]--;
        }
        if (second[0x275] <= 16) {
            second[0x275] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        }
        if (second[0x274] > 16)
            second[0x276]--;
        if (second[0x276] <= 16) {
            second[0x276] = 0;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
        }
        if (actor[0x274] > 16) {
            actor[0x274]--;
        }
        if (actor[0x274] <= 16) {
            actor[0x274] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        } else {
            actor[0x275]--;
        }
        if (actor[0x275] <= 16) {
            actor[0x275] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        }
        if (actor[0x274] > 16)
            actor[0x276]--;
        if (actor[0x276] <= 16) {
            actor[0x276] = 0;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
        }
        if (fn_8012A650()) {
            fn_8012A5D0(16, 8.614999771118164f);
            fn_801920D0(2, lbl_80246658, 0);
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
            (*(unsigned int *)(second + 0x8c)) &= ~4u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 46:
        if (fn_8012A650()) {
            (*(float *)(event + 0xb0)) = 151.0f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-48.20000076293945f, 500.0f, -0.6499999761581421f, -0.550000011920929f, 2.240000009536743f, (*(float *)(event + 0xb0)));
            fn_800E0744(0);
            context5 = lbl_803381B0;
            (*(float *)(stage + 0x18)) = 3.140000104904175f;
            (*(unsigned int *)(context5 + 0xa80)) &= ~0x8000u;
            fn_8012A5D0(17, 2.5869998931884766f);
            fn_801920D0(1, lbl_80246670, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(12));
            fn_800F93A4(player, 0x95, 0, 0, 0);
            (*(float *)(player + 0x70)) = 2.9700000286102295f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 47:
        if (!((*(unsigned int *)(player + 0x174)) & 0x20000)) {
            fn_800F93A4(player, 0x77, 0, 1, 30);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 48:
        if (fn_8012A650()) {
            fn_8012A5D0(18, 12.63599967956543f);
            fn_801920D0(2, lbl_8024667C, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 49:
        (*(float *)(event + 0xb0)) += 1.0f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-48.20000076293945f, 500.0f, -0.6499999761581421f, -0.550000011920929f, 2.240000009536743f, (*(float *)(event + 0xb0)));
        if ((*(float *)(event + 0xb0)) >= 321.0f) { int ready=fn_8012A650(); if (ready) { 
            { unsigned char *call_arg=player; asm("" : "+r"(call_arg)); fn_800F93A4(call_arg, 0x74, 0, 1, 10); }
            (*(unsigned int *)(event + 0xd0)) = fn_80005378(2, -1, 5.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
         } }
        break;
    case 50:
        if ((*(short *)(event + 0x9c))++ > 59) {
            (*(float *)(event + 0xb0)) = 3.0399999618530273f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-48.20000076293945f, 500.0f, -0.6499999761581421f, 0.28999999165534973f, (*(float *)(event + 0xb0)), 231.0f);
            { register unsigned char *hint asm("r3") = player; fn_800F93A4(hint, 0x74, 0, 1, 0); }
            (*(unsigned short *)(player + 0xd8)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 51:
        (*(float *)(event + 0xb0)) += 0.019999999552965164f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-48.20000076293945f, 500.0f, -0.6499999761581421f, 0.28999999165534973f, (*(float *)(event + 0xb0)), 231.0f);
        (*(float *)(lbl_803381B0 + 0x1e18)) += 15.0f;
        if ((*(short *)(event + 0x9c))++ > 239) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-11.880000114440918f, 530.0f, 41.310001373291016f, 1.2000000476837158f, 5.170000076293945f, 210.0f);
            (*(float *)(stage + 0x18)) = 0.0f;
            fn_800F93A4(player, 0x77, 0, 1, 10);
            (*(float *)(player + 0x70)) = 1.3799999952316284f;
            fn_80005490((*(short *)(event + 0xd2)));
            (*(unsigned int *)(event + 0xd0)) = fn_80005378(2, -1, 2.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 52:
        (*(float *)(lbl_803381B0 + 0x1e18)) += 15.0f;
        if ((*(short *)(event + 0x9c))++ > 239) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-35.5099983215332f, 490.0f, 10.029999732971191f, -0.10000000149011612f, 6.53000020980835f, 200.0f);
            (*(float *)(player + 0x60)) = -46.0f;
            (*(unsigned int *)(player + 0x7a8)) |= 0x20;
            (*(float *)(player + 0x64)) = 400.0f;
            (*(float *)(player + 0x68)) = 0.0f;
            (*(float *)(player + 0x70)) = 1.5707963705062866f;
            fn_800F93A4(player, 0x2c, 0, 0, 10);
            fn_8012A5D0(21, 1.3869999647140503f);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(16));
            (*(unsigned int *)(player + 0x17c)) = (((*(unsigned int *)(player + 0x17c)) & ~0x1800000u) | 0x600000u) & ~0x180000u;
            (*(unsigned int *)(actor + 0x8c)) &= ~4u;
            fn_80005490((*(short *)(event + 0xd2)));
            (*(float *)(lbl_803381B0 + 0x1e18)) = 3000.0f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 60;
        }
        break;
    case 60:
        if (fn_8012A650()) {
            unsigned char *node;
            (*(unsigned int *)(camera + 0)) |= 1;
            node = fn_8019D610((*(unsigned char * *)(player + 0x84)), 4);
            projected = *(struct Vector *)(node + 0xa0);
            fn_8019D768(&projected.x, (float *)(camera + 4));
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 61:
        if ((*(short *)(event + 0x9c))++ > 59) {
            void *effect;
            (*(float *)(event + 0xac)) = 0.6700000166893005f;
            (*(float *)(event + 0xb0)) = 10.329999923706055f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(108.05000305175781f, 570.0f, 43.369998931884766f, (*(float *)(event + 0xac)), (*(float *)(event + 0xb0)), 310.0f);
            context6 = lbl_803381B0;
            (*(float *)(stage + 0x18)) = 3.140000104904175f;
            (*(unsigned int *)(context6 + 0xa98)) &= ~0x100u;
            position.x = 900.0f;
            position.y = 1400.0f;
            position.z = 0.0f;
            effect = fn_800C513C(0x22c, 0, &position.x);
            if (effect)
                fn_800C52FC(effect, 0x8000, 240, 0x10, 0.9599999785423279f, 0, 10.0f, 0.0f, 0.0f);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 62:
        if ((*(short *)(event + 0x9c))++ > 59) {
            fn_800FE8C0(first, 0, 0);
            (*(float *)(first + 0x60)) = 900.0f;
            (*(float *)(first + 0x64)) = 1400.0f;
            (*(float *)(first + 0x68)) = 0.0f;
            (*(float *)(first + 0x70)) = -1.5707963705062866f;
            (*(unsigned int *)(first + 0x8c)) |= 0x16;
            first[0x277] = 0;
            (*(unsigned int *)(camera + 0)) |= 1;
            projected = *(struct Vector *)(first + 0x60);
            fn_8019D768(&projected.x, (float *)(camera + 4));
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) |= 0x100;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 63:
        if (first[0x277] < 240) {
            first[0x277] += 8;
            if (first[0x277] > 240) {
                first[0x277] = 255;
                (*(unsigned int *)(first + 0x8c)) &= ~0x10u;
            }
        }
        (*(float *)(first + 0x60)) -= 20.0f;
        (*(float *)(first + 0x64)) -= 18.0f;
        (*(float *)(first + 0x68)) += 0.0f;
        if ((*(short *)(event + 0x9c))++ > 39) {
            (*(unsigned int *)(lbl_803381B0 + 0xa98)) &= ~0x100u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 64:
        (*(float *)(event + 0xac)) -= 0.009999999776482582f;
        (*(float *)(event + 0xb0)) -= 0.019999999552965164f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(108.05000305175781f, 570.0f, 43.369998931884766f, (*(float *)(event + 0xac)), (*(float *)(event + 0xb0)), 310.0f);
        (*(float *)(first + 0x60)) -= 20.0f;
        (*(float *)(first + 0x64)) -= 18.0f;
        (*(float *)(first + 0x68)) += 0.0f;
        if ((*(short *)(event + 0x9c))++ > 89) {
        fn_800050EC(0, 0, 1);
        {
            unsigned char *model = (*(unsigned char * *)(player + 0x84));
            fn_80005078((*(float *)(model + 0xa0)), (*(float *)(model + 0xa4)), (*(float *)(model + 0xa8)),
                         (*(float *)(lbl_803381B0 + 0x19e8)), (*(float *)(lbl_803381B0 + 0x19ec)), (*(float *)(lbl_803381B0 + 0x19f0)));
        }
            fn_800F93A4(player, 6, 0, 0, 0);
            (*(float *)(event + 0xa4)) = 10.0f;
            (*(unsigned int *)(player + 0x17c)) = (((((*(unsigned int *)(player + 0x17c)) & ~0x1000000u) | 0x800000u) & ~0x600000u) | 0x100000u) & ~0x80000u;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 65:
        fn_800050EC(0, 0, 1);
        {
            unsigned char *model = (*(unsigned char * *)(player + 0x84));
            fn_80005078((*(float *)(model + 0xa0)), (*(float *)(model + 0xa4)), (*(float *)(model + 0xa8)),
                         (*(float *)(lbl_803381B0 + 0x19e8)), (*(float *)(lbl_803381B0 + 0x19ec)), (*(float *)(lbl_803381B0 + 0x19f0)));
        }
        (*(float *)(event + 0xa4)) -= 0.05000000074505806f;
        (*(float *)(player + 0x64)) += (*(float *)(event + 0xa4));
        if ((*(short *)(event + 0x9c)) == 20)
            fn_800F93A4(player, 6, 0, 0, 0);
        if ((*(short *)(event + 0x9c))++ > 59) {
            (*(float *)(first + 0x60)) = -500.0f;
            (*(float *)(first + 0x64)) = 1000.0f;
            (*(float *)(first + 0x68)) = 0.0f;
            (*(float *)(first + 0x70)) = 1.5707963705062866f;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 66:
        fn_800050EC(0, 0, 1);
        {
            unsigned char *model = (*(unsigned char * *)(player + 0x84));
            fn_80005078((*(float *)(model + 0xa0)), (*(float *)(model + 0xa4)), (*(float *)(model + 0xa8)),
                         (*(float *)(lbl_803381B0 + 0x19e8)), (*(float *)(lbl_803381B0 + 0x19ec)), (*(float *)(lbl_803381B0 + 0x19f0)));
        }
        (*(float *)(first + 0x60)) += 20.0f;
        (*(float *)(event + 0xa4)) -= 0.05000000074505806f;
        (*(float *)(player + 0x64)) += (*(float *)(event + 0xa4));
        if ((*(short *)(event + 0x9c))++ > 29) {
            (*(unsigned int *)(lbl_803381B0 + 0xa80)) |= 0xc0000;
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 67:
        (*(float *)(first + 0x60)) += 5.0f;
        (*(float *)(first + 0x64)) += 20.0f;
        if ((*(short *)(event + 0x9c))++ > 39 && first[0x277] > 16) {
            first[0x274] -= 2;
            first[0x275] -= 2;
            first[0x276] -= 2;
            (*(unsigned int *)(first + 0x8c)) |= 0x10;
            first[0x277] -= 2;
            if (first[0x277] < 16) {
                first[0x277] = first[0x276] = first[0x275] = first[0x274] = 0;
            }
        }
        fn_800050EC(0, 0, 1);
        {
            unsigned char *model = (*(unsigned char * *)(first + 0x84));
            fn_80005078((*(float *)(model + 0xa0)), (*(float *)(model + 0xa4)), (*(float *)(model + 0xa8)),
                         (*(float *)(lbl_803381B0 + 0x19e8)), (*(float *)(lbl_803381B0 + 0x19ec)), (*(float *)(lbl_803381B0 + 0x19f0)));
        }
        if ((*(short *)(event + 0x9c))++ > 119) {
            (*(unsigned int *)(event + 0x198)) = fn_800E28FC(0x4000000, 0, 255, 120, 0);
            (*(short *)(event + 0x9c)) = 0;
            event[0x90]++;
        }
        break;
    case 68:
        if (first[0x277] > 16) {
            first[0x277] -= 2;
            (*(unsigned int *)(first + 0x8c)) |= 0x10;
            if (first[0x277] < 16)
                first[0x277] = 0;
        }
        if (fn_800E2A20((*(unsigned int *)(event + 0x198)))) {
            (*(short *)(event + 0x9c)) = 0;
            event[0x90] = 80;
        }
        break;
    case 80:
        if (fn_8018AF60(event, 0))
            return;
        (*(unsigned int *)(lbl_803381B0 + 0xa80)) |= 0x20f8400;
        if ((*(unsigned char * *)(player + 0xb28)))
            (*(float *)((*(unsigned char * *)(player + 0xb28)) + 0x104)) = 1.0f;
        (*(short *)(event + 0x9c)) = 0;
        event[0x90] = 100;
        event[0x92] = event[0x91] = 0;
        break;
    case 100:
        if (fn_8018AF60(event, 4))
            return;
        event[0x90]++;
        /* fall through */
    case 101:
        fn_80191928(event, 6, 0);
        break;
    }
    if (event[0x90] > 59)
        (*(float *)(lbl_803381B0 + 0x1e18)) += 10.0f;
}

void fn_80176768(unsigned char *event) {
    if (event[0x90] == 0) {
        event[0x90]++;
    }
}

void fn_80176780(void) {
}

void fn_80176784(void *event)
{
    extern unsigned char lbl_802466B4[];
    extern unsigned char lbl_802466AC[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802466B4, lbl_802466AC, 0);
}

void fn_801767BC(void *event)
{
    extern unsigned char lbl_802466C8[];
    extern unsigned char lbl_802466C0[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802466C8, lbl_802466C0, 1);
}

void fn_801767F4(unsigned char *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);

    if (event[0x90] == 0) {
        unsigned char *actor = fn_8009F3C4(-1, 0x10140007, 0xa6, 3, 0.0f, 10,
                                           0.0f, -15.0f, 16682.0f, 0x202, 255, 0);
        if (actor != 0) {
            *(unsigned int *)(actor + 0xa14) |= 0x10000000u;
            *(float *)(actor + 0x9f4) = -1200.0f;
        }
        *(float *)(event + 0xa4) = 0.0f;
        event[0x90]++;
    }
}

void fn_801768A0(unsigned char *event)
{
    extern void fn_8019CF9C(void *event);
    struct Vector { float x, y, z; };
    struct Movement { unsigned char pad[0x70]; float yaw, roll, x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern int fn_8012A4FC(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800A0094(int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800D7A54(void *);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80192DA8(void *, int);
    extern void fn_8012A368(int);
    extern float fn_800EAC80(float, float, float, float);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C83C4(float *, float *, float *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, int, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800E9408(float, float, float);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8012A548(int, int);
    extern int fn_8012A584(int, int);
    extern int fn_8012A4B0(void);
    extern int fn_8018AF60(void *, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    extern float lbl_8020BD80[], lbl_8020BD84[], lbl_8020BD88[], lbl_8020BD8C[], lbl_8020BD90[], lbl_8020BD94[], lbl_8020BD98[], lbl_8020BD9C[], lbl_8020BDA0[], lbl_8020BDA4[], lbl_8020BDA8[], lbl_8020BDAC[], lbl_8020BDB0[], lbl_8020BDB4[], lbl_8020BDB8[], lbl_8020BDBC[], lbl_8020BDC0[], lbl_8020BDC4[], lbl_8020BDC8[], lbl_8020BDCC[], lbl_8020BDD0[], lbl_8020BDD4[], lbl_8020BDD8[], lbl_8020BDDC[], lbl_8020BDE0[], lbl_8020BDE4[], lbl_8020BDE8[], lbl_8020BDEC[], lbl_8020BDF0[], lbl_8020BDF4[], lbl_8020BDF8[], lbl_8020BDFC[], lbl_8020BE00[], lbl_8020BE04[], lbl_8020BE08[], lbl_8020BE0C[], lbl_8020BE10[], lbl_8020BE14[], lbl_8020BE18[], lbl_8020BE1C[], lbl_8020BE20[], lbl_8020BE24[], lbl_8020BE28[], lbl_8020BE2C[], lbl_8020BE30[], lbl_8020BE34[], lbl_8020BE38[], lbl_8020BE3C[], lbl_8020BE40[], lbl_8020BE44[], lbl_8020BE48[], lbl_8020BE4C[], lbl_8020BE50[], lbl_8020BE54[], lbl_8020BE58[], lbl_8020BE5C[], lbl_8020BE60[], lbl_8020BE64[], lbl_8020BE68[], lbl_8020BE6C[], lbl_8020BE70[], lbl_8020BE74[], lbl_8020BE78[], lbl_8020BE7C[], lbl_8020BE80[], lbl_8020BE84[];
    struct Vector position;
    float input[3];
    float x_rotation[12];
    float y_rotation[12];
    float rotation[12];
    unsigned char *actor = *(unsigned char * *)(event + 0xe0);
    unsigned char *player = lbl_802C6280;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float first, second;

    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x138) & 0x40000000u) {
            fn_8012A4FC(0, 11);
            fn_8019CF9C(event);
            return;
        }
        *(unsigned int *)(lbl_803381B0 + 0x138) |= 0x40000000u;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x92, 4, 6);
        fn_8009FEC0(0x93, 4, 6);
        fn_8009FEC0(8, 4, 6);
        fn_8009FEC0(0x85, 4, 6);
        fn_8009FEC0(0x86, 4, 6);
        fn_8009FEC0(0x82, 4, 6);
        fn_8009FEC0(0x83, 4, 6);
        fn_8009FEC0(0x84, 4, 6);
        fn_800A0094(0x295, 6);
        *(unsigned int *)(lbl_803381B0 + 0xa70) &= ~8u;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 1100.0f, -5470.0f, 0.23000000417232513f, 4.710000038146973f, 1560.0f);
        event[0x90]++;
        /* fall through */
    case 1:
        if (fn_800D7A54(event)) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            *(unsigned char * *)(event + 0xd8) = fn_800F47C8(-1, 7, 0x92, 0, 0.0f, 255,
                                      0.0f, 0.0f, -5500.0f, 0x202, 0);
            *(unsigned char * *)(event + 0xdc) = fn_800F47C8(-1, 7, 0x93, 0, 0.0f, 255,
                                      0.0f, 0.0f, -5500.0f, 0x202, 0);
            actor = fn_800F47C8(-1, 7, 8, 0, 2.509999990463257f, 255,
                              -1330.0f, 670.0f, -5236.0f, 0x202, 0);
            *(unsigned char * *)(event + 0xe0) = actor;
            fn_80192DA8(actor, 1);
            *(unsigned int *)(player + 0x8c) &= ~4u;
            *(unsigned int *)(player + 0x8c) &= ~0x40000u;
            *(float *)(player + 0x60) = -1330.0f;
            *(float *)(player + 0x64) = 670.0f;
            *(float *)(player + 0x68) = -5236.0f;
            ((struct Movement *)player)->yaw = 2.509999990463257f;
            *(float *)(actor + 0x60) = 0.0f;
            *(float *)(actor + 0x64) = 0.0f;
            *(float *)(actor + 0x68) = 0.0f;
            *(float *)(actor + 0x70) = 0.0f;
            fn_8012A368(0);
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        first = fn_800EAC80(1100.0f, -30.0f, *(float *)(event + 0xa4), 120.0f);
        fn_80004FF8(0.0f, first, -5470.0f, fn_800EAC80(0.23000000417232513f, -0.550000011920929f, *(float *)(event + 0xa4), 120.0f), 4.710000038146973f, 1560.0f);
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 120.0f) {
            *(unsigned int *)(player + 0x8c) |= 4;
            *(float *)(player + 0x6c) = 0.4886922240257263f;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 3:
        input[0] = 0.0f;
        input[1] = 0.0f;
        input[2] = delta * 20.0f;
        fn_801C85D8(x_rotation, 'x', *(float *)(player + 0x6c));
        fn_801C85D8(y_rotation, 'y', ((struct Movement *)player)->yaw);
        fn_801C83C4(y_rotation, x_rotation, rotation);
        fn_801C8A50(rotation, input, input);
        fn_801C8C60((float *)(player + 0x60), input, (float *)(player + 0x60));
        ((struct Movement *)player)->yaw -= delta * 0.013962634839117527f;
        ((struct Movement *)player)->x -= 0.009999999776482582f;
        ((struct Movement *)player)->y -= 0.009999999776482582f;
        ((struct Movement *)player)->z -= 0.009999999776482582f;
        if (((struct Movement *)player)->x < 0.009999999776482582f) ((struct Movement *)player)->x = 0.009999999776482582f;
        if (((struct Movement *)player)->y < 0.009999999776482582f) ((struct Movement *)player)->y = 0.009999999776482582f;
        if (((struct Movement *)player)->z < 0.009999999776482582f) ((struct Movement *)player)->z = 0.009999999776482582f;
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 80.0f) {
            *(unsigned int *)(player + 0x8c) &= ~4u;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 20.0f) {
            unsigned char *effect;
            position = *(struct Vector *)(player + 0x60);
            effect = fn_800C513C(0x22c, 0, &position);
            if (effect) {
                fn_800C52FC(effect, 0x8000, 0xf0, 16, 0, 0.9599999785423279f, 10.0f, 0.0f, 0.0f);
                *(unsigned short *)(effect + 0x226) = 6;
                *(unsigned int *)(effect + 0x22c) = 0x40000;
            }
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 5:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 60.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(618.0f, 550.0f, -167.0f, 0.2199999988079071f, 5.690000057220459f, 2150.0f);
            {
                int next = event[0x90] + 1;
                *(float *)(event + 0xa4) = 0.0f;
                event[0x90] = next;
            }
        }
        break;
    case 6:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 60.0f) {
            *(float *)(player + 0x60) = 960.0f;
            *(float *)(player + 0x64) = 1010.0f;
            *(float *)(player + 0x68) = -510.0f;
            *(float *)(player + 0x6c) = 0.3490658700466156f;
            ((struct Movement *)player)->yaw = -1.5399999618530273f;
            ((struct Movement *)player)->z = ((struct Movement *)player)->y = ((struct Movement *)player)->x = 1.0f;
            *(unsigned int *)(player + 0x8c) |= 4;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 7:
        input[0] = 0.0f;
        input[1] = 0.0f;
        input[2] = delta * 30.0f;
        fn_801C85D8(x_rotation, 'x', *(float *)(player + 0x6c));
        fn_801C85D8(y_rotation, 'y', ((struct Movement *)player)->yaw);
        fn_801C83C4(y_rotation, x_rotation, rotation);
        fn_801C8A50(rotation, input, input);
        fn_801C8C60((float *)(player + 0x60), input, (float *)(player + 0x60));
        ((struct Movement *)player)->yaw += delta * 0.02617993950843811f;
        if (((struct Movement *)player)->yaw >= 0.0f) {
            fn_80192DA8(actor, 0);
            *(unsigned int *)(player + 0x8c) &= ~0x40000u;
            *(float *)(player + 0x6c) = 0.0f;
            *(float *)(player + 0x74) = 0.0f;
            fn_800F93A4(player, 6, 0, 0, 6);
            *(float *)(player + 0x7ec) = 34.0f;
            *(float *)(event + 0xa4) = 0.0f;
            *(float *)(event + 0xa8) = 2150.0f;
            event[0x90]++;
        }
        break;
    case 8:
        *(unsigned int *)(lbl_803381B0 + 0xa80) &= ~0xc0000u;
        input[0] = 0.0f;
        input[1] = 0.0f;
        input[2] = delta * 30.0f;
        fn_801C85D8(x_rotation, 'x', *(float *)(actor + 0x6c));
        fn_801C85D8(y_rotation, 'y', *(float *)(actor + 0x70));
        fn_801C83C4(y_rotation, x_rotation, rotation);
        fn_801C8A50(rotation, input, input);
        fn_801C8C60((float *)(actor + 0x60), input, (float *)(actor + 0x60));
        *(float *)(actor + 0x6c) += fn_800E9408(*(float *)(actor + 0x6c), 0.0f, delta * 0.008726646192371845f);
        if (*(float *)(player + 0x7ec) < 0.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-97.0f, 65.0f, 557.0f, 0.05999999865889549f, 5.690000057220459f, 250.0f);
            *(float *)(lbl_803381B0 + 0x1c00) = *(float *)(lbl_803381B0 + 0x1bfc) = 0.8999999761581421f;
        }
        if (*(float *)(player + 0x64) <= *(float *)(player + 0x2d4)) {
            do { fn_800F93A4(player, 1, 0, 0, 6); } while (0);
            fn_8012A1C0(0);
            *(unsigned int *)(actor + 0x8c) &= ~4u;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 9:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 120.0f && fn_8012A200(0)) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-97.0f, 65.0f, 557.0f, 0.11999999731779099f, 3.700000047683716f, 470.0f);
            fn_8012A0E4(0, 0);
            *(float *)(lbl_803381B0 + 0x1b20) = 0.0f;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 10:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 60.0f) {
            fn_800F93A4(player, 0, 0, 1, 120);
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 11:
        fn_800050EC(0, 0, 1);
        first = fn_800EAC80(65.0f, 255.0f, *(float *)(event + 0xa4), 120.0f);
        fn_80004FF8(-97.0f, first, 557.0f, fn_800EAC80(0.11999999731779099f, -0.12999999523162842f, *(float *)(event + 0xa4), 120.0f), 3.700000047683716f, 470.0f);
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 120.0f) {
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 12:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 140.0f) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(122.0f, 83.0f, 5230.0f, 0.1899999976158142f, 3.869999885559082f, 280.0f);
            fn_800F93A4(player, 0x74, 0, 1, 120);
            *(float *)(player + 0x60) = 62.2599983215332f;
            *(float *)(player + 0x64) = 0.0f;
            *(float *)(player + 0x68) = 407.54998779296875f;
            ((struct Movement *)player)->yaw = 0.17000000178813934f;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 13:
        fn_800050EC(0, 0, 1);
        first = fn_800EAC80(5230.0f, 403.0f, *(float *)(event + 0xa4), 340.0f);
        fn_80004FF8(122.0f, 83.0f, first, 0.1899999976158142f, fn_800EAC80(3.869999885559082f, 5.554778099060059f, *(float *)(event + 0xa4), 340.0f), 280.0f);
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 340.0f) {
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    case 14:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 100.0f) event[0x90] = 100;
        break;
    case 100:
        fn_8012A548(0, 0);
        event[0x90]++;
        break;
    case 101:
        if (!fn_8012A584(0, 0)) return;
        if (!fn_8012A4B0()) return;
        if (fn_8018AF60(event, 8)) return;
        fn_8010F614(player, 0, 0, 0);
        *(unsigned int *)(lbl_803381B0 + 0xa74) &= ~0x20000000u;
        fn_8019C7CC(*(unsigned char * *)(event + 0xd8));
        fn_8019C7CC(*(unsigned char * *)(event + 0xdc));
        fn_8019C7CC(*(unsigned char * *)(event + 0xe0));
        fn_8012A4FC(0, 0);
        {
            /* Set the player pose and preserve the order of its component stores. */
            register float pitch asm("fr13") = 0.0f, one asm("fr0") = 1.0f;
            register float first asm("fr1"), second asm("fr2") = 3500.0f, third asm("fr3");
            register unsigned char *target asm("r3") = player;
            register int mode asm("r4");
            first = pitch;
            ((struct Movement *)player)->z = one;
            third = first;
            asm volatile("" : "+f"(third), "+r"(target) : "m"(((struct Movement *)player)->z) : "r4");
            mode = 1;
            asm("" : "+f"(pitch) : "r"(mode));
            *(volatile float *)(player + 0x6c) = pitch;
            ((volatile struct Movement *)player)->x = one;
            ((volatile struct Movement *)player)->y = one;
            fn_8018AB50(target, mode, first, second, third);
        }
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        return;
    }
    if (event[0x90] <= 5) *(float *)(lbl_803381B0 + 0x1b20) += 0.0017453293548896909f;
    if (event[0x90] >= 6 && event[0x90] <= 9) *(float *)(lbl_803381B0 + 0x1b20) -= 0.0017453293548896909f;
    {
        unsigned char *second_actor = *(unsigned char * *)(event + 0xdc);
        if (second_actor) *(float *)(second_actor + 0x70) += 0.01745329238474369f;
    }
}

struct EntityLookupRecord;

extern struct EntityLookupRecord *findActiveEntityById(int id);

void fn_80177620(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *first, *second;
    struct SceneEntity {
        unsigned char pad[0x8c];
        unsigned int flags;
        unsigned char pad90[0x7b8 - 0x90];
        unsigned short id;
        unsigned char tail[0x7c8 - 0x7ba];
    };
    struct ScanContext {
        unsigned char pad0[0xc];
        struct SceneEntity *entities;
        unsigned char pad10[0x40 - 0x10];
        int count;
    };
    struct EventEntities {
        unsigned char pad[0xf0];
        struct SceneEntity *entities[4];
    };
    struct EventEntities *record = (struct EventEntities *)event;
    struct SceneEntity *lookup;
    unsigned char *spawned;
    short i;

    first = fn_800F47C8(-1, 7, 0x82, 0, 0.0f, 255,
                         0.0f, 200.0f, 6050.0f, 0x202, 0);
    *(void **)(event + 0xe4) = first;
    second = fn_800F47C8(-1, 7, 0x83, 0, 0.0f, 255,
                          0.0f, -50.0f, 0.0f, 0x202, 0);
    *(void **)(event + 0xe8) = second;
    *(void **)(event + 0xec) = fn_800F47C8(-1, 7, 0x84, 0, 0.0f, 255,
                              0.0f, 100.0f, 6050.0f, 0x202, 0);
    if (second != 0)
        fn_800EA618(second + 0x250, first, 0);

    lookup = (struct SceneEntity *)findActiveEntityById(0x69);
    lookup->flags &= ~4u;
    lookup = (struct SceneEntity *)findActiveEntityById(0x6a);
    lookup->flags &= ~4u;
    lookup = (struct SceneEntity *)findActiveEntityById(0x3f);
    lookup->flags |= 4;
    lookup = (struct SceneEntity *)findActiveEntityById(0x41);
    lookup->flags |= 4;
    if (*(int *)(lbl_803381B0 + 0x144) < 0) {
        lookup = (struct SceneEntity *)findActiveEntityById(0x69);
        lookup->flags |= 4;
        lookup = (struct SceneEntity *)findActiveEntityById(0x6a);
        lookup->flags |= 4;
        lookup = (struct SceneEntity *)findActiveEntityById(0x3f);
        lookup->flags &= ~4u;
        lookup = (struct SceneEntity *)findActiveEntityById(0x41);
        lookup->flags &= ~4u;
        fn_8019CF9C(event);
        return;
    }

    spawned = fn_8009F3C4(-1, 0x6b707, 0x74, 0, 0.0f, 255,
                         0.0f, 0.0f, 5400.0f, 0x202, 255, 0);
    *(void **)(event + 0xd8) = spawned;
    if (spawned != 0)
        *(short *)(spawned + 0xa2) = 3;
    spawned = fn_8009F3C4(-1, 0x6b707, 0x74, 0, 0.0f, 255,
                         0.0f, 0.0f, 7400.0f, 0x202, 255, 0);
    *(void **)(event + 0xdc) = spawned;
    if (spawned != 0)
        *(short *)(spawned + 0xa2) = 4;
    spawned = fn_8009F3C4(-1, 0x6b707, 0x74, 0, 0.0f, 255,
                         0.0f, 0.0f, 8500.0f, 0x202, 255, 0);
    *(void **)(event + 0xe0) = spawned;
    if (spawned != 0)
        *(short *)(spawned + 0xa2) = 5;

    for (lookup = ((struct ScanContext *)lbl_803381B0)->entities;
         lookup < ((struct ScanContext *)lbl_803381B0)->entities +
                  ((struct ScanContext *)lbl_803381B0)->count;
         lookup++) {
        if (lookup->id == 0x26) {
            record->entities[0] = lookup;
            lookup->flags &= ~4u;
        }
        if (lookup->id == 0x27) {
            record->entities[1] = lookup;
            lookup->flags &= ~4u;
        }
        if (lookup->id == 0x28) {
            record->entities[2] = lookup;
            lookup->flags &= ~4u;
        }
        if (lookup->id == 0x29) {
            record->entities[3] = lookup;
            lookup->flags &= ~4u;
        }
    }
    for (i = 0; i <= 8; i++) {
        float offset = (float)i * 500.0f;
        fn_800F47C8(-1, 7, 0x85, i, 0.0f, 255,
                     0.0f, -30.0f, offset + 1110.0f, 0x202, 0);
        fn_800F47C8(-1, 7, 0x86, i, 0.0f, 255,
                     0.0f, -30.0f, offset + 1190.0f, 0x202, 0);
    }
    fn_800FE8C0(event, 1, 0);
}

void fn_80177A84(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_8019C7CC(void *entity);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020BEC0[], lbl_8020BEC4[], lbl_8020BEC8[];
    extern const float lbl_8020BECC[], lbl_8020BED0[], lbl_8020BED4[];
    extern const float lbl_8020BED8[], lbl_8020BEDC[], lbl_8020BEE0[], lbl_8020BEE4[];
    unsigned char *actor;
    unsigned char *context = lbl_803381B0;
    float delta = *(float *)(context + 0x52484);

    switch (event[0x91]) {
    case 0:
        event[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(context + 0xab0) & 0x40000000u) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x85, 4, 6);
            fn_8009FEC0(0x86, 4, 6);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020BEC0[0], lbl_8020BEC4[0], lbl_8020BEC8[0],
                        lbl_8020BECC[0], lbl_8020BED0[0], lbl_8020BED4[0]);
            fn_80129D10(1, 10);
            *(short *)(event + 0x9c) = 0;
            *(float *)(event + 0xa4) = lbl_8020BED8[0];
            event[0x91]++;
        }
        break;
    case 2:
        for (actor = *(unsigned char **)(context + 8);
             actor < *(unsigned char **)(context + 8) + *(int *)(context + 0x3c) * 0xa88;
             actor += 0xa88) {
            if ((*(unsigned int *)(actor + 0x8c) & 3) == 3) {
                if (actor[0x94] == 0x85 && actor[0x95] == *(short *)(event + 0x9c))
                    *(float *)(actor + 0x68) -= lbl_8020BEDC[0];
                if (actor[0x94] == 0x86 && actor[0x95] == *(short *)(event + 0x9c))
                    *(float *)(actor + 0x68) += lbl_8020BEDC[0];
            }
        }
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= lbl_8020BEE0[0]) {
            *(float *)(event + 0xa4) = lbl_8020BED8[0];
            if (++*(short *)(event + 0x9c) > 9)
                event[0x91]++;
        }
        break;
    case 3:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= lbl_8020BEE4[0]) {
            actor = *(unsigned char **)(context + 8);
            if (actor < *(unsigned char **)(context + 8) + *(int *)(context + 0x3c) * 0xa88) {
                do {
                    if ((*(unsigned int *)(actor + 0x8c) & 3) == 3) {
                        if (actor[0x94] == 0x85)
                            fn_8019C7CC(actor);
                        if (actor[0x94] == 0x86)
                            fn_8019C7CC(actor);
                    }
                    actor += 0xa88;
                } while (actor < *(unsigned char **)(lbl_803381B0 + 8) +
                         *(int *)(lbl_803381B0 + 0x3c) * 0xa88);
            }
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

void fn_80177D90(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    unsigned char *context = lbl_803381B0;
    unsigned char *player = lbl_802C6280;
    float delta = *(float *)(context + 0x52484);

    switch (event[0x91]) {
    case 0:
        event[0x91]++;
        *(float *)(event + 0xa4) = 0.0f;
        break;
    case 1:
        if (*(unsigned int *)(context + 0xa70) & 0x08000000u)
            break;
        if ((*(unsigned int *)(context + 0xa90) & 0x12000000u) == 0x10000000u) {
            *(unsigned int *)(context + 0xa90) |= 0x02000000u;
            fn_800FE8C0(event, 3, 0);
            break;
        }
        if ((*(unsigned int *)(context + 0xa90) & 0x09000000u) == 0x08000000u) {
            *(unsigned int *)(context + 0xa90) |= 0x01000000u;
            fn_800FE8C0(event, 4, 0);
            break;
        }
        if ((*(unsigned int *)(context + 0xa90) & 0x04800000u) == 0x04000000u) {
            *(unsigned int *)(context + 0xa90) |= 0x00800000u;
            fn_800FE8C0(event, 5, 0);
            break;
        }
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) >= 0.0f && !(*(unsigned int *)(context + 0xa90) & 0x80000000u)) {
            int position;
            *(unsigned int *)(context + 0xa90) |= 0x80000000u;
            position = (int)*(float *)(player + 0x18c);
            if (position <= 4150.0f)
                position = 4150;
            if (position >= 8150.0f)
                position = 8150;
            position -= 4150.0f;
            position += 499;
            position /= 500;
            position *= 500;
            position += 4150.0f;
            if ((signed char)context[0xf1] <= 1)
                fn_8009F3C4(-1, 0x6b707, 0x61, 1, 3.1415927f, 255,
                            0.0f, -200.0f, (float)position, 1, 255, 0);
        }
        if (*(float *)(event + 0xa4) >= 40.0f && !(*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x40000000u)) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x40000000u;
            fn_8009F3C4(-1, 0x6b707, 0x61, 0, 3.1415927f, 255,
                        1200.0f, 600.0f, 8600.0f, 1, 255, 0);
        }
        if (*(float *)(event + 0xa4) >= 100.0f && !(*(unsigned int *)(lbl_803381B0 + 0xa90) & 0x20000000u)) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) |= 0x20000000u;
            fn_8009F3C4(-1, 0x6b707, 0x61, 0, 3.1415927f, 255,
                        1200.0f, 900.0f, 8600.0f, 1, 255, 0);
        }
        if (*(float *)(event + 0xa4) >= 360.0f) {
            *(unsigned int *)(lbl_803381B0 + 0xa90) &= ~0xe0000000u;
            *(float *)(event + 0xa4) = 0.0f;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0x138) & 0x80000000u) &&
            (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x80000000u))
            fn_800FE8C0(event, 7, 0);
        break;
    }
}

void fn_8017816C(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020BF24[], lbl_8020BF28[], lbl_8020BF2C[];
    extern const float lbl_8020BF30[], lbl_8020BF34[], lbl_8020BF38[];
    extern const float lbl_8020BF3C[], lbl_8020BF40[], lbl_8020BF44[];
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(event + 0xd8);
    float delta = *(float *)(context + 0x52484);

    switch (event[0x91]) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x82, 4, 6);
        fn_8009FEC0(0x83, 4, 6);
        fn_8009FEC0(0x84, 4, 6);
        fn_8009FEC0(0x74, 3, 6);
        fn_8009FEC0(0xdb, 4, 6);
        fn_8009FEC0(0x1a, 4, 6);
        *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(lbl_8020BF24[0], lbl_8020BF28[0], lbl_8020BF2C[0],
                    lbl_8020BF30[0], lbl_8020BF34[0], lbl_8020BF38[0]);
        fn_80129E1C(actor, 11, 5);
        *(float *)(event + 0xa4) = 0.0f;
        event[0x91]++;
        break;
    case 1:
        {
            unsigned char *object = *(unsigned char **)(event + 0xf0);
            if (event[0x90] == 4)
                object = *(unsigned char **)(event + 0xf4);
            if (event[0x90] == 5)
                object = *(unsigned char **)(event + 0xf8);
            *(float *)(event + 0xa4) += delta;
            if ((int)*(float *)(event + 0xa4) % 10 < 5)
                *(unsigned int *)(object + 0x8c) |= 4;
            else
                *(unsigned int *)(object + 0x8c) &= ~4u;
            if (*(float *)(event + 0xa4) > lbl_8020BF40[0]) {
                *(unsigned int *)(object + 0x8c) |= 4;
                *(float *)(event + 0xa4) = 0.0f;
                event[0x91]++;
            }
        }
        break;
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BF44[0]) {
            if ((*(unsigned int *)(context + 0xa90) & 0x03800000u) == 0x03800000u)
                fn_800FE8C0(event, 6, 0);
            else {
                fn_8018A744(event, 0);
                fn_800FE8C0(event, 2, 0);
            }
        }
        break;
    }
}

void fn_801783D0(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_800D75D4(int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020BF48[], lbl_8020BF4C[], lbl_8020BF50[];
    extern const float lbl_8020BF54[], lbl_8020BF58[], lbl_8020BF5C[];
    extern const float lbl_8020BF60[], lbl_8020BF64[], lbl_8020BF68[];
    extern const float lbl_8020BF6C[], lbl_8020BF70[], lbl_8020BF74[];
    extern const float lbl_8020BF78[], lbl_8020BF7C[], lbl_8020BF80[];
    extern const float lbl_8020BF84[], lbl_8020BF88[], lbl_8020BF8C[], lbl_8020BF90[];
    unsigned char *context = lbl_803381B0;
    unsigned char *first = *(unsigned char **)(event + 0xe4);
    unsigned char *second = *(unsigned char **)(event + 0xe8);
    unsigned char *third = *(unsigned char **)(event + 0xec);
    unsigned char *object;
    float delta = *(float *)(context + 0x52484);

    switch (event[0x91]) {
    case 0:
        do {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020BF48[0], lbl_8020BF4C[0], lbl_8020BF50[0],
                        lbl_8020BF54[0], lbl_8020BF58[0], lbl_8020BF5C[0]);
        } while (0);
        object = *(unsigned char **)(event + 0xfc);
        *(unsigned int *)(object + 0x8c) |= 4;
        fn_80129D10(0, 0x5e);
        goto advance;
    case 1: {
        object = *(unsigned char **)(event + 0xfc);
        *(float *)(event + 0xa4) += delta;
        if ((int)*(float *)(event + 0xa4) % 10 < 5)
            *(unsigned int *)(object + 0x8c) |= 4;
        else
            *(unsigned int *)(object + 0x8c) &= ~4u;
        if (*(float *)(event + 0xa4) > lbl_8020BF64[0]) {
            *(unsigned int *)(object + 0x8c) |= 4;
            *(float *)(event + 0xa4) = lbl_8020BF60[0];
            event[0x91]++;
        }
        break;
    }
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BF68[0]) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020BF6C[0], lbl_8020BF70[0], lbl_8020BF74[0],
                        lbl_8020BF78[0], lbl_8020BF7C[0], lbl_8020BF80[0]);
            fn_80129D10(1, 0);
            goto advance;
        }
        break;
    case 3:
        *(float *)(second + 0x74) += delta * lbl_8020BF84[0];
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BF68[0]) {
            *(float *)(event + 0xa4) = lbl_8020BF60[0];
            event[0x91]++;
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BF88[0]) {
            event[0x91]++;
            *(float *)(event + 0xa4) = lbl_8020BF60[0];
        }
        break;
    case 5:
        *(float *)(first + 0x64) += delta * lbl_8020BF8C[0];
        *(float *)(third + 0x64) -= delta * lbl_8020BF8C[0];
        if (*(float *)(first + 0x64) >= lbl_8020BF90[0]) {
            fn_80005378(2, 10, lbl_8020BF88[0]);
advance:
            *(float *)(event + 0xa4) = lbl_8020BF60[0];
            event[0x91]++;
        }
        break;
    case 6:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BF64[0]) {
            **(unsigned int **)(first + 0x304) &= ~0x04000000u;
            *(unsigned int *)(context + 0x138) |= 0x80000000u;
            fn_8018A744(event, 0);
            fn_800D75D4(13);
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

struct EntityLookupRecord;

extern struct EntityLookupRecord *findActiveEntityById(int id);

void fn_801786F4(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_8018B180(unsigned int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    extern const float lbl_8020BF94[], lbl_8020BF98[], lbl_8020BF9C[];
    extern const float lbl_8020BFA0[], lbl_8020BFA4[], lbl_8020BFA8[];
    extern const float lbl_8020BFAC[], lbl_8020BFB0[], lbl_8020BFB4[];
    extern const float lbl_8020BFB8[], lbl_8020BFBC[], lbl_8020BFC0[], lbl_8020BFC4[];
    struct Context {
        unsigned char pad0[0x148];
        unsigned int dest[0];
        unsigned char pad148[0xaf0 - 0x148];
        unsigned int src[0];
    };
    unsigned char *context = lbl_803381B0;
    unsigned char *first = *(unsigned char **)(event + 0xe4);
    unsigned char *second = *(unsigned char **)(event + 0xe8);
    unsigned char *third = *(unsigned char **)(event + 0xec);
    float delta = *(float *)(context + 0x52484);

    switch (event[0x91]) {
    case 0:
        if (*(int *)(context + 0xab0) < 0) {
            unsigned char *object;
            short i;
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            fn_8009FEC0(0x74, 3, 6);
            fn_8009FEC0(0xdb, 4, 6);
            fn_8009FEC0(0x1a, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(lbl_8020BF94[0], lbl_8020BF98[0], lbl_8020BF9C[0],
                        lbl_8020BFA0[0], lbl_8020BFA4[0], lbl_8020BFA8[0]);
            object = (unsigned char *)findActiveEntityById(0x69);
            *(unsigned int *)(object + 0x8c) |= 4;
            object = (unsigned char *)findActiveEntityById(0x6a);
            *(unsigned int *)(object + 0x8c) |= 4;
            object = (unsigned char *)findActiveEntityById(0x3f);
            *(unsigned int *)(object + 0x8c) &= ~4u;
            object = (unsigned char *)findActiveEntityById(0x41);
            *(unsigned int *)(object + 0x8c) &= ~4u;
            fn_80129D10(1, 2);
            fn_8018B180(0x100, 1);
            {
                struct Context *copy = (struct Context *)lbl_803381B0;
                for (i = 0; i < 1; i++)
                    copy->dest[i] = copy->src[i];
            }
            goto advance;
        }
        break;
    case 1:
        *(float *)(first + 0x64) -= delta * lbl_8020BFB0[0];
        *(float *)(third + 0x64) += delta * lbl_8020BFB0[0];
        if (*(float *)(first + 0x64) <= lbl_8020BFB4[0]) {
            *(float *)(first + 0x64) = lbl_8020BFB4[0];
            *(float *)(third + 0x64) = lbl_8020BFB8[0];
            fn_80005378(2, 10, lbl_8020BFBC[0]);
            goto advance;
        }
        break;
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BFC0[0]) {
            event[0x91]++;
            *(float *)(event + 0xa4) = lbl_8020BFAC[0];
        }
        break;
    case 3:
        *(float *)(second + 0x74) -= delta * lbl_8020BFC4[0];
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BFC0[0]) {
advance:
            *(float *)(event + 0xa4) = lbl_8020BFAC[0];
            event[0x91]++;
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > lbl_8020BFBC[0]) {
            **(unsigned int **)(first + 0x304) |= 0x04000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80178A0C(unsigned char *event)
{
    extern void (*lbl_802466D4[])(unsigned char *event);

    lbl_802466D4[event[0x90]](event);
}

void fn_80178A44(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *first, *second;

    switch (event[0x91]) {
    case 0:
        first = fn_800F47C8(-1, 7, 0x82, 0, 0.0f, 255,
                             0.0f, 200.0f, 12150.0f, 0x202, 0);
        *(void **)(event + 0xd8) = first;
        second = fn_800F47C8(-1, 7, 0x83, 0, 0.0f, 255,
                              0.0f, -50.0f, 0.0f, 0x202, 0);
        *(void **)(event + 0xdc) = second;
        *(void **)(event + 0xe0) = fn_800F47C8(-1, 7, 0x84, 0, 0.0f, 255,
                              0.0f, 100.0f, 12150.0f, 0x202, 0);
        if (second != 0)
            fn_800EA618(second + 0x250, first, 0);
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000u) {
            fn_8019CF9C(event);
            break;
        }
        *(void **)(event + 0x118) = fn_800F47C8(-1, 0x47, 0x8b, 0, 0.0f, 255,
                              0.0f, 460.0f, 6850.0f, 0x202, 0);
        *(void **)(event + 0x11c) = fn_800F47C8(-1, 0x47, 0x8c, 0, 0.0f, 255,
                              0.0f, 460.0f, 6850.0f, 0x202, 0);
        *(void **)(event + 0x120) = fn_800F47C8(-1, 0x47, 0x8b, 0, 0.0f, 255,
                              0.0f, 460.0f, 8350.0f, 0x202, 0);
        *(void **)(event + 0x124) = fn_800F47C8(-1, 0x47, 0x8c, 0, 0.0f, 255,
                              0.0f, 460.0f, 8350.0f, 0x202, 0);
        *(void **)(event + 0x128) = fn_800F47C8(-1, 0x47, 0x8b, 0, 0.0f, 255,
                              0.0f, 460.0f, 9850.0f, 0x202, 0);
        *(void **)(event + 0x12c) = fn_800F47C8(-1, 0x47, 0x8c, 0, 0.0f, 255,
                              0.0f, 460.0f, 9850.0f, 0x202, 0);
        *(void **)(event + 0x130) = fn_800F47C8(-1, 0x47, 0x8b, 0, 0.0f, 255,
                              0.0f, 460.0f, 11350.0f, 0x202, 0);
        *(void **)(event + 0x134) = fn_800F47C8(-1, 0x47, 0x8c, 0, 0.0f, 255,
                              0.0f, 460.0f, 11350.0f, 0x202, 0);
        event[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x10000000u) {
            fn_8009F3C4(-1, 0x6b707, 0xd1, 0, 3.1415927f, 255,
                        0.0f, 0.0f, 10350.0f, 0x300201, 255, 0);
            fn_8009F3C4(-1, 0x6b707, 0xd1, 0, 3.1415927f, 255,
                        0.0f, 0.0f, 14350.0f, 0x300201, 255, 0);
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x40000000u;
            event[0x91] = 0;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    }
}

void fn_80178DF8(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *third = *(unsigned char **)(event + 0xe0);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) &&
            (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x40000000u)) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-83.0f, 160.0f, 11952.0f, 0.15f, 3.77f, 450.0f);
            fn_80129D10(1, 0);
            goto advance;
        }
        break;
    case 1:
        *(float *)(second + 0x74) += delta * 0.17453294f;
        *(float *)(event + 0xa4) += delta;
        if (!(*(float *)(event + 0xa4) > 30.0f))
            break;
        goto advance;
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 10.0f) {
            event[0x91]++;
            *(float *)(event + 0xa4) = 0.0f;
        }
        break;
    case 3:
        *(float *)(first + 0x64) += delta * 5.0f;
        *(float *)(third + 0x64) -= delta * 5.0f;
        if (*(float *)(first + 0x64) >= 400.0f) {
            fn_80005378(2, 10, 10.0f);
advance:
            *(float *)(event + 0xa4) = 0.0f;
            ++event[0x91];
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 60.0f) {
            **(unsigned int **)(first + 0x304) &= ~0x04000000u;
            fn_8018A744(event, 0);
            *(float *)(event + 0xa4) = 0.0f;
            fn_800FE8C0(event, 2, 0);
        }
        break;
    }
}

void fn_80179054(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_8018B180(unsigned int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    struct Context {
        unsigned char pad0[0x148];
        unsigned int destination[1];
        unsigned char pad14c[0xaf0 - 0x14c];
        unsigned int source[1];
    };
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *third = *(unsigned char **)(event + 0xe0);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x08000000u) {
            short i;
            struct Context *context;
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(11.0f, 190.0f, 12191.0f,
                        -0.03f, 5.55f, 670.0f);
            fn_80129D10(1, 2);
            fn_8018B180(0x200, 1);
            context = (struct Context *)lbl_803381B0;
            for (i = 0; i < 1; i++) {
                context->destination[i] = context->source[i];
            }
            goto advance;
        }
        break;
    case 1:
        *(float *)(first + 0x64) -= delta * 5.0f;
        *(float *)(third + 0x64) += delta * 5.0f;
        if (*(float *)(first + 0x64) <= 200.0f) {
            *(float *)(first + 0x64) = 200.0f;
            *(float *)(third + 0x64) = 100.0f;
            fn_80005378(2, 10, 10.0f);
            goto advance;
        }
        break;
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 30.0f) {
            event[0x91]++;
            *(float *)(event + 0xa4) = 0.0f;
        }
        break;
    case 3:
        *(float *)(second + 0x74) -= delta * 0.17453294f;
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 30.0f) {
advance:
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 10.0f) {
            **(unsigned int **)(first + 0x304) |= 0x04000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_801792DC(unsigned char *event)
{
    extern void (*lbl_802466F4[])(unsigned char *event);
    extern const float lbl_8020C064[], lbl_8020C068[], lbl_8020C06C[];
    unsigned char *actor;

    lbl_802466F4[event[0x90]](event);
    actor = *(unsigned char **)(event + 0x118);
    if (actor != 0) {
        *(float *)(actor + 0x74) += lbl_8020C064[0];
        if (*(float *)(actor + 0x74) >= lbl_8020C068[0])
            *(float *)(actor + 0x74) -= lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x11c);
    if (actor != 0) {
        *(float *)(actor + 0x74) += lbl_8020C064[0];
        if (*(float *)(actor + 0x74) >= lbl_8020C068[0])
            *(float *)(actor + 0x74) -= lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x128);
    if (actor != 0) {
        *(float *)(actor + 0x74) += lbl_8020C064[0];
        if (*(float *)(actor + 0x74) >= lbl_8020C068[0])
            *(float *)(actor + 0x74) -= lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x12c);
    if (actor != 0) {
        *(float *)(actor + 0x74) += lbl_8020C064[0];
        if (*(float *)(actor + 0x74) >= lbl_8020C068[0])
            *(float *)(actor + 0x74) -= lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x120);
    if (actor != 0) {
        *(float *)(actor + 0x74) -= lbl_8020C064[0];
        if (*(float *)(actor + 0x74) <= lbl_8020C06C[0])
            *(float *)(actor + 0x74) += lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x124);
    if (actor != 0) {
        *(float *)(actor + 0x74) -= lbl_8020C064[0];
        if (*(float *)(actor + 0x74) <= lbl_8020C06C[0])
            *(float *)(actor + 0x74) += lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x130);
    if (actor != 0) {
        *(float *)(actor + 0x74) -= lbl_8020C064[0];
        if (*(float *)(actor + 0x74) <= lbl_8020C06C[0])
            *(float *)(actor + 0x74) += lbl_8020C068[0];
    }
    actor = *(unsigned char **)(event + 0x134);
    if (actor != 0) {
        *(float *)(actor + 0x74) -= lbl_8020C064[0];
        if (*(float *)(actor + 0x74) <= lbl_8020C06C[0])
            *(float *)(actor + 0x74) += lbl_8020C068[0];
    }
}

void fn_80179520(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *first, *second;

    switch (event[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000u) {
            fn_8019CF9C(event);
            break;
        }
        first = fn_800F47C8(-1, 7, 0x82, 0, 0.0f, 255,
                             0.0f, 200.0f, 15245.0f, 0x202, 0);
        *(void **)(event + 0xd8) = first;
        second = fn_800F47C8(-1, 7, 0x83, 0, 0.0f, 255,
                              0.0f, -50.0f, 0.0f, 0x202, 0);
        *(void **)(event + 0xdc) = second;
        *(void **)(event + 0xe0) = fn_800F47C8(-1, 7, 0x84, 0, 0.0f, 255,
                              0.0f, 100.0f, 15245.0f, 0x202, 0);
        if (second != 0)
            fn_800EA618(second + 0x250, first, 0);
        event[0x91]++;
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xab0) & 0x04000000u) {
            *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x20000000u;
            event[0x91] = 0;
            *(float *)(event + 0xa4) = 0.0f;
            event[0x90]++;
        }
        break;
    }
}

void fn_80179698(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8018A744(void *, int);
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *third = *(unsigned char **)(event + 0xe0);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (event[0x91]) {
    case 0:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x400) &&
            (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000u)) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x82, 4, 6);
            fn_8009FEC0(0x83, 4, 6);
            fn_8009FEC0(0x84, 4, 6);
            *(unsigned int *)(lbl_803381B0 + 0xa80) |= 0xc0000u;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-2.0f, 160.0f, 15188.0f, 0.18f, 3.74f, 520.0f);
            fn_80129D10(1, 0);
            goto advance;
        }
        break;
    case 1:
        *(float *)(second + 0x74) += delta * 0.17453294f;
        *(float *)(event + 0xa4) += delta;
        if (!(*(float *)(event + 0xa4) > 30.0f))
            break;
        goto advance;
    case 2:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 10.0f) {
            event[0x91]++;
            *(float *)(event + 0xa4) = 0.0f;
        }
        break;
    case 3:
        *(float *)(first + 0x64) += delta * 5.0f;
        *(float *)(third + 0x64) -= delta * 5.0f;
        if (*(float *)(first + 0x64) >= 400.0f) {
            fn_80005378(2, 10, 10.0f);
advance:
            *(float *)(event + 0xa4) = 0.0f;
            event[0x91]++;
        }
        break;
    case 4:
        *(float *)(event + 0xa4) += delta;
        if (*(float *)(event + 0xa4) > 60.0f) {
            **(unsigned int **)(first + 0x304) &= ~0x04000000u;
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
        }
        break;
    }
}

extern void (*lbl_80246700[])(unsigned char *event);

void fn_801798E0(unsigned char *event)
{
    lbl_80246700[event[0x90]](event);
}

void fn_80179918(unsigned char *event)
{
    extern void fn_8018A220(int, int, int, float, float, float);

    fn_8018A220(6, 3, 0, 0.0f, 0.0f, 0.0f);
}

void fn_80179954(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80247FD4[];
    extern unsigned char lbl_80247F44[];

    fn_8018D1FC(event, 18, lbl_80247FD4, lbl_80247F44, 0);
}

void fn_8017998C(void *event)
{
    extern unsigned char lbl_802480B4[];
    extern unsigned char lbl_802480AC[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802480B4, lbl_802480AC, 1);
}

void fn_801799C4(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F49B4(int id);
    extern void fn_80179D1C(unsigned char *actor, const unsigned short *ids, int count, int mode,
                            float delta);
    extern void fn_80179E30(const unsigned short *ids, int count, int unused_mode, float delta);
    extern void fn_801C86F8(void *matrix, float x, float y, float z);

    unsigned char *object = 0;
    float angle;
    short actor_index, item_index;
    struct ReferenceActor {
        unsigned char pad[0x6c];
        float angle;
        unsigned char pad70[0x1c];
        unsigned int flags;
    };
    struct ReferenceActor *reference;
    unsigned short ids[] = {6, 7, 221, 110, 126};
    unsigned char *player = lbl_802C6280;
    unsigned short object_id = 150;
    float delta = 0.0f;
    unsigned short effects[] = {834, 92, 93, 94, 95, 95, 96, 97, 116, 59};
    switch (event[0x90]) {
    case 0:
        *(unsigned int *)(lbl_803381B0 + 0xa78) |= 0x20000;
        event[0x90]++;
        break;
    case 1:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000)) {
            delta = *(float *)(player + 0x18c) - *(float *)(player + 0x1bc);
            angle = delta * 6.2831854820251465f / 5497.787109375f;
            actor_index = 0;
            *(float *)(player + 0x2958) = *(float *)(player + 0x2954);
            *(float *)(player + 0x2954) += delta;
            reference = fn_800F49B4(0x7c);
            reference->flags |= 0x40;
            reference->angle -= angle;
            for (; actor_index < *(unsigned int *)(lbl_803381B0 + 0x38); actor_index++) {
                fn_80179D1C(*(unsigned char **)(lbl_803381B0 + 4) + actor_index * 0x1270,
                            ids, 5, 3, delta);
            }
            for (item_index = 0; item_index < *(unsigned int *)(lbl_803381B0 + 0x3c); item_index++) {
                fn_80179D1C(*(unsigned char **)(lbl_803381B0 + 8) + item_index * 0xa88,
                            &object_id, 1, 4, delta);
            }
            /* Preserve the entry zero across the two actor scans. */
            asm("" : : "r"(object) : "r30");
            {
                register const unsigned short *rows asm("r3") = effects;
                register int count asm("r4") = 10;
                register float movement asm("fr1") = delta;
                register int mode asm("r5") = 7;
                asm("" : "+r"(rows), "+r"(count), "+f"(movement), "+r"(mode));
                fn_80179E30(rows, count, mode, movement);
            }
            *(float *)(player + 0x18c) = 3000.0f;
            *(float *)(player + 0x68) = 0.0f;
            *(float *)(player + 0x1f8) = 3000.0f;
            *(float *)(player + 0x1a4) = 0.0f;
        }
        for (object = *(unsigned char **)(lbl_803381B0 + 0xc);
             object < *(unsigned char **)(lbl_803381B0 + 0xc) + *(unsigned int *)(lbl_803381B0 + 0x40) * 0x7c8;
             object += 0x7c8) {
            switch (*(unsigned short *)(object + 0x7b8)) {
            case 3:
            case 0x103:
                *(unsigned int *)(object + 0x178) |= 0x10;
                *(float *)(object + 0xa4) -= delta * 0.001f + 0.0005f;
                if (*(float *)(object + 0xa4) > 1.0f)
                    *(float *)(object + 0xa4) = 0.0f;
                fn_801C86F8(object + 0x27c, *(float *)(object + 0xa4), 0.0f, 1.0f);
                break;
            case 4:
            case 0x104:
                *(unsigned int *)(object + 0x178) |= 0x10;
                *(float *)(object + 0xa8) -= delta * 0.001f + 0.001f;
                if (*(float *)(object + 0xa8) > 1.0f)
                    *(float *)(object + 0xa8) = 0.0f;
                fn_801C86F8(object + 0x27c, *(float *)(object + 0xa8), 0.0f, 1.0f);
                break;
            }
        }
        object = (unsigned char *)findActiveEntityById(0x101);
        if (*(unsigned int *)(lbl_803381B0 + 0xa9c) & 0x01c00000)
            *(unsigned int *)(object + 0x8c) &= ~4u;
        else
            *(unsigned int *)(object + 0x8c) |= 4;
        break;
    }
}

void fn_80179D1C(unsigned char *actor, const unsigned short *ids, int count, int mode, float delta)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020C0FC[], lbl_8020C100[];
    extern float fn_800E90A4(float *, float *);
    extern float func_801B5900(float);
    unsigned char *player = lbl_802C6280;
    short i;

    if (*(unsigned int *)(actor + 0x8c) & 1) {
        for (i = 0; i < count; i++) {
            if (actor[0x94] == ids[i]) {
                if (mode == 3) {
                    if (func_801B5900(fn_800E90A4((float *)(player + 0x184), (float *)(actor + 0x184))) < lbl_8020C0FC[0]) {
                        *(float *)(actor + 0x18c) -= delta;
                        break;
                    }
                    if ((*(float *)(player + 0x18c) < *(float *)(actor + 0x18c) && delta > lbl_8020C100[0]) ||
                        (*(float *)(player + 0x18c) > *(float *)(actor + 0x18c) && delta < lbl_8020C100[0])) {
                        *(float *)(actor + 0x18c) -= delta;
                        break;
                    }
                } else {
                    *(float *)(actor + 0x18c) -= delta;
                }
            }
        }
    }
}

void fn_80179E30(const unsigned short *ids, int count, int unused_mode, float delta)
{
    struct Effect {
        unsigned char pad0[0x48];
        float z48;
        unsigned char pad4c[0x388 - 0x4c];
    };
    struct Context {
        unsigned char pad0[0x10];
        struct Effect *effects;
        unsigned char pad14[0x44 - 0x14];
        unsigned int count;
        unsigned char pad48[0x4c2e0 - 0x48];
        unsigned int active_bits[0];
    };
    extern unsigned char *lbl_803381B0;
    extern int fn_800C3358(void *effect, unsigned short code);
    struct Context *context = (struct Context *)lbl_803381B0;
    unsigned int *bits = context->active_bits;
    short i;

    for (i = 0; i < context->count; i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            struct Effect *effect = &context->effects[i];
            short j;

            for (j = 0; j < count; j++) {
                if (fn_800C3358(effect, ids[j])) {
                    effect->z48 -= delta;
                }
            }
        }
        context = (struct Context *)lbl_803381B0;
    }
}

void fn_80179F04(void *event) {
    extern void fn_8018A220(int, int, int, float, float, float);

    fn_8018A220(6, 2, 0, 0.0f, 0.0f, 0.0f);
}

void fn_80179F40(void *event)
{
    extern unsigned char lbl_802480C8[];
    extern unsigned char lbl_802480C0[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802480C8, lbl_802480C0, 0);
}

void fn_80179F78(void *event)
{
    extern unsigned char lbl_802480DC[];
    extern unsigned char lbl_802480D4[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802480DC, lbl_802480D4, 1);
}

void fn_80179FB0(unsigned char *event)
{
    struct SelectionTable { unsigned int values[4]; };
    struct Vector { float x, y, z; };
    struct ActorFlags { unsigned char pad[0x17c]; unsigned int words[0]; };
    extern const struct SelectionTable lbl_8020C108[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    extern int fn_80192A6C(void);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void fn_8012A368(int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_8000365C(void);
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8018B3E4(int, int, int, int);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C444(void *);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern const float lbl_8020C118[], lbl_8020C11C[], lbl_8020C120[], lbl_8020C124[];
    extern const float lbl_8020C128[], lbl_8020C12C[], lbl_8020C130[], lbl_8020C134[];
    extern const float lbl_8020C138[], lbl_8020C13C[], lbl_8020C140[], lbl_8020C144[];
    extern const float lbl_8020C148[], lbl_8020C158[], lbl_8020C15C[], lbl_8020C160[];
    extern const float lbl_8020C164[], lbl_8020C168[], lbl_8020C16C[], lbl_8020C170[], lbl_8020C174[];
    unsigned char *work = *(unsigned char **)(lbl_803381B0 + 0x18);
    struct Vector position;
    struct SelectionTable selections = lbl_8020C108[0];
    unsigned char *player = lbl_802C6280;
    unsigned char *first = *(unsigned char **)(event + 0xd8);
    unsigned char *second = *(unsigned char **)(event + 0xdc);
    unsigned char *third = *(unsigned char **)(event + 0xe0);
    unsigned char *fourth = *(unsigned char **)(event + 0xe4);
    unsigned char *movie = *(unsigned char **)(event + 0xe8);
    unsigned char *left = *(unsigned char **)(event + 0xec);
    unsigned char *right = *(unsigned char **)(event + 0xf0);

    fn_8018ADAC(event, 0);
    switch (event[0x90]) {
    case 0:
        first = fn_8009F3C4(-1, 0x6b707, 7, 0, 0.0f, 255,
            0.0f, 0.0f, 3200.0f, 0x300201, 255, 0);
        *(void **)(event + 0xd8) = first;
        second = fn_800F47C8(-1, 7, 8, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 0);
        *(void **)(event + 0xdc) = second;
        third = fn_800F47C8(-1, 0x47, 0x7c, 0, 0.0f, 255,
            0.0f, -2460.0f, 0.0f, 0x202, 0);
        *(void **)(event + 0xe0) = third;
        fourth = fn_8009F3C4(-1, 0x707, 0x7c, 0, 0.0f, 255,
            0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        *(void **)(event + 0xe4) = fourth;
        switch ((unsigned int)fn_80192A6C()) {
        case 0:
            *(void **)(event + 0xe8) = fn_800E6EAC(-1, 7, 10, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, second);
            break;
        case 2:
            *(void **)(event + 0xe8) = fn_800E6EAC(-1, 7, 11, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, second);
            break;
        case 1:
            *(void **)(event + 0xe8) = fn_800E6EAC(-1, 7, 12, 0, 0.0f, 0,
                0.0f, 0.0f, 0.0f, second);
            break;
        case 3:
            left = fn_800F47C8(-1, 7, 0x49, 0, 0.0f, 255,
                0.0f, 30.0f, 0.0f, 0x202, 0);
            *(void **)(event + 0xec) = left;
            if (left)
                fn_800EA618(left + 0x250, second, 0);
            right = fn_800F47C8(-1, 7, 0x4a, 0, 0.0f, 255,
                0.0f, 30.0f, 0.0f, 0x202, 0);
            *(void **)(event + 0xf0) = right;
            if (right)
                fn_800EA618(right + 0x250, second, 0);
            break;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0x13c) & 0x40000000u) {
            fn_800E28FC(0x14000000, 255, 0, 20, 0);
            event[0x90] = 110;
            break;
        }
        *(unsigned int *)(lbl_803381B0 + 0x13c) |= 0x40000000u;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(7, 3, 6);
        fn_8009FEC0(0x7c, 3, 6);
        fn_8009FEC0(8, 4, 6);
        fn_8009FEC0(0x7c, 4, 6);
        fn_8009FEC0(0x49, 4, 6);
        fn_8009FEC0(0x4a, 4, 6);
        fn_8009FEC0(10, 2, 6);
        {
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)(context + 0xa70) |= 0x2000;
            *(unsigned int *)(context + 0xa70) &= ~8u;
        }
        fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f);
        *(unsigned int *)(player + 0x8c) &= ~4u;
        lbl_803381B0[0x52432] = 0;
        *(unsigned int *)(player + 0x17c) &= ~0x01000000u;
        *(unsigned int *)(player + 0x17c) |= 0x00800000;
        *(unsigned int *)(player + 0x17c) &= ~0x00600000u;
        *(unsigned int *)(player + 0x17c) |= 0x00100000;
        *(unsigned int *)(player + 0x17c) &= ~0x000f8000u;
        {
            int a = fn_80192A6C();
            int b = fn_80192A6C();
            ((struct ActorFlags *)player)->words[selections.values[a] >> 5] &= ~(0x80000000u >> (selections.values[b] & 31));
        }
        *(unsigned int *)(player + 0x17c) &= ~0x10000000u;
        fn_8018A6A0(fourth, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        *(unsigned int *)(fourth + 0x8c) &= ~4u;
        fn_800EA618(fourth + 0x250, player, 4);
        fn_8018A6A0(first, 1, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f);
        *(unsigned int *)(first + 0x17c) &= ~0x02000000u;
        *(unsigned int *)(first + 0x17c) |= 0x01000000;
        *(unsigned int *)(first + 0x17c) &= ~0x00800000u;
        *(unsigned int *)(first + 0x17c) &= ~0x00100000u;
        *(unsigned int *)(first + 0x17c) |= 0x00080000;
        *(unsigned int *)(first + 0x17c) &= ~0x00040000u;
        *(unsigned int *)(first + 0x8c) &= ~4u;
        fn_8018A6A0(second, 1, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f);
        *(float *)(second + 0x2d4) = -30000.0f;
        *(unsigned int *)(second + 0x8c) &= ~4u;
        *(float *)(third + 0x80) = 1.0f;
        *(float *)(third + 0x7c) = 1.0f;
        *(float *)(third + 0x78) = 1.0f;
        *(float *)(work + 0x18) = -1.57f;
        fn_8012A368(2);
        *(short *)(event + 0x9c) = 0;
        event[0x90]++;
        break;
    case 1:
        fn_800F93A4(first, 0xce, 0, 0x1000, 0);
        fn_8011825C(8);
        fn_8000365C();
        *(unsigned int *)(first + 0x8c) |= 4;
        *(short *)(event + 0x9c) = 0;
        event[0x90]++;
        break;
    case 2:
        if ((*(short *)(event + 0x9c))++ > 375) {
            fn_800F93A4(first, 0xcf, 0, 0x1000, 0);
            fn_8011825C(10);
            fn_8000365C();
            fn_800F93A4(player, 0xd4, 0, 0x1080, 0);
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 3:
        if (++*(short *)(event + 0x9c) == 180) {
            void *effect;
            position = *(struct Vector *)(second + 0x60);
            effect = fn_800C513C(0x22c, 0, *(unsigned char **)(player + 0x84) + 0xa0);
            if (effect)
                fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.96f, 0, 10.0f, 0.0f, 0.0f);
        }
        if (*(short *)(event + 0x9c) > 199) {
            do {
                fn_800F93A4(player, 0xd4, 0, 0x1000, 0);
            } while (0);
            fn_800F93A4(second, 0xd8, 0, 0x1000, 0);
            *(unsigned int *)(player + 0x8c) |= 4;
            *(unsigned int *)(second + 0x8c) |= 4;
            *(unsigned int *)(fourth + 0x8c) |= 4;
            *(float *)(work + 0x18) = -0.31f;
            fn_800A42C4(first, 0x80000002, 0, 1, 0);
            *(unsigned short *)(first + 0xd8) |= 0x100;
            *(float *)(first + 0x70) = 3.1415927f;
            player[0x277] = 0;
            *(unsigned int *)(player + 0x8c) |= 0x10;
            second[0x277] = 0;
            *(unsigned int *)(second + 0x8c) |= 0x10;
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 4:
        if (player[0x277] <= 224)
            player[0x277] += 16;
        else {
            player[0x277] = 255;
            *(unsigned int *)(player + 0x8c) &= ~0x10u;
        }
        if (second[0x277] <= 224)
            second[0x277] += 16;
        else {
            second[0x277] = 255;
            *(unsigned int *)(second + 0x8c) &= ~0x10u;
        }
        if (*(short *)(event + 0x9c) == 270) {
            unsigned char *camera = lbl_80338248;
            unsigned char *context = lbl_803381B0;
            *(unsigned int *)camera |= 1;
            *(float *)(camera + 4) = (float)(*(unsigned int *)(context + 0xac) >> 1);
            *(float *)(camera + 8) = (float)(*(unsigned int *)(context + 0xb0) >> 1);
            *(unsigned int *)(context + 0xa98) |= 0x500;
        }
        if ((*(short *)(event + 0x9c))++ > 337) {
            do {
                fn_800F93A4(player, 0xd5, 0, 0x1000, 0);
            fn_800F93A4(second, 0xd9, 0, 0x1000, 0);
            fn_8011825C(12);
            } while (0);
            fn_8000365C();
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xa98) &= ~0x400u;
                *(unsigned int *)(context + 0xa98) &= ~0x100u;
            }
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 5:
        if ((*(short *)(event + 0x9c))++ > 179) {
            fn_800F93A4(second, 0xda, 0, 0x1000, 0);
            fn_8011825C(14);
            fn_8000365C();
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 6:
        if ((*(short *)(event + 0x9c))++ > 149) {
            do {
                fn_800F93A4(player, 0xd6, 0, 0x1000, 0);
            fn_800F93A4(second, 0xdb, 0, 0x1000, 0);
            fn_8011825C(16);
            } while (0);
            fn_8000365C();
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 7:
        if ((*(short *)(event + 0x9c))++ > 91) {
            do {
                fn_800F93A4(player, 0xd7, 0, 0x1000, 0);
            } while (0);
            fn_800F93A4(second, 0xdc, 0, 0x1000, 0);
            fn_800F93A4(fourth, 0xdd, 0, 0x1000, 0);
            *(float *)(second + 0x78) = 0.25f;
            *(float *)(second + 0x7c) = 0.25f;
            *(float *)(second + 0x80) = 0.25f;
            fn_8011825C(18);
            fn_8000365C();
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 8:
        if ((*(short *)(event + 0x9c))++ > 99) {
            register unsigned char *context asm("r7");
            register unsigned char *camera asm("r6");
            int a, b;
            *(unsigned int *)(player + 0x17c) |= 0x10000000;
            a = fn_80192A6C();
            b = fn_80192A6C();
            ((struct ActorFlags *)player)->words[selections.values[a] >> 5] |= 0x80000000u >> (selections.values[b] & 31);
            context = lbl_803381B0;
            camera = lbl_80338248;
            *(unsigned int *)(second + 0x8c) &= ~4u;
            *(unsigned int *)camera |= 1;
            *(float *)(camera + 4) = (float)(*(unsigned int *)(context + 0xac) >> 1);
            *(float *)(camera + 8) = (float)(*(unsigned int *)(context + 0xb0) >> 1);
            *(unsigned int *)(context + 0xa98) |= 0x100;
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 9:
        if ((*(short *)(event + 0x9c))++ > 49) {
            *(unsigned int *)(lbl_803381B0 + 0xa98) &= ~0x100u;
            fn_800F93A4(player, 0x2e, 0, 0, 10);
            *(float *)(player + 0x104) = 0.5f;
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 10:
        if (*(short *)(event + 0x9c) == 120) {
            unsigned char *context = lbl_803381B0;
            unsigned char *camera = lbl_80338248;
            *(unsigned int *)(context + 0xa98) |= 0x100000;
            *(unsigned int *)camera |= 1;
            *(float *)(camera + 4) = (float)(*(unsigned int *)(context + 0xac) >> 1);
            *(float *)(camera + 8) = (float)(*(unsigned int *)(context + 0xb0) >> 1);
            *(unsigned int *)(context + 0xa98) |= 0x500;
            fn_8018B3E4(0x487, 120, 0, 16);
        }
        if ((*(short *)(event + 0x9c))++ > 239) {
            fn_800F93A4(player, 0xde, 0, 0x1000, 0);
            *(float *)(player + 0x104) = 1.0f;
            fn_8011825C(20);
            fn_8000365C();
            *(unsigned int *)(lbl_803381B0 + 0xa98) &= 0xffeffaff;
            *(float *)(first + 0x60) = 0.0f;
            *(float *)(first + 0x64) = -29.0f;
            *(float *)(first + 0x68) = 443.0f;
            *(short *)(event + 0x9c) = 0;
            event[0x90]++;
        }
        break;
    case 11:
        if ((*(short *)(event + 0x9c))++ > 299)
            event[0x90] = 100;
        break;
    case 100:
        fn_8012A1C0(0);
        event[0x90]++;
        break;
    case 101:
        if (!fn_8012A200(0) || fn_8018AF60(event, 0))
            break;
        event[0x90] = 110;
    case 110:
        fn_8019C7CC(second);
        player[0x277] = 255;
        *(unsigned int *)(player + 0x8c) &= ~0x10u;
        *(float *)(player + 0x80) = 1.0f;
        *(float *)(player + 0x7c) = 1.0f;
        *(float *)(player + 0x78) = 1.0f;
        *(float *)(first + 0x80) = 1.2f;
        *(float *)(first + 0x7c) = 1.2f;
        *(float *)(first + 0x78) = 1.2f;
        *(float *)(third + 0x80) = 0.35f;
        *(float *)(third + 0x7c) = 0.35f;
        *(float *)(third + 0x78) = 0.35f;
        *(float *)(third + 0x60) = 7600.0f;
        *(float *)(third + 0x64) = -870.0f;
        *(float *)(third + 0x68) = 0.0f;
        fn_8012A0E4(0, 2);
        switch ((unsigned int)fn_80192A6C()) {
        case 0: case 1: case 2:
            fn_8019C444(movie);
            break;
        case 3:
            fn_8019C7CC(left);
            fn_8019C7CC(right);
            break;
        }
        *(unsigned int *)(player + 0x17c) &= ~0x00c00000u;
        *(unsigned int *)(player + 0x17c) |= 0x01200000;
        *(unsigned int *)(player + 0x17c) &= ~0x00180000u;
        fn_8019C7CC(second);
        *(unsigned int *)(fourth + 0x7a8) |= 0x80000000u;
        *(unsigned int *)(player + 0x17c) |= 0x10000000;
        {
            int a = fn_80192A6C();
            int b = fn_80192A6C();
            ((struct ActorFlags *)player)->words[selections.values[a] >> 5] |= 0x80000000u >> (selections.values[b] & 31);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x8000)) {
            fn_8018AB50(player, 1, 0.0f, 3000.0f, 0.0f);
            fn_8018AB50(first, 1, 0.0f, 3200.0f, 3.1415927f);
        }
        *(unsigned int *)(lbl_803381B0 + 0xc5c) |= 0x80000000u;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_8017AE54(unsigned char *event)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_8009F7C4(int kind);
    extern void *fn_8009F844(int kind);
    extern int fn_80190A04(void *event, int, int, int, int);
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);
    extern void fn_800E0E2C(void);
    extern void fn_8018A220(int, int, int, float, float, float);

    switch (event[0x90]) {
    case 0:
        if (fn_8009F7C4(7)) {
            unsigned char *actor = fn_8009F844(0xcf);
            if (actor != 0) {
                *(unsigned int *)(actor + 0x7a8) |= 0x80000000u;
            }
            event[0x91] = 0;
            event[0x92] = 0;
            event[0x90]++;
            lbl_803381B0[0x15d] = lbl_803381B0[0x160];
        }
        break;
    case 1:
        if (fn_80190A04(event, 6, 5, 7, 4)) {
            fn_8018A744(event, 0);
            fn_8019CF9C(event);
            fn_800E0E2C();
            fn_8018A220(6, 5, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_8017AF3C(unsigned char *event)
{
    struct Vector { float x, y, z; };
    extern const struct Vector lbl_8020C17C[], lbl_8020C188[];
    extern const float lbl_8020C194[], lbl_8020C198[], lbl_8020C19C[], lbl_8020C1A0[];
    extern const float lbl_8020C1A4[], lbl_8020C1A8[], lbl_8020C1AC[], lbl_8020C1B0[];
    extern int fn_8019D630(void);
    extern void *fn_8009F844(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern unsigned char *lbl_803381B0;
    struct Vector position = lbl_8020C17C[0];
    struct Vector rotation = lbl_8020C188[0];
    unsigned char variant = (unsigned int)fn_8019D630() % 3;
    unsigned char *actor;

    switch (event[0x91]) {
    case 0:
        event[0x91]++;
        break;
    case 1:
        if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000u) == 0 &&
            *(int *)(lbl_803381B0 + 0xa90) < 0 && fn_8009F844(0xcf) == 0) {
            actor = fn_8009F3C4(-1, 0x6b707, 0xcf, variant,
                lbl_8020C194[0], 4, lbl_8020C198[0], lbl_8020C19C[0], lbl_8020C1A0[0],
                0x202, 255, 0);
            if (actor != 0) {
                *(float *)(actor + 0x9d8) = lbl_8020C1A4[0];
                *(struct Vector *)(actor + 0x7ac) = position;
                *(struct Vector *)(actor + 0x7c4) = rotation;
                if (actor[0x95] == 2) {
                    *(float *)(actor + 0x7b0) = lbl_8020C1A8[0];
                    *(float *)(actor + 0x7c4) = lbl_8020C1AC[0];
                    *(float *)(actor + 0x7c8) = lbl_8020C1B0[0];
                }
                *(unsigned int *)(lbl_803381B0 + 0xa90) &= 0x7fffffffu;
            }
        }
        break;
    }
}

typedef struct EntityLookupRecord {
    unsigned char before_flags[0x8c];
    unsigned int flags;
    unsigned char before_id[0x7b8 - 0x90];
    unsigned short id;
    unsigned char tail[0x7c8 - 0x7ba];
} EntityLookupRecord;

extern EntityLookupRecord *findActiveEntityById(int id);

void fn_8017B0F8(unsigned char *event)
{
    if (event[0x90] == 0) {
        EntityLookupRecord *entity = findActiveEntityById(0x30);
        entity->flags &= ~4u;
        event[0x90]++;
    }
}

void fn_8017B14C(void *event)
{
    extern unsigned char lbl_802480F0[];
    extern unsigned char lbl_802480E8[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_802480F0, lbl_802480E8, 0);
}

void fn_8017B184(void *event)
{
    extern unsigned char lbl_80248104[];
    extern unsigned char lbl_802480FC[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);

    fn_8018D1FC(event, 1, lbl_80248104, lbl_802480FC, 1);
}
