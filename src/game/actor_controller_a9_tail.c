#include "include_asm.h"

void fn_800B1524(unsigned char *actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char *lbl_803381B0;
    extern int fn_80129E1C(void *, int, int);
    extern float fn_8003307C(void *, void *);
    extern float fn_80033188(float *, float *);
    extern float fn_8003320C(float *, float *);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_801C8C84(float *, float *, float *);
    extern void *fn_800B0E1C(void *, int, float);
    extern void fn_800B0FD0(int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern float fn_800E9254(void *, void *);
    extern float fn_800E90A4(float *, float *);
    extern void fn_800E9D5C(float *, float *, float *, float);
    extern float func_801B5900(float);
    extern float func_801B5D1C(float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8019C5C0(void *);
    extern void *fn_800C513C(int, int, void *);
    extern const Vector lbl_801FF85C[];
    extern unsigned char lbl_8021E564[], lbl_8021E568[];
    struct Descriptor { int kind; Vector position; };
    /* Reuse vector work slots across states; preserve their eight-byte alignment. */
    struct {
        Vector initial __attribute__((aligned(8)));
        float initial_matrix[12] __attribute__((aligned(8)));
        Vector delta __attribute__((aligned(8)));
        Vector old __attribute__((aligned(8)));
        Vector copy1 __attribute__((aligned(8)));
        float matrix[12] __attribute__((aligned(8)));
        Vector from __attribute__((aligned(8)));
        Vector to __attribute__((aligned(8)));
        Vector other __attribute__((aligned(8)));
        Vector copy5 __attribute__((aligned(8)));
    } local;
    unsigned char *context = lbl_803381B0;
    float step = *(float *)(context + 0x52484);

    (*(float *)(actor + 0xa4)) += step;
    (*(float *)(actor + 0xa8)) += step;
    ++(*(short *)(actor + 0xa0));
    if (actor[0x95] != 12) {
        if ((*(unsigned int *)(context + 0xa70)) & 0x08000000) return;
        if ((short)((*(short *)(actor + 0xa0)) % 6) != 0) fn_80129E1C(actor,0x33,0);
        if ((short)((*(short *)(actor + 0xa0)) % 7) != 0) fn_80129E1C(actor,0x34,0);
    }
    switch (actor[0x92]) {
    case 0:
        switch (actor[0x95]) {
        default:
            fn_80129E1C(actor,0x36,0);
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x60));
            (*(short *)(actor + 0x9c))=0;
            actor[0x92]=3;
            break;
        case 1:
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x60));
            (*(short *)(actor + 0x9c))=0;
            ++actor[0x92];
            break;
        case 6:
            fn_80129E1C(actor,0x42,0);
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x7ac));
            (*(short *)(actor + 0x9c))=0;
            actor[0x92]=3;
            break;
        case 7:
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x60));
            (*(short *)(actor + 0x9c))=0;
            actor[0x92]=5;
            break;
        case 8: case 9: case 10: case 11:
            fn_80129E1C(actor,0x36,0);
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x60));
            (*(short *)(actor + 0x9e))=(*(short *)(actor + 0x9c))=0;
            actor[0x92]=7;
            break;
        case 12:
            (*(Vector *)(actor + 0x7b8)) = (*(Vector *)(actor + 0x60));
            (*(Vector *)(actor + 0x7c4)) = (*(Vector *)(actor + 0x60));
            (*(short *)(actor + 0x9e))=(*(short *)(actor + 0x9c))=0;
            actor[0x92]=9;
            break;
        }
        /* fall through */
    case 1:
        if ((*(float *)(actor + 0xa4)) > 1.0f) {
            unsigned char *effect;
            local.initial=lbl_801FF85C[0];
            fn_801C85D8(local.initial_matrix,'x',-fn_8003307C(actor+0x7ac,actor+0x7b8));
            fn_801C8A50(local.initial_matrix,(float *)&local.initial,(float *)&local.initial);
            (*(Vector *)(actor + 0x268))=(*(Vector *)(actor + 0x7b8));
            fn_801C8C60(((float *)(actor + 0x7b8)),(float *)&local.initial,((float *)(actor + 0x7b8)));
            effect=fn_800B0E1C(actor+0x7b8,0,1.0f);
            if (effect) {
                fn_800067D0(*(signed char *)(actor+0x794),0x80000,actor+0x268,0,0,&local.delta,0,0);
                fn_800067D0(*(signed char *)(actor+0x794),0x80000,actor+0x7b8,0,0,&local.old,0,0);
                local.copy1=local.delta;
                fn_8019D768((float *)&local.copy1,(float *)&local.delta);
                local.copy1=local.old;
                fn_8019D768((float *)&local.copy1,(float *)&local.old);
                (*(float *)(effect + 0x7c))=-fn_800E9254(&local.delta,&local.old);
                (*(unsigned int *)(effect + 0x248))|=0x40000;
                effect[0x24c]=actor[0x794];
                if (fn_8003320C(((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8))) < 65.0f) {
                    (*(unsigned int *)(effect + 0x10c))=0x01040100;
                    (*(float *)(actor + 0xa4))=0.0f;
                    ++actor[0x92];
                }
            }
        }
        break;
    case 2: case 6:
        fn_800B0FD0(0);
        (*(short *)((*(unsigned char * *)(actor + 0x1068)) + 0x9b4))&=~4;
        (*(unsigned char * *)((*(unsigned char * *)(actor + 0x1068)) + 0x1068))=0;
        (*(unsigned int *)(actor + 0x7a8))|=0x80000000;
        break;
    case 3: {
        float scale;
        if (!((*(unsigned short *)((*(unsigned char * *)(actor + 0x1068)) + 0x9b4))&4)) { ++actor[0x92]; break; }
        (*(Vector *)(actor + 0x7b8))=(*(Vector *)(actor + 0x7c4));
        switch (actor[0x95]) {
        case 2: default: break;
        case 3: {
            float angle=fn_80033188(((float *)(actor + 0x7ac)),((float *)((*(unsigned char * *)(actor + 0x1068)) + 0x60)));
            if ((angle < 0.0f ? -angle : angle) < 10.0f) {
                actor[0x95]=2; ++actor[0x92]; return;
            }
            (*(float *)(actor + 0x7b4)) += step * (angle > 0.0f ? 5.0f : -5.0f);
            break;
        }
        case 4: {
            float angle=fn_80033188(((float *)(actor + 0x7ac)),((float *)((*(unsigned char * *)(actor + 0x1068)) + 0x60)));
            float distance=(*(float *)(lbl_803381B0 + 0xc9c))*0.5f-200.0f;
            if ((angle < 0.0f ? -angle : angle) > distance) {
                actor[0x95]=2; ++actor[0x92]; return;
            }
            (*(float *)(actor + 0x7b4)) += step * (angle < 0.0f ? 9.0f : -9.0f);
            break;
        }
        case 5:
            if ((*(float *)(actor + 0x7b0)) > (*(float *)((*(unsigned char * *)(actor + 0x1068)) + 0x64))+200.0f) {
                actor[0x95]=2; ++actor[0x92]; return;
            }
            (*(float *)(actor + 0x7b0))+=step*10.0f;
            break;
        case 6: {
            (*(Vector *)(actor + 0x7b8))=(*(Vector *)((*(unsigned char * *)(actor + 0x1068)) + 0x60));
            fn_801C8C84(((float *)(actor + 0x7b8)),((float *)(actor + 0x7c4)),(float *)&local.delta);
            fn_801C8C60(((float *)(actor + 0x7ac)),(float *)&local.delta,((float *)(actor + 0x7ac)));
            (*(float *)(actor + 0x7b0))=-20.0f;
            (*(Vector *)(actor + 0x7c4))=(*(Vector *)(actor + 0x7ac));
            if ((*(float *)(actor + 0xa8)) < 60.0f)
                (*(float *)(actor + 0x7b4))+=step+step;
            else if ((*(float *)(actor + 0xa8)) < 180.0f)
                (*(float *)(actor + 0x7b4))-=step+step;
            else if ((*(float *)(actor + 0xa8)) < 240.0f)
                (*(float *)(actor + 0x7b4))+=step+step;
            else (*(float *)(actor + 0xa8))=0.0f;
            break;
        }
        }
        ((struct Descriptor *)lbl_8021E564)->position.y = 0.0f;
        ((struct Descriptor *)lbl_8021E564)->position.z = 0.0f;
        scale=1.0f;
        if (actor[0x95]==2) fn_800B0FD0(1);
        for (;;) {
            unsigned char *effect;
            float angle;
            float distance;
            local.delta=lbl_801FF85C[0];
            distance=fn_8003320C(((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8)));
            fn_801C85D8(local.matrix,'x',-fn_8003307C(actor+0x7ac,actor+0x7b8));
            fn_801C8A50(local.matrix,(float *)&local.delta,(float *)&local.delta);
            (*(Vector *)(actor + 0x268))=(*(Vector *)(actor + 0x7b8));
            fn_801C8C60(((float *)(actor + 0x7b8)),(float *)&local.delta,((float *)(actor + 0x7b8)));
            if (distance < 65.0f) {
                if (actor[0x95]==6) return;
                if ((*(short *)(actor + 0x9c))==0) {
                    unsigned char *effect=fn_800C513C(0x82b7,0,actor+0x7b8);
                    if (effect) {
                        (*(unsigned int *)(effect + 0xd0))|=0xa000;
                        (*(float *)(effect + 0x238))=10.0f;
                        (*(unsigned int *)(effect + 0x248))|=0x40000;
                        effect[0x24c]=actor[0x794];
                        (*(float *)(effect + 0x98))=0.4f;
                        (*(short *)(actor + 0x9c))=3;
                        (*(unsigned char * *)(actor + 0xfe0))=effect;
                    } else (*(unsigned char * *)(actor + 0xfe0))=0;
                } else {
                    if ((*(unsigned char * *)(actor + 0xfe0))) (*(Vector *)((*(unsigned char * *)(actor + 0xfe0)) + 0x40))=(*(Vector *)(actor + 0x7b8));
                    --(*(short *)(actor + 0x9c));
                }
                return;
            }
            fn_800067D0(*(signed char *)(actor+0x794),0x80000,actor+0x268,0,0,&local.old,0,0);
            fn_800067D0(*(signed char *)(actor+0x794),0x80000,actor+0x7b8,0,0,&local.from,0,0);
            local.to=local.old; fn_8019D768((float *)&local.to,(float *)&local.old);
            local.to=local.from; fn_8019D768((float *)&local.to,(float *)&local.from);
            angle=fn_800E9254(&local.old,&local.from);
            effect=fn_800B0E1C(actor+0x7b8,1,scale);
            if (effect) {
                (*(float *)(effect + 0x7c))=-angle;
                (*(unsigned int *)(effect + 0x248))|=0x40000;
                effect[0x24c]=actor[0x794];
                if (actor[0x95]!=2) {
                    (*(float *)(effect + 0x228))=2.0f;
                    effect[0x114]=2;
                }
            }
            scale=scale < 2.6f ? scale+0.4f : 3.0f;
            fn_800067D0(*(signed char *)(actor+0x794),0x80000,actor+0x7b8,0,0,lbl_8021E568,0,0);
            fn_800DD9A0(actor,lbl_8021E564);
        }
        break;
    }
    case 4: case 8:
        (*(short *)((*(unsigned char * *)(actor + 0x1068)) + 0x9b4))&=~4;
        (*(unsigned char * *)((*(unsigned char * *)(actor + 0x1068)) + 0x1068))=0;
        fn_800B0FD0(0);
        fn_8019C5C0(actor);
        break;
    case 5:
        if ((*(float *)(actor + 0xa4)) > 1.0f) {
            unsigned char *effect;
            local.old=(*(Vector *)(actor + 0x7b8));
            fn_800E9D5C(((float *)(actor + 0x7b8)),((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8)),64.0f);
            effect=fn_800B0E1C(actor+0x7b8,0,1.0f);
            if (effect) {
                local.copy5=local.old; fn_8019D768((float *)&local.copy5,(float *)&local.from);
                local.copy5=(*(Vector *)(actor + 0x7b8)); fn_8019D768((float *)&local.copy5,(float *)&local.other);
                (*(float *)(effect + 0x7c))=-fn_800E9254(&local.from,&local.other);
                effect[0x24c]=actor[0x794];
                if (func_801B5900(fn_800E90A4(((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8)))) < 65.0f) {
                    (*(unsigned int *)(effect + 0x10c))=0x01040100;
                    (*(float *)(actor + 0xa4))=0.0f;
                    ++actor[0x92];
                }
            }
        }
        break;
    case 7:
        if (!((*(unsigned short *)((*(unsigned char * *)(actor + 0x1068)) + 0x9b4))&4)) { ++actor[0x92]; break; }
        /* fall through */
    case 9: {
        float scale;
        if (actor[0x95]==12 && (*(float *)(actor + 0xa4))>(*(float *)(actor + 0x9d4))) {
            fn_8019C5C0(actor); break;
        }
        (*(Vector *)(actor + 0x7b8))=(*(Vector *)(actor + 0x7c4));
        switch (actor[0x95]) {
        case 8: default:
            fn_800067D0(0,0x80000,actor+0x268,0,0,actor+0x7ac,0,0);
            (*(float *)(actor + 0x26c))=func_801B5D1C((*(float *)(actor + 0xa8))*0.06981317f)*600.0f+300.0f;
            (*(float *)(actor + 0x270))+=step*18.0f;
            break;
        case 9:
            fn_800067D0(0,0x80000,actor+0x268,0,0,actor+0x7ac,0,0);
            (*(float *)(actor + 0x26c))=func_801B5D1C((*(float *)(actor + 0xa8))*0.06981317f)*600.0f+300.0f;
            (*(float *)(actor + 0x270))-=step*18.0f;
            break;
        case 10:
            fn_800067D0(0,0x80000,actor+0x268,0,0,actor+0x7ac,0,0);
            if (*(signed char *)(lbl_803381B0+0xf1)<=1)
                (*(float *)(actor + 0x270))+=step*17.0f;
            else (*(float *)(actor + 0x270))+=step*34.0f;
            break;
        case 11:
            fn_800067D0(0,0x80000,actor+0x268,0,0,actor+0x7ac,0,0);
            if (*(signed char *)(lbl_803381B0+0xf1)<=1)
                (*(float *)(actor + 0x270))-=step*17.0f;
            else (*(float *)(actor + 0x270))-=step*34.0f;
            break;
        case 12: break;
        }
        scale=1.0f;
        ((struct Descriptor *)lbl_8021E564)->position.y = 0.0f;
        ((struct Descriptor *)lbl_8021E564)->position.z = 0.0f;
        for (;;) {
            local.old=(*(Vector *)(actor + 0x7b8));
            fn_800E9D5C(((float *)(actor + 0x7b8)),((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8)),64.0f);
            if (func_801B5900(fn_800E90A4(((float *)(actor + 0x7ac)),((float *)(actor + 0x7b8)))) < 65.0f) {
                if ((*(short *)(actor + 0x9c))==0) {
                    unsigned char *effect=fn_800C513C(0x82b7,0,actor+0x7b8);
                    if (effect) {
                        (*(unsigned int *)(effect + 0xd0))|=0xa000;
                        (*(float *)(effect + 0x238))=10.0f;
                        effect[0x24c]=actor[0x794];
                        (*(float *)(effect + 0x98))=0.4f;
                        (*(short *)(actor + 0x9c))=3;
                        (*(unsigned char * *)(actor + 0xfe0))=effect;
                    } else (*(unsigned char * *)(actor + 0xfe0))=0;
                } else {
                    if ((*(unsigned char * *)(actor + 0xfe0))) (*(Vector *)((*(unsigned char * *)(actor + 0xfe0)) + 0x40))=(*(Vector *)(actor + 0x7b8));
                    --(*(short *)(actor + 0x9c));
                }
                return;
            }
            {
                float angle;
                unsigned char *effect;
                local.other=local.old; fn_8019D768((float *)&local.other,(float *)&local.from);
                local.other=(*(Vector *)(actor + 0x7b8)); fn_8019D768((float *)&local.other,(float *)&local.to);
                angle=fn_800E9254(&local.from,&local.to);
                if (actor[0x95]==12) effect=fn_800B0E1C(actor+0x7b8,1,scale);
                else effect=fn_800B0E1C(actor+0x7b8,1,scale);
                if (effect) {
                    (*(float *)(effect + 0x7c))=-angle;
                    effect[0x24c]=actor[0x794];
                    effect[0x114]=2;
                    (*(float *)(effect + 0x228))=2.0f;
                }
                scale=scale < 2.6f ? scale+0.4f : 3.0f;
                if (actor[0x95]!=12) {
                    ((struct Descriptor *)lbl_8021E564)->position=(*(Vector *)(actor + 0x7b8));
                    fn_800DD9A0(actor,lbl_8021E564);
                }
            }
        }
        break;
    }
    }
}

void fn_800B2618(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 4, 0, 0, 3);
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000;
        *(float *)(actor + 0x7ec) = 9.0f;
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x7ec) > 0.0f) {
            *(float *)(actor + 0x7ec) += step * 1.4f;
        } else {
            actor[0x7e7] = 1;
            *(unsigned int *)(actor + 0x7a8) |= 0x20;
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800B272C(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        fn_800A42C4(actor, 4, 0, 0, 3);
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7e8) = 0x80000101;
        if (*(float *)(actor + 0x70) <= 1.5707964f)
            *(unsigned int *)(actor + 0x7e8) |= 0x02000000;
        else
            *(unsigned int *)(actor + 0x7e8) |= 0x01000000;
        *(float *)(actor + 0x7ec) = 0.0f;
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4)) {
            actor[0x7e7] = 0;
            if (actor[0x91] == 12)
                fn_800FE8C0(actor, 1, 0);
            else if (actor[0x91] == 35)
                fn_800FE8C0(actor, 1, 25);
            else
                fn_800FE8C0(actor, 1, 31);
        }
        break;
    }
}

struct ActorA9Links;

void fn_800B2854(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800B3608(struct ActorA9Links *);
    extern int fn_8019D630(void);
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FF8E4[], lbl_801FF8E8[], lbl_801FF8EC[], lbl_801FF8F0[];
    extern const float lbl_801FF8F4[], lbl_801FF8F8[], lbl_801FF8FC[], lbl_801FF900[];
    extern const float lbl_801FF904[], lbl_801FF908[], lbl_801FF90C[], lbl_801FF910[], lbl_801FF914[];
    typedef struct { float x, y, z; } Vector;
    extern Vector lbl_8021E4DC[];
    struct Base {
        unsigned char pad000[0x60];
        Vector position;
        unsigned char pad06c[0x19c - 0x6c];
        Vector position19c;
        unsigned char pad1a8[0x214 - 0x1a8];
        float angle214;
    };
    extern struct Base lbl_802C6280;
    struct Model { unsigned char pad[0xd0]; unsigned int flags; };
    struct Actor {
        unsigned char pad000[0x60];
        Vector position;
        unsigned char pad06c[4];
        float angle;
        unsigned char pad074[0x8c - 0x74];
        unsigned int flags;
        unsigned char pad090;
        unsigned char action, state;
        unsigned char pad093[0x9c - 0x93];
        short index;
        unsigned char pad09e[0xa4 - 0x9e];
        float timer;
        unsigned char pad0a8[0x25c - 0xa8];
        Vector position25c;
        unsigned char pad268[0x277 - 0x268];
        unsigned char alpha;
        unsigned char pad278[0x2d4 - 0x278];
        float ground;
        unsigned char pad2d8[0x2ec - 0x2d8];
        float targetAngle;
        unsigned char pad2f0[0x774 - 0x2f0];
        struct Model *model;
        unsigned char pad778[0x7a8 - 0x778];
        unsigned int flags7a8;
        unsigned char pad7ac[0x7e7 - 0x7ac];
        unsigned char flag7e7;
        unsigned char pad7e8[0x9bc - 0x7e8];
        short value9bc;
        unsigned char pad9be[4];
        short value9c2;
        unsigned char pad9c4[0xa24 - 0x9c4];
        Vector positionA24, positionA30, positionA3c;
        int valueA48;
    };
    struct Actor *a = (struct Actor *)actor;
    Vector position, offset;
    float matrix[12];
    float step = *(float *)(lbl_803381B0 + 0x52484);
    struct Base *base = &lbl_802C6280;
    float angle, distance;

    angle = fn_80032E28(actor);
    a->targetAngle = angle;
    a->angle += fn_800E93E8(a->angle, angle, step * lbl_801FF8E4[0]);
    while (a->angle >= lbl_801FF8E8[0])
        a->angle -= lbl_801FF8EC[0];
    while (a->angle <= lbl_801FF8F0[0])
        a->angle += lbl_801FF8EC[0];
    a->timer += step;
    switch (a->state) {
    case 0:
        fn_800A42C4(actor, 0x8000000e, 0, 1, 6);
        a->timer = lbl_801FF8F4[0];
        a->flags = (a->flags | 0x14) & 0xffff68ff;
        a->model->flags |= 0x1000;
        a->flag7e7 = 1;
        a->flags7a8 |= 0x30;
        ++a->state;
        break;
    case 1:
        fn_800E36CC(actor);
        if (a->alpha < 7)
            a->alpha = 0;
        else
            a->alpha -= 7;
        if (a->timer > lbl_801FF8F8[0]) {
            fn_800B3608((struct ActorA9Links *)actor);
            ++a->state;
            a->timer = lbl_801FF8F4[0];
            a->alpha = 0;
        }
        break;
    case 2:
        if (a->timer > lbl_801FF8FC[0]) {
            if (a->action == 0x1d && a->value9bc != 0)
                break;
            if (a->action == 0xd)
                a->index = fn_8019D630() & 1;
            else
                a->index = (fn_8019D630() & 1) + 2;
            position = lbl_802C6280.position19c;
            position.y += lbl_801FF900[0];
            offset = lbl_8021E4DC[a->index];
            fn_801C85D8(matrix, 0x79, base->angle214);
            fn_801C8A50(matrix, (float *)&offset, (float *)&offset);
            fn_801C8C60((float *)&position, (float *)&offset, (float *)&offset);
            a->flags |= 0x01000000;
            a->valueA48 = 12;
            a->positionA24 = position;
            a->positionA30 = offset;
            a->flags7a8 |= 1;
            ++a->state;
        }
        break;
    case 3:
        if ((a->index & 1) == 0)
            distance = lbl_801FF8F8[0];
        else
            distance = lbl_801FF904[0];
        if (a->positionA3c.x == a->positionA30.x &&
            a->positionA3c.y == a->positionA30.y &&
            a->positionA3c.z == a->positionA30.z) {
            a->position = base->position;
            a->position.y += lbl_8021E4DC[a->index].y;
            a->position.z += lbl_8021E4DC[a->index].z + distance;
        } else {
            a->position = base->position;
            a->position.y += lbl_8021E4DC[a->index].y;
            a->position.z -= lbl_8021E4DC[a->index].z + distance;
        }
        if (a->action == 0x18) {
            float width, z;
            a->position.x = lbl_801FF8F4[0];
            a->position.y = lbl_801FF908[0];
            width = *(float *)(lbl_803381B0 + 0xc9c);
            z = base->position.z;
            a->position.z = z + ((fn_8019D630() & 1) ?
                -width / lbl_801FF90C[0] : width / lbl_801FF90C[0]);
        } else if (a->action == 0x1c) {
            float z;
            a->position.x = lbl_801FF8F4[0];
            a->position.y = lbl_801FF910[0];
            z = base->position.z;
            if (fn_8019D630() & 1)
                a->position.z = z + lbl_801FF914[0];
            else
                a->position.z = z + lbl_801FF908[0];
        }
        a->position25c = a->position;
        a->alpha = 0;
        ++a->state;
        break;
    case 4:
        if (a->alpha > 248) {
            a->alpha = 255;
            a->flags7a8 &= ~0x10;
            a->flags = (a->flags | 0x9700) & ~0x10;
            a->model->flags &= ~0x1000;
            {
                int action = a->action;
                if (action == 0x1c) goto action1c;
                if (action > 0x1c) goto high;
                if (action == 0xf) goto normal;
                if (action > 0xf) goto middle;
                if (action == 0xd) goto action0d;
                goto normal;
            middle:
                if (action == 0x18) goto action18;
                goto normal;
            high:
                if (action == 0x24) goto action24;
                if (action <= 0x24) goto normal;
                if (action == 0x25) goto action25;
                goto normal;
            action24:
                if (a->position.y > a->ground) {
                    fn_800FE8C0(actor, 1, 0x17);
                    break;
                }
            action0d:
                fn_800FE8C0(actor, 1, 0xe);
                break;
            action18:
                a->value9c2 = 0;
                fn_800FE8C0(actor, 1, 5);
                break;
            action1c:
                fn_800FE8C0(actor, 1, 9);
                break;
            normal:
                fn_800FE8C0(actor, 1, 1);
                break;
            action25:
                fn_800FE8C0(actor, 1, 0x12);
                break;
            }
        } else {
            a->alpha += 7;
        }
        break;
    }
}

void fn_800B2EBC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_8019D630(void);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800B32FC(void *, void (*)(void *, int), int, unsigned int);
    extern void fn_8003B2D8(void *, int);
    extern void fn_800B33B8(void *);
    extern void fn_800A1780(void *, void *, float);
    extern void fn_800FE664(void *, unsigned char *);
    extern int fn_800FE6DC(void *, unsigned char *, int);
    extern int fn_800FAC90(void *, int, float);
    extern void fn_800FAD58(int, void *);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80216820[], lbl_8021E60C[], lbl_8021E5D4[];
    extern const float lbl_801FF918[], lbl_801FF91C[], lbl_801FF920[], lbl_801FF924[];
    extern const float lbl_801FF928[], lbl_801FF92C[], lbl_801FF930[], lbl_801FF934[];
    extern const float lbl_801FF938[], lbl_801FF93C[], lbl_801FF940[], lbl_801FF944[], lbl_801FF948[];
    float values[3];
    float angle;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int result;

    angle = fn_80032E28(actor);
    *(float *)(actor + 0x2ec) = angle;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), angle, step * lbl_801FF918[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FF91C[0])
        *(float *)(actor + 0x70) -= lbl_801FF920[0];
    while (*(float *)(actor + 0x70) <= lbl_801FF924[0])
        *(float *)(actor + 0x70) += lbl_801FF920[0];
    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        if (actor[0x94] == 4) {
            actor[0x830] = 255;
            *(unsigned int *)(actor + 0xa24) |= 2;
        }
        actor[0x93] = fn_8019D630() & 1;
        if (actor[0x94] == 0xa9)
            fn_800B32FC(actor, fn_8003B2D8, 1000, 0);
        values[0] = lbl_801FF928[0];
        if (actor[0x93] == 0) {
            fn_800A42C4(actor, 0x2d, 0, 4, 5);
            fn_80129E1C(actor, 7, 0);
            values[1] = lbl_801FF92C[0];
        } else {
            fn_800A42C4(actor, 0x2c, 0, 4, 5);
            fn_80129E1C(actor, 4, 0);
            values[1] = lbl_801FF930[0];
        }
        if (*(float *)(actor + 0x70) > lbl_801FF934[0])
            values[2] = lbl_801FF938[0];
        else
            values[2] = lbl_801FF93C[0];
        *(float *)(actor + 0xa4) = lbl_801FF928[0];
        fn_800A1780(actor, values, lbl_801FF940[0]);
        ++actor[0x92];
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2d4) || *(float *)(actor + 0xa4) > lbl_801FF944[0])
            ++actor[0x92];
        *(float *)(actor + 0x2ec) = *(float *)(actor + 0x70);
        break;
    case 2:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            fn_800FE664(actor, lbl_80216820 + actor[0x93] * 8);
            fn_80129E1C(actor, 0x2e, 0);
            actor[0x796] = 0;
            ++actor[0x92];
        }
        *(float *)(actor + 0x2ec) = *(float *)(actor + 0x70);
        break;
    case 3:
        if (fn_800FE6DC(actor, lbl_80216820 + actor[0x93] * 8, actor[0x796])) {
            result = fn_800FAC90(actor, actor[0x93], lbl_801FF948[0]);
            if (result > 0) {
                if (actor[0x796] == 0)
                    fn_800FAD58(result, actor);
                if (actor[0x94] == 0xa9)
                    fn_800B33B8(actor);
                if (actor[0x94] == 4) {
                    actor[0x830] = 0;
                    *(unsigned int *)(actor + 0xa24) &= ~2;
                }
                actor[0x796] = 1;
                ++actor[0x92];
            }
            if (actor[0x93] == 0) {
                float saved_angle = *(float *)(actor + 0x2ec);
                unsigned char *effect = lbl_8021E60C;
                effect[0x2e] = saved_angle == lbl_801FF928[0] ? 0x10 : 0x13;
                fn_800DD9A0(actor, effect);
            } else {
                float saved_angle = *(float *)(actor + 0x2ec);
                unsigned char *effect = lbl_8021E5D4;
                effect[0x2e] = saved_angle == lbl_801FF928[0] ? 7 : 0xb;
                fn_800DD9A0(actor, effect);
            }
        }
        /* Fall through. */
    case 4:
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            if (actor[0x94] == 0xa9)
                fn_800FE8C0(actor, 1, 0);
            else if (actor[0x94] == 4) {
                fn_800FE8C0(actor, 1, 0x10);
                actor[0x830] = 0;
            }
        }
        break;
    }
}

void fn_800B32FC(void *actor, void (*callback)(void *, int), int value, unsigned int limit)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    unsigned char *a = actor;
    unsigned char *effect;

    if ((*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000) == 0 &&
        limit <= *(unsigned short *)(a + 0x1054) &&
        (*(unsigned int *)(lbl_803381B0 + 0xaa4) & 0x08000000) == 0) {
        callback(actor, 0x34f);
        *(unsigned short *)(a + 0x1050) = value;
        *(unsigned short *)(a + 0x1054) = 0;
        a[0x1041] = 1;
        fn_80129D10(0, 0x3f);
        effect = fn_800C503C(0x34e, 0, *(void **)(a + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x10c) = 0x01040100;
            *(float *)(effect + 0x98) = *(float *)(a + 0x80) * 3.0f;
        }
    }
}

void fn_800B33B8(void *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_80129D10(int, int);
    struct Vector { float x, y, z; };
    struct Actor {
        unsigned char pad0[0x70];
        float angle;
        unsigned char pad74[0x84 - 0x74];
        void *owner;
        unsigned char pad88[0x830 - 0x88];
        unsigned char flag830;
        unsigned char pad831[0x8b4 - 0x831];
        unsigned char *links[32];
        unsigned char pad934[0x1041 - 0x934];
        unsigned char flag1041;
        unsigned char pad1042[0x1050 - 0x1042];
        unsigned short value1050;
    };
    struct Actor *a = actor;
    struct Vector vector;
    float matrix[12];
    struct Vector rotation;
    unsigned int i;
    unsigned char *effect;

    if (a->flag1041 == 1) {
        for (i = 0; i < 32; ++i) {
            if (a->links[i] != 0) {
                effect = a->links[i];
                *(short *)(effect + 0xd4) = 1;
                effect[0xa4] = 2;
                *(float *)(effect + 0xb4) = 255.0f;
                a->links[i] = 0;
            } else {
                effect = fn_800C503C(0x34f, 4, a->owner, 0);
                if (effect == 0)
                    continue;
                *(int *)(effect + 0x120) = 1;
            }
            vector.x = a->angle - (float)(i & 7) * 0.7853982f;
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
        a->value1050 = 0;
        a->flag830 = 0;
        a->flag1041 = 0;
    }
}

extern void fn_8019CAC0(void *);

typedef struct ActorA9Links {
    unsigned char pad000[0x830];
    unsigned char flag830;
    unsigned char pad831[0x8b4 - 0x831];
    void *links[32];
    unsigned char pad934[0x1041 - 0x934];
    unsigned char flag1041;
    unsigned char pad1042[0x1050 - 0x1042];
    unsigned short value1050;
} ActorA9Links;

void fn_800B3608(ActorA9Links *actor)
{
    unsigned int i;
    for (i = 0; 32 > i; ++i) {
        if (actor->links[i] != 0) {
            fn_8019CAC0(actor->links[i]);
            actor->links[i] = 0;
        }
    }
    actor->value1050 = 0;
    actor->flag830 = 0;
    actor->flag1041 = 0;
}

void fn_800B3670(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800B3608(ActorA9Links *);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_8003320C(float *, float *);
    extern float lbl_802C62E0[], lbl_8021E50C[], lbl_8021E518[];
    extern const float lbl_801FF980[], lbl_801FF984[], lbl_801FF988[], lbl_801FF98C[];
    struct Vector { float x, y, z; };
    struct Model { unsigned char pad[0xd0]; unsigned int flags; };
    struct Actor {
        unsigned char pad000[0x60];
        struct Vector position;
        unsigned char pad06c[0x8c - 0x6c];
        unsigned int flags;
        unsigned char pad090[2];
        unsigned char state;
        unsigned char pad093[0x9c - 0x93];
        short index;
        unsigned char pad09e[0xa4 - 0x9e];
        float timer;
        unsigned char pad0a8[0x25c - 0xa8];
        struct Vector position25c;
        unsigned char pad268[0x277 - 0x268];
        unsigned char alpha;
        unsigned char pad278[0x774 - 0x278];
        struct Model *model;
        unsigned char pad778[0x7a8 - 0x778];
        unsigned int flags7a8;
        unsigned char pad7ac[0x7e7 - 0x7ac];
        unsigned char flag7e7;
    };
    struct Actor *a = (struct Actor *)actor;
    float first, second;

    a->timer += *(float *)(lbl_803381B0 + 0x52484);
    switch (a->state) {
    case 0:
        fn_800A42C4(actor, 0x8000000e, 0, 1, 6);
        a->timer = lbl_801FF980[0];
        a->flags = (a->flags | 0x14) & 0xffff68ff;
        a->model->flags |= 0x1000;
        a->flag7e7 = 1;
        a->flags7a8 |= 0x30;
        ++a->state;
        break;
    case 1:
        fn_800E36CC(actor);
        if (a->alpha < 7)
            a->alpha = 0;
        else
            a->alpha -= 7;
        if (a->timer > lbl_801FF984[0]) {
            fn_800B3608((ActorA9Links *)actor);
            ++a->state;
            a->timer = lbl_801FF980[0];
            a->alpha = 0;
        }
        break;
    case 2:
        if (a->timer > lbl_801FF988[0]) {
            first = fn_8003320C(lbl_802C62E0, lbl_8021E50C);
            second = fn_8003320C(lbl_802C62E0, lbl_8021E518);
            if (first < second) {
                if (first < lbl_801FF98C[0])
                    a->index = 1;
                else
                    a->index = 0;
            } else {
                if (second < lbl_801FF98C[0])
                    a->index = 0;
                else
                    a->index = 1;
            }
            a->position = ((struct Vector *)lbl_8021E50C)[a->index];
            a->position25c = a->position;
            a->alpha = 0;
            ++a->state;
        }
        break;
    case 3:
        if (a->alpha > 248) {
            a->alpha = 255;
            a->flags7a8 &= ~0x10;
            a->flags = (a->flags | 0x9700) & ~0x10;
            a->model->flags &= ~0x1000;
            fn_800FE8C0(actor, 1, 0x21);
        } else {
            a->alpha += 7;
        }
        break;
    }
}

void fn_800B38EC(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800B3608(ActorA9Links *);
    extern void *fn_800B10A8(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FF990[], lbl_801FF994[], lbl_801FF998[], lbl_801FF99C[];
    extern const float lbl_801FF9A0[], lbl_801FF9A4[], lbl_801FF9A8[];
    typedef struct { float x, y, z; } Vector;
    struct Model { unsigned char pad[0xd0]; unsigned int flags; };
    struct Actor {
        unsigned char pad000[0x60];
        Vector position;
        unsigned char pad06c[0x8c - 0x6c];
        unsigned int flags;
        unsigned char pad090[2];
        unsigned char state;
        unsigned char pad093[0x9c - 0x93];
        short index;
        unsigned char pad09e[0xa4 - 0x9e];
        float timer;
        unsigned char pad0a8[0x174 - 0xa8];
        unsigned int flags174;
        unsigned char pad178[0x25c - 0x178];
        Vector position25c;
        unsigned char pad268[0x277 - 0x268];
        unsigned char alpha;
        unsigned char pad278[0x2e8 - 0x278];
        float value2e8;
        unsigned char pad2ec[0x774 - 0x2ec];
        struct Model *model;
        unsigned char pad778[0x7a8 - 0x778];
        unsigned int flags7a8;
        Vector effectPosition;
        unsigned char pad7b8[0x7e7 - 0x7b8];
        unsigned char flag7e7;
        unsigned char pad7e8[0x9b4 - 0x7e8];
        short flags9b4;
    };
    extern Vector lbl_8021DB0C[];
    struct Actor *a = (struct Actor *)actor;
    Vector *position;

    a->timer += *(float *)(lbl_803381B0 + 0x52484);
    switch (a->state) {
    case 0:
        fn_800A42C4(actor, 0x8000000e, 0, 1, 6);
        a->timer = lbl_801FF990[0];
        a->flags = (a->flags | 0x14) & 0xffff68ff;
        a->model->flags |= 0x1000;
        a->flag7e7 = 1;
        a->flags7a8 |= 0x30;
        ++a->state;
        break;
    case 1:
        fn_800E36CC(actor);
        if (a->alpha < 7)
            a->alpha = 0;
        else
            a->alpha -= 7;
        if (a->timer > lbl_801FF994[0]) {
            fn_800B3608((ActorA9Links *)actor);
            ++a->state;
            a->timer = lbl_801FF990[0];
            a->alpha = 0;
        }
        break;
    case 2:
        if (a->timer > lbl_801FF998[0]) {
            a->flags7a8 &= ~1;
            a->position.x = lbl_801FF99C[0];
            a->position.y = lbl_801FF9A0[0];
            a->position.z = lbl_801FF990[0];
            a->position25c = a->position;
            a->alpha = 0;
            ++a->state;
        }
        break;
    case 3:
        if (a->alpha > 248) {
            a->alpha = 255;
            a->flags7a8 &= ~0x10;
            a->flags = (a->flags | 0x9700) & ~0x10;
            a->model->flags &= ~0x1000;
            ++a->state;
        } else {
            a->alpha += 7;
        }
        break;
    case 4:
        a->value2e8 = lbl_801FF9A4[0];
        a->flag7e7 = 1;
        a->flags7a8 |= 0x20;
        fn_800A42C4(actor, 0x8000000a, 0, 0, 3);
        fn_80129E1C(actor, 0x22, 0);
        a->timer = lbl_801FF990[0];
        ++a->state;
        break;
    case 5:
        fn_800E36CC(actor);
        if (a->flags174 & 0x10000) {
            a->index = 0;
            ++a->state;
        }
        break;
    case 6:
        position = lbl_8021DB0C;
        do {
            a->effectPosition = *position;
            fn_800B10A8(actor, 7);
            ++position;
        } while (position <= &lbl_8021DB0C[3]);
        a->flags9b4 |= 8;
        fn_80129E1C(actor, 0x3a, 0);
        ++a->state;
        break;
    case 7:
        if (a->timer > lbl_801FF9A8[0]) {
            a->flags9b4 &= ~4;
            fn_800FE8C0(actor, 1, 0x18);
        }
        break;
    }
}

void fn_800B3C2C(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FF9AC[], lbl_801FF9B0[], lbl_801FF9B4[], lbl_801FF9B8[];
    float angle;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(actor + 0xa4) += step;
    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x8000000d, 0, 0, 3);
        fn_80129E1C(actor, (fn_8019D630() & 3) + 25, 0);
        ++actor[0x92];
        break;
    case 1:
        angle = fn_80032E28(actor);
        *(float *)(actor + 0x2ec) = angle;
        *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
            angle, step * lbl_801FF9AC[0]);
        while (*(float *)(actor + 0x70) >= lbl_801FF9B0[0])
            *(float *)(actor + 0x70) -= lbl_801FF9B4[0];
        while (*(float *)(actor + 0x70) <= lbl_801FF9B8[0])
            *(float *)(actor + 0x70) += lbl_801FF9B4[0];
        fn_800E36CC(actor);
        if (*(unsigned int *)(actor + 0x174) & 0x10000) {
            if (actor[0x91] == 0x26)
                fn_800FE8C0(actor, 1, 0x23);
            else
                fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
}

void fn_800B3DB8(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800B3608(ActorA9Links *);
    extern void *fn_800B10A8(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_8002DBE0(unsigned char *, int, int);
    extern float fn_80032E28(void *);
    extern float fn_800E93E8(float, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800B58B0(void);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021E564[];
    extern const float lbl_801FF9BC[], lbl_801FF9C0[], lbl_801FF9C4[], lbl_801FF9C8[];
    extern const float lbl_801FF9CC[], lbl_801FF9D0[], lbl_801FF9D4[], lbl_801FF9D8[];
    extern const float lbl_801FF9DC[], lbl_801FF9E0[], lbl_801FF9E4[], lbl_801FF9E8[];
    extern const float lbl_801FF9EC[], lbl_801FF9F0[], lbl_801FF9F4[], lbl_801FF9F8[];
    extern const float lbl_801FF9FC[], lbl_801FFA00[], lbl_801FFA04[], lbl_801FFA08[];
    typedef struct { float x, y, z; } Vector;
    struct Base {
        unsigned char pad000[0x60];
        Vector position;
        unsigned char pad06c[0x19c - 0x6c];
        Vector position19c;
        unsigned char pad1a8[0x214 - 0x1a8];
        float angle214;
    };
    extern struct Base lbl_802C6280;
    struct Effect { unsigned char pad[8]; float a, b; };
    struct Model { unsigned char pad[0xd0]; unsigned int flags; };
    struct Actor {
        unsigned char pad000[0x60];
        Vector position;
        unsigned char pad06c[4];
        float angle;
        unsigned char pad074[0x8c - 0x74];
        unsigned int flags;
        unsigned char pad090, action, state;
        unsigned char pad093[0x9c - 0x93];
        short index;
        unsigned char pad09e[0xa4 - 0x9e];
        float timer;
        unsigned char pad0a8[0x174 - 0xa8];
        unsigned int flags174;
        unsigned char pad178[0x25c - 0x178];
        Vector position25c;
        unsigned char pad268[0x277 - 0x268];
        unsigned char alpha;
        unsigned char pad278[0x2e8 - 0x278];
        float value2e8, targetAngle;
        unsigned char pad2f0[0x774 - 0x2f0];
        struct Model *model;
        unsigned char pad778[0x7a8 - 0x778];
        unsigned int flags7a8;
        Vector effectPosition;
        unsigned char pad7b8[0x7e7 - 0x7b8];
        unsigned char flag7e7;
        unsigned char pad7e8[0x9b4 - 0x7e8];
        short flags9b4;
    };
    struct Actor *a = (struct Actor *)actor;
    float angle;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    a->timer += step;
    switch (a->state) {
    case 0:
        fn_800A42C4(actor, 0x8000000e, 0, 1, 6);
        a->timer = lbl_801FF9BC[0];
        a->flags = (a->flags | 0x14) & 0xffff68ff;
        a->model->flags |= 0x1000;
        a->flag7e7 = 1;
        a->flags7a8 |= 0x30;
        ++a->state;
        break;
    case 1:
        fn_800E36CC(actor);
        if (a->alpha < 7)
            a->alpha = 0;
        else
            a->alpha -= 7;
        if (a->timer > lbl_801FF9C0[0]) {
            fn_800B3608((ActorA9Links *)actor);
            ++a->state;
            a->timer = lbl_801FF9BC[0];
            a->alpha = 0;
        }
        break;
    case 2:
        if (a->timer > lbl_801FF9C4[0]) {
            a->flags7a8 &= ~1;
            a->position.x = lbl_801FF9C8[0];
            a->position.y = lbl_801FF9CC[0];
            a->position.z = lbl_801FF9BC[0];
            a->position25c = a->position;
            a->alpha = 0;
            ++a->state;
        }
        break;
    case 3:
        if (a->alpha > 248) {
            a->alpha = 255;
            a->flags7a8 &= ~0x10;
            a->flags = (a->flags | 0x9700) & ~0x10;
            a->model->flags &= ~0x1000;
            ++a->state;
        } else {
            a->alpha += 7;
        }
        break;
    case 4:
        a->value2e8 = lbl_801FF9D0[0];
        a->flag7e7 = 1;
        a->flags7a8 |= 0x20;
        fn_8002DBE0(actor, 0, 2);
        fn_800A42C4(actor, 0x80000001, 0, 0, 3);
        fn_80129E1C(actor, 0x15, 0);
        a->timer = lbl_801FF9BC[0];
        ++a->state;
        break;
    case 5:
        if (a->timer > lbl_801FF9D4[0]) {
            a->effectPosition = lbl_802C6280.position;
            a->effectPosition.x = lbl_801FF9D8[0];
            a->effectPosition.y = lbl_801FF9DC[0];
            a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E0[0];
            fn_800B10A8(actor, 7);
            a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
            fn_800B10A8(actor, 7);
            a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
            fn_800B10A8(actor, 7);
            a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
            fn_800B10A8(actor, 7);
            ++a->state;
        }
        break;
    case 6:
        angle = fn_80032E28(actor);
        a->targetAngle = angle;
        a->angle += fn_800E93E8(a->angle, angle, step * lbl_801FF9E8[0]);
        while (a->angle >= lbl_801FF9EC[0])
            a->angle -= lbl_801FF9F0[0];
        while (a->angle <= lbl_801FF9F4[0])
            a->angle += lbl_801FF9F0[0];
        fn_800E36CC(actor);
        if (a->flags174 & 0x10000) {
            fn_8002DBE0(actor, 0, 0);
            fn_800A42C4(actor, 0x80000002, 0, 0, 3);
            a->timer = lbl_801FF9BC[0];
            ++a->state;
        }
        break;
    case 7:
        fn_800E36CC(actor);
        if (a->timer > lbl_801FF9F8[0]) {
            fn_8002DBE0(actor, 2, 0);
            fn_800A42C4(actor, 0x80000003, 0, 0, 3);
            a->timer = lbl_801FF9BC[0];
            ++a->state;
        }
        break;
    case 8:
        fn_800E36CC(actor);
        if (a->timer > lbl_801FF9FC[0]) {
            if (a->action == 0x13) {
                fn_800B10A8(actor, 8);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                fn_800B10A8(actor, 9);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                fn_800B10A8(actor, 8);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                fn_800B10A8(actor, 9);
            } else {
                a->effectPosition.y = lbl_801FF9BC[0];
                fn_800B10A8(actor, 10);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                a->effectPosition.y = lbl_801FFA00[0];
                fn_800B10A8(actor, 11);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                a->effectPosition.y = lbl_801FFA04[0];
                fn_800B10A8(actor, 10);
                a->effectPosition.z += *(float *)(lbl_803381B0 + 0xc9c) * lbl_801FF9E4[0];
                a->effectPosition.y = lbl_801FF9CC[0];
                fn_800B10A8(actor, 11);
            }
            fn_80129E1C(actor, 0x3e, 0);
            a->index = 0;
            ((struct Effect *)lbl_8021E564)->a = lbl_801FF9BC[0];
            ((struct Effect *)lbl_8021E564)->b = lbl_801FF9BC[0];
            fn_800DD9A0(actor, lbl_8021E564);
            ++a->state;
        }
        break;
    case 9:
        if (++a->index > 96) {
            a->index = 0;
            fn_80129E1C(actor, 0x3e, 0);
        }
        fn_800E36CC(actor);
        if (a->timer > lbl_801FFA08[0] || !(a->flags9b4 & 4)) {
            a->flags9b4 &= ~4;
            fn_80129E1C(actor, 0x40, 0);
            fn_8002DBE0(actor, 0, 0);
            fn_800A42C4(actor, 0x80000004, 0, 0, 3);
            ++a->state;
        }
        break;
    case 10:
        fn_800E36CC(actor);
        if (a->flags174 & 0x10000) {
            fn_800B58B0();
            fn_800FE8C0(actor, 1, 15);
        }
        break;
    }
}

typedef struct ActorA9Dispatch {
    unsigned char pad000[0x8c];
    unsigned int flags;
    unsigned char pad090;
    unsigned char action;
    unsigned char pad092[0x168 - 0x92];
    unsigned int value168;
    unsigned char pad16c[0x7a8 - 0x16c];
    unsigned int flags7a8;
    unsigned char pad7ac[0x7dc - 0x7ac];
    float value7dc;
    unsigned char pad7e0[0x1041 - 0x7e0];
    unsigned char flag1041;
} ActorA9Dispatch;
extern unsigned char *lbl_803381B0;
extern void fn_800B33B8(void *);
extern void fn_800A1B68(unsigned char *);
extern void (*lbl_8021E524[])(unsigned char *);

void fn_800B44E4(unsigned char *entity)
{
    ActorA9Dispatch *actor = (ActorA9Dispatch *)entity;
    if (actor->flags & 0x10)
        actor->flags = (actor->flags | 0x9700) & ~0x10;
    if (!(actor->flags & 0x8000))
        actor->flags |= 0x8000;
    if (actor->flag1041 == 1)
        fn_800B33B8(actor);
    actor->value7dc = 0.0f;
    fn_800A1B68(entity);
    actor->flags7a8 &= ~0x100;
    actor->flags7a8 &= ~0x20;
    actor->value168 = *(unsigned int *)(*(unsigned char **)(lbl_803381B0 + 0x5ac) + 0xc);
    lbl_8021E524[actor->action](entity);
}

void fn_800B45A0(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 10, 0, 16, 0);
        fn_80129E1C(actor, 14, 1);
        actor[0x830] = 0;
        if (++*(short *)(actor + 0xfb4) > 9 &&
            (*(unsigned int *)(actor + 0x7a8) & 1)) {
            *(short *)(actor + 0xfb4) = 0;
            *(unsigned int *)(actor + 0x7a8) |= 0x30;
            fn_800FE8C0(actor, 1, 32);
            break;
        }
        ++actor[0x92];
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 15);
        }
        break;
    }
}

void fn_800B46A4(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FFA10[], lbl_801FFA14[], lbl_801FFA18[], lbl_801FFA28[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 11, 10, 16, 0);
        fn_80129E1C(actor, 15, 1);
        actor[0x830] = 0;
        if (++*(short *)(actor + 0xfb4) > 3) {
            *(short *)(actor + 0xfb4) = 0;
            *(unsigned int *)(actor + 0x7a8) |= 0x30;
            fn_800FE8C0(actor, 1, 32);
            return;
        }
        *(float *)(actor + 0x7ec) = lbl_801FFA10[0];
        *(float *)(actor + 0x7f0) = lbl_801FFA14[0];
        actor[0x7e7] = 2;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        ++actor[0x92];
        break;
    case 1:
        if (*(float *)(actor + 0x7ec) <= step + step)
            ++actor[0x92];
        fn_800E36CC(actor);
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= lbl_801FFA18[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 56, 23, 0, 20);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_800A42C4(actor, 56, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 4:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            fn_800A42C4(actor, 58, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 5:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FFA18[0]) {
            fn_800A42C4(actor, 57, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 15);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801FFA28[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_800B4980(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FFA2C[], lbl_801FFA30[], lbl_801FFA34[], lbl_801FFA40[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 11, 0, 17, 0);
        fn_80129E1C(actor, 16, 1);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x20;
        if (++*(short *)(actor + 0xfb4) > 7) {
            *(short *)(actor + 0xfb4) = 0;
            *(unsigned int *)(actor + 0x7a8) |= 0x30;
            fn_800FE8C0(actor, 1, 32);
            return;
        }
        ++actor[0x92];
    case 1:
        *(float *)(actor + 0x7ec) = step * lbl_801FFA2C[0];
        if (fn_800E36CC(actor)) {
            ++actor[0x92];
            *(float *)(actor + 0x7ec) = step * lbl_801FFA30[0];
        }
        break;
    case 2:
        if (*(float *)(actor + 0x7ec) <= lbl_801FFA34[0])
            ++actor[0x92];
        break;
    case 3:
        fn_800A42C4(actor, 56, 23, 0, 20);
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0) {
            fn_800A42C4(actor, 56, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 4:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            fn_800A42C4(actor, 58, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 5:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FFA34[0]) {
            fn_800A42C4(actor, 57, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 6:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            if (*(short *)(actor + 0xfac) <= 0)
                fn_800FE8C0(actor, 3, 0);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
    *(float *)(actor + 0x7ec) += step * lbl_801FFA40[0];
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_800B4C58(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FFA44[], lbl_801FFA48[], lbl_801FFA4C[], lbl_801FFA50[];
    extern const float lbl_801FFA54[], lbl_801FFA60[], lbl_801FFA64[], lbl_801FFA68[], lbl_801FFA6C[];
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        fn_800A42C4(actor, 0x45, 0, 4, 1);
        fn_80129E1C(actor, 14, 1);
        if (++*(short *)(actor + 0xfb4) > 4) {
            *(short *)(actor + 0xfb4) = 0;
            *(unsigned int *)(actor + 0x7a8) |= 0x30;
            fn_800FE8C0(actor, 1, 32);
            return;
        }
        if (*(float *)(actor + 0x68) >= *(float *)(actor + 0x828))
            *(float *)(actor + 0x2ec) = lbl_801FFA44[0];
        else
            *(float *)(actor + 0x2ec) = lbl_801FFA48[0];
        actor[0x7e7] = 1;
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        *(float *)(actor + 0x7ec) = lbl_801FFA4C[0];
        *(float *)(actor + 0x7f0) = lbl_801FFA48[0];
        *(float *)(actor + 0x7b4) = lbl_801FFA50[0];
        fn_80129E1C(actor, 15, 1);
        ++actor[0x92];
    case 1:
        *(float *)(actor + 0x7ec) += step * lbl_801FFA54[0];
        if (fn_800E36CC(actor))
            ++actor[0x92];
        break;
    case 2:
        fn_800A42C4(actor, 0x46, 0, 4, 1);
        ++actor[0x92];
    case 3:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4) && actor[0x7e7] == 0)
            ++actor[0x92];
        break;
    case 4:
        fn_80129D10(0, 0x4b);
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        ++actor[0x92];
    case 5:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            ++actor[0x92];
        }
        break;
    case 6:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FFA48[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            fn_80129E1C(actor, 17, 1);
            ++actor[0x92];
        }
        break;
    case 7:
        if (fn_800E36CC(actor)) {
            if (actor[0x91] == 7)
                fn_800FE8C0(actor, 1, 31);
            else
                fn_800FE8C0(actor, 1, 25);
        }
        break;
    }
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70),
        *(float *)(actor + 0x2ec), step * lbl_801FFA60[0]);
    while (*(float *)(actor + 0x70) >= lbl_801FFA44[0])
        *(float *)(actor + 0x70) -= lbl_801FFA64[0];
    while (*(float *)(actor + 0x70) <= lbl_801FFA68[0])
        *(float *)(actor + 0x70) += lbl_801FFA64[0];
    *(float *)(actor + 0x7b4) += step * lbl_801FFA6C[0];
    if (*(float *)(actor + 0x7b4) > lbl_801FFA48[0])
        *(float *)(actor + 0x7b4) = lbl_801FFA48[0];
    fn_800FE808(actor, *(float *)(actor + 0x7b4) * step, *(float *)(actor + 0x2ec));
}

void fn_800B5030(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FFA78[];
    extern const float lbl_801FFA70[], lbl_801FFA74[], lbl_801FFA7C[], lbl_801FFA80[];
    extern const float lbl_801FFA84[], lbl_801FFA88[], lbl_801FFA8C[], lbl_801FFA90[];
    extern const float lbl_801FFA94[], lbl_801FFAA0[], lbl_801FFAA4[];
    typedef struct { float x, y, z; } Vector;
    Vector position, copy;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FFA70[0];
        else
            *(float *)(actor + 0x70) = lbl_801FFA74[0];
        *(float *)(actor + 0x7ec) = lbl_801FFA78[0];
        actor[0x7e7] = 2;
        *(float *)(actor + 0x7f0) = lbl_801FFA7C[0];
        *(unsigned int *)(actor + 0x7e8) = 0x80000100;
        fn_800A42C4(actor, 0x3b, 0, 1, 0x14);
        fn_80129E1C(actor, 0x11, 1);
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        fn_800E36CC(actor);
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            actor + 0x60, actor + 0x6c, 0, &position, 0, 0);
        copy = position;
        fn_8019D768((float *)&copy, (float *)&position);
        if (lbl_801FFA84[0] - step * lbl_801FFA80[0] < position.x ||
            step * lbl_801FFA80[0] > position.x)
            ++actor[0x92];
        break;
    case 2:
        *(float *)(actor + 0x7f0) = lbl_801FFA70[0];
        *(float *)(actor + 0x7ec) = step * lbl_801FFA88[0];
        fn_80005378(2, 12, lbl_801FFA8C[0]);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_8019BF80(12);
        ++actor[0x92];
        break;
    case 3:
        *(float *)(actor + 0x7ec) = lbl_801FFA90[0];
        *(float *)(actor + 0x7f0) = lbl_801FFA94[0];
        ++actor[0x92];
        break;
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
            ++actor[0x92];
        break;
    case 5:
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        ++actor[0x92];
    case 6:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            ++actor[0x92];
        }
        break;
    case 7:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FFA70[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 8);
            ++actor[0x92];
        }
        break;
    case 8:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
    *(float *)(actor + 0x7ec) += step *
        (*(float *)(actor + 0x7ec) > lbl_801FFA70[0] ? lbl_801FFAA0[0] : lbl_801FFAA4[0]);
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

void fn_800B53D0(unsigned char *actor)
{
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_8019D768(float *, float *);
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    extern int fn_8019D630(void);
    extern float fn_800E9F74(float, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern const float lbl_801FFAA8[], lbl_801FFAAC[], lbl_801FFAB0[], lbl_801FFAB4[];
    extern const float lbl_801FFAB8[], lbl_801FFABC[], lbl_801FFAC0[], lbl_801FFAC4[];
    extern const float lbl_801FFAC8[], lbl_801FFAD8[], lbl_801FFADC[];
    typedef struct { float x, y, z; } Vector;
    Vector position, copy;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        *(unsigned int *)(actor + 0x8c) &= ~0x8000;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        actor[0x830] = 0;
        if (*(float *)(actor + 0x828) > *(float *)(actor + 0x68))
            *(float *)(actor + 0x70) = lbl_801FFAA8[0];
        else
            *(float *)(actor + 0x70) = lbl_801FFAAC[0];
        *(float *)(actor + 0x7f0) = lbl_801FFAB0[0];
        fn_800A42C4(actor, 0x3b, 0, 1, 0x14);
        fn_80129E1C(actor, 0x10, 1);
        ++actor[0x92];
    case 1:
        fn_800E36CC(actor);
        fn_800E36CC(actor);
        *(float *)(actor + 0x7f0) = lbl_801FFAB0[0];
        fn_800067D0(*(signed char *)(actor + 0x794), *(unsigned int *)(actor + 0x8c) & 0x80000,
            actor + 0x60, actor + 0x6c, 0, &position, 0, 0);
        copy = position;
        fn_8019D768((float *)&copy, (float *)&position);
        if (lbl_801FFAB8[0] - step * lbl_801FFAB4[0] < position.x ||
            step * lbl_801FFAB4[0] > position.x)
            ++actor[0x92];
        break;
    case 2:
        *(float *)(actor + 0x7f0) = lbl_801FFAA8[0];
        *(float *)(actor + 0x7ec) = step * lbl_801FFABC[0];
        fn_80005378(2, 12, lbl_801FFAC0[0]);
        *(unsigned int *)(actor + 0x8c) |= 0x8000;
        actor[0x830] = 0;
        *(unsigned int *)(actor + 0x7a8) &= ~0x10;
        fn_8019BF80(12);
        ++actor[0x92];
        break;
    case 3:
        *(float *)(actor + 0x7ec) = lbl_801FFAC4[0];
        *(float *)(actor + 0x7f0) = lbl_801FFAC8[0];
        ++actor[0x92];
        break;
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2d4))
            ++actor[0x92];
        break;
    case 5:
        fn_800A42C4(actor, 0x38, 0, 4, 1);
        ++actor[0x92];
    case 6:
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0xac) = (float)(fn_8019D630() & 7);
            ++actor[0x92];
        }
        break;
    case 7:
        fn_800E36CC(actor);
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= lbl_801FFAA8[0]) {
            fn_800A42C4(actor, 0x39, 0, 0, 0x14);
            ++actor[0x92];
        }
        break;
    case 8:
        if (fn_800E36CC(actor))
            fn_800FE8C0(actor, 1, 0);
        break;
    }
    *(float *)(actor + 0x7ec) += step *
        (*(float *)(actor + 0x7ec) > lbl_801FFAA8[0] ? lbl_801FFAD8[0] : lbl_801FFADC[0]);
    fn_800FE808(actor, *(float *)(actor + 0x7f0) * step, *(float *)(actor + 0x70));
}

extern int fn_800E36CC(unsigned char *entity);

void fn_800B575C(unsigned char *actor)
{
    *(unsigned short *)(actor + 0x9d2) = 1;
    fn_800E36CC(actor);
}

void fn_800B5784(unsigned char *actor)
{
    extern void fn_8019C7CC(void *);
    extern float fn_800E9F74(float, int);
    float step = *(float *)(lbl_803381B0 + 0x52484);

    switch (actor[0x92]) {
    case 0:
        *(float *)(actor + 0x7dc) = 0.0f;
        *(unsigned int *)(actor + 0x8c) &= 0xffff6ffb;
        fn_800A1B68(actor);
        *(float *)(actor + 0xac) = 0.0f;
        *(unsigned int *)(actor + 0x7a8) |= 0x10;
        fn_8019C7CC(*(void **)(actor + 0x1078));
        fn_8019C7CC(*(void **)(actor + 0x1074));
        ++actor[0x92];
    case 1: case 2: case 3: case 4: case 5:
    case 6: case 7: case 8: case 9: case 10:
        *(float *)(actor + 0xac) = fn_800E9F74(*(float *)(actor + 0xac) - step, 2);
        if (*(float *)(actor + 0xac) <= 0.0f) {
            *(float *)(actor + 0xac) = 10.0f;
            ++actor[0x92];
        }
        break;
    case 11:
        *(unsigned int *)(actor + 0x8c) &= 0xffff6fff;
        *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        break;
    }
}

void fn_800B58AC(void *actor) {
}

void fn_800B58B0(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xc78);

    while (actor != 0) {
        if (actor[0x94] == 0xa2 && (*(unsigned int *)(actor + 0x8c) & 1)) {
            *(unsigned int *)(actor + 0x7a8) |= 0x80000000;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
}

void fn_800B58F4(unsigned char *actor)
{
    extern void *memset_like();
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_801A8D30(void *, float);
    extern float lbl_801FFAEC[];
    unsigned char *child;

    memset_like(actor + 0x17c, 0, 8);
    *(unsigned int *)(actor + 0x17c) |= 0xffc90000;
    child = fn_800F47C8(-1, 7, 0x49, 0, 0.0f, 255,
                          0.0f, 0.0f, 0.0f, 0x202, 0);
    if (child != 0) {
        fn_800EA618(child + 0x250, actor, 2);
        *(void **)(actor + 0x1074) = child;
    }
    child = fn_800F47C8(-1, 7, 0x4a, 0, 0.0f, 255,
                          0.0f, 0.0f, 0.0f, 0x202, 0);
    if (child != 0) {
        fn_800EA618(child + 0x250, actor, 1);
        *(void **)(actor + 0x1078) = child;
    }
    fn_800A42C4(actor, 0, 0, 0x80000001, 0);
    fn_801A8D30(actor, lbl_801FFAEC[0]);
}

void *fn_800B5A04(unsigned char *actor, int mode)
{
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float lbl_801FFAF0[], lbl_801FFAF4[], lbl_801FFAF8[];
    extern float lbl_801FFAFC[], lbl_801FFB00[], lbl_801FFB04[];
    extern float lbl_8021E544[];
    unsigned char *child = 0;
    float pos[3];

    switch (mode) {
    case 0:
        pos[0] = lbl_801FFAF0[0];
        pos[1] = lbl_801FFAF4[0];
        pos[2] = lbl_801FFAF8[0];
        child = fn_8009F4E8(-1, 0x16b707, 0xa0, 0, lbl_801FFAF0[0], 255,
                            pos[0], pos[1], pos[2], 0x202, actor[0x831], actor[0x794]);
        break;
    case 1:
        pos[0] = lbl_801FFAF0[0];
        pos[1] = lbl_801FFAFC[0];
        pos[2] = lbl_801FFB00[0];
        child = fn_8009F4E8(-1, 0x16b707, 0xa0, 0, lbl_801FFAF0[0], 255,
                            pos[0], pos[1], pos[2], 0x202, actor[0x831], actor[0x794]);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        pos[0] = lbl_801FFAF0[0];
        pos[1] = lbl_801FFB04[0];
        pos[2] = lbl_801FFAF0[0];
        child = fn_8009F4E8(-1, 0x16b707, 0xa1, 0, lbl_801FFAF0[0], 255,
                            pos[0], pos[1], pos[2], 0x202, actor[0x831], actor[0x794]);
        if (child) {
            fn_800EA618(child + 0x250, actor, 1);
            *(float *)(child + 0x6c) = lbl_8021E544[mode - 2];
        }
        break;
    }
    if (child) {
        fn_800EA618(child + 0x250, actor, -1);
        *(void **)(child + 0x106c) = actor;
        *(void **)(actor + 0x106c) = child;
    }
    return child;
}

int fn_800B5B84(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *other = *(unsigned char **)(lbl_803381B0 + 0xc78);
    int kind = *(int *)(actor + 0x90) & 0xffff0000;

    if (kind == 0x01040000 || kind == 0x01090000) {
        return 1;
    }
    while (other != 0) {
        if (other[0x94] == 0xa0 &&
            (unsigned int)(other[0x95] - 4) <= 3 &&
            (*(unsigned int *)(other + 0x8c) & 1)) {
            return 1;
        }
        other = *(unsigned char **)(other + 0x784);
    }
    return 0;
}
