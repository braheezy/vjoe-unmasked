#include "include_asm.h"

extern unsigned int lbl_803381B4;

extern unsigned char *lbl_803381B0;

void fn_8019BF80(int value)
{
    if (lbl_803381B4 & 0x04000000) {
        unsigned char *state = lbl_803381B0;
        if (*(int *)(state + 0xA80) >= 0) {
            *(int *)(state + 0x5242C) = value;
        }
    }
}

extern void *memset_like();
extern void debug_printf(char *, ...);
extern char lbl_8020D730[];

void *fn_8019BFA8(void)
{
    short i;
    short count = *(short *)(lbl_803381B0 + 0x5e);
    unsigned char *entry;
    void *result;
    for (i = 0; i < count; i++) {
        entry = *(unsigned char **)(lbl_803381B0 + 0x28) + i * 0x44;
        if (!(*(unsigned int *)entry & 1))
            break;
    }
    if (i < count) {
        memset_like(entry, 0, 0x44);
        *(unsigned int *)entry = 1;
        result = entry;
    } else {
        debug_printf(lbl_8020D730);
        result = 0;
    }
    return result;
}

void fn_8019C05C(void *entry)
{
    extern void *memset_like();

    if (entry != 0) {
        memset_like(entry, 0, 0x44);
    }
}

void *fn_8019C090(void)
{
    extern char lbl_8020D744[];
    short i;
    short count = *(short *)(lbl_803381B0 + 0x5a);
    struct PartsEntry {
        unsigned char pad0[0x78];
        float scale[3];
        void *next;
        unsigned char type;
        unsigned char pad89[3];
        unsigned int flags;
        float value90;
        float value94;
        float value98;
        float value9c;
        unsigned char padA0[0xac];
    };
    struct PartsEntry *entry;
    void *result;
    int one;
    for (i = 0; i < count; i++) {
        entry = *(struct PartsEntry **)(lbl_803381B0 + 0x24) + i;
        if (!(entry->flags & 1))
            break;
    }
    if (i < count) {
        memset_like(entry, 0, 0x14c);
        one = 1;
        entry->flags = one;
        entry->scale[0] = 1.0f;
        entry->scale[1] = 1.0f;
        entry->type = one;
        entry->scale[2] = 1.0f;
        entry->value90 = 0.0f;
        entry->value94 = 0.0f;
        entry->value98 = 0.0f;
        entry->value9c = 1.0f;
        result = entry;
    } else {
        debug_printf(lbl_8020D744);
        result = 0;
    }
    return result;
}

extern void *memset_like();

void fn_8019C174(void *entity)
{
    if (entity) {
        memset_like(entity, 0, 0x14c);
    }
}

void fn_8019C1A8(void *entry)
{
    extern void fn_8019C05C(void *entry);
    void *next;
    while (entry != 0) {
        next = *(void **)((unsigned char *)entry + 0xC);
        fn_8019C05C(entry);
        entry = next;
    }
}

void fn_8019C1E8(void *entity)
{
    extern void fn_8019C174(void *entity);

    while (entity) {
        void *next = *(void **)((unsigned char *)entity + 0x84);
        fn_8019C174(entity);
        entity = next;
    }
}


void fn_8019C228(void *entity)
{
    extern void fn_801A8DA8(void *actor);
    extern void fn_8019C1E8(void *entity);
    extern void fn_8019C1A8(void *entry);
    extern void fn_8019CE70(void *entry);
    struct MainSubBlock;
    extern void fn_800E3064(struct MainSubBlock *block);
    extern void fn_8019C2C4(void *entity);
    unsigned char *bytes = entity;

    if (entity) {
        fn_801A8DA8(entity);
        fn_8019C1E8(*(void **)(bytes + 0x84));
        *(void **)(bytes + 0x84) = 0;
        fn_8019C1A8(*(void **)(bytes + 0xC8));
        *(void **)(bytes + 0xC8) = 0;
        if (*(void **)(bytes + 0x304))
            fn_8019CE70(*(void **)(bytes + 0x304));
        *(unsigned int *)(bytes + 0x8C) &= ~1u;
        *(unsigned int *)(bytes + 0x160) = 0;
        *(unsigned int *)(bytes + 0x164) = 0;
        *(unsigned int *)(bytes + 0x168) = 0;
        *(unsigned int *)(bytes + 0x16C) = 0;
        *(unsigned int *)(bytes + 0x78C) = 0;
        *(unsigned int *)(bytes + 0x790) = 0;
        if (*(struct MainSubBlock **)(bytes + 0x77C))
            fn_800E3064(*(struct MainSubBlock **)(bytes + 0x77C));
        fn_8019C2C4(entity);
    }
}

void fn_8019C2C4(void *entity)
{
    extern int fn_800EA708(void **, int, int);
    extern void fn_8019C5C0(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C444(void *);
    extern void fn_8019C964(void *);
    void *objects[256];
    int count = fn_800EA708(objects, 1, 0);

    int i;
    for (i = 0; i < count; i++) {
        unsigned char *object = objects[i];
        if (*(void **)(object + 0x250) == entity) {
            switch (object[0x97]) {
            case 3: fn_8019C5C0(object); break;
            case 4: fn_8019C7CC(object); break;
            case 2: fn_8019C444(object); break;
            case 5: fn_8019C964(object); break;
            }
        }
    }
}

void *fn_8019C378(int value, int index)
{
    extern void fn_8019D424(void *entity);
    extern char lbl_8020D75C[];
    short i;
    short count = *(short *)(lbl_803381B0 + 0x36);
    unsigned char *entry;
    void *result;
    if (index == -1) {
        for (i = 1; i < count; i++) {
            entry = *(unsigned char **)lbl_803381B0 + i * 0xFA8;
            if (!(*(unsigned int *)(entry + 0x8C) & 1))
                break;
        }
    } else {
        i = index;
        entry = *(unsigned char **)lbl_803381B0 + i * 0xFA8;
    }
    if (i < count) {
        fn_8019D424(entry);
        entry[0x94] = value;
        *(short *)(entry + 0x98) = i;
        result = entry;
    } else {
        debug_printf(lbl_8020D75C);
        result = 0;
    }
    return result;
}

void fn_8019C444(void *entity)
{
    extern void fn_8019C228(void *entity);

    if (entity && (*(unsigned int *)((unsigned char *)entity + 0x8C) & 1)) {
        fn_8019C228(entity);
    }
}

void *fn_8019C478(int value, int index)
{
    extern void fn_8019D2C8(void *entity);
    struct PoolEntry {
        unsigned char pad0[0x94];
        unsigned char value94;
        unsigned char pad95[3];
        unsigned short index;
        unsigned char value9a;
        unsigned char pad9b[0x6e9];
        struct PoolEntry *next;
        struct PoolEntry *previous;
    };
    struct PoolEntry *active = *(struct PoolEntry **)(lbl_803381B0 + 0xc78);
    struct PoolEntry *entry = *(struct PoolEntry **)(lbl_803381B0 + 0xc7c);
    if (index == 0) {
        entry = *(struct PoolEntry **)(lbl_803381B0 + 4);
        fn_8019D2C8(entry);
        entry->value94 = value;
        entry->value9a = value;
        return entry;
    } else {
        if (!entry)
            return 0;
        if (index != -1) {
            while (entry) {
                if (entry->index == index)
                    break;
                entry = entry->next;
            }
            if (!entry)
                return 0;
            if (entry == *(struct PoolEntry **)(lbl_803381B0 + 0xc7c))
                *(struct PoolEntry **)(lbl_803381B0 + 0xc7c) = entry->next;
        } else {
            *(struct PoolEntry **)(lbl_803381B0 + 0xc7c) = entry->next;
        }
        if (entry->previous)
            entry->previous->next = entry->next;
        if (entry->next)
            entry->next->previous = entry->previous;
        entry->next = active;
        entry->previous = 0;
        if (active)
            active->previous = entry;
        *(struct PoolEntry **)(lbl_803381B0 + 0xc78) = entry;
        fn_8019D2C8(entry);
    }
    entry->value94 = value;
    entry->value9a = value;
    return entry;
}

void fn_8019C570(void *entity)
{
    extern void fn_800D75D4(int group);

    if (*(unsigned int *)((unsigned char *)entity + 0x790) & 0x00100000U) {
        fn_800D75D4(1);
    }
    if (*(unsigned int *)((unsigned char *)entity + 0x790) & 0x00200000U) {
        fn_800D75D4(11);
    }
}

extern void *memset_like();

void fn_8019C5C0(void *entity)
{
    extern void fn_8012A78C(int *handle);
    extern void fn_8019C570(void *entity);
    extern void fn_8018D4E4(void *object, float *position);
    extern void fn_8019C228(void *entity);
    struct EntityPoolLink {
        unsigned char pad[0x784];
        struct EntityPoolLink *next;
        struct EntityPoolLink *previous;
    };
    struct EntityPoolLink *node = entity;
    unsigned char *bytes = entity;
    short i;

    if (entity && (*(unsigned int *)(bytes + 0x8C) & 1)) {
        for (i = 0; i < 16; i++)
            fn_8012A78C((int *)(bytes + 0xB34) + i);
        {
            struct PoolState {
                unsigned char pad[0xAC8];
                unsigned int bits[8];
            };
            struct PoolState *state = (struct PoolState *)lbl_803381B0;
            state->bits[bytes[0x94] >> 5] |= 0x80000000U >> (bytes[0x94] & 31);
        }
        *(unsigned int *)(bytes + 0x790) &= ~0x08000000U;
        fn_8019C570(entity);
        fn_8018D4E4(entity, (float *)(bytes + 0x60));
        fn_8019C228(entity);
        if (*(unsigned short *)(bytes + 0x98)) {
            if (node->next)
                node->next->previous = node->previous;
            if (node->previous)
                node->previous->next = node->next;
            if (node == *(struct EntityPoolLink **)(lbl_803381B0 + 0xC78))
                *(struct EntityPoolLink **)(lbl_803381B0 + 0xC78) = node->next;
            node->previous = 0;
            node->next = *(struct EntityPoolLink **)(lbl_803381B0 + 0xC7C);
            if (*(struct EntityPoolLink **)(lbl_803381B0 + 0xC7C))
                (*(struct EntityPoolLink **)(lbl_803381B0 + 0xC7C))->previous = node;
            *(struct EntityPoolLink **)(lbl_803381B0 + 0xC7C) = node;
        }
    }
}

void *fn_8019C6E8(int value, int index)
{
    extern void fn_8019D378(void *entity);
    unsigned char *node = *(unsigned char **)(lbl_803381B0 + 0xC88);
    unsigned char *active = *(unsigned char **)(lbl_803381B0 + 0xC84);
    if (!node)
        return 0;
    if (index != -1) {
        while (node) {
            if (*(unsigned short *)(node + 0x98) == index)
                break;
            node = *(unsigned char **)(node + 0x784);
        }
        if (!node)
            return 0;
        if (node == *(unsigned char **)(lbl_803381B0 + 0xC88))
            *(unsigned char **)(lbl_803381B0 + 0xC88) = *(unsigned char **)(node + 0x784);
    } else {
        *(unsigned char **)(lbl_803381B0 + 0xC88) = *(unsigned char **)(node + 0x784);
    }
    if (*(unsigned char **)(node + 0x788))
        *(void **)(*(unsigned char **)(node + 0x788) + 0x784) = *(void **)(node + 0x784);
    if (*(unsigned char **)(node + 0x784))
        *(void **)(*(unsigned char **)(node + 0x784) + 0x788) = *(void **)(node + 0x788);
    *(unsigned char **)(node + 0x784) = active;
    *(void **)(node + 0x788) = 0;
    if (active)
        *(unsigned char **)(active + 0x788) = node;
    *(unsigned char **)(lbl_803381B0 + 0xC84) = node;
    fn_8019D378(node);
    node[0x94] = value;
    node[0x9A] = value;
    return node;
}

void fn_8019C7CC(void *entity)
{
    extern void fn_8019CD98(void *entry);
    extern void fn_8012A78C(int *handle);
    extern void fn_8019C228(void *entity);
    struct EntityPoolLink {
        unsigned char pad[0x784];
        struct EntityPoolLink *next;
        struct EntityPoolLink *previous;
    };
    struct EntityPoolLink *node = entity;
    unsigned char *bytes = entity;
    short i;

    if (entity && (*(unsigned int *)(bytes + 0x8C) & 1)) {
        if (*(void **)(bytes + 0x780))
            fn_8019CD98(*(void **)(bytes + 0x780));
        for (i = 0; i < 16; i++)
            fn_8012A78C((int *)(bytes + 0x848) + i);
        if (node->next)
            node->next->previous = node->previous;
        if (node->previous)
            node->previous->next = node->next;
        if (node == *(struct EntityPoolLink **)(lbl_803381B0 + 0xC84))
            *(struct EntityPoolLink **)(lbl_803381B0 + 0xC84) = node->next;
        node->previous = 0;
        node->next = *(struct EntityPoolLink **)(lbl_803381B0 + 0xC88);
        if (*(struct EntityPoolLink **)(lbl_803381B0 + 0xC88))
            (*(struct EntityPoolLink **)(lbl_803381B0 + 0xC88))->previous = node;
        *(struct EntityPoolLink **)(lbl_803381B0 + 0xC88) = node;
        fn_8019C228(entity);
    }
}

void *fn_8019C8AC(int value, int index)
{
    extern void fn_8019D47C(void *entity);
    unsigned char *entry = 0;
    int i;
    int count = *(short *)(lbl_803381B0 + 0x42);
    if (index == -1) {
        for (i = 0; i < count; i++) {
            entry = *(unsigned char **)(lbl_803381B0 + 0xC) + i * 0x7C8;
            if (!(*(unsigned int *)(entry + 0x8C) & 1))
                break;
        }
    } else {
        i = index;
        entry = *(unsigned char **)(lbl_803381B0 + 0xC) + i * 0x7C8;
    }
    if (i < count) {
        fn_8019D47C(entry);
        entry[0x94] = value;
        *(short *)(entry + 0x98) = i;
        return entry;
    }
    return 0;
}

extern void fn_8019C228(void *entity);

void fn_8019C964(void *entity)
{
    if (entity && (*(unsigned int *)((unsigned char *)entity + 0x8C) & 1)) {
        fn_8019C228(entity);
    }
}

void *fn_8019C998(int mode)
{
    extern void fn_8019D4E0(void *, short, int);
    extern char lbl_8020D768[];
    extern char lbl_8020D788[];
    unsigned char *state = lbl_803381B0;
    unsigned int *bits = (unsigned int *)(state + 0x4C2E0);
    unsigned char *entry;
    int i;
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
        if (!((bits[i >> 5] >> (i & 31)) & 1)) {
            entry = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            fn_8019D4E0(entry, (short)i, mode);
            return entry;
        }
    }
    if (mode == 1) {
        debug_printf(lbl_8020D768);
        return 0;
    }
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
        if ((bits[i >> 5] >> (i & 31)) & 1) {
            entry = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
            if (entry[0x24f] == 1) {
                fn_8019D4E0(entry, (short)i, mode);
                return entry;
            }
        }
    }
    debug_printf(lbl_8020D788);
    return 0;
}

void fn_8019CAC0(void *entry)
{
    unsigned char *state = lbl_803381B0;
    unsigned int *bits = (unsigned int *)(state + 0x4C2E0);
    unsigned char *current;
    unsigned int i;

    if (entry == 0)
        return;
    current = *(unsigned char **)(state + 0x10);
    for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++, current += 0x388) {
        if (current == entry) {
            *(unsigned short *)(current + 0x222) = 0;
            bits[(unsigned int)i >> 5] &= ~(1U << (i & 31));
            return;
        }
    }
}

void *fn_8019CB30(void)
{
    short i = 0;
    short count = *(short *)(lbl_803381B0 + 0x4a);
    unsigned char *entry;
    void *result;
    if (count <= 0) goto fail;
    entry = *(unsigned char **)(lbl_803381B0 + 0x14);
    if (*(unsigned int *)(entry + 0x10) & 1) {
        do {
            i++;
            if (i >= count) goto fail;
            entry = *(unsigned char **)(lbl_803381B0 + 0x14) + i * 0x74;
        } while (*(unsigned int *)(entry + 0x10) & 1);
    }
    if (i < count) {
        memset_like(entry, 0, 0x74);
        *(unsigned int *)(entry + 0x10) = 7;
        *(unsigned int *)(entry + 0x64) = 1;
        *(unsigned int *)(entry + 0x68) = 4;
        *(unsigned int *)(entry + 0x6c) = 5;
        *(unsigned int *)(entry + 0x70) = 0;
        result = entry;
    } else {
fail:
        result = 0;
    }
    return result;
}

void fn_8019CBF4(void *entry)
{
    extern void *memset_like();

    if (entry != 0) {
        memset_like(entry, 0, 0x74);
    }
}

void *fn_8019CC28(void)
{
    short i = 0;
    short count = *(short *)(lbl_803381B0 + 0x4e);
    unsigned char *entry;
    void *result;
    if (count <= 0) goto fail;
    entry = *(unsigned char **)(lbl_803381B0 + 0x18);
    if (*(unsigned int *)entry & 1) {
        do {
            i++;
            if (i >= count) goto fail;
            entry = *(unsigned char **)(lbl_803381B0 + 0x18) + i * 0x2c;
        } while (*(unsigned int *)entry & 1);
    }
    if (i < count) {
        memset_like(entry, 0, 0x2c);
        *(unsigned int *)entry = 1;
        result = entry;
    } else {
fail:
        result = 0;
    }
    return result;
}

void fn_8019CCCC(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x2c);
    }
}

void *fn_8019CD00(void)
{
    short i;
    short count = 64;
    unsigned char *entry;
    void *result;
    for (i = 0; i < count; i++) {
        entry = *(unsigned char **)(lbl_803381B0 + 0x1de4) + i * 0x2c;
        if (!(*(unsigned int *)entry & 1))
            break;
    }
    if (i < count) {
        memset_like(entry, 0, 0x2c);
        *(unsigned int *)entry = 1;
        result = entry;
    } else {
        result = 0;
    }
    return result;
}

void fn_8019CD98(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x2c);
    }
}

void *fn_8019CDCC(void)
{
    short i;
    short count = *(short *)(lbl_803381B0 + 0x52);
    unsigned char *entry;
    void *result;
    for (i = 0; i < count; i++) {
        entry = *(unsigned char **)(lbl_803381B0 + 0x1c) + i * 0x54;
        if (!(*(unsigned int *)entry & 1))
            break;
    }
    if (i < count) {
        memset_like(entry, 0, 0x54);
        *(unsigned int *)entry = 1;
        result = entry;
    } else {
        result = 0;
    }
    return result;
}

void fn_8019CE70(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x54);
    }
}

void *fn_8019CEA4(void *data)
{
    unsigned char *input = data;
    short i;
    short count = *(short *)(lbl_803381B0 + 0x56);
    unsigned char *entry;
    void *result;
    if (*(int *)input == -1) {
        for (i = 0; i < count; i++) {
            entry = *(unsigned char **)(lbl_803381B0 + 0x20) + i * 0x208;
            if (!(*(unsigned int *)(entry + 0x8c) & 1))
                break;
        }
    } else {
        i = *(short *)(input + 2);
        entry = *(unsigned char **)(lbl_803381B0 + 0x20) + i * 0x208;
    }
    if (i < count) {
        memset_like(entry, 0, 0x208);
        *(unsigned int *)(entry + 0x8c) = *(unsigned int *)(input + 4) | 1;
        *(unsigned int *)(entry + 0x200) = *(unsigned int *)(input + 8);
        *(short *)(entry + 0x98) = i;
        entry[0xcf] = input[0xf];
        ((signed char *)entry)[0x19c] = -1;
        result = entry;
    } else {
        result = 0;
    }
    return result;
}

void fn_8019CF9C(void *entry)
{
    if (entry != 0) {
        memset_like(entry, 0, 0x208);
        ((signed char *)entry)[0xCF] = -1;
    }
}

void *fn_8019CFE4(void *data)
{
    struct ThreeWords { unsigned int x, y, z; };
    struct TaskInput {
        short mode;
        short values[4];
        unsigned short flags;
        short value0c, value0e;
        unsigned int value10;
        short values14[4], values1c[4];
        struct ThreeWords vector24;
        float value30, value34;
        struct ThreeWords vector38;
        float value44, value48;
    };
    struct TaskEntry {
        unsigned char pad0[0x8c];
        unsigned int flags;
        unsigned char pad90[4];
        unsigned char kind, mode;
        unsigned char pad96[2];
        short index;
        unsigned char pad9a[0x1a];
        short valueb4;
        unsigned char padb6[0x20];
        short valuesd6[4];
        unsigned short valuede;
        short valuee0, valuee2;
        unsigned int valuee4;
        short valuese8[4], valuesf0[4];
        struct ThreeWords vectorf8;
        float value104, value108;
        struct ThreeWords vector10c;
        float value118, value11c;
    };
    struct TaskInput *input = data;
    short i;
    short count = *(short *)(lbl_803381B0 + 0x66);
    struct TaskEntry *entry;
    if (input->mode != 0) {
        i = 0;
        if (i >= count)
            goto fail;
        entry = *(struct TaskEntry **)(lbl_803381B0 + 0x30);
        if (entry->flags & 1) {
            do {
                i++;
                if (i >= count)
                    goto fail;
                entry = *(struct TaskEntry **)(lbl_803381B0 + 0x30) + i;
            } while (entry->flags & 1);
        }
    } else {
        entry = *(struct TaskEntry **)(lbl_803381B0 + 0x30);
        i = 0;
    }
    if (i < count)
        goto success;
fail:
    return 0;
success:
    memset_like(entry, 0, 0x120);
    if (input->flags & 0x80)
        entry->mode = 1;
    if (input->flags & 0x40)
        entry->mode = 2;
    entry->flags = 1;
    entry->kind = input->flags & 0x3f;
    entry->valueb4 = input->values[*(signed char *)(lbl_803381B0 + 0xf1)];
    entry->valuesd6[*(signed char *)(lbl_803381B0 + 0xf1)] = input->values[*(signed char *)(lbl_803381B0 + 0xf1)];
    entry->valuede = input->flags & 0xff3f;
    entry->valuee2 = input->value0e;
    entry->valuee4 = input->value10;
    entry->valuee0 = input->value0c;
    entry->valuese8[*(signed char *)(lbl_803381B0 + 0xf1)] = input->values14[*(signed char *)(lbl_803381B0 + 0xf1)];
    entry->valuesf0[*(signed char *)(lbl_803381B0 + 0xf1)] = input->values1c[*(signed char *)(lbl_803381B0 + 0xf1)];
    entry->vectorf8 = input->vector24;
    entry->value104 = input->value30;
    entry->value108 = input->value34;
    entry->vector10c = input->vector38;
    entry->value118 = input->value44;
    entry->value11c = input->value48;
    entry->index = i;
    return entry;
}

void fn_8019D1D4(void *entity)
{
    if (entity) {
        memset_like(entity, 0, 0x120);
    }
}

void fn_8019D208(void *entity)
{
    extern void fn_800EA618(void *, void *, int);
    struct ActorModelMotionVectors;
    extern void fn_801A8ABC(struct ActorModelMotionVectors *, float *, float *);
    struct ActorDefaults {
        unsigned char pad0[0x78];
        float scale[3];
        unsigned char pad84[4];
        unsigned char type;
        unsigned char pad89[3];
        int flags;
        unsigned char pad90[0x70];
        float value100;
        float value104;
        unsigned char pad108[0x110];
        float value218;
        unsigned char pad21c[0x58];
        unsigned char color[4];
        unsigned char pad278[0x52];
        short value2ca;
    };
    struct ActorDefaults *actor = entity;
    unsigned char *bytes = entity;
    int one = 1;
    float position[3];
    float direction[3];

    actor->type = 2;
    actor->flags = one;
    actor->scale[0] = 1.0f;
    actor->scale[1] = 1.0f;
    actor->scale[2] = 1.0f;
    actor->color[0] = 255;
    actor->color[1] = 255;
    actor->color[2] = 255;
    actor->value100 = 1.0f;
    actor->color[3] = 255;
    actor->value2ca = one;
    actor->value104 = 1.0f;
    actor->value218 = 0.3f;
    fn_800EA618(bytes + 0x250, 0, 0);

    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    direction[0] = 300.0f;
    direction[1] = 300.0f;
    direction[2] = 300.0f;
    fn_801A8ABC(entity, position, direction);
}

void fn_8019D2C8(void *entity)
{
    extern void fn_8019D208(void *entity);
    unsigned char *bytes = entity;
    void *next = *(void **)(bytes + 0x784);
    void *previous = *(void **)(bytes + 0x788);
    unsigned short index = *(unsigned short *)(bytes + 0x98);

    memset_like(entity, 0, 0x1270);
    *(void **)(bytes + 0x784) = next;
    *(void **)(bytes + 0x788) = previous;
    *(unsigned short *)(bytes + 0x98) = index;
    bytes[0x97] = 3;
    *(void **)(bytes + 0x10C) = bytes + 0xB90;
    *(int *)(bytes + 0x110) = 0x20;
    fn_8019D208(entity);
    {
    unsigned char *state = lbl_803381B0;
    *(int *)(bytes + 0x7A8) = 1;
    *(short *)(bytes + 0x7F4) = -1;
    *(short *)(bytes + 0x7F6) = -1;
    *(unsigned short *)(bytes + 0x1260) = *(unsigned short *)(state + 0x5245C);
    (*(unsigned short *)(state + 0x5245C))++;
    bytes[0x1266] = 5;
    bytes[0x1267] = 2;
    }
}

void fn_8019D378(void *entity)
{
    extern void fn_8019D208(void *entity);
    unsigned char *bytes = entity;
    void *next = *(void **)(bytes + 0x784);
    void *previous = *(void **)(bytes + 0x788);
    unsigned short index = *(unsigned short *)(bytes + 0x98);

    memset_like(entity, 0, 0xA88);
    *(void **)(bytes + 0x784) = next;
    *(void **)(bytes + 0x788) = previous;
    *(unsigned short *)(bytes + 0x98) = index;
    bytes[0x97] = 4;
    *(void **)(bytes + 0x10C) = bytes + 0x888;
    *(int *)(bytes + 0x110) = 0x10;
    fn_8019D208(entity);
}

void fn_8019D3E8(void *entity)
{
    extern void fn_8019D208(void *entity);
    unsigned char *bytes = entity;

    bytes[0x97] = 1;
    *(void **)(bytes + 0x10C) = bytes + 0xB90;
    *(int *)(bytes + 0x110) = 0x20;
    fn_8019D208(entity);
}

void fn_8019D424(void *entity)
{
    extern void fn_8019D208(void *entity);
    unsigned char *bytes = entity;

    memset_like(entity, 0, 0xFA8);
    bytes[0x97] = 2;
    *(void **)(bytes + 0x10C) = bytes + 0xB90;
    *(int *)(bytes + 0x110) = 0x20;
    fn_8019D208(entity);
}

void fn_8019D47C(void *entity)
{
    extern void fn_8019D208(void *entity);
    unsigned char *bytes = entity;

    memset_like(entity, 0, 0x7C8);
    bytes[0x97] = 5;
    *(void **)(bytes + 0x10C) = *(void **)(lbl_803381B0 + 0x9C);
    *(int *)(bytes + 0x110) = 0x200;
    fn_8019D208(entity);
    *(int *)(bytes + 0x8C) = 7;
}

void fn_8019D4E0(void *entity, int index, int kind)
{
    extern void fn_801C8398(void *);
    extern void fn_801C86F8(void *, float, float, float);
    extern void fn_800C3C08();
    struct EffectDefaults {
        unsigned char pad0[0x90];
        float v90, v94, v98;
        unsigned char pad9c[0xc];
        float va8, vac, vb0, vb4;
        float vb8, vbc, vc0, vc4;
        unsigned char padc8[3];
        unsigned char index;
        unsigned char padcc[4];
        unsigned int flags;
        unsigned char padd4[0x37];
        unsigned char v10b;
        unsigned int v10c;
        void (*callback)();
        unsigned char pad114[0x128];
        float v23c, v240, v244;
        unsigned char pad248[7];
        unsigned char kind;
        unsigned char pad250[0x114];
        float v364;
        unsigned char pad368[4];
        float v36c;
    };
    struct EffectDefaults *effect = entity;
    unsigned char *bytes = entity;
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4c2e0);
    void *matrix = bytes + 0x10;

    bits[index >> 5] |= 1U << (index & 31);
    memset_like(entity, 0, 0x388);
    fn_801C8398(matrix);
    fn_801C86F8(matrix, 0.0f, 0.0f, 0.0f);
    effect->index = index;
    effect->callback = fn_800C3C08;
    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 8)
        effect->flags |= 0x08000000;
    effect->kind = kind;
    effect->v10b = 0x10;
    effect->v98 = effect->v94 = effect->v90 = 1.0f;
    effect->v244 = effect->v240 = effect->v23c = 1.0f;
    effect->vb4 = effect->vb0 = effect->vac = effect->va8 = 255.0f;
    effect->vc4 = effect->vc0 = effect->vbc = effect->vb8 = 1.0f;
    effect->v10c = 0x100;
    effect->v364 = -32000.0f;
    effect->v36c = 32000.0f;
}

void *fn_8019D610(void *node, int count)
{
    while (count--) {
        node = *(void **)((char *)node + 0x84);
    }
    return node;
}

int fn_8019D630(void)
{
    unsigned char *state = lbl_803381B0;
    unsigned int previous = *(unsigned short *)(state + 0xC2);
    unsigned int shifted = previous >> 1;
    register unsigned int next asm("r9");
    register unsigned int high asm("r0");
    register int value;

    next = shifted;
    high = next + (previous >> 8);
    next = (unsigned char)next;
    high = (high & 255) << 8;
    next = high | next;
    value = next;
    if (value == previous)
        value = next + 0x101;
    *(unsigned short *)(state + 0xC2) = value;
    return (unsigned char)(value >> 8);
}

unsigned int fn_8019D66C(void)
{
    extern int fn_8019D630(void);

    unsigned int value = (unsigned char)fn_8019D630() << 8;
    value |= fn_8019D630();
    return (unsigned short)value;
}

float fn_8019D6A4(void)
{
    extern int fn_8019D630(void);
    int b;
    int a;
    int c;
    a = fn_8019D630();
    b = fn_8019D630();
    c = fn_8019D630();
    a = a + (b << 8) + ((c & 0x7f) << 16) + 0x3f800000;
    return *(float *)&a - 1.0f;
}

float fn_8019D704(void)
{
    extern int fn_8019D630(void);
    int b;
    int a;
    int c;
    a = fn_8019D630();
    b = fn_8019D630();
    c = fn_8019D630();
    a = a + (b << 8) + ((c & 0x7f) << 16) + 0x3f800000;
    return *(float *)&a * 2.0f - 3.0f;
}

void fn_8019D768(float *position, float *output)
{
    extern void fn_801EE2D4(float, float, float, float, float, float);
    extern void fn_801EE330(unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801EDE70(void *, int);
    extern void fn_801EE044(void *, unsigned int);
    extern void fn_801EE0E4(unsigned int);
    extern void fn_801EDFE4(float *);
    extern void fn_801EE2F8(float *);
    extern void fn_801EDCFC(float, float, float, void *, float *, float *, float *, float *, float *);
    float projection[7];
    float viewport[6];

    fn_801EE2D4(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0), 0.0f, 1.0f);
    fn_801EE330(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0));
    fn_801EDE70(lbl_803381B0 + 0x1a18, 0);
    fn_801EE044(lbl_803381B0 + 0x1a58, 0);
    fn_801EE0E4(0);
    fn_801EDFE4(projection);
    fn_801EE2F8(viewport);
    fn_801EDCFC(position[0], position[1], position[2], lbl_803381B0 + 0x1a58,
                projection, viewport, output, output + 1, output + 2);
}

void fn_8019D8A4(float *position)
{
    if (position[0] < 0.0f)
        position[0] = 0.0f;
    if (position[0] > (float)*(unsigned int *)(lbl_803381B0 + 0xAC))
        position[0] = (float)*(unsigned int *)(lbl_803381B0 + 0xAC);
    if (position[1] < 0.0f)
        position[1] = 0.0f;
    if (position[1] > (float)*(unsigned int *)(lbl_803381B0 + 0xB0))
        position[1] = (float)*(unsigned int *)(lbl_803381B0 + 0xB0);
}

void fn_8019D93C(unsigned char *entity)
{
    entity[0xb30] = entity[0x90];
    entity[0xb31] = entity[0x91];
    entity[0xb32] = entity[0x92];
    entity[0xb33] = entity[0x93];
}

void fn_8019D960(void *entity)
{
    unsigned char *bytes = entity;
    unsigned char a = bytes[0xB30];
    unsigned char b = bytes[0xB31];
    unsigned char c = bytes[0xB32];
    unsigned char d = bytes[0xB33];

    bytes[0x90] = a;
    bytes[0x91] = b;
    bytes[0x92] = c;
    bytes[0x93] = d;
}

int fn_8019D984(void)
{
    extern unsigned char *lbl_803381B0;
    unsigned int flags = *(unsigned int *)(lbl_803381B0 + 0xAA4);
    int result = 0;

    if (flags & 0x08000000U)
        result = 1;
    if (flags & 0x40000000U)
        result = 2;
    return result;
}
