#include "include_asm.h"

void *fn_8009F0F8(void *arg, void *context, void *table)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8019C478(int, int);
    extern void *fn_800E2DF8(int, int);
    extern int fn_801A4FD4(void *, void *, void *, void *, void *);
    extern void fn_8019C5C0(void *);
    struct Flags { unsigned char pad[0xAF0]; unsigned int bits[8]; };
    struct ActorFlags { unsigned char pad[0x7F8]; unsigned int bits[8]; };
    short i = 0;
    void *object;
    void *resource;
    int result;
    unsigned int flag = *(unsigned int *)((char *)arg + 0x14);

    if (flag != 0xFF &&
        (((struct Flags *)lbl_803381B0)->bits[flag / 32] &
         (0x80000000u >> (flag & 31))))
        return 0;
    if (table) {
        for (i = 0; i < *(int *)table; i++) {
            if (*(int *)((char *)arg + 8) ==
                *(unsigned short *)(*(char **)((char *)table + 8) + i * 24))
                break;
        }
        if (i >= *(int *)table)
            return 0;
    }
    object = fn_8019C478(*(unsigned char *)((char *)arg + 11), *(int *)arg);
    if (object) {
        resource = fn_800E2DF8(0x21, *(int *)(*(char **)((char *)table + 8) + i * 24 + 20));
        *(void **)((char *)object + 0x77C) = resource;
        if (resource) {
            result = fn_801A4FD4(object, arg, context,
                *(char **)((char *)table + 8) + i * 24,
                *(void **)((char *)resource + 12)) + 31;
            *(unsigned char *)((char *)object + 0x831) = *(unsigned char *)((char *)arg + 0x28);
            ((struct ActorFlags *)((char *)object +
                (*(unsigned char *)((char *)arg + 0x28) / 32) * 4))->bits[0] |=
                0x80000000u >> (*(unsigned char *)((char *)arg + 0x28) & 31);
            if (result >= 0)
                goto done;
        }
        fn_8019C5C0(object);
        return 0;
    }
done:
    return object;
}

void fn_8009F25C(void)
{
    struct Actor {
        unsigned char pad0[0x98];
        short id;
        unsigned char pad1[0x784 - 0x9A];
        struct Actor *next;
        struct Actor *prev;
        unsigned char pad2[0x1270 - 0x78C];
    };
    extern unsigned char *lbl_803381B0;
    extern void *memset_like(void *, int, unsigned int);
    short first;
    short i;
    unsigned char *context;

    memset_like(*(void **)(lbl_803381B0 + 4), 0,
                *(unsigned int *)(lbl_803381B0 + 0x38) * 0x1270);
    first = 1;
    for (i = first; i < *(unsigned int *)(lbl_803381B0 + 0x38) - 1; ++i) {
        (*(struct Actor **)(lbl_803381B0 + 4))[i].id = i;
        (*(struct Actor **)(lbl_803381B0 + 4))[i].next =
            &(*(struct Actor **)(lbl_803381B0 + 4))[i + 1];
        (*(struct Actor **)(lbl_803381B0 + 4))[i + 1].prev =
            &(*(struct Actor **)(lbl_803381B0 + 4))[i];
    }
    context = lbl_803381B0;
    (*(struct Actor **)(context + 4))[
        *(unsigned int *)(context + 0x38) - 1].id =
            *(unsigned int *)(context + 0x38) - 1;
    (*(struct Actor **)(context + 4))[first].prev = 0;
    (*(struct Actor **)(context + 4))[
        *(unsigned int *)(context + 0x38) - 1].next = 0;
    *(struct Actor **)(context + 0xC78) = 0;
    *(struct Actor **)(context + 0xC7C) =
        &(*(struct Actor **)(context + 4))[first];
}

void *fn_8009F350(void *entry)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_80117DDC(int id);
    extern void *fn_8009F0F8(void *, void *, void *);
    extern void fn_8009F5E4(void *);
    extern void *fn_800A016C(void *);
    unsigned char *actor;
    void *resource = fn_80117DDC(*(short *)((unsigned char *)entry + 0xA));

    actor = fn_8009F0F8(entry, resource, lbl_803381B0 + 0xCB0);
    if (actor != 0) {
        fn_8009F5E4(actor);
        if (*(unsigned int *)(actor + 0x790) & 0x02012000u)
            fn_800A016C(actor);
    }
    return actor;
}

void *fn_8009F3C4(int arg0, int arg1, int kind, int flags, float value,
                 int arg5, float x, float y, float z, unsigned int arg9,
                 int arg10, int arg11)
{
    struct Entry {
        int arg0, arg1, kind, flags;
        float value;
        int arg5;
        float x, y, z;
        unsigned int arg9;
        unsigned char arg10, arg11;
        unsigned char pad[2];
    } entry;
    extern unsigned char *lbl_803381B0;
    extern void *memset_like();
    extern void *fn_80117DDC(int);
    extern void *fn_8009F0F8(void *, void *, void *);
    extern void fn_8009F5E4(void *);
    extern void *fn_800A016C(void *);
    struct Entry *desc = &entry;
    register int saved_kind asm("r30") = kind;
    register float saved_z asm("fr30") = z;
    register int saved_arg10 asm("r26") = arg10;
    register int saved_arg11 asm("r25") = arg11;
    unsigned char *actor;
    void *resource;

    memset_like(desc, 0, sizeof(entry));
    entry.kind = saved_kind;
    entry.arg0 = arg0;
    entry.arg1 = arg1;
    entry.flags = flags & 0xFFFF;
    entry.value = value;
    entry.arg5 = arg5;
    entry.x = x;
    entry.y = y;
    entry.z = saved_z;
    entry.arg9 = arg9;
    entry.arg10 = saved_arg10;
    entry.arg11 = saved_arg11;
    resource = fn_80117DDC((short)saved_kind);
    actor = fn_8009F0F8(desc, resource, lbl_803381B0 + 0xCB0);
    if (actor != 0) {
        actor[0x105B] = (flags & 0xFFFF0000u) ? (unsigned int)flags >> 16 : 0xFF;
        fn_8009F5E4(actor);
        if (*(unsigned int *)(actor + 0x790) & 0x02012000u)
            fn_800A016C(actor);
    }
    return actor;
}

void *fn_8009F4E8(int owner, int flags, int kind, int variant,
                 float angle, int state, float x, float y, float z,
                 int options, int group, int mode)
{
    struct Position { float x, y, z; };
    struct SpawnEntry {
        int owner, flags, kind, variant;
        float angle;
        int state;
        struct Position position;
        int options;
        unsigned char group, mode;
        unsigned char padding[2];
    } storage;
    struct SpawnEntry *entry = &storage;
    extern void *memset_like();
    extern void *fn_80117DDC(int);
    extern void *fn_8009F0F8(void *, void *, void *);
    extern unsigned char *lbl_803381B0;
    unsigned char *actor;
    void *resource;

    memset_like(entry, 0, 0x2C);
    storage.owner = owner;
    storage.flags = flags;
    storage.kind = kind;
    storage.variant = (unsigned short)variant;
    storage.angle = angle;
    storage.state = state;
    storage.position = (struct Position){ x, y, z };
    storage.options = options;
    storage.group = group;
    storage.mode = mode;
    resource = fn_80117DDC((short)kind);
    actor = fn_8009F0F8(entry, resource, lbl_803381B0 + 0xCB0);
    if (actor != 0) {
        actor[0x105B] = ((unsigned int)variant & 0xFFFF0000u) ?
            (unsigned int)variant >> 16 : 255;
    }
    return actor;
}

void fn_8009F5E4(void *actor)
{
    extern void (*lbl_8021CFC8[][2])(void *);
    unsigned char *data = actor;

    if (data != 0) {
        lbl_8021CFC8[data[0x9A]][0](actor);
        if (*(unsigned int *)(data + 0x8C) & 1u) {
            unsigned char a = data[0x90];
            unsigned char b = data[0x91];
            unsigned char c = data[0x92];
            unsigned char d = data[0x93];
            data[0xFA8] = a;
            data[0xFA9] = b;
            data[0xFAA] = c;
            data[0xFAB] = d;
        }
    }
}

void fn_8009F65C(int mode)
{
    struct Actor {
        unsigned char pad0[0x250];
        int state;
        unsigned char pad1[0x790 - 0x254];
        unsigned int flags;
        unsigned char pad2[0x7A8 - 0x794];
        unsigned int pending;
        unsigned char pad3[0x1270 - 0x7AC];
    };
    struct Object {
        unsigned char pad0[0x250];
        int state;
        unsigned char pad1[0x790 - 0x254];
        unsigned int flags;
        unsigned char pad2[0xA88 - 0x794];
    };
    struct Context {
        void *unused;
        struct Actor *actors;
        struct Object *objects;
        unsigned char pad[0x38 - 0xC];
        int actor_count;
        int object_count;
    };
    extern unsigned char *lbl_803381B0;
    extern void fn_8019C7CC(void *);
    struct Actor *actor;
    struct Object *object;

    for (actor = ((struct Context *)lbl_803381B0)->actors;
         actor < ((struct Context *)lbl_803381B0)->actors +
                 ((struct Context *)lbl_803381B0)->actor_count;
         ++actor) {
        if (actor->state == 0) {
            if (mode) {
                if (!(actor->flags & 0x200))
                    actor->pending |= 0x80000000u;
            } else {
                actor->pending |= 0x80000000u;
            }
        }
    }
    for (object = ((struct Context *)lbl_803381B0)->objects;
         object < ((struct Context *)lbl_803381B0)->objects +
                 ((struct Context *)lbl_803381B0)->object_count;
         ++object) {
        if (object->state == 0) {
            if (mode) {
                if (!(object->flags & 0x200))
                    fn_8019C7CC(object);
            } else {
                fn_8019C7CC(object);
            }
        }
    }
}

int fn_8009F76C(int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(context + 4);
    short count = 0;

    for (; actor < *(unsigned char **)(context + 4) + *(int *)(context + 0x38) * 0x1270; actor += 0x1270) {
        if ((*(unsigned int *)(actor + 0x8C) & 1) && actor[0x94] == kind)
            ++count;
    }
    return count;
}

int fn_8009F7C4(int kind)
{
    struct Context {
        unsigned char pad[0xAC8];
        unsigned int bits[8];
    };
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F844(int kind);
    unsigned char *actor = fn_8009F844(kind);

    if (actor != 0) {
        if (actor[0x90] == 3 || *(short *)(actor + 0xFAC) <= 0)
            return 1;
    } else {
        if (((struct Context *)lbl_803381B0)->bits[(unsigned int)kind >> 5] &
            (0x80000000u >> (kind & 31)))
            return 1;
    }
    return 0;
}

void *fn_8009F844(int kind)
{
    extern unsigned char *lbl_803381B0;
    short i;

    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); ++i) {
        unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int *)(actor + 0x8C) & 1) && actor[0x94] == kind)
            return actor;
    }
    return 0;
}

void *fn_8009F8A4(int kind, int variant)
{
    extern unsigned char *lbl_803381B0;
    short i;

    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); ++i) {
        unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int *)(actor + 0x8C) & 1) &&
            actor[0x94] == kind && actor[0x95] == variant)
            return actor;
    }
    return 0;
}

void *fn_8009F910(void *excluded)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *data = excluded;
    short i;

    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x38); ++i) {
        unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 4) + i * 0x1270;
        if ((*(unsigned int *)(actor + 0x8C) & 1) && data != actor &&
            (*(unsigned int *)(actor + 0x94) & 0xFFFF0000u) ==
            (*(unsigned int *)(data + 0x94) & 0xFFFF0000u))
            return actor;
    }
    return 0;
}

void fn_8009F984(int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021CFC8[][2])(void *);
    extern int fn_8009FCA0(void *, int);
    extern int fn_8018AFE0(void *);
    extern void fn_8018B868(void *);
    extern void fn_8009FBC0(void *);
    unsigned char *actor;
    for (actor = *(unsigned char **)(lbl_803381B0 + 4);
         actor < *(unsigned char **)(lbl_803381B0 + 4) + *(int *)(lbl_803381B0 + 0x38) * 0x1270;
         actor += 0x1270) {
        if ((*(unsigned int *)(actor + 0x8C) & 3) == 3 &&
            fn_8009FCA0(actor, 2) == 0 && fn_8018AFE0(actor) == 0) {
            fn_8018B868(actor);
            fn_8009FBC0(actor);
            if (actor[0x90] != 6 || (*(unsigned int *)(actor + 0x178) & 0x10000))
                lbl_8021CFC8[actor[0x9A]][1](actor);
            lbl_8021CFC8[actor[0x9A]][0](actor);
            if (*(unsigned int *)(actor + 0x8C) & 1) {
                unsigned char a = actor[0x90];
                unsigned char b = actor[0x91];
                unsigned char c = actor[0x92];
                unsigned char d = actor[0x93];
                actor[0xFA8] = a;
                actor[0xFA9] = b;
                actor[0xFAA] = c;
                actor[0xFAB] = d;
                if (*(unsigned int *)(actor + 0x8C) & 0x40000000)
                    *(unsigned int *)(actor + 0x2C4) |= 0x20000;
                if (*(unsigned int *)(actor + 0x8C) & 0x80000000)
                    *(unsigned int *)(actor + 0x2C4) |= 0x40000;
            }
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x100000)
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x1000000u;
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x200000)
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x400000u;
    if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x400000)
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x800000u;
}

void fn_8009FB28(int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void (*lbl_8021CFCC[][2])(void *);
    extern void fn_800DD4C4(void *);
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 4);

    for (; actor < *(unsigned char **)(lbl_803381B0 + 4) +
                    *(int *)(lbl_803381B0 + 0x38) * 0x1270; actor += 0x1270) {
        if ((*(unsigned int *)(actor + 0x8C) & 3u) == 3u) {
            lbl_8021CFCC[actor[0x9A]][0](actor);
            fn_800DD4C4(actor);
        }
    }
}

void fn_8009FBC0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *data = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned int flags = *(unsigned int *)(data + 0x790);

    if (flags & 0x200u)
        return;
    if (*(unsigned int *)(data + 0x8C) & 0x80u) {
        *(float *)(data + 0x7A0) += step;
        if ((flags & 0x400u) && *(float *)(data + 0x7A0) > 240.0f) {
            *(unsigned int *)(data + 0x790) = flags & ~0x100000u;
            *(unsigned int *)(data + 0x7A8) |= 0x80000000u;
        }
    } else {
        *(float *)(data + 0x7A0) = 0.0f;
    }
}

void fn_8009FC30(int kind, unsigned int mask, int enabled)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);

    while (actor != 0) {
        if (actor[0x94] == kind) {
            if (enabled != 0)
                *(unsigned int *)(actor + 0x8C) |= mask;
            else
                *(unsigned int *)(actor + 0x8C) &= ~mask;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
}

void fn_8009FC80(void) {
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;

    *(short *)(context + 0x52588) = 0;
    *(unsigned int *)(context + 0xA70) &= ~0x80u;
}

int fn_8009FCA0(void *actor, int mask)
{
    struct Entry {
        unsigned char kind, state;
        unsigned char pad[2];
        unsigned int mask;
    };
    struct Table { struct Entry entries[2]; };
    struct Context {
        unsigned char pad0[0xA70];
        unsigned int flags;
        int flags2;
        unsigned char pad1[0x52508 - 0xA78];
        unsigned short states[16];
        unsigned short kinds[16];
        unsigned int masks[16];
        short count;
    };
    extern unsigned char *lbl_803381B0;
    extern struct Table lbl_801FEB70;
    struct Table table = lbl_801FEB70;
    unsigned char *data = actor;
    unsigned char *parent = *(unsigned char **)(data + 0x250);
    short i;
    short n = 2;

    if (!(((struct Context *)lbl_803381B0)->flags & 0x80))
        return 0;
    if ((mask & 4) && ((struct Context *)lbl_803381B0)->flags2 < 0)
        return 0;
    if ((mask & 2) && (((struct Context *)lbl_803381B0)->flags2 & 0x40000000))
        return 0;
    for (i = 0; i < ((struct Context *)lbl_803381B0)->count; ++i) {
        if (data[0x94] == ((struct Context *)lbl_803381B0)->kinds[i] &&
            data[0x97] == ((struct Context *)lbl_803381B0)->states[i]) {
            if (mask & ((struct Context *)lbl_803381B0)->masks[i])
                return 0;
        }
        if (parent) {
            if (parent[0x94] == ((struct Context *)lbl_803381B0)->kinds[i] &&
                parent[0x97] == ((struct Context *)lbl_803381B0)->states[i]) {
                if (mask & ((struct Context *)lbl_803381B0)->masks[i])
                    return 0;
            }
        }
    }
    for (i = 0; i < n; ++i) {
        if (data[0x94] == table.entries[i].kind &&
            data[0x97] == table.entries[i].state &&
            (mask & table.entries[i].mask))
            return 0;
    }
    if (mask & 2) {
        if (data[0x97] == 3 && *(int *)(data + 0x7A8) >= 0)
            return 1;
        if (data[0x97] == 4)
            return 1;
        if (data[0x97] == 2 && parent[0x97] != 1)
            return 1;
    }
    if (mask & 4) {
        if (data[0x97] == 3)
            return 1;
        if (data[0x97] == 4)
            return 1;
        if (data[0x97] == 2 && parent[0x97] != 1)
            return 1;
    }
    return 0;
}

void fn_8009FEC0(int kind, int state, unsigned int mask)
{
    struct Context {
        unsigned char pad0[0xA70];
        unsigned int flags;
        unsigned char pad1[0x52508 - 0xA74];
        unsigned short states[16];
        unsigned short kinds[16];
        unsigned int masks[16];
        short count;
    };
    extern unsigned char *lbl_803381B0;
    struct Context *context = (struct Context *)lbl_803381B0;

    context->flags |= 0x88;
    if (context->count > 15)
        return;
    context->kinds[context->count] = kind;
    context->states[context->count] = state;
    context->masks[context->count] = mask;
    ++context->count;
}

void fn_8009FF1C(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned int *bits = (unsigned int *)(context + 0x4C2E0);
    int i;

    *(short *)(context + 0x5260C) = 0;
    *(unsigned int *)(context + 0xA70) &= ~8u;
    for (i = 0; i < *(unsigned int *)(context + 0x44); ++i) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            unsigned char *entry = *(unsigned char **)(context + 0x10) + i * 0x388;
            *(unsigned int *)(entry + 0xD0) &= ~0x08000000u;
        }
    }
}

int fn_8009FF98(void *effect, unsigned int mask)
{
    struct Context {
        unsigned char pad0[0xA70];
        unsigned int flags;
        unsigned int flags2;
        unsigned char pad1[0x5258C - 0xA78];
        int ids[16];
        unsigned int masks[16];
        short count;
    };
    extern unsigned char *lbl_803381B0;
    extern void fn_800C37E0();
    extern int fn_800C3358(void *, unsigned short);
    unsigned char *data = effect;
    struct Context *context = (struct Context *)lbl_803381B0;
    short i;

    if (!(context->flags & 8) || *(void (**)(void))(data + 0x110) == fn_800C37E0)
        return 0;
    if (!(context->flags2 & 0x02000000u) && (*(unsigned int *)(data + 0xD0) & 0x08000000u))
        return 0;
    for (i = 0; i < ((struct Context *)lbl_803381B0)->count; ++i) {
        if (fn_800C3358(effect, ((struct Context *)lbl_803381B0)->ids[i]) &&
            (mask & ((struct Context *)lbl_803381B0)->masks[i]))
            goto disable;
    }
    if (mask & 2)
        goto allow;
    if (mask & 4)
        goto allow;
disable:
    *(unsigned int *)(data + 0xD0) |= 0x08000000u;
    return 0;
allow:
    return 1;
}

void fn_800A0094(int id, unsigned int mask)
{
    struct Context {
        unsigned char pad0[0xA70];
        unsigned int flags;
        unsigned char pad1[0x5258C - 0xA74];
        int ids[16];
        unsigned int masks[16];
        short count;
    };
    extern unsigned char *lbl_803381B0;
    struct Context *context = (struct Context *)lbl_803381B0;

    context->flags |= 8;
    if (context->count > 15)
        return;
    context->ids[context->count] = id;
    context->masks[context->count] = mask;
    ++context->count;
}

void fn_800A00E0(int kind, int state0, int state1, int state2, int state3)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);

    while (actor != 0) {
        if (actor[0x94] == kind) {
            actor[0x90] = state0;
            actor[0x91] = state1;
            actor[0x92] = state2;
            actor[0x93] = state3;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
}

void fn_800A011C(int kind, int matching)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);

    while (actor != 0) {
        if (matching) {
            if (actor[0x94] == kind)
                *(unsigned int *)(actor + 0x7A8) |= 0x80000000u;
        } else {
            if (actor[0x94] != kind)
                *(unsigned int *)(actor + 0x7A8) |= 0x80000000u;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
}

void *fn_800A016C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8008BDBC(void *, void *);
    extern void fn_8009E564(void *, void *);
    extern const float lbl_801FEB84[], lbl_801FEB88[];
    unsigned char *data = actor;
    void *result = 0;
    int kind = 0;
    int mode = 0;
    if (*(unsigned int *)(data + 0x790) & 0x2000) {
        result = fn_8009F3C4(0, 0x6B707, 0x75, 0, lbl_801FEB88[0], 255,
                            *(float *)(data + 0x184), *(float *)(data + 0x188) + lbl_801FEB84[0],
                            *(float *)(data + 0x18C), 0x1202, data[0x831], data[0x794]);
        if (result) mode = 1;
    } else if (*(unsigned int *)(data + 0x790) & 0x8000) {
        result = fn_8009F3C4(0, 0x6B707, 0x90, 0, lbl_801FEB88[0], 255,
                            *(float *)(data + 0x184), *(float *)(data + 0x188) + lbl_801FEB84[0],
                            *(float *)(data + 0x18C), 0x1202, data[0x831], data[0x794]);
        if (result) mode = 1;
    } else if (*(unsigned int *)(data + 0x790) & 0x2000000) {
        unsigned int stage = *(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000;
        if (stage == 0x1010000) { mode = 1; kind = 0x9E; }
        if (stage == 0x2010000) { mode = 2; kind = 0xB1; }
        if (stage == 0x3010000) { mode = 2; kind = 0x51; }
        if (kind != 0) {
            result = fn_8009F3C4(0, 0x6B707, kind, 0, lbl_801FEB88[0], 255,
                                *(float *)(data + 0x184), *(float *)(data + 0x188) + lbl_801FEB84[0],
                                *(float *)(data + 0x18C), 0x1202, data[0x831], data[0x794]);
        }
    }
    if (result) {
        switch (mode) {
        case 1: fn_8008BDBC(result, actor); break;
        case 2: fn_8009E564(result, actor); break;
        }
    }
    return result;
}

void *fn_800A031C(int kind, void *position, void *values, float scale)
{
    struct Triple { unsigned int a, b, c; };
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_801FEB90[];
    float *pos = position;
    unsigned char *actor = fn_8009F3C4(0, 0x6B707, kind, 0, 0.0f, 255,
                                      pos[0], pos[1], pos[2], 0x202, 255, 0);
    if (actor != 0) {
        if (scale <= 0.0f)
            *(float *)(actor + 0xA8) = lbl_801FEB90[0];
        else
            *(float *)(actor + 0xA8) = scale;
        *(struct Triple *)(actor + 0x7C4) = *(struct Triple *)values;
        *(unsigned int *)(actor + 0x8C) &= ~0xF000u;
        fn_800FE8C0(actor, 1, 5);
        return actor;
    }
    return 0;
}

void fn_800A0400(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(context + 4);

    if (*(unsigned int *)(actor + 0x8C) & 1) {
        *(unsigned int *)(context + 0xA8C) &= ~0x2000u;
        *(unsigned int *)(actor + 0x7A8) |= 0x80000000u;
    }
}

void fn_800A0430(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FEB98[], lbl_801FEB9C[], lbl_801FEBA0[];
    extern const float lbl_801FEBA4[], lbl_801FEBA8[], lbl_801FEBAC[];
    extern const float lbl_801FEBB4[], lbl_801FEBB8[], lbl_801FEBBC[];
    extern const float lbl_801FEBB0[];
    extern void *fn_800C513C(int, int, float *);
    extern float fn_8019D704(void);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    unsigned char *effect;
    int count = 0;
    float dy, dz;
    float position[3];

    while (actor != 0) {
        if ((*(unsigned int *)(actor + 0x8C) & 7) == 7 && actor[0x90] == 1 &&
            (actor[0x94] == 0xB || actor[0x94] == 0 || actor[0x94] == 0xA ||
             actor[0x94] == 0xC3 || actor[0x94] == 0xC2 ||
             (actor[0x94] == 9 && actor[0x9A] == 0) || actor[0x94] == 8)) {
            dy = *(float *)(actor + 0x64) - *(float *)(player + 0x64);
            dz = *(float *)(actor + 0x68) - *(float *)(player + 0x68);
            if (dy < lbl_801FEB98[0]) dy = -dy;
            if (dz < lbl_801FEB9C[0] && dy < lbl_801FEB9C[0] && dy > lbl_801FEBA0[0]) {
                effect = fn_800C513C(0x16D, 1, (float *)(actor + 0x19C));
                if (effect != 0) {
                    *(float *)(effect + 0xB4) = lbl_801FEBA4[0];
                    *(float *)(effect + 0x98) = lbl_801FEBA8[0];
                    *(unsigned int *)(effect + 0x10C) = 0x1040100;
                    *(float *)(effect + 0x60) = fn_8019D704() * lbl_801FEBAC[0];
                }
                *(float *)(actor + 0x7DC) = lbl_801FEBB0[0];
                fn_800FE8C0(actor, 1, 7);
                ++count;
            }
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    if (count <= 1) {
        effect = fn_800C513C(0x16D, 1, (float *)(player + 0x19C));
        if (effect != 0) {
            *(float *)(effect + 0xB4) = lbl_801FEBA4[0];
            *(unsigned int *)(effect + 0x10C) = 0x1040100;
            *(float *)(effect + 0x98) = lbl_801FEBA8[0];
        }
    }
    position[0] = lbl_801FEB98[0];
    position[1] = lbl_801FEB98[0];
    position[2] = lbl_801FEBB4[0];
    fn_800067D0(*(signed char *)(player + 0x794), *(unsigned int *)(player + 0x8C) & 0x80000,
                player + 0x60, player + 0x6C, position, position, 0, 0);
    effect = fn_800C513C(0x16D, 1, position);
    if (effect != 0) {
        *(float *)(effect + 0xB4) = lbl_801FEBA4[0];
        *(unsigned int *)(effect + 0x10C) = 0x1040100;
        *(float *)(effect + 0x98) = lbl_801FEBA8[0];
        *(float *)(effect + 0x60) = fn_8019D704() * lbl_801FEBAC[0];
    }
    position[0] = lbl_801FEB98[0];
    position[1] = lbl_801FEB98[0];
    position[2] = lbl_801FEBB8[0];
    fn_800067D0(*(signed char *)(player + 0x794), *(unsigned int *)(player + 0x8C) & 0x80000,
                player + 0x60, player + 0x6C, position, position, 0, 0);
    effect = fn_800C513C(0x16D, 1, position);
    if (effect != 0) {
        *(float *)(effect + 0xB4) = lbl_801FEBA4[0];
        *(unsigned int *)(effect + 0x10C) = 0x1040100;
        *(float *)(effect + 0x98) = lbl_801FEBA8[0];
        *(float *)(effect + 0x60) = fn_8019D704() * lbl_801FEBBC[0];
    }
}

int fn_800A0740(void *actor, int value)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *data = actor;
    int difficulty = *(signed char *)(lbl_803381B0 + 0xF1);

    if (difficulty == 2)
        value += (unsigned int)value >> 2;
    if (difficulty == 3)
        value += (unsigned int)value >> 2;
    *(short *)(data + 0xFAE) = *(short *)(data + 0xFAC) = value;
    return value;
}

int fn_800A0780(void *actor, unsigned int mode)
{
    struct Context {
        unsigned char pad[0xA90];
        unsigned int bits[8];
    };
    extern unsigned char *lbl_803381B0;
    unsigned char *data = actor;

    ((struct Context *)lbl_803381B0)->bits[data[0x105B] >> 5] |=
        0x80000000u >> (data[0x105B] & 31);
    switch (mode) {
    case 0:
        if ((((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 1) >> 5] &
             (0x80000000u >> ((data[0x105B] + 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 2) >> 5] &
             (0x80000000u >> ((data[0x105B] + 2) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 3) >> 5] &
             (0x80000000u >> ((data[0x105B] + 3) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 4) >> 5] &
             (0x80000000u >> ((data[0x105B] + 4) & 31))))
            return 1;
        break;
    case 1:
        if ((((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 1) >> 5] &
             (0x80000000u >> ((data[0x105B] - 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 1) >> 5] &
             (0x80000000u >> ((data[0x105B] + 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 2) >> 5] &
             (0x80000000u >> ((data[0x105B] + 2) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 3) >> 5] &
             (0x80000000u >> ((data[0x105B] + 3) & 31))))
            return 1;
        break;
    case 2:
        if ((((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 2) >> 5] &
             (0x80000000u >> ((data[0x105B] - 2) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 1) >> 5] &
             (0x80000000u >> ((data[0x105B] - 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 1) >> 5] &
             (0x80000000u >> ((data[0x105B] + 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 2) >> 5] &
             (0x80000000u >> ((data[0x105B] + 2) & 31))))
            return 1;
        break;
    case 3:
        if ((((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 3) >> 5] &
             (0x80000000u >> ((data[0x105B] - 3) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 2) >> 5] &
             (0x80000000u >> ((data[0x105B] - 2) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 1) >> 5] &
             (0x80000000u >> ((data[0x105B] - 1) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] + 1) >> 5] &
             (0x80000000u >> ((data[0x105B] + 1) & 31))))
            return 1;
        break;
    case 4:
        if ((((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 4) >> 5] &
             (0x80000000u >> ((data[0x105B] - 4) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 3) >> 5] &
             (0x80000000u >> ((data[0x105B] - 3) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 2) >> 5] &
             (0x80000000u >> ((data[0x105B] - 2) & 31))) &&
            (((struct Context *)lbl_803381B0)->bits[(data[0x105B] - 1) >> 5] &
             (0x80000000u >> ((data[0x105B] - 1) & 31))))
            return 1;
        break;
    }
    return 0;
}

void fn_800A0A24(void *actor, int joint)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C503C(int, int, void *, int);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    unsigned char *data = actor;
    unsigned int i;
    void **slot;
    unsigned char *effect;

    if (lbl_803381B0[0x5245A] != 0 ||
        ((*(unsigned int *)(data + 0x7A8) & 0x100) &&
         (*(unsigned int *)(data + 0x8C) & 4) &&
         (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000))) {
        float lifetime = 80.0f;
        float second_scale = 2.0f;
        float third_angle = 87.890625f;
        float fourth_angle = -43.945313f;
        float fall_speed = -0.05f;
        float default_scale = 1.6f;
        for (i = 0, slot = (void **)(data + 0xFB8); i < 4; ++i, ++slot) {
            if (*slot == 0) {
                effect = fn_800C503C(i + 0x58, 0x24, *(void **)(data + 0x84), joint);
                if (effect != 0) {
                    *(float *)(effect + 0x98) = default_scale;
                    *(float *)(effect + 0x238) = lifetime;
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    switch (i) {
                    case 0:
                        break;
                    case 1:
                        *(float *)(effect + 0x98) = second_scale;
                        break;
                    case 2:
                        *(float *)(effect + 0x88) = third_angle;
                        *(unsigned int *)(effect + 0xD0) |= 0x4000;
                        break;
                    case 3:
                        *(float *)(effect + 0x88) = fourth_angle;
                        break;
                    }
                    *(float *)(effect + 0x9C) = fall_speed;
                    *(short *)(effect + 0xD4) = -1;
                }
                *slot = effect;
            }
        }
    } else {
        if (*(void **)(data + 0xFB8) != 0) {
            if (fn_800C3358(*(void **)(data + 0xFB8), 0x58))
                fn_8019CAC0(*(void **)(data + 0xFB8));
            *(void **)(data + 0xFB8) = 0;
        }
        if (*(void **)(data + 0xFBC) != 0) {
            if (fn_800C3358(*(void **)(data + 0xFBC), 0x59))
                fn_8019CAC0(*(void **)(data + 0xFBC));
            *(void **)(data + 0xFBC) = 0;
        }
        if (*(void **)(data + 0xFC0) != 0) {
            if (fn_800C3358(*(void **)(data + 0xFC0), 0x5A))
                fn_8019CAC0(*(void **)(data + 0xFC0));
            *(void **)(data + 0xFC0) = 0;
        }
        if (*(void **)(data + 0xFC4) != 0) {
            if (fn_800C3358(*(void **)(data + 0xFC4), 0x5B))
                fn_8019CAC0(*(void **)(data + 0xFC4));
            *(void **)(data + 0xFC4) = 0;
        }
    }
}

void fn_800A0C40(void *actor, void *position, int joint, float scale)
{
    struct Position { float x, y, z; };
    struct EffectState {
        struct Position position;
        int joint;
        unsigned char state[4];
        float scale;
    };
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *data = actor;
    unsigned char *effect = fn_800C513C(6, 0x15, position);
    struct EffectState *state;

    if (effect != 0) {
        *(float *)(effect + 0x98) = scale;
        *(float *)(effect + 0x238) = 80.0f;
        state = (struct EffectState *)(effect + 0x114);
        fn_800EA618(effect + 0x258, actor, joint);
        *(unsigned short *)(effect + 0x220) = *(unsigned short *)(data + 0x1260);
        state->position.x = ((struct Position *)position)->x;
        state->position.y = ((struct Position *)position)->y;
        state->position.z = ((struct Position *)position)->z;
        state->joint = joint;
        state->state[0] = data[0x90];
        state->state[1] = data[0x91];
        state->state[2] = data[0x92];
        state->state[3] = data[0x93];
        state->scale = scale;
    }
}

void *fn_800A0D00(void *actor, void *position, int joint, float scale)
{
    struct Position { float x, y, z; };
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    unsigned char *data = actor;
    unsigned char *effect = fn_800C503C(6, 0x2C, *(void **)(data + 0x84), joint);

    if (effect != 0) {
        fn_800C52FC(effect, 0, 0xFF, 0x10, 1.0f, 0, scale, 0.0f, 0.0f);
        *(struct Position *)(effect + 0x40) = *(struct Position *)position;
        *(float *)(effect + 0x238) = 80.0f;
    }
    return effect;
}

void fn_800A0DB0(void *position, int amount, int mode, float angle)
{
    extern unsigned char lbl_802C6280[];
    extern const unsigned short lbl_801FEBE8[];
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern void *fn_800C513C(int, int, void *);
    struct Vector { float x, y, z; };
    struct Vector point;
    unsigned char *player = lbl_802C6280;
    struct Vector *origin = position;
    unsigned char *effect;
    struct Vector *velocity;
    int tier, index, count, i, spawned;

    if (amount != 0) {
        spawned = 0;
        /* Keep the spawn-table index separate from the velocity tier. */
        for (index = 0, tier = 0; tier < 4; index++, tier++) {
            count = amount / lbl_801FEBE8[index];
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    point.x = origin->x;
                    point.y = origin->y + 30.0f + fn_8019D6A4() * 100.0f;
                    point.z = origin->z + (spawned & 1) * 20;
                    effect = fn_800C513C(0xE0 - index, 14, &point);
                    if (effect != 0) {
                        velocity = (struct Vector *)(effect + 0x114);
                        *(unsigned int *)(effect + 0x360) |= 0x20;
                        *(unsigned int *)(effect + 0x248) |= 0x40000;
                        effect[0x24C] = player[0x794];
                        effect[0x24D] = (fn_8019D630() & 3) * 2 + (i & 7);
                        if (mode != 0) {
                            if (*(float *)(effect + 0x40) < 0.0f)
                                *(float *)(effect + 0x58) = fn_8019D6A4() * 5.0f + 2.0f;
                            else if (*(float *)(effect + 0x40) > 0.0f)
                                *(float *)(effect + 0x58) = -2.0f - fn_8019D6A4() * 5.0f;
                            *(float *)(effect + 0x5C) = (float)spawned + 20.0f + (float)tier + fn_8019D6A4() * 5.0f;
                            if (fn_8019D630() & 1)
                                *(float *)(effect + 0x60) = (float)i + fn_8019D6A4() * 7.0f;
                            else
                                *(float *)(effect + 0x60) = (float)-i - fn_8019D6A4() * 7.0f;
                        } else {
                            if (*(float *)(effect + 0x40) < 0.0f)
                                *(float *)(effect + 0x58) = fn_8019D6A4() * 3.0f;
                            else if (*(float *)(effect + 0x40) > 0.0f)
                                *(float *)(effect + 0x58) = -(fn_8019D6A4() * 3.0f);
                            *(float *)(effect + 0x5C) = (float)spawned + 8.0f + (float)tier;
                            if (angle >= 1.5707963705062866f)
                                *(float *)(effect + 0x60) = (float)i + 2.0f;
                            else
                                *(float *)(effect + 0x60) = -2.0f - (float)i;
                        }
                        *(float *)(effect + 0x70) = 1.8f;
                        velocity->x = *(float *)(effect + 0x58);
                        velocity->y = *(float *)(effect + 0x5C);
                        velocity->z = *(float *)(effect + 0x60);
                        spawned++;
                    }
                }
            }
            /* Preserve the indexed load operand order used for the remainder. */
            amount %= index[lbl_801FEBE8];
        }
    }
}

void fn_800A1198(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A0DB0(void *, int, int, float);
    unsigned char *data = actor;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000u)) {
        if (*(unsigned int *)(data + 0x82C) & 2u)
            *(unsigned short *)(data + 0x832) *= 3;
        fn_800A0DB0(data + 0x60, *(unsigned short *)(data + 0x832), 0,
                    *(float *)(data + 0x70));
    }
}

void fn_800A11F8(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A0DB0(void *, int, int, float);
    unsigned char *data = actor;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000u)) {
        int count = data[0x1265];
        if (count != 0) {
            fn_800A0DB0(data + 0x60, count, 1, *(float *)(data + 0x70));
        }
    }
}

int fn_800A1240(void *excluded)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_802C60A4[];
    extern unsigned char *lbl_802C6184[];
    extern void fn_8019D768(float *, float *);
    extern float fn_800E90A4(float *, float *);
    extern float fn_80033188(float *, float *);
    unsigned char *actor;
    unsigned char *data = excluded;
    short i, j, count;
    struct Vector projected, first, second, position;

    for (i = 0; i < 56; ++i)
        lbl_802C60A4[i] = 0;
    count = 0;
    actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    for (; actor != 0; actor = *(unsigned char **)(actor + 0x784)) {
        if ((*(unsigned int *)(actor + 0x8C) & 7u) != 7u ||
            data == actor || (*(unsigned int *)(actor + 0x8C) & 0x10000000u))
            continue;
        {
            float dy = *(float *)(actor + 0x64) - *(float *)(data + 0x64);
            float dz;
            if (dy < 0.0f)
                dy = -dy;
            if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x40000000u)
                dz = fn_80033188((float *)(actor + 0x60), (float *)(data + 0x60));
            else {
                dz = *(float *)(actor + 0x68) - *(float *)(data + 0x68);
                if (dz < 0.0f)
                    dz = -dz;
            }
            if (!(dz <= 1200.0f && dy <= 1200.0f))
                continue;
        }
        position = *(struct Vector *)(actor + 0x19C);
        fn_8019D768((float *)&position, (float *)&projected);
        if (projected.x > 532.0f || projected.x < -20.0f ||
            projected.y > 478.0f || projected.y < -30.0f)
            continue;
        for (i = 0; lbl_802C6184[i] != 0; ++i) {
            if (lbl_802C6184[i] == actor)
                goto next;
        }
        first = *(struct Vector *)(data + 0x60);
        first.x = 0.0f;
        second = *(struct Vector *)(actor + 0x60);
        second.x = 0.0f;
        *(float *)(actor + 0x1038) = fn_800E90A4((float *)&first, (float *)&second);
        lbl_802C60A4[count] = actor;
        ++count;
next:;
    }
    --count;
    for (i = count; i > 0; --i) {
        for (j = 0; j < i; ++j) {
            if (*(float *)(lbl_802C60A4[j] + 0x1038) >
                *(float *)(lbl_802C60A4[j + 1] + 0x1038)) {
                unsigned char *tmp = lbl_802C60A4[j];
                lbl_802C60A4[j] = lbl_802C60A4[j + 1];
                lbl_802C60A4[j + 1] = tmp;
            }
        }
    }
    return count;
}

int fn_800A1520(void *excluded)
{
    struct Vector { float x, y, z; };
    extern unsigned char *lbl_803381B0;
    extern unsigned char *lbl_802C60A4[];
    extern unsigned char *lbl_802C6184[];
    extern void fn_8019D768(float *, float *);
    extern float fn_800E90A4(float *, float *);
    unsigned char *actor;
    unsigned char *data = excluded;
    short i, j, count;
    struct Vector projected, first, second, position;

    for (i = 0; i < 56; ++i)
        lbl_802C60A4[i] = 0;
    count = 0;
    actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    for (; actor != 0; actor = *(unsigned char **)(actor + 0x784)) {
        if ((*(unsigned int *)(actor + 0x8C) & 7u) != 7u ||
            data == actor || (*(unsigned int *)(actor + 0x8C) & 0x10000000u))
            continue;
        position = *(struct Vector *)(actor + 0x19C);
        fn_8019D768((float *)&position, (float *)&projected);
        if (projected.x > 532.0f || projected.x < -20.0f ||
            projected.y > 478.0f || projected.y < -30.0f)
            continue;
        for (i = 0; lbl_802C6184[i] != 0; ++i) {
            if (lbl_802C6184[i] == actor)
                goto next;
        }
        first = *(struct Vector *)(data + 0x60);
        first.x = 0.0f;
        second = *(struct Vector *)(actor + 0x60);
        second.x = 0.0f;
        *(float *)(actor + 0x1038) = fn_800E90A4((float *)&first, (float *)&second);
        lbl_802C60A4[count] = actor;
        ++count;
next:;
    }
    --count;
    for (i = count; i > 0; --i) {
        for (j = 0; j < i; ++j) {
            if (*(float *)(lbl_802C60A4[j] + 0x1038) >
                *(float *)(lbl_802C60A4[j + 1] + 0x1038)) {
                unsigned char *tmp = lbl_802C60A4[j];
                lbl_802C60A4[j] = lbl_802C60A4[j + 1];
                lbl_802C60A4[j + 1] = tmp;
            }
        }
    }
    return count;
}

void fn_800A1780(void *actor, void *values, float value)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_8019D610(void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800A407C(void *, int);
    struct Position { float x, y, z; };
    struct State {
        struct Position position, attachment;
        float value;
        unsigned char pad[8];
        unsigned char state[4];
    };
    unsigned char *data = actor;
    unsigned char *node = fn_8019D610(*(void **)(data + 0x84), 0);
    struct Position position;
    struct Position *input = values;
    unsigned char *effect;
    struct State *state;
    if (lbl_803381B0[0xF1] == 3 || lbl_803381B0[0x160] == 7)
        return;
    position.x = *(float *)(data + 0x184) + *(float *)(node + 0x60);
    position.y = *(float *)(data + 0x188) + *(float *)(node + 0x64);
    position.z = *(float *)(data + 0x18C) + *(float *)(node + 0x68);
    effect = fn_800C513C(0x121, 0x1E, &position.x);
    if (effect != 0) {
        *(unsigned int *)(effect + 0x248) |= 0x40000;
        effect[0x24C] = data[0x794];
        *(float *)(effect + 0xB4) = 120.0f;
        effect[0x10B] = 1;
        *(unsigned int *)(effect + 0x10C) = 0x1040100;
        *(float *)(effect + 0x238) = 60.0f;
        *(float *)(effect + 0x9C) -= 0.01f;
        *(float *)(effect + 0x98) = 0.2f;
        state = (struct State *)(effect + 0x114);
        fn_800EA618(effect + 0x258, actor, -1);
        state->position.x = input->x;
        state->position.y = input->y;
        state->position.z = input->z;
        state->value = value;
        state->attachment.x = *(float *)(effect + 0x264);
        state->attachment.y = *(float *)(effect + 0x268);
        state->attachment.z = *(float *)(effect + 0x26C);
        state->state[0] = data[0x90];
        state->state[1] = data[0x91];
        state->state[2] = data[0x92];
        state->state[3] = data[0x93];
        if (*(unsigned int *)(data + 0x8C) & 0x8000000)
            fn_800A407C(actor, input->y > 50.0f ? 0 : 1);
    }
}

void fn_800A1924(void *actor, float *offset, float *rotation, int mode, int variant)
{
    extern unsigned char *lbl_803381B0;
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800EA618(void *, void *, int);
    struct State {
        float position[3];
        float angle;
        unsigned char pad[4];
        short x, z;
        unsigned char mode, state[4];
    };
    unsigned char *data = actor;
    float position[3];
    unsigned int i;
    int special;
    unsigned char *effect;
    struct State *state;

    if (offset != 0) {
        position[0] = offset[0];
        position[1] = offset[1] + 100.0f;
        position[2] = offset[2];
    } else {
        position[0] = 0.0f;
        position[1] = 100.0f;
        position[2] = 0.0f;
    }
    ++lbl_803381B0[0x5245B];
    if (lbl_803381B0[0x5245B] > 4) {
        lbl_803381B0[0x5245B] = 0;
        special = 1;
        *(float *)(data + 0x7DC) += *(float *)(data + 0x7DC);
    } else {
        special = 0;
    }
    for (i = 0; i < 4; ++i) {
        effect = ((unsigned char **)(data + 0xFD0))[i];
        if (effect == 0) {
            if (variant) {
                if (special)
                    effect = fn_800C513C(0x13B, 0x1A, position);
                else
                    effect = fn_800C513C(0x13A, 0x1A, position);
            } else {
                effect = fn_800C513C(0x13A, 0x1A, position);
            }
            if (effect != 0) {
                state = (struct State *)(effect + 0x114);
                if (i & 1)
                    *(float *)(effect + 0x98) = 0.3f;
                if (!special) {
                    *(float *)(effect + 0x88) = 0.17578125f;
                    *(unsigned int *)(effect + 0xD0) |= 0x4000;
                }
                fn_800EA618(effect + 0x258, actor, -1);
                *(unsigned int *)(effect + 0x248) |= 0x40000;
                effect[0x24C] = data[0x794];
                state->position[0] = position[0];
                state->position[1] = position[1];
                state->position[2] = position[2];
                state->angle = (float)i * 1.5707963705062866f - 1.5707963705062866f;
                state->x = (int)rotation[0];
                state->z = (int)rotation[2];
                state->mode = mode;
                state->state[0] = data[0x90];
                state->state[1] = data[0x91];
                state->state[2] = data[0x92];
                state->state[3] = data[0x93];
            }
            ((unsigned char **)(data + 0xFD0))[i] = effect;
        }
    }
}

void fn_800A1B68(void *actor)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    struct Effect {
        unsigned char pad[0xA4];
        unsigned char state;
    };
    struct Actor {
        unsigned char pad[0xFB8];
        struct Effect *effects[32];
    };
    struct Actor *data = actor;
    unsigned int i = 0;

    do {
        struct Effect *effect = data->effects[i + 6];
        if (effect != 0) {
            if (fn_800C3358(effect, 0x13A))
                effect->state = 3;
            if (fn_800C3358(effect, 0x13B))
                effect->state = 3;
        }
        data->effects[i + 6] = 0;
        ++i;
    } while (i < 4);
}

int fn_800A1BEC(int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    int count = 0;

    while (actor != 0) {
        if (actor[0x94] == kind) {
            count++;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return count;
}

int fn_800A1C24(void *excluded, int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    int count = 0;

    while (actor != 0) {
        if (actor != excluded && actor[0x94] == kind &&
            (*(unsigned int *)(actor + 0x8C) & 7u) == 7u) {
            count++;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return count;
}

int fn_800A1C74(void *excluded, int kind, unsigned int mask)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    int count = 0;

    while (actor != 0) {
        if (actor != excluded && actor[0x94] == kind &&
            (*(unsigned int *)(actor + 0x8C) & mask) == mask) {
            count++;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return count;
}

void *fn_800A1CC4(void *excluded, int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);

    while (actor != 0) {
        if (actor != excluded && actor[0x94] == kind &&
            (*(unsigned int *)(actor + 0x8C) & 7u) == 7u) {
            return actor;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return 0;
}

void *fn_800A1D10(void *excluded)
{
    extern unsigned char *lbl_803381B0;
    extern float fn_800E90A4(float *, float *);
    unsigned char *data = excluded;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    float closest_distance = 9000000.0f;
    void *closest = 0;

    while (actor != 0) {
        if (actor != data && (*(unsigned int *)(actor + 0x8C) & 0x100007u) == 7u) {
            float distance = fn_800E90A4((float *)(data + 0x60), (float *)(actor + 0x60));
            if (distance <= closest_distance) {
                closest_distance = distance;
                closest = actor;
            }
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return closest;
}

void *fn_800A1DAC(void *excluded, int kind)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(lbl_803381B0 + 0xC84);

    while (actor != 0) {
        if (actor != excluded && actor[0x94] == kind &&
            (*(unsigned int *)(actor + 0x8C) & 7) == 7) {
            return actor;
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
    return 0;
}

int fn_800A1DF8(void *actor, void *operation, int multiplier)
{
    struct Record {
        unsigned int fields[7];
        float value;
        unsigned int fields2[4];
        signed char amount;
        unsigned char tail[7];
    };
    extern const struct Record lbl_801FEC88;
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    struct Record record = lbl_801FEC88;
    unsigned char *data = actor;
    struct Operation { unsigned char pad[0x222]; unsigned short code; };
    struct Operation *op = operation;
    unsigned char *target = lbl_802C6280;
    unsigned int flags = 0x10022000;
    unsigned char *effect;

    if (op == 0)
        return 2;
    if (op->code < 0x141 || op->code > 0x149)
        return 3;
    record.amount *= multiplier;
    if (op->code != *(unsigned short *)(data + 0xFB2)) {
        if (op->code == 0x141)
            record.value = 60.0f;
        else if (op->code == 0x142)
            record.value = 60.0f;
        else if (op->code == 0x143)
            record.value = 65.0f;
        else if (op->code == 0x144)
            record.value = 85.0f;
        else if (op->code == 0x145)
            record.value = 100.0f;
        else if (op->code == 0x146)
            record.value = 120.0f;
        else if (op->code == 0x147)
            record.value = 120.0f;
        else if (op->code == 0x149) {
            record.value = 125.0f;
            flags = 0x10022800;
        }
        if (op->code == 0x14D)
            return 1;
        if (op->code <= 0x149 &&
            (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
            effect = fn_800FE970(target, data, 0, 0, record.value, flags, 10);
            *(unsigned int *)(effect + 0x5C) |= 8;
        }
        *(unsigned short *)(data + 0xFB2) = op->code;
    }
    return 0;
}

void *fn_800A1FE0(void *actor, void *offset)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    unsigned char *data = actor;
    float *source = offset;
    float position[3];
    register void *effect asm("r3");

    if (source == 0) {
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
    } else {
        position[0] = source[0];
        position[1] = source[1];
        position[2] = source[2];
    }
    fn_800067D0(*(signed char *)(data + 0x794),
                *(unsigned int *)(data + 0x8C) & 0x80000u,
                data + 0x60, data + 0x6C, position, position, 0, 0);
    effect = fn_800C513C(0x141, 5, position);
    if (effect == 0)
        return 0;
    return effect;
}

void *fn_800A2080(void *actor, void *offset)
{
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, void *);
    extern const float lbl_801FECE4[];
    unsigned char *data = actor;
    float *source = offset;
    float position[3];
    register void *result asm("r3");
    unsigned char *effect;

    if (source == 0) {
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
    } else {
        position[0] = source[0];
        position[1] = source[1];
        position[2] = source[2];
    }
    fn_800067D0(*(signed char *)(data + 0x794),
                *(unsigned int *)(data + 0x8C) & 0x80000u,
                data + 0x60, data + 0x6C, position, position, 0, 0);
    effect = fn_800C513C(0x126, 1, position);
    if (effect == 0) {
        result = 0;
    } else {
        *(unsigned int *)(effect + 0xD0) |= 0x2000u;
        *(float *)(effect + 0x98) = 1.5f;
        *(float *)(effect + 0x9C) = lbl_801FECE4[0];
        result = effect;
    }
    return result;
}

int fn_800A214C(void *actor, int amount)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *data = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * 10.0f;

    if (*(short *)(data + 0xFB0) != 0) {
        *(short *)(data + 0xFB0) -= (unsigned int)step;
        step *= 20.0f;
        if (*(short *)(data + 0xFB0) % (unsigned int)step == 0)
            *(short *)(data + 0xFAC) -= amount;
        if (*(short *)(data + 0xFAC) <= 0)
            *(short *)(data + 0xFAC) = 1;
        if (*(short *)(data + 0xFB0) <= 0)
            *(short *)(data + 0xFB0) = 0;
        return *(short *)(data + 0xFB0);
    }
    return -1;
}

void fn_800A2260(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A26D0(void *);

    *(short *)(actor + 0x1050) -= (int)(*(float *)(lbl_803381B0 + 0x52484) * 10.0f);
    if (*(short *)(actor + 0x1050) <= 0) {
        *(short *)(actor + 0x1050) = 0;
        if (actor[0x1041] == 1)
            fn_800A26D0(actor);
    }
}

void fn_800A22D0(void *actor, void (*callback)(void *, int), int duration,
                 unsigned int threshold, int mode, float scale)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern const float lbl_801FED08[];
    unsigned char *data = actor;
    unsigned char *context = lbl_803381B0;
    unsigned char *effect;

    if (*(unsigned int *)(context + 0x574) & 0x00800000u)
        return;
    if (*(unsigned int *)(context + 0xA70) & 0x08000000u)
        return;
    if (threshold > *(unsigned short *)(data + 0x1054))
        return;
    if (data[0x1041] == 2)
        return;
    if (data[0x1041] != 1) {
        if (mode == 0)
            callback(actor, 0x122);
        else
            callback(actor, 0x11F);
        fn_80129D10(0, 0x3F);
        effect = fn_800C503C(0x103, 0, *(void **)(data + 0x84), 0);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x10C) = 0x01040100;
            *(float *)(effect + 0x98) = scale * *(float *)(data + 0x80);
            *(short *)(effect + 0xD4) = -1;
            if (mode != 0) {
                *(float *)(effect + 0xA8) = lbl_801FED08[0];
                *(float *)(effect + 0xAC) = lbl_801FED08[0];
            }
        }
    }
    *(short *)(data + 0x1050) = duration;
    *(short *)(data + 0x1054) = 0;
    data[0x1041] = 1;
    data[0x830] = 0xFF;
}

void fn_800A23F8(void *actor, void (*callback)(void *, int), int duration,
                 unsigned int threshold, float scale)
{
    extern void fn_800A22D0(void *, void (*)(void *, int), int, unsigned int,
                          int, float);

    fn_800A22D0(actor, callback, duration, threshold, 0, scale);
}

void fn_800A241C(void *actor, void (*callback)(void *, int), int duration)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_800A3B84(void *);
    unsigned char *data = actor;

    if ((*(unsigned int *)(lbl_803381B0 + 0x574) & 0x00800000u) == 0) {
        fn_800A3B84(actor);
        *(unsigned short *)(data + 0x1050) = 0;
        data[0x1041] = 2;
    }
}

void fn_800A2464(unsigned char *actor)
{
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    struct Vector { float x, y, z; };
    struct Vector vector;
    float matrix[12];
    struct Vector rotation;
    unsigned char *data = actor;
    struct Slots { void *entries[32]; };
    struct Slots *slots = (struct Slots *)(data + 0x8B4);
    unsigned char *effect;
    unsigned int i;

    for (i = 0; i < 32; ++i) {
        if (slots->entries[i] != 0) {
            effect = slots->entries[i];
            *(short *)(effect + 0xD4) = 30;
            effect[0xA4] = 2;
            *(float *)(effect + 0xB4) = 255.0f;
            slots->entries[i] = 0;
        } else {
            effect = fn_800C503C(0x122, 4, *(void **)(data + 0x84), 0);
            if (effect == 0)
                continue;
            *(int *)(effect + 0x120) = 1;
        }
        vector.x = *(float *)(data + 0x70) - (i & 7) * 0.7853981852531433f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        while (vector.x >= 3.1415927410125732f)
            vector.x -= 6.2831854820251465f;
        while (vector.x <= -3.1415927410125732f)
            vector.x += 6.2831854820251465f;
        rotation = vector;
        fn_800F89C4(matrix, &rotation);
        vector.x = 0.0f;
        vector.y = 0.0f;
        vector.z = 20.0f;
        fn_801C8A50(matrix, &vector.x, (float *)(effect + 0x58));
        *(float *)(effect + 0x68) = -(*(float *)(effect + 0x5C) / 20.0f);
        *(float *)(effect + 0x6C) = -(*(float *)(effect + 0x60) / 20.0f);
        *(float *)(effect + 0x98) *= 0.8f;
        *(float *)(effect + 0x9C) = 0.02f;
    }
    effect = fn_800C503C(0x117, 1, *(void **)(data + 0x84), 0);
    if (effect != 0) {
        *(int *)(effect + 0x10C) = 0x1040100;
        *(float *)(effect + 0x98) = 3.0f;
    }
    *(unsigned short *)(data + 0x1050) = 0;
    data[0x830] = 0;
    data[0x1041] = 0;
}

void fn_800A26D0(void *actor)
{
    extern void fn_800A3B84(void *);
    unsigned char *data = actor;

    fn_800A3B84(actor);
    *(unsigned short *)(data + 0x1050) = 0;
    data[0x830] = 0;
    data[0x1041] = 0;
}

void fn_800A270C(void *actor, int amount)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern int fn_800A28B8(int);
    int damage;
    unsigned char *data = actor;
    unsigned char *part = data + 0x5E8;
    unsigned char *global = lbl_802C6280;
    if (*(short *)(part + 0x102) != 0) {
        damage = fn_800A28B8(*(unsigned short *)(data + 0x1058) * amount / 100);
        if (lbl_803381B0[0x160] == 6)
            damage -= damage / 4;
        if (lbl_803381B0[0x5244E] > 1)
            damage += damage / 2;
        if (*(unsigned int *)(data + 0x7A8) & 0x100) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                damage *= 3;
            else
                damage *= 2;
        } else if (lbl_803381B0[0x5245A] != 0) {
            unsigned int i;
            int multiplier = 1;
            for (i = 0; i < *(short *)(part + 0x102); ++i) {
                unsigned char *node = ((unsigned char **)(part + 0xC0))[i];
                if (*(unsigned int *)(node + 0x38) & 0x10)
                    multiplier = 3;
                if (*(unsigned int *)(node + 0x38) & 0x20)
                    multiplier = 3;
            }
            damage *= multiplier;
        }
        if (data[0x90] == 2 && (data[0x91] == 4 || data[0x91] == 6 || data[0x91] == 5))
            damage *= 2;
        *(unsigned short *)(data + 0xFAC) -= damage;
        *(unsigned short *)(data + 0x1056) += damage;
        *(unsigned short *)(data + 0x1054) += damage;
        if (*(void **)(global + 0xFA8) == actor)
            global[0x28FE] = 10;
    }
}

int fn_800A28B8(int value)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *context = lbl_803381B0;

    if (*(unsigned int *)(context + 0xAA4) & 0x40000000u)
        value += value;
    if (*(unsigned int *)(context + 0x574) & 0x40000000u)
        return 20000;
    return value;
}

int fn_800A28E8(int value)
{
    return value;
}

void fn_800A28EC(void *actor, int index)
{
    extern void *fn_8019D610(void *, int);
    extern unsigned char *lbl_803381B0;
    extern signed char lbl_801FED3C[];
    unsigned char *data = actor;
    unsigned char *node = fn_8019D610(*(void **)(data + 0x84), index);
    unsigned int flags = *(unsigned int *)(data + 0x8C);

    *(unsigned int *)(data + 0x8C) = flags & ~0x8000u;
    if (!(flags & 0x400000u)) {
        *(float *)(node + 0x68) += lbl_801FED3C[*(unsigned short *)(lbl_803381B0 + 0x52430)];
    }
    if (*(unsigned short *)(lbl_803381B0 + 0x52430) == 1) {
        *(unsigned int *)(data + 0x8C) |= 0x8000u;
        *(float *)(node + 0x68) = 0.0f;
    }
}

int fn_800A29A8(void *actor, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FED5C[];
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    extern int fn_80129E1C(void *, int, int);
    extern void fn_800FE8EC(void *, float *);
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800E95A8(void *, void *);
    unsigned char *data = actor;
    unsigned char *part = data + 0x5E8;
    unsigned char *global = lbl_802C6280;
    unsigned char *node;
    /* Preserve the target pointer allocation across the independent flag tests. */
    register unsigned char *target asm("r9");
    int choice;
    unsigned char *context;

    *(unsigned int *)(data + 0x82C) = 0;
    if (*(short *)(part + 0x102) == 0)
        return 0;
    node = *(unsigned char **)(part + 0xC0);
    if (lbl_803381B0[0x5244E] > 1) {
        if (*(short *)(data + 0x7F4) != -2) {
            if (*(short *)(data + 0x7F4) == -1) {
                choice = fn_8019D630() & 3;
                if (*(unsigned int *)(node + 0x38) & 0x200000) {
                    fn_80129D10(0, 0x50);
                } else if ((*(unsigned int *)(data + 0x7A8) & 0x1000) &&
                           (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
                    switch (choice) {
                    case 0:
                        fn_80129D10(0, 0x9e);
                        fn_80129D10(0, 0x9f);
                        break;
                    case 1: case 3:
                        fn_80129D10(0, 0xa0);
                        fn_80129D10(0, 0xa1);
                        break;
                    case 2: default:
                        fn_80129D10(0, 0xa2);
                        fn_80129D10(0, 0xa3);
                        break;
                    }
                } else if (*(short *)(data + 0x1050) > 0 && mode <= 0) {
                    fn_80129D10(0, 0x3E);
                } else if (data[0x830] == 0xFF && mode <= 0) {
                    fn_80129D10(0, 0x3D);
                } else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    switch (choice) {
                    case 0:
                        fn_80129D10(0, 0x9e);
                        fn_80129D10(0, 0x9f);
                        break;
                    case 1: case 3:
                        fn_80129D10(0, 0xa0);
                        fn_80129D10(0, 0xa1);
                        break;
                    case 2: default:
                        fn_80129D10(0, 0xa2);
                        fn_80129D10(0, 0xa3);
                        break;
                    }
                } else {
                    switch (choice) {
                    case 0:
                        fn_80129D10(0, 0x98);
                        fn_80129D10(0, 0x99);
                        break;
                    case 1: case 3:
                        fn_80129D10(0, 0x9a);
                        fn_80129D10(0, 0x9b);
                        break;
                    case 2: default:
                        fn_80129D10(0, 0x9c);
                        fn_80129D10(0, 0x9d);
                        break;
                    }
                }
            } else {
                fn_80129E1C(actor, *(unsigned short *)(data + 0x7F4), 0);
            }
        }
    } else {
        if (*(short *)(data + 0x7F6) != -2) {
            if (*(short *)(data + 0x7F6) == -1) {
                if (*(unsigned int *)(node + 0x38) & 0x200000) {
                    fn_80129D10(0, 0x50);
                } else if ((*(unsigned int *)(data + 0x7A8) & 0x1000) &&
                           (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
                    choice = fn_8019D630() & 3;
                    switch (choice) {
                    case 0:
                        fn_80129D10(0, 0xb4);
                        fn_80129D10(0, 0xb5);
                        break;
                    case 1: case 3:
                        fn_80129D10(0, 0xb6);
                        fn_80129D10(0, 0xb7);
                        break;
                    case 2: default:
                        fn_80129D10(0, 0xb8);
                        fn_80129D10(0, 0xb9);
                        break;
                    }
                } else if (*(short *)(data + 0x1050) > 0 && mode <= 0) {
                    fn_80129D10(0, 0x3E);
                } else if (data[0x830] == 0xFF) {
                    fn_80129D10(0, 0x3D);
                } else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    choice = fn_8019D630() & 3;
                    switch (choice) {
                    case 0:
                        fn_80129D10(0, 0xb4);
                        fn_80129D10(0, 0xb5);
                        break;
                    case 1: case 3:
                        fn_80129D10(0, 0xb6);
                        fn_80129D10(0, 0xb7);
                        break;
                    case 2: default:
                        fn_80129D10(0, 0xb8);
                        fn_80129D10(0, 0xb9);
                        break;
                    }
                } else if (global[0x10E4] != 0) {
                    if (fn_8019D630() & 1)
                        fn_80129D10(0, 0x94);
                    else
                        fn_80129D10(0, 0x95);
                } else {
                    if (fn_8019D630() & 1)
                        fn_80129D10(0, 0x37);
                    else
                        fn_80129D10(0, 0x38);
                }
            } else {
                fn_80129E1C(actor, *(unsigned short *)(data + 0x7F6), 0);
            }
        }
    }
    data[0x105D] = 0;
    node = *(unsigned char **)(part + 0xC0);
    context = lbl_803381B0;
    *(unsigned short *)(data + 0x1058) = *(signed char *)(node + 0x3F) * 10;
    if (context[0xF1] == 0 &&
        (*(unsigned int *)(context + 0xAA4) & 0x49000000))
        *(unsigned short *)(data + 0x1058) *= 2;
    if (*(unsigned int *)(node + 0x38) & 0x400)
        *(unsigned short *)(data + 0x1058) += *(unsigned short *)(data + 0x1058) / 2;
    fn_800FE8EC(node, (float *)(data + 0x820));
    if (!(*(unsigned int *)(node + 0x38) & 0x20000000))
        *(unsigned int *)(data + 0x82C) |= 0x80000000;
    if (*(unsigned int *)(node + 0x5C) & 8)
        *(unsigned int *)(data + 0x82C) |= 2;
    target = *(unsigned char **)(part + 0x80);
    if ((*(unsigned int *)(node + 0x38) & 0x2000000) ||
        (*(int *)(global + 0x110C) != 0 &&
         !(*(unsigned int *)(node + 0x38) & 0x100000) &&
         !(*(unsigned int *)(global + 0x174) & 0x80)))
        *(unsigned int *)(target + 0x5C) |= 0x1000;
    if (*(unsigned int *)(data + 0x790) & 0x10)
        return 1;
    if (*(unsigned int *)(node + 0x38) & 0x1000) {
        *(unsigned int *)(lbl_803381B0 + 0xA88) |= 0x1000000;
        fn_800FE8C0(actor, 3, 0);
    } else if (lbl_803381B0[0x5245A] != 0) {
        *(float *)(data + 0x7DC) = lbl_801FED5C[0];
        if (*(short *)(data + 0xFAC) <= 0)
            fn_800FE8C0(actor, 3, 0);
        else {
            if (*(unsigned int *)(node + 0x38) & 0x100000)
                fn_800FE8C0(actor, 2, 3);
            else if (*(unsigned int *)(node + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 6);
            else if (*(unsigned int *)(node + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
        }
        return 1;
    } else {
        if (!(*(unsigned int *)(node + 0x38) & 0x2000)) {
            if (data[0x830] == 0xF0)
                return 0;
            if (*(short *)(data + 0x1050) > 0) {
                if (mode <= 0)
                    return 0;
                data[0x105D] = 1;
            } else if (data[0x830] == 0xFF) {
                return 0;
            }
        }
        data[0x1040] = 0;
        if ((*(unsigned int *)(data + 0x178) & 0x200) &&
            !(*(unsigned int *)(node + 0x38) & 0x100000) &&
            fn_800E95A8(actor, *(void **)(node + 0x28))) {
            data[0x1040] = 1;
            return 0;
        }
        data[0x830] = 0x80;
        if (mode <= 0)
            ++*(unsigned short *)(data + 0xFB6);
        if (*(unsigned int *)(node + 0x38) & 0x2000000)
            *(unsigned int *)(data + 0x7A8) |= 0x200;
        else if (*(int *)(global + 0x110C) != 0 &&
                 !(*(unsigned int *)(node + 0x38) & 0x100000) &&
                 !(*(unsigned int *)(global + 0x174) & 0x80))
            *(unsigned int *)(data + 0x7A8) |= 0x200;
        else
            *(unsigned int *)(data + 0x7A8) &= ~0x200u;
        if (*(unsigned int *)(node + 0x38) & 0x4000000)
            *(unsigned int *)(data + 0x7A8) |= 0x400;
        else
            *(unsigned int *)(data + 0x7A8) &= ~0x400u;
        if (*(short *)(data + 0xFAC) <= 0) {
            fn_800FE8C0(actor, 3, 0);
        } else if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) &&
                   lbl_803381B0[0x52453] != 0 &&
                   ((*(unsigned int *)(data + 0x7A8) & 0x100) ||
                    *(float *)(data + 0x7DC) > lbl_801FED5C[0] || mode == 2)) {
            if (*(unsigned int *)(node + 0x38) & 0x100000)
                fn_800FE8C0(actor, 2, 3);
            else if (*(unsigned int *)(node + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 6);
            else if (*(unsigned int *)(node + 0x38) & 0x10)
                fn_800FE8C0(actor, 2, 5);
            else
                fn_800FE8C0(actor, 2, 4);
            return 1;
        } else {
            if (*(unsigned int *)(node + 0x38) & 0x8000000)
                fn_800FE8C0(actor, 2, 3);
            else if (*(unsigned int *)(node + 0x38) & 0x800)
                fn_800FE8C0(actor, 2, 3);
            else if (*(unsigned int *)(node + 0x38) & 0x40)
                fn_800FE8C0(actor, 2, 1);
            else if (data[0x7E7] != 0)
                fn_800FE8C0(actor, 2, 2);
            else
                fn_800FE8C0(actor, 2, 0);
        }
    }
    return 1;
}

void fn_800A3118(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_801FED60[], lbl_801FED64[], lbl_801FED68[];
    extern const float lbl_801FED6C[], lbl_801FED70[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    unsigned char *data = actor;
    unsigned char *global = lbl_802C6280;
    unsigned char *effect;
    unsigned char *state;
    int code;
    float position[3];

    position[2] = lbl_801FED60[0];
    position[0] = lbl_801FED64[0];
    position[1] = lbl_801FED68[0];
    *(void **)(global + 0xFA8) = actor;
    effect = fn_800C5228(0x2AB, 7, position, 9);
    if (effect != 0) {
        *(unsigned int *)(effect + 0xD0) |= 0x2000;
        state = effect + 0x114;
        fn_8010EC3C(effect, 1);
        state[0x14] = 1;
    }
    *(void **)(global + 0x1038) = effect;
    code = 0;
    if (data[0x94] == 1) code = 0x2AD;
    else if (data[0x94] == 2) code = 0x2AC;
    else if (data[0x94] == 3) code = 0x2AE;
    else if (data[0x94] == 4) code = 0x2AF;
    else if (data[0x94] == 0xA9) code = 0x2B0;
    else if (data[0x94] == 5) code = 0x2B1;
    else if (data[0x94] == 6) code = 0x2B3;
    else if (data[0x94] == 7) code = 0x2B2;
    else if (data[0x94] == 0x14) code = 0x2BD;
    else if (data[0x94] == 0x17) code = 0x2BF;
    else if (data[0x94] == 0x18) code = 0x2BE;
    else if (data[0x94] == 0x97) code = 0x2C0;
    else if (data[0x94] == 0x0D) code = 0x2C1;
    else if (data[0x94] == 0x0B) code = 0x2C2;
    else if (data[0x94] == 0xB2) code = 0x343;
    else if (data[0x94] == 0xB3) code = 0x344;
    else if (data[0x94] == 0xB4) code = 0x345;
    else if (data[0x94] == 0xB5) code = 0x346;
    else if (data[0x94] == 0xBE) code = 0x2C0;
    else if (data[0x94] == 0xD1) code = 0x345;
    position[0] = lbl_801FED6C[0];
    position[1] = lbl_801FED70[0];
    if (code != 0) {
        effect = fn_800C5228(code, 7, position, 8);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            state = effect + 0x114;
            fn_8010EC3C(effect, 1);
            state[0x14] = 1;
        }
        *(void **)(global + 0x103C) = effect;
    }
}

void fn_800A3350(void)
{
    typedef struct PrimitiveVector { float x, y, z; } PrimitiveVector;
    typedef struct PrimitiveRecord {
        unsigned char pad00[0x10];
        unsigned int flags;
        int kind;
        PrimitiveVector vertices[4];
        unsigned int color0, color1, color2, color3;
        unsigned int mode;
        int texture;
        short layer;
    } PrimitiveRecord;
    struct DisplayContext {
        unsigned char pad[0x4E120];
        PrimitiveRecord *background;
        PrimitiveRecord *segments[21];
    };
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8033816C;
    extern const unsigned int lbl_801FED74[];
    extern void fn_8019CAC0(void *);
    extern PrimitiveRecord *fn_80009BF4(PrimitiveRecord *, const PrimitiveVector *,
        const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *,
        unsigned int, unsigned int, unsigned int, unsigned int, int, int);
    PrimitiveVector v[4];
    unsigned int colors[4];
    int i, remaining, value;
    int x, y;
    unsigned char *global = lbl_802C6280;
    unsigned char *actor = *(unsigned char **)(global + 0xFA8);
    struct DisplayContext *context;

    if (actor == 0)
        return;
    if (!(*(unsigned int *)(actor + 0x8C) & 1)) {
        struct DisplayContext *hidden;
        *(void **)(global + 0xFA8) = 0;
        if (*(void **)(global + 0x1038))
            fn_8019CAC0(*(void **)(global + 0x1038));
        *(void **)(global + 0x1038) = 0;
        if (*(void **)(global + 0x103C))
            fn_8019CAC0(*(void **)(global + 0x103C));
        *(void **)(global + 0x103C) = 0;
        hidden = (struct DisplayContext *)lbl_803381B0;
        hidden->background->flags &= ~4u;
        for (i = 0; i < 21; ++i)
            hidden->segments[i]->flags &= ~4u;
        return;
    }
    context = (struct DisplayContext *)lbl_803381B0;
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000u) {
        context->background->flags &= ~4u;
        for (i = 0; i < 21; ++i)
            context->segments[i]->flags &= ~4u;
        return;
    }
    x = (signed char)global[0x28FC] + 244;
    y = (signed char)global[0x28FD] + 410;
    v[0].x = x;
    v[0].y = y;
    v[0].z = 0.0f;
    v[1].x = (signed char)global[0x28FC] + 494;
    v[1].y = y;
    v[1].z = 0.0f;
    v[2].x = x;
    v[2].y = (signed char)global[0x28FD] + 430;
    v[2].z = 0.0f;
    v[3].x = (signed char)global[0x28FC] + 478;
    v[3].y = (signed char)global[0x28FD] + 430;
    v[3].z = 0.0f;
    value = ((unsigned char *)context->background)[0x48];
    if (global[0x7E7] == 2 && global[0x10EA]) {
        value -= 3;
        if (value < 32)
            value = 32;
    } else {
        value = 255;
    }
    colors[0] = 0x202020FFu + value;
    colors[1] = colors[0];
    colors[2] = colors[0];
    colors[3] = colors[0];
    fn_80009BF4(((struct DisplayContext *)lbl_803381B0)->background,
        &v[0], &v[1], &v[2], &v[3],
        colors[0], colors[1], colors[2], colors[3], 21, 0x10001);
    for (i = 0; i < 21; ++i) {
        if (((struct DisplayContext *)lbl_803381B0)->segments[i])
            ((struct DisplayContext *)lbl_803381B0)->segments[i]->flags &= ~4u;
    }
    remaining = *(short *)(*(unsigned char **)(global + 0xFA8) + 0xFAC);
    for (i = 0;
         i < (short)(*(short *)(*(unsigned char **)(global + 0xFA8) + 0xFAC) / 1000) + 1
             && remaining > 0 && i < 21;
         ++i) {
        if (remaining > 1000) {
            value = 250;
        } else {
            value = remaining / 4;
            if (value < 3)
                value = 3;
        }
        remaining -= 1000;
        if (remaining <= 3000) {
            v[0].x = x;
            v[0].y = y;
            v[0].z = 0.0f;
            v[1].x = x + value;
            v[1].y = y;
            v[1].z = 0.0f;
            v[2].x = x;
            v[2].y = y + 20;
            v[2].z = 0.0f;
            if (value > 234)
                v[3].x = x + 234;
            else
                v[3].x = x + value;
            v[3].y = y + 20;
            v[3].z = 0.0f;
            value = ((unsigned char *)((struct DisplayContext *)lbl_803381B0)->segments[i])[0x48];
            if (global[0x7E7] == 2 && global[0x10EA]) {
                value -= 3;
                if (value < 32)
                    value = 32;
            } else {
                value = 255;
            }
            colors[0] = lbl_801FED74[i] + value;
            colors[1] = colors[0];
            colors[2] = colors[0];
            colors[3] = colors[0];
            value = 20 - i;
            fn_80009BF4(((struct DisplayContext *)lbl_803381B0)->segments[i],
                &v[0], &v[1], &v[2], &v[3],
                colors[0], colors[1], colors[2], colors[3], value, 0x10001);
        }
    }
    lbl_8033816C = *(short *)(*(unsigned char **)(global + 0xFA8) + 0xFAC);
}

void fn_800A3898(void)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0;
    extern const float lbl_801FEDD4[], lbl_801FEDD8[];
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern int fn_800DE3A8(float *, float *, float *, float *, float *, float *);
    float translation[3];
    float rotation[3];
    float radius[3];
    float point[3];
    unsigned char *data = lbl_802C6280;
    unsigned char *actor;

    fn_800067D0(*(signed char *)(data + 0x794),
                *(unsigned int *)(data + 0x8C) & 0x80000u,
                data + 0x60, data + 0x6C, 0, point, 0, 0);
    actor = *(unsigned char **)(lbl_803381B0 + 0xC78);
    while (actor != 0) {
        if ((*(unsigned int *)(actor + 0x8C) & 0x100003u) == 3u) {
            *(unsigned short *)(actor + 0x7E4) = 0;
            if (*(float *)(actor + 0x104C) > lbl_801FEDD4[0]) {
                translation[0] = lbl_801FEDD8[0];
                translation[1] = lbl_801FEDD8[0];
                translation[2] = *(float *)(actor + 0x1048) * *(float *)(actor + 0x80);
                rotation[0] = lbl_801FEDD8[0];
                rotation[1] = lbl_801FEDD8[0];
                rotation[2] = lbl_801FEDD8[0];
                radius[0] = *(float *)(actor + 0x104C) * *(float *)(actor + 0x78);
                radius[1] = *(float *)(actor + 0x104C) * *(float *)(actor + 0x7C);
                radius[2] = *(float *)(actor + 0x104C) * *(float *)(actor + 0x80);
                if (fn_800DE3A8(point, (float *)actor, translation, rotation, radius, translation))
                    *(unsigned short *)(actor + 0x7E4) |= 1;
            }
        }
        actor = *(unsigned char **)(actor + 0x784);
    }
}

void fn_800A39E0(unsigned char *actor)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    struct Actor {
        unsigned char pad[0x834];
        void *first[32];
        void *second[32];
        unsigned char gap[0x684];
        void *effects[32];
    };
    struct Actor *data = (struct Actor *)actor;
    unsigned int i;
    void *effect;

    if (*(void **)(actor + 0xFB8) != 0) {
        if (fn_800C3358(*(void **)(actor + 0xFB8), 0x58))
            fn_8019CAC0(*(void **)(actor + 0xFB8));
        *(void **)(actor + 0xFB8) = 0;
    }
    if (*(void **)(actor + 0xFBC) != 0) {
        if (fn_800C3358(*(void **)(actor + 0xFBC), 0x59))
            fn_8019CAC0(*(void **)(actor + 0xFBC));
        *(void **)(actor + 0xFBC) = 0;
    }
    if (*(void **)(actor + 0xFC0) != 0) {
        if (fn_800C3358(*(void **)(actor + 0xFC0), 0x5A))
            fn_8019CAC0(*(void **)(actor + 0xFC0));
        *(void **)(actor + 0xFC0) = 0;
    }
    if (*(void **)(actor + 0xFC4) != 0) {
        if (fn_800C3358(*(void **)(actor + 0xFC4), 0x5B))
            fn_8019CAC0(*(void **)(actor + 0xFC4));
        *(void **)(actor + 0xFC4) = 0;
    }
    for (i = 0; i < 4; i++) {
        effect = data->effects[i + 6];
        if (effect != 0) {
            if (fn_800C3358(effect, 0x13A))
                fn_8019CAC0(data->effects[i + 6]);
            if (fn_800C3358(effect, 0x13B))
                fn_8019CAC0(data->effects[i + 6]);
        }
        data->effects[i + 6] = 0;
    }
    for (i = 0; i < 32; i++) {
        if (data->effects[i] != 0) {
            fn_8019CAC0(data->effects[i]);
            data->effects[i] = 0;
        }
        if (data->first[i] != 0) {
            fn_8019CAC0(data->first[i]);
            data->first[i] = 0;
        }
        if (data->second[i] != 0) {
            fn_8019CAC0(data->second[i]);
            data->second[i] = 0;
        }
    }
}

void fn_800A3B84(void *actor)
{
    extern int fn_800C3358(void *effect, unsigned short code);
    extern void fn_8019CAC0(void *effect);
    void **slot = (void **)((unsigned char *)actor + 0x8B4);
    unsigned int i;

    for (i = 0; i < 32; ++i, ++slot) {
        if (*slot != 0) {
            if (fn_800C3358(*slot, 0x122)) {
                fn_8019CAC0(*slot);
            }
            *slot = 0;
        }
    }
}

void fn_800A3BF0(void)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern float fn_800E90EC(void *, void *);
    extern float func_801B5900(float);
    unsigned char *list[56];
    unsigned char *player = lbl_802C6280;
    unsigned char left = 0, right = 0;
    short count = 0, i, j;
    unsigned char *actor;
    float y;
    int actor_count = *(int *)(lbl_803381B0 + 0x38);

    for (actor = *(unsigned char **)(lbl_803381B0 + 4);
         actor < *(unsigned char **)(lbl_803381B0 + 4) + actor_count * 0x1270;
         actor += 0x1270) {
        if ((*(unsigned int *)(actor + 0x8C) & 0x100003) == 3) {
            *(float *)(actor + 0x1044) = func_801B5900(fn_800E90EC(player + 0x60, actor + 0x60));
            if (*(float *)(player + 0x68) < *(float *)(actor + 0x68))
                actor[0x1043] = 0;
            else
                actor[0x1043] = 1;
            list[count] = actor;
            ++count;
        }
    }
    for (i = count - 1; i > 0; --i) {
        for (j = 0; j < i; ++j) {
            /* Retain the original allocation for the adjacent sort entries. */
            register unsigned char *temp asm("r10") = list[j];
            register unsigned char *next asm("r11") = list[j + 1];
            if (*(float *)(temp + 0x1044) > *(float *)(next + 0x1044)) {
                list[j] = next;
                list[j + 1] = temp;
            }
        }
    }
    for (i = count - 1; i > 0; --i) {
        for (j = 0; j < i; ++j) {
            if (*(float *)(list[j] + 0x64) > *(float *)(list[j + 1] + 0x64) + 180.0f) {
                unsigned char *temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    y = 65535.0f;
    for (j = 0; j < count; ++j) {
        actor = list[j];
        if (y > *(float *)(actor + 0x64) + 180.0f ||
            y < *(float *)(actor + 0x64) - 180.0f) {
            y = *(float *)(actor + 0x64);
            left = 0;
            right = 0;
        }
        if (actor[0x1043] == 0) {
            actor[0x1042] = left;
            ++left;
        } else {
            actor[0x1042] = right;
            ++right;
        }
    }
    player[0x2936] = right;
    player[0x2937] = left;
}

void fn_800A3E34(void *actor, int value, int mode, int enabled,
                 int amount, int variant)
{
    unsigned char *data = actor;

    *(short *)(data + 0xFAC) = value;
    *(short *)(data + 0xFAE) = value;
    *(short *)(data + 0x2CA) = mode;
    if (enabled == 0) {
        *(unsigned int *)(data + 0x8C) |= 0x100000;
    }
    *(short *)(data + 0x832) = amount;
    *(unsigned char *)(data + 0x1265) = variant;
}

void fn_800A3E60(void *actor, void *entries, int count)
{
    extern void fn_800DDA94(void *, void *, int);
    unsigned char *data = actor;

    if (!(*(unsigned int *)(data + 0x7A8) & 0x10) &&
        data[0x90] <= 1 && *(float *)(data + 0x103C) <= 0.0f) {
        fn_800DDA94(actor, entries, count);
    }
}

int fn_800A3EB0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    unsigned char *data = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);

    *(float *)(data + 0x1268) -= step;
    if (*(float *)(data + 0x1268) < 0.0f) {
        *(float *)(data + 0x1268) = 0.0f;
        *(short *)(data + 0x126C) = 0;
    }
    *(float *)(data + 0x103C) -= step;
    if (*(float *)(data + 0x103C) < 0.0f) {
        *(float *)(data + 0x103C) = 0.0f;
    }
    return (unsigned char)(int)*(float *)(data + 0x103C);
}

int fn_800A3F1C(void *actor, int threshold, float value)
{
    unsigned char *data = actor;
    *(float *)(data + 0x1268) = value;
    return ++*(short *)(data + 0x126C) >= threshold;
}

unsigned char fn_800A3F44(void *actor, int value)
{
    unsigned char *data = actor;

    if (*(float *)(data + 0x103C) < (float)value)
        *(float *)(data + 0x103C) = (float)(unsigned int)value;
    return (unsigned char)(int)*(float *)(data + 0x103C);
}

void fn_800A3FB8(void *actor, int amount)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern void fn_8019BF80(int);
    extern void fn_800A1198(void *);
    extern void fn_800F947C(int, void *, unsigned char);
    unsigned char *data = actor;

    fn_800FA450(lbl_802C6280, amount);
    *(unsigned int *)(data + 0x8C) &= ~0x9000u;
    fn_8019BF80(10);
    fn_800A1198(actor);
    fn_800F947C(1, data + 0x60, data[0x831]);
    *(unsigned int *)(data + 0x7A8) |= 0x80000000u;
}

void fn_800A402C(void *actor)
{
    extern int fn_801208B0(int handle);
    extern void fn_800A39E0(unsigned char *actor);
    extern void fn_801A8DA8(void *actor);
    extern void fn_800C53F8(void *actor);
    extern void fn_8019C5C0(void *actor);
    unsigned char *data = actor;

    fn_801208B0(*(int *)(data + 0x7FC));
    fn_800A39E0(data);
    fn_801A8DA8(actor);
    fn_800C53F8(actor);
    fn_8019C5C0(actor);
}

void fn_800A407C(void *actor, int mode)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_800C513C(int, int, float *);
    struct Position { float x, y, z; };
    struct State {
        unsigned char pad[0xC];
        void *actor;
        unsigned char state[4];
        struct Position position;
        unsigned char pad2[0x2C - 0x20];
        float value, delay;
    };
    unsigned char *data = actor;
    unsigned char *player = lbl_802C6280;
    struct Position position;
    unsigned char *effect;
    struct State *state;
    signed char i;
    float distance = *(float *)(player + 0x18C) - *(float *)(data + 0x18C);
    if ((distance < 0.0f ? -distance : distance) > 200.0f)
        return;
    if (*(float *)(player + 0x188) == *(float *)(player + 0x2D4) &&
        *(float *)(player + 0x188) < *(float *)(data + 0x2D4) + 60.0f &&
        *(float *)(player + 0x188) > *(float *)(data + 0x2D4) - 60.0f) {
        for (i = 0; i < 3; ++i) {
            position = *(struct Position *)(player + 0x184);
            position.y += 50.0f;
            effect = fn_800C513C(0x9A, 0x28, &position.x);
            if (effect != 0) {
                state = (struct State *)(effect + 0x114);
                *(unsigned int *)(effect + 0x248) |= 0x40000u;
                effect[0x24C] = player[0x794];
                state->actor = actor;
                state->state[0] = data[0x90];
                state->state[1] = data[0x91];
                state->state[2] = data[0x92];
                state->state[3] = data[0x93];
                if (*(float *)(data + 0x70) < 1.5707963705062866f)
                    position.z += 64.0f;
                else
                    position.z -= 64.0f;
                state->position = position;
                if (mode == 0) {
                    *(float *)(effect + 0x7C) = 3.1415927410125732f;
                    *(float *)(effect + 0x278) = 3.1415927410125732f;
                }
                state->value = 10.0f;
                state->delay = i * 20;
                *(float *)(effect + 0x98) = 0.3f;
                state->position.x = 1.0f;
                effect[0xA5] = 3;
            }
        }
    }
}

int fn_800A42C4(unsigned char *entity, unsigned int index, unsigned int frame,
                int flags, unsigned int speed)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int,
                           unsigned int);
    unsigned int *base;

    if ((int)index < 0) {
        base = *(unsigned int **)(entity + 0xB8C);
        index &= 0x7FFFFFFFu;
    } else {
        base = *(unsigned int **)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0xC);
    }
    *(unsigned int **)(entity + 0x168) = base;
    return fn_800E348C(entity, index, frame, flags, speed);
}

void fn_800A4308(void *actor)
{
    unsigned char *data = actor;

    *(unsigned int *)(data + 0x7A8) = (*(unsigned int *)(data + 0x7A8) & ~1u) | 0x20u;
    *(unsigned int *)(data + 0x8C) &= ~0x40000u;
    *(float *)(data + 0x2D4) = 0.0f;
    do {
        *(float *)(data + 0x60) = 0.0f;
        *(float *)(data + 0x64) = 0.0f;
        *(float *)(data + 0x68) = 0.0f;
    } while (0);
    *(float *)(data + 0x70) = 0.0f;
}
