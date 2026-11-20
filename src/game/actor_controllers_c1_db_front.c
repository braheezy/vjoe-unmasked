#include "include_asm.h"

void fn_800BAE20(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338178;
    extern void (*lbl_8021EF7C[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *bytes = actor;
    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338178 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0) {
        bytes[0x15B] = 0;
    }
    if (bytes[0x15B] == 0) {
        lbl_8021EF7C[bytes[0x90]](actor);
    } else if (bytes[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(bytes + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800BAED4(void *actor)
{
    unsigned int flags;
    extern void fn_800A3E34(void *, int, int, int, int, int);
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    flags = *(unsigned int *)((unsigned char *)actor + 0x8C);
    flags &= ~0x700u;
    flags &= ~0x3000u;
    flags |= 0x10000u;
    flags &= ~0x4u;
    ++((unsigned char *)actor)[0x90];
    *(float *)((unsigned char *)actor + 0x7B4) = 128.0f;
    *(unsigned int *)((unsigned char *)actor + 0x8C) = flags;
}

void fn_800BAF44(void *actor)
{
    struct StageFlowTriggerVector { float x, y, z; };
    struct Player { unsigned char pad[0x184]; struct StageFlowTriggerVector position; };
    extern const struct StageFlowTriggerVector lbl_801FFF64[];
    extern unsigned char lbl_802C6280[];
    extern float lbl_80338178;
    extern void fn_801C85D8(float *, char, float);
    extern void fn_801C8A50(float *, float *, float *);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800DFE40(void *, float *, float *, unsigned int);
    extern void fn_80193028(struct StageFlowTriggerVector *, struct StageFlowTriggerVector *, struct StageFlowTriggerVector *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern unsigned int fn_8019D630(void);
    extern int fn_80129E1C(void *, int, int);
    extern int fn_8012A094(int, short);
    unsigned char *a = actor;
    float matrix[12];
    struct StageFlowTriggerVector movement;
    struct StageFlowTriggerVector extent = lbl_801FFF64[0];
    /* Keep the sound handle separate from the state-reset zero temporary. */
    register int sound asm("r27") = 0;
    int kind = 0x126;
    unsigned char *effect;

    switch (a[0x91]) {
    case 0:
        *(float *)(a + 0xA4) += lbl_80338178;
        *(float *)(a + 0xAC) = 0.3f;
        if (*(float *)(a + 0xA4) >= 120.0f) {
            ++a[0x91];
            *(float *)(a + 0xA4) = 0.0f;
        }
        break;
    case 1:
        *(float *)(a + 0xAC) += lbl_80338178 * 0.02f;
        if (*(float *)(a + 0xAC) >= 1.0f) {
            ++a[0x91];
            *(float *)(a + 0xAC) = 1.0f;
        }
        break;
    case 2:
        *(float *)(a + 0xA4) += lbl_80338178;
        *(float *)(a + 0xAC) = 1.0f;
        if (*(float *)(a + 0xA4) >= 120.0f) {
            ++a[0x91];
            *(float *)(a + 0xA4) = 0.0f;
        }
        break;
    case 3:
        *(float *)(a + 0xAC) -= lbl_80338178 * 0.02f;
        if (*(float *)(a + 0xAC) <= 0.3f) {
            a[0x91] = 0;
            *(float *)(a + 0xAC) = 0.3f;
        }
        break;
    }
    if (a[0x95] == 0) {
        if (*(float *)(a + 0xAC) >= 0.9f) {
            movement.x = 0.0f;
            movement.y = 0.0f;
            movement.z = 500.0f;
            fn_801C85D8(matrix, 'y', *(float *)(a + 0x1AC));
            fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
            fn_801C8C60((float *)(a + 0x19C), (float *)&movement, (float *)&movement);
            fn_800DFE40(actor, (float *)(a + 0x19C), (float *)&movement, 0x2000000);
        }
    } else if (a[0x95] == 1) {
        struct StageFlowTriggerVector position, center, area;
        a[0x91] = 0;
        *(float *)(a + 0xAC) = 1.0f;
        *(float *)(a + 0xA4) = 0.0f;
        position = ((struct Player *)lbl_802C6280)->position;
        center = *(struct StageFlowTriggerVector *)(a + 0x60);
        area = extent;
        fn_80193028(&position, &center, &area, 0);
    }
    if (*(float *)(a + 0xAC) > 0.0f) {
        *(float *)(a + 0xB0) += lbl_80338178;
        if (*(float *)(a + 0xB0) >= 4.0f) {
            *(float *)(a + 0xB0) = 0.0f;
            if (a[0x95] == 0) kind = 0x126;
            if (a[0x95] == 1) kind = 0x3D0;
            effect = fn_800C513C(kind, 0, (float *)(a + 0x19C));
            if (effect) {
                if (a[0x95] == 0)
                    fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 5, *(float *)(a + 0xAC) * 4.0f, *(float *)(a + 0xAC) * 0.02f, 0.0f);
                if (a[0x95] == 1)
                    fn_800C52FC(effect, 0x8000, 0xFD, 8, 1.0f, 5, *(float *)(a + 0xAC) * 3.0f, *(float *)(a + 0xAC) * 0.02f, 0.0f);
                if (a[0x95] == 1) {
                    *(unsigned int *)(effect + 0x10C) = 0x1040400;
                    *(float *)(effect + 0xB4) = *(float *)(a + 0x7B4);
                    *(float *)(effect + 0xC4) = 0.98f;
                    *(unsigned int *)(effect + 0xD0) |= 0x100000;
                    if (fn_8019D630() & 1) *(unsigned int *)(effect + 0xD0) |= 4;
                    if (fn_8019D630() & 1) *(unsigned int *)(effect + 0xD0) |= 2;
                    movement.x = *(float *)(a + 0xAC) * 0.0f;
                    movement.y = *(float *)(a + 0xAC) * 0.0f;
                    movement.z = *(float *)(a + 0xAC) * 20.0f;
                    fn_801C85D8(matrix, 'y', *(float *)(a + 0x1AC));
                    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
                    *(struct StageFlowTriggerVector *)(effect + 0x58) = movement;
                    movement.x = *(float *)(a + 0xAC) * 0.0f;
                    movement.y = *(float *)(a + 0xAC) * 0.5f;
                    movement.z = *(float *)(a + 0xAC) * 0.0f;
                    *(struct StageFlowTriggerVector *)(effect + 0x64) = movement;
                } else {
                    movement.x = *(float *)(a + 0xAC) * 0.0f;
                    movement.y = *(float *)(a + 0xAC) * 0.0f;
                    movement.z = *(float *)(a + 0xAC) * 25.0f;
                    fn_801C85D8(matrix, 'y', *(float *)(a + 0x1AC));
                    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
                    *(struct StageFlowTriggerVector *)(effect + 0x58) = movement;
                    movement.x = *(float *)(a + 0xAC) * 0.0f;
                    movement.y = *(float *)(a + 0xAC) * 0.5f;
                    movement.z = *(float *)(a + 0xAC) * 0.0f;
                    *(struct StageFlowTriggerVector *)(effect + 0x64) = movement;
                }
            }
            if (--*(short *)(a + 0xA2) <= 0) {
                *(short *)(a + 0xA2) = 3;
                if (a[0x95] == 0) sound = fn_80129E1C(actor, 0, 0);
                if (a[0x95] == 1) sound = fn_80129E1C(actor, 1, 0);
                fn_8012A094(sound, (short)(*(float *)(a + 0xAC) * 120.0f));
            }
        }
    }
}

void fn_800BB504(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BB54C(void *actor)
{
}

void fn_800BB550(void *actor)
{
}

void fn_800BB554(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_8033817C;
    extern void (*lbl_8021EFD0[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern int fn_800A3EB0(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned char *context = lbl_803381B0;
    unsigned short active = *(unsigned short *)(context + 0x52430);

    lbl_8033817C = *(float *)(context + 0x52484);
    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0)
        lbl_8021EFD0[a[0x90]](actor);
    else if (a[0x15B] == 2)
        fn_800A28EC(actor, 0);
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800BB608(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    ++((unsigned char *)actor)[0x90];
}

void fn_800BB654(void *actor)
{
    struct Vec3 { float x, y, z; };
    struct Descriptor { unsigned int head; struct Vec3 position; unsigned int extra[3]; float scale; unsigned int tail[6]; };
    struct Links { unsigned char pad[0xFB8]; unsigned char *slots[15]; };
    extern const struct Descriptor lbl_8021EF98;
    extern float lbl_8033817C;
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_8012A688(int *, int, void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    struct Vec3 position = *(struct Vec3 *)(a + 0x60);
    unsigned char *child;
    short i;

    switch (a[0x92]) {
    case 0:
        fn_80129E1C(actor, 0, 0);
        child = fn_800C513C(0x245, 1, (float *)&position);
        if (child) {
            *(unsigned int *)(child + 0xD0) |= 0x2000;
            *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.2f;
        }
        child = fn_800C513C(0x247, 1, (float *)&position);
        if (child) {
            *(unsigned int *)(child + 0xD0) |= 0x2000;
            *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.3f;
        }
        *(unsigned char **)(a + 0xFE0) = child;
        *(float *)(a + 0xA4) = 0.0f;
        *(float *)(a + 0xA8) = 0.0f;
        ++a[0x92];
        break;
    case 1:
        *(float *)(a + 0xA8) += lbl_8033817C;
        if (*(float *)(a + 0xA8) >= *(float *)(a + 0xB0) * 9.0f) {
            child = fn_800C513C(0x8246, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2004;
                *(float *)(child + 0x40) += *(float *)(a + 0xB0) * 120.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.2f;
            }
            child = fn_800C513C(0x8246, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2000;
                *(float *)(child + 0x40) -= *(float *)(a + 0xB0) * 120.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.2f;
            }
            *(float *)(a + 0xA8) = 0.0f;
            ++a[0x92];
        }
        break;
    case 2:
        *(float *)(a + 0xA8) += lbl_8033817C;
        if (*(float *)(a + 0xA8) >= *(float *)(a + 0xB0) * 6.0f) {
            fn_80129E1C(actor, 1, 0);
            child = fn_800C513C(0x247, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2004;
                *(float *)(child + 0x40) += *(float *)(a + 0xB0) * 60.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.0f;
            }
            *(unsigned char **)(a + 0xFEC) = child;
            child = fn_800C513C(0x247, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2000;
                *(float *)(child + 0x40) -= *(float *)(a + 0xB0) * 60.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.0f;
            }
            *(unsigned char **)(a + 0xFF0) = child;
            *(float *)(a + 0xA8) = 0.0f;
            ++a[0x92];
        }
        break;
    case 3:
        *(float *)(a + 0xA8) += lbl_8033817C;
        if (*(float *)(a + 0xA8) >= *(float *)(a + 0xB0) * 6.0f) {
            fn_80129E1C(actor, 2, 0);
            child = fn_800C513C(0x247, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2004;
                *(float *)(child + 0x40) += *(float *)(a + 0xB0) * 120.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.3f;
            }
            *(unsigned char **)(a + 0xFE4) = child;
            child = fn_800C513C(0x247, 1, (float *)&position);
            if (child) {
                *(unsigned int *)(child + 0xD0) |= 0x2000;
                *(float *)(child + 0x40) -= *(float *)(a + 0xB0) * 120.0f;
                *(float *)(child + 0x98) = *(float *)(a + 0xB0) * 2.3f;
            }
            *(unsigned char **)(a + 0xFE8) = child;
            *(float *)(a + 0xA8) = 0.0f;
            ++a[0x92];
        }
        break;
    case 4:
        fn_8012A688((int *)(a + 0xB34), 3, actor, 0, 0);
        break;
    }
    *(float *)(a + 0xA4) += lbl_8033817C;
    if (*(float *)(a + 0xA4) >= *(float *)(a + 0xB0) * 120.0f) {
        fn_80129E1C(actor, 4, 0);
        fn_800FE8C0(actor, 3, 0);
    }
    for (i = 0; i <= 4; ++i) {
        child = ((struct Links *)actor)->slots[i + 10];
        if (child) {
            struct Descriptor descriptor = lbl_8021EF98;
            descriptor.position = *(struct Vec3 *)(child + 0x40);
            descriptor.scale = *(float *)(a + 0xB0) * 20.0f;
            fn_800DD9A0(actor, &descriptor);
        }
    }
}

void fn_800BBB8C(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BBBD4(void *actor)
{
    struct Child {
        unsigned char pad0[0x9C];
        float value9c;
        unsigned char padA0[4];
        unsigned char stateA4;
        unsigned char padA5[0x1F];
        float valueC4;
        unsigned char padC8[8];
        unsigned int flagsD0;
        short valueD4;
        unsigned char padD6[0x36];
        unsigned int flags10c;
    };
    struct Parent { unsigned char pad[0xFE0]; struct Child *children[5]; };
    struct Parent *parent = actor;
    extern int fn_80129E1C(void *, int, int);
    unsigned char *a = actor;
    int i;
    for (i = 0; i < 5; ++i) {
        struct Child *child = parent->children[i];
        if (child) {
            child->valueC4 = 0.9f;
            child->flagsD0 &= ~0x2000u;
            child->flags10c = 0x01040100u;
            child->valueD4 = 0;
            child->value9c = 0.02f;
            child->stateA4 = 2;
        }
        parent->children[i] = 0;
    }
    fn_80129E1C(actor, 5, 0);
    *(unsigned int *)(a + 0x8C) &= ~0x9000u;
    *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
}

void fn_800BBC94(void *actor) {
}

void fn_800BBC98(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float lbl_80338180;
    extern void (*lbl_8021EFEC[])(void *);
    extern void fn_800A28EC(void *, int);
    extern int fn_800A3EB0(void *);
    extern void fn_800A402C(void *);
    extern void fn_800DD4C4(void *);

    unsigned short suspended = *(unsigned short *)(lbl_803381B0 + 0x52430);

    lbl_80338180 = *(float *)(lbl_803381B0 + 0x52484);
    if (suspended == 0) {
        ((unsigned char *)actor)[0x15B] = 0;
    }
    if (((unsigned char *)actor)[0x15B] == 0) {
        lbl_8021EFEC[((unsigned char *)actor)[0x90]](actor);
    } else if (((unsigned char *)actor)[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_800BBD4C(void *actor)
{
    extern void fn_800A3E34(void *, int, int, int, int, int);

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x10100000u;
    ++((unsigned char *)actor)[0x90];
}

void fn_800BBDA4(void *actor)
{
}

void fn_800BBDA8(void *actor)
{
    extern unsigned char fn_800A3F44(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BBDF0(void *actor)
{
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800BBE00(void *actor)
{
}

void fn_800BBE04(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021F008[])(void *);

    *(float *)((unsigned char *)actor + 0x100) =
        *(float *)(lbl_803381B0 + 0x52478);
    lbl_8021F008[((unsigned char *)actor)[0x90]](actor);
}

void fn_800BBE50(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    *(unsigned int *)((unsigned char *)actor + 0x8C) &= ~0x700u;
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x20u;
    *(unsigned short *)((unsigned char *)actor + 0xFAC) = 1;
    *(unsigned int *)((unsigned char *)actor + 0x2C4) |= 0x40000u;
    if (((unsigned char *)actor)[0x95] == 0) {
        fn_800FE8C0(actor, 1, 0);
    } else {
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_800BBEC0(void *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);

    switch (((unsigned char *)actor)[0x92]) {
    case 0:
        fn_800E348C(actor, 1, 0, 0, 0);
        ++((unsigned char *)actor)[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)((unsigned char *)actor + 0x174) & 0x10000u) {
            ((unsigned char *)actor)[0x91] = 2;
            ((unsigned char *)actor)[0x92] = 0;
        }
        break;
    }
}

void fn_800BBF48(void *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);

    switch (((unsigned char *)actor)[0x92]) {
    case 0:
        fn_800E348C(actor, 0, 0, 0, 0);
        ++((unsigned char *)actor)[0x92];
    case 1:
        fn_800E36CC(actor);
        if (*(unsigned int *)((unsigned char *)actor + 0x174) & 0x10000u) {
            ++((unsigned char *)actor)[0x92];
        }
        break;
    case 2:
        break;
    }
}

void fn_800BBFC8(void *actor)
{
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E36CC(unsigned char *);

    if (((unsigned char *)actor)[0x92] == 0) {
        fn_800E348C(actor, 0, 0, 0, 0);
        fn_800E36CC(actor);
        ++((unsigned char *)actor)[0x92];
    }
}

void fn_800BC024(void *actor)
{
    extern void (*lbl_8021F010[])(void *actor);
    lbl_8021F010[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BC05C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021F01C[])(void *);
    extern unsigned char lbl_8021F040[];
    extern const float lbl_801FFFD0[], lbl_801FFFD4[], lbl_801FFFD8[], lbl_801FFFDC[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    unsigned short active = *(unsigned short *)(lbl_803381B0 + 0x52430);
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    if (active == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u)) {
            *(float *)(a + 0x7EC) -= delta * lbl_801FFFD0[0];
            if (*(float *)(a + 0x7EC) < lbl_801FFFD4[0])
                *(float *)(a + 0x7EC) = lbl_801FFFD4[0];
            *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * delta;
        }
        {
            float floor = *(float *)(a + 0x2D4) + lbl_801FFFD8[0];
            if (*(float *)(a + 0x64) < floor) {
                *(float *)(a + 0x260) = floor;
                *(float *)(a + 0x64) = floor;
                *(unsigned int *)(a + 0x7E8) = 0;
                *(float *)(a + 0x7EC) = lbl_801FFFDC[0];
                *(float *)(a + 0x7F0) = lbl_801FFFDC[0];
                a[0x7E7] = 0;
            }
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_8021F01C[a[0x90]](actor);
        else
            a[0x830] = 0;
        if (*(unsigned int *)(a + 0x7A8) & 1)
            *(float *)(a + 0x60) = lbl_801FFFDC[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (!(*(unsigned int *)(a + 0x7A8) & 0x10u))
        fn_800DD9A0(actor, lbl_8021F040);
    if (*(int *)(a + 0x7A8) < 0)
        fn_800A402C(actor);
    else
        fn_800DD4C4(actor);
}

void fn_800BC1E0(void *actor)
{
    extern void fn_800A270C(void *, int);
    extern void fn_800FE8C0(void *, int, int);

    if (*(short *)((unsigned char *)actor + 0x6EA) != 0) {
        fn_800A270C(actor, 100);
        if (*(short *)((unsigned char *)actor + 0xFAC) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_800BC238(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_801A8D30(void *, float);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021F078[];
    extern unsigned char lbl_8021F0B0[];

    *(unsigned int *)((unsigned char *)actor + 0x8C) &= ~0x700u;
    *(unsigned int *)((unsigned char *)actor + 0x8C) |= 0x100000u;
    *(float *)((unsigned char *)actor + 0x2E8) = 10000.0f;
    *(short *)((unsigned char *)actor + 0xFAC) = 4000;
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x100u;
    fn_800DD9A0(actor, lbl_8021F078);
    fn_800DD9A0(actor, lbl_8021F0B0);
    fn_801A8D30(actor, 1.0f);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BC2CC(void *actor)
{
    extern void (*lbl_8021F038[])(void *actor);
    lbl_8021F038[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BC304(void *actor)
{
    struct Descriptor {
        unsigned int words[2];
        float x, y;
        unsigned int more[3];
        float sx, sy, sz;
        unsigned int tail[4];
    };
    extern struct Descriptor lbl_8021F0E8;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FFFE8[], lbl_801FFFEC[], lbl_801FFFF0[];
    extern const float lbl_801FFFF4[], lbl_801FFFF8[], lbl_801FFFFC[];
    extern const float lbl_80200000[], lbl_80200004[], lbl_80200008[];
    extern const float lbl_8020000C[], lbl_80200010[], lbl_80200014[];
    extern const float lbl_80200018[], lbl_8020001C[], lbl_80200020[];
    extern void fn_800BCC98(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        ++a[0x92];
        *(float *)(a + 0xA4) = lbl_801FFFE8[0];
        a[0x93] = 0;
    case 1:
        if (++a[0x93] > 3)
            a[0x93] = 0;
        else if (a[0x93] > 1) {
            *(unsigned int *)(a + 0x17C) |= 0x40000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x20000000u;
        } else {
            *(unsigned int *)(a + 0x17C) &= ~0x40000000u;
            *(unsigned int *)(a + 0x17C) |= 0x20000000u;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x20000000u) {
            *(float *)(a + 0x7C4) = lbl_801FFFE8[0];
            *(float *)(a + 0x7C8) = lbl_801FFFEC[0];
            *(float *)(a + 0x7CC) = lbl_801FFFF0[0];
        }
        *(float *)(a + 0x7C4) -= delta;
        if (*(float *)(a + 0x7C4) <= lbl_801FFFE8[0]) {
            fn_800BCC98(actor);
            fn_800BCC98(actor);
            *(float *)(a + 0x7C4) = lbl_801FFFF4[0];
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) &&
            lbl_803381B0[0x52453]) {
            struct Descriptor descriptor;
            *(float *)(a + 0x7C8) -= delta;
            if (*(float *)(a + 0x7C8) <= lbl_801FFFE8[0]) {
                fn_800BCC98(actor);
                fn_800BCC98(actor);
                fn_800BCC98(actor);
                fn_800BCC98(actor);
                *(float *)(a + 0x7C8) = lbl_801FFFF8[0];
            }
            *(float *)(a + 0x7CC) -= delta;
            if (*(float *)(a + 0x7CC) <= lbl_801FFFE8[0]) {
                fn_800BCC98(actor);
                fn_800BCC98(actor);
                fn_800BCC98(actor);
                *(float *)(a + 0x7CC) = lbl_801FFFFC[0];
            }
            descriptor = lbl_8021F0E8;
            if (*(unsigned int *)(a + 0x174) & 0x80u) {
                descriptor.x = lbl_80200000[0];
                descriptor.sx *= lbl_80200004[0];
                descriptor.sy *= lbl_80200004[0];
                descriptor.sz *= lbl_80200004[0];
            } else {
                descriptor.x = lbl_80200008[0];
                descriptor.sx *= lbl_8020000C[0];
                descriptor.sy *= lbl_8020000C[0];
                descriptor.sz *= lbl_8020000C[0];
            }
            fn_800DD9A0(actor, &descriptor);
            descriptor = lbl_8021F0E8;
            if (*(unsigned int *)(a + 0x174) & 0x80u) {
                descriptor.x = lbl_80200008[0];
                descriptor.y = lbl_80200000[0];
                descriptor.sx *= lbl_80200010[0];
                descriptor.sy *= lbl_80200010[0];
                descriptor.sz *= lbl_80200010[0];
            } else {
                descriptor.x = lbl_80200014[0];
                descriptor.y = lbl_80200008[0];
            }
            fn_800DD9A0(actor, &descriptor);
            descriptor = lbl_8021F0E8;
            if (*(unsigned int *)(a + 0x174) & 0x80u) {
                descriptor.x = lbl_80200008[0];
                descriptor.y = lbl_80200018[0];
                descriptor.sx *= lbl_80200010[0];
                descriptor.sy *= lbl_80200010[0];
                descriptor.sz *= lbl_80200010[0];
            } else {
                descriptor.x = lbl_80200014[0];
                descriptor.y = lbl_8020001C[0];
            }
            fn_800DD9A0(actor, &descriptor);
        }
        *(float *)(a + 0xA4) += delta;
        if (*(float *)(a + 0xA4) >= lbl_80200020[0])
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_800BC790(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    switch (((unsigned char *)actor)[0x92]) {
    case 0:
        *(float *)((unsigned char *)actor + 0x7EC) = -60.0f;
        ((unsigned char *)actor)[0x796] = 0;
        *(float *)((unsigned char *)actor + 0xA4) = 0.0f;
        ++((unsigned char *)actor)[0x92];
    case 1:
        if (*(float *)((unsigned char *)actor + 0x64) <=
            *(float *)((unsigned char *)actor + 0x2D4) + 50.0f) {
            *(unsigned int *)((unsigned char *)actor + 0x7A8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_800BC82C(void *actor)
{
    extern void fn_800BC84C(void *actor);
    fn_800BC84C(actor);
}

void fn_800BC84C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E93E8(float, float, float);
    extern void *fn_8019D610(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_80200030[], lbl_80200034[], lbl_80200038[], lbl_8020003C[];
    extern const float lbl_80200040[], lbl_80200044[], lbl_80200048[], lbl_8020004C[];
    unsigned char *a = actor;

    *(float *)(a + 0x70) += fn_800E93E8(*(float *)(a + 0x70),
        *(float *)(a + 0x2EC), *(float *)(lbl_803381B0 + 0x52484) * lbl_80200030[0]);
    while (*(float *)(a + 0x70) >= lbl_80200034[0])
        *(float *)(a + 0x70) -= lbl_80200038[0];
    while (*(float *)(a + 0x70) <= lbl_8020003C[0])
        *(float *)(a + 0x70) += lbl_80200038[0];
    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x7A8) |= 0x10u;
        a[0x830] = 0;
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_80200040[0] && a[0x7E7] == 0) {
            unsigned char *node = fn_8019D610(*(void **)(a + 0x84), 0);
            *(float *)(node + 0x64) = lbl_80200044[0];
            a[0x7E7] = 0;
            *(float *)(a + 0x7EC) = lbl_80200048[0];
            *(float *)(a + 0x7F0) = lbl_80200044[0];
            *(unsigned int *)(a + 0x7E8) = 0x80000100u;
            *(unsigned int *)(a + 0x7A8) &= ~0x10u;
            ++a[0x92];
        }
        break;
    case 1:
    case 2:
    case 3:
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_80200040[0] && a[0x7E7] == 0) {
            if (++a[0x92] > 3) {
                *(float *)(a + 0x7EC) = lbl_80200044[0];
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float *)(a + 0x7EC) *= lbl_8020004C[0];
            }
        }
        break;
    }
}

void fn_800BCA34(void *actor)
{
    struct DescriptorBCA34 {
        unsigned int words[7];
        float value;
        unsigned int tail[6];
    };
    extern const struct DescriptorBCA34 lbl_80200050;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80200088[], lbl_8020008C[], lbl_80200090[];
    extern void fn_8019CAC0(void *);
    extern void *fn_800A1FE0(void *, void *);
    extern void *fn_800A2080(void *, void *);
    extern int fn_800A1DF8(void *, void *, int);
    extern int fn_80129D10(int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *a = actor;
    struct DescriptorBCA34 descriptor = lbl_80200050;
    unsigned char *target = lbl_802C6280;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    void *operation;

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x7A8) |= 0x10u;
        *(unsigned int *)(a + 0x8C) &= ~0x9004u;
        if (*(void **)(a + 0xFE0)) {
            fn_8019CAC0(*(void **)(a + 0xFE0));
            *(void **)(a + 0xFE0) = 0;
        }
        if (a[0x91]) {
            operation = fn_800A1FE0(actor, 0);
            fn_80129D10(0, 0xB3);
        } else {
            operation = fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
        }
        if (!operation)
            *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
        *(void **)(a + 0xFE4) = operation;
        *(float *)(a + 0xA4) = lbl_80200088[0];
        a[0x796] = 0;
        ++a[0x92];
        break;
    case 1:
        if (a[0x91]) {
            if (fn_800A1DF8(actor, *(void **)(a + 0xFE4), 1)) {
                *(void **)(a + 0xFE4) = 0;
                *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
            }
        } else {
            *(float *)(a + 0xA4) += delta;
            if (*(float *)(a + 0xA4) < lbl_8020008C[0]) {
                if (a[0x796] == 0) {
                    descriptor.value = lbl_80200090[0];
                    fn_800DD9A0(actor, &descriptor);
                    fn_800FE970(target, actor, 0, 0, descriptor.value, 0x22800, 10);
                }
            } else {
                *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
            }
        }
        break;
    }
}

void fn_800BCC44(void *actor) {
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_800BCC6C(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_800BCC94(void *actor) {
}

void fn_800BCC98(void *actor)
{
    struct Vec { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned int fn_8019D630(void);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern float fn_800E9124(float *, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern const float lbl_80200094[], lbl_80200098[], lbl_8020009C[], lbl_802000A0[];
    extern const float lbl_802000B0[], lbl_802000B4[], lbl_802000B8[], lbl_802000BC[];
    extern const float lbl_802000C0[], lbl_802000C4[], lbl_802000C8[];
    struct Vec source;
    struct Vec target;
    float matrix[12];
    struct Vec movement;
    struct Vec rotation;
    struct Vec rotationCopy;
    unsigned char *a = actor;
    unsigned char *effect;

    movement.x = lbl_80200094[0];
    movement.y = lbl_80200094[0];
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) && lbl_803381B0[0x52453]) {
        if (*(unsigned int *)(a + 0x174) & 0x80u)
            movement.z = lbl_80200098[0];
        else
            movement.z = lbl_8020009C[0];
    } else
        movement.z = lbl_802000A0[0];
    rotation.x = -((float)(int)(fn_8019D630() & 15) * lbl_802000B0[0]);
    while (rotation.x >= lbl_802000B4[0]) rotation.x -= lbl_802000B8[0];
    while (rotation.x <= lbl_802000BC[0]) rotation.x += lbl_802000B8[0];
    rotation.y = lbl_80200094[0];
    rotation.z = lbl_80200094[0];
    rotationCopy = rotation;
    fn_800F89C4(matrix, &rotationCopy);
    fn_801C8A50(matrix, (float *)&movement, (float *)&movement);
    target.x = *(float *)(a + 0x60) + movement.x;
    target.y = *(float *)(a + 0x64) + movement.y;
    target.z = *(float *)(a + 0x68) + movement.z;
    source.x = *(float *)(a + 0x60);
    source.y = *(float *)(a + 0x64);
    source.z = *(float *)(a + 0x68);
    rotation.x = fn_800E9124((float *)&source, (float *)&target);
    fn_800067D0(*(signed char *)(a + 0x794), *(unsigned int *)(a + 0x8C) & 0x80000u,
        a + 0x60, a + 0x6C, &movement, &movement, 0, 0);
    effect = fn_800C513C(0x248, 1, (float *)&movement);
    if (effect) {
        unsigned char *context = lbl_803381B0;
        *(unsigned int *)(effect + 0xD0) |= 0x4000u;
        if ((*(unsigned int *)(context + 0xAA4) & 0x40000000u) && context[0x52453]) {
            if (*(unsigned int *)(a + 0x174) & 0x80u)
                *(float *)(effect + 0x98) = lbl_802000C0[0];
            else
                *(float *)(effect + 0x98) = lbl_802000C4[0];
        } else
            *(float *)(effect + 0x98) = lbl_802000C8[0];
        *(unsigned int *)(effect + 0x10C) = 0x01040100u;
        *(float *)(effect + 0x7C) = rotation.x;
        while (*(float *)(effect + 0x7C) >= lbl_802000B4[0])
            *(float *)(effect + 0x7C) -= lbl_802000B8[0];
        while (*(float *)(effect + 0x7C) <= lbl_802000BC[0])
            *(float *)(effect + 0x7C) += lbl_802000B8[0];
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 2;
    }
}

void fn_800BCFB8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021F120[])(void *);
    extern unsigned char lbl_8021F140[];
    extern const float lbl_802000D0[], lbl_802000D4[];
    extern const float lbl_802000D8[], lbl_802000DC[];
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float *)(a + 0x64) > *(float *)(a + 0x2E0)) {
            *(float *)(a + 0x260) = *(float *)(a + 0x2E0);
            *(float *)(a + 0x64) = *(float *)(a + 0x2E0);
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u)) {
            *(float *)(a + 0x7EC) -= delta * lbl_802000D0[0];
            if (*(float *)(a + 0x7EC) < lbl_802000D4[0])
                *(float *)(a + 0x7EC) = lbl_802000D4[0];
            *(float *)(a + 0x64) += *(float *)(a + 0x7EC) * delta;
        }
        if (*(float *)(a + 0x64) < *(float *)(a + 0x2D4) + lbl_802000D8[0] &&
            (*(unsigned int *)(a + 0x2FC) & 0xFF000000u) != 0x7F000000u) {
            int zero = 0;
            *(float *)(a + 0x260) = *(float *)(a + 0x2D4) + lbl_802000D8[0];
            *(float *)(a + 0x64) = *(float *)(a + 0x2D4) + lbl_802000D8[0];
            *(int *)(a + 0x7E8) = zero;
            *(float *)(a + 0x7EC) = lbl_802000DC[0];
            *(float *)(a + 0x7F0) = lbl_802000DC[0];
            a[0x7E7] = zero;
        }
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u))
            lbl_8021F120[a[0x90]](actor);
        else
            a[0x830] = 0;
        *(float *)(a + 0x60) = lbl_802000DC[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10u))
            fn_800DD9A0(actor, lbl_8021F140);
        fn_800DD4C4(actor);
    }
}

void fn_800BD158(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021F178[];

    *(unsigned int *)((unsigned char *)actor + 0x8C) &= ~0x700u;
    *(float *)((unsigned char *)actor + 0x2E8) = 100.0f;
    fn_800DD9A0(actor, lbl_8021F178);
    fn_800A0740(actor, 0);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BD1C0(void *actor)
{
    extern void (*lbl_8021F13C[])(void *);
    lbl_8021F13C[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BD1F8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern const float lbl_802000E4[], lbl_802000E8[], lbl_802000EC[], lbl_802000F0[];
    extern const float lbl_802000F4[], lbl_802000F8[], lbl_802000FC[], lbl_80200100[];
    extern const float lbl_80200104[], lbl_80200108[];
    extern unsigned char lbl_8021F1B0[];
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern float fn_800E91BC(void *, void *);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    float position[4], rotation[4];
    float speed;

    switch (a[0x92]) {
    case 0:
        a[0x7E7] = 1;
        if (*(float *)(a + 0x70) < lbl_802000E4[0])
            *(float *)(a + 0x70) = lbl_802000E8[0];
        else
            *(float *)(a + 0x70) = lbl_802000EC[0];
        *(float *)(a + 0x2EC) = *(float *)(a + 0x70);
        *(unsigned int *)(a + 0x7E8) = 0x80000100u;
        if (*(float *)(a + 0x70) <= lbl_802000E4[0])
            *(unsigned int *)(a + 0x7E8) = 0x82000100u;
        else
            *(unsigned int *)(a + 0x7E8) = 0x81000100u;
        *(float *)(a + 0xA4) = lbl_802000F0[0];
        a[0x796] = 0;
        ++a[0x92];
    case 1:
        fn_800FE808(actor, *(float *)(a + 0x7F0) * step, *(float *)(a + 0x2EC));
        if (a[0x796] == 0)
            fn_800DD9A0(actor, lbl_8021F1B0);
        speed = *(float *)(a + 0x7EC);
        if (*(float *)(a + 0x64) <= *(float *)(a + 0x2D4) + lbl_802000F4[0] &&
            a[0x7E7] == 0 && speed <= lbl_802000E8[0]) {
            ++a[0x92];
        } else {
            *(float *)(a + 0x7EC) = speed + step *
                (speed > lbl_802000E8[0] ? lbl_802000F8[0] : lbl_802000FC[0]);
        }
    case 2:
        fn_800067D0(*(signed char *)(a + 0x794), *(unsigned int *)(a + 0x8C) & 0x80000u,
            a + 0x60, a + 0x6C, 0, position, rotation, 0);
        {
            float heading = fn_800E91BC(position, lbl_803381B0 + 0x19E8);
            *(float *)(a + 0x70) += fn_800E93E8(rotation[1], heading + lbl_802000E4[0],
                step * lbl_80200100[0]);
        }
        while (*(float *)(a + 0x70) >= lbl_802000EC[0])
            *(float *)(a + 0x70) -= lbl_80200104[0];
        while (*(float *)(a + 0x70) <= lbl_80200108[0])
            *(float *)(a + 0x70) += lbl_80200104[0];
        *(float *)(a + 0xA4) -= step;
        if (*(float *)(a + 0xA4) <= lbl_802000E8[0])
            fn_800FE8C0(actor, 3, 0);
        if (a[0x796])
            fn_800FE8C0(actor, 3, 0);
        break;
    }
}

void fn_800BD4BC(void *actor) {
}

void fn_800BD4C0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800A0780(void *, unsigned int);
    extern void *fn_800E2BD4(int, int, int, int, float, float, float);
    extern int fn_80129D10(int, int);
    extern void *fn_800C513C(int, int, float *);
    extern const float lbl_8020010C[];
    extern void fn_800A3B84(void *);
    extern void fn_800A1198(void *);
    unsigned char *a = actor;
    struct Effect {
        unsigned char pad0[0x9C];
        float value9c;
        unsigned char padA0[0x30];
        unsigned int flagsD0;
    };
    struct Effect *effect;

    if (fn_800A0780(actor, a[0x95])) {
        register float x asm("fr1") = *(float *)(a + 0x60);
        register float y asm("fr2") = *(float *)(a + 0x64);
        register float z asm("fr3") = *(float *)(a + 0x68);
        fn_800E2BD4(*(short *)(*(unsigned char **)(lbl_803381B0 + 0x20) + 0x3A8),
                    a[0x794], 0, 1,
                    x, y, z);
        ++*(short *)(*(unsigned char **)(lbl_803381B0 + 0x20) + 0x3A8);
    }
    fn_80129D10(0, 0x6F);
    effect = fn_800C513C(0x126, 1, (float *)(a + 0x19C));
    if (effect) {
        effect->value9c = lbl_8020010C[0];
        effect->flagsD0 |= 0x2000u;
    }
    *(unsigned int *)(a + 0x8C) &= ~0x9000u;
    *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
    fn_800A3B84(actor);
    fn_800A1198(actor);
}

void fn_800BD5A0(void *actor) {
}

void fn_800BD5A4(void *actor)
{
}

void fn_800BD5A8(void *actor)
{
}

void fn_800BD5AC(void *actor)
{
    extern void (*lbl_8021F1E8[])(void *);
    extern void fn_800A402C(void *);

    lbl_8021F1E8[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0) {
        fn_800A402C(actor);
    }
}

void fn_800BD604(void *actor)
{
    extern void fn_800FE8C0(void *, int, int);

    ((unsigned char *)actor)[0x277] = 0x20;
    *(unsigned int *)((unsigned char *)actor + 0x8C) =
        (*(unsigned int *)((unsigned char *)actor + 0x8C) & ~0x100700u) | 0x50u;
    *(float *)((unsigned char *)actor + 0x70) = 3.1415927410125732f;
    *(float *)((unsigned char *)actor + 0x68) = -20.0f;
    switch (((unsigned char *)actor)[0x95]) {
    case 0:
        *(float *)((unsigned char *)actor + 0x74) = 3.1415927410125732f;
        break;
    case 1:
        *(float *)((unsigned char *)actor + 0x74) = 1.5707963705062866f;
        break;
    case 2:
        *(float *)((unsigned char *)actor + 0x74) = 2.356194496154785f;
        break;
    case 3:
        *(float *)((unsigned char *)actor + 0x74) = 0.7853981852531433f;
        break;
    }
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BD6C0(void *actor)
{
    extern void (*lbl_8021F204[])(void *);
    lbl_8021F204[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BD6F8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    unsigned char *linked = *(unsigned char **)(a + 0x250);
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float timer;

    if (linked == 0) {
        fn_800FE8C0(actor, 3, 0);
    } else if ((*(unsigned int *)(linked + 0x90) & 0xFFFF0000u) != 0x01080000u || linked[0x92] > 3) {
        fn_800FE8C0(actor, 1, 1);
    } else {
        timer = (float)(int)a[0x277];
        if (timer < 110.0f) {
            a[0x277] = timer + delta * 6.0f;
            if ((float)(int)a[0x277] > 110.0f)
                a[0x277] = 110;
        }
    }
}

void fn_800BD7F0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);

    float timer = (float)(int)((unsigned char *)actor)[0x277];
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    if (timer <= 12.0f) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        ((unsigned char *)actor)[0x277] = timer - delta * 12.0f;
    }
}

void fn_800BD87C(void *actor) {
}

void fn_800BD880(void *actor) {
    *(unsigned int *)((char *)actor + 0x7A8) |= 0x80000000U;
}

void fn_800BD890(void *actor)
{
}

void fn_800BD894(void *actor)
{
}

void fn_800BD898(void *actor)
{
}

void fn_800BD89C(void *actor)
{
    extern void (*lbl_8021F20C[])(void *);
    extern void fn_800054D8(void);
    extern void fn_8019C5C0(void *);
    extern void fn_8019CBF4(void *);
    extern void fn_800A402C(void *);
    struct Actor {
        unsigned char pad0[0x90];
        unsigned char state;
        unsigned char pad91[0x78C - 0x91];
        void **parts;
        unsigned char pad790[0x18];
        int flags;
        unsigned char pad7AC[0x9B6 - 0x7AC];
        short extraCount;
        short pad9B8;
        short childCount;
        unsigned char pad9BC[0x1060 - 0x9BC];
        struct Actor *children[1];
    };
    struct Actor *a = actor;
    short i;

    lbl_8021F20C[a->state](actor);
    if (a->flags < 0) {
        fn_800054D8();
        for (i = 0; i < a->childCount; ++i) {
            fn_8019C5C0(a->children[i]);
        }
        for (i = 0; i < a->extraCount; ++i) {
            if (a->children[a->childCount + i]) {
                void **parts = a->children[a->childCount + i]->parts;
                fn_8019CBF4(parts[0]);
                fn_8019CBF4(parts[1]);
                fn_800A402C(a->children[a->childCount + i]);
            }
        }
        fn_800A402C(actor);
    }
}

void fn_800BD994(void *actor)
{
}

void fn_800BD998(void *actor)
{
    struct Vec { float x, y, z; };
    struct Table5 { struct Vec v[5]; };
    struct Table8 { struct Vec v[8]; };
    struct Table3 { struct Vec v[3]; };
    extern const struct Table5 lbl_80200148;
    extern const struct Table8 lbl_80200184, lbl_802001E4;
    extern const struct Table3 lbl_80200244;
    extern void fn_800BDDC8(void *, void *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern float fn_8019D6A4(void);
    struct Table5 first = lbl_80200148;
    struct Table8 second = lbl_80200184;
    struct Table8 third = lbl_802001E4;
    struct Table3 offsets = lbl_80200244;
    struct Actor {
        unsigned char pad0[0x78];
        struct Vec scale;
        unsigned char pad84[0x8];
        unsigned int flags;
        unsigned char state;
        unsigned char pad91[0x3];
        unsigned char kind;
        unsigned char variant;
        unsigned char pad96[0xC];
        short sound;
        unsigned char padA4[0xD8];
        unsigned int flags17c;
        unsigned char pad180[0x4];
        struct Vec position;
        unsigned char pad190[0x826];
        short extraCount;
        unsigned char pad9B8[0x2];
        short childCount;
        unsigned char pad9BC[0x18];
        struct Vec offset;
        unsigned char pad9E0[0x4];
        float timer;
        unsigned char pad9E8[0x5C4];
        short life;
        unsigned char padFAE[0xB2];
        struct Actor *children[11];
    };
    struct Actor *a = actor;
    struct Actor *child;
    short i;
    short count;

    a->sound = -1;
    a->life = 3000;
    a->flags = (a->flags & ~0x700u) | 0x10100040u;
    a->scale.z = 2.0f;
    a->scale.y = 2.0f;
    a->scale.x = 2.0f;
    if (a->kind == 0xCF) {
        count = 5;
        fn_800BDDC8(actor, &first, count);
        a->childCount = count;
        child = fn_8009F3C4(-1, 0x4006B747, 0xF9, a->variant + 1,
            0.0f, 255, a->position.x,
            a->position.y, a->position.z, 0x202, 255, 0);
        if (child) {
            child->offset.x = 0.0f;
            child->offset.y = 120.0f;
            child->offset.z = -100.0f;
            child->children[0] = actor;
            a->children[a->childCount] = child;
            a->extraCount = 1;
        }
    } else if (a->kind == 0xD0) {
        count = 8;
        fn_800BDDC8(actor, &second, count);
        a->childCount = count;
        count = 2;
        i = 0;
        do {
            child = fn_8009F3C4(-1, 0x4006B747, 0xF9, i + 1,
                0.0f, 255, a->position.x,
                a->position.y, a->position.z, 0x202, 255, 0);
            if (child) {
                child->children[0] = actor;
                child->offset.x = offsets.v[i].x;
                child->offset.y = offsets.v[i].y;
                child->offset.z = offsets.v[i].z;
                a->children[a->childCount + i] = child;
            }
        } while (++i < count);
        a->extraCount = count;
    } else {
        a->scale.z = 4.0f;
        a->scale.y = 4.0f;
        a->scale.x = 4.0f;
        count = 8;
        fn_800BDDC8(actor, &third, count);
        a->childCount = count;
        count = 3;
        i = 0;
        do {
            child = fn_8009F3C4(-1, 0x4006B747, 0xF9, i + 1,
                0.0f, 255, a->position.x,
                a->position.y, a->position.z, 0x202, 255, 0);
            if (child) {
                child->children[0] = actor;
                child->offset.x = offsets.v[i].x;
                child->offset.y = offsets.v[i].y;
                child->offset.z = offsets.v[i].z;
                a->children[a->childCount + i] = child;
                a->extraCount = count;
            }
        } while (++i < count);
    }
    a->timer = fn_8019D6A4() * 15.0f;
    a->flags17c &= ~0x70000000u;
    a->state = 1;
}

void fn_800BDDC8(void *actor, void *vectors, int count)
{
    struct Vec { float x, y, z; };
    extern void *fn_8009F4E8(int, int, int, int, float, int, float, float, float, int, int, int);
    struct Parent { unsigned char pad[0x1060]; void *children[1]; };
    struct Parent *parent = actor;
    unsigned char *a = actor;
    struct Vec *v = vectors;
    struct Divisors { float value[3]; };
    extern const struct Divisors lbl_80200280;
    extern const float lbl_8020028C[];
    struct Divisors divisors = lbl_80200280;
    int kind = a[0x94] == 0xD0;
    short i;

    if (a[0x94] == 0xD8)
        kind = 2;
    for (i = 0; i < count; ++i) {
        unsigned char *child;
        v[i].x *= *(float *)(a + 0x78) / divisors.value[kind];
        v[i].y *= *(float *)(a + 0x78) / divisors.value[kind];
        v[i].z *= *(float *)(a + 0x78) / divisors.value[kind];
        child = fn_8009F4E8(-1, 0x4006B707, 255, 0, lbl_8020028C[0], 255,
                            *(float *)(a + 0x184) + v[i].x,
                            *(float *)(a + 0x188) + v[i].y,
                            *(float *)(a + 0x18C) + v[i].z,
                            0x202, 255, 0);
        parent->children[i] = child;
        if (child) {
            *(struct Vec *)(child + 0x7AC) = v[i];
            *(short *)(child + 0xFAC) = 100;
            *(short *)(child + 0x9B6) = i;
        }
    }
}

void fn_800BDF2C(void *actor)
{
    struct Vec3 { float x, y, z; };
    struct Actor {
        unsigned char pad0[0x64];
        float y;
        unsigned char pad68[0x29];
        unsigned char state;
        unsigned char pad92;
        unsigned char step;
        unsigned char pad94;
        unsigned char initial;
        unsigned char pad96[0xC];
        short sound;
        float speed;
        unsigned char padA8[0x704];
        struct Vec3 position, position2, rotation;
        unsigned char pad7D0[0x1E6];
        short extra;
        short pad9B8;
        short count;
        unsigned char pad9BC[0x1C];
        float height;
        unsigned char pad9DC[0x38];
        unsigned int mask[1];
        unsigned char padA18[0x648];
        struct Actor *children[1];
    };
    extern unsigned char *lbl_803381B0;
    extern void fn_800BE2D0(void *, void *);
    extern void fn_800BE208(void *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_80005490(short);
    extern const float lbl_80200290[], lbl_80200294[], lbl_80200298[];
    extern const float lbl_8020029C[], lbl_802002A0[];
    struct Actor *a = actor;
    struct Actor *child;
    short i, count = 0;

    for (i = 0; i < a->count; ++i) {
        child = a->children[i];
        if (child)
            fn_800BE2D0(actor, child);
        if (a->mask[i >> 5] & (0x80000000u >> (i & 31)))
            ++count;
    }
    fn_800BE208(actor);
    if (count >= a->count)
        fn_800FE8C0(actor, 3, 0);
    switch (a->state) {
    case 0:
        switch (a->step) {
        case 0:
            if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x06030000u)
                a->sound = fn_80005378(2, -1, lbl_80200290[0]);
            a->speed = lbl_80200290[0];
            ++a->step;
        case 1:
            a->y += a->speed;
            if (a->y > a->height)
                ++a->step;
            break;
        case 2:
            a->speed -= lbl_80200294[0];
            a->y += a->speed;
            if (a->speed < lbl_80200298[0]) {
                if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x06030000u)
                    fn_80005490(a->sound);
                a->sound = -1;
                for (i = 0; i < a->extra; ++i) {
                    child = a->children[a->count + i];
                    if (child) {
                        child->state = child->initial;
                        child->position = a->position;
                        child->position2 = a->position;
                        child->rotation = a->rotation;
                        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x06030000u && child->state == 3) {
                            child->rotation.x = lbl_8020029C[0];
                            child->rotation.y = lbl_802002A0[0];
                        }
                    }
                }
                ++a->state;
            }
            break;
        }
        break;
    case 1:
        /* The unused assignment retains the original empty-loop codegen. */
        for (i = 0; i < a->extra; ++i) {
            if (a->children[a->count + i])
                count = 0;
        }
        break;
    }
}

void fn_800BE208(void *actor)
{
    extern unsigned char *lbl_803381B0;
    struct Actor {
        unsigned char pad0[0x17C];
        unsigned int flags[1];
        unsigned char pad180[0x83C];
        short index;
        unsigned char pad9be[0x26];
        float timer;
    };
    struct Actor *a = actor;
    short i;
    a->timer -= *(float *)(lbl_803381B0 + 0x52484);
    if (a->timer < 0.0f) {
        for (i = 0; i <= 2; ++i) {
            if (a->index == i)
                a->flags[(i + 1) >> 5] |= 0x80000000u >> ((i + 1) & 31);
            else
                a->flags[(i + 1) >> 5] &= ~(0x80000000u >> ((i + 1) & 31));
        }
        a->timer = 64.0f;
        if (++a->index > 2)
            a->index = 0;
    }
}

void fn_800BE2D0(void *parent, void *actor)
{
    struct Descriptor { unsigned int words[14]; };
    struct Vec3 { float x, y, z; };
    struct Parent { unsigned char pad[0xA14]; unsigned int masks[1]; };
    struct Collision {
        unsigned char pad[0xC0];
        unsigned char *link;
        unsigned char padC4[0x3E];
        short hit;
    };
    extern const struct Descriptor lbl_802002AC;
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_802002E4[], lbl_802002E8[];
    extern const float lbl_802002FC[], lbl_80200300[], lbl_80200304[];
    extern void *memset_like();
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void fn_800A270C(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80005378(int, int, float);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_801C8C60(float *, float *, float *);
    extern void fn_800BE84C(void *, void *);
    extern void fn_800BE638(void *, void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    unsigned char *p = parent;
    struct Parent *owner = parent;
    unsigned char *a = actor;
    struct Descriptor descriptor = lbl_802002AC;
    struct Vec3 position;
    struct Vec3 zero;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    struct Collision *collision = (struct Collision *)(a + 0x5E8);
    int multiplier = 1;
    signed char i;
    unsigned char *effect;

    memset_like(&zero, 0, sizeof(zero));
    if (collision->hit != 0) {
        owner->masks[0] |= 0x40000000u;
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000u) {
            multiplier = 2;
            if ((*(unsigned char **)(collision->link + 0x28))[0x94] == 0xDB) {
                fn_800FE970(lbl_802C6280, actor, 0, (float *)&zero, lbl_802002E4[0], 0x4000, 10);
                multiplier = 4;
            }
        }
        fn_800A270C(actor, 100);
        position = *(struct Vec3 *)(a + 0x19C);
        position.x -= lbl_802002E8[0];
        for (i = 0; i <= 0; ++i) {
            effect = fn_800C513C(0x141, 0x33, (float *)&position);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x10A000u;
                *(float *)(effect + 0x98) = multiplier * 4.0f;
                effect[0xCA] = 2;
                *(unsigned int *)(effect + 0x10C) = 0x01040100u;
            }
        }
        /* The original sign paths both play this sound. */
        if (*(short *)(a + 0xFAC) < 0)
            fn_80005378(2, 5, lbl_802002FC[0]);
        else
            fn_80005378(2, 5, lbl_802002FC[0]);
        *(float *)(a + 0xA4) = lbl_80200300[0];
    }
    p[0x830] = 0;
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0)
        a[0x15B] = 0;
    if (a[0x15B] == 0) {
        *(float *)(a + 0xA4) -= delta;
        if (*(float *)(a + 0xA4) < lbl_80200304[0]) {
            *(float *)(a + 0xA4) = lbl_80200304[0];
            *(unsigned int *)(a + 0x8C) &= ~0x10100000u;
        } else {
            *(unsigned int *)(a + 0x8C) |= 0x10100000u;
        }
        fn_800FE8C0(actor, 1, 0);
        fn_801C8C60((float *)(p + 0x60), (float *)(a + 0x7AC), (float *)(a + 0x60));
        if (*(short *)(a + 0xFAC) <= 0) {
            *(unsigned short *)(p + 0x9B8) |= 1 << *(short *)(a + 0x9B6);
            fn_800BE84C(parent, actor);
            owner->masks[*(short *)(a + 0x9B6) >> 5] |= 0x80000000u >> (*(short *)(a + 0x9B6) & 31);
            *(unsigned int *)(a + 0x8C) |= 0x10100000u;
            *(unsigned int *)(a + 0x8C) &= ~4u;
        } else {
            fn_800BE638(parent, actor);
            fn_800DD9A0(actor, &descriptor);
        }
    }
    fn_800DD4C4(actor);
}

void fn_800BE638(void *parent, void *actor)
{
    struct Vec3 { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, float *);
    extern float fn_8019D6A4(void);
    extern float fn_8019D704(void);
    unsigned char *a = actor;
    unsigned char *effect;
    struct Vec3 position;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(a + 0xA8) -= delta;
    if (*(float *)(a + 0xA8) < 0.0f) {
        if (*(short *)(a + 0xFAC) < 100) {
            position = *(struct Vec3 *)(a + 0x19C);
            position.x -= 100.0f;
            *(float *)(a + 0xB0) -= delta;
            if (*(float *)(a + 0xB0) < 0.0f) {
                effect = fn_800C513C(0x823C, 1, (float *)&position);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x102000u;
                    *(float *)(effect + 0x98) = fn_8019D6A4() * 5.0f + 1.0;
                    *(float *)(effect + 0x5C) = fn_8019D6A4() * 10.0f + 5.0f;
                    *(float *)(effect + 0x9C) = 0.05f;
                    *(float *)(effect + 0xC4) = 0.94f;
                }
                *(float *)(a + 0xB0) = 6.0f;
            }
        }
        if (*(short *)(a + 0xFAC) < 50) {
            position.y += fn_8019D704() * 200.0f;
            position.z += fn_8019D704() * 400.0f;
            effect = fn_800C513C(0x141, 0x33, (float *)&position);
            if (effect) {
                *(unsigned int *)(effect + 0xD0) |= 0x10A000u;
                *(float *)(effect + 0x98) = fn_8019D6A4() * 3.0f + 0.1;
                if (((unsigned char *)parent)[0x90] == 3)
                    *(float *)(effect + 0x98) *= fn_8019D6A4() * 3.0f + 1.0f;
                effect[0xCA] = 2;
                *(unsigned int *)(effect + 0x10C) = 0x01040100u;
            }
        }
        *(float *)(a + 0xA8) = fn_8019D6A4() * 14.0f + 10.0f;
    }
}

void fn_800BE84C(void *parent, void *actor)
{
    struct Vec3 { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, float *);
    extern float fn_8019D6A4(void);
    unsigned char *a = actor;
    unsigned char *effect;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    struct Vec3 position = *(struct Vec3 *)(a + 0x19C);
    position.x -= 100.0f;
    *(float *)(a + 0xB0) -= delta;
    if (*(float *)(a + 0xB0) < 0.0f) {
        effect = fn_800C513C(0x129, 1, (float *)&position);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x102000u;
            *(float *)(effect + 0x98) = fn_8019D6A4() * 2.0f + 1.0;
            *(float *)(effect + 0x5C) = fn_8019D6A4() * 5.0f + 4.0f;
            *(float *)(effect + 0x9C) = 0.05f;
        }
        *(float *)(a + 0xB0) = 12.0f;
    }
}

void fn_800BE944(void *actor)
{
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800BE950(void *actor)
{
    struct Vec3 { float x, y, z; };
    struct Vectors { struct Vec3 value[4]; };
    extern unsigned char *lbl_803381B0;
    extern const struct Vectors lbl_80200370;
    extern const float lbl_802003A0[], lbl_802003A4[], lbl_802003A8[];
    extern const float lbl_802003AC[], lbl_802003B0[], lbl_802003B4[], lbl_802003B8[];
    extern void *fn_800C513C(int, int, float *);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800BE638(void *, void *);
    extern void fn_801C8C60(float *, float *, float *);
    struct Actor {
        unsigned char pad[0xFB8];
        void *effects[4];
        unsigned char gap[0x98];
        void *children[1];
    };
    struct Actor *parent = actor;
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    int kind = 0x36E;
    struct Vectors vectors = lbl_80200370;
    short i;
    unsigned char *effect;
    unsigned char *child;

    switch (a[0x91]) {
    case 0:
        *(unsigned int *)(a + 0x8C) &= ~4u;
        for (i = 0; i < 4; ++i) {
            if (a[0x94] == 0xCF)
                kind = 0x36E;
            if (a[0x94] == 0xD0)
                kind = 0x376;
            if (a[0x94] == 0xD8)
                kind = 0x398;
            effect = fn_800C513C(kind + i, 2, (float *)(a + 0x60));
            if (effect) {
                *(float *)(effect + 0x40) -= lbl_802003A0[0];
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                effect[0x24C] = a[0x794];
                if (i == 0)
                    *(float *)(effect + 0x88) = lbl_802003A4[0];
                *(float *)(effect + 0x98) = *(float *)(a + 0x78) * lbl_802003A8[0];
                if (a[0x94] == 0xD0)
                    *(float *)(effect + 0x98) = *(float *)(a + 0x78) * lbl_802003AC[0];
                *(unsigned int *)(effect + 0xD0) |= 0x100000;
                *(float *)(effect + 0xC4) = lbl_802003B0[0];
                *(struct Vec3 *)(effect + 0x58) = vectors.value[i];
                parent->effects[i] = effect;
            }
        }
        *(float *)(a + 0xA4) = lbl_802003B4[0];
        fn_80129E1C(actor, 1, 1);
        ++a[0x91];
        break;
    case 1:
        for (i = 0; i < *(short *)(a + 0x9BA); ++i) {
            child = parent->children[i];
            if (child) {
                fn_800BE638(actor, child);
                if (a[0x94] == 0xCF) {
                    if (i < 2)
                        fn_801C8C60((float *)(child + 0x60), (float *)&vectors.value[0], (float *)(child + 0x60));
                    else
                        fn_801C8C60((float *)(child + 0x60), (float *)&vectors.value[i - 1], (float *)(child + 0x60));
                }
            }
        }
        *(float *)(a + 0xA4) -= delta;
        if ((parent->effects[i] &&
             *(unsigned short *)(*(unsigned char **)(a + 0xFB8) + 0x222) != 0x36E) ||
            *(float *)(a + 0xA4) < lbl_802003B8[0]) {
            *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
            ++a[0x91];
        }
        break;
    }
}

void fn_800BEC4C(void *actor)
{
    extern void (*lbl_8021F21C[])(void *);
    extern void fn_801A8DA8(void *actor);
    extern void fn_8019C5C0(void *actor);

    lbl_8021F21C[((unsigned char *)actor)[0x90]](actor);
    if (*(int *)((unsigned char *)actor + 0x7A8) < 0) {
        fn_801A8DA8(actor);
        fn_8019C5C0(actor);
    }
}

void fn_800BECAC(void *actor)
{
    struct Vec3 { unsigned int x, y, z; };
    extern void fn_801A8D30(void *, float);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021F22C[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x7A8) |= 0x20u;
    *(unsigned int *)(a + 0x7A8) &= ~1u;
    *(unsigned int *)(a + 0x8C) &= 0xFEFF28FFu;
    *(unsigned int *)(a + 0x8C) |= 0x2000u;
    *(unsigned int *)(a + 0x8C) |= 0x10100000u;
    if (a[0x95] <= 1) {
        fn_801A8D30(actor, 1.0f);
        *(float *)(*(unsigned char **)(a + 0x774) + 0x90) = 1.0f;
        *(float *)(*(unsigned char **)(a + 0x774) + 0x94) = 15.0f;
        *(float *)(a + 0x70) = 1.5707963705062866f;
    }
    if (a[0x95] > 1) {
        *(unsigned int *)(a + 0x8C) &= ~4u;
        *(struct Vec3 *)(a + 0x7AC) = *(struct Vec3 *)(a + 0x60);
        *(float *)(a + 0x74) = 1.5707963705062866f;
        *(float *)(a + 0x6C) = 1.5707963705062866f;
    }
    fn_800DD9A0(actor, lbl_8021F22C);
    a[0x90] = 1;
}

void fn_800BEDA0(void *actor)
{
    struct Vec3 { float x, y, z; };
    struct Descriptor { unsigned int word; float value; unsigned int rest[12]; };
    struct Pair { struct Descriptor item[2]; };
    extern const struct Vec3 lbl_802003CC;
    extern const struct Pair lbl_802003D8;
    extern unsigned char *lbl_803381B0;
    extern const float lbl_80200448[], lbl_8020044C[], lbl_80200450[], lbl_80200454[];
    extern const float lbl_80200458[], lbl_8020045C[], lbl_80200460[], lbl_80200464[];
    extern const float lbl_80200468[], lbl_8020046C[], lbl_80200470[];
    extern void *memset_like();
    extern void fn_800BF128(void *, float *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    struct Vec3 values __attribute__((aligned(8))) = lbl_802003CC;
    struct Vec3 vector __attribute__((aligned(8)));
    float delta;
    struct Pair descriptors __attribute__((aligned(8)));
    short i;

    memset_like(&vector, 0, 12);
    delta = *(float *)(lbl_803381B0 + 0x52484);
    descriptors = lbl_802003D8;
    switch (a[0x91]) {
    case 0:
        *(float *)(a + 0xA4) += lbl_80200448[0];
        if (*(float *)(a + 0xA4) > lbl_8020044C[0])
            ++a[0x91];
        /* fall through */
    case 1:
        values.x *= *(float *)(a + 0xA4);
        values.y *= *(float *)(a + 0xA4);
        vector.y = *(float *)(a + 0xA8);
        *(float *)(a + 0xAC) += delta;
        if (*(float *)(a + 0xAC) > lbl_80200450[0]) {
            *(float *)(a + 0xAC) = lbl_80200454[0];
            if (*(float *)(a + 0x60) > lbl_80200458[0]) {
                struct Vec3 copyValues __attribute__((aligned(8))) = values;
                struct Vec3 copyVector __attribute__((aligned(8))) = vector;
                fn_800BF128(actor, (float *)&copyValues, &copyVector);
            }
        }
        *(float *)(a + 0x60) -= lbl_8020045C[0];
        if (*(float *)(a + 0x60) < lbl_80200460[0])
            fn_800FE8C0(actor, 3, 0);
        break;
    }
    switch (a[0x95]) {
    case 0:
        *(float *)(a + 0x64) += lbl_8020045C[0];
        if (*(float *)(a + 0x64) > lbl_80200464[0])
            *(float *)(a + 0x64) = lbl_80200464[0];
        break;
    case 1:
        *(float *)(a + 0x64) -= lbl_8020045C[0];
        if (*(float *)(a + 0x64) < lbl_80200468[0])
            *(float *)(a + 0x64) = lbl_80200468[0];
        break;
    case 2:
        *(float *)(a + 0x68) += lbl_8020045C[0];
        if (*(float *)(a + 0x68) > *(float *)(a + 0x7B4) + lbl_8020046C[0])
            *(float *)(a + 0x68) = *(float *)(a + 0x7B4) + lbl_8020046C[0];
        *(float *)(a + 0x64) += lbl_8020045C[0];
        if (*(float *)(a + 0x64) > lbl_80200464[0])
            *(float *)(a + 0x64) = lbl_80200464[0];
        break;
    case 3:
        *(float *)(a + 0x68) -= lbl_8020045C[0];
        if (*(float *)(a + 0x68) < *(float *)(a + 0x7B4) + lbl_80200470[0])
            *(float *)(a + 0x68) = *(float *)(a + 0x7B4) + lbl_80200470[0];
        *(float *)(a + 0x64) += lbl_8020045C[0];
        if (*(float *)(a + 0x64) > lbl_80200464[0])
            *(float *)(a + 0x64) = lbl_80200464[0];
        break;
    }
    descriptors.item[0].value += 35.0f;
    descriptors.item[1].value -= 35.0f;
    for (i = 0; i < 5; ++i) {
        fn_800DD9A0(actor, &descriptors.item[0]);
        descriptors.item[0].value += 70.0f;
        fn_800DD9A0(actor, &descriptors.item[1]);
        descriptors.item[1].value -= 70.0f;
    }
}

void fn_800BF128(void *actor, float *values, void *vector)
{
    struct Vec3 { float x, y, z; };
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern unsigned int fn_8019D630(void);
    unsigned char *effect = fn_800C503C(0x248, 0, *(void **)((unsigned char *)actor + 0x84), 0);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xF0, 0x10, 0.96f, 0, 5.0f, 0.0f, 0.0f);
        *(unsigned int *)(effect + 0xD0) |= 0x80u;
        *(unsigned int *)(effect + 0x10C) = 0x02000007u;
        *(float *)(effect + 0x90) = values[0];
        *(float *)(effect + 0x94) = values[1];
        *(float *)(effect + 0x98) = values[2];
        *(struct Vec3 *)(effect + 0x74) = *(struct Vec3 *)vector;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 2;
        if (fn_8019D630() & 1)
            *(unsigned int *)(effect + 0xD0) |= 4;
    }
}

void fn_800BF228(void *actor)
{
    ((unsigned char *)actor)[0x90] = 1;
}

void fn_800BF234(void *actor)
{
    void *linked_actor = *(void **)((unsigned char *)actor + 0x1060);
    *(unsigned int *)((unsigned char *)linked_actor + 0x1064) = 0;
    ((unsigned char *)actor)[0x90] = 1;
    *(unsigned int *)((unsigned char *)actor + 0x7A8) |= 0x80000000u;
}

void fn_800BF258(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021F264[])(void *);
    extern void fn_800A28EC(void *, int);
    extern void fn_800A402C(void *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800DD4C4(void *);
    extern unsigned char lbl_8021F294[];
    extern unsigned char lbl_8021F2CC[];
    extern unsigned char lbl_8021F304[];
    extern unsigned char lbl_8021F33C[];
    extern unsigned char lbl_8021F374[];
    extern unsigned char lbl_8021F3AC[];
    unsigned char *a = actor;

    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x2000u)) {
            lbl_8021F264[a[0x90]](actor);
        } else {
            a[0x830] = 0;
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int *)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if (!(*(unsigned int *)(a + 0x7A8) & 0x10u)) {
            fn_800DD9A0(actor, lbl_8021F294);
            fn_800DD9A0(actor, lbl_8021F2CC);
            fn_800DD9A0(actor, lbl_8021F304);
            fn_800DD9A0(actor, lbl_8021F33C);
            fn_800DD9A0(actor, lbl_8021F374);
            fn_800DD9A0(actor, lbl_8021F3AC);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800BF37C(void *actor) {
}

void fn_800BF380(void *actor)
{
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800A0740(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021F3E4[];
    extern unsigned char lbl_8021F41C[];
    unsigned char *a = actor;

    *(unsigned int *)(a + 0x8C) |= 0x900000u;
    *(float *)(a + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_8021F3E4);
    fn_800DD9A0(actor, lbl_8021F41C);
    fn_800A0740(actor, 1000);
    *(float *)(a + 0x70) = 1.5707963705062866f;
    *(float *)(a + 0x74) = 1.5707963705062866f;
    if (a[0x95] == 1) {
        *(float *)(a + 0x78) *= 0.6f;
        *(float *)(a + 0x7C) *= 0.6f;
        *(float *)(a + 0x80) *= 0.6f;
        *(unsigned int *)(a + 0x5E4) |= 0x80u;
    } else {
        *(unsigned int *)(a + 0x8C) |= 0x10000u;
    }
    *(unsigned int *)(a + 0x7A8) |= 0x10u;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800BF468(void *actor)
{
    extern void (*lbl_8021F280[])(void *actor);
    lbl_8021F280[((unsigned char *)actor)[0x91]](actor);
}

void fn_800BF4A0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    extern int fn_80129E1C(void *, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned char lbl_8021F454[];
    extern const float lbl_80200494[], lbl_80200498[], lbl_8020049C[];
    extern const float lbl_802004A0[], lbl_802004A4[];
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        *(unsigned int *)(a + 0x17C) &= ~0x70000000u;
        if (a[0x95] == 0)
            fn_80005378(2, 80, lbl_80200494[0]);
        fn_8019BF80(5);
        *(float *)(a + 0xA4) = lbl_80200498[0];
        *(float *)(a + 0x7EC) = lbl_8020049C[0];
        *(float *)(a + 0x70) = lbl_802004A0[0];
        *(float *)(a + 0x74) = lbl_802004A0[0];
        fn_80129E1C(actor, 1, 1);
        ++a[0x92];
    case 1:
        fn_800DD9A0(actor, lbl_8021F454);
        *(float *)(a + 0xA4) += delta;
        if (*(float *)(a + 0xA4) >= lbl_802004A4[0]) {
            fn_80129E1C(actor, 0, 1);
            if (a[0x95] == 0)
                fn_800FE8C0(actor, 1, 1);
            else
                fn_800FE8C0(actor, 1, 3);
        }
        break;
    }
}

void fn_800BF5DC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_8021F454[];
    extern const float lbl_802004A8[], lbl_802004AC[], lbl_802004B0[];
    extern const float lbl_802004B4[], lbl_802004B8[];
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float speed = *(float *)(a + 0x7EC);

    *(float *)(a + 0x7EC) = speed + lbl_802004A8[0];
    *(float *)(a + 0x64) += speed * delta;
    if (*(float *)(a + 0x64) >= lbl_802004AC[0])
        *(unsigned int *)(a + 0x7A8) &= ~0x10u;
    if (*(float *)(a + 0x64) >= lbl_802004B0[0])
        *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
    fn_800DD9A0(actor, lbl_8021F454);
    *(float *)(a + 0xB0) += delta;
    if (*(float *)(a + 0xB0) >= lbl_802004B4[0]) {
        if (++*(short *)(a + 0xA2) > 2)
            *(short *)(a + 0xA2) = 0;
        if (*(short *)(a + 0xA2) == 1) {
            *(unsigned int *)(a + 0x17C) &= ~0x40000000u;
            *(unsigned int *)(a + 0x17C) |= 0x20000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x10000000u;
        } else if (*(short *)(a + 0xA2) == 2) {
            *(unsigned int *)(a + 0x17C) &= ~0x60000000u;
            *(unsigned int *)(a + 0x17C) |= 0x10000000u;
        } else {
            *(unsigned int *)(a + 0x17C) |= 0x40000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x30000000u;
        }
        *(float *)(a + 0xB0) = lbl_802004B8[0];
    }
}

void fn_800BF720(void *actor)
{
    struct Vec3 { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800A1CC4(void *, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern float fn_800E9358(void *, void *, float, float);
    extern float fn_800E93A0(void *, void *, float, float);
    extern void fn_801C8C84(float *, float *, float *);
    extern void fn_800EA3D0(float *, float *);
    extern void fn_801C8CA8(float *, float *, float);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    unsigned char *a = actor;
    unsigned char *player = lbl_802C6280;
    unsigned char *target;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    struct Vec3 v;

    switch (a[0x92]) {
    case 0:
        if (a[0x95] == 1) target = fn_800A1CC4(actor, 6);
        else target = fn_800A1CC4(actor, 255);
        if (target) {
            *(unsigned char **)(a + 0x1060) = target;
            *(float *)(a + 0x7AC) = *(float *)(target + 0x60);
            *(float *)(a + 0x7B0) = *(float *)(target + 0x64);
            *(float *)(a + 0x7B4) = *(float *)(target + 0x68);
        } else {
            float x = *(float *)(a + 0x60);
            float y = *(float *)(a + 0x64) + 2000.0f;
            float z = *(float *)(a + 0x68);
            *(float *)(a + 0x7AC) = x;
            *(float *)(a + 0x7B0) = y;
            *(float *)(a + 0x7B4) = z;
        }
        *(float *)(a + 0x7EC) = 20.0f;
        *(float *)(a + 0x7F0) = 0.05235987901687622f;
        a[0x2C0] = 0;
        *(float *)(a + 0xA4) = 0.0f;
        fn_80129E1C(actor, 0, 1);
        ++a[0x92];
    case 1:
        *(float *)(a + 0xA4) += delta;
        if (*(float *)(a + 0xA4) < 50.0f)
            *(float *)(a + 0x64) += delta * 20.0f;
        else a[0x92] = 2;
    case 2:
        target = *(unsigned char **)(a + 0x1060);
        if (target) {
            if (a[0x95] == 1 ?
                target[0x94] == 6 && (*(unsigned int *)(target + 0x8C) & 1) && (*(unsigned int *)(target + 0x8C) & 2) :
                target[0x94] == 255 && (*(unsigned int *)(target + 0x8C) & 1) && (*(unsigned int *)(target + 0x8C) & 2)) {
                *(float *)(a + 0x7AC) = *(float *)(target + 0x60);
                *(float *)(a + 0x7B0) = *(float *)(target + 0x64);
                *(float *)(a + 0x7B4) = *(float *)(target + 0x68);
            } else fn_800FE8C0(actor, 3, 0);
        } else {
            if (a[0x95] == 1) {
                fn_800FE8C0(actor, 3, 0);
                return;
            }
            *(float *)(a + 0xAC) += 150.0f;
        }
        *(float *)(a + 0x7EC) += delta * 2.0f;
        if (*(float *)(a + 0x7EC) >= 32.0f)
            *(float *)(a + 0x7EC) = 32.0f;
        /* Keep both angle updates in each arm to preserve ProDG scheduling. */
        if (a[0x95] == 1) {
            *(float *)(a + 0x70) += fn_800E9358(a + 0x60, a + 0x7AC, *(float *)(a + 0x70), delta * 0.10471975803375244f);
            *(float *)(a + 0x74) += fn_800E93A0(a + 0x60, a + 0x7AC, *(float *)(a + 0x74), *(float *)(a + 0x7F0) * delta);
        } else {
            *(float *)(a + 0x70) += fn_800E9358(a + 0x60, a + 0x7AC, *(float *)(a + 0x70), delta * 0.05235987901687622f);
            *(float *)(a + 0x74) += fn_800E93A0(a + 0x60, a + 0x7AC, *(float *)(a + 0x74), *(float *)(a + 0x7F0) * delta);
        }
        fn_801C8C84((float *)(a + 0x7AC), (float *)(a + 0x60), (float *)&v);
        fn_800EA3D0((float *)&v, (float *)&v);
        fn_801C8CA8((float *)&v, (float *)&v, *(float *)(a + 0x7EC) * delta);
        *(float *)(a + 0x60) += v.x;
        *(float *)(a + 0x64) += v.y;
        *(float *)(a + 0x68) += v.z;
        *(float *)(a + 0xAC) += delta;
        if (a[0x2C0] || *(float *)(a + 0xAC) >= 600.0f)
            fn_800FE8C0(actor, 3, 0);
        else {
            v.x = 0.0f; v.y = 0.0f; v.z = 150.0f;
            fn_800FE970(player, actor, 0, (float *)&v, 65.0f, 0x6800, 10);
            v.x = 0.0f; v.y = 0.0f; v.z = 50.0f;
            fn_800FE970(player, actor, 0, (float *)&v, 65.0f, 0x6800, 10);
            v.x = 0.0f; v.y = 0.0f; v.z = -50.0f;
            fn_800FE970(player, actor, 0, (float *)&v, 65.0f, 0x6800, 10);
        }
        break;
    }
    *(unsigned int *)(a + 0x8C) &= ~0x700u;
    *(unsigned int *)(a + 0x8C) |= 0x10u;
    if (a[0x274] <= 248) a[0x274] += delta * 6.0f;
    if (a[0x274] > 249) a[0x274] = 255;
    if (a[0x275] > 64) {
        a[0x275] -= delta * 6.0f;
        if (a[0x275] < 64) a[0x275] = 64;
    } else if (a[0x275] < 64) {
        a[0x275] += delta * 6.0f;
        if (a[0x275] > 64) a[0x275] = 64;
    }
    if (a[0x276] > 64) {
        a[0x276] -= delta * 6.0f;
        if (a[0x276] < 64) a[0x276] = 64;
    } else if (a[0x276] < 64) {
        a[0x276] += delta * 6.0f;
        if (a[0x276] > 64) a[0x276] = 64;
    }
    a[0x277] = 255;
    *(float *)(a + 0xB0) += delta;
    if (*(float *)(a + 0xB0) >= 1.0f) {
        if (++*(short *)(a + 0xA2) > 2) *(short *)(a + 0xA2) = 0;
        if (*(short *)(a + 0xA2) == 1) {
            *(unsigned int *)(a + 0x17C) &= ~0x40000000u;
            *(unsigned int *)(a + 0x17C) |= 0x20000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x10000000u;
        } else if (*(short *)(a + 0xA2) == 2) {
            *(unsigned int *)(a + 0x17C) &= ~0x60000000u;
            *(unsigned int *)(a + 0x17C) |= 0x10000000u;
        } else {
            *(unsigned int *)(a + 0x17C) |= 0x40000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x30000000u;
        }
        *(float *)(a + 0xB0) = 0.0f;
    }
}

void fn_800BFDCC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float speed = *(float *)(a + 0x7EC);

    *(float *)(a + 0x7EC) = speed + 0.2f;
    *(float *)(a + 0x64) += speed * delta;
    *(unsigned int *)(a + 0x8C) &= ~0x8000u;
    if (*(float *)(a + 0x64) >= 1000.0f) {
        *(unsigned int *)(a + 0x8C) &= ~0x700u;
        *(unsigned int *)(a + 0x8C) |= 0x10u;
        a[0x277] -= 16;
        if (a[0x277] <= 16)
            fn_800FE8C0(actor, 1, 4);
    }
    *(float *)(a + 0xB0) += delta;
    if (*(float *)(a + 0xB0) >= 1.0f) {
        if (++*(short *)(a + 0xA2) > 2)
            *(short *)(a + 0xA2) = 0;
        if (*(short *)(a + 0xA2) == 1) {
            *(unsigned int *)(a + 0x17C) &= ~0x40000000u;
            *(unsigned int *)(a + 0x17C) |= 0x20000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x10000000u;
        } else if (*(short *)(a + 0xA2) == 2) {
            *(unsigned int *)(a + 0x17C) &= ~0x60000000u;
            *(unsigned int *)(a + 0x17C) |= 0x10000000u;
        } else {
            *(unsigned int *)(a + 0x17C) |= 0x40000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x30000000u;
        }
        *(float *)(a + 0xB0) = 0.0f;
    }
}

void fn_800BFF0C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_8021F48C[];
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE808(void *, float, float);
    extern void *fn_800DD9A0(void *, void *);
    unsigned char *a = actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *player = lbl_802C6280;

    switch (a[0x92]) {
    case 0:
        *(float *)(a + 0xA4) = 0.0f;
        ++a[0x92];
    case 1:
        *(float *)(a + 0xA4) += delta;
        if (*(float *)(a + 0xA4) >= a[0x7D8] * 40.0f)
            ++a[0x92];
        break;
    case 2:
        if (a[0x7D9]) {
            *(float *)(a + 0x60) = 0.0f;
            *(float *)(a + 0x64) = a[0x7D8] * 100.0f + 60.000004f;
            *(float *)(a + 0x68) = *(float *)(player + 0x68) + 700.0f;
            *(float *)(a + 0x70) = 3.1415927f;
            *(float *)(a + 0x6C) = 0.0f;
            *(float *)(a + 0x74) = 0.0f;
        } else {
            *(float *)(a + 0x60) = 0.0f;
            *(float *)(a + 0x64) = -60.000004f - a[0x7D8] * 100.0f + 500.0f;
            *(float *)(a + 0x68) = *(float *)(player + 0x68) + 700.0f;
            *(float *)(a + 0x70) = 3.1415927f;
            *(float *)(a + 0x6C) = 0.0f;
            *(float *)(a + 0x74) = 0.0f;
        }
        *(unsigned int *)(a + 0x8C) &= 0xFFFF6FFFu;
        *(unsigned int *)(a + 0x8C) |= 0x700u;
        *(unsigned int *)(a + 0x8C) &= ~0x10u;
        *(unsigned int *)(a + 0x7A8) &= ~0x10u;
        a[0x277] = 255;
        *(float *)(a + 0x7EC) = 20.0f;
        *(float *)(a + 0x7F0) = 15.0f;
        a[0x2C0] = 0;
        *(float *)(a + 0xA4) = 0.0f;
        fn_80129E1C(actor, 0, 1);
        ++a[0x92];
    case 3:
        fn_800FE808(actor, *(float *)(a + 0x7F0) * delta, *(float *)(a + 0x70));
        fn_800DD9A0(actor, lbl_8021F48C);
        *(float *)(a + 0xAC) += delta;
        if (a[0x2C0] || *(float *)(a + 0xAC) >= 150.0f)
            *(unsigned int *)(a + 0x7A8) |= 0x80000000u;
        break;
    }
    *(float *)(a + 0xB0) += delta;
    if (*(float *)(a + 0xB0) >= 1.0f) {
        if (++*(short *)(a + 0xA2) > 2)
            *(short *)(a + 0xA2) = 0;
        if (*(short *)(a + 0xA2) == 1) {
            *(unsigned int *)(a + 0x17C) &= ~0x40000000u;
            *(unsigned int *)(a + 0x17C) |= 0x20000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x10000000u;
        } else if (*(short *)(a + 0xA2) == 2) {
            *(unsigned int *)(a + 0x17C) &= ~0x60000000u;
            *(unsigned int *)(a + 0x17C) |= 0x10000000u;
        } else {
            *(unsigned int *)(a + 0x17C) |= 0x40000000u;
            *(unsigned int *)(a + 0x17C) &= ~0x30000000u;
        }
        *(float *)(a + 0xB0) = 0.0f;
    }
}
