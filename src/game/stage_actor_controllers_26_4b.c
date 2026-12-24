#include "include_asm.h"

void fn_80070094(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_80219598[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_8019C5C0(void*);
    unsigned char* a = actor;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_80219598[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    }
}

void fn_8007012C(void* actor)
{
}

void fn_80070130(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_80219560[];
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x1704u;
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x2000u;
    fn_800DD9A0(actor, lbl_80219560);
    ++((unsigned char*)actor)[0x90];
}

void fn_80070184(void* actor)
{
    struct Position { float x, y, z; };
    void* parent = *(void**)((unsigned char*)actor + 0x1060);
    void* source = *(void**)((unsigned char*)parent + 0x1060);
    *(struct Position*)((unsigned char*)actor + 0x60) =
        *(struct Position*)((unsigned char*)source + 0x60);
    *(float*)((unsigned char*)actor + 0x64) += 100.0f;
}

void fn_800701C4(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_800701EC(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8C) = 0;
}

void fn_800701F8(void* actor) {
}

void fn_800701FC(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FC370[], lbl_801FC374[], lbl_801FC378[];
    extern void (*lbl_802195B4[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_8019C7CC(void*);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    struct Links { unsigned char pad[0x1060]; void* entries[7]; };
    short i;
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    unsigned short state = *(unsigned short*)(context + 0x52430);
    float dt = *(float*)(context + 0x52484);

    if (state == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (a[0x90] != 0) {
            *(float*)(a + 0x7EC) -= dt * lbl_801FC370[0];
            if (*(float*)(a + 0x7EC) < lbl_801FC374[0]) {
                *(float*)(a + 0x7EC) = lbl_801FC374[0];
            }
            *(float*)(*(unsigned char**)(a + 0x250) + 0x64) +=
                *(float*)(a + 0x7EC) * dt;
            if (*(float*)(*(unsigned char**)(a + 0x250) + 0x64) <= lbl_801FC378[0]) {
                unsigned char* linked = *(unsigned char**)(a + 0x250);
                *(float*)(linked + 0x260) = lbl_801FC378[0];
                *(float*)(linked + 0x64) = lbl_801FC378[0];
                *(int*)(a + 0x7E8) = 0;
                *(float*)(a + 0x7EC) = lbl_801FC378[0];
                *(float*)(a + 0x7F0) = lbl_801FC378[0];
                a[0x7E7] = 0;
            }
        }
        lbl_802195B4[a[0x90]](actor);
        if (*(unsigned int*)(a + 0x7A8) & 1u) {
            *(float*)(a + 0x60) = lbl_801FC378[0];
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C7CC(((struct Links*)actor)->entries[0]);
        for (i = 0; i <= 5; i++) {
            fn_8019C5C0(((struct Links*)actor)->entries[i + 1]);
        }
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80070368(void* actor)
{
}

void fn_8007036C(void* actor)
{
    typedef struct { float x, y, z; } Position;
    typedef struct {
        int id, flags, kind, extra;
        float angle;
        int alpha;
        Position position;
        unsigned int attributes;
        unsigned char flag28, flag29, pad[2];
    } Descriptor;
    typedef struct { Descriptor entries[2]; } Pair;
    typedef struct { Descriptor entries[4]; } Four;
    extern const Pair lbl_801FC37C;
    extern const Four lbl_801FC3D4;
    extern const float lbl_801FC484[], lbl_801FC488[];
    extern void* memset_like();
    extern void* fn_800F4758(void*);
    extern void* fn_8009F350(void*);
    extern void fn_800EA618(void*, void*, int);
    struct { Pair first; Four second; } tables = {lbl_801FC37C, lbl_801FC3D4};
    Four* second = &tables.second;
    Descriptor entry;
    Descriptor base;
    struct Links { unsigned char pad[0x1060]; void* entries[7]; };
    unsigned char* a = actor;
    unsigned char* parent;
    unsigned char* child;
    short i;

    memset_like(&base, 0, sizeof(base));
    base.id = -1;
    base.flags = 0x40007;
    base.kind = 0x2F;
    base.angle = *(float*)(a + 0x70);
    base.alpha = 255;
    base.attributes = 0x202;
    base.flag28 = 255;
    entry = base;
    *(float*)(a + 0x2E8) = lbl_801FC484[0];
    *(unsigned int*)(a + 0x8C) &= ~0x700u;
    entry.position = *(Position*)(a + 0x60);
    *(float*)(a + 0x60) = lbl_801FC488[0];
    *(float*)(a + 0x64) = lbl_801FC488[0];
    *(float*)(a + 0x68) = lbl_801FC488[0];
    *(float*)(a + 0x70) = lbl_801FC488[0];
    *(unsigned int*)(a + 0x8C) &= ~0x40000u;
    parent = fn_800F4758(&entry);
    if (parent) {
        fn_800EA618(a + 0x250, parent, 0);
        *(void**)(a + 0x1060) = parent;
        *(void**)(parent + 0x808) = a;
        for (i = 0; i <= 3; i++) {
            /* Preserve the common table base and original index formation. */
            *((unsigned char*)&tables - -((int)i * 44) + 0x80) = a[0x831];
            child = fn_8009F350(&second->entries[i]);
            if (child) {
                fn_800EA618(child + 0x250, parent, 0);
                ((struct Links*)actor)->entries[i + 1] = child;
            }
        }
        for (i = 0; i <= 1; i++) {
            tables.first.entries[i].flag28 = a[0x831];
            child = fn_8009F350(&tables.first.entries[i]);
            if (child) {
                fn_800EA618(child + 0x250, a, 0);
                ((struct Links*)actor)->entries[i + 5] = child;
            }
        }
        *(unsigned int*)(parent + 0x8C) |= 0x3000u;
        *(Position*)(a + 0x7AC) = *(Position*)(a + 0x60);
        *(unsigned int*)(parent + 0x790) |= 0x202u;
    }
    ++a[0x90];
}

void fn_80070698(void* actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FC48C[], lbl_801FC490[], lbl_801FC494[];
    extern const float lbl_801FC498[], lbl_801FC4A8[], lbl_801FC4AC[];
    extern const float lbl_801FC4B0[], lbl_801FC4B4[], lbl_801FC4B8[];
    extern void* memset_like();
    extern void fn_800FE808(void*, float, float);
    extern void fn_800E9730(void*, float*, int, int);
    extern void fn_80070C50(void*);
    extern void fn_80070BA8(void*);
    Vector delta;
    Vector* movement = &delta;
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    memset_like(movement, 0, sizeof(delta));
    switch (a[0x91]) {
    case 0:
    default:
        break;
    case 1:
        (*(float*)(a + 0x270)) += lbl_801FC48C[0];
        if ((*(float*)(a + 0x270)) > lbl_801FC490[0]) (*(float*)(a + 0x270)) = lbl_801FC490[0];
        fn_800FE808((*(unsigned char**)(a + 0x250)), (*(float*)(a + 0x270)) * dt, *(float*)((*(unsigned char**)(a + 0x250)) + 0x70));
        delta = *(Vector*)(a + 0x268);
        delta.z = (*(float*)(a + 0x270));
        fn_800E9730((*(unsigned char**)(a + 0x304)), (float*)movement, 0, 0);
        if (a[0x95] == 1) *(float*)((*(unsigned char**)(a + 0x250)) + 0x70) = lbl_801FC494[0];
        break;
    case 2:
        switch (a[0x92]) {
        case 0:
            { register float speed asm("fr13") = (*(float*)(a + 0x270));
            register float divisor asm("fr0") = lbl_801FC498[0];
            (*(short*)(a + 0x9C)) = speed / divisor;
            (*(float*)(a + 0xA4)) = speed / (*(short*)(a + 0x9C)); }
            ++a[0x92];
            break;
        case 1:
            (*(float*)(a + 0x6C)) += (*(float*)(a + 0xA4)) * lbl_801FC4A8[0] * lbl_801FC494[0] / lbl_801FC4AC[0];
            (*(float*)(a + 0x270)) -= lbl_801FC498[0];
            if ((*(float*)(a + 0x270)) < lbl_801FC4B0[0]) (*(float*)(a + 0x270)) = lbl_801FC4B0[0];
            if (++(*(short*)(a + 0x9E)) > (*(short*)(a + 0x9C))) {
                (*(short*)(a + 0x9E)) = 0;
                ++a[0x92];
            }
            fn_800FE808((*(unsigned char**)(a + 0x250)), (*(float*)(a + 0x270)) * dt, *(float*)((*(unsigned char**)(a + 0x250)) + 0x70));
            delta = *(Vector*)(a + 0x268);
            delta.z = (*(float*)(a + 0x270));
            fn_800E9730((*(unsigned char**)(a + 0x304)), (float*)movement, 1, 0);
            break;
        case 2:
            (*(float*)(a + 0x6C)) -= (*(float*)(a + 0xA4)) * lbl_801FC4B4[0] * lbl_801FC494[0] / lbl_801FC4AC[0];
            if ((*(float*)(a + 0x6C)) < lbl_801FC4B0[0]) (*(float*)(a + 0x6C)) = lbl_801FC4B0[0];
            if (++(*(short*)(a + 0x9E)) > (*(short*)(a + 0x9C))) {
                (*(short*)(a + 0x9E)) = 0;
                a[0x91] = 0;
                a[0x92] = 0;
            }
            break;
        }
        break;
    case 3:
        switch (a[0x92]) {
        case 0: {
            /* Keep the signed conversion bias in the original FPR. */
            register double conversion_bias asm("fr12") = 4503601774854144.0;
            (*(short*)(a + 0x9C)) = 60;
            (*(float*)(a + 0xA4)) = (*(short*)(a + 0x9C));
            ++a[0x92];
            break;
        }
        case 1:
            (*(float*)(a + 0x6C)) -= (*(float*)(a + 0xA4)) * lbl_801FC4B4[0] * lbl_801FC494[0] / lbl_801FC4AC[0];
            if (++(*(short*)(a + 0x9E)) > (*(short*)(a + 0x9C))) {
                (*(short*)(a + 0x9E)) = 0;
                ++a[0x92];
            }
            fn_800FE808((*(unsigned char**)(a + 0x250)), lbl_801FC4B8[0], *(float*)((*(unsigned char**)(a + 0x250)) + 0x70));
            break;
        case 2:
            (*(float*)(a + 0x6C)) += (*(float*)(a + 0xA4)) * lbl_801FC4B4[0] * lbl_801FC494[0] / lbl_801FC4AC[0];
            if ((*(float*)(a + 0x6C)) > lbl_801FC4B0[0]) (*(float*)(a + 0x6C)) = lbl_801FC4B0[0];
            if (++(*(short*)(a + 0x9E)) > (*(short*)(a + 0x9C))) {
                (*(short*)(a + 0x9E)) = 0;
                ++a[0x92];
            }
            delta = *(Vector*)(a + 0x268);
            delta.z = (*(float*)(a + 0x270));
            fn_800E9730((*(unsigned char**)(a + 0x304)), (float*)movement, 1, 0);
            break;
        case 3:
            delta = *(Vector*)(a + 0x268);
            delta.z = (*(float*)(a + 0x270));
            fn_800E9730((*(unsigned char**)(a + 0x304)), (float*)movement, 1, 0);
            break;
        }
        break;
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x08000000u) == 0) {
        fn_80070C50(actor);
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x08000000u) == 0) {
        fn_80070BA8(actor);
    }
}

void fn_80070B54(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80070B7C(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80070BA4(void* actor)
{
}

void fn_80070BA8(void* actor)
{
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    unsigned char* a = actor;
    if ((fn_8019D630() & 1) == 0) {
        *(float*)(a + 0x60) -= *(float*)(a + 0x7AC);
        *(float*)(a + 0x64) -= *(float*)(a + 0x7B0);
        *(float*)(a + 0x68) -= *(float*)(a + 0x7B4);
        *(float*)(a + 0x7AC) = fn_8019D704();
        *(float*)(a + 0x7B0) = fn_8019D704();
        *(float*)(a + 0x7B4) = fn_8019D704();
        *(float*)(a + 0x60) += *(float*)(a + 0x7AC);
        *(float*)(a + 0x64) += *(float*)(a + 0x7B0);
        *(float*)(a + 0x68) += *(float*)(a + 0x7B4);
    }
}

void fn_80070C50(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    unsigned char* context = lbl_803381B0;
    unsigned char* target = lbl_802C6280;
    void* other = *(void**)(context + 0xC78);
    float dt = *(float*)(context + 0x52484);
    signed char count = 0;

    while (other) {
        if (*(unsigned int*)((unsigned char*)other + 0x30C) ==
                *(unsigned int*)((unsigned char*)actor + 0x304) &&
            *(float*)((unsigned char*)other + 0x64) ==
                *(float*)((unsigned char*)other + 0x2D4)) {
            count++;
        }
        other = *(void**)((unsigned char*)other + 0x784);
    }
    if (*(unsigned int*)(target + 0x30C) ==
            *(unsigned int*)((unsigned char*)actor + 0x304) &&
        *(float*)(target + 0x64) == *(float*)(target + 0x2D4)) {
        count++;
    }
    if (count > 0) {
        if (*(float*)((unsigned char*)actor + 0x64) >
                *(float*)((unsigned char*)actor + 0x7B0) - 6.0f) {
            *(float*)((unsigned char*)actor + 0x64) -= dt * 0.3f;
        }
    } else {
        if (*(float*)((unsigned char*)actor + 0x64) <
                *(float*)((unsigned char*)actor + 0x7B0)) {
            *(float*)((unsigned char*)actor + 0x64) += dt * 0.3f;
        }
    }
}

void fn_80070D30(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_802195D0[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_802195D0[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    fn_800DD4C4(actor);
}

void fn_80070DBC(void* actor)
{
}

void fn_80070DC0(void* actor)
{
    extern void* fn_8009F844(int id);
    extern void fn_800EA618(void*, void*, int);
    void* object;
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    object = fn_8009F844(((unsigned char*)actor)[0x94] - 1);
    fn_800EA618((unsigned char*)actor + 0x250, object, 0);
    ++((unsigned char*)actor)[0x90];
}

void fn_80070E1C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FC4C8[], lbl_801FC4CC[], lbl_801FC4D0[], lbl_801FC4D4[];
    extern const float lbl_801FC4D8[], lbl_801FC4DC[], lbl_801FC4E0[], lbl_801FC4E4[];
    extern const float lbl_801FC4E8[], lbl_801FC4EC[];
    unsigned char* a = actor;
    switch (a[0x91]) {
    case 0:
        if (*(unsigned int*)(lbl_803381B0 + 0x118) & 0x8000u) a[0x91] = 1;
        if ((*(unsigned char**)(a + 0x250))[0x95] == 0) {
            if (*(unsigned int*)(lbl_803381B0 + 0x118) & 0x100u) a[0x91] = 1;
        } else if ((*(unsigned char**)(a + 0x250))[0x95] == 1) {
            if (*(unsigned int*)(lbl_803381B0 + 0x118) & 0x80u) a[0x91] = 1;
        }
        break;
    case 1:
        switch (a[0x92]) {
        case 0:
            *(float*)(a + 0x270) = lbl_801FC4C8[0];
            ++a[0x92];
            break;
        case 1:
            if (a[0x95] == 1) {
                *(float*)(a + 0x74) -= *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
                if (*(float*)(a + 0x74) < lbl_801FC4D4[0]) {
                    *(float*)(a + 0x270) /= lbl_801FC4D8[0];
                    ++a[0x92];
                }
            } else {
                *(float*)(a + 0x74) += *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
                if (*(float*)(a + 0x74) > lbl_801FC4CC[0]) {
                    *(float*)(a + 0x270) /= lbl_801FC4D8[0];
                    ++a[0x92];
                }
            }
            break;
        case 2:
            *(float*)(a + 0x270) -= lbl_801FC4DC[0];
            if (a[0x95] == 1) {
                *(float*)(a + 0x74) += *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
            } else {
                *(float*)(a + 0x74) -= *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
            }
            if (*(float*)(a + 0x270) < lbl_801FC4E0[0]) ++a[0x92];
            break;
        case 3:
            *(float*)(a + 0x270) += lbl_801FC4E4[0];
            if (a[0x95] == 1) {
                *(float*)(a + 0x74) -= *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
                if (*(float*)(a + 0x74) < lbl_801FC4D4[0]) {
                    ++*(short*)(a + 0x9C);
                    *(float*)(a + 0x270) *= lbl_801FC4E8[0];
                    --a[0x92];
                }
            } else {
                *(float*)(a + 0x74) += *(float*)(a + 0x270) * lbl_801FC4CC[0] / lbl_801FC4D0[0];
                if (*(float*)(a + 0x74) > lbl_801FC4CC[0]) {
                    ++*(short*)(a + 0x9C);
                    *(float*)(a + 0x270) *= lbl_801FC4E8[0];
                    --a[0x92];
                }
            }
            if (*(short*)(a + 0x9C) > 2) {
                *(float*)(a + 0x270) = lbl_801FC4E0[0];
                a[0x92] = 0;
                *(short*)(a + 0x9C) = 0;
                *(short*)(a + 0x9E) = 60;
                ++a[0x91];
            }
            break;
        }
        break;
    case 2:
        if (--*(short*)(a + 0x9E) < 0) {
            if (a[0x95] == 1) {
                *(float*)(a + 0x74) += lbl_801FC4EC[0];
                if (*(float*)(a + 0x74) > lbl_801FC4E0[0]) {
                    a[0x91] = 0;
                    *(unsigned int*)(lbl_803381B0 + 0x118) &= ~0x8000u;
                }
            } else {
                *(float*)(a + 0x74) -= lbl_801FC4EC[0];
                if (*(float*)(a + 0x74) < lbl_801FC4E0[0]) {
                    a[0x91] = 0;
                    *(unsigned int*)(lbl_803381B0 + 0x118) &= ~0x8000u;
                }
            }
            if ((*(unsigned char**)(a + 0x250))[0x95] == 0) {
                *(unsigned int*)(lbl_803381B0 + 0x118) &= ~0x100u;
            }
            if ((*(unsigned char**)(a + 0x250))[0x95] == 1) {
                *(unsigned int*)(lbl_803381B0 + 0x118) &= ~0x80u;
            }
        }
        break;
    }
}

void fn_800711C4(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_800711EC(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80071214(void* actor) {
}

void fn_80071218(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_80219694[])(void*);
    extern const float lbl_801FC4F0[];
    extern void fn_800A28EC(void*, int);
    extern void fn_8019C7CC(void*);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    short i;
    unsigned char* a = actor;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_80219694[a[0x90]](actor);
        if (*(unsigned int*)(a + 0x7A8) & 1) {
            *(float*)(a + 0x60) = lbl_801FC4F0[0];
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        void** children = (void**)(a + 0x1060);
        fn_8019C7CC(children[0]);
        i = 0;
        do {
            int next = i + 1;
            fn_8019C5C0(children[next]);
            i = next;
        } while (i <= 3);
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80071300(void* actor)
{
}

void fn_80071304(void* actor)
{
    typedef struct { unsigned int words[10]; unsigned char flag28, flag29, pad[2]; } Descriptor;
    typedef struct { Descriptor entries[4]; } Descriptors;
    extern const Descriptors lbl_801FC4F4;
    extern unsigned char lbl_802230B8[];
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void* fn_8009F350(void*);
    extern void fn_800EA618(void*, void*, int);
    extern void fn_8019C7CC(void*);
    extern int fn_80192A6C(void);
    Descriptors descriptors = lbl_801FC4F4;
    struct Links { unsigned char pad[0x1060]; void* entries[5]; };
    unsigned char* a = actor;
    unsigned char* parent;
    unsigned char* child;
    short i;
    float angle;
    *(unsigned int*)(a + 0x8C) &= ~0x300u;
    angle = *(float*)(a + 0x70);
    parent = fn_800F47C8(-1, 0x40003, 0x2F, 0, 0.0f, 255,
                         *(float*)(a + 0x60), *(float*)(a + 0x64), *(float*)(a + 0x68),
                         *(int*)(a + 0x790), a[0x794]);
    if (parent) {
        *(unsigned int*)(a + 0x8C) &= ~0x40000u;
        *(float*)(a + 0x60) = 0.0f;
        *(float*)(a + 0x64) = 0.0f;
        *(float*)(a + 0x68) = 0.0f;
        *(float*)(a + 0x70) = 0.0f;
        parent[0x794] = a[0x794];
        *(unsigned short*)(parent + 0x9C) = *(unsigned short*)(a + 0x9C);
        fn_800EA618(a + 0x250, parent, 0);
        *(void**)(a + 0x1060) = parent;
        *(void**)(parent + 0x808) = a;
        for (i = 0; i <= 3; i++) {
            Descriptor* entry = &descriptors.entries[i];
            entry->flag29 = a[0x794];
            entry->flag28 = a[0x831];
            child = fn_8009F350(entry);
            if (child) {
                fn_800EA618(child + 0x250, parent, 0);
                ((struct Links*)actor)->entries[i + 1] = child;
            }
        }
        *(float*)(parent + 0x70) = *(float*)(parent + 0x194) = angle;
    } else {
        *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
        fn_8019C7CC(0);
        return;
    }
    a[0x90] = 1;
    if (a[0x95] == 1 || a[0x95] == 2) {
        a[0x91] = 1;
        *(unsigned int*)(a + 0x8C) |= 0x800000u;
        *(unsigned int*)(*(unsigned char**)(a + 0x1060) + 0x8C) |= 0x800000u;
    }
    a[0x2BF] = 1;
    {
        typedef struct { unsigned char pad[0x1C]; unsigned char rows[4][0x38]; } Table;
        a[0x2AC] = ((Table*)lbl_802230B8)->rows[fn_80192A6C()][0];
    }
    a[0x2B4] = *(unsigned short*)(a + 0x98) % 3;
}

void fn_8007152C(void* actor)
{
    typedef struct { float x, y, z; } Vector;
    struct Links { unsigned char pad[0x1060]; unsigned char* entries[5]; };
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_802195EC[], lbl_80219624[], lbl_8021965C[];
    extern const float lbl_801FC5A8[], lbl_801FC5AC[], lbl_801FC5B0[], lbl_801FC5B4[];
    extern const float lbl_801FC5B8[], lbl_801FC5BC[], lbl_801FC5C0[], lbl_801FC5C4[];
    extern const float lbl_801FC5C8[], lbl_801FC5CC[], lbl_801FC5D0[];
    extern const float lbl_801FC5E0[], lbl_801FC5E4[], lbl_801FC5F0[];
    extern const double lbl_801FC5E8[];
    extern void* memset_like();
    extern void* fn_800DD9A0(void*, void*);
    extern float fn_8019D704(void);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_800FE8D8(void*, int, int, int, int);
    extern void fn_800FE808(void*, float, float);
    extern int fn_80129D10(int, int);
    extern int fn_80189E50(int, float*);
    extern double func_801B527C(double);
    Vector delta;
    Vector* movement = &delta;
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    unsigned char* hit;
    unsigned char* target;
    unsigned char* other;
    int blocked, near;
    signed char i;

    memset_like(movement, 0, sizeof(delta));
    hit = a + 0x5E8;
    blocked = 0;
    target = lbl_802C6280;
    near = 0;
    switch (a[0x91]) {
    case 0:
        *(float*)(a + 0x270) = lbl_801FC5A8[0];
        break;
    case 1:
        switch (a[0x92]) {
        case 0:
            ++a[0x92];
            break;
        case 1:
            *(unsigned int*)(a + 0x8C) &= ~0x800000u;
            *(unsigned int*)(*(unsigned char**)(a + 0x1060) + 0x8C) &= ~0x800000u;
            *(float*)(*(unsigned char**)(a + 0x1060) + 0x218) = lbl_801FC5AC[0];
            a[0x92] = 2;
            break;
        case 2:
            fn_800DD9A0(actor, lbl_802195EC);
            fn_800DD9A0(actor, lbl_80219624);
            fn_800DD9A0(actor, lbl_8021965C);
            *(float*)(a + 0x270) += dt * lbl_801FC5B0[0];
            if (*(float*)(a + 0x270) > lbl_801FC5B4[0]) {
                *(float*)(a + 0x270) = lbl_801FC5B4[0];
            }
            delta.x = fn_8019D704();
            delta.y = fn_8019D704();
            delta.z = fn_8019D704();
            *(Vector*)(a + 0x60) = delta;
            if (*(short*)(hit + 0x100) != 0) blocked = 1;
            other = *(unsigned char**)(lbl_803381B0 + 0xC78);
            while (other) {
                if (other[0x94] == 0x2A &&
                    *(unsigned short*)(other + 0x98) != *(unsigned short*)(a + 0x98)) {
                    delta.z = *(float*)(*(unsigned char**)(a + 0x250) + 0x68) -
                              *(float*)(*(unsigned char**)(other + 0x250) + 0x68);
                    if (a[0x95] == 1 && delta.z > lbl_801FC5B8[0] && delta.z < lbl_801FC5A8[0]) blocked = 1;
                    if (a[0x95] == 2 && delta.z < lbl_801FC5BC[0] && delta.z > lbl_801FC5A8[0]) blocked = 1;
                }
                other = *(unsigned char**)(other + 0x784);
            }
            if (blocked) {
                *(short*)(a + 0x9C) = 0;
                *(short*)(a + 0x9E) = 10;
                fn_800FE8C0(actor, 1, 2);
            }
            delta.z = *(float*)(*(unsigned char**)(a + 0x250) + 0x68) -
                      *(float*)(target + 0x68);
            if (a[0x95] == 1 && delta.z > lbl_801FC5B8[0] && delta.z < lbl_801FC5A8[0]) near = 1;
            if (a[0x95] == 2 && delta.z < lbl_801FC5BC[0] && delta.z > lbl_801FC5A8[0]) near = 1;
            if (++*(short*)(a + 0xA2) > 20) {
                if (near) fn_80129D10(1, 9);
                *(short*)(a + 0xA2) = 0;
            }
            if (a[0x95] == 2 &&
                fn_80189E50(24, (float*)(*(unsigned char**)(a + 0x250) + 0x19C))) {
                *(unsigned int*)(a + 0xA14) |= 0x80000000u;
            }
            if (a[0x95] == 1 &&
                *(float*)(*(unsigned char**)(a + 0x250) + 0x18C) > lbl_801FC5C0[0]) {
                *(unsigned int*)(a + 0xA14) |= 0x80000000u;
            }
            if (*(int*)(a + 0xA14) < 0) {
                if (a[0x95] == 2) {
                    *(unsigned int*)(a + 0x7A8) |= 1u;
                    if (*(float*)(*(unsigned char**)(a + 0x250) + 0x70) < lbl_801FC5C4[0]) {
                        *(float*)(*(unsigned char**)(a + 0x250) + 0x70) += dt * lbl_801FC5C8[0];
                    }
                }
                if (a[0x277] > 1) {
                    *(unsigned int*)(a + 0x8C) |= 0x10u;
                    if (a[0x95] == 2) {
                        a[0x277] = *(float*)(*(unsigned char**)(a + 0x250) + 0x184) /
                                   lbl_801FC5CC[0] + lbl_801FC5D0[0];
                    }
                    if (a[0x95] == 1) a[0x277] -= 2;
                    if (a[0x277] <= 2) a[0x277] = 0;
                    for (i = 0; i <= 3; i++) {
                        *(unsigned int*)(((struct Links*)a)->entries[i + 1] + 0x8C) |= 0x10u;
                        ((struct Links*)a)->entries[i + 1][0x277] = a[0x277];
                    }
                }
            }
            if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x01000000u) {
                if (a[0x95] == 1) {
                    if (fn_80189E50(2, (float*)(*(unsigned char**)(a + 0x250) + 0x19C))) {
                        *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
                    }
                } else if (a[0x95] == 2) {
                    if (fn_80189E50(1, (float*)(*(unsigned char**)(a + 0x250) + 0x19C)) ||
                        ((*(float*)(*(unsigned char**)(a + 0x250) + 0x60) < lbl_801FC5A8[0] ?
                         -*(float*)(*(unsigned char**)(a + 0x250) + 0x60) :
                          *(float*)(*(unsigned char**)(a + 0x250) + 0x60)) > lbl_801FC5BC[0])) {
                        *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
                    }
                }
            }
            break;
        }
        break;
    case 2:
        switch (a[0x92]) {
        case 0:
            ++a[0x92];
            break;
        case 1: {
            /* The saved float participates in the double math-call result. */
            double roll = *(float*)(a + 0x6C);
            *(float*)(a + 0x6C) = roll +
                func_801B527C((*(short*)(a + 0x9C) * lbl_801FC5E0[0]) /
                             lbl_801FC5E4[0]) * lbl_801FC5E8[0];
            *(short*)(a + 0x9C) += *(short*)(a + 0x9E);
            if (*(short*)(a + 0x9C) > 360) {
                *(short*)(a + 0x9C) -= 360;
                *(short*)(a + 0x9E) += 10;
                if (*(short*)(a + 0x9E) > 29) {
                    *(float*)(a + 0x6C) = lbl_801FC5A8[0];
                    fn_800FE8D8(actor, 1, 1, 2, 0);
                }
            }
            *(float*)(a + 0x270) -= dt * lbl_801FC5F0[0];
            if (*(float*)(a + 0x270) < lbl_801FC5A8[0]) {
                *(float*)(a + 0x270) = lbl_801FC5A8[0];
            }
            break;
        }
        }
        break;
    }
    delta = *(Vector*)(a + 0x268);
    delta.z = *(float*)(a + 0x270) * dt;
    fn_800FE808(*(unsigned char**)(a + 0x250), delta.z,
               *(float*)(*(unsigned char**)(a + 0x250) + 0x70));
}

void fn_80071BD4(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80071BFC(void* actor) {
}

void fn_80071C00(void* actor)
{
}

void fn_80071C04(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_80219790[])(void*);
    extern unsigned char lbl_802196B0[];
    extern void fn_800A28EC(void*, int);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_80219790[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a[0x90] <= 1) {
        fn_800DD9A0(actor, lbl_802196B0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80071CC4(void* actor)
{
}

void fn_80071CC8(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_802196E8[];
    fn_800DD9A0(actor, lbl_802196E8);
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
    ++((unsigned char*)actor)[0x90];
}

void fn_80071D1C(void* actor) {
    extern int fn_80071E88(void* actor);
    if (((unsigned char*)actor)[0x91] == 1) {
        fn_80071E88(actor);
    }
}

void fn_80071D48(void* actor)
{
    extern int fn_80071E88(void*);
    extern void fn_800FE8C0(void*, int, int);
    switch (((unsigned char*)actor)[0x92]) {
    case 0:
        ++((unsigned char*)actor)[0x92];
        break;
    case 1:
        if (fn_80071E88(actor) != 0) {
            fn_800FE8C0(actor, 1, 1);
        }
        break;
    }
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
}

void fn_80071DC0(void* actor)
{
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_80005378(int, int, float);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_80219758[];
    extern const float lbl_801FC5F8[];
    extern const float lbl_801FC5FC[];
    extern const float lbl_801FC600[];
    float position[3];
    void* effect;

    fn_800067D0(*(signed char*)((unsigned char*)actor + 0x794),
                *(unsigned int*)((unsigned char*)actor + 0x8C) & 0x80000u,
                (unsigned char*)actor + 0x60, (unsigned char*)actor + 0x6C,
                0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float*)((unsigned char*)effect + 0x9C) = lbl_801FC5F8[0];
        *(float*)((unsigned char*)effect + 0x98) = lbl_801FC5FC[0];
    }
    fn_80005378(2, 40, lbl_801FC600[0]);
    fn_800DD9A0(actor, lbl_80219758);
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
    fn_800FE8C0(actor, 0, 0);
}

void fn_80071E84(void* actor)
{
}

int fn_80071E88(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* a = actor;
    float limit = *(float*)(a + 0x2D4) + 80.0f;
    if (*(float*)(a + 0x64) > limit) {
        *(float*)(a + 0x26C) += 0.8f;
        *(float*)(a + 0x64) -= *(float*)(a + 0x26C);
        return 0;
    }
    *(float*)(a + 0x64) = limit;
    *(float*)(a + 0x26C) = 0.0f;
    fn_800FE8C0(actor, 3, 0);
    return 1;
}

void fn_80071F08(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_802197AC[])(void*);
    extern const float lbl_801FC610[];
    extern unsigned char lbl_802197C8[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;

    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            lbl_802197AC[a[0x90]](actor);
        } else {
            a[0x830] = 0;
        }
        if (*(unsigned int*)(a + 0x7A8) & 1u) {
            *(float*)(a + 0x60) = lbl_801FC610[0];
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int*)(a + 0x8C) & 4u) && a[0x95] <= 7) {
            fn_800DD9A0(actor, lbl_802197C8);
        }
        fn_800DD4C4(actor);
    }
}

void fn_8007200C(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* work = (unsigned char*)actor + 0x5E8;
    if (*(short*)(work + 0x102) != 0) {
        unsigned char* record = *(unsigned char**)(work + 0xC0);
        unsigned int flags = *(unsigned int*)(record + 0x38);
        if (flags & 0x880u) {
            fn_800FE8C0(actor, 2, 7);
        } else if (flags & 0x40u) {
            fn_800FE8C0(actor, 2, 6);
        } else if (flags & 0x10u) {
            fn_800FE8C0(actor, 2, 5);
        } else {
            fn_800FE8C0(actor, 2, 4);
        }
    }
}

void fn_80072094(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_80219800[];
    extern const float lbl_801FC614[], lbl_801FC618[], lbl_801FC61C[];
    extern const float lbl_801FC620[], lbl_801FC624[], lbl_801FC628[], lbl_801FC62C[];
    extern void* fn_800DD9A0(void*, void*);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void*, void*, int);
    unsigned char* a = actor;
    unsigned char* child;

    *(unsigned int*)(a + 0x8C) &= ~0x700u;
    *(unsigned int*)(a + 0x8C) &= ~0x8000u;
    *(unsigned int*)(a + 0x8C) |= 0x901010u;
    *(unsigned int*)(a + 0x5E4) |= 0x80u;
    *(float*)(a + 0x2E8) = lbl_801FC614[0];
    fn_800DD9A0(actor, lbl_80219800);
    *(short*)(a + 0xFAC) = 5000;
    *(float*)(a + 0x7B0) = *(float*)(a + 0x7AC) = lbl_801FC618[0];
    if (a[0x95] == 1) {
        *(float*)(a + 0x7B4) = lbl_801FC61C[0];
    } else {
        *(float*)(a + 0x7B4) = lbl_801FC620[0];
    }
    a[0x796] = 0;
    if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) && lbl_803381B0[0x52453]) {
        *(unsigned int*)(a + 0x8C) |= 4u;
        a[0x277] = 255;
        *(float*)(a + 0x7B4) = lbl_801FC624[0];
    } else {
        a[0x277] -= 25;
        if (a[0x277] <= 25) {
            *(unsigned int*)(a + 0x8C) &= ~4u;
        }
        *(float*)(a + 0x7B4) += lbl_801FC628[0];
        if (*(float*)(a + 0x7B4) > lbl_801FC620[0]) {
            *(float*)(a + 0x7B4) = lbl_801FC620[0];
        }
    }
    fn_800E348C(a, 0, 0, 1, 0);
    if (!((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) && lbl_803381B0[0x52453])) {
        *(unsigned int*)(a + 0x8C) &= ~4u;
    }
    fn_800FE8C0(actor, 1, 0);
    child = fn_800F47C8(-1, 7, 0xBF, 0, 0.0f, 255,
                        0.0f, 0.0f, lbl_801FC62C[0], 0x202, 0);
    if (child) {
        fn_800EA618(child + 0x250, actor, 0);
        *(float*)(child + 0x78) *= 2.0f;
        *(float*)(child + 0x7C) *= 2.0f;
        *(float*)(child + 0x80) *= 2.0f;
    }
    *(short*)(a + 0x7F4) = *(short*)(a + 0x7F6) = 4;
}

void fn_800722A0(void* actor)
{
    typedef struct { float x, y, z; } Vector;
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern unsigned char lbl_80219950[], lbl_80219838[], lbl_80219870[], lbl_802198A8[];
    extern int fn_800E36CC(unsigned char*);
    extern void fn_800F89C4(float*, void*);
    extern void fn_801C8A50(float*, float*, float*);
    extern float fn_800E90A4(float*, float*);
    extern void* fn_800C503C(int, int, void*, int);
    extern void fn_8019CAC0(void*);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern void* fn_800DD9A0(void*, void*);
    float matrix[12];
    float vector[3];
    Vector rotation;
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* effect;
    unsigned char* context;
    unsigned char* hit;
    unsigned int flags;
    /* Frame step; reused below for the squared sweep distance. */
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    fn_800E36CC(a);
    if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) && lbl_803381B0[0x52453]) {
        *(unsigned int*)(a + 0x8C) |= 4u;
        a[0x277] = 255;
        *(float*)(a + 0x7B4) = 2.0f;
    } else {
        a[0x277] -= 25;
        if (a[0x277] <= 25) {
            *(unsigned int*)(a + 0x8C) &= ~4u;
        }
        *(float*)(a + 0x7B4) += 6.4f;
        if (*(float*)(a + 0x7B4) > 180.0f) {
            *(float*)(a + 0x7B4) = 180.0f;
        }
    }

    rotation = *(Vector*)(a + 0x6C);
    fn_800F89C4(matrix, &rotation);
    fn_801C8A50(matrix, (float*)(a + 0x7AC), vector);
    context = lbl_803381B0;
    *(float*)(a + 0x60) += vector[0];
    *(float*)(a + 0x64) += vector[1];
    *(float*)(a + 0x68) += vector[2];
    if ((*(unsigned int*)(context + 0xAA4) & 0x40000000u) && context[0x52453]) {
        *(float*)(a + 0xA4) += dt / 10.0f;
        a[0x92] = 1;
    } else {
        *(float*)(a + 0xA4) += dt;
        a[0x92] = 0;
    }
    context = lbl_803381B0;
    *(float*)(a + 0xA8) += dt;
    if ((*(unsigned int*)(context + 0xAA4) & 0x40000000u) && context[0x52453]) {
        if (!*(void**)(a + 0xFE0)) {
            effect = fn_800C503C(0x29F, 1, *(void**)(a + 0x84), 0);
            if (effect) {
                *(unsigned int*)(effect + 0xD0) |= 0x4000u;
                *(unsigned int*)(effect + 0x10C) = 0x01040100u;
                *(float*)(effect + 0xB4) = 120.0f;
                if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                    *(float*)(effect + 0x98) = 2.2f;
                }
                else {
                    *(float*)(effect + 0x98) = 1.2f;
                }
                if (*(float*)(a + 0x6C) < 0.0f) {
                    *(float*)(effect + 0x7C) = -*(float*)(a + 0x6C);
                }
                else {
                    *(float*)(effect + 0x7C) = 6.2831855f - *(float*)(a + 0x6C);
                }
                while (*(float*)(effect + 0x7C) >= 3.1415927f) {
                    *(float*)(effect + 0x7C) -= 6.2831855f;
                }
                while (*(float*)(effect + 0x7C) <= -3.1415927f) {
                    *(float*)(effect + 0x7C) += 6.2831855f;
                }
                *(short*)(effect + 0xD4) = -1;
            }
            *(void**)(a + 0xFE0) = effect;
        }
        if (*(float*)(a + 0xA8) >= 3.5f) {
            effect = fn_800C503C(0x2A0, 1, *(void**)(a + 0x84), 0);
            if (effect) {
                *(unsigned int*)(effect + 0xD0) |= 0x4000u;
                *(unsigned int*)(effect + 0x10C) = 0x01040100u;
                *(float*)(effect + 0xB4) = 100.0f;
                if (*(float*)(a + 0x6C) < 0.0f) {
                    *(float*)(effect + 0x7C) = -*(float*)(a + 0x6C);
                }
                else {
                    *(float*)(effect + 0x7C) = 6.2831855f - *(float*)(a + 0x6C);
                }
                while (*(float*)(effect + 0x7C) >= 3.1415927f) {
                    *(float*)(effect + 0x7C) -= 6.2831855f;
                }
                while (*(float*)(effect + 0x7C) <= -3.1415927f) {
                    *(float*)(effect + 0x7C) += 6.2831855f;
                }
                if (a[0x7D0] == 0) {
                    fn_80129E1C(actor, 0, 0);
                }
                a[0x7D0] = (a[0x7D0] + 1) & 3;
            }
            *(float*)(a + 0xA8) = 0.0f;
        }
    } else if (*(void**)(a + 0xFE0)) {
        fn_8019CAC0(*(void**)(a + 0xFE0));
        *(void**)(a + 0xFE0) = 0;
    }

    if (*(float*)(a + 0xA4) >= 30.0f) {
        fn_800FE8C0(actor, 3, 0);
    } else if (*(float*)(a + 0x64) >= *(float*)(a + 0x2E0) || (*(unsigned int*)(a + 0x174) & 0x20u)) {
        fn_800FE8C0(actor, 5, 0);
    } else if ((*(unsigned int*)(a + 0x2FC) & 0xFF000000u) != 0x7F000000u &&
    *(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + *(float*)(a + 0x5A4)) {
        fn_800FE8C0(actor, 5, 0);
    }

    if (a[0x95] == 8) {
        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
            flags = 0x28032000;
        }
        else {
            flags = 0x08032000;
        }
        if (a[0x2C0] == 0 || (a[0x94] == 0x2F || a[0x94] == 0xD6)) {
            if (*(unsigned int*)(a + 0x8C) & 4u) {
                hit = fn_800FE970(target, actor, 0, 0, 20.0f, flags, 20);
                if (hit) {
                    *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                        hit[0x3F] <<= 1;
                    }
                }
            } else {
                dt = fn_800E90A4((float*)(a + 0x60), (float*)(a + 0x25C));
                vector[0] = 0.0f;
                vector[1] = 0.0f;
                vector[2] = -70.0f;
                hit = fn_800FE970(target, actor, 0, vector, 60.0f, flags, 20);
                if (hit) {
                    *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                        *(signed char*)(hit + 0x3F) *= 5;
                    }
                }
                if (dt > 22500.0f) {
                    vector[2] = -130.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, flags, 20);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                            *(signed char*)(hit + 0x3F) *= 5;
                        }
                    }
                    vector[2] = -190.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, flags, 20);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                            *(signed char*)(hit + 0x3F) *= 5;
                        }
                    }
                }
                if (dt > 40000.0f) {
                    vector[2] = -250.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, flags, 20);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                            *(signed char*)(hit + 0x3F) *= 5;
                        }
                    }
                    vector[2] = -310.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, flags, 20);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
                            *(signed char*)(hit + 0x3F) *= 5;
                        }
                    }
                }
            }
        } else {
            fn_800FE8C0(actor, 3, 0);
        }
    } else {
        if (a[0x94] == 0x2F || a[0x94] == 0xD6) {
            if (*(unsigned int*)(a + 0x8C) & 4u) {
                hit = fn_800FE970(target, actor, 0, 0, 20.0f, 0x28032000, 100);
                if (hit) {
                    *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                }
            } else {
                dt = fn_800E90A4((float*)(a + 0x60), (float*)(a + 0x25C));
                vector[0] = 0.0f;
                vector[1] = 0.0f;
                vector[2] = -70.0f;
                hit = fn_800FE970(target, actor, 0, vector, 60.0f, 0x28032000, 100);
                if (hit) {
                    *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                }
                if (dt > 22500.0f) {
                    vector[2] = -130.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, 0x28032000, 100);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    }
                    vector[2] = -190.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, 0x28032000, 100);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    }
                }
                if (dt > 40000.0f) {
                    vector[2] = -250.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, 0x28032000, 100);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    }
                    vector[2] = -310.0f;
                    hit = fn_800FE970(target, actor, 0, vector, 60.0f, 0x28032000, 100);
                    if (hit) {
                        *(unsigned int*)(hit + 0x5C) |= 0x10000u;
                    }
                }
            }
        }
        if (a[0x797] == 0) {
            if (a[0x796]) {
                fn_800FE8C0(actor, 3, 0);
            }
            else if (*(unsigned int*)(a + 0x8C) & 4u) {
                hit = fn_800DD9A0(actor, lbl_80219950);
                if (a[0x94] != 0x2D && hit) {
                    hit[0x3F] <<= 1;
                }
            } else {
                dt = fn_800E90A4((float*)(a + 0x60), (float*)(a + 0x25C));
                hit = fn_800DD9A0(actor, lbl_80219838);
                if (a[0x94] != 0x2D && hit) {
                    hit[0x3F] <<= 1;
                }
                if (dt > 4900.0f) {
                    hit = fn_800DD9A0(actor, lbl_80219870);
                    if (a[0x94] != 0x2D && hit) {
                        hit[0x3F] <<= 1;
                    }
                }
                if (dt > 19600.0f) {
                    hit = fn_800DD9A0(actor, lbl_802198A8);
                    if (a[0x94] != 0x2D && hit) {
                        hit[0x3F] <<= 1;
                    }
                }
            }
        }
    }
}

void fn_80072D74(void* actor)
{
    extern const float lbl_801FC694[], lbl_801FC698[], lbl_801FC69C[];
    extern const float lbl_801FC6A0[], lbl_801FC6A4[], lbl_801FC6A8[], lbl_801FC6AC[];
    extern const float lbl_801FC6B0[], lbl_801FC6B4[], lbl_801FC6B8[], lbl_801FC6BC[];
    extern unsigned char lbl_802C6280[];
    extern void fn_8019CAC0(void*);
    extern void* fn_800C503C(int, int, void*, int);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* a = actor;
    unsigned char* effect;

    switch (a[0x91]) {
    case 0:
        if (*(float*)(a + 0x828) > *(float*)(a + 0x68))
            *(float*)(a + 0x6C) = lbl_801FC694[0];
        else
            *(float*)(a + 0x6C) = lbl_801FC698[0];
        break;
    case 1:
        *(float*)(a + 0x6C) = lbl_801FC69C[0];
        break;
    case 2: case 3: case 4:
        if (*(float*)(a + 0x828) > *(float*)(a + 0x68))
            *(float*)(a + 0x6C) = lbl_801FC6A0[0];
        else
            *(float*)(a + 0x6C) = lbl_801FC6A4[0];
        break;
    case 5:
        if (*(float*)(a + 0x828) > *(float*)(a + 0x68))
            *(float*)(a + 0x6C) = lbl_801FC694[0];
        else
            *(float*)(a + 0x6C) = lbl_801FC698[0];
        break;
    case 6:
        *(float*)(a + 0x6C) = lbl_801FC69C[0];
        break;
    case 7:
        if (*(float*)(a + 0x828) > *(float*)(a + 0x68))
            *(float*)(a + 0x6C) = lbl_801FC6A8[0];
        else
            *(float*)(a + 0x6C) = lbl_801FC6AC[0];
        break;
    }
    while (*(float*)(a + 0x6C) >= lbl_801FC694[0])
        *(float*)(a + 0x6C) -= lbl_801FC6B0[0];
    while (*(float*)(a + 0x6C) <= lbl_801FC6B4[0])
        *(float*)(a + 0x6C) += lbl_801FC6B0[0];
    *(float*)(a + 0xA4) = lbl_801FC698[0];
    a[0x95] = 8;
    a[0x830] = 0;
    a[0x796] = 0;
    a[0x274] = 255;
    a[0x275] = 128;
    *(void**)(a + 0x7A4) = lbl_802C6280;
    a[0x276] = 128;
    a[0x277] = 255;
    if (*(void**)(a + 0xFE0)) fn_8019CAC0(*(void**)(a + 0xFE0));
    effect = fn_800C503C(0x29F, 1, *(void**)(a + 0x84), 0);
    if (effect) {
        *(unsigned int*)(effect + 0xD0) |= 0x4000u;
        *(unsigned int*)(effect + 0x10C) = 0x01040100u;
        *(float*)(effect + 0xB4) = lbl_801FC6B8[0];
        *(float*)(effect + 0x98) = lbl_801FC6BC[0];
        if (*(float*)(a + 0x6C) < lbl_801FC698[0])
            *(float*)(effect + 0x7C) = -*(float*)(a + 0x6C);
        else
            *(float*)(effect + 0x7C) = lbl_801FC6B0[0] - *(float*)(a + 0x6C);
        while (*(float*)(effect + 0x7C) >= lbl_801FC694[0])
            *(float*)(effect + 0x7C) -= lbl_801FC6B0[0];
        while (*(float*)(effect + 0x7C) <= lbl_801FC6B4[0])
            *(float*)(effect + 0x7C) += lbl_801FC6B0[0];
        *(short*)(effect + 0xD4) = -1;
    }
    *(void**)(a + 0xFE0) = effect;
    fn_800FE8C0(actor, 1, 0);
}

void fn_8007306C(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
}

void fn_8007307C(void* actor)
{
}

void fn_80073080(void* actor)
{
    extern void* fn_800C513C(int, int, void*);
    extern int fn_8019D630(void);
    extern int fn_80129E1C(void*, int, int);
    extern int fn_800DEAA8(float*, float*, float*, float*, float*, float*, int);
    extern const float lbl_801FC6C0[], lbl_801FC6C4[], lbl_801FC6C8[], lbl_801FC6CC[];
    float position[3], p1[3], p2[3], p3[3];
    unsigned char* a = actor;
    unsigned char* effect;

    if (*(unsigned int*)(a + 0x174) & 0x20u) {
        effect = fn_800C513C(0x12A, 1, a + 0x19C);
        if (effect) {
            *(unsigned int*)(effect + 0xD0) |= 0x2000u;
            *(float*)(effect + 0x9C) = lbl_801FC6C0[0];
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(actor, 2, 0);
        } else {
            fn_80129E1C(actor, 3, 0);
        }
    } else if (*(float*)(a + 0x64) >= *(float*)(a + 0x2E0)) {
        *(float*)(a + 0x260) = *(float*)(a + 0x2E0);
        *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
        p1[0] = lbl_801FC6C4[0];
        p1[1] = *(float*)(a + 0x2E0);
        p1[2] = lbl_801FC6C4[0];
        p2[0] = lbl_801FC6C8[0];
        p2[1] = *(float*)(a + 0x2E0);
        p2[2] = lbl_801FC6C4[0];
        p3[0] = lbl_801FC6C4[0];
        p3[1] = *(float*)(a + 0x2E0);
        p3[2] = lbl_801FC6C8[0];
        fn_800DEAA8((float*)(a + 0x19C), (float*)(a + 0x1C0), p1, p2, p3, position, 1);
        effect = fn_800C513C(0x12A, 1, position);
        if (effect) {
            *(unsigned int*)(effect + 0xD0) |= 0x2000u;
            *(float*)(effect + 0x9C) = lbl_801FC6C0[0];
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(actor, 2, 0);
        } else {
            fn_80129E1C(actor, 3, 0);
        }
    } else if (*(float*)(a + 0x2D4) > lbl_801FC6CC[0]) {
        p1[0] = lbl_801FC6C4[0];
        p1[1] = *(float*)(a + 0x2D4);
        p1[2] = lbl_801FC6C4[0];
        p2[0] = lbl_801FC6C8[0];
        p2[1] = *(float*)(a + 0x2D4);
        p2[2] = lbl_801FC6C4[0];
        p3[0] = lbl_801FC6C4[0];
        p3[1] = *(float*)(a + 0x2D4);
        p3[2] = lbl_801FC6C8[0];
        fn_800DEAA8((float*)(a + 0x19C), (float*)(a + 0x1C0), p1, p2, p3, position, 1);
        effect = fn_800C513C(0x12A, 1, position);
        if (effect) {
            *(unsigned int*)(effect + 0xD0) |= 0x2000u;
            *(float*)(effect + 0x9C) = lbl_801FC6C0[0];
        }
        if (fn_8019D630() & 1) {
            fn_80129E1C(actor, 2, 0);
        } else {
            fn_80129E1C(actor, 3, 0);
        }
    }
    *(unsigned int*)(a + 0x8C) &= ~0x1000u;
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
}

void fn_80073294(void* actor)
{
}

void fn_80073298(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_80219A68[])(void*);
    extern const float lbl_801FC6D0[];
    extern const float lbl_801FC6D4[];
    extern const float lbl_801FC6D8[];
    extern unsigned char lbl_80219988[];
    extern unsigned char lbl_80219A30[];
    extern void fn_800A28EC(void*, int);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    float dt = *(float*)(context + 0x52484);

    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
            *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
        }
        *(float*)(a + 0x7EC) -= dt * lbl_801FC6D0[0];
        if (*(float*)(a + 0x7EC) < lbl_801FC6D4[0]) {
            *(float*)(a + 0x7EC) = lbl_801FC6D4[0];
        }
        *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2D4);
            *(unsigned int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = lbl_801FC6D8[0];
            *(float*)(a + 0x64) = *(float*)(a + 0x2D4);
            a[0x7E7] = 0;
            *(float*)(a + 0x7F0) = lbl_801FC6D8[0];
        } else {
            *(unsigned int*)(a + 0x7E8) = 0x80000000u;
        }
        lbl_80219A68[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a[0x90] <= 1) {
        fn_800DD9A0(actor, lbl_80219988);
    }
    if (*(float*)(a + 0x64) - *(float*)(a + 0x260) < lbl_801FC6D8[0]) {
        fn_800DD9A0(actor, lbl_80219A30);
    }
    fn_800DD4C4(actor);
}

void fn_800733FC(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_802199C0[];
    extern unsigned char lbl_802199F8[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) =
        (*(unsigned int*)((unsigned char*)actor + 0x8C) | 0x7B707u) & ~0x700u;
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
    *(short*)((unsigned char*)actor + 0xFAC) = 20000;
    *(float*)((unsigned char*)actor + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_802199C0);
    fn_800DD9A0(actor, lbl_802199F8);
    *(short*)((unsigned char*)actor + 0x7F6) = 0;
    *(short*)((unsigned char*)actor + 0x7F4) = 0;
    ++((unsigned char*)actor)[0x90];
}

void fn_80073490(void* actor) {
}

void fn_80073494(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FC6E4[], lbl_801FC6E8[];
    extern const float lbl_801FC6EC[], lbl_801FC6F0[], lbl_801FC6F4[];
    extern const float lbl_801FC6F8[], lbl_801FC6FC[];
    extern void* fn_8009F8A4(int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern int fn_80129E1C(void*, int, int);
    extern int fn_80005378(int, int, float);
    extern void fn_8019BF80(int);
    unsigned char* a = actor;
    unsigned char* player = lbl_802C6280;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    if (a[0x91] == 1) {
        switch (a[0x92]) {
        case 0:
            if (a[0x95] == 0) {
                unsigned char* other = fn_8009F8A4(0x34, 1);
                if (other) {
                    if (*(float*)(a + 0x68) > *(float*)(other + 0x68) - 100.0f &&
                        *(float*)(a + 0x68) < *(float*)(other + 0x68) + 100.0f) {
                        *(unsigned int*)(lbl_803381B0 + 0x11C) |= 0x20000000u;
                    } else {
                        if (*(float*)(player + 0x68) > *(float*)(a + 0x68)) {
                            *(float*)(a + 0x68) -= lbl_801FC6E4[0];
                        } else {
                            *(float*)(a + 0x68) += lbl_801FC6E4[0];
                        }
                        fn_800FE8C0(actor, 0, 0);
                        break;
                    }
                }
            } else {
                if (*(float*)(player + 0x68) > *(float*)(a + 0x68)) {
                    *(float*)(a + 0x68) -= lbl_801FC6E4[0];
                } else {
                    *(float*)(a + 0x68) += lbl_801FC6E4[0];
                }
                fn_800FE8C0(actor, 0, 0);
                break;
            }
            *(float*)(a + 0x7EC) = lbl_801FC6E8[0];
            ++a[0x92];
            break;
        case 1:
            if (*(float*)(a + 0x7EC) < lbl_801FC6EC[0]) {
                *(float*)(a + 0x7EC) -= dt * lbl_801FC6F0[0];
            } else {
                *(float*)(a + 0x7EC) += dt * lbl_801FC6F4[0];
            }
            *(float*)(a + 0x7EC) *= lbl_801FC6F8[0];
            if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4)) {
                ++a[0x92];
            }
            break;
        case 2:
            fn_800FE8C0(actor, 0, 0);
            fn_80129E1C(actor, 1, 0);
            fn_80005378(2, 30, lbl_801FC6FC[0]);
            break;
        }
    } else {
        if (*(float*)(player + 0x68) > *(float*)(a + 0x68)) {
            *(float*)(a + 0x68) -= lbl_801FC6E4[0];
        } else {
            *(float*)(a + 0x68) += lbl_801FC6E4[0];
        }
        fn_800FE8C0(actor, 0, 0);
        fn_8019BF80(10);
    }
    *(short*)(a + 0xFAC) = 20000;
    a[0x830] = 0;
}

void fn_800736F0(void* actor)
{
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_80005378(int, int, float);
    unsigned char* a = actor;
    unsigned char* effect;
    float position[3];
    short i;
    fn_800067D0(*(signed char*)(a + 0x794), *(unsigned int*)(a + 0x8C) & 0x80000u,
                a + 0x60, a + 0x6C, 0, position, 0, 0);
    for (i = 0; i <= 5; i++) {
        effect = fn_800C513C(i + 0x221, 2, position);
        if (effect) {
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x88) = (float)(i + 1) * 360.0f * 0.000244140625f;
            *(float*)(effect + 0x5C) = 20.0f - (float)(i * (fn_8019D630() & 5));
            *(float*)(effect + 0x58) = fn_8019D704() * (float)(i + 1) * 15.0f;
            *(float*)(effect + 0x98) = 2.0f;
        }
    }
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float*)(effect + 0x9C) = 0.2f;
        *(float*)(effect + 0x98) = 4.0f;
    }
    fn_80005378(2, 0x3C, 20.0f);
    *(unsigned int*)(a + 0x8C) = 0;
}

void fn_800738B4(void* actor) {
}

void fn_800738B8(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_80219B64[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_800DD4C4(void*);

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        ((unsigned char*)actor)[0x15B] = 0;
    }
    if (((unsigned char*)actor)[0x15B] == 0) {
        lbl_80219B64[((unsigned char*)actor)[0x90]](actor);
    } else if (((unsigned char*)actor)[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    fn_800DD4C4(actor);
}

void fn_80073944(void* actor)
{
}

void fn_80073948(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    ++((unsigned char*)actor)[0x90];
    *(short*)((unsigned char*)actor + 0x7F6) = -2;
    *(short*)((unsigned char*)actor + 0x7F4) = -2;
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
}

void fn_80073978(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_8009F8A4(int, int);
    extern void fn_80073B94(void*);
    extern void fn_80073CA8(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_80219A84[];
    unsigned char* a = actor;
    unsigned char* other = *(unsigned char**)(a + 0x1060);
    switch (a[0x91]) {
    case 0:
        if (*(unsigned int*)(a + 0x790) & 0x40000u) {
            switch (a[0x92]) {
            case 0:
                if (a[0x94] == 0x30) {
                    if (other) {
                        *(unsigned int*)(other + 0x804) |= 0x80000000u;
                        ++a[0x92];
                    }
                } else if (a[0x94] == 0x31) {
                    fn_800FE8C0(actor, 1, 2);
                }
                break;
            case 1:
                if (*(unsigned int*)(other + 0x804) & 0x40000000u) {
                    ++a[0x92];
                }
                break;
            case 2:
                if (a[0x94] == 0x30) {
                    unsigned char* found;
                    fn_800FE8C0(actor, 1, 1);
                    found = fn_8009F8A4(0x31, a[0x95]);
                    if (found) {
                        *(unsigned int*)(found + 0x790) |= 0x40000u;
                    }
                }
                break;
            }
        }
        break;
    case 1:
        fn_80073B94(actor);
        break;
    case 2:
        fn_80073CA8(actor);
        break;
    case 3:
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_80219A84);
        }
        break;
    }
}

void fn_80073AE4(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    ((unsigned char*)actor)[0x830] = 0;
    switch (((unsigned char*)actor)[0x94]) {
    case 0x30:
        *(unsigned int*)((unsigned char*)actor + 0x7A8) = 0x10;
        fn_800FE8C0(actor, 1, 1);
        break;
    case 0x31:
        *(unsigned int*)((unsigned char*)actor + 0x7A8) = 0x10;
        fn_800FE8C0(actor, 1, 2);
        break;
    }
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
}

void fn_80073B68(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80073B90(void* actor) {
}

void fn_80073B94(void* actor)
{
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC730[];
    extern const float lbl_801FC734[];
    unsigned char* a = actor;
    switch (a[0x92]) {
    case 0:
        fn_80129D10(1, 4);
        ++a[0x92];
        /* fall through */
    case 1:
        *(float*)(a + 0x60) += lbl_801FC730[0];
        if (*(float*)(a + 0x60) > *(float*)(a + 0x7AC) + lbl_801FC734[0]) {
            *(short*)(a + 0x9C) = 120;
            ++a[0x92];
        }
        break;
    case 2:
        break;
    case 3:
        fn_80129D10(1, 4);
        ++a[0x92];
        /* fall through */
    case 4:
        *(float*)(a + 0x60) -= lbl_801FC730[0];
        if (*(float*)(a + 0x60) < *(float*)(a + 0x7AC)) {
            *(float*)(a + 0x60) = *(float*)(a + 0x7AC);
            *(unsigned int*)(a + 0x7A8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 3);
        }
        break;
    }
}

void fn_80073CA8(void* actor)
{
    extern int fn_80129D10(int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC738[];
    extern const float lbl_801FC73C[];
    unsigned char* a = actor;

    switch (a[0x92]) {
    case 0:
        fn_80129D10(1, 4);
        ++a[0x92];
        /* fall through */
    case 1:
        *(float*)(a + 0x60) -= lbl_801FC738[0];
        if (*(float*)(a + 0x60) < *(float*)(a + 0x7AC) - lbl_801FC73C[0]) {
            *(short*)(a + 0x9C) = 120;
            ++a[0x92];
        }
        break;
    case 2:
        break;
    case 3:
        fn_80129D10(1, 4);
        ++a[0x92];
        /* fall through */
    case 4:
        *(float*)(a + 0x60) += lbl_801FC738[0];
        if (*(float*)(a + 0x60) > *(float*)(a + 0x7AC)) {
            *(float*)(a + 0x60) = *(float*)(a + 0x7AC);
            *(unsigned int*)(a + 0x7A8) &= ~0x10u;
            fn_800FE8C0(actor, 1, 3);
        }
        break;
    }
}

void fn_80073DBC(void* actor)
{
    struct Record { unsigned int first[2]; float value; unsigned int rest[11]; };
    extern unsigned char* lbl_803381B0;
    extern struct Record lbl_80219B80[7];
    extern const float lbl_801FC740[];
    extern void (*lbl_80219D08[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_80074114(void*, void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_8019C7CC(void*);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    short i;
    struct Record record;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) a[0x15B] = 0;
    if (a[0x15B] == 0) {
        lbl_80219D08[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a[0x95] != 3) {
        if (a[0x90] <= 1 &&
            (*(signed char*)(lbl_803381B0 + 0xAF4) == -1 || a[0x95] == 4 || a[0x95] == 6)) {
            if (a[0x94] == 0x32) {
                record = lbl_80219B80[5];
                for (i = 0; i <= 3; ++i) {
                    record.value -= lbl_801FC740[0];
                    fn_80074114(actor, &record);
                    fn_800DD9A0(actor, &record);
                }
            }
            if (a[0x94] == 0x43) {
                if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0 &&
                    *(unsigned short*)(a + 0x98) == 3 &&
                    !(*(unsigned int*)(lbl_803381B0 + 0xA90) & 0x00400000u)) return;
                record = lbl_80219B80[4];
                fn_80074114(actor, &record);
                fn_800DD9A0(actor, &record);
                record = lbl_80219B80[5];
                fn_80074114(actor, &record);
                fn_800DD9A0(actor, &record);
                record = lbl_80219B80[6];
                fn_80074114(actor, &record);
                fn_800DD9A0(actor, &record);
            }
        }
    } else {
        *(short*)(a + 0xA2) = 2;
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C7CC(*(void**)(a + 0x1060));
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80074114(void* actor, void* record)
{
    if ((*(unsigned int*)((unsigned char*)actor + 0xA14) & 0x20000000u) == 0) {
        *(unsigned int*)((unsigned char*)record + 0x28) &= ~0x40000000u;
    } else {
        *(unsigned int*)((unsigned char*)record + 0x28) |= 0x40000000u;
    }
}

void fn_80074140(void* actor)
{
}

void fn_80074144(void* actor)
{
    extern void fn_800741FC(void*);
    extern const float lbl_801FC744[];
    extern const float lbl_801FC748[];
    unsigned char* a = actor;
    *(unsigned int*)(a + 0x8C) &= ~0xB700u;
    *(unsigned int*)(a + 0x8C) |= 0x10100000u;
    *(short*)(a + 0xFAC) = 10000;
    if (a[0x95] & 0x80) {
        a[0x95] &= 0x7F;
        *(unsigned int*)(a + 0xA14) |= 0x40000000u;
    }
    fn_800741FC(actor);
    *(float*)(a + 0xA4) = *(float*)(a + 0x70);
    if (*(float*)(a + 0xA8) == lbl_801FC744[0]) {
        *(float*)(a + 0xA8) = lbl_801FC748[0];
    }
    ++a[0x90];
    *(short*)(a + 0xA2) = 0;
    *(short*)(a + 0x7F6) = -2;
    *(short*)(a + 0x7F4) = -2;
}

void fn_800741FC(void* actor)
{
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
}

void fn_80074210(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_802C6280[];
    unsigned char* state = lbl_802C6280;

    if (*(unsigned int*)((unsigned char*)actor + 0x790) & 0x40000u) {
        fn_800FE8C0(actor, 2, 0);
    }
    if (*(unsigned int*)((unsigned char*)actor + 0x304) ==
            *(unsigned int*)(state + 0x308) &&
        ((unsigned char*)actor)[0x95] != 3) {
        fn_800FE8C0(actor, 2, 0);
    }
}

void fn_80074284(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FC74C[], lbl_801FC750[], lbl_801FC754[];
    extern int fn_80129D10(int, int);
    extern void fn_800D75D4(int);
    extern void fn_80074538(void*);
    extern void fn_8007467C(void*);
    extern void fn_800747C4(void*);
    extern void fn_80074948(void*);
    extern void fn_800FE8C0(void*, int, int);
    extern void fn_8019C7CC(void*);
    extern void fn_8018B180(unsigned int, int);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    short i;

    a[0x830] = 0;
    switch (a[0x92]) {
    case 0: {
        unsigned char* context = lbl_803381B0;
        *(unsigned int*)(a + 0xA14) |= 0x20000000u;
        if (context[0xC8C] == 0) {
            fn_80129D10(1, 3);
        }
        if (lbl_803381B0[0xC8C] == 1) {
            fn_80129D10(1, 11);
        }
        if (*(float*)(a + 0x68) > *(float*)(target + 0x264)) {
            a[0x92] = 1;
        } else {
            a[0x92] = 2;
        }
        *(short*)(a + 0xA2) = 1;
        if (a[0x95] == 4) {
            fn_800D75D4(11);
        }
        *(float*)(a + 0x26C) = lbl_801FC74C[0];
        break;
    }
    case 1:
        fn_80074538(actor);
        break;
    case 2:
        fn_8007467C(actor);
        break;
    case 3:
        if (a[0x95] != 1) {
            fn_800747C4(actor);
        }
        break;
    case 4:
        if (a[0x95] != 1) {
            fn_80074948(actor);
        }
        break;
    case 5:
        if (*(float*)(a + 0x68) - *(float*)(target + 0x68) < lbl_801FC750[0]) {
            a[0x92] = 3;
        }
        break;
    case 6:
        if (*(float*)(a + 0x68) - *(float*)(target + 0x68) > lbl_801FC754[0]) {
            a[0x92] = 4;
        }
        break;
    case 7:
        if (a[0x95] == 2 || a[0x95] == 6) {
            fn_800FE8C0(actor, 1, 0);
        } else if (*(void**)(a + 0x1060)) {
            if (++*(short*)(a + 0x9C) > 60) {
                fn_8019C7CC(*(void**)(a + 0x1060));
                *(void**)(a + 0x1060) = 0;
            }
        }
        *(short*)(a + 0xA2) = 2;
        if ((*(unsigned int*)(a + 0x790) & 0x4000u) ||
            (*(unsigned int*)(a + 0xA14) & 0x40000000u)) {
            if (*(unsigned int*)(a + 0x2D0) != 255) {
                fn_8018B180(*(unsigned int*)(a + 0x2D0), 1);
                if ((*(unsigned int*)(a + 0xA14) & 0x40000000u) == 0) {
                    struct Context {
                        unsigned char pad[0x148];
                        unsigned int dest[1];
                        unsigned char gap[0xAF0 - 0x14C];
                        unsigned int src[1];
                    };
                    struct Context* context = (struct Context*)lbl_803381B0;
                    for (i = 0; i <= 0; i++) {
                        context->dest[i] = context->src[i];
                    }
                }
            }
            *(unsigned int*)(a + 0x790) &= ~0x4000u;
        }
        break;
    /* The explicit empty case preserves the original switch decision tree. */
    case 8:
        break;
    }
    *(short*)(a + 0xFAC) = 10000;
}

void fn_8007450C(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80074534(void* actor)
{
}

void fn_80074538(void* actor)
{
    extern const float lbl_801FC758[], lbl_801FC75C[], lbl_801FC760[];
    extern const float lbl_801FC764[], lbl_801FC768[];
    unsigned char* a = actor;
    switch (a[0x93]) {
    case 0:
        *(float*)(a + 0x70) += *(float*)(a + 0x26C) * lbl_801FC758[0] / lbl_801FC75C[0];
        if (*(float*)(a + 0x70) > *(float*)(a + 0xA8) * lbl_801FC758[0] / lbl_801FC75C[0]) {
            ++a[0x93];
            *(float*)(a + 0x26C) *= lbl_801FC760[0];
            if (a[0x95] == 5 || *(int*)(a + 0xA14) < 0) {
                unsigned int* object = *(unsigned int**)(a + 0x304);
                if (object) {
                    *object &= ~0x04000000u;
                }
                a[0x93] = 0;
                a[0x92] = 5;
            }
        }
        break;
    case 1:
        if (*(float*)(a + 0xA8) != lbl_801FC764[0]) {
            *(float*)(a + 0x26C) -= lbl_801FC768[0];
        }
        *(float*)(a + 0x26C) -= lbl_801FC768[0];
        *(float*)(a + 0x70) -= *(float*)(a + 0x26C) * lbl_801FC758[0] / lbl_801FC75C[0];
        if (*(float*)(a + 0x26C) < lbl_801FC764[0]) {
            unsigned int* object = *(unsigned int**)(a + 0x304);
            if (object) {
                *object &= ~0x04000000u;
            }
            a[0x92] = 5;
            a[0x93] = 0;
        }
        break;
    }
}

void fn_8007467C(void* actor)
{
    extern const float lbl_801FC76C[], lbl_801FC770[], lbl_801FC774[];
    extern const float lbl_801FC778[], lbl_801FC77C[];
    unsigned char* a = actor;
    switch (a[0x93]) {
    case 0:
        *(float*)(a + 0x70) -= *(float*)(a + 0x26C) * lbl_801FC76C[0] / lbl_801FC770[0];
        if (*(float*)(a + 0x70) < -*(float*)(a + 0xA8) * lbl_801FC76C[0] / lbl_801FC770[0]) {
            ++a[0x93];
            *(float*)(a + 0x26C) *= lbl_801FC774[0];
            if (a[0x95] == 5 || *(int*)(a + 0xA14) < 0) {
                unsigned int* object = *(unsigned int**)(a + 0x304);
                if (object) {
                    *object &= ~0x04000000u;
                }
                a[0x93] = 0;
                a[0x92] = 5;
            }
        }
        break;
    case 1:
        if (*(float*)(a + 0xA8) != lbl_801FC778[0]) {
            *(float*)(a + 0x26C) -= lbl_801FC77C[0];
        }
        *(float*)(a + 0x26C) -= lbl_801FC77C[0];
        *(float*)(a + 0x70) += *(float*)(a + 0x26C) * lbl_801FC76C[0] / lbl_801FC770[0];
        if (*(float*)(a + 0x26C) < lbl_801FC778[0]) {
            unsigned int* object = *(unsigned int**)(a + 0x304);
            if (object) {
                *object &= ~0x04000000u;
            }
            a[0x92] = 6;
            a[0x93] = 0;
        }
        break;
    }
}

void fn_800747C4(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FC780[], lbl_801FC784[], lbl_801FC788[];
    extern const float lbl_801FC78C[], lbl_801FC790[], lbl_801FC794[], lbl_801FC798[];
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80129D10(int, int);
    unsigned char* a = actor;
    switch (a[0x93]) {
    case 0:
        *(float*)(a + 0x26C) = lbl_801FC780[0];
        {
            unsigned int* object = *(unsigned int**)(a + 0x304);
            if (object) {
                *object &= ~0x04000000u;
            }
        }
        if (a[0x95] != 2 && a[0x95] != 6) {
            *(void**)(a + 0x1060) = fn_800F47C8(-1, 0x840003, 0x74, 0,
                *(float*)(a + 0xA4) + lbl_801FC784[0], 255,
                lbl_801FC78C[0], *(float*)(a + 0x188),
                *(float*)(a + 0x18C) + lbl_801FC788[0], 0x202, 0);
        }
        ++a[0x93];
        break;
    case 1:
        *(float*)(a + 0x26C) -= lbl_801FC790[0];
        *(float*)(a + 0x70) -= *(float*)(a + 0x26C) * lbl_801FC794[0] / lbl_801FC798[0];
        if (*(float*)(a + 0x70) < *(float*)(a + 0xA4)) {
            *(float*)(a + 0x70) = *(float*)(a + 0xA4);
            if (lbl_803381B0[0xC8C] == 0) {
                fn_80129D10(1, 3);
            }
            if (lbl_803381B0[0xC8C] == 1) {
                fn_80129D10(1, 11);
            }
            *(short*)(a + 0x9C) = 0;
            {
                unsigned int* object = *(unsigned int**)(a + 0x304);
                if (object) {
                    *object |= 0x04000000u;
                }
            }
            a[0x92] = 7;
        }
        break;
    }
}

void fn_80074948(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_801FC79C[], lbl_801FC7A0[], lbl_801FC7A4[], lbl_801FC7A8[];
    extern const float lbl_801FC7AC[], lbl_801FC7B0[], lbl_801FC7B4[];
    unsigned char* a = actor;
    switch (a[0x93]) {
    case 0:
        *(float*)(a + 0x26C) = lbl_801FC79C[0];
        if (*(unsigned int**)(a + 0x304)) {
            **(unsigned int**)(a + 0x304) &= ~0x04000000u;
        }
        if (a[0x95] != 2 && a[0x95] != 6) {
            *(void**)(a + 0x1060) = fn_800F47C8(-1, 0x840003, 0x74, 0,
                *(float*)(a + 0xA4) + lbl_801FC7A0[0], 255, lbl_801FC7A8[0],
                *(float*)(a + 0x188), *(float*)(a + 0x18C) - lbl_801FC7A4[0], 0x202, 0);
        }
        ++a[0x93];
        break;
    case 1:
        *(float*)(a + 0x26C) -= lbl_801FC7AC[0];
        *(float*)(a + 0x70) += *(float*)(a + 0x26C) * lbl_801FC7B0[0] / lbl_801FC7B4[0];
        if (*(float*)(a + 0x70) > *(float*)(a + 0xA4)) {
            *(float*)(a + 0x70) = *(float*)(a + 0xA4);
            if (lbl_803381B0[0xC8C] == 0) {
                fn_80129D10(1, 3);
            }
            if (lbl_803381B0[0xC8C] == 1) {
                fn_80129D10(1, 11);
            }
            *(short*)(a + 0x9C) = 0;
            if (*(unsigned int**)(a + 0x304)) {
                **(unsigned int**)(a + 0x304) |= 0x04000000u;
            }
            a[0x92] = 7;
        }
        break;
    }
}

void fn_80074ACC(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void (*lbl_80219EE4[])(void*);
    extern unsigned char lbl_80219E04[], lbl_80219E3C[], lbl_80219E74[];
    extern void fn_800A28EC(void*, int);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_8019C7CC(void*);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* state = lbl_802C6280;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_80219EE4[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0 &&
        a[0x90] <= 1) {
        switch (a[0x94]) {
        case 0x33:
        case 0x34:
        case 0x56:
            if (state[0x90] == 1 &&
                (state[0x91] == 0xD || state[0x91] == 0xE)) {
                fn_800DD9A0(actor, lbl_80219E04);
                fn_800DD9A0(actor, lbl_80219E3C);
                fn_800DD9A0(actor, lbl_80219E74);
            }
            break;
        }
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C7CC(*(void**)(a + 0x1060));
        fn_8019C5C0(actor);
    } else {
        *(unsigned int*)(a + 0x8C) |= 0x40000000u;
        fn_800DD4C4(actor);
    }
}

void fn_80074C0C(void* actor)
{
}

void fn_80074C10(void* actor)
{
    extern void fn_80074CE0(void*);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_801FC7B8[];
    extern const float lbl_801FC7BC[];
    unsigned char* a = actor;
    unsigned char* child;

    *(unsigned int*)(a + 0x8C) &= ~0x700u;
    *(unsigned int*)(a + 0x8C) |= 0x100000u;
    *(short*)(a + 0xFAC) = 20000;
    *(float*)(a + 0x2E8) = lbl_801FC7B8[0];
    fn_80074CE0(actor);
    *(unsigned int*)(a + 0x8C) |= 0x10000u;
    if ((unsigned int)(a[0x94] - 0x33) <= 1) {
        child = fn_800F47C8(-1, 0x40007, 0xC7, 0, lbl_801FC7BC[0],
                            *(int*)(a + 0x2D0), *(float*)(a + 0x60),
                            *(float*)(a + 0x64), *(float*)(a + 0x68),
                            *(int*)(a + 0x790), a[0x794]);
        if (child) {
            child[0x277] = 0x60;
            *(unsigned int*)(child + 0x8C) |= 0x10u;
            *(void**)(a + 0x1060) = child;
        }
    }
    ++a[0x90];
}

void fn_80074CE0(void* actor)
{
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
}

void fn_80074CF4(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C641C[];
    extern float lbl_802C6420[];
    extern const float lbl_801FC7C0[], lbl_801FC7C4[], lbl_801FC7C8[], lbl_801FC7CC[], lbl_801FC7D0[];
    extern void fn_800FE8C0(void*, int, int);
    extern float fn_800E90EC(void*, void*);
    extern float func_801B5900(float);
    extern void* fn_800C513C(int, int, void*);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    float position[3];
    void* effect;

    if (*(short*)(a + 0x6EA) > 0) {
        fn_800FE8C0(actor, 3, 0);
    }
    if (a[0x94] == 0x34 && a[0x95] == 1) {
        if (func_801B5900(fn_800E90EC(lbl_802C641C, a + 0x19C)) > lbl_801FC7C0[0]) return;
        if (func_801B5900(lbl_802C6420[0] - *(float*)(a + 0x1A0)) > lbl_801FC7C0[0]) return;
        *(float*)(a + 0xA4) += dt;
        if (*(float*)(a + 0xA4) > lbl_801FC7C4[0]) {
            *(float*)(a + 0xA4) = lbl_801FC7C8[0];
            position[0] = *(float*)(a + 0x19C);
            position[1] = *(float*)(a + 0x1A0) - lbl_801FC7CC[0];
            position[2] = *(float*)(a + 0x1A4);
            effect = fn_800C513C(0x29D, 0x29, position);
            if (effect) {
                fn_800C52FC(effect, 0, 0xFE, 0x10, lbl_801FC7D0[0], 0, lbl_801FC7D0[0], lbl_801FC7C8[0], lbl_801FC7C8[0]);
            }
        }
    }
}

void fn_80074E34(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    if ((((unsigned char*)actor)[0x95] & 0x80) == 0) {
        fn_800FE8C0(actor, 3, 0);
    }
}

struct EntityLookupRecord;

void fn_80074E68(void* actor)
{
    typedef struct { unsigned int words[33]; } Descriptors;
    extern const Descriptors lbl_801FC7D4;
    extern unsigned char* lbl_803381B0;
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, void*);
    extern void* fn_800F4758(void*);
    extern struct EntityLookupRecord* findActiveEntityById(int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC858[], lbl_801FC85C[];
    float position[3];
    Descriptors descriptors = lbl_801FC7D4;
    unsigned char* a = actor;
    unsigned char* effect;
    unsigned char* object;
    fn_800067D0(*(signed char*)(a + 0x794), *(unsigned int*)(a + 0x8C) & 0x80000u,
                a + 0x60, a + 0x6C, 0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float*)(effect + 0x9C) = lbl_801FC858[0];
        *(float*)(effect + 0x98) = lbl_801FC85C[0];
    }
    switch (a[0x94]) {
    case 0x33:
        object = fn_800F4758(&descriptors.words[0]);
        if (object) {
            if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x01010000u) {
                effect = (unsigned char*)findActiveEntityById(0x2DE);
                if (effect) *(unsigned int*)(effect + 0x8C) &= ~4u;
                effect = (unsigned char*)findActiveEntityById(0x2C4);
                if (effect) *(unsigned int*)(effect + 0x8C) |= 4u;
            }
            *(float*)(object + 0x60) = *(float*)(a + 0x19C);
            *(float*)(object + 0x64) = *(float*)(a + 0x1A0);
            *(float*)(object + 0x68) = *(float*)(a + 0x1A4);
        }
        break;
    case 0x34:
        object = fn_800F4758(&descriptors.words[11]);
        if (object) {
            *(float*)(object + 0x60) = *(float*)(a + 0x19C);
            *(float*)(object + 0x64) = *(float*)(a + 0x1A0);
            *(float*)(object + 0x68) = *(float*)(a + 0x1A4);
        }
        break;
    case 0x56:
        object = fn_800F4758(&descriptors.words[22]);
        if (object) {
            *(float*)(object + 0x60) = *(float*)(a + 0x19C);
            *(float*)(object + 0x64) = *(float*)(a + 0x1A0);
            *(float*)(object + 0x68) = *(float*)(a + 0x1A4);
        }
        break;
    }
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
    fn_800FE8C0(actor, 0, 0);
}

void fn_80075030(void* actor)
{
}

void fn_80075034(void* actor)
{
    extern void fn_80075098(void*);
    unsigned char* work = (unsigned char*)actor + 0x5E8;
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(short*)(work + 0x9C4) = 20000;
    *(float*)((unsigned char*)actor + 0x2E8) = 10000.0f;
    fn_80075098(actor);
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x10000u;
    ++((unsigned char*)actor)[0x90];
}

void fn_80075098(void* actor)
{
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
}

void fn_800750AC(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* work = (unsigned char*)actor + 0x5E8;
    if (((unsigned char*)actor)[0x94] == 0x35 && *(short*)(work + 0x102) > 0) {
        fn_800FE8C0(actor, 3, 0);
    }
}

void fn_800750F0(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_80075118(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    *(unsigned int*)((unsigned char*)actor + 0x8C) = 0;
    fn_800FE8C0(actor, 0, 0);
}

void fn_80075148(void* actor) {
}

void fn_8007514C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021A0DC[])(void*);
    extern unsigned char lbl_80219FFC[];
    extern unsigned char lbl_8021A0A4[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A3E60(void*, void*, int);
    extern int fn_800A3EB0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_8021A0DC[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a[0x94] == 0x37) {
        fn_800A3E60(actor, lbl_80219FFC, 3);
    } else {
        fn_800A3E60(actor, lbl_8021A0A4, 1);
    }
    fn_800A3EB0(actor);
    fn_800DD4C4(actor);
}

void fn_80075218(void* actor)
{
    extern unsigned char* lbl_803381B0;
    unsigned char* a = actor;
    unsigned char* work = a + 0x5E8;
    unsigned char* record = *(unsigned char**)(work + 0xC0);

    if (a[0x90] == 3) return;
    if (*(short*)(work + 0x102) == 0) return;
    if (a[0x830] == 0xFF) return;

    if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x01010000u) {
        if (a[0x95] == 0 && (*(unsigned int*)(record + 0x5C) & 2)) {
            *(unsigned int*)(lbl_803381B0 + 0xAA8) |= 0x04000000u;
        }
        if (a[0x95] == 1 && (*(unsigned int*)(record + 0x5C) & 1)) {
            *(unsigned int*)(lbl_803381B0 + 0xA90) |= 0x08000000u;
        }
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x02010000u) {
        if (a[0x95] == 1) {
            *(unsigned int*)(lbl_803381B0 + 0xA90) |= 0x40000000u;
        }
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x02020000u) {
        *(unsigned int*)(lbl_803381B0 + 0x124) |= 0x80000000u;
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x03020000u) {
        *(unsigned int*)(lbl_803381B0 + 0xA90) |= 0x80000000u;
    }
}

void fn_80075324(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x10000000u;
    *(short*)((unsigned char*)actor + 0xFAC) = 1000;
    ++((unsigned char*)actor)[0x90];
}

void fn_8007534C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80129D10(int, int);
    unsigned char* state = lbl_802C6280;
    unsigned char* a = actor;
    if ((*(unsigned int*)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x04010000u) {
        if (*(unsigned int*)(a + 0x304) == *(unsigned int*)(state + 0x30C) &&
            *(float*)(state + 0x64) == *(float*)(state + 0x2D4)) {
            *(unsigned int*)(lbl_803381B0 + 0xA90) |= 0x80000000u;
        } else {
            *(unsigned int*)(lbl_803381B0 + 0xA90) &= 0x7FFFFFFFu;
        }
        if (*(short*)(a + 0x9C) == 0 && *(int*)(lbl_803381B0 + 0xA90) < 0) {
            fn_80129D10(1, 8);
        }
        if (*(int*)(lbl_803381B0 + 0xA90) < 0) {
            *(short*)(a + 0x9C) = 1;
        } else {
            *(short*)(a + 0x9C) = 0;
        }
    }
}

void fn_80075418(void* actor)
{
    extern unsigned char fn_800A3F44(void*, int);
    extern void fn_800FE8C0(void*, int, int);

    ((unsigned char*)actor)[0x830] = 0;
    fn_800A3F44(actor, 1);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80075460(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
}

void fn_80075488(void* actor) {
}

void fn_8007548C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021A0F8[])(void*);
    extern unsigned char lbl_8021A138[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    extern void fn_800A0A24(void*, int);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    float dt = *(float*)(context + 0x52484);
    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2E0);
            *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0 && *(short*)(a + 0xA0) != 0) {
            *(float*)(a + 0x7EC) -= dt * 1.8f;
            if (*(float*)(a + 0x7EC) < -20.0f) *(float*)(a + 0x7EC) = -20.0f;
            *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        }
        if (*(float*)(a + 0x64) < (*(float*)(a + 0x2D4) + 50.0f)) {
            *(float*)(a + 0x260) = (*(float*)(a + 0x2D4) + 50.0f);
            *(float*)(a + 0x64) = (*(float*)(a + 0x2D4) + 50.0f);
            *(int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = 0.0f;
            *(float*)(a + 0x7F0) = 0.0f;
            a[0x7E7] = 0;
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            lbl_8021A0F8[a[0x90]](actor);
        } else a[0x830] = 0;
        if (*(unsigned int*)(a + 0x7A8) & 1u) *(float*)(a + 0x60) = 0.0f;
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021A138);

        }
        fn_800DD4C4(actor);
        fn_800A0A24(actor, 0);
    }
}

void fn_80075644(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800A270C(void*, int);
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* a = actor;
    unsigned char* work = a + 0x5E8;
    unsigned char* contact;
    if (*(short*)(work + 0x102) != 0) {
        contact = *(unsigned char**)(work + 0xC0);
        if ((*(unsigned int*)(contact + 0x38) & 0x200u) == 0) {
            *(short*)(a + 0xA0) = 1;
            *(unsigned int*)(a + 0x8C) |= 0x3000u;
        }
        if (a[0x94] == 0x39) {
            fn_800A270C(actor, 100);
        } else {
            if (*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) {
                goto death;
            }
            fn_800A270C(actor, 100);
        }
        if (*(short*)(a + 0xFAC) <= 0 ||
            (*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u)) {
        death:
            fn_800FE8C0(actor, 3, 0);
        } else if (a[0x7E7] != 0) {
            if (*(unsigned int*)(contact + 0x38) & 0x40u) {
                fn_800FE8C0(actor, 2, 6);
            } else if (*(unsigned int*)(contact + 0x38) & 0x10u) {
                fn_800FE8C0(actor, 2, 5);
            } else {
                fn_800FE8C0(actor, 2, 4);
            }
        }
    }
}

void fn_80075760(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_801A8D30(void*, float);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_8021A170[], lbl_8021A1A8[];
    extern const float lbl_801FC878[], lbl_801FC888[], lbl_801FC88C[];
    extern const float lbl_801FC890[], lbl_801FC894[], lbl_801FC898[], lbl_801FC89C[];
    unsigned char* a = actor;
    *(unsigned int*)(a + 0x178) |= 0x400000u;
    *(unsigned int*)(a + 0x8C) = (*(unsigned int*)(a + 0x8C) & ~0x9700u) | 0x110000u;
    *(float*)(a + 0x2E8) = lbl_801FC878[0];
    fn_800DD9A0(actor, lbl_8021A170);
    fn_800DD9A0(actor, lbl_8021A1A8);
    *(short*)(a + 0xFAC) = 400;
    if (a[0x94] == 0x39) {
        *(short*)(a + 0x9E) = *(short*)(a + 0xA2) = *(short*)(a + 0xA0) = 1;
        *(short*)(a + 0xFAC) = 1200;
    }
    *(short*)(a + 0xFAE) = *(short*)(a + 0xFAC);
    if (*(short*)(a + 0xA2) == 0) {
        *(float*)(a + 0x70) = *(unsigned short*)(a + 0x98);
        while (*(float*)(a + 0x70) >= lbl_801FC888[0]) {
            *(float*)(a + 0x70) -= lbl_801FC88C[0];
        }
        while (*(float*)(a + 0x70) <= lbl_801FC890[0]) {
            *(float*)(a + 0x70) += lbl_801FC88C[0];
        }
    } else {
        *(float*)(a + 0x70) = lbl_801FC894[0];
    }
    fn_801A8D30(actor, lbl_801FC898[0]);
    *(short*)(a + 0x7F4) = 1;
    *(short*)(a + 0x7F6) = 0;
    if (a[0x95] == 1) {
        fn_800FE8C0(actor, 2, 0);
    } else if (a[0x95] == 2) {
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        *(unsigned int*)(a + 0x8C) |= 0x10000010u;
        a[0x277] = 0x60;
        *(float*)(a + 0x78) = lbl_801FC89C[0];
        *(float*)(a + 0x7C) = lbl_801FC89C[0];
        *(float*)(a + 0x80) = lbl_801FC89C[0];
        fn_800FE8C0(actor, 1, 1);
    } else {
        fn_800FE8C0(actor, 1, 0);
    }
}

void fn_8007595C(void* actor)
{
    extern void (*lbl_8021A114[])(void*);
    lbl_8021A114[((unsigned char*)actor)[0x91]](actor);
}

void fn_80075994(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float func_801B5D1C(float);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC8A0[], lbl_801FC8A4[], lbl_801FC8A8[];
    extern const float lbl_801FC8AC[], lbl_801FC8B0[], lbl_801FC8B4[], lbl_801FC8B8[];
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    a[0x796] = 0;
    a[0x830] = 0;
    *(unsigned int*)(a + 0x7A8) &= ~0x10u;
    if (*(short*)(a + 0xA2) == 0) {
        *(float*)(a + 0x7AC) += lbl_801FC8A0[0];
        *(float*)(a + 0x70) = func_801B5D1C(*(float*)(a + 0x7AC)) * lbl_801FC8A4[0] * dt;
        while (*(float*)(a + 0x70) >= lbl_801FC8A8[0]) {
            *(float*)(a + 0x70) -= lbl_801FC8AC[0];
        }
        while (*(float*)(a + 0x70) <= lbl_801FC8B0[0]) {
            *(float*)(a + 0x70) += lbl_801FC8AC[0];
        }
        if (*(short*)(a + 0x9E) == 0) {
            if (*(short*)(a + 0x9C) > 1) {
                *(short*)(a + 0x9E) = 1;
                *(unsigned int*)(a + 0x8C) &= ~0x2000u;
            }
            ++*(short*)(a + 0x9C);
        }
        *(float*)(a + 0x2D4) = lbl_801FC8B4[0];
    }
    if (a[0x95] == 1) {
        *(float*)(a + 0xB0) += dt;
        if (*(float*)(a + 0xB0) >= lbl_801FC8B8[0]) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_80075B10(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* a = actor;
    switch (a[0x92]) {
    case 0:
        ++a[0x92];
        /* fall through */
    case 1:
        a[0x277] += 9.0f;
        if (a[0x277] >= 255.0f) {
            a[0x277] = 255;
            ++a[0x92];
        }
        *(float*)(a + 0x78) += 0.1f;
        *(float*)(a + 0x7C) += 0.1f;
        *(float*)(a + 0x80) += 0.1f;
        break;
    case 2:
        *(unsigned int*)(a + 0x8C) &= ~0x10000010u;
        *(unsigned int*)(a + 0x7A8) &= ~0x10u;
        *(float*)(a + 0x78) = 1.0f;
        *(float*)(a + 0x7C) = 1.0f;
        *(float*)(a + 0x80) = 1.0f;
        fn_800FE8C0(actor, 1, 0);
        break;
    }
}

void fn_80075C6C(void* actor) {
    extern void (*lbl_8021A11C[])(void*);
    extern void fn_80075CB8(void*);
    if (((unsigned char*)actor)[0x94] == 0x39) {
        lbl_8021A11C[((unsigned char*)actor)[0x91]](actor);
    } else {
        fn_80075CB8(actor);
    }
}

void fn_80075CB8(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8C0(void*, int, int);
    extern int fn_80129E1C(void*, int, int);
    extern void* fn_8019D610(void*, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern const float lbl_801FC8D8[], lbl_801FC8DC[], lbl_801FC8E0[], lbl_801FC8E4[];
    extern const float lbl_801FC8E8[], lbl_801FC8EC[], lbl_801FC8F0[], lbl_801FC8F4[];
    extern const float lbl_801FC8F8[], lbl_801FC8FC[];
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    float vector[3];

    *(float*)(a + 0x70) += fn_800E93E8(*(float*)(a + 0x70), *(float*)(a + 0x2EC), dt * lbl_801FC8D8[0]);
    while (*(float*)(a + 0x70) >= lbl_801FC8DC[0])
        *(float*)(a + 0x70) -= lbl_801FC8E0[0];
    while (*(float*)(a + 0x70) <= lbl_801FC8E4[0])
        *(float*)(a + 0x70) += lbl_801FC8E0[0];
    switch (a[0x92]) {
    case 0:
        if (*(short*)(a + 0xA0) == 0) {
            fn_800FE8C0(actor, 1, 0);
            break;
        }
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        a[0x830] = 0;
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC8E8[0] && a[0x7E7] == 0) {
            unsigned char* node = fn_8019D610(*(void**)(a + 0x84), 0);
            *(float*)(node + 0x64) = lbl_801FC8EC[0];
            a[0x7E7] = 0;
            *(float*)(a + 0x7EC) = lbl_801FC8F0[0];
            *(float*)(a + 0x7F0) = lbl_801FC8EC[0];
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(unsigned int*)(a + 0x7A8) &= ~0x10u;
            if (*(short*)(a + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short*)(a + 0xA2) = 1;
            ++a[0x92];
        } else if (*(float*)(a + 0x7EC) < lbl_801FC8EC[0] && a[0x2C0] == 0 &&
                   (a[0x95] != 1 || *(short*)(a + 0xA2) != 0)) {
            vector[0] = lbl_801FC8EC[0];
            vector[1] = lbl_801FC8F4[0];
            vector[2] = lbl_801FC8EC[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FC8F8[0], 0x2800, 10);
        }
        break;
    case 1:
    case 2:
    case 3:
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC8E8[0] && a[0x7E7] == 0) {
            if (a[0x92] == 1)
                fn_80129E1C(actor, 2, 0);
            ++a[0x92];
            if (a[0x92] > 3) {
                *(float*)(a + 0x7EC) = lbl_801FC8EC[0];
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float*)(a + 0x7EC) *= lbl_801FC8FC[0];
            }
        }
        break;
    }
}

void fn_80075F80(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E93E8(float, float, float);
    extern void* fn_8019D610(void*, int);
    extern void fn_800FE808(void*, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC900[], lbl_801FC904[], lbl_801FC908[], lbl_801FC90C[];
    extern const float lbl_801FC910[], lbl_801FC914[], lbl_801FC918[], lbl_801FC91C[];
    extern const float lbl_801FC920[], lbl_801FC924[], lbl_801FC928[], lbl_801FC92C[];
    extern const float lbl_801FC930[], lbl_801FC934[], lbl_801FC938[], lbl_801FC93C[];
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    float vector[3];

    *(float*)(a + 0x70) += fn_800E93E8(*(float*)(a + 0x70), *(float*)(a + 0x2EC), dt * lbl_801FC900[0]);
    while (*(float*)(a + 0x70) >= lbl_801FC904[0])
        *(float*)(a + 0x70) -= lbl_801FC908[0];
    while (*(float*)(a + 0x70) <= lbl_801FC90C[0])
        *(float*)(a + 0x70) += lbl_801FC908[0];
    switch (a[0x92]) {
    case 0: {
        unsigned char* node = fn_8019D610(*(void**)(a + 0x84), 0);
        *(float*)(node + 0x64) = lbl_801FC910[0];
        *(float*)(a + 0x7EC) = lbl_801FC914[0];
        a[0x830] = 0;
        *(short*)(a + 0xA2) = 0;
        a[0x7E7] = 2;
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        *(unsigned int*)(a + 0x7E8) = 0x80000100u;
        if (*(float*)(target + 0x68) > *(float*)(a + 0x68))
            *(float*)(a + 0x7F0) = lbl_801FC918[0];
        else
            *(float*)(a + 0x7F0) = lbl_801FC91C[0];
        *(float*)(a + 0x7B4) = *(float*)(a + 0x7F0);
        *(unsigned int*)(a + 0x7E8) = 0x80000100u;
        ++a[0x92];
    }
    case 1:
        fn_800FE808(actor, *(float*)(a + 0x7F0) * dt, *(float*)(a + 0x70));
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC920[0] && a[0x7E7] == 0) {
            fn_80005378(2, 12, lbl_801FC924[0]);
            a[0x7E7] = 0;
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(float*)(a + 0x7EC) = lbl_801FC928[0];
            *(float*)(a + 0x7B4) *= lbl_801FC92C[0];
            if (*(short*)(a + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short*)(a + 0xA2) = 1;
            ++a[0x92];
        }
        if (a[0x2C0] == 0) {
            vector[0] = lbl_801FC910[0];
            vector[1] = lbl_801FC930[0];
            vector[2] = lbl_801FC910[0];
            if (*(float*)(a + 0x7F0) < lbl_801FC910[0])
                vector[2] -= lbl_801FC934[0];
            else if (*(float*)(a + 0x7F0) > lbl_801FC910[0])
                vector[2] = lbl_801FC934[0];
            fn_800FE970(target, actor, 0, vector, lbl_801FC930[0], 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        fn_800FE808(actor, *(float*)(a + 0x7B4) * dt, *(float*)(a + 0x70));
    case 5:
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC920[0] && a[0x7E7] == 0) {
            if (a[0x92] == 2)
                fn_80129E1C(actor, 2, 0);
            ++a[0x92];
            if (a[0x92] > 5) {
                if (*(short*)(a + 0xA2) == 0)
                    fn_80129E1C(actor, 2, 0);
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float*)(a + 0x7EC) *= lbl_801FC938[0];
                *(float*)(a + 0x7B4) *= lbl_801FC93C[0];
            }
        }
        break;
    }
}

void fn_8007631C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void* fn_8019D610(void*, int);
    extern void fn_800FE808(void*, float, float);
    extern int fn_80005378(int, int, float);
    extern int fn_80129E1C(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC940[], lbl_801FC944[], lbl_801FC948[], lbl_801FC94C[];
    extern const float lbl_801FC950[], lbl_801FC954[], lbl_801FC958[], lbl_801FC95C[];
    extern const float lbl_801FC960[], lbl_801FC964[], lbl_801FC968[], lbl_801FC96C[];
    extern const float lbl_801FC970[], lbl_801FC974[];
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    float vector1[3], vector2[3];

    switch (a[0x92]) {
    case 0: {
        unsigned char* node = fn_8019D610(*(void**)(a + 0x84), 0);
        *(float*)(node + 0x64) = lbl_801FC940[0];
        *(float*)(a + 0x70) = lbl_801FC940[0];
        *(float*)(a + 0x7EC) = lbl_801FC944[0];
        a[0x830] = 0;
        *(short*)(a + 0xA2) = 0;
        a[0x7E7] = 2;
        *(unsigned int*)(a + 0x7E8) = 0x80000100u;
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        if (*(float*)(target + 0x68) > *(float*)(a + 0x68)) {
            a[0x92] = 2;
            *(float*)(a + 0x7F0) = lbl_801FC948[0];
        } else {
            a[0x92] = 1;
            *(float*)(a + 0x7F0) = lbl_801FC94C[0];
        }
        if (*(float*)(target + 0x68) > *(float*)(a + 0x68)) goto right;
    }
    case 1: {
        fn_800FE808(actor, *(float*)(a + 0x7F0) * dt, *(float*)(a + 0x70));
        *(float*)(a + 0x7EC) += dt * lbl_801FC950[0];
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC954[0] && a[0x7E7] == 0) {
            fn_80005378(2, 12, lbl_801FC958[0]);
            a[0x7E7] = 0;
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(float*)(a + 0x7EC) = lbl_801FC95C[0];
            *(float*)(a + 0x7B4) = lbl_801FC960[0];
            if (*(short*)(a + 0xA2) == 0) fn_80129E1C(actor, 2, 0);
            *(short*)(a + 0xA2) = 1;
            a[0x92] = 3;
        }
        if (a[0x2C0] == 0) {
            vector1[0] = lbl_801FC940[0];
            vector1[1] = lbl_801FC964[0];
            vector1[2] = lbl_801FC940[0];
            if (*(float*)(a + 0x7F0) < lbl_801FC940[0]) vector1[2] -= lbl_801FC968[0];
            else if (*(float*)(a + 0x7F0) > lbl_801FC940[0]) vector1[2] = lbl_801FC968[0];
            fn_800FE970(target, actor, 0, vector1, lbl_801FC964[0], 0x2800, 10);
        }
        break;
    }
    case 2: {
right:
        fn_800FE808(actor, *(float*)(a + 0x7F0) * dt, *(float*)(a + 0x70));
        *(float*)(a + 0x7EC) += dt * lbl_801FC950[0];
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC954[0] && a[0x7E7] == 0) {
            fn_80005378(2, 12, lbl_801FC958[0]);
            a[0x7E7] = 0;
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(float*)(a + 0x7EC) = lbl_801FC95C[0];
            *(float*)(a + 0x7B4) = lbl_801FC96C[0];
            if (*(short*)(a + 0xA2) == 0) fn_80129E1C(actor, 2, 0);
            *(short*)(a + 0xA2) = 1;
            a[0x92] = 3;
        }
        if (a[0x2C0] == 0) {
            vector2[0] = lbl_801FC940[0];
            vector2[1] = lbl_801FC964[0];
            vector2[2] = lbl_801FC940[0];
            if (*(float*)(a + 0x7F0) < lbl_801FC940[0]) vector2[2] -= lbl_801FC968[0];
            else if (*(float*)(a + 0x7F0) > lbl_801FC940[0]) vector2[2] = lbl_801FC968[0];
            fn_800FE970(target, actor, 0, vector2, lbl_801FC964[0], 0x2800, 10);
        }
        break;
    }
    case 3:
    case 4:
    case 5:
        fn_800FE808(actor, *(float*)(a + 0x7B4) * dt, *(float*)(a + 0x70));
    case 6:
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC954[0] && a[0x7E7] == 0) {
            if (a[0x92] == 3) fn_80129E1C(actor, 2, 0);
            ++a[0x92];
            if (a[0x92] > 6) {
                if (*(short*)(a + 0xA2) == 0) fn_80129E1C(actor, 2, 0);
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float*)(a + 0x7EC) *= lbl_801FC970[0];
                *(float*)(a + 0x7B4) *= lbl_801FC974[0];
            }
        }
        break;
    }
}

void fn_8007675C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E93E8(float, float, float);
    extern void* fn_8019D610(void*, int);
    extern int fn_80129E1C(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FC978[], lbl_801FC97C[], lbl_801FC980[], lbl_801FC984[];
    extern const float lbl_801FC988[], lbl_801FC98C[], lbl_801FC990[], lbl_801FC994[];
    extern const float lbl_801FC998[], lbl_801FC99C[], lbl_801FC9A0[], lbl_801FC9A4[];
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    *(float*)(a + 0x70) += fn_800E93E8(*(float*)(a + 0x70), *(float*)(a + 0x2EC), dt * lbl_801FC978[0]);
    while (*(float*)(a + 0x70) >= lbl_801FC97C[0])
        *(float*)(a + 0x70) -= lbl_801FC980[0];
    while (*(float*)(a + 0x70) <= lbl_801FC984[0])
        *(float*)(a + 0x70) += lbl_801FC980[0];
    switch (a[0x92]) {
    case 0: {
        unsigned char* node = fn_8019D610(*(void**)(a + 0x84), 0);
        *(float*)(node + 0x64) = lbl_801FC988[0];
        a[0x830] = 0;
        *(short*)(a + 0xA2) = 0;
        a[0x7E7] = 1;
        *(float*)(a + 0x7EC) = lbl_801FC98C[0];
        *(float*)(a + 0x7F0) = lbl_801FC988[0];
        *(unsigned int*)(a + 0x7E8) = 0x80000100u;
        a[0x796] = 0;
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        ++a[0x92];
    }
    /* Fall through to the initial velocity update. */
    case 1:
        {
            float velocity = *(float*)(a + 0x7EC);
            *(float*)(a + 0x7EC) = dt *
                (velocity > lbl_801FC988[0] ? lbl_801FC990[0] : lbl_801FC994[0]) + velocity;
        }
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC998[0] && a[0x7E7] == 0) {
            a[0x7E7] = 0;
            *(float*)(a + 0x7EC) = lbl_801FC99C[0];
            *(float*)(a + 0x7F0) = lbl_801FC988[0];
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(unsigned int*)(a + 0x7A8) &= ~0x10u;
            if (*(short*)(a + 0xA2) == 0)
                fn_80129E1C(actor, 2, 0);
            *(short*)(a + 0xA2) = 1;
            ++a[0x92];
        } else if (*(float*)(a + 0x7EC) < lbl_801FC988[0] && a[0x2C0] == 0) {
            fn_800FE970(target, actor, 0, 0, lbl_801FC9A0[0], 0x2800, 10);
        }
        break;
    case 2:
    case 3:
    case 4:
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) + lbl_801FC998[0] && a[0x7E7] == 0) {
            if (a[0x92] == 2)
                fn_80129E1C(actor, 2, 0);
            ++a[0x92];
            if (a[0x92] > 4) {
                if (*(short*)(a + 0xA2) == 0)
                    fn_80129E1C(actor, 2, 0);
                *(float*)(a + 0x7EC) = lbl_801FC988[0];
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float*)(a + 0x7EC) *= lbl_801FC9A4[0];
            }
        }
        break;
    }
}

void fn_80076A7C(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FC9A8[][2];
    extern void fn_800FA450(void*, int);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_800F947C(int, void*, unsigned char);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void fn_800A1198(void*);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* effect;
    unsigned int i;
    unsigned int direction;

    if (*(int*)(a + 0x82C) < 0 && a[0x94] == 0x39)
        fn_800FA450(target, 1);
    fn_80129E1C(actor, 3, 0);
    fn_800F947C(0, a + 0x60, a[0x831]);
    direction = 1;
    if (*(float*)(a + 0x68) - 26.0f <= *(float*)(target + 0x68) &&
        *(float*)(target + 0x68) <= *(float*)(a + 0x68) + 26.0f) {
        if (*(float*)(target + 0x64) >= *(float*)(a + 0x64)) direction = 0;
    } else {
        direction = 3;
        if (*(float*)(target + 0x68) >= *(float*)(a + 0x68)) direction = 2;
    }
    for (i = 0; i <= 3; ++i) {
        if (a[0x94] == 0x39) {
            effect = fn_800C513C(i + 0x211, 2, a + 0x60);
        } else {
            effect = fn_800C513C(i + 0x20A, 2, a + 0x60);
        }
        if (effect) {
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x98) = 1.5f;
            switch (direction) {
            case 0:
                *(float*)(effect + 0x5C) = (-10.0f) - (float)(i * (fn_8019D630() & 3));
                *(float*)(effect + 0x60) = fn_8019D704() * i;
                break;
            case 1:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 3)) + 15.0f;
                *(float*)(effect + 0x60) = fn_8019D704() * i;
                break;
            case 2:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = (-3.0f) - (float)(i * (fn_8019D630() & 3));
                break;
            case 3:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            *(float*)(effect + 0x60) *= 1.5f;
            *(float*)(effect + 0x44) += lbl_801FC9A8[i][0];
            *(float*)(effect + 0x48) += lbl_801FC9A8[i][1];
            *(float*)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    if (a[0x94] == 0x39) {
        for (i = 0; i <= 2; ++i) {
            if (a[0x94] == 0x39) {
                effect = fn_800C513C(i + 0x215, 2, a + 0x60);
            } else {
                effect = fn_800C513C(i + 0x20E, 2, a + 0x60);
            }
            if (effect) {
                *(unsigned int*)(effect + 0x248) |= 0x40000u;
                effect[0x24C] = a[0x794];
                *(float*)(effect + 0xC4) = 0.97f;
                *(float*)(effect + 0x98) = 1.5f;
                *(float*)(effect + 0x70) = -1.3f;
                *(float*)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f;
                switch (direction) {
                case 0:
                    *(float*)(effect + 0x5C) = (-10.0f) - (float)(i * (fn_8019D630() & 7));
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 1)) + 0.5f;
                    break;
                case 1:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 10.0f;
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 0.5f;
                    break;
                case 2:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 9.0f;
                    *(float*)(effect + 0x60) = (-3.0f) - (float)(i * (fn_8019D630() & 3));
                    break;
                case 3:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 9.0f;
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                    break;
                }
            }
        }
    }
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
    fn_800A1198(actor);
}

void fn_80077070(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80077098(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
}

void fn_800770A8(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_800770D0(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021A218[])(void*);
    extern const float lbl_801FCA28[];
    extern unsigned char lbl_8021A250[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;

    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
            *(float*)(a + 0x64) = *(float*)(a + 0x260) = *(float*)(a + 0x2E0);
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            lbl_8021A218[a[0x90]](actor);
        } else {
            a[0x830] = 0;
        }
        *(float*)(a + 0x60) = lbl_801FCA28[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021A250);
        }
        fn_800DD4C4(actor);
    }
}

void fn_800771D0(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_8019D610(void*, int);
    extern float fn_800E90A4(float*, float*);
    extern float func_801B5C1C(float);
    extern const float lbl_801FCA2C[], lbl_801FCA30[], lbl_801FCA34[];
    extern const float lbl_801FCA38[], lbl_801FCA3C[], lbl_801FCA40[];
    extern const float lbl_801FCA44[], lbl_801FCA48[], lbl_801FCA4C[], lbl_801FCA50[];
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    unsigned char* collision = a + 0x5E8;
    float dt = *(float*)(context + 0x52484);
    unsigned char* player = lbl_802C6280;
    float position[3];
    unsigned char* node;

    if (a[0x90] == 3) return;
    if (*(short*)(collision + 0x102) == 0) {
        if (*(unsigned int*)(context + 0xA80) & 0x800000u) return;
        if (*(short*)(a + 0xA2) != 0) {
            *(float*)(a + 0xB0) -= dt;
            if (*(float*)(a + 0xB0) < lbl_801FCA2C[0]) {
                if (*(unsigned int*)(context + 0xAA4) & 0x40000000u) {
                    fn_800FE8C0(actor, 3, 1);
                } else {
                    fn_800FE8C0(actor, 3, 0);
                }
                return;
            }
            if (*(float*)(a + 0xB0) <= lbl_801FCA30[0]) {
                if (a[0x275] > 60) {
                    a[0x275] -= 6;
                    if (a[0x275] < 60) a[0x275] = 60;
                }
                if (a[0x276] > 60) {
                    a[0x276] -= 6;
                    if (a[0x276] < 60) a[0x276] = 60;
                }
                *(float*)(a + 0xAC) += dt * lbl_801FCA34[0];
                while (*(float*)(a + 0xAC) >= lbl_801FCA38[0]) {
                    *(float*)(a + 0xAC) -= lbl_801FCA3C[0];
                }
                while (*(float*)(a + 0xAC) <= lbl_801FCA40[0]) {
                    *(float*)(a + 0xAC) += lbl_801FCA3C[0];
                }
                *(float*)(a + 0x78) = func_801B5C1C(*(float*)(a + 0xAC)) * lbl_801FCA44[0] * dt + lbl_801FCA48[0];
                *(float*)(a + 0x7C) = func_801B5C1C(*(float*)(a + 0xAC)) * lbl_801FCA44[0] * dt + lbl_801FCA48[0];
                {
                    float wave = func_801B5C1C(*(float*)(a + 0xAC)) * lbl_801FCA44[0];
                    unsigned char* pulse_context = lbl_803381B0;
                    *(float*)(a + 0x80) = wave * dt + lbl_801FCA48[0];
                    if (*(unsigned int*)(pulse_context + 0xAA4) & 0x40000000u) {
                        fn_800FE8C0(actor, 3, 1);
                    }
                }
            }
        } else {
            node = fn_8019D610(*(void**)(player + 0x84), 1);
            position[0] = *(float*)(node + 0x60) + *(float*)(player + 0x60);
            position[1] = *(float*)(node + 0x64) + *(float*)(player + 0x64);
            position[2] = *(float*)(node + 0x68) + *(float*)(player + 0x68);
            if (fn_800E90A4((float*)(a + 0x60), position) <= lbl_801FCA4C[0]) {
                *(short*)(a + 0xA2) = 1;
                *(float*)(a + 0xB0) = lbl_801FCA50[0];
            }
        }
    } else {
        *(short*)(a + 0xFAC) = 1000;
    }
}

void fn_80077468(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_801A8D30(void*, float);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_8021A288[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) =
        (*(unsigned int*)((unsigned char*)actor + 0x8C) & 0xFFFF68FFu) | 0x100010u;
    *(float*)((unsigned char*)actor + 0x2E8) = 10000.0f;
    fn_800DD9A0(actor, lbl_8021A288);
    fn_801A8D30(actor, 1.6f);
    *(short*)((unsigned char*)actor + 0xFAC) = 1000;
    *(float*)((unsigned char*)actor + 0x70) = 0.0f;
    fn_800FE8C0(actor, 1, 0);
}

void fn_800774F8(void* actor)
{
    extern void* fn_8019D610(void*, int);
    extern float func_801B5D1C(float);
    extern const float lbl_801FCA60[], lbl_801FCA64[], lbl_801FCA68[], lbl_801FCA6C[], lbl_801FCA70[];
    unsigned char* a = actor;
    unsigned char* node;
    a[0x796] = 0;
    a[0x830] = 0;
    *(unsigned int*)(a + 0x7A8) &= ~0x10u;
    node = fn_8019D610(*(void**)(a + 0x84), 0);
    *(float*)(a + 0x7AC) += lbl_801FCA60[0];
    while (*(float*)(a + 0x7AC) >= lbl_801FCA64[0]) {
        *(float*)(a + 0x7AC) -= lbl_801FCA68[0];
    }
    while (*(float*)(a + 0x7AC) <= lbl_801FCA6C[0]) {
        *(float*)(a + 0x7AC) += lbl_801FCA68[0];
    }
    *(float*)(node + 0x64) += func_801B5D1C(*(float*)(a + 0x7AC)) * lbl_801FCA70[0];
}

void fn_800775E4(void* actor)
{
    extern void (*lbl_8021A234[])(void*);
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x1000u;
    lbl_8021A234[((unsigned char*)actor)[0x91]](actor);
}

void fn_8007762C(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80077654(void* actor)
{
    struct Record { unsigned int first[7]; float amount; unsigned int rest[6]; };
    extern const struct Record lbl_801FCA74;
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_80129E1C(void*, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern float fn_8019D6A4(void);
    extern void* fn_8019D610(void*, int);
    extern void* fn_800C513C(int, int, void*);
    extern void* fn_800A1FE0(void*, void*);
    extern void* fn_800A2080(void*, void*);
    extern int fn_800A1DF8(void*, void*, int);
    extern void* fn_800DD9A0(void*, void*);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    float vector[3];
    struct Record record = lbl_801FCA74;
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* effect;
    unsigned int i;
    float dt = *(float*)(lbl_803381B0 + 0x52484);

    switch (a[0x92]) {
    case 0:
        *(unsigned int*)(a + 0x7A8) |= 0x10U;
        *(unsigned int*)(a + 0x8C) &= 0xFFFF6FFBU;
        fn_80129E1C(actor, 0, 0);
        for (i = 0; i <= 4; ++i) {
            vector[0] = 0.0f;
            effect = 0;
            switch (i) {
            case 0:
                vector[1] = (fn_8019D630() & 3U) * i + 10.0f;
                vector[2] = fn_8019D704() * 10.0f;
                effect = fn_800C513C(0x22F, 2, (unsigned char*)fn_8019D610(*(void**)(a + 0x84), 0) + 0xA0);
                if (effect) *(float*)(effect + 0x98) = 2.0f;
                break;
            case 1:
                vector[1] = (fn_8019D630() & 3U) * i + 17.0f;
                vector[2] = fn_8019D704() * 7.0f;
                effect = fn_800C513C(0x230, 2, (unsigned char*)fn_8019D610(*(void**)(a + 0x84), 0) + 0xA0);
                if (effect) {
                    *(float*)(effect + 0x98) = 2.0f;
                    *(float*)(effect + 0x44) -= 20.0f;
                    *(float*)(effect + 0x48) -= 40.0f;
                }
                break;
            case 2:
                vector[1] = ((fn_8019D630() & 7U) * i) + 8.0f;
                vector[2] = -4.0f - ((fn_8019D630() & 3U) * i);
                effect = fn_800C513C(0x231, 2, (unsigned char*)fn_8019D610(*(void**)(a + 0x84), 0) + 0xA0);
                if (effect) {
                    *(float*)(effect + 0x98) = 2.0f;
                    *(float*)(effect + 0x44) -= 40.0f;
                    *(float*)(effect + 0x48) += 40.0f;
                }
                break;
            case 3:
                vector[1] = ((fn_8019D630() & 7U) * i) + -8.0f;
                vector[2] = ((fn_8019D630() & 3U) * i) + 4.0f;
                effect = fn_800C513C(0x232, 2, (unsigned char*)fn_8019D610(*(void**)(a + 0x84), 0) + 0xA0);
                if (effect) {
                    *(float*)(effect + 0x98) = 2.0f;
                    *(float*)(effect + 0x44) -= 40.0f;
                    *(float*)(effect + 0x48) -= 40.0f;
                }
                break;
            case 4:
                vector[1] = ((fn_8019D630() & 3U) * i) + 15.0f;
                vector[2] = fn_8019D704() * i;
                effect = fn_800C513C(0x233, 2, (unsigned char*)fn_8019D610(*(void**)(a + 0x84), 0) + 0xA0);
                if (effect) {
                    *(float*)(effect + 0x98) = 2.0f;
                    *(float*)(effect + 0x44) -= 60.0f;
                    *(float*)(effect + 0x48) += 40.0f;
                }
                break;
            }
            if (effect) {
                *(float*)(effect + 0xC4) = 0.97f;
                *(float*)(effect + 0x70) = -1.3f;
                *(float*)(effect + 0x98) = 0.7f;
                /* The original keeps this random call and overwritten store. */
                *(float*)(effect + 0x5C) = fn_8019D6A4() * 2;
                *(float*)(effect + 0x5C) = vector[1];
                *(float*)(effect + 0x60) = vector[2] * 1.2f;
                *(float*)(effect + 0x88) = (i + 2) * 360.0f * 0.000244140625f;
            }
        }
        if (a[0x91]) {
            effect = fn_800A1FE0(actor, 0);
        } else {
            effect = fn_800A2080(actor, 0);
            fn_80129D10(0, 0x70);
        }
        if (!effect) *(unsigned int*)(a + 0x7A8) |= 0x80000000U;
        *(void**)(a + 0xFE0) = effect;
        *(float*)(a + 0x78) = 1.0f;
        *(float*)(a + 0x7C) = 1.0f;
        *(float*)(a + 0x80) = 1.0f;
        *(float*)(a + 0xA4) = 0.0f;
        a[0x796] = 0;
        ++a[0x92];
        break;
    case 1:
        if (a[0x91]) {
            if (fn_800A1DF8(actor, *(void**)(a + 0xFE0), 1)) {
                *(void**)(a + 0xFE0) = 0;
                *(unsigned int*)(a + 0x7A8) |= 0x80000000U;
            }
        } else {
            *(float*)(a + 0xA4) += dt;
            if (*(float*)(a + 0xA4) < 9.0f) {
                if (a[0x796] == 0) {
                    record.amount = 50.0f;
                    fn_800DD9A0(actor, &record);
                    fn_800FE970(target, actor, 0, 0, record.amount, 0x22800, 10);
                }
            } else {
                *(unsigned int*)(a + 0x7A8) |= 0x80000000U;
            }
        }
        break;
    }
}

void fn_80077C2C(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80077C54(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000U;
}

void fn_80077C64(void* actor)
{
}

void fn_80077C68(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021A2C0[])(void*);
    extern unsigned char lbl_8021A2DC[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    extern unsigned char lbl_8021A314[];
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    float dt = *(float*)(context + 0x52484);
    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) a[0x15B] = 0;
    if (a[0x15B] == 0) {
        if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2E0);
            *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0 && a[0x7D0] != 0 && (*(unsigned int*)(a + 0x7A8) & 0x20u) == 0) {
            *(float*)(a + 0x7EC) -= dt * 1.8f;
            if (*(float*)(a + 0x7EC) < -20.0f) *(float*)(a + 0x7EC) = -20.0f;
            *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        }
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2D4);
            *(float*)(a + 0x64) = *(float*)(a + 0x2D4);
            *(int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = 0.0f;
            *(float*)(a + 0x7F0) = 0.0f;
            a[0x7E7] = 0;
        }
        lbl_8021A2C0[a[0x90]](actor);
        if (*(unsigned int*)(a + 0x7A8) & 1u) *(float*)(a + 0x60) = 0.0f;
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021A2DC);
            fn_800DD9A0(actor, lbl_8021A314);
        }
        fn_800DD4C4(actor);

    }
}

void fn_80077E0C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800FE8C0(void*, int, int);
    struct Actor { unsigned char pad[0xFAC]; short timer; };
    unsigned char* work = (unsigned char*)actor + 0x5E8;
    if (*(short*)(work + 0x102) != 0) {
        unsigned char* record = *(unsigned char**)(work + 0xC0);
        ((struct Actor*)actor)->timer = 1000;
        if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) != 0) {
            if ((*(unsigned int*)(record + 0x38) & 0x10u) != 0) {
                fn_800FE8C0(actor, 2, 5);
            } else {
                fn_800FE8C0(actor, 2, 4);
            }
        }
    }
}

void fn_80077E7C(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_801A8D30(void*, float);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_8021A34C[];
    extern const float lbl_801FCB24[];
    extern const float lbl_801FCB28[];
    extern const float lbl_801FCB2C[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) &= 0xFFFF68FFu;
    *(float*)((unsigned char*)actor + 0x2E8) = lbl_801FCB24[0];
    fn_800DD9A0(actor, lbl_8021A34C);
    if (((unsigned char*)actor)[0x95] == 0) {
        fn_801A8D30(actor, lbl_801FCB28[0]);
    }
    *(short*)((unsigned char*)actor + 0xFAC) = 1000;
    *(float*)((unsigned char*)actor + 0x70) = lbl_801FCB2C[0];
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 1u;
    fn_800FE8C0(actor, 1, 0);
}

void fn_80077F1C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float func_801B5D1C(float);
    extern const float lbl_801FCB30[], lbl_801FCB34[], lbl_801FCB38[], lbl_801FCB3C[], lbl_801FCB40[], lbl_801FCB44[], lbl_801FCB48[];
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    a[0x796] = 0;
    a[0x2C0] = 0;
    a[0x830] = 0;
    *(unsigned int*)(a + 0x7A8) &= ~0x10u;
    *(float*)(a + 0x7EC) = dt * lbl_801FCB30[0];
    if (*(short*)(a + 0xA2) == 0) {
        if (*(short*)(a + 0xA0) > 1) {
            *(short*)(a + 0xA2) = 1;
            *(unsigned int*)(a + 0x8C) &= ~0x2000u;
        }
        ++*(short*)(a + 0xA0);
    }
    *(float*)(a + 0x2D4) = lbl_801FCB34[0];
    *(float*)(a + 0x7AC) += lbl_801FCB38[0];
    while (*(float*)(a + 0x7AC) >= lbl_801FCB3C[0]) {
        *(float*)(a + 0x7AC) -= lbl_801FCB40[0];
    }
    while (*(float*)(a + 0x7AC) <= lbl_801FCB44[0]) {
        *(float*)(a + 0x7AC) += lbl_801FCB40[0];
    }
    *(float*)(a + 0x70) += func_801B5D1C(*(float*)(a + 0x7AC)) * lbl_801FCB48[0];
}

void fn_8007805C(void* actor)
{
    extern void fn_8007807C(void* actor);
    fn_8007807C(actor);
}

void fn_8007807C(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void*, int, int);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern float fn_8019D6A4(void);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    float vector[3];

    *(unsigned int*)(a + 0x7A8) |= 0x10u;
    *(unsigned int*)(a + 0x8C) |= 0x3000u;
    a[0x7D0] = 1;
    if (a[0x2C0] != 0) {
        fn_800FE8C0(actor, 3, 0);
    } else {
        vector[0] = 0.0f;
        vector[1] = -40.0f;
        vector[2] = 70.0f;
        fn_800FE970(target, actor, 0, vector, 30.0f, 0x82800, 100);
        vector[0] = 0.0f;
        vector[1] = -40.0f;
        vector[2] = 0.0f;
        fn_800FE970(target, actor, 0, vector, 30.0f, 0x82800, 100);
        vector[0] = 0.0f;
        vector[1] = -40.0f;
        vector[2] = -70.0f;
        fn_800FE970(target, actor, 0, vector, 30.0f, 0x82800, 100);
    }
    if (*(unsigned short*)(a + 0x98) & 1) {
        *(float*)(a + 0x70) += fn_8019D6A4() * 0.02f;
    } else {
        *(float*)(a + 0x70) -= fn_8019D6A4() * 0.02f;
    }
    if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) && a[0x7E7] == 0) {
        fn_800FE8C0(actor, 3, 0);
    }
}

void fn_80078220(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FCB64[][2];
    extern void fn_800F947C(int, void*, unsigned char);
    extern int fn_80129E1C(void*, int, int);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* effect;
    unsigned int i;
    float vector[3];

    fn_800F947C(0, a + 0x60, a[0x831]);
    fn_80129E1C(actor, 0, 0);
    for (i = 0; i <= 3; ++i) {
        effect = fn_800C513C(i + 0x25D, 2, a + 0x60);
        if (effect) {
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            switch (i) {
            case 0:
                *(float*)(effect + 0x5C) = 10.0f - (float)(i * (fn_8019D630() & 3));
                *(float*)(effect + 0x60) = fn_8019D704() * 2.0f;
                break;
            case 1:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 3)) + 15.0f;
                *(float*)(effect + 0x60) = -(fn_8019D704() * 3.0f);
                break;
            case 2:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = -3.0f - (float)(i * (fn_8019D630() & 3));
                break;
            case 3:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = fn_8019D704() * 2.0f + (-2.0f);
                break;
            }
            *(float*)(effect + 0x60) *= 1.5f;
            *(float*)(effect + 0x44) += lbl_801FCB64[i][0];
            *(float*)(effect + 0x48) += lbl_801FCB64[i][1];
            *(float*)(effect + 0x98) = 1.9f;
            *(float*)(effect + 0x88) = (float)i * 360.0f * 0.000244140625f;
        }
    }

    for (i = 1; i <= 2; ++i) {
        effect = fn_800C513C(0x25F, 2, a + 0x60);
        if (effect) {
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x5C) = fn_8019D704() * i * 2.0f + 15.0f;
            if (i & 1) *(float*)(effect + 0x60) = fn_8019D704() * 2.0f + (-2.0f);
            else *(float*)(effect + 0x60) = fn_8019D704() * 2.0f + 2.0f;
            *(float*)(effect + 0x60) *= 1.5f;
            *(float*)(effect + 0x44) += 85.0f;
            *(float*)(effect + 0x48) += (float)(i * 50);
            *(float*)(effect + 0x98) = 1.9f;
            *(float*)(effect + 0x7C) = -1.5707963705062866f;
            *(float*)(effect + 0x7C) += fn_8019D704() * 2.0f;
            *(float*)(effect + 0x88) = (float)((i & 1) ? -i : i) * 360.0f * 0.000244140625f;
        }
    }

    for (i = 1; i <= 2; ++i) {
        effect = fn_800C513C(0x25F, 2, a + 0x60);
        if (effect) {
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x5C) = fn_8019D704() * i + 15.0f;
            if (i & 1) *(float*)(effect + 0x60) = fn_8019D704() * 2.0f + (-2.0f);
            else *(float*)(effect + 0x60) = fn_8019D704() * 2.0f + 2.0f;
            *(float*)(effect + 0x60) *= 1.5f;
            *(float*)(effect + 0x44) += 70.0f;
            *(float*)(effect + 0x48) -= (float)(i * 50);
            *(float*)(effect + 0x98) = 1.9f;
            *(float*)(effect + 0x7C) = -1.5707963705062866f;
            *(float*)(effect + 0x7C) += fn_8019D704() * 2.0f;
            if (i & 1) {
                *(float*)(effect + 0x88) = (float)i * 360.0f * 0.000244140625f;
            } else {
                *(float*)(effect + 0x88) = (float)(-i) * 360.0f * 0.000244140625f;
            }
        }
    }

    for (i = 0; i <= 2; ++i) {
        effect = fn_800C513C(i + 0x261, 2, a + 0x60);
        if (effect) {
            float drag = 0.97f;
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(unsigned int*)(effect + 0x10C) = 0x1040100;
            *(float*)(effect + 0x44) += 90.0f;
            *(float*)(effect + 0x48) += (float)(i * 50);
            *(float*)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f;
            *(float*)(effect + 0xC4) = drag;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x88) = (float)((i & 1) ? -i * 3 : i * 3) * 360.0f * 0.000244140625f;
            *(float*)(effect + 0x7C) = -1.5707963705062866f;
            *(float*)(effect + 0x7C) += fn_8019D704() * 2.0f;
            *(float*)(effect + 0x98) = 2.0f;
            switch (i) {
            case 0:
                *(float*)(effect + 0x5C) = 13.0f - (float)(i * (fn_8019D630() & 7));
                *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 1) * 2) + (-0.5f);
                break;
            case 1:
                *(float*)(effect + 0x5C) = (float)(i * 2 * (fn_8019D630() & 7)) + 14.0f;
                *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 0.5f;
                break;
            case 2:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 9.0f;
                *(float*)(effect + 0x60) = -3.0f - (float)(i * (fn_8019D630() & 3));
                break;
            }
        }
    }

    for (i = 1; i <= 2; ++i) {
        effect = fn_800C513C(i + 0x261, 2, a + 0x60);
        if (effect) {
            float drag = 0.97f;
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(unsigned int*)(effect + 0x10C) = 0x1040100;
            *(float*)(effect + 0x44) += 80.0f;
            *(float*)(effect + 0x48) -= (float)(i * 50);
            *(float*)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f;
            *(float*)(effect + 0xC4) = drag;
            *(float*)(effect + 0x70) = -1.3f;
            *(float*)(effect + 0x88) = (float)((i & 1) ? i * 3 : -i * 3) * 360.0f * 0.000244140625f;
            *(float*)(effect + 0x7C) = -1.5707963705062866f;
            *(float*)(effect + 0x7C) += fn_8019D704() * 2.0f;
            *(float*)(effect + 0x98) = 2.0f;
            switch (i) {
            case 0:
                *(float*)(effect + 0x5C) = 14.0f - (float)i * fn_8019D704() * 2.0f;
                *(float*)(effect + 0x60) = (float)i * fn_8019D704() + (-0.5f);
                break;
            case 1:
                *(float*)(effect + 0x5C) = fn_8019D704() + 5.0f;
                *(float*)(effect + 0x60) = fn_8019D704() + 0.5f;
                break;
            case 2:
                *(float*)(effect + 0x5C) = fn_8019D704() * i * 2.0f + 9.0f;
                *(float*)(effect + 0x60) = -3.0f - fn_8019D704() * 2.0f;
                break;
            }
        }
    }

    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 60.0f;
    fn_800FE970(target, actor, 0, vector, 50.0f, 0x2800, 100);
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = -60.0f;
    fn_800FE970(target, actor, 0, vector, 50.0f, 0x2800, 100);
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
}

void fn_80078D38(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_80078D60(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x7A8) |= 0x80000000u;
}

void fn_80078D70(void* actor) {
}

void fn_80078D74(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FCC20[], lbl_801FCC24[];
    extern const float lbl_801FCC28[], lbl_801FCC2C[];
    extern void (*lbl_8021A464[])(void*);
    extern unsigned char lbl_8021A384[];
    extern void fn_800A28EC(void*, int);
    extern void fn_8019C5C0(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    float dt = *(float*)(context + 0x52484);

    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            *(float*)(a + 0x7EC) -= dt * lbl_801FCC20[0];
            if (*(float*)(a + 0x7EC) < lbl_801FCC24[0]) {
                *(float*)(a + 0x7EC) = lbl_801FCC24[0];
            }
            *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        }
        if (*(float*)(a + 0x2D4) <= lbl_801FCC28[0]) {
            *(float*)(a + 0x2D4) = lbl_801FCC2C[0];
        }
        if (*(float*)(a + 0x64) < *(float*)(a + 0x2D4)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2D4);
            *(float*)(a + 0x64) = *(float*)(a + 0x2D4);
            *(int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = lbl_801FCC2C[0];
            *(float*)(a + 0x7F0) = lbl_801FCC2C[0];
            a[0x7E7] = 0;
        }
        lbl_8021A464[a[0x90]](actor);
        if (*(unsigned int*)(a + 0x7A8) & 1u) {
            *(float*)(a + 0x60) = lbl_801FCC2C[0];
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_8019C5C0(actor);
    } else {
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021A384);
        }
        fn_800DD4C4(actor);
    }
}

void fn_80078EF0(void* actor)
{
    struct Position { float x, y, z; };
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_8021A3BC[];
    extern unsigned char lbl_8021A3F4[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x200000u;
    fn_800DD9A0(actor, lbl_8021A3BC);
    fn_800DD9A0(actor, lbl_8021A3F4);
    *(short*)((unsigned char*)actor + 0xFAC) = 1000;
    *(short*)((unsigned char*)actor + 0x9C) = 180;
    *(struct Position*)((unsigned char*)actor + 0x7AC) =
        *(struct Position*)((unsigned char*)actor + 0x60);
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
    ++((unsigned char*)actor)[0x90];
}

void fn_80078F90(void* actor)
{
    struct Position { float x, y, z; };
    extern unsigned char* lbl_803381B0;
    extern void* memset_like();
    extern double func_801B5398(double);
    extern double func_801B527C(double);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FCC30[], lbl_801FCC34[], lbl_801FCC40[], lbl_801FCC44[];
    extern const double lbl_801FCC38[];
    unsigned char* a = actor;
    struct Position delta;
    float step = *(float*)(lbl_803381B0 + 0x52484);

    memset_like(&delta, 0, sizeof(delta));
    *(float*)(a + 0x7EC) = step * lbl_801FCC30[0];
    switch (a[0x91]) {
    case 0:
        *(unsigned int*)(a + 0x7A8) &= ~0x80000000u;
        *(float*)(a + 0x26C) += lbl_801FCC34[0];
        delta.y = func_801B5398(*(float*)(a + 0x26C)) * lbl_801FCC38[0];
        *(float*)(a + 0x64) -= lbl_801FCC40[0];
        *(struct Position*)(a + 0x7AC) = *(struct Position*)(a + 0x60);
        break;
    case 1:
        *(float*)(a + 0x270) += lbl_801FCC34[0];
        delta.z = func_801B527C(*(float*)(a + 0x270)) * lbl_801FCC38[0];
        --*(short*)(a + 0x9C);
        *(float*)(a + 0x7EC) = lbl_801FCC44[0];
        if (*(short*)(a + 0x9C) < 0) {
            fn_800FE8C0(actor, 3, 0);
        }
        break;
    }
    *(float*)(a + 0x60) += delta.x;
    *(float*)(a + 0x64) += delta.y;
    *(float*)(a + 0x68) += delta.z;
}

void fn_8007910C(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 3, 0);
}

void fn_80079134(void* actor)
{
    struct Position { float x, y, z; };
    extern unsigned char* lbl_803381B0;
    extern void fn_801C8C60(float*, float*, float*);
    extern void fn_800EA618(void*, void*, int);
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, void*);
    extern const float lbl_801FCC48[];
    extern const float lbl_801FCC4C[];
    unsigned char* a = actor;
    unsigned char* child = *(unsigned char**)(lbl_803381B0 + 0xC78);
    float position[3];
    void* effect;
    while (child) {
        if (*(void**)(child + 0x250) == actor) {
            fn_801C8C60((float*)(child + 0x60), (float*)(a + 0x60), (float*)(child + 0x60));
            *(struct Position*)(child + 0x19C) = *(struct Position*)(child + 0x60);
            *(struct Position*)(child + 0x184) = *(struct Position*)(child + 0x19C);
            *(unsigned int*)(child + 0x8C) |= 0x40000u;
            fn_800EA618(child + 0x250, 0, 0);
        }
        child = *(unsigned char**)(child + 0x784);
    }
    fn_800067D0(*(signed char*)(a + 0x794), *(unsigned int*)(a + 0x8C) & 0x80000u,
                a + 0x60, a + 0x6C, 0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float*)((unsigned char*)effect + 0x9C) = lbl_801FCC48[0];
        *(float*)((unsigned char*)effect + 0x98) = lbl_801FCC4C[0];
    }
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
}

void fn_8007924C(void* actor) {
}

void fn_80079250(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FCC50[], lbl_801FCC54[], lbl_801FCC58[];
    extern const float lbl_801FCC5C[], lbl_801FCC60[], lbl_8021A544[];
    extern unsigned char lbl_8021A528[];
    extern void (*lbl_8021A560[])(void*);
    extern int fn_80005378(int, int, float);
    extern void* fn_800DD9A0(void*, void*);
    extern void* fn_800FE970(void*, void*, int, float*, float, int, int);
    extern void fn_800A28EC(void*, int);
    extern int fn_801208B0(int handle);
    extern void fn_8019C5C0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* context = lbl_803381B0;
    float dt = *(float*)(context + 0x52484);

    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (a[0x95] != 2) {
            if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
                *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
            }
            *(float*)(a + 0x7EC) -= dt + dt;
            if (*(float*)(a + 0x7EC) < lbl_801FCC50[0]) {
                *(float*)(a + 0x7EC) = lbl_801FCC50[0];
            }
            *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
            if (*(float*)(a + 0x64) < *(float*)(a + 0x2D4) + lbl_801FCC54[0]) {
                if (*(int*)(a + 0x7E8) < 0 && a[0x95] != 1) {
                    fn_80005378(2, 30, lbl_801FCC58[0]);
                }
                *(float*)(a + 0x64) = *(float*)(a + 0x260) = *(float*)(a + 0x2D4) + lbl_801FCC54[0];
                *(int*)(a + 0x7E8) = 0;
                *(float*)(a + 0x7F0) = *(float*)(a + 0x7EC) = lbl_801FCC5C[0];
                a[0x7E7] = 0;
            } else if (*(float*)(a + 0x64) - (*(float*)(a + 0x2D4) + lbl_801FCC54[0]) > lbl_801FCC60[0]) {
                *(unsigned int*)(a + 0x7E8) = 0x80000000u;
            }
        }
        lbl_8021A560[a[0x90]](actor);
        if (a[0x95] != 2 && a[0x90] <= 1) {
            if (*(short*)(a + 0x9C) <= 0) {
                fn_800DD9A0(actor, lbl_8021A528);
            }
            fn_800FE970(target, actor, 0, 0, lbl_8021A544[0], 0x20005800, 10);
        }
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        if (*(int*)(a + 0x81C)) {
            fn_801208B0(*(int*)(a + 0x81C));
        }
        *(int*)(a + 0x81C) = 0;
        fn_8019C5C0(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_80079468(void* actor)
{
    ((unsigned char*)actor)[0x830] = 0;
}

void fn_80079474(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern const float lbl_801FCC64[];
    extern unsigned char lbl_8021A4B8[];
    extern unsigned char lbl_8021A4F0[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) =
        ((*(unsigned int*)((unsigned char*)actor + 0x8C) | 0x7B707u) & ~0x700u) | 0x10100000u;
    *(float*)((unsigned char*)actor + 0x2E8) = lbl_801FCC64[0];
    ((unsigned char*)actor)[0x830] = 0;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
    *(short*)((unsigned char*)actor + 0xFAC) = 20000;
    fn_800DD9A0(actor, lbl_8021A4B8);
    fn_800DD9A0(actor, lbl_8021A4F0);
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(float*)((unsigned char*)actor + 0x2E8) = lbl_801FCC64[0];
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
    ++((unsigned char*)actor)[0x90];
}

void fn_80079520(void* actor)
{
    extern void (*lbl_8021A57C[3])(void*);
    lbl_8021A57C[((unsigned char*)actor)[0x95]](actor);
}

void fn_80079558(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_80129E1C(void*, int, int);
    extern int fn_801208B0(int);
    extern int fn_80005378(int, int, float);
    extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern const float lbl_801FCC68[], lbl_801FCC6C[], lbl_801FCC70[], lbl_801FCC74[];
    extern const float lbl_801FCC78[], lbl_801FCC7C[], lbl_801FCC80[], lbl_801FCC84[];
    extern const float lbl_801FCC88[], lbl_801FCC8C[], lbl_801FCC90[], lbl_801FCC94[], lbl_801FCC98[];
    unsigned char* a = actor;
    unsigned char* collision = a + 0x5E8;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    float step;
    switch (a[0x91]) {
    case 0:
        ++a[0x91];
        break;
    case 1:
        *(float*)(a + 0xA4) += dt;
        if (*(float*)(a + 0xA4) > lbl_801FCC68[0]) {
            *(int*)(a + 0x81C) = fn_80129E1C(actor, 2, 0);
            *(float*)(a + 0xA4) = lbl_801FCC6C[0];
        }
        step = *(float*)(a + 0x270) * dt;
        *(float*)(a + 0x68) += step;
        *(float*)(a + 0x6C) += step * lbl_801FCC70[0] * lbl_801FCC74[0] / lbl_801FCC78[0];
        if (*(float*)(a + 0x270) < lbl_801FCC7C[0]) {
            *(float*)(a + 0x270) += lbl_801FCC80[0];
        }
        if (*(short*)(collision + 0x100) != 0) {
            fn_80005378(2, 5, lbl_801FCC84[0]);
            if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x08000000u) == 0) {
                *(float*)(a + 0x270) *= lbl_801FCC88[0];
            }
            fn_801208B0(*(int*)(a + 0x81C));
            *(int*)(a + 0x81C) = 0;
        }
        if (*(float*)(a + 0x68) > lbl_801FCC8C[0]) {
            *(float*)(a + 0x68) = lbl_801FCC8C[0];
            a[0x91] = 3;
        }
        break;
    case 2:
        break;
    case 3:
        if (*(int*)(a + 0x81C) != 0) {
            fn_801208B0(*(int*)(a + 0x81C));
            *(int*)(a + 0x81C) = 0;
        }
        fn_80129E1C(actor, 1, 0);
        fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_801FCC74[0], 255,
                    lbl_801FCC6C[0], lbl_801FCC90[0], lbl_801FCC94[0], 0, 0);
        if (a[0x95] != 1) {
            fn_80005378(2, 30, lbl_801FCC98[0]);
        }
        ++a[0x91];
        break;
    case 4:
        *(short*)(a + 0x9C) = 30;
        *(float*)(a + 0x68) = lbl_801FCC8C[0];
        break;
    }
    --*(short*)(a + 0x9C);
    --*(short*)(a + 0x9E);
    if (*(short*)(a + 0x9C) <= 0) *(short*)(a + 0x9C) = 0;
    if (*(short*)(a + 0x9E) <= 0) *(short*)(a + 0x9E) = 0;
}

void fn_800797E8(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_80129E1C(void*, int, int);
    extern int fn_80005378(int, int, float);
    extern int fn_8019D630(void);
    extern void fn_80079AE0(void*, float);
    extern void* fn_800DD9A0(void*, void*);
    extern unsigned char lbl_8021A528[];
    extern const float lbl_801FCC9C[], lbl_801FCCA0[], lbl_801FCCA4[];
    extern const float lbl_801FCCA8[], lbl_801FCCAC[], lbl_801FCCB0[];
    extern const float lbl_801FCCB4[], lbl_801FCCB8[], lbl_801FCCC8[], lbl_801FCCCC[];
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    switch (a[0x91]) {
    case 0:
        *(unsigned int*)(a + 0x7A8) &= ~1u;
        *(unsigned int*)(a + 0x8C) &= ~0xB000u;
        *(float*)(a + 0xA4) = lbl_801FCC9C[0];
        ++a[0x91];
        break;
    case 1:
        if (*(unsigned int*)(a + 0xA14) & 0x40000000u) {
            ++a[0x91];
            *(float*)(a + 0xA4) = lbl_801FCC9C[0];
        }
        break;
    case 2:
        *(float*)(a + 0xA4) += dt;
        if (*(float*)(a + 0xA4) > lbl_801FCCA0[0]) {
            fn_80129E1C(actor, 2, 0);
            *(float*)(a + 0xA4) = lbl_801FCC9C[0];
            *(float*)(a + 0xA8) = lbl_801FCCA4[0];
            ++a[0x91];
        }
        break;
    case 3:
        *(float*)(a + 0x60) += dt * -1.0f;
        if (*(float*)(a + 0x60) <= lbl_801FCCA8[0]) {
            *(float*)(a + 0x60) = lbl_801FCCA8[0];
        }
        *(float*)(a + 0x6C) += dt * lbl_801FCCAC[0];
        *(float*)(a + 0xA4) += dt * lbl_801FCCAC[0];
        *(float*)(a + 0xA8) += dt;
        if (*(float*)(a + 0xA8) >= lbl_801FCCA4[0]) {
            *(float*)(a + 0xA8) = lbl_801FCC9C[0];
            fn_80079AE0(actor, lbl_801FCCB0[0]);
        }
        if (*(float*)(a + 0xA4) >= lbl_801FCCB4[0]) {
            if (*(float*)(a + 0x60) <= lbl_801FCCA8[0]) {
                fn_80129E1C(actor, 3, 0);
                if (a[0x95] != 1) {
                    fn_80005378(2, 60, lbl_801FCCB8[0]);
                }
                a[0x91] = 10;
            } else {
                if (a[0x95] != 1) {
                    fn_80005378(2, 5, lbl_801FCCA4[0]);
                }
                *(float*)(a + 0xA4) = lbl_801FCC9C[0];
                ++a[0x91];
            }
        }
        break;
    case 4:
        *(float*)(a + 0x74) =
            (float)(signed char)((signed char)fn_8019D630() % 2) *
            lbl_801FCCB4[0] / lbl_801FCCC8[0];
        *(float*)(a + 0xA4) += dt;
        if (*(float*)(a + 0xA4) >= lbl_801FCCCC[0]) {
            a[0x91] = 2;
        }
        break;
    case 10:
        fn_800DD9A0(actor, lbl_8021A528);
        break;
    }
}

void fn_80079AE0(void* actor, float unused_scale)
{
    extern void fn_80079BB4(void*, void*, float);
    extern const float lbl_801FCCD0[];
    extern float lbl_801FCCD4[];
    extern float lbl_801FCCD8[];
    unsigned char* a = actor;
    float position[3];

    position[0] = *(float*)(a + 0x19C) - lbl_801FCCD0[0];
    position[1] = *(float*)(a + 0x1A0) - lbl_801FCCD0[0];
    position[2] = *(float*)(a + 0x1A4) - lbl_801FCCD0[0];
    fn_80079BB4(actor, position, lbl_801FCCD4[0]);

    position[0] = *(float*)(a + 0x19C) - lbl_801FCCD0[0];
    position[1] = *(float*)(a + 0x1A0) - lbl_801FCCD0[0];
    position[2] = *(float*)(a + 0x1A4);
    fn_80079BB4(actor, position, lbl_801FCCD8[0]);

    position[0] = *(float*)(a + 0x19C) - lbl_801FCCD0[0];
    position[1] = *(float*)(a + 0x1A0) - lbl_801FCCD0[0];
    position[2] = *(float*)(a + 0x1A4) + lbl_801FCCD0[0];
    fn_80079BB4(actor, position, lbl_801FCCD4[0]);
}

void fn_80079BB4(void* actor, void* position, float scale)
{
    extern void* fn_800C513C(int, int, void*);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    extern const float lbl_801FCCDC[];
    extern const float lbl_801FCCE0[];
    extern const float lbl_801FCCE4[];
    extern const float lbl_801FCCE8[];
    void* effect = fn_800C513C(0x128, 0, position);
    if (effect) {
        fn_800C52FC(effect, 0x8000, 0xF0, 3, lbl_801FCCDC[0], 2, scale, lbl_801FCCE0[0], lbl_801FCCE4[0]);
        *(float*)((unsigned char*)effect + 0x58) = lbl_801FCCE8[0];
    }
}

void fn_80079C40(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 0, 0);
    *(short*)((unsigned char*)actor + 0xFAC) = 10000;
}

void fn_80079C7C(void* actor)
{
    extern void fn_800067D0(int, unsigned int, void*, void*, void*, void*, void*, void*);
    extern void* fn_800C513C(int, int, void*);
    extern void fn_8019C5C0(void*);
    float position[3];
    void* effect;
    fn_800067D0(*(signed char*)((unsigned char*)actor + 0x794),
                *(unsigned int*)((unsigned char*)actor + 0x8C) & 0x80000u,
                (unsigned char*)actor + 0x60, (unsigned char*)actor + 0x6C,
                0, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect) {
        *(float*)((unsigned char*)effect + 0x9C) = 0.3f;
        *(float*)((unsigned char*)effect + 0x98) = 0.1f;
    }
    fn_8019C5C0(actor);
}

void fn_80079D08(void* actor)
{
}

void fn_80079D0C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FCCF8[];
    extern const float lbl_801FCCFC[];
    extern void (*lbl_8021A588[])(void*);
    extern unsigned char lbl_8021A5A8[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    float lower;

    *(float*)(a + 0x100) = *(float*)(context + 0x52478);
    if (*(unsigned short*)(context + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        if (*(float*)(a + 0x64) > *(float*)(a + 0x2E0)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2E0);
            *(float*)(a + 0x64) = *(float*)(a + 0x2E0);
        }
        lower = *(float*)(a + 0x2D4) + lbl_801FCCF8[0];
        if (*(float*)(a + 0x64) < lower) {
            *(float*)(a + 0x260) = lower;
            *(float*)(a + 0x64) = lower;
            *(int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = lbl_801FCCFC[0];
            *(float*)(a + 0x7F0) = lbl_801FCCFC[0];
            a[0x7E7] = 0;
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x2000u) == 0) {
            lbl_8021A588[a[0x90]](actor);
        } else {
            a[0x830] = 0;
        }
        *(float*)(a + 0x60) = lbl_801FCCFC[0];
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        if ((*(unsigned int*)(a + 0x7A8) & 0x10u) == 0) {
            fn_800DD9A0(actor, lbl_8021A5A8);
        }
        fn_800DD4C4(actor);
    }
}

void fn_80079E48(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800A270C(void*, int);
    *(float*)((unsigned char*)actor + 0xA4) += *(float*)(lbl_803381B0 + 0x52484);
    if (*(short*)((unsigned char*)actor + 0x6EA) != 0) {
        fn_800A270C(actor, 100);
    }
}

void fn_80079E90(void* actor)
{
    extern void* fn_800DD9A0(void*, void*);
    extern int fn_800A0740(void*, int);
    extern void fn_801A8D30(void*, float);
    extern int fn_800E348C(unsigned char*, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char lbl_8021A5E0[];
    extern unsigned char lbl_8021A618[];
    extern const float lbl_801FCD00[];
    extern const float lbl_801FCD04[];

    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x910000u;
    *(float*)((unsigned char*)actor + 0x2E8) = lbl_801FCD00[0];
    fn_800DD9A0(actor, lbl_8021A5E0);
    fn_800DD9A0(actor, lbl_8021A618);
    fn_800A0740(actor, 1000);
    *(short*)((unsigned char*)actor + 0x832) = 40;
    fn_801A8D30(actor, lbl_801FCD04[0]);
    fn_800E348C(actor, 0, 0, 1, 0);
    fn_800FE8C0(actor, 1, 0);
}

extern void (*lbl_8021A5A4[])(void*);

void fn_80079F3C(void* actor)
{
    lbl_8021A5A4[((unsigned char*)actor)[0x91]](actor);
}

void fn_80079F74(void* actor, int direction)
{
    struct Record {
        unsigned int first[2];
        float x, y;
        unsigned int middle[3];
        float value1C, value20, value24;
        unsigned int rest[4];
    };
    extern const struct Record lbl_8021A650[], lbl_8021A688[], lbl_8021A6C0[], lbl_8021A6F8[];
    extern unsigned char* lbl_803381B0;
    extern void* fn_800DD9A0(void*, void*);
    extern const float lbl_801FCD08[], lbl_801FCD0C[], lbl_801FCD10[], lbl_801FCD14[];
    extern const float lbl_801FCD18[], lbl_801FCD1C[], lbl_801FCD20[], lbl_801FCD24[];
    extern const float lbl_801FCD28[], lbl_801FCD2C[], lbl_801FCD30[];
    unsigned char* a = actor;
    struct Record record;

    if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) &&
        lbl_803381B0[0x52453] != 0) {
        if (*(float*)(a + 0x7CC) < lbl_801FCD08[0]) goto two_emissions;
        if (direction == 2) {
            record = lbl_8021A650[0];
            record.value24 = record.value20 = record.value1C = lbl_801FCD0C[0];
            record.x = lbl_801FCD10[0];
            fn_800DD9A0(actor, &record);
            record.x = lbl_801FCD14[0];
            fn_800DD9A0(actor, &record);
            record.x = lbl_801FCD18[0];
            fn_800DD9A0(actor, &record);
        } else if (direction == 3) {
            record = lbl_8021A688[0];
            record.value24 = record.value20 = record.value1C = lbl_801FCD0C[0];
            record.x = lbl_801FCD1C[0];
            fn_800DD9A0(actor, &record);
            record.x = lbl_801FCD20[0];
            fn_800DD9A0(actor, &record);
            record.x = lbl_801FCD24[0];
            fn_800DD9A0(actor, &record);
        } else if (direction == 4) {
            record = lbl_8021A6C0[0];
            record.value24 = record.value20 = record.value1C = lbl_801FCD0C[0];
            record.y = lbl_801FCD10[0];
            fn_800DD9A0(actor, &record);
            record.y = lbl_801FCD14[0];
            fn_800DD9A0(actor, &record);
            record.y = lbl_801FCD18[0];
            fn_800DD9A0(actor, &record);
        } else if (direction == 5) {
            record = lbl_8021A6F8[0];
            record.value24 = record.value20 = record.value1C = lbl_801FCD0C[0];
            record.y = lbl_801FCD1C[0];
            fn_800DD9A0(actor, &record);
            record.y = lbl_801FCD20[0];
            fn_800DD9A0(actor, &record);
            record.y = lbl_801FCD24[0];
            fn_800DD9A0(actor, &record);
        }
        return;
    } else if (*(float*)(a + 0xA4) <= lbl_801FCD28[0]) {
        if (*(float*)(a + 0x7CC) < lbl_801FCD2C[0]) return;
    }
two_emissions:
    if (*(float*)(a + 0x7CC) < lbl_801FCD2C[0]) return;
    if (direction == 2) {
        record = lbl_8021A650[0];
        record.value24 = record.value20 = record.value1C = lbl_801FCD30[0];
        record.x = lbl_801FCD10[0];
        fn_800DD9A0(actor, &record);
        record.x = lbl_801FCD14[0];
        fn_800DD9A0(actor, &record);
    } else if (direction == 3) {
        record = lbl_8021A688[0];
        record.value24 = record.value20 = record.value1C = lbl_801FCD30[0];
        record.x = lbl_801FCD1C[0];
        fn_800DD9A0(actor, &record);
        record.x = lbl_801FCD20[0];
        fn_800DD9A0(actor, &record);
    } else if (direction == 4) {
        record = lbl_8021A6C0[0];
        record.value24 = record.value20 = record.value1C = lbl_801FCD30[0];
        record.y = lbl_801FCD10[0];
        fn_800DD9A0(actor, &record);
        record.y = lbl_801FCD14[0];
        fn_800DD9A0(actor, &record);
    } else if (direction == 5) {
        record = lbl_8021A6F8[0];
        record.value24 = record.value20 = record.value1C = lbl_801FCD30[0];
        record.y = lbl_801FCD1C[0];
        fn_800DD9A0(actor, &record);
        record.y = lbl_801FCD20[0];
        fn_800DD9A0(actor, &record);
    }
}

void fn_8007A5B0(void* actor, int direction)
{
    extern unsigned char* lbl_803381B0;
    extern void* fn_800C503C(int, int, void*, int);
    extern int fn_8019D630(void);
    extern const float lbl_801FCD34[], lbl_801FCD38[], lbl_801FCD3C[];
    extern const float lbl_801FCD40[], lbl_801FCD44[], lbl_801FCD48[];
    extern const float lbl_801FCD4C[], lbl_801FCD50[], lbl_801FCD54[];
    extern const float lbl_801FCD58[], lbl_801FCD5C[], lbl_801FCD60[];
    unsigned char* a = actor;
    unsigned char* effect;
    int mode;
    float scale;

    if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) &&
        lbl_803381B0[0x52453] != 0) {
        mode = 2;
    } else if (*(float*)(a + 0xA4) <= lbl_801FCD34[0]) {
        mode = 0;
    } else if (*(float*)(a + 0xA4) <= lbl_801FCD38[0]) {
        mode = 1;
    } else {
        mode = 0;
    }
    effect = fn_800C503C(0x3A3, 1, *(void**)(a + 0x84), direction);
    if (effect) {
        *(unsigned int*)(effect + 0xD0) |= 0x80;
        if (fn_8019D630() & 1) {
            *(unsigned int*)(effect + 0xD0) |= 2;
        }
        *(unsigned int*)(effect + 0x10C) = 0x01040100;
        /* This overwritten initializer retains the original mode comparisons.
         * Its discarded values are not recoverable from the machine code. */
        if (mode == 2) {
            scale = lbl_801FCD44[0];
        } else if (mode == 1) {
            scale = lbl_801FCD48[0];
        } else {
            scale = lbl_801FCD4C[0];
        }
        scale = *(float*)(a + 0x7CC);
        do {
            *(float*)(effect + 0x98) = scale;
        } while (0);
        if (direction == 2) {
            *(float*)(effect + 0x74) = lbl_801FCD3C[0];
            *(float*)(effect + 0x7C) = lbl_801FCD40[0];
            if (mode == 2) {
                *(float*)(effect + 0x44) = lbl_801FCD44[0];
            } else if (mode == 1) {
                *(float*)(effect + 0x44) = lbl_801FCD48[0];
            } else {
                *(float*)(effect + 0x44) = *(float*)(a + 0x7C8) + lbl_801FCD4C[0];
            }
            *(float*)(effect + 0x48) = lbl_801FCD50[0];
            if (*(unsigned int*)(effect + 0xD0) & 2) {
                *(float*)(effect + 0x48) += lbl_801FCD54[0];
            }
        } else if (direction == 3) {
            *(float*)(effect + 0x74) = lbl_801FCD3C[0];
            *(float*)(effect + 0x7C) = lbl_801FCD3C[0];
            if (mode == 2) {
                *(float*)(effect + 0x44) = lbl_801FCD58[0];
            } else if (mode == 1) {
                *(float*)(effect + 0x44) = lbl_801FCD48[0];
            } else {
                *(float*)(effect + 0x44) = lbl_801FCD5C[0] - *(float*)(a + 0x7C8);
            }
            *(float*)(effect + 0x48) = lbl_801FCD4C[0];
            if (*(unsigned int*)(effect + 0xD0) & 2) {
                *(float*)(effect + 0x48) += lbl_801FCD60[0];
            }
        } else if (direction == 4) {
            *(float*)(effect + 0x74) = lbl_801FCD40[0];
            *(float*)(effect + 0x78) = lbl_801FCD3C[0];
            *(float*)(effect + 0x7C) = lbl_801FCD40[0];
            if (mode == 2) {
                *(float*)(effect + 0x48) = lbl_801FCD44[0];
            } else if (mode == 1) {
                *(float*)(effect + 0x48) = lbl_801FCD48[0];
            } else {
                *(float*)(effect + 0x48) = *(float*)(a + 0x7C8) + lbl_801FCD4C[0];
            }
            *(float*)(effect + 0x44) = lbl_801FCD4C[0];
            if (*(unsigned int*)(effect + 0xD0) & 2) {
                *(float*)(effect + 0x44) += lbl_801FCD60[0];
            }
        } else if (direction == 5) {
            *(float*)(effect + 0x74) = lbl_801FCD40[0];
            *(float*)(effect + 0x78) = lbl_801FCD40[0];
            *(float*)(effect + 0x7C) = lbl_801FCD40[0];
            if (mode == 2) {
                *(float*)(effect + 0x48) = lbl_801FCD58[0];
            } else if (mode == 1) {
                *(float*)(effect + 0x48) = lbl_801FCD48[0];
            } else {
                *(float*)(effect + 0x48) = lbl_801FCD5C[0] - *(float*)(a + 0x7C8);
            }
            *(float*)(effect + 0x44) = lbl_801FCD5C[0];
            if (*(unsigned int*)(effect + 0xD0) & 2) {
                *(float*)(effect + 0x44) -= lbl_801FCD60[0];
            }
        }
    }
}

void fn_8007A898(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_800E36CC(unsigned char*);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_80079F74(void*, int);
    extern void fn_8007A5B0(void*, int);
    extern const float lbl_801FCD64[];
    extern const float lbl_801FCD68[];
    extern const float lbl_801FCD6C[];
    extern const float lbl_801FCD70[];
    extern const float lbl_801FCD74[];
    extern const float lbl_801FCD78[];
    extern const float lbl_801FCD7C[];
    extern const float lbl_801FCD80[];
    extern const float lbl_801FCD84[];
    extern const float lbl_801FCD88[];
    extern const float lbl_801FCD8C[];
    extern const float lbl_801FCD90[];
    extern const float lbl_801FCD94[];
    extern const float lbl_801FCD98[];
    extern const float lbl_801FCD9C[];
    extern const float lbl_801FCDA0[];
    extern const float lbl_801FCDA4[];
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    switch (a[0x92]) {
    case 0:
        a[0x92] = 1;
    case 1:
        fn_800E36CC(a);
        if (*(short*)(a + 0xA2) == 0) {
            if (*(short*)(a + 0xA0) > 1) {
                *(short*)(a + 0xA2) = 1;
                *(unsigned int*)(a + 0x8C) &= ~0x2000u;
            }
            ++*(short*)(a + 0xA0);
        }
        if ((*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x40000000u) &&
                lbl_803381B0[0x52453] != 0) {
            if (*(unsigned int*)(lbl_803381B0 + 0xAA4) & 0x20000000u)
                *(float*)(a + 0x7C4) = lbl_801FCD64[0];
            *(float*)(a + 0x7C4) += lbl_801FCD68[0];
            if (*(float*)(a + 0x7C4) >= lbl_801FCD64[0]) {
                fn_80129E1C(actor, 2, 0);
                *(float*)(a + 0x7C4) = lbl_801FCD6C[0];
            }
            if (*(float*)(a + 0x7CC) < lbl_801FCD70[0]) {
                *(float*)(a + 0x7CC) += lbl_801FCD74[0];
                if (*(float*)(a + 0x7CC) > lbl_801FCD70[0])
                    *(float*)(a + 0x7CC) = lbl_801FCD70[0];
            } else if (*(float*)(a + 0x7CC) > lbl_801FCD70[0]) {
                *(float*)(a + 0x7CC) -= lbl_801FCD74[0];
                if (*(float*)(a + 0x7CC) < lbl_801FCD70[0])
                    *(float*)(a + 0x7CC) = lbl_801FCD70[0];
            }
            *(float*)(a + 0x7C8) += lbl_801FCD78[0];
            if (*(float*)(a + 0x7C8) > lbl_801FCD7C[0])
                *(float*)(a + 0x7C8) = lbl_801FCD7C[0];
            *(float*)(a + 0xA4) = lbl_801FCD6C[0];
        } else {
            if (*(float*)(a + 0xA4) >= lbl_801FCD80[0])
                *(float*)(a + 0xA4) = lbl_801FCD6C[0];
            if (*(float*)(a + 0xA4) <= lbl_801FCD84[0]) {
                *(float*)(a + 0x7C4) += dt;
                if (*(float*)(a + 0x7C4) >= lbl_801FCD88[0]) {
                    fn_80129E1C(actor, 0, 0);
                    *(float*)(a + 0x7C4) = lbl_801FCD6C[0];
                }
                if (*(float*)(a + 0x7CC) < lbl_801FCD8C[0]) {
                    *(float*)(a + 0x7CC) += lbl_801FCD90[0];
                    if (*(float*)(a + 0x7CC) > lbl_801FCD8C[0])
                        *(float*)(a + 0x7CC) = lbl_801FCD8C[0];
                } else if (*(float*)(a + 0x7CC) > lbl_801FCD8C[0]) {
                    *(float*)(a + 0x7CC) -= lbl_801FCD90[0];
                    if (*(float*)(a + 0x7CC) < lbl_801FCD8C[0])
                        *(float*)(a + 0x7CC) = lbl_801FCD8C[0];
                }
                *(float*)(a + 0x7C8) -= lbl_801FCD8C[0];
                if (*(float*)(a + 0x7C8) < lbl_801FCD94[0])
                    *(float*)(a + 0x7C8) = lbl_801FCD94[0];
            } else if (*(float*)(a + 0xA4) <= lbl_801FCD80[0]) {
                *(float*)(a + 0x7C4) += dt;
                if (*(float*)(a + 0x7C4) >= lbl_801FCD98[0]) {
                    fn_80129E1C(actor, 1, 0);
                    *(float*)(a + 0x7C4) = lbl_801FCD6C[0];
                }
                if (*(float*)(a + 0x7CC) < lbl_801FCD9C[0]) {
                    *(float*)(a + 0x7CC) += lbl_801FCD74[0];
                    if (*(float*)(a + 0x7CC) > lbl_801FCD9C[0])
                        *(float*)(a + 0x7CC) = lbl_801FCD9C[0];
                } else if (*(float*)(a + 0x7CC) > lbl_801FCD9C[0]) {
                    *(float*)(a + 0x7CC) -= lbl_801FCD74[0];
                    if (*(float*)(a + 0x7CC) < lbl_801FCD9C[0])
                        *(float*)(a + 0x7CC) = lbl_801FCD9C[0];
                }
                *(float*)(a + 0x7C8) += lbl_801FCD78[0];
                if (*(float*)(a + 0x7C8) > lbl_801FCD7C[0])
                    *(float*)(a + 0x7C8) = lbl_801FCD7C[0];
            } else {
                *(float*)(a + 0x7C8) = lbl_801FCD94[0];
            }
        }
        fn_80079F74(actor, 2);
        fn_80079F74(actor, 4);
        fn_80079F74(actor, 3);
        fn_80079F74(actor, 5);
        *(float*)(a + 0xAC) += dt;
        if (*(float*)(a + 0xAC) >= lbl_801FCDA0[0]) {
            *(float*)(a + 0xAC) = lbl_801FCD6C[0];
            fn_8007A5B0(actor, 2);
            fn_8007A5B0(actor, 3);
            fn_8007A5B0(actor, 4);
            fn_8007A5B0(actor, 5);
        }
        *(float*)(a + 0xB0) += dt;
        if (*(float*)(a + 0xB0) >= lbl_801FCDA4[0]) {
            *(float*)(a + 0xB0) = lbl_801FCD6C[0];
            fn_8007A5B0(actor, 2);
            fn_8007A5B0(actor, 3);
            fn_8007A5B0(actor, 4);
            fn_8007A5B0(actor, 5);
        }
        break;
    }
}

void fn_8007ACE0(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8007AD08(void* actor)
{
    extern void* fn_800C513C(int, int, void*);
    extern void fn_800F947C(int, void*, unsigned char);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_800A1198(void*);
    extern const float lbl_801FCDA8[];
    extern const float lbl_801FCDAC[];
    unsigned char* a = actor;
    void* effect = fn_800C513C(0x120, 1, a + 0x19C);
    if (effect) {
        *(float*)((unsigned char*)effect + 0x98) = lbl_801FCDA8[0];
        *(float*)((unsigned char*)effect + 0x9C) = lbl_801FCDAC[0];
    }
    fn_800F947C(0, a + 0x60, a[0x831]);
    *(unsigned int*)(a + 0x8C) &= ~0x1000u;
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
    fn_80129E1C(actor, 3, 0);
    fn_800A1198(actor);
}

void fn_8007ADA0(void* actor) {
}

void fn_8007ADA4(void* actor) {
}

extern int fn_800E36CC(unsigned char *entity);

void fn_8007ADA8(unsigned char *entity)
{
    fn_800E36CC(entity);
}

void fn_8007ADC8(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float lbl_80338118;
    extern void (*lbl_8021A7A0[])(void*);
    extern unsigned char lbl_8021A768[], lbl_8021A730[];
    extern const float lbl_801FCDB0[], lbl_801FCDB4[];
    extern const double lbl_801FCDB8[], lbl_801FCDC0[], lbl_801FCDC8[];
    extern double func_801B5398(double);
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void fn_800A3E60(void*, void*, int);
    extern int fn_800A3EB0(void*);
    extern void fn_800DD4C4(void*);
    struct Context {
        unsigned char pad[0xA90];
        unsigned int flags[8];
    };
    unsigned char* a = actor;
    unsigned char* effect;
    struct Context* context;
    unsigned short state = *(unsigned short*)(lbl_803381B0 + 0x52430);

    lbl_80338118 = *(float*)(lbl_803381B0 + 0x52484);
    if (state == 0) a[0x15B] = 0;
    if (a[0x15B] == 0) {
        lbl_8021A7A0[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        context = (struct Context*)lbl_803381B0;
        if (((context->flags[0] & 0x2000u) && (*(unsigned int*)(a + 0xA14) & 0x40000000u)) ||
            (context->flags[a[0x95] >> 5] & (0x80000000u >> (a[0x95] & 31)))) {
            effect = *(unsigned char**)(a + 0xFE0);
            if (effect) *(unsigned int*)(effect + 0xD0) |= 0x1000u;
            effect = *(unsigned char**)(a + 0xFE4);
            if (effect) {
                *(unsigned int*)(effect + 0xD0) &= ~0x1000u;
                *(float*)(effect + 0xB4) = func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDB8[0] + lbl_801FCDC0[0];
                *(unsigned int*)(a + 0x8C) |= 0x10u;
                a[0x274] = (int)(lbl_801FCDC0[0] - func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDC8[0]);
                a[0x275] = (int)(lbl_801FCDC0[0] - func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDC8[0]);
                a[0x276] = 255;
            }
        } else {
            effect = *(unsigned char**)(a + 0xFE0);
            if (effect) {
                *(unsigned int*)(effect + 0xD0) &= ~0x1000u;
                *(float*)(effect + 0xB4) = func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDB8[0] + lbl_801FCDC0[0];
                a[0x274] = 255;
                *(unsigned int*)(a + 0x8C) |= 0x10u;
                a[0x275] = (int)(lbl_801FCDC0[0] - func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDC8[0]);
                a[0x276] = (int)(lbl_801FCDC0[0] - func_801B5398(*(float*)(a + 0xB0) * lbl_801FCDB0[0] / lbl_801FCDB4[0]) * lbl_801FCDC8[0]);
            }
            effect = *(unsigned char**)(a + 0xFE4);
            if (effect) *(unsigned int*)(effect + 0xD0) |= 0x1000u;
        }
        context = (struct Context*)lbl_803381B0;
        if ((context->flags[0] & 0xC000u) == 0x8000u &&
            !(context->flags[a[0x95] >> 5] & (0x80000000u >> (a[0x95] & 31)))) {
            if (*(unsigned int*)(a + 0xA14) & 0x20000000u) {
                fn_800A3E60(actor, lbl_8021A768, 1);
            } else {
                fn_800A3E60(actor, lbl_8021A730, 1);
            }
        }
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8007B110(void* actor)
{
}

void fn_8007B114(void* actor)
{
    extern void fn_800A3E34(void*, int, int, int, int, int);
    extern void* fn_800C503C(int, int, void*, int);
    extern void fn_800C52FC(void*, unsigned int, unsigned int, int, float, int, float, float, float);
    extern const float lbl_801FCDD0[], lbl_801FCDD4[], lbl_801FCDD8[];
    extern const float lbl_801FCDDC[], lbl_801FCDE0[];
    unsigned char* a = actor;
    unsigned char* effect;

    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int*)(a + 0x8C) |= 0x10100000u;
    if (*(float*)(a + 0x70) == lbl_801FCDD0[0]) {
        *(float*)(a + 0x1AC) = lbl_801FCDD4[0];
        *(float*)(a + 0x194) = lbl_801FCDD4[0];
        *(float*)(a + 0x70) = lbl_801FCDD4[0];
        *(unsigned int*)(a + 0xA14) |= 0x20000000u;
    }
    effect = fn_800C503C(0x11C, 0, *(void**)(a + 0x84), 0);
    *(void**)(a + 0xFE0) = effect;
    if (effect) {
        *(float*)(effect + 0x40) = lbl_801FCDD8[0];
        *(float*)(effect + 0x44) = lbl_801FCDD4[0];
        *(float*)(effect + 0x48) = lbl_801FCDD4[0];
        fn_800C52FC(effect, 0, 0x80, 0x10, lbl_801FCDDC[0], 0, lbl_801FCDE0[0], lbl_801FCDD4[0], lbl_801FCDD4[0]);
    }
    effect = fn_800C503C(0x11F, 0, *(void**)(a + 0x84), 0);
    *(void**)(a + 0xFE4) = effect;
    if (effect) {
        *(float*)(effect + 0x40) = lbl_801FCDD8[0];
        *(float*)(effect + 0x44) = lbl_801FCDD4[0];
        *(float*)(effect + 0x48) = lbl_801FCDD4[0];
        fn_800C52FC(effect, 0, 0x80, 0x10, lbl_801FCDDC[0], 0, lbl_801FCDE0[0], lbl_801FCDD4[0], lbl_801FCDD4[0]);
    }
    ++a[0x90];
}

void fn_8007B278(void* actor)
{
    extern unsigned char* lbl_803381B0;
    struct Context {
        unsigned char pad0[0xB4];
        unsigned int counter;
        unsigned char padB8[0xA90 - 0xB8];
        unsigned int flags[8];
    };
    struct Context* context = (struct Context*)lbl_803381B0;
    unsigned char* a = actor;
    if (context->flags[0] & 0x2000u) {
        if (*(unsigned int*)(a + 0xA14) & 0x40000000u) {
            *(float*)(a + 0xB0) = (float)((context->counter * 40u) % 360u);
        } else {
            *(float*)(a + 0xB0) = 270.0f;
        }
    } else {
        if (context->flags[a[0x95] >> 5] & (0x80000000u >> (a[0x95] & 31))) {
            *(float*)(a + 0xB0) = (float)((context->counter * 40u) % 360u);
        } else {
            *(float*)(a + 0xB0) = (float)((context->counter * 4u) % 360u);
        }
    }
}

void fn_8007B368(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float lbl_80338118;
    extern const float lbl_801FCDF4[], lbl_801FCE00[];
    extern unsigned char fn_800A3F44(void*, int);
    extern int fn_80129E1C(void*, int, int);
    extern void fn_800FE8C0(void*, int, int);
    struct Context {
        unsigned char pad0[0xB4];
        unsigned int counter;
        unsigned char padB8[0xA90 - 0xB8];
        unsigned int flags[8];
    };
    unsigned char* a = actor;
    switch (a[0x92]) {
    case 0:
        a[0x830] = 0;
        fn_800A3F44(actor, 1);
        if (*(unsigned int*)(a + 0xA14) & 0x40000000u) {
            ((struct Context*)lbl_803381B0)->flags[a[0x95] >> 5] |= 0x80000000u >> (a[0x95] & 31);
            fn_80129E1C(actor, 0, 0);
        } else {
            ((struct Context*)lbl_803381B0)->flags[0] |= 0x4000u;
            fn_80129E1C(actor, 1, 0);
        }
        *(float*)(a + 0xA4) = lbl_801FCDF4[0];
        ++a[0x92];
        break;
    case 1:
        if (*(unsigned int*)(a + 0xA14) & 0x40000000u) {
            *(float*)(a + 0xB0) = (float)((((struct Context*)lbl_803381B0)->counter * 40u) % 360u);
        } else {
            *(float*)(a + 0xB0) = (float)((((struct Context*)lbl_803381B0)->counter * 40u) % 360u);
        }
        *(float*)(a + 0xA4) += lbl_80338118;
        if (*(float*)(a + 0xA4) >= lbl_801FCE00[0]) {
            fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_8007B4C4(void* actor) {
}

void fn_8007B4C8(void* actor)
{
}

void fn_8007B4CC(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float lbl_8033811C;
    extern void (*lbl_8021A864[])(void*);
    extern unsigned char lbl_8021A7BC[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void fn_800A3E60(void*, void*, int);
    extern int fn_800A3EB0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned short state = *(unsigned short*)(lbl_803381B0 + 0x52430);

    lbl_8033811C = *(float*)(lbl_803381B0 + 0x52484);
    if (state == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_8021A864[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3E60(actor, lbl_8021A7BC, 3);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8007B594(void* actor)
{
}

void fn_8007B598(void* actor)
{
    extern void fn_800A3E34(void*, int, int, int, int, int);
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    ++((unsigned char*)actor)[0x90];
}

void fn_8007B5E4(void* actor)
{
}

void fn_8007B5E8(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800FE8C0(void*, int, int);
    extern unsigned char fn_800A3F44(void*, int);
    extern int fn_80005378(int, int, float);
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    short decrement;
    a[0x830] = 0;
    if (*(signed char*)(lbl_803381B0 + 0xAF4) != -1) {
        fn_800FE8C0(actor, 1, 0);
        return;
    }
    if ((*(unsigned int*)(lbl_803381B0 + 0xC5C) & 0x40000000u) == 0) {
        *(unsigned int*)(lbl_803381B0 + 0xC5C) |= 0x40000000u;
        fn_800FE8C0(actor, 1, 0);
        return;
    }
    switch (a[0x92]) {
    case 0:
        fn_800A3F44(actor, 1);
        fn_80005378(2, 3, 20.0f);
        *(float*)(a + 0x7EC) = 10.0f;
        *(unsigned int*)(a + 0x8C) |= 0x10u;
        a[0x277] = 255;
        ++a[0x92];
        break;
    case 1:
        *(float*)(a + 0x6C) += dt * 0.34906587f;
        *(float*)(a + 0x68) += dt * 10.0f;
        *(float*)(a + 0x7EC) -= dt * 0.9f;
        if (*(float*)(a + 0x7EC) < -22.0f) *(float*)(a + 0x7EC) = -22.0f;
        *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        decrement = dt * 10.0f;
        if (decrement <= 0) decrement = 1;
        a[0x277] -= decrement;
        if (a[0x277] <= 10) {
            unsigned char* context = lbl_803381B0;
            *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
            *(unsigned int*)(context + 0x124) |= 0x20u;
        }
        break;
    }
}

void fn_8007B784(void* actor) {
}

void fn_8007B788(void* actor) {
}

void fn_8007B78C(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float lbl_80338120;
    extern void (*lbl_8021A928[])(void*);
    extern unsigned char lbl_8021A880[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern void fn_800A3E60(void*, void*, int);
    extern int fn_800A3EB0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned short state = *(unsigned short*)(lbl_803381B0 + 0x52430);

    lbl_80338120 = *(float*)(lbl_803381B0 + 0x52484);
    if (state == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_8021A928[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3E60(actor, lbl_8021A880, 3);
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8007B854(void* actor)
{
}

void fn_8007B858(void* actor)
{
    extern void fn_800A3E34(void*, int, int, int, int, int);
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x10100000u;
    ++((unsigned char*)actor)[0x90];
}

void fn_8007B8B0(void* actor)
{
}

void fn_8007B8B4(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern unsigned char fn_800A3F44(void*, int);
    extern int fn_80129D10(int, int);
    extern int fn_80005378(int, int, float);
    unsigned char* a = actor;
    float dt = *(float*)(lbl_803381B0 + 0x52484);
    short fade;
    float step, turn, gravity;

    switch (a[0x92]) {
    case 0:
        a[0x830] = 0;
        fn_800A3F44(actor, 1);
        fn_80129D10(1, 6);
        fn_80005378(2, 3, 20.0f);
        *(unsigned int*)(a + 0x8C) |= 0x10u;
        *(float*)(a + 0x7EC) = 10.0f;
        a[0x277] = 255;
        ++a[0x92];
        break;
    case 1:
        turn = dt * 0.34906587f;
        step = dt * 10.0f;
        gravity = dt * 0.9f;
        *(float*)(a + 0x6C) -= turn;
        *(float*)(a + 0x68) -= step;
        *(float*)(a + 0x7EC) -= gravity;
        if (*(float*)(a + 0x7EC) < -22.0f) {
            *(float*)(a + 0x7EC) = -22.0f;
        }
        *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        fade = (short)step;
        if (fade <= 0) {
            fade = 1;
        }
        a[0x277] -= fade;
        if (a[0x277] <= 10) {
            *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
        }
        break;
    }
}

void fn_8007BA10(void* actor)
{
}

void fn_8007BA14(void* actor) {
}

void fn_8007BA18(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void (*lbl_8021AA24[])(void*);
    extern unsigned char lbl_8021A944[];
    extern unsigned char lbl_8021A9EC[];
    extern unsigned char lbl_8021A97C[];
    extern unsigned char lbl_8021A9B4[];
    extern void fn_800A28EC(void*, int);
    extern void* fn_800DD9A0(void*, void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    int flags;

    if (*(unsigned short*)(lbl_803381B0 + 0x52430) == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_8021AA24[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    flags = *(int*)(lbl_803381B0 + 0x118);
    if (!(flags & 0x08000000) && a[0x90] <= 2 && flags >= 0) {
        switch (a[0x94]) {
        case 0x48:
            fn_800DD9A0(actor, lbl_8021A944);
            fn_800DD9A0(actor, lbl_8021A9EC);
            break;
        case 0x49:
            fn_800DD9A0(actor, lbl_8021A97C);
            fn_800DD9A0(actor, lbl_8021A9B4);
            break;
        }
    }
    fn_800DD4C4(actor);
}

void fn_8007BB24(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FE8C0(void*, int, int);
    unsigned char* a = actor;
    unsigned char* state = lbl_802C6280;
    float distance;
    if (*(short*)(a + 0x6EA) != 0) {
        distance = *(float*)(state + 0x18C) - *(float*)(a + 0x18C);
        if (distance < 0.0f) {
            distance = -distance;
        }
        if (distance <= 150.0) {
            *(short*)(a + 0xFAC) -= 101;
            if (*(short*)(a + 0xFAC) < 0) {
                fn_800FE8C0(actor, 3, 0);
            } else {
                fn_800FE8C0(actor, 1, 0);
            }
        }
    }
}

void fn_8007BBBC(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8C) &= ~0x700u;
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x10100000u;
    *(float*)((unsigned char*)actor + 0x2E8) = 1000.0f;
    ((unsigned char*)actor)[0x830] = 0;
    *(short*)((unsigned char*)actor + 0xFAC) = 100;
    *(unsigned int*)((unsigned char*)actor + 0x7A8) = 1;
    ((unsigned char*)actor)[0x90] = 1;
    if (((unsigned char*)actor)[0x94] == 0x48) {
        *(short*)((unsigned char*)actor + 0x7F4) = 1;
        *(short*)((unsigned char*)actor + 0x7F6) = 0;
    }
}

void fn_8007BC10(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern int fn_8019D630(void);
    extern int fn_80005378(int, int, float);
    unsigned char* a = actor;
    if (a[0x94] == 0x48) {
        if (*(unsigned int*)(lbl_803381B0 + 0x118) & 0x08000000u) {
            a[0x92] = 4;
        }
        switch (a[0x92]) {
        case 0:
            if (*(unsigned int*)(lbl_803381B0 + 0x118) & 0x40000000u) {
                ++a[0x92];
                *(short*)(a + 0x9C) = 60;
                *(float*)(a + 0xA4) = *(float*)(a + 0x60);
                *(float*)(a + 0xA8) = *(float*)(a + 0x64);
            }
            break;
        case 1:
            --*(short*)(a + 0x9C);
            if ((short)(*(short*)(a + 0x9C) % 3) == 0) {
                *(float*)(a + 0x60) = *(float*)(a + 0xA4) + (float)(fn_8019D630() & 3) - 2.0f;
            }
            if ((*(short*)(a + 0x9C) & 1) == 0) {
                *(float*)(a + 0x64) = *(float*)(a + 0xA8) + (float)(fn_8019D630() & 3) - 2.0f;
            }
            if (*(short*)(a + 0x9C) < 0) {
                ++a[0x92];
                *(float*)(a + 0x60) = *(float*)(a + 0xA4);
                *(float*)(a + 0x26C) = 12.0f;
                fn_80005378(2, 30, 10.0f);
            }
            break;
        case 2:
            ++*(short*)(a + 0xA2);
            *(float*)(a + 0x70) -= *(float*)(a + 0x26C) * 3.1415927f / 180.0f;
            if (*(float*)(a + 0x70) < -4.712389f) {
                *(float*)(a + 0x26C) = 0.9f;
                ++a[0x92];
            }
            if (*(float*)(a + 0x70) < -3.1415927f) {
                *(unsigned int*)(lbl_803381B0 + 0x118) |= 0x20000000u;
            }
            break;
        case 3:
            *(float*)(a + 0x70) += *(float*)(a + 0x26C) * 3.1415927f / 180.0f;
            *(float*)(a + 0x26C) -= 0.01f;
            if (*(float*)(a + 0x26C) < 0.0f) {
                ++a[0x92];
            }
            break;
        case 4:
            *(float*)(a + 0x70) = -4.21f;
            ++a[0x92];
            break;
        }
    }
}

void fn_8007BEC8(void* actor) {
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8007BEF0(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern void fn_800FE8C0(void*, int, int);
    switch (((unsigned char*)actor)[0x94]) {
    case 0x48:
        *(unsigned int*)(lbl_803381B0 + 0x118) |= 0x80000000u;
        fn_800FE8C0(actor, 0, 0);
        break;
    case 0x49:
        fn_800FE8C0(actor, 0, 0);
        break;
    }
}

void fn_8007BF50(void* actor)
{
}

void fn_8007BF54(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern const float lbl_801FCE80[];
    extern const float lbl_801FCE84[];
    extern const float lbl_801FCE88[];
    extern void (*lbl_8021AA78[])(void*);
    extern unsigned char lbl_8021AA40[];
    extern void fn_800A28EC(void*, int);
    extern void fn_800DDA94(void*, void*, int);
    extern void fn_800A402C(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned char* context = lbl_803381B0;
    unsigned short state = *(unsigned short*)(context + 0x52430);
    float dt = *(float*)(context + 0x52484);

    if (state == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        *(float*)(a + 0x7EC) -= dt * lbl_801FCE80[0];
        if (*(float*)(a + 0x7EC) < lbl_801FCE84[0]) {
            *(float*)(a + 0x7EC) = lbl_801FCE84[0];
        }
        *(float*)(a + 0x64) += *(float*)(a + 0x7EC) * dt;
        if (*(float*)(a + 0x64) < *(float*)(a + 0x2D4)) {
            *(float*)(a + 0x260) = *(float*)(a + 0x2D4);
            *(int*)(a + 0x7E8) = 0;
            *(float*)(a + 0x7EC) = lbl_801FCE88[0];
            *(float*)(a + 0x64) = *(float*)(a + 0x2D4);
            a[0x7E7] = 0;
            *(float*)(a + 0x7F0) = lbl_801FCE88[0];
        }
        lbl_8021AA78[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (a[0x90] <= 2) {
        fn_800DDA94(actor, lbl_8021AA40, 1);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800DD4C4(actor);
    }
}

void fn_8007C084(void* actor)
{
    extern void fn_800A270C(void*, int);
    extern void fn_800FE8C0(void*, int, int);
    if (*(short*)((unsigned char*)actor + 0x6EA) != 0) {
        fn_800A270C(actor, 100);
        if (*(short*)((unsigned char*)actor + 0xFAC) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        }
    }
}

void fn_8007C0DC(void* actor)
{
    *(unsigned int*)((unsigned char*)actor + 0x8C) |= 0x10100000u;
    *(short*)((unsigned char*)actor + 0xFAC) = 800;
    ++((unsigned char*)actor)[0x90];
}

void fn_8007C100(void* actor) {
}

void fn_8007C104(void* actor)
{
    extern void* fn_8019D610(void*, int);
    extern void fn_800FE8C0(void*, int, int);
    extern const float lbl_801FCE8C[], lbl_801FCE90[], lbl_801FCE94[];
    unsigned char* a = actor;
    switch (a[0x92]) {
    case 0:
        *(unsigned int*)(a + 0x7A8) |= 0x10u;
        a[0x830] = 0;
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) && a[0x7E7] == 0) {
            void* node = fn_8019D610(*(void**)(a + 0x84), 0);
            *(float*)((unsigned char*)node + 0x64) = lbl_801FCE8C[0];
            a[0x7E7] = 0;
            *(float*)(a + 0x7EC) = lbl_801FCE90[0];
            *(float*)(a + 0x7F0) = lbl_801FCE8C[0];
            *(unsigned int*)(a + 0x7E8) = 0x80000100u;
            *(unsigned int*)(a + 0x7A8) &= ~0x10u;
            ++a[0x92];
        }
        break;
    case 1:
    case 2:
    case 3:
        if (*(float*)(a + 0x64) <= *(float*)(a + 0x2D4) && a[0x7E7] == 0) {
            if (a[0x92] == 1) {
                ++a[0x92];
            }
            if (a[0x92] > 3) {
                *(float*)(a + 0x7EC) = lbl_801FCE8C[0];
                fn_800FE8C0(actor, 1, 0);
            } else {
                *(float*)(a + 0x7EC) *= lbl_801FCE94[0];
            }
        }
        break;
    }
}

void fn_8007C23C(void* actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FCE98[][2];
    extern void fn_800FA450(void*, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800F947C(int, void*, unsigned char);
    extern void* fn_800C513C(int, int, void*);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern void fn_800A1198(void*);
    unsigned char* a = actor;
    unsigned char* target = lbl_802C6280;
    unsigned char* effect;
    unsigned int i;
    unsigned int direction;

    if (*(int*)(a + 0x82C) < 0) {
        if (a[0x94] == 0x39) fn_800FA450(target, 3);
        else fn_800FA450(target, 1);
    }
    fn_800F947C(0, a + 0x60, a[0x831]);
    direction = 1;
    if (*(float*)(a + 0x68) - 26.0f <= *(float*)(target + 0x68) &&
        *(float*)(target + 0x68) <= *(float*)(a + 0x68) + 26.0f) {
        if (*(float*)(target + 0x64) >= *(float*)(a + 0x64)) direction = 0;
    } else {
        direction = 3;
        if (*(float*)(target + 0x68) >= *(float*)(a + 0x68)) direction = 2;
    }
    for (i = 0; i <= 3; ++i) {
        effect = fn_800C513C(i + 0x20A, 2, a + 0x60);
        if (effect) {
            *(unsigned int*)(effect + 0x248) |= 0x40000u;
            effect[0x24C] = a[0x794];
            *(float*)(effect + 0x98) = 1.5f;
            *(float*)(effect + 0xC4) = 0.97f;
            *(float*)(effect + 0x70) = -1.3f;
            switch (direction) {
            case 0:
                *(float*)(effect + 0x5C) = (-10.0f) - (float)(i * (fn_8019D630() & 3));
                *(float*)(effect + 0x60) = fn_8019D704() * i;
                break;
            case 1:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 3)) + 15.0f;
                *(float*)(effect + 0x60) = fn_8019D704() * i;
                break;
            case 2:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = (-3.0f) - (float)(i * (fn_8019D630() & 3));
                break;
            case 3:
                *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 8.0f;
                *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                break;
            }
            *(float*)(effect + 0x60) *= 1.5f;
            *(float*)(effect + 0x44) += lbl_801FCE98[i][0];
            *(float*)(effect + 0x48) += lbl_801FCE98[i][1];
            if (i == 0) *(float*)(effect + 0x7C) = 180.0f * 360.0f / 4096.0f;
            if (i == 3) *(float*)(effect + 0x7C) = 90.0f * 360.0f / 4096.0f;
            *(float*)(effect + 0x88) = (float)(i + 2) * 360.0f * 0.000244140625f;
        }
    }
    {
        for (i = 0; i <= 2; ++i) {
            effect = fn_800C513C(i + 0x20E, 2, a + 0x60);
            if (effect) {
                *(unsigned int*)(effect + 0x248) |= 0x40000u;
                effect[0x24C] = a[0x794];
                *(float*)(effect + 0xC4) = 0.97f;
                *(float*)(effect + 0x98) = 1.5f;
                *(float*)(effect + 0x70) = -1.3f;
                *(float*)(effect + 0x88) = (float)(i + 3) * 360.0f * 0.000244140625f;
                switch (direction) {
                case 0:
                    *(float*)(effect + 0x5C) = (-10.0f) - (float)(i * (fn_8019D630() & 7));
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 1)) + 0.5f;
                    break;
                case 1:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 10.0f;
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 0.5f;
                    break;
                case 2:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 9.0f;
                    *(float*)(effect + 0x60) = (-3.0f) - (float)(i * (fn_8019D630() & 3));
                    break;
                case 3:
                    *(float*)(effect + 0x5C) = (float)(i * (fn_8019D630() & 7)) + 9.0f;
                    *(float*)(effect + 0x60) = (float)(i * (fn_8019D630() & 3)) + 3.0f;
                    break;
                }
            }
        }
    }
    if (a[0x95] == 1) {
        unsigned char* child = fn_8009F3C4(0, 0x6B707, 0x75, 0, 0.0f, 255,
            *(float*)(a + 0x60), *(float*)(a + 0x64), *(float*)(a + 0x68), 0x1202, 255, target[0x794]);
        if (child && *(short*)(a + 0x9B4) > 0) {
            *(unsigned int*)(child + 0xA14) |= 0x80000000u;
            *(short*)(child + 0x9B8) = *(short*)(a + 0x9B4);
        }
    }
    *(unsigned int*)(a + 0x7A8) |= 0x80000000u;
    fn_800A1198(actor);
}

void fn_8007C8A0(void* actor)
{
}

void fn_8007C8A4(void* actor)
{
    extern unsigned char* lbl_803381B0;
    extern float lbl_80338124;
    extern void (*lbl_8021AA94[])(void*);
    extern void fn_800A28EC(void*, int);
    extern void fn_800A402C(void*);
    extern int fn_800A3EB0(void*);
    extern void fn_800DD4C4(void*);
    unsigned char* a = actor;
    unsigned short state = *(unsigned short*)(lbl_803381B0 + 0x52430);

    lbl_80338124 = *(float*)(lbl_803381B0 + 0x52484);
    if (state == 0) {
        a[0x15B] = 0;
    }
    if (a[0x15B] == 0) {
        lbl_8021AA94[a[0x90]](actor);
    } else if (a[0x15B] == 2) {
        fn_800A28EC(actor, 0);
    }
    if (*(int*)(a + 0x7A8) < 0) {
        fn_800A402C(actor);
    } else {
        fn_800A3EB0(actor);
        fn_800DD4C4(actor);
    }
}

void fn_8007C958(void* actor)
{
    extern void fn_800A3E34(void*, int, int, int, int, int);
    fn_800A3E34(actor, 30000, 1, 0, 0, 0);
    ++((unsigned char*)actor)[0x90];
}

void fn_8007C9A4(void* actor) {
}

void fn_8007C9A8(void* actor)
{
    extern void fn_800FE8C0(void*, int, int);
    fn_800FE8C0(actor, 1, 0);
}

void fn_8007C9D0(void* actor)
{
}

void fn_8007C9D4(void* actor) {
}
