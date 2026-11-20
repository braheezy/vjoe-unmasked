#include "include_asm.h"

void fn_800AB2D0(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800AC454(void *);
    extern int fn_8019D630(void);
    extern float fn_80032CF8(void *);
    extern float fn_80033188(float *, float *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FF368[], lbl_801FF36C[], lbl_801FF370[];
    extern const float lbl_801FF374[], lbl_801FF378[], lbl_801FF37C[];
    extern const float lbl_801FF380[], lbl_801FF384[], lbl_801FF388[];
    extern const float lbl_801FF38C[], lbl_801FF390[], lbl_801FF394[], lbl_801FF398[];
    extern float lbl_8021E104[4][4], lbl_8021E144[2][4];
    unsigned char *a = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    float speed;
    float movement_speed;
    (*(float *)(a + 0xa4)) += dt;
    switch (a[0x92]) {
    case 0:
        (*(unsigned int *)(a + 0x8c)) = ((*(unsigned int *)(a + 0x8c)) | 0x10) & ~0x9000;
        (*(unsigned int *)(a + 0x7a8)) |= 0x10;
        *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) |= 0x1000;
        ++a[0x92];
        /* Fall through after beginning the fade-in. */
    case 1:
        if (a[0x277] > 252) {
            a[0x277] = 255;
            (*(unsigned int *)(a + 0x8c)) = ((*(unsigned int *)(a + 0x8c)) & ~0x10) | 0x9000;
            (*(unsigned int *)(a + 0x7a8)) &= ~0x10;
            *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) &= ~0x1000;
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            ++a[0x92];
        } else a[0x277] += 3;
        break;
    case 2:
        if ((*(float *)(a + 0xa4)) > lbl_801FF36C[0]) {
            fn_800AC454(a);
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            ++a[0x92];
        }
        break;
    /* Keep the separate case bodies to retain the switch decision tree. */
    case 3:
        if ((*(float *)(a + 0xa4)) > lbl_801FF36C[0]) {
            fn_800AC454(a);
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            ++a[0x92];
        }
        break;
    case 4:
        if ((*(float *)(a + 0xa4)) > lbl_801FF370[0]) {
            if ((*(short *)(a + 0x9c)) > 10) {
                (*(unsigned int *)(a + 0x8c)) = ((*(unsigned int *)(a + 0x8c)) | 0x10) & ~0x9000;
                (*(unsigned int *)(a + 0x7a8)) |= 0x10;
                *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) |= 0x1000;
                a[0x92] = 7;
            } else {
                (*(float *)(a + 0x7b0)) = lbl_8021E104[(*(short *)(a + 0x9b6))][fn_8019D630() & 3];
                if ((*(float *)(a + 0x64)) - (*(float *)(a + 0x7b0)) > lbl_801FF368[0])
                    movement_speed = lbl_801FF374[0];
                else movement_speed = lbl_801FF378[0];
                (*(float *)(a + 0x26c)) = movement_speed;
                ++(*(short *)(a + 0x9c));
                ++a[0x92];
            }
        }
        break;
    case 5:
        (*(float *)(a + 0x64)) += (*(float *)(a + 0x26c)) * dt;
        if (((*(float *)(a + 0x26c)) < lbl_801FF368[0] && (*(float *)(a + 0x64)) - (*(float *)(a + 0x7b0)) < lbl_801FF368[0]) ||
            ((*(float *)(a + 0x26c)) >= lbl_801FF368[0] && (*(float *)(a + 0x64)) - (*(float *)(a + 0x7b0)) > lbl_801FF368[0])) {
            (*(float *)(a + 0x64)) = (*(float *)(a + 0x7b0));
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            if ((*(short *)(a + 0x9b8)) == 0) {
                if (((*(float *)(a + 0x70)) < lbl_801FF368[0] ? -(*(float *)(a + 0x70)) : (*(float *)(a + 0x70))) < lbl_801FF37C[0]
                    && fn_80032CF8(a) < lbl_801FF368[0]) {
                    a[0x95] = 3;
                    (*(float *)(a + 0x2ec)) = lbl_801FF380[0];
                } else if (((*(float *)(a + 0x70)) < lbl_801FF368[0] ? -(*(float *)(a + 0x70)) : (*(float *)(a + 0x70))) > lbl_801FF37C[0]
                           && fn_80032CF8(a) > lbl_801FF368[0]) {
                    (*(float *)(a + 0x2ec)) = lbl_801FF368[0];
                    a[0x95] = 2;
                } else (*(float *)(a + 0x2ec)) = (*(float *)(a + 0x70));
                a[0x92] = 9;
            } else {
                if (a[0x95] == 2) {
                    (*(short *)(a + 0x9b6)) = (*(short *)(a + 0x9b6)) == 3 ? 0 : (*(short *)(a + 0x9b6)) + 1;
                    (*(float *)(a + 0x7b4)) = lbl_8021E144[0][(*(short *)(a + 0x9b6))];
                    (*(float *)(a + 0x270)) = lbl_801FF36C[0];
                } else {
                    (*(short *)(a + 0x9b6)) = (*(short *)(a + 0x9b6)) == 0 ? 3 : (*(short *)(a + 0x9b6)) - 1;
                    (*(float *)(a + 0x7b4)) = lbl_8021E144[1][(*(short *)(a + 0x9b6))];
                    (*(float *)(a + 0x270)) = lbl_801FF384[0];
                }
                (*(float *)(a + 0x74)) = lbl_801FF368[0];
                ++a[0x92];
            }
        }
        break;
    case 6:
        (*(float *)(a + 0x68)) += (*(float *)(a + 0x270)) * dt;
        speed = (*(float *)(a + 0x270)) < lbl_801FF368[0] ? -(*(float *)(a + 0x270)) : (*(float *)(a + 0x270));
        if ((fn_80033188((float *)(a + 0x60), (float *)(a + 0x7ac)) < lbl_801FF368[0]
              ? -fn_80033188((float *)(a + 0x60), (float *)(a + 0x7ac))
              : fn_80033188((float *)(a + 0x60), (float *)(a + 0x7ac))) < speed) {
            (*(float *)(a + 0x68)) = (*(float *)(a + 0x7b4));
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            (*(float *)(a + 0x7b0)) = lbl_8021E104[(*(short *)(a + 0x9b6))][fn_8019D630() & 3];
            if ((*(float *)(a + 0x64)) - (*(float *)(a + 0x7b0)) > lbl_801FF368[0])
                movement_speed = lbl_801FF384[0];
            else movement_speed = lbl_801FF36C[0];
            a[0x92] = 5;
            (*(float *)(a + 0x26c)) = movement_speed;
        }
        break;
    case 7:
        if (a[0x277] < 7) {
            a[0x277] = 0;
            fn_800FE8C0(a, 3, 0);
        } else a[0x277] -= 7;
        break;
    case 8:
        (*(unsigned int *)(a + 0x7a8)) &= ~1;
        (*(float *)(a + 0x60)) -= dt * lbl_801FF388[0];
        (*(float *)(a + 0x70)) += dt * lbl_801FF38C[0];
        while ((*(float *)(a + 0x70)) >= lbl_801FF380[0]) (*(float *)(a + 0x70)) -= lbl_801FF390[0];
        while ((*(float *)(a + 0x70)) <= lbl_801FF394[0]) (*(float *)(a + 0x70)) += lbl_801FF390[0];
        if (a[0x277] < 7) {
            a[0x277] = 0;
            fn_800FE8C0(a, 3, 0);
        } else a[0x277] -= 7;
        break;
    case 9:
        if ((*(float *)(a + 0x70)) - (*(float *)(a + 0x2ec)) < dt * lbl_801FF398[0]) {
            (*(float *)(a + 0x70)) = (*(float *)(a + 0x2ec));
            (*(float *)(a + 0xa4)) = lbl_801FF368[0];
            a[0x92] = 1;
        } else {
            (*(float *)(a + 0x70)) += fn_800E93E8((*(float *)(a + 0x70)), (*(float *)(a + 0x2ec)), dt * lbl_801FF398[0]);
            while ((*(float *)(a + 0x70)) >= lbl_801FF380[0]) (*(float *)(a + 0x70)) -= lbl_801FF390[0];
            while ((*(float *)(a + 0x70)) <= lbl_801FF394[0]) (*(float *)(a + 0x70)) += lbl_801FF390[0];
        }
        break;
    }
}

void fn_800AB9A4(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C7CC(void *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    struct Actor {
        unsigned char pad0[0x64];
        float y;
        unsigned char pad68[8];
        float ry;
        unsigned char pad74[0x1e];
        unsigned char state;
        unsigned char pad93[0x11];
        float timer;
        unsigned char padA8[0x1b8];
        float field260;
        unsigned char pad264[0x70];
        float floor;
        unsigned char pad2D8[0x50f];
        unsigned char field7E7;
        int field7E8;
        float vy, field7F0;
        unsigned char pad7F4[0x3c];
        unsigned char field830;
        unsigned char pad831[0x77b];
        short countdown;
        unsigned char padFAE[0xb2];
        void *child;
    };
    struct Actor *a = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    a->timer += dt;
    switch (a->state) {
    case 0:
        fn_8019C7CC(a->child);
        a->child = 0;
        fn_80129E1C(a, 8, 0);
        a->vy = 0.0f;
        ++a->state;
    case 1:
        a->ry += dt * 0.2617994f;
        while (a->ry >= 3.1415927f)
            a->ry -= 6.2831855f;
        while (a->ry <= -3.1415927f)
            a->ry += 6.2831855f;
        a->vy -= dt * 0.9f;
        if (a->vy < -14.0f)
            a->vy = -14.0f;
        a->y += a->vy * dt;
        if (a->y < a->floor + 35.0f) {
            a->field260 = a->floor + 35.0f;
            ++a->state;
            a->field7E8 = 0;
            a->field7E7 = 0;
            a->vy = 0.0f;
            a->field7F0 = 0.0f;
            a->timer = 0.0f;
            a->y = a->floor + 35.0f;
        }
        break;
    case 2:
        if (--a->countdown <= 0) {
            a->field830 = 255;
            fn_800FE8C0(a, 3, 0);
        }
        break;
    }
}

void fn_800ABB84(void *object)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800AC454(void *);
    extern float fn_80032CF8(void *);
    extern float fn_800E93E8(float, float, float);
    extern const float lbl_801FF3BC[], lbl_801FF3C0[], lbl_801FF3C4[];
    extern const float lbl_801FF3C8[], lbl_801FF3CC[], lbl_801FF3D0[];
    extern const float lbl_801FF3D4[], lbl_801FF3D8[], lbl_801FF3DC[];
    unsigned char *a = object;
    float dt = *(float *)(lbl_803381B0 + 0x52484);
    *(float *)(a + 0xa4) += dt;
    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x8c) = (*(unsigned int *)(a + 0x8c) | 0x10) & ~0x9000;
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) |= 0x1000;
        fn_80129E1C(a, 4, 0);
        ++a[0x92];
    case 1:
        if (a[0x277] > 252) {
            a[0x277] = 255;
            *(unsigned int *)(a + 0x8c) = (*(unsigned int *)(a + 0x8c) & ~0x10) | 0x9000;
            *(unsigned int *)(a + 0x7a8) &= ~0x10;
            *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) &= ~0x1000;
            *(float *)(a + 0xa4) = lbl_801FF3BC[0];
            *(float *)(a + 0x26c) = lbl_801FF3C0[0];
            ++a[0x92];
        } else {
            a[0x277] += 3;
        }
        break;
    case 5: case 8: case 11: case 14: case 17: case 20: case 23: case 26:
        *(float *)(a + 0x64) -= *(float *)(a + 0x26c) * dt;
    case 2:
        if (*(float *)(a + 0xa4) > lbl_801FF3C4[0]) {
            fn_800AC454(a);
            *(float *)(a + 0xa4) = lbl_801FF3BC[0];
            ++a[0x92];
        }
        break;
    case 3: case 6: case 9: case 12: case 15: case 18: case 21: case 24: case 27:
        if (*(float *)(a + 0xa4) > lbl_801FF3C8[0]) {
            if ((*(float *)(a + 0x70) < lbl_801FF3BC[0]
                     ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) < lbl_801FF3CC[0]
                && fn_80032CF8(a) < lbl_801FF3BC[0])
                *(float *)(a + 0x2ec) = lbl_801FF3D0[0];
            else if ((*(float *)(a + 0x70) < lbl_801FF3BC[0]
                          ? -*(float *)(a + 0x70) : *(float *)(a + 0x70)) > lbl_801FF3CC[0]
                     && fn_80032CF8(a) > lbl_801FF3BC[0])
                *(float *)(a + 0x2ec) = lbl_801FF3BC[0];
            else
                *(float *)(a + 0x2ec) = *(float *)(a + 0x70);
            ++a[0x92];
        }
        break;
    case 4: case 7: case 10: case 13: case 16: case 19: case 22: case 25: case 28:
        if (*(float *)(a + 0x70) - *(float *)(a + 0x2ec) < dt * lbl_801FF3D4[0]) {
            *(float *)(a + 0x70) = *(float *)(a + 0x2ec);
            *(float *)(a + 0xa4) = lbl_801FF3BC[0];
            ++a[0x92];
        } else {
            *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70),
                                              *(float *)(a + 0x2ec), dt * lbl_801FF3D4[0]);
            while (*(float *)(a + 0x70) >= lbl_801FF3D0[0])
                *(float *)(a + 0x70) -= lbl_801FF3D8[0];
            while (*(float *)(a + 0x70) <= lbl_801FF3DC[0])
                *(float *)(a + 0x70) += lbl_801FF3D8[0];
        }
        break;
    case 29:
        *(unsigned int *)(a + 0x8c) = (*(unsigned int *)(a + 0x8c) | 0x10) & ~0x9000;
        *(unsigned int *)(a + 0x7a8) |= 0x10;
        *(unsigned int *)(*(unsigned char **)(a + 0x774) + 0xd0) |= 0x1000;
        ++a[0x92];
        break;
    case 30:
        if (a[0x277] < 7) {
            a[0x277] = 0;
            fn_800FE8C0(a, 3, 0);
        } else {
            a[0x277] -= 7;
        }
        break;
    }
}

void fn_800ABF9C(void *object)
{
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800F947C(int, float *, unsigned char);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C5C0(void *);
    extern const float lbl_801FF3E0[][2];
    struct Effect {
        unsigned char pad0[0x44];
        float x, y;
        unsigned char pad4C[0x10];
        float vx, vy;
        unsigned char pad64[0xc];
        float field70;
        unsigned char pad74[0x14];
        float field88;
        unsigned char pad8C[0xc];
        float field98;
        unsigned char pad9C[0x28];
        float fieldC4;
        unsigned char padC8[0x180];
        unsigned int flags;
        unsigned char color;
    };
    unsigned char *actor = object;
    unsigned char pattern = (unsigned int)fn_8019D630() % 6;
    unsigned int i;
    struct Effect *effect;
    if (*(short *)(actor + 0xfac) <= 0) {
        fn_80129E1C(actor, 3, 0);
        fn_800F947C(0, (float *)(actor + 0x60), 0);
        for (i = 0; i < 6; ++i) {
            effect = fn_800C513C(i + 0x2de, 2, (float *)(actor + 0x60));
            if (effect) {
                effect->flags |= 0x40000;
                effect->color = actor[0x794];
                effect->fieldC4 = 0.97f;
                effect->field70 = -1.3f;
                effect->field98 = 1.5f;
                switch ((unsigned int)pattern) {
                case 0:
                    effect->vx = -10.0f - (float)(i * (fn_8019D630() & 3));
                    effect->vy = fn_8019D704() * (float)i;
                    break;
                case 1:
                    effect->vx = (float)(i * (fn_8019D630() & 3)) + 15.0f;
                    effect->vy = fn_8019D704() * (float)i;
                    break;
                case 2:
                    effect->vx = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                    effect->vy = -3.0f - (float)(i * (fn_8019D630() & 3));
                    break;
                case 3:
                    effect->vx = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                    effect->vy = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                    break;
                case 4:
                    effect->vx = 10.0f - (float)(i * (fn_8019D630() & 3));
                    effect->vy = fn_8019D704() * (float)i + 5.0f;
                    break;
                case 5:
                    effect->vx = (float)(i * (fn_8019D630() & 3)) + -15.0f;
                    effect->vy = fn_8019D704() * (float)i + -5.0f;
                    break;
                }
                effect->field88 = (float)(i + 2) * 360.0f * (1.0f / 4096.0f);
                effect->vy *= 1.5f;
                effect->x += lbl_801FF3E0[i][0];
                effect->y += lbl_801FF3E0[i][1];
            }
        }
    }
    *(int *)(*(unsigned char **)(actor + 0x106c) + 0x106c) = 0;
    fn_8019C7CC(*(void **)(actor + 0x1060));
    fn_8019C5C0(actor);
}

void fn_800AC398(void* actor) {
}

void fn_800AC39C(void *object)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    struct Actor {
        unsigned char pad0[0x60];
        float x, y, z;
        float rx, ry, rz;
        float sx, sy, sz;
        unsigned char pad84[0x250];
        float field2D4;
        unsigned char pad2D8[0x4BC];
        unsigned char field794;
        unsigned char pad795[0x5B];
        float field7F0;
        unsigned char pad7F4[0x3D];
        unsigned char field831;
    };
    struct Actor *actor = object;
    struct Actor *spawned;

    spawned = fn_8009F3C4(-1, 0x6B707, 0x55, 0, actor->ry, 255,
                          actor->x, actor->y + 35.0f,
                          actor->z, 2, actor->field831, actor->field794);
    if (spawned) {
        spawned->rx = -1.5707963705062866f;
        spawned->sz = spawned->sy = spawned->sx = 0.3f;
        spawned->field2D4 = actor->field2D4;
        spawned->field7F0 = 3.0f;
        fn_800FE8C0(spawned, 1, 1);
    }
}

void fn_800AC454(void *object)
{
    typedef struct Vector { float x, y, z; } Vector;
    struct Actor {
        unsigned char pad0[0x60];
        Vector position;
        Vector rotation;
        unsigned char pad78[0x71c];
        unsigned char field794;
        unsigned char pad795[0x21f];
        unsigned short counter;
    };
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80129E1C(void *, int, int);
    extern unsigned char *lbl_803381B0;
    struct Actor *actor = object;
    float matrix[12];
    Vector offset;
    Vector rotation;
    struct Actor *effect;

    if (actor->counter & 1)
        offset.x = 30.0f;
    else
        offset.x = -30.0f;
    if (actor->rotation.y > 1.5707963705062866f)
        offset.z = 0.0f;
    else
        offset.z = -0.0f;
    ++actor->counter;
    offset.y = 0.0f;
    rotation = actor->rotation;
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
    fn_801C8C60((float *)&actor->position, (float *)&offset, (float *)&offset);
    effect = fn_800F47C8(-1, 0x40007, 0x7f, 2, 0.0f, 255,
                         offset.x, offset.y, offset.z, 0, actor->field794);
    if (effect) {
        effect->rotation.y = (actor->rotation.y < 1.5707963705062866f) ? 0.0f : 3.1415927410125732f;
        if (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x40000000)
            fn_80129E1C(actor, 1, 0);
        else
            fn_80129E1C(actor, 0, 0);
    }
}
