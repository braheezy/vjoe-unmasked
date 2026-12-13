#include "include_asm.h"

struct MainSubVideoMode {
    unsigned int tvMode;
    unsigned short fbWidth, efbHeight, xfbHeight;
    unsigned char pad[0xf];
    unsigned char aa;
    unsigned char samples[12][2];
    unsigned char filter[7];
};

extern struct MainSubVideoMode lbl_80223360;

extern unsigned char *lbl_803381B0;

extern void *lbl_803381C4, *lbl_803381C8;

extern char lbl_80201D30[], lbl_80201D50[];

extern int fn_801CF0C4(void);

extern void debug_panic(char *, int, char *, ...);

extern void VIConfigure(void *);

extern void *GXInit(void *, unsigned int);

extern void fn_801EE2D4(float, float, float, float, float, float);

extern void fn_801EE330(unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_801EAA64(unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_801EAB84(unsigned short, unsigned short);

extern void fn_801EADA4(float);

extern void fn_801EAED4(unsigned char, void *, unsigned char, void *);

extern void fn_801EDA88(int, int);

extern void fn_801EB118(void *, int);

extern void fn_801EB0FC(int);

extern void fn_801CEE2C(void *);

extern void fn_801CECFC(void);

extern void fn_801CE00C(void);

extern void fn_801CEE98(int);

extern void GXSetCopyClear(unsigned int *, unsigned int);

void main_sub_video_init(void)
{
    struct MainSubVideoMode *mode = &lbl_80223360;
    int format;
    unsigned int color;
    {
        unsigned char *state = lbl_803381B0;
        *(int *)(state + 0xa4) = 0;
        *(int *)(state + 0xa8) = 0;
        *(int *)(state + 0xac) = (short)mode->fbWidth;
        *(int *)(state + 0xb0) = (short)mode->efbHeight;
    }
    format = fn_801CF0C4();
    if (format != 0) {
        if (format == 2)
            mode->tvMode = 8;
        else
            debug_panic(lbl_80201D30, 0xbc, lbl_80201D50);
    }
    {
        unsigned int size = (unsigned short)((mode->fbWidth + 15) & ~15) * mode->xfbHeight * 2;
        unsigned char *state = lbl_803381B0;
        *(void **)(state + 0xc4) = (void *)0x80400000;
        *(void **)(state + 0xcc) = *(void **)(state + 0xc8) = (void *)(0x80400000 + size);
    }
    VIConfigure(mode);
    lbl_803381C4 = (void *)0x80508000;
    lbl_803381C8 = GXInit((void *)0x80508000, 0x40000);
    fn_801EE2D4(0.0f, 0.0f, (float)mode->fbWidth, (float)mode->xfbHeight, 0.0f, 100000.0f);
    fn_801EE330(0, 0, mode->fbWidth, mode->xfbHeight);
    fn_801EAA64(0, 0, mode->fbWidth, mode->xfbHeight);
    {
        /* Preserve the original height-before-width configuration reads. */
        unsigned short height = *(volatile unsigned short *)&mode->xfbHeight;
        unsigned short width = *(volatile unsigned short *)&mode->fbWidth;
        fn_801EAB84(width, height);
    }
    fn_801EADA4((float)mode->xfbHeight / (float)mode->efbHeight);
    fn_801EAED4(mode->aa, mode->samples, 1, mode->filter);
    if (mode->aa)
        fn_801EDA88(2, 0);
    else
        fn_801EDA88(0, 0);
    fn_801EB118(*(void **)(lbl_803381B0 + 0xcc), 0);
    fn_801EB0FC(0);
    fn_801CEE2C(*(void **)(lbl_803381B0 + 0xc4));
    *(void **)(lbl_803381B0 + 0xcc) = *(void **)(lbl_803381B0 + 0xc8);
    fn_801CECFC();
    fn_801CE00C();
    fn_801CEE98(0);
    lbl_803381B0[0xca0] = 0;
    lbl_803381B0[0xca1] = 0;
    lbl_803381B0[0xca2] = 0;
    lbl_803381B0[0xca3] = 0;
    color = *(unsigned int *)(lbl_803381B0 + 0xca0);
    GXSetCopyClear(&color, 0xffffff);
    fn_801EB118(*(void **)(lbl_803381B0 + 0xcc), 1);
}

extern unsigned char *lbl_803381B0;

extern unsigned char lbl_80223378[];

extern unsigned int fn_801CEF84(void);

extern void fn_801EE1D0(float, float, float, float, float, float, unsigned int);

extern void fn_801EE2D4(float, float, float, float, float, float);

extern void fn_801EE330(unsigned int, unsigned int, unsigned int, unsigned int);

extern void GXInvalidateVtxCache(void);

extern void GXInvalidateTexAll(void);

extern void fn_801ED9C4(int);

extern void fn_801ED9F0(int);

void fn_800E2074(void)
{
    if (lbl_80223378[0]) {
        fn_801EE1D0(*(unsigned int *)(lbl_803381B0 + 0xa4),
                    *(unsigned int *)(lbl_803381B0 + 0xa8),
                    *(unsigned int *)(lbl_803381B0 + 0xac),
                    *(unsigned int *)(lbl_803381B0 + 0xb0),
                    0.0f, 1.0f, fn_801CEF84());
    } else {
        fn_801EE2D4(*(unsigned int *)(lbl_803381B0 + 0xa4),
                    *(unsigned int *)(lbl_803381B0 + 0xa8),
                    *(unsigned int *)(lbl_803381B0 + 0xac),
                    *(unsigned int *)(lbl_803381B0 + 0xb0),
                    0.0f, 1.0f);
    }
    fn_801EE330(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0));
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    fn_801ED9C4(1);
    fn_801ED9F0(1);
}

extern void fn_801A82D0(void);

extern void fn_800C3370(void);

extern void fn_801A430C(void);

extern void fn_801A44C0(void);

extern void fn_801A45EC(void);

extern void fn_800D32AC(void);

extern void fn_800D3580(void);

void fn_800E2230(void)
{
    fn_801A82D0();
    if (*(unsigned int *)(lbl_803381B0 + 0xa80) & 0x4000) goto first;
    fn_800C3370();
first:
    if (*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x200000) goto second;
    fn_801A430C();
    fn_801A44C0();
    fn_801A45EC();
second:
    fn_800D32AC();
    fn_800D3580();
}

void fn_800E2288(void)
{
    GXInvalidateTexAll();
}

extern unsigned char* lbl_803381B0;

extern void fn_801EA2BC(void);

extern void fn_801EDA1C(int, int, int);

extern void fn_801ED9C4(int);

extern void fn_801EB118(void *, int);

extern void fn_801CEE2C(void *);

extern void fn_801CECFC(void);

struct DisplayState { unsigned char pad[0xc4]; void *first; void *second; void *current; };

void fn_800E22A8(void) {
    struct DisplayState *state;
    fn_801EA2BC();
    fn_801EDA1C(1, 3, 1);
    fn_801ED9C4(1);
    fn_801EB118(((struct DisplayState *)lbl_803381B0)->current, 1);
    fn_801EA2BC();
    fn_801CEE2C(((struct DisplayState *)lbl_803381B0)->current);
    fn_801CECFC();
    state = (struct DisplayState *)lbl_803381B0;
    if (state->current == state->first)
        state->current = state->second;
    else
        state->current = state->first;
}

extern unsigned char* lbl_803381B0;

extern void memset_like(void*, int, int, ...);

extern float lbl_80201D88[];

extern float lbl_80201D8C[];

extern float lbl_80201D90[];

void fn_800E2328(void)
{
    unsigned char* entry = lbl_803381B0 + 0x5234c;
    int i;
    memset_like(entry, 0, 0xd8);
    {
        float x = lbl_80201D88[0];
        float y = lbl_80201D8C[0];
        float z = lbl_80201D90[0];
        for (i = 0; i < 6; i++, entry += 0x24) {
            *(float*)(entry + 0xc) = x;
            *(float*)(entry + 0x10) = y;
            *(float*)(entry + 0x14) = z;
        }
    }
}

extern void fn_800E2418(void*);

void fn_800E23A0(int mode)
{
    int offset;
    int count;
    if (mode == 0) {
        offset = 0x5234c;
        count = 2;
        do {
            fn_800E2418(lbl_803381B0 + offset);
            offset += 0x24;
        } while (--count);
    } else {
        offset = 0x52394;
        count = 4;
        do {
            fn_800E2418(lbl_803381B0 + offset);
            offset += 0x24;
        } while (--count);
    }
}

struct MainSubColorFade {
    unsigned char start[4];
    unsigned char end[4];
    unsigned char current[4];
    float position[3];
    unsigned short flags;
    unsigned short pad;
    unsigned int duration;
    unsigned int elapsed;
};

void fn_800E2418(void *arg)
{
    struct MainSubColorFade *fade = arg;
    if (fade->flags & 1) {
        if (fade->elapsed++ < fade->duration) {
            unsigned int elapsed = fade->elapsed;
            unsigned int remaining = fade->duration - elapsed;
            fade->current[0] = (fade->start[0] * remaining + fade->end[0] * elapsed) / fade->duration;
            fade->current[1] = (fade->start[1] * remaining + fade->end[1] * elapsed) / fade->duration;
            fade->current[2] = (fade->start[2] * remaining + fade->end[2] * elapsed) / fade->duration;
            fade->current[3] = (fade->start[3] * remaining + fade->end[3] * elapsed) / fade->duration;
        } else {
            if (fade->flags & 0x10)
                fade->flags = 0;
            else
                fade->flags |= 2;
        }
    }
}

extern void fn_800E259C(void *);

void fn_800E24E4(int mode)
{
    int offset = 0x5234c;
    int count = 6;
    do {
        unsigned char *entry = lbl_803381B0 + offset;
        if (*(unsigned short *)(entry + 0x18) & 1) {
            int draw = 0;
            if (mode == 0)
                draw = (*(unsigned int *)(entry + 0x18) & 0x00c00000) == 0;
            if (mode == 1 && (*(unsigned short *)(entry + 0x18) & 0x40))
                draw = 1;
            if (mode == 2 && (*(unsigned short *)(entry + 0x18) & 0x80))
                draw = 1;
            if (draw)
                fn_800E259C(entry);
        }
        offset += 0x24;
    } while (--count);
}

extern float lbl_80201DA0[];

extern float lbl_80201DA4[];

extern float lbl_80201DA8[];

extern void fn_801ED970(int, int, int, int);

extern void fn_801C8BC8(void *, float, float, float, float, float, float);

extern void fn_801EDE70(void *, int);

extern void fn_801C8398(void *);

extern void fn_801EE044(void *, unsigned int);

extern void fn_801EE0E4(unsigned int);

extern void fn_801EA9B8(int);

extern void fn_801EDA50(int);

extern void fn_801ED374(int, unsigned char, int, int, unsigned char);

extern void fn_801E9EB0(int);

extern void fn_801ED624(unsigned char);

extern void fn_801A8B38(unsigned char, int);

extern void fn_801ED44C(int, int, int, int);

extern void fn_801EB870(unsigned char);

extern void fn_801EB8B4(int, unsigned char, int, int, unsigned int, int, int);

extern void fn_801E9120(void);

extern void fn_801E8730(int, int);

extern void fn_801E9158(int, int, int, int, unsigned char);

extern void fn_801EA754(int, int, unsigned short);

struct MainSubPorts { unsigned char pad[0x8000]; union { float f; unsigned char c; } fifo; };

void fn_800E259C(void *arg)
{
    inline void POSITION(float px, float py, float pz)
    {
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.f = px;
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.f = py;
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.f = pz;
    }

    inline void COLOR(unsigned char cr, unsigned char cg, unsigned char cb, unsigned char ca)
    {
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.c = cr;
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.c = cg;
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.c = cb;
        ((volatile struct MainSubPorts *)0xcc000000)->fifo.c = ca;
    }

    float projection[16];
    float model[12];
    unsigned char *fade = arg;
    struct MainSubVideoMode *mode = &lbl_80223360;
    float width, height;
    fn_801EE2D4(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0),
                0.0f, 1.0f);
    fn_801EE330(*(unsigned int *)(lbl_803381B0 + 0xa4),
                *(unsigned int *)(lbl_803381B0 + 0xa8),
                *(unsigned int *)(lbl_803381B0 + 0xac),
                *(unsigned int *)(lbl_803381B0 + 0xb0));
    fn_801ED970(1, 4, 5, 0);
    fn_801ED9C4(1);
    fn_801C8BC8(projection, 0.0f, mode->xfbHeight, 0.0f, mode->fbWidth, 0.0f, lbl_80201DA8[0]);
    fn_801EDE70(projection, 1);
    fn_801C8398(model);
    fn_801EE044(model, 0);
    fn_801EE0E4(0);
    fn_801EA9B8(0);
    fn_801EDA1C(1, 3, 0);
    fn_801EDA50(1);
    fn_801ED374(7, 0, 0, 7, 0);
    fn_801E9EB0(0);
    fn_801ED624(1);
    fn_801A8B38(0, 4);
    fn_801ED44C(0, 255, 255, 4);
    fn_801EB870(1);
    fn_801EB8B4(4, 0, 0, 1, 1, 0, 2);
    fn_801E9120();
    fn_801E8730(9, 1);
    fn_801E8730(11, 1);
    fn_801E9158(0, 9, 1, 4, 0);
    fn_801E9158(0, 11, 1, 5, 0);
    fn_801EA754(128, 0, 4);

    POSITION(0.0f, 0.0f, *(float *)(fade + 0x14));
    COLOR(fade[8], fade[9], fade[10], fade[11]);
    width = mode->fbWidth;
    POSITION(width, 0.0f, *(float *)(fade + 0x14));
    COLOR(fade[8], fade[9], fade[10], fade[11]);
    height = mode->xfbHeight;
    POSITION(width, height, *(float *)(fade + 0x14));
    COLOR(fade[8], fade[9], fade[10], fade[11]);
    POSITION(0.0f, height, *(float *)(fade + 0x14));
    COLOR(fade[8], fade[9], fade[10], fade[11]);
}

int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth)
{
    short index;
    struct MainSubColorFade *fade;

    if (flags & 0x04000000) {
        for (index = 5; index > 1; index--) {
            fade = (struct MainSubColorFade *)(lbl_803381B0 + 0x5234c + index * 0x24);
            if (fade->flags == 0)
                break;
        }
        if (index <= 1)
            return -1;
    } else {
        index = (short)flags;
        fade = (struct MainSubColorFade *)(lbl_803381B0 + 0x5234c + index * 0x24);
    }

    fade->flags = 1;
    if (flags & 0x10000000)
        fade->flags = 0x11;
    if (flags & 0x20000000)
        fade->flags |= 0x20;
    if (flags & 0x40000000)
        fade->flags |= 0x40;
    if (flags < 0)
        fade->flags |= 0x80;

    fade->pad = 0;
    *(unsigned int *)fade->start = start;
    *(unsigned int *)fade->end = end;
    *(unsigned int *)fade->current = start;
    fade->duration = duration;
    fade->elapsed = 0;
    fade->position[2] = (float)depth;
    return index;
}

int fn_800E2A20(unsigned int index)
{
    struct MainSubColorFade *fade = (struct MainSubColorFade *)(lbl_803381B0 + 0x5234c) + index;

    if (index <= 5) {
        if (fade->flags & 2)
            return 1;
        return 0;
    }
    return 1;
}

void fn_800E2A5C(int index)
{
    struct MainSubColorFade *fade = (struct MainSubColorFade *)(lbl_803381B0 + 0x5234c + index * 0x24);
    if (index < 0 || index >= 6)
        return;
    fade->flags = 0;
}

void fn_800E2A84(void)
{
    struct MainSubColorFade *fade = (struct MainSubColorFade *)(lbl_803381B0 + 0x5234c);
    int count = 6;

    do {
        if (!(fade->flags & 0x20))
            fade->flags = 0;
        fade++;
    } while (--count);
}

extern void *fn_800E2BD4(int, int, int, int, float, float, float);

struct MainSubSpawnEntry {
    unsigned int flags;
    float x, y, z;
};

struct MainSubSpawnState {
    unsigned char pad0[0x7ba];
    unsigned short counts[7];
    unsigned char pad1[0x210];
    unsigned int completion[7][4];
    unsigned char pad2[0x244];
    union { unsigned int word; signed char bytes[4]; } mode;
    unsigned char pad3[0x11ac];
    unsigned char area[0xb8];
    struct MainSubSpawnEntry *entries;
    unsigned short spawned;
};

void fn_800E2AB4(void)
{
    struct MainSubSpawnState *base = (struct MainSubSpawnState *)lbl_803381B0;
    unsigned char *area = base->area;
    int mode = base->mode.bytes[1];
    short i;
    if ((base->mode.word & 0xffff0000) == 0x03030000)
        mode = 0;
    if (area[0x90] == 0) {
        base->spawned = 0;
        base->counts[mode] = 0;
        for (i = 0; i < 128; i++) {
            struct MainSubSpawnEntry *entries = ((struct MainSubSpawnState *)lbl_803381B0)->entries;
            struct MainSubSpawnEntry *entry = &entries[i];
            if (entry->flags & 1) {
                base->counts[mode]++;
                if (!(((struct MainSubSpawnState *)lbl_803381B0)->completion[mode][i >> 5] & (0x80000000U >> (i & 31)))) {
                    if (fn_800E2BD4(i, entry->flags >> 28, 0, 0, entry->x, entry->y, entry->z))
                        (*(unsigned short *)(lbl_803381B0 + 0x1ef8))++;
                }
            }
        }
        area[0x90]++;
    }
}

typedef struct MainSubSpawnVector { float x, y, z; } MainSubSpawnVector;

typedef struct MainSubSpawnTable { int entries[3]; } MainSubSpawnTable;

typedef struct MainSubSpawnData {
    unsigned char pad[8];
    int kind;
    short id;
    short reserved;
    unsigned int flags;
    MainSubSpawnVector position;
} MainSubSpawnData;

typedef struct MainSubSpawnBitsState {
    unsigned char pad0[0x9d8];
    unsigned int bits[7][4];
    unsigned char pad1[0x244];
    union { unsigned int word; signed char bytes[4]; } mode;
} MainSubSpawnBitsState;

extern const MainSubSpawnTable lbl_80201DB8;

extern float lbl_80201DC4[];

extern float lbl_80201DC8[];

extern void fn_8000783C(void *, void *);

extern void *fn_800C513C(int, int, void *);

extern void fn_800EA618(void *, void *, int);

void *fn_800E2BD4(int id, int arg, int kind, int mode, float x, float y, float z)
{
    int spawnMode = mode;
    MainSubSpawnVector position;
    MainSubSpawnTable table = lbl_80201DB8;
    MainSubSpawnBitsState *state = (MainSubSpawnBitsState *)lbl_803381B0;
    int index = *(const signed char *)&state->mode.bytes[1];
    unsigned char *object;
    MainSubSpawnData *data;
    if ((state->mode.word & 0xffff0000) == 0x03030000) index = 0;
    if ((state->mode.word & 0xffff0000) == 0x02000000) spawnMode = 1;
    if (state->bits[index][id >> 5] & (0x80000000u >> (id & 31)))
        return 0;
    position.x = x;
    position.y = y;
    position.z = z;
    fn_8000783C(&position, 0);
    object = fn_800C513C(table.entries[kind], 0x25, &position);
    if (object) {
        object[0xca] = spawnMode;
        *(unsigned int *)(object + 0xd0) |= 0x2000;
        fn_800EA618(object + 0x258, 0, -3);
        object[0x24c] = arg;
        *(unsigned int *)(object + 0x248) |= 0x40000;
        data = (MainSubSpawnData *)(object + 0x114);
        data->id = id;
        data->kind = kind;
        data->position = position;
        if (object[0xca] == 2) {
            float first = lbl_80201DC4[0];
            float second = lbl_80201DC8[0];
            *(float *)(object + 0x5c) = first;
            *(float *)(object + 0x70) = second;
            data->flags |= 0x40000000;
        }
    }
    return object;
}

extern void *fn_800E2BD4(int, int, int, int, float, float, float);

struct MainSubCounterState {
    unsigned char pad0[0x7ba];
    short base[7];
    short count[7];
    unsigned char pad1[0x4b6];
    union {
        unsigned int word;
        signed char bytes[4];
    } mode;
};

void *fn_800E2D54(float x, float y, float z, int arg0, int arg1, int arg2)
{
    struct MainSubCounterState *state = (struct MainSubCounterState *)lbl_803381B0;
    int index = state->mode.bytes[1];
    void *result;

    if ((state->mode.word & 0xffff0000) == 0x03030000)
        index = 0;
    if (state->base[index] + state->count[index] <= 127) {
        result = fn_800E2BD4((short)(state->base[index] + state->count[index]), arg0, arg1, arg2, x, y, z);
        state->count[index]++;
    } else {
        result = 0;
    }
    return result;
}

struct FreeRecord {
    unsigned int size;
    unsigned int remaining;
    unsigned short flags;
    unsigned short pad;
    void *address;
    struct FreeRecord *next;
    struct FreeRecord *prev;
};

void *fn_800E2DF8(int flags, int size)
{
    extern struct FreeRecord *fn_800E2F00(unsigned int);
    struct FreeRecord *block = fn_800E2F00(((unsigned int)size + 31) & ~31u);

    if (block) {
        unsigned short value = block->flags;
        value = value | flags;
        block->flags = value;
    }
    return block;
}

void fn_800E2E40(void)
{
    unsigned char *state = lbl_803381B0;
    short i;
    for (i = 0; i < *(unsigned int *)(state + 0x60) - 1; i++) {
        (*(struct FreeRecord **)(state + 0x2c))[i].flags = 0;
        (*(struct FreeRecord **)(state + 0x2c))[i].address = 0;
        (*(struct FreeRecord **)(state + 0x2c))[i].remaining = 0;
        (*(struct FreeRecord **)(state + 0x2c))[i].next = &(*(struct FreeRecord **)(state + 0x2c))[i + 1];
        (*(struct FreeRecord **)(state + 0x2c))[i + 1].prev = &(*(struct FreeRecord **)(state + 0x2c))[i];
    }
    {
        unsigned char *tail = lbl_803381B0;
        (*(struct FreeRecord **)(tail + 0x2c))[i].prev = 0;
        (*(struct FreeRecord **)(tail + 0x2c))[*(unsigned int *)(tail + 0x60) - 1].next = 0;
        *(struct FreeRecord **)(tail + 0x4e180) = 0;
        *(struct FreeRecord **)(tail + 0x4e184) = *(struct FreeRecord **)(tail + 0x2c);
    }
}

struct FreeRecord *fn_800E2F00(unsigned int size)
{
    unsigned char *state = lbl_803381B0;
    struct FreeRecord *block = *(struct FreeRecord **)(state + 0x4e184);
    struct FreeRecord *entry = *(struct FreeRecord **)(state + 0x4e180);
    if (!block)
        goto done;
    if (!entry) {
        unsigned char *lists;
        block->address = (void *)((*(unsigned int *)(state + 0x580) + 31) & ~31u);
        if (!*(struct FreeRecord **)(state + 0x4e180))
            block->remaining = (0x817f8000u - ((unsigned int)block->address + size)) & ~31u;
        lists = lbl_803381B0;
        *(struct FreeRecord **)(lists + 0x4e184) = (*(struct FreeRecord **)(lists + 0x4e184))->next;
        (*(struct FreeRecord **)(lists + 0x4e184))->prev = 0;
        if (!*(struct FreeRecord **)(lists + 0x4e180)) {
            block->prev = 0;
            block->next = 0;
        } else {
            block->prev = entry;
            block->next = entry;
        }
        *(struct FreeRecord **)(lbl_803381B0 + 0x4e180) = block;
    } else {
        unsigned char *lists;
        while (entry) {
            if (entry->remaining >= size && (int)entry->remaining > 0)
                break;
            entry = entry->next;
        }
        if (!entry)
            { block = 0; goto done; }
        if (entry->remaining < size)
            { block = 0; goto done; }
        if ((unsigned int)entry->address + entry->size > 0x817f8000u)
            { block = 0; goto done; }
        block->address = (void *)((unsigned int)entry->address + ((entry->size + 31) & ~31u));
        block->remaining = (entry->remaining - size) & ~31u;
        entry->remaining = 0;
        lists = lbl_803381B0;
        *(struct FreeRecord **)(lists + 0x4e184) = (*(struct FreeRecord **)(lists + 0x4e184))->next;
        if (*(struct FreeRecord **)(lists + 0x4e184))
            (*(struct FreeRecord **)(lists + 0x4e184))->prev = 0;
        block->prev = entry;
        block->next = entry->next;
        if (entry->next)
            entry->next->prev = block;
        entry->next = block;
    }
    block->size = size;
    block->flags |= 1;
done:
    return block;
}

struct MainSubBlock {
    int size;
    int free_size;
    unsigned short flags;
    unsigned short pad;
    unsigned int address;
    struct MainSubBlock *next;
    struct MainSubBlock *prev;
};

struct MainSubBlockLists {
    unsigned char pad[0x4e180];
    struct MainSubBlock *allocated;
    struct MainSubBlock *available;
};

void fn_800E3064(struct MainSubBlock *block)
{
    struct MainSubBlockLists *state = (struct MainSubBlockLists *)lbl_803381B0;
    struct MainSubBlock *tail = state->available;
    unsigned int zero;
    if (block->prev) {
        block->prev->free_size = (block->prev->free_size + block->size + block->free_size) & ~31u;
        block->prev->next = block->next;
    } else if (state->allocated) {
        state->allocated = state->allocated->next;
    }
    if (block->next) {
        block->next->prev = block->prev;
    }
    zero = 0;
    block->address = zero;
    block->free_size = zero;
    block->size = zero;
    block->flags = zero;
    while (tail->next) {
        tail = tail->next;
    }
    tail->next = block;
    block->prev = tail;
    block->next = 0;
}

unsigned int fn_800E3114(void)
{
    struct FreeRecord *node = *(struct FreeRecord **)(lbl_803381B0 + 0x4e180);

    if (node) {
        while (node->next) {
            node = node->next;
        }
        return ((unsigned int)node->address + node->size + 31) & ~31u;
    }
    return (*(unsigned int *)(lbl_803381B0 + 0x580) + 31) & ~31u;
}

extern unsigned char lbl_802C6020[];

extern unsigned char lbl_802C6040[];

extern unsigned char lbl_802C1340[];

extern unsigned char lbl_802C3020[];

extern void OSInitMessageQueue(void *, void *, int);

extern void OSInitThreadQueue(void *);

void fn_800E3164(void) {
    int i;
    unsigned char *buffer;
    OSInitMessageQueue(lbl_802C6020, lbl_802C6040, 4);
    buffer = lbl_802C3020;
    for (i = 0; i < 4; i++, buffer += 0x1000) {
        *(void **)(lbl_802C1340 + i * 0x338) = buffer;
        *(int *)(lbl_802C1340 + i * 0x338 + 4) = 0;
        OSInitThreadQueue(lbl_802C1340 + i * 0x338 + 0x330);
    }
}

struct MainSubThreadRecord {
    void *stack;
    int state;
    int countdown;
    void *(*entry)(void *);
    void *argument;
    unsigned int reserved;
    unsigned char thread[0x318];
    unsigned char queue[8];
};
extern struct MainSubThreadRecord *lbl_803381CC;
extern int fn_801C34A4(void *, void *(*)(void *), void *, void *, unsigned int, int, unsigned short);
extern int fn_801C392C(void *);
extern int fn_801C16E8(void *, void **, int);
extern void fn_801C3E10(void *);

void fn_800E31E4(void)
{
    void *message;
    for (lbl_803381CC = (struct MainSubThreadRecord *)lbl_802C1340;
         lbl_803381CC < (struct MainSubThreadRecord *)lbl_802C1340 + 4;
         lbl_803381CC++) {
        switch (lbl_803381CC->state) {
        case 1:
            fn_801C34A4(lbl_803381CC->thread,
                         lbl_803381CC->entry,
                         lbl_803381CC->argument,
                         lbl_803381CC->stack, 0x1000, 0x10, 1);
            lbl_803381CC->state = 2;
            fn_801C392C(lbl_803381CC->thread);
            fn_801C16E8(lbl_802C6020, &message, 1);
            break;
        case 3:
            if (--lbl_803381CC->countdown == 0) {
                lbl_803381CC->state = 2;
                fn_801C3E10(lbl_803381CC->queue);
                fn_801C16E8(lbl_802C6020, &message, 1);
            }
            break;
        }
    }
}

extern void *fn_801E857C(void);
extern void (*lbl_803381D0)(void);

void fn_800E32D0(void)
{
    fn_801E857C();
    lbl_803381D0();
}

void fn_800E32FC(int index, void (*callback)(void))
{
    extern void fn_800E32D0(void);
    struct MainSubThreadRecord *entry;
    entry = (struct MainSubThreadRecord *)lbl_802C1340 + index;
    lbl_803381D0 = callback;
    entry->entry = (void *(*)(void *))fn_800E32D0;
    entry->state = 1;
    entry->argument = 0;
}

void fn_800E3330(int frames)
{
    extern char lbl_80201DCC[];
    extern int fn_801C1620(void *, void *, int);
    extern void fn_801C3D24(void *);
    struct MainSubThreadRecord *record = lbl_803381CC;
    record->countdown = frames;
    record->state = 3;
    fn_801C1620(lbl_802C6020, lbl_80201DCC, 0);
    fn_801C3D24(lbl_803381CC->queue);
}

extern char lbl_80201DCC[];
extern int fn_801C1620(void *, void *, int);
extern void fn_801C368C(void *);

void fn_800E3380(void (*entry)(void))
{
    lbl_803381CC->entry = (void *(*)(void *))entry;
    lbl_803381CC->state = 1;
    fn_801C1620(lbl_802C6020, lbl_80201DCC, 0);
    fn_801C368C(lbl_803381CC->thread);
}

void fn_800E33D0(void)
{
    lbl_803381CC->state = 0;
    fn_801C1620(lbl_802C6020, lbl_80201DCC, 0);
    fn_801C368C(lbl_803381CC->thread);
}

extern unsigned char lbl_802C1340[];
extern char lbl_80201DD0[];
extern int func_801B7E38(const char*, ...);
extern void fn_801C3770(void*);

void fn_800E341C(int index)
{
    unsigned char* entry = lbl_802C1340 + index * 0x338;
    if (*(int*)(entry + 4) != 0) {
        func_801B7E38(lbl_80201DD0, index, *(int*)(entry + 4));
        if (*(int*)(entry + 4) != 1) {
            fn_801C3770(entry + 0x18);
        }
        *(int*)(entry + 4) = 0;
    }
}

extern float lbl_80201DE8[];

extern void fn_800E4358(void *);

extern int fn_800E36CC(unsigned char *);

struct MainSubAnimEntry {
    unsigned short length, tableIndex;
    unsigned int dataIndex;
};

struct MainSubAnimState {
    unsigned char *data;
    int elapsed;
    unsigned short frame, count, flags;
    unsigned char state, oldState;
    float speed, initialSpeed;
    unsigned int pad18;
    unsigned short *current, *table;
    short direction, pad26;
    float position, initialPosition, length, pad34, pad38;
    unsigned short index, updates;
};

int fn_800E348C(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed)
{
    struct MainSubAnimState *anim = (struct MainSubAnimState *)(entity + 0xcc);
    unsigned int *base;
    struct MainSubAnimEntry *entry;
    unsigned short *table;
    unsigned char *data;
    if ((anim->flags & 8) && !(flags & 0x18))
        fn_800E4358(entity);
    base = *(unsigned int **)(entity + 0x168);
    entry = (struct MainSubAnimEntry *)((unsigned char *)base + 4);
    entry = &entry[index];
    table = (unsigned short *)(base + entry->tableIndex);
    data = (unsigned char *)(base + entry->dataIndex);
    anim->index = index;
    anim->table = table;
    anim->length = (float)entry->length;
    if (flags & 0x40)
        anim->position = anim->length - lbl_80201DE8[0] - (float)frame;
    else
        anim->position = (float)frame;
    if (flags & 0x40)
        anim->initialPosition = anim->length - lbl_80201DE8[0] - (float)frame;
    else
        anim->initialPosition = (float)frame;
    anim->current = anim->table + (unsigned int)anim->position;
    anim->data = data;
    anim->frame = *anim->current;
    anim->count = *(unsigned short *)(data + 0xc);
    anim->direction = (flags & 0x40) ? -1 : 1;
    {
    int result;
    anim->oldState = anim->state;
    anim->flags = flags;
    anim->initialSpeed = anim->speed = (float)speed;
    anim->updates = anim->state = anim->elapsed = 0;
    result = 0;
    *(unsigned int *)(entity + 0x174) |= 0x20000;
    if (flags < 0)
        result = fn_800E36CC(entity);
    return result;
    }
}

extern float lbl_80201DF8[];

extern float lbl_80201DFC[];

extern void fn_800E3A28(void *, void *);

extern void fn_800E4050(void *);

extern void fn_800E3F34(void *, void *);

extern int fn_800E37E8(void *);

int fn_800E36CC(unsigned char *entity)
{
    unsigned char *anim = entity + 0xcc;
    int result;
    if (*(void **)anim == 0)
        return 0;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xa70) & 0x08000000))
        *(float *)(anim + 0x38) = lbl_80201DF8[0];
    fn_800E3A28(anim, *(void **)(entity + 0x84));
    if (*(unsigned short *)(anim + 0xc) & 0x10) {
        fn_800E4050(entity);
    } else if (*(unsigned short *)(anim + 0xc) & 8) {
        fn_800E3F34(anim, *(unsigned char **)(entity + 0x84) + 0x60);
    } else if (*(unsigned short *)(anim + 0xc) & 0x1000) {
        float zero = lbl_80201DFC[0];
        *(float *)(entity + 0x60) = zero;
        *(float *)(entity + 0x64) = zero;
        *(float *)(entity + 0x68) = zero;
        fn_800E3F34(anim, entity + 0x60);
    }
    ++*(unsigned short *)(anim + 0x3e);
    result = 0;
    *(unsigned int *)(entity + 0x174) &= ~0x10000;
    if (!(*(unsigned short *)(anim + 0xc) & 0x80)) {
        result = fn_800E37E8(anim);
        if (result)
            *(unsigned int *)(entity + 0x174) |= 0x10000;
        if (result == 1)
            *(unsigned int *)(entity + 0x174) &= ~0x20000;
    }
    return result;
}

extern const float lbl_80201E10[];
extern float fn_800E9F74(float, int);

int fn_800E37E8(void *arg)
{
    struct Animation {
        unsigned char pad0[8];
        unsigned short frame;
        unsigned short padA;
        unsigned short flags;
        unsigned char current, previous;
        float blend, previous_blend;
        unsigned int pad18;
        unsigned short *selected;
        unsigned short *frames;
        short direction;
        unsigned short pad26;
        float position, previous_position, length, speed, rate;
    } *p = arg;
    int result = 0;
    float scale = 1.0f;
    if (p->flags & 4)
        scale = 2.0f;
    if (p->flags & 2)
        scale = 0.5f;
    p->previous_blend = p->blend;
    if (p->blend >= 0.00000011920928955078125f)
        p->blend -= p->speed * p->rate * scale;
    if (p->blend <= 0.00000011920928955078125f)
        p->blend = lbl_80201E10[0];
    p->previous_position = p->position;
    p->position += (float)p->direction * (p->speed * p->rate * scale);
    if (p->speed == 1.0f && p->rate == 1.0f && scale == 1.0f)
        p->position = (float)(int)p->position;
    p->position = fn_800E9F74(p->position, 3);
    if (p->flags & 0x40) {
        if (p->position < lbl_80201E10[0]) {
            if (p->flags & 1) {
                p->position = p->length - 1.0f;
                result = 2;
            } else {
                p->position = lbl_80201E10[0];
                p->flags &= ~0x10;
                result = 1;
            }
        }
    } else {
        if (p->position > p->length - 1.0f) {
            if (p->flags & 1) {
                p->position = lbl_80201E10[0];
                result = 2;
            } else {
                p->position = p->length - 1.0f;
                p->flags &= ~0x10;
                result = 1;
            }
        }
    }
    p->selected = p->frames + (unsigned int)p->position;
    p->frame = *p->selected;
    p->previous = p->current;
    return result;
}

extern float lbl_80201E28[], lbl_80201E2C[], lbl_80201E30[], lbl_80201E44[];

extern int fn_800E490C(float *, void *, void *, int, int, int, int);

extern int fn_800E4A44(float *, void *, void *, int, int, int, int);

extern void fn_800E4B58(float *, float *, float *, float);

extern void fn_801C9000(float *, float *, float *, float);

void fn_800E3A28(void *arg, void *root)
{
    struct Animation {
        void *first, *second;
        short frame, end;
        unsigned short flags;
        unsigned char blend_byte, previous_byte;
        float blend, previous_blend;
        int *mirror;
        void *selected, *frames;
        short direction, pad;
        float position, previous_position, length, speed, rate;
        short pad3c, elapsed;
    } *p = arg;
    unsigned char *node = root;
    unsigned int *channels = p->first;
    float scale = lbl_80201E28[0];
    float fraction, weight;
    int index = 1;
    int saved = 1;
    int mirror;
    float vector[3];
    float quat[4];
    if (p->flags & 4) scale = lbl_80201E2C[0];
    if (p->flags & 2) scale = lbl_80201E30[0];
    fraction = p->position - (int)p->position;
    if (p->flags & 0x40) {
        float step = p->speed * p->rate * scale;
        fraction -= (float)p->direction * step;
        if (p->blend >= 1.1920928955078125e-07f)
            weight = step / (p->blend + lbl_80201E28[0]);
        else
            weight = step / fraction;
    } else {
        if (p->blend >= 1.1920928955078125e-07f)
            weight = p->speed * p->rate * scale / (p->blend + lbl_80201E28[0]);
        else
            weight = p->speed * p->rate * scale / (lbl_80201E28[0] - fraction);
    }
    if (weight > lbl_80201E28[0]) weight = lbl_80201E28[0];
    if (weight < lbl_80201E44[0]) weight = lbl_80201E44[0];
    do {
        mirror = 0;
        if ((p->flags & 0x100) && p->mirror) mirror = 1;
        if (mirror) {
            int mapped = p->mirror[index - 1];
            if (mapped < 0) mirror = 0;
            else { saved = index; index = mapped + 1; }
        }
        if (channels[0]) {
            if ((p->blend >= 1.1920928955078125e-07f || p->speed != lbl_80201E28[0] || p->rate != lbl_80201E28[0] || scale != lbl_80201E28[0]) &&
                (!(p->flags & 0x400) || p->elapsed != 0)) {
                if (fn_800E4A44(quat, p->first, p->second, (signed char)index, 0, p->frame, p->blend_byte)) {
                    if (mirror) { quat[1] = -quat[1]; quat[2] = -quat[2]; }
                    fn_801C9000((float *)(node + 0x90), quat, (float *)(node + 0x90), weight);
                }
            } else {
                if (fn_800E4A44((float *)(node + 0x90), p->first, p->second, (signed char)index, 0, p->frame, p->blend_byte)) {
                    if (mirror) { *(float *)(node + 0x94) = -*(float *)(node + 0x94); *(float *)(node + 0x98) = -*(float *)(node + 0x98); }
                }
            }
            if (*(float *)(node + 0x9c) == lbl_80201E44[0]) *(float *)(node + 0x9c) = 0.00014000000373926014f;
        }
        if (channels[1]) {
            if ((p->blend >= 1.1920928955078125e-07f || p->speed != lbl_80201E28[0] || p->rate != lbl_80201E28[0] || scale != lbl_80201E28[0]) &&
                (!(p->flags & 0x800) || node != root || p->elapsed != 0) &&
                (!(p->flags & 0x400) || p->elapsed != 0)) {
                if (fn_800E490C(vector, p->first, p->second, (signed char)index, 1, p->frame, p->blend_byte)) {
                    if (mirror) vector[0] = -vector[0];
                    fn_800E4B58((float *)(node + 0x60), vector, (float *)(node + 0x60), weight);
                }
            } else {
                if (fn_800E490C((float *)(node + 0x60), p->first, p->second, (signed char)index, 1, p->frame, p->blend_byte)) {
                    if (mirror) *(float *)(node + 0x60) = -*(float *)(node + 0x60);
                }
            }
        }
        if (channels[2]) {
            if ((p->blend >= 1.1920928955078125e-07f || p->speed != lbl_80201E28[0] || p->rate != lbl_80201E28[0] || scale != lbl_80201E28[0]) &&
                (!(p->flags & 0x400) || p->elapsed != 0)) {
                if (fn_800E490C(vector, p->first, p->second, (signed char)index, 2, p->frame, p->blend_byte))
                    fn_800E4B58((float *)(node + 0x78), vector, (float *)(node + 0x78), weight);
            } else {
                fn_800E490C((float *)(node + 0x78), p->first, p->second, (signed char)index, 2, p->frame, p->blend_byte);
            }
        }
        if (mirror) index = saved;
        node = *(unsigned char **)(node + 0x84);
        index++;
    } while (node);
}

struct MainSubVectorRequest {
    void *first;
    void *second;
    short index;
    short pad_a;
    unsigned short flags;
    unsigned char blend;
    unsigned char pad_f;
    float scale;
    unsigned int pad_14;
    void *mirror;
};

extern void fn_801C8CA8(float *, float *, float);

extern void fn_801C8C60(float *, float *, float *);

extern float lbl_80201E4C[];

extern float lbl_80201E50[];

void fn_800E3F34(void *arg, void *output)
{
    struct MainSubVectorRequest *request = arg;
    float *destination = output;
    float vector[3];
    int mirror = 0;
    if ((request->flags & 0x100) && request->mirror)
        mirror = 1;
    if (request->scale >= lbl_80201E4C[0]) {
        if (fn_800E490C(vector, request->first, request->second, 0, 1, request->index, request->blend)) {
            if (mirror)
                vector[0] = -vector[0];
            fn_801C8CA8(vector, vector, lbl_80201E50[0] - lbl_80201E50[0] / (request->scale + lbl_80201E50[0]));
            fn_801C8C60(destination, vector, destination);
        }
    } else {
        fn_800E490C(vector, request->first, request->second, 0, 1, request->index, request->blend);
        if (mirror)
            vector[0] = -vector[0];
        fn_801C8C60(destination, vector, destination);
    }
}

extern float lbl_80201E60[];

extern float lbl_80201E64[];

extern int fn_800E490C(float *, void *, void *, int, int, int, int);

extern void fn_800E4B58(float *, float *, float *, float);

extern void fn_801C8C84(float *, float *, float *);

void fn_800E4050(void *object)
{
    float earlier[3], later[3], previous[3], current[3];
    unsigned char *entity = object;
    unsigned char *anim = entity + 0xcc;
    float t = *(float *)(anim + 0x28) - (int)*(float *)(anim + 0x28);
    float u;
    int frame, preceding, before, sample, blend, mirror;
    if (t > lbl_80201E60[0]) t = lbl_80201E60[0];
    if (t < lbl_80201E64[0]) t = lbl_80201E64[0];
    u = *(float *)(anim + 0x2c) - (int)*(float *)(anim + 0x2c);
    if (u > lbl_80201E60[0]) u = lbl_80201E60[0];
    if (u < lbl_80201E64[0]) u = lbl_80201E64[0];
    frame = *(short *)(anim + 8);
    preceding = frame - *(short *)(anim + 0x24);
    if (u < t) {
        before = preceding;
        sample = frame;
    } else {
        before = frame - *(short *)(anim + 0x24) * 2;
        sample = preceding;
    }
    blend = anim[0xe];
    if (*(unsigned short *)(anim + 0xc) & 0x40) {
        if (before >= *(short *)(anim + 0xa)) before = -1;
        if (preceding >= *(short *)(anim + 0xa)) preceding = -1;
    }
    mirror = 0;
    if ((*(unsigned short *)(anim + 0xc) & 0x100) && *(int *)(anim + 0x18)) mirror = 1;
    if (fn_800E490C(current, *(void **)anim, *(void **)(anim + 4), 0, 1, sample, blend)) {
        if (mirror) current[0] = -current[0];
    } else {
        current[0] = lbl_80201E64[0];
        current[1] = lbl_80201E64[0];
        current[2] = lbl_80201E64[0];
    }
    if (before >= 0 && fn_800E490C(previous, *(void **)anim, *(void **)(anim + 4), 0, 1, before, blend)) {
        if (mirror) previous[0] = -previous[0];
    } else {
        previous[0] = lbl_80201E64[0];
        previous[1] = lbl_80201E64[0];
        previous[2] = lbl_80201E64[0];
    }
    fn_800E4B58(previous, current, earlier, u);
    if (fn_800E490C(current, *(void **)anim, *(void **)(anim + 4), 0, 1, frame, blend)) {
        if (mirror) current[0] = -current[0];
    } else {
        current[0] = lbl_80201E64[0];
        current[1] = lbl_80201E64[0];
        current[2] = lbl_80201E64[0];
    }
    if (preceding >= 0 && fn_800E490C(previous, *(void **)anim, *(void **)(anim + 4), 0, 1, preceding, blend)) {
        if (mirror) previous[0] = -previous[0];
    } else {
        previous[0] = lbl_80201E64[0];
        previous[1] = lbl_80201E64[0];
        previous[2] = lbl_80201E64[0];
    }
    fn_800E4B58(previous, current, later, t);
    fn_801C8C84(later, earlier, (float *)(entity + 0x268));
}

void fn_800E4358(void *object)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern void fn_801C8398(void *);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern float lbl_80201E68[];
    float zero = lbl_80201E68[0];
    float matrix[12];
    Vector vector, rotation;
    unsigned char *p = object;
    unsigned char *pending;
    vector.x = zero;
    vector.y = *(float *)(p + 0x70);
    vector.z = zero;
    fn_801C8398(matrix);
    rotation = vector;
    fn_800F89C4(matrix, &rotation);
    pending = *(unsigned char **)(p + 0x84);
    vector.x = *(float *)(pending + 0x60);
    vector.y = zero;
    vector.z = *(float *)(pending + 0x68);
    fn_801C8A50(matrix, (float *)&vector, (float *)&vector);
    *(float *)(p + 0x60) += vector.x;
    *(float *)(p + 0x68) += vector.z;
    *(float *)(*(unsigned char **)(p + 0x84) + 0x60) = zero;
    *(float *)(*(unsigned char **)(p + 0x84) + 0x68) = zero;
}

int fn_800E442C(float *out, void *source, int index, int type, int frame)
{
    unsigned char *anim = source;
    int *table = 0;
    unsigned char *data = 0;
    int offset;
    int value;
    int format;
    float *dst;
    short *s;
    unsigned short *u;
    int *i;
    if (index >= anim[14])
        goto fail;
    switch (type) {
    case 0:
        offset = *(int *)(anim + 0);
        if (offset == 0)
            goto fail;
        table = (int *)(anim + offset);
        data = (unsigned char *)table + (anim[14] + 1) * 4;
        break;
    case 1:
        offset = *(int *)(anim + 4);
        if (offset == 0)
            goto fail;
        table = (int *)(anim + offset);
        data = (unsigned char *)table + (anim[14] + 1) * 4;
        break;
    case 2:
        offset = *(int *)(anim + 8);
        if (offset == 0)
            goto fail;
        table = (int *)(anim + offset);
        data = (unsigned char *)table + (anim[14] + 1) * 4;
        break;
    }
    format = anim[15];
    value = table[index];
    if (value == -1)
        goto fail;
    switch (type) {
    case 0:
        switch (format) {
        case 3:
            s = (short *)(data + (value & 0xfffff) * 6);
        s += frame * 3;
            out[0] = *s++;
            out[1] = *s++;
            out[2] = *s++;
            out[0] *= 0.0000958738f;
            out[1] *= 0.0000958738f;
            out[2] *= 0.0000958738f;
            while (out[0] >= 3.1415927f) out[0] -= 6.2831855f;
            while (out[0] <= -3.1415927f) out[0] += 6.2831855f;
            while (out[1] >= 3.1415927f) out[1] -= 6.2831855f;
            while (out[1] <= -3.1415927f) out[1] += 6.2831855f;
            while (out[2] >= 3.1415927f) out[2] -= 6.2831855f;
            while (out[2] <= -3.1415927f) out[2] += 6.2831855f;
            break;
        case 4:
            dst = out;
            s = (short *)(data + (value & 0xfffff) * 8);
            s += frame * 4;
            *dst++ = *s++ / 32700.0f;
            *dst++ = *s++ / 32700.0f;
            *dst++ = *s++ / 32700.0f;
            u = (unsigned short *)s;
            *dst++ = *u++ / 65500.0f;
            break;
        default:
            goto fail;
        }
        break;
    case 1:
        i = (int *)(data + (value & 0xfffff) * 12);
        i += frame * 3;
        out[0] = *i++;
        out[1] = *i++;
        out[2] = *i++;
        out[0] *= 0.0625f;
        out[1] *= 0.0625f;
        out[2] *= 0.0625f;
        break;
    case 2:
        s = (short *)(data + (value & 0xfffff) * 6);
        s += frame * 3;
        out[0] = *s++;
        out[1] = *s++;
        out[2] = *s++;
        out[0] *= 0.00024414063f;
        out[1] *= 0.00024414063f;
        out[2] *= 0.00024414063f;
        break;
    }
    goto success;
fail:
    return 0;
success:
    return 1;
}

int fn_800E490C(float *out, void *first, void *second, int index, int type, int frame, int blend)
{
    typedef struct Vector { float x, y, z; } Vector;
    extern int fn_800E442C(float *, void *, int, int, int);
    extern float lbl_80201EA0[];
    extern float lbl_80201EA4[];
    Vector a, b;
    float weight;
    if (!fn_800E442C((float *)&a, first, index, type, frame))
        return 0;
    weight = (float)(255 - blend) / lbl_80201EA0[0];
    if (blend && second) {
        float other_weight;
        if (!fn_800E442C((float *)&b, second, index, type, frame))
            return 0;
        other_weight = lbl_80201EA4[0] - weight;
        out[0] = weight * a.x + other_weight * b.x;
        out[1] = weight * a.y + other_weight * b.y;
        out[2] = weight * a.z + other_weight * b.z;
    } else {
        *(Vector *)out = a;
    }
    return 1;
}

extern float lbl_80201EB0[];

extern float lbl_80201EB4[];

extern int fn_800E442C(float *, void *, int, int, int);

extern void fn_801C9000(float *, float *, float *, float);

int fn_800E4A44(float *out, void *first, void *second, int index, int type, int frame, int blend)
{
    float a[4];
    float b[4];
    float weight;
    if (!fn_800E442C(a, first, index, type, frame))
        return 0;
    weight = (float)(255 - blend) / lbl_80201EB0[0];
    if (blend && second) {
        if (!fn_800E442C(b, second, index, type, frame))
            return 0;
        fn_801C9000(a, b, out, lbl_80201EB4[0] - weight);
    } else {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        out[3] = a[3];
    }
    return 1;
}

extern float fn_800E4BC4(const float *a, const float *b, float t);

void fn_800E4B58(float *a, float *b, float *out, float t) {
    out[0] = fn_800E4BC4(&a[0], &b[0], t);
    out[1] = fn_800E4BC4(&a[1], &b[1], t);
    out[2] = fn_800E4BC4(&a[2], &b[2], t);
}

float fn_800E4BC4(const float *a, const float *b, float t)
{
    return *a * (1.0f - t) + *b * t;
}

extern unsigned int lbl_803381B4;

extern void fn_800E2074(void);

extern void fn_800F8D7C(void);

extern void fn_800E4E14(void);

extern void fn_800E4C88(void);

extern void fn_800E1B1C(void);

extern int fn_8000B650(void);

extern int fn_800E5070(void);

extern void fn_801CE00C(void);

extern unsigned int fn_801CEF14(void);

int fn_800E4BE4(void)
{
    while (fn_800E5070()) {
        fn_800E2074();
        fn_800F8D7C();
        fn_800E4E14();
        fn_800E4C88();
        fn_800E1B1C();
        if (!fn_8000B650())
            return 0;
        {
            unsigned int *flags = &lbl_803381B4;
            unsigned int previous;
            while ((previous = *(unsigned int *)(lbl_803381B0 + 0xd0),
                    fn_801CEF14()) < ((*flags & 0x1000) ? previous + 1 : previous + 2))
                fn_801CE00C();
        }
        *(unsigned int *)(lbl_803381B0 + 0xd0) = fn_801CEF14();
    }
    return 1;
}

void fn_800E4C88(void)
{
    extern int fn_800E5104(int);
    struct DisplayState *state;

    if (fn_800E5104((int)((struct DisplayState *)lbl_803381B0)->current) == 0) {
        fn_801CEE2C(((struct DisplayState *)lbl_803381B0)->current);
        fn_801CECFC();
        state = (struct DisplayState *)lbl_803381B0;
        if (state->current == state->first)
            state->current = state->second;
        else
            state->current = state->first;
    }
}

void fn_800E4CEC(int movie)
{
    extern void fn_800E4D6C(void *, void *, void *);
    extern void fn_800E4FFC(int);

    fn_800E4D6C(&lbl_80223360, *(void **)(lbl_803381B0 + 0x580),
                (void *)0x817F8000);
    fn_800E4FFC(movie);
}

void fn_800E4D38(void)
{
    extern unsigned char *lbl_80337674;
    extern void fn_800E7838(void);

    memset_like(lbl_80337674, 0, 0x24);
    fn_800E7838();
}

void fn_800E4D6C(void *config, void *start, void *end)
{
    extern unsigned char *lbl_80337674;
    extern int lbl_803381D8;
    extern float lbl_80201F28[];
    extern float lbl_80201F2C[];
    extern void fn_800E8CF0(void *, void *);
    int mode;

    memset_like(lbl_80337674, 0, 0x24);
    mode = *(int *)config;
    lbl_803381D8 = 0;
    if (mode != 4)
        *(float *)(lbl_80337674 + 8) = lbl_80201F28[0];
    else
        *(float *)(lbl_80337674 + 8) = lbl_80201F2C[0];
    {
        unsigned short *state = (unsigned short *)lbl_80337674;
        state[0] = *(unsigned short *)((unsigned char *)config + 4);
        state[1] = *(unsigned short *)((unsigned char *)config + 8);
    }
    if (start && end)
        fn_800E8CF0(start, end);
}

void fn_800E4E14(void)
{
  struct MovieSlot
  {
    unsigned int flags;
    unsigned char state;
    unsigned char index;
    unsigned short scale;
    void *movie;
    unsigned short x;
    unsigned short y;
    unsigned int audio;
    void *callback;
  };
  struct MovieDefinition
  {
    void *name;
    unsigned int size;
    unsigned short count;
    unsigned short x;
    unsigned short y;
    unsigned short pad;
    unsigned int flags;
  };
  extern unsigned char *lbl_80337674;
  extern struct MovieDefinition lbl_802233D8[];
  extern unsigned char lbl_8026E940[];
  extern void *fn_800E7858(void *, unsigned int *);
  extern void fn_800E79CC(void *);
  extern unsigned int fn_800E856C(void *);
  extern void movie_audio_callback(unsigned int *);
  extern void fn_800E8354(void *);
  extern unsigned int fn_800E8578(void *);
  extern void fn_800E5E2C(int);
  extern void fn_800E78F8(void *);
  struct MovieSlot *slot = (struct MovieSlot *) (lbl_80337674 + 12);
  unsigned int options[2];
  struct MovieDefinition *definitions = lbl_802233D8;
  unsigned char *input = lbl_8026E940;
  struct MovieDefinition *def;
  unsigned int *options_ptr = options;
  /* The adjacent flag word is lbl_803381B4 (fixed .sbss layout).
     Using the state anchor here preserves the two flag-pointer lifetimes. */
  unsigned int *flags = (unsigned int *)((unsigned char *)&lbl_803381B0 + 4);
  int count;
  for (count = 0; count < 1; count++, slot++)
  {
    if (slot->flags & 1)
    {
      switch (slot->state)
      {
        case 0:
        {
          def = (struct MovieDefinition *) ((((unsigned int) slot->index) * 20) + ((unsigned int) definitions));
          slot->x = def->x;
          slot->y = def->y;
          slot->scale = 0x100;
          options[0] = def->size;
          options_ptr[1] = def->count;
          slot->movie = fn_800E7858(def->name, options_ptr);
          if (def->flags & 1)
          {
            *flags |= 0x1000;
          }
          else
          {
            *flags &= ~0x1000;
          }
          slot->state = 1;
          *((unsigned int *) (lbl_803381B0 + 0xa70)) &= ~0x800000;
        }

        case 1:
          fn_800E79CC(slot->movie);
          if (fn_800E856C(slot->movie))
        {
          movie_audio_callback((unsigned int *) slot);
          slot->state = 2;
        }
          break;

        case 2:
        {
          unsigned int *flags;
          def = (struct MovieDefinition *) ((((int) slot->index) * 20) + ((int) definitions));
          fn_800E79CC(slot->movie);
          if (def->flags & 2)
          {
            flags = &lbl_803381B4;
            if (lbl_803381B4 & 0x08000000)
            {
              fn_800E8354(slot->movie);
            }
          }
          else {
            flags = &lbl_803381B4;
            if ((lbl_803381B4 & 0x08000000) || ((*((unsigned int *) (input + 0x18))) & 0x1010))
          {
            fn_800E8354(slot->movie);
            if ((*((unsigned int *) (input + 0x18))) & 0x1010)
            {
              *((unsigned int *) (lbl_803381B0 + 0xa70)) |= 0x800000;
            }
          }
          }
          {
            if (fn_800E8578(slot->movie) || ((*flags) & 0x08000000))
            {
              fn_800E5E2C((int) slot);
              fn_800E78F8(slot->movie);
              slot->flags &= ~1;
            }
          }
          break;
        }

      }

    }
  }
}

extern unsigned char *lbl_80337674;

extern void memset_like(void *, int, int, ...);

void fn_800E4FFC(int arg0) {
    unsigned char *p = lbl_80337674 + 12;
    int i = 0;
    do {
        if (!(*(unsigned int *)p & 1)) {
            memset_like(p, 0, 24);
            p[5] = arg0;
            *(unsigned int *)p |= 1;
            break;
        }
        p += 24;
    } while (++i <= 0);
}

int fn_800E5070(void)
{
    unsigned int *entry = (unsigned int *)(lbl_80337674 + 12);
    int i;
    for (i = 0; i < 1; i++, entry += 6)
        if (*entry & 1) return 1;
    return 0;
}

extern void fn_800E8584(void *, void *);

void fn_800E50A4(int value)
{
    if (value < 0) value = 30;
    {
        unsigned int *entry = (unsigned int *)(lbl_80337674 + 12);
        int i;
        for (i = 1; i != 0; i--, entry += 6)
            if (*entry & 1) fn_800E8584((void *)entry[2], (void *)value);
    }
}

extern unsigned int lbl_803381B4;

extern int fn_800E58E8(void *, int);

extern int fn_800E518C(void *, int);

int fn_800E5104(int arg)
{
    int result = 0;
    unsigned char *p = lbl_80337674 + 12;
    int count = 1;
    do {
        if (*(unsigned int *)p & 1) {
            if (lbl_803381B4 & 0x1000) {
                if (fn_800E58E8(p, arg) == 0) result++;
            } else {
                if (fn_800E518C(p, arg) == 0) result++;
            }
        }
        p += 24;
    } while (--count);
    return result;
}

int fn_800E518C(void *arg, int destination)
{
    extern void *fn_800E8398(void *);
    extern unsigned int fn_800E841C(void *);
    extern unsigned int fn_800E8424(void *);
    extern void func_801BEF2C(void *, unsigned int);
    extern unsigned char *lbl_80337674;
    extern const float lbl_80201F40[];
    /* The scale is at lbl_802C6058, accessed through the base plus 8. */
    extern float lbl_802C6050[];

    struct Entry {
        unsigned int flags;
        unsigned short reserved, gain;
        void *movie;
        short left, top;
    };
    struct Entry *entry = arg;
    void *movie = entry->movie;
    unsigned char *u, *y, *v, *first_y, *frame;
    unsigned int half_stride;
    register unsigned int row_words asm("r19");
    register unsigned int height asm("r23");
    unsigned int width;
    unsigned int stride;
    int half_width;
    register int pair_count asm("r16");
    int left, top, row_pairs;
    register int scaled_height asm("r18");
    register unsigned int source_rows asm("r21"), output_rows asm("r17");
    int duplicate;
    unsigned int chroma_size;
    int gain;
    register int count asm("r11");
    unsigned int pixels;
    register unsigned int plane_size asm("r7");
    unsigned int *dst, *out, *end;
    unsigned int p0, p1, p2, p3;

    if (!movie)
        return 0;
    frame = fn_800E8398(movie);
    if (!frame)
        return 0;

    width = fn_800E841C(movie);
    height = fn_800E8424(movie);
    stride = *(unsigned short *)lbl_80337674;
    half_stride = stride >> 1;
    left = entry->left;
    top = entry->top;
    if (left < 0)
        left = (stride - width) >> 1;
    if (top < 0) {
        top = (int)(((float)(int)*(unsigned short *)(lbl_80337674 + 2) -
                     (float)height * lbl_802C6050[2]) *
                    lbl_80201F40[0]);
    }

    dst = (unsigned int *)((unsigned int)destination + (unsigned int)left * 2);
    chroma_size = width >> 1;
    half_width = chroma_size;
    scaled_height = (int)((float)height * lbl_802C6050[2]);
    top *= stride;
    top += (unsigned int)top;
    dst = (unsigned int *)((unsigned int)dst + top);

    /* The luma plane is followed by two quarter-size chroma planes. */
    pixels = width * height;
    u = frame + pixels;
    y = frame;
    chroma_size *= height >> 1;
    v = u + chroma_size;
    row_pairs = height >> 1;
    gain = entry->gain;

    /* End the vertical offset's use of r8 before testing the row count. */
    asm("" : "+r"(scaled_height) : : "r8");
    if (row_pairs > 0) {
        row_words = half_stride;
        pair_count = half_width;
        plane_size = pixels;
        count = row_pairs;
        /* Keep the plane size and left offset live through the guard. */
        asm volatile("" : "+r"(count) : "r"(plane_size), "r"(left) : "r26", "r25", "r24", "r10");
        row_pairs = count;
        source_rows = output_rows = 0;

        do {
            {
                /* Advance two source lines. Keep the stride and width calculations
                 * inside the loop as in the original converter. */
                unsigned int source_step, output_step;
                asm volatile("add %0,%5,%5\n\t"
                             "add %1,%6,%6"
                             : "=&r"(source_step), "=&r"(output_step), "+r"(pair_count), "+r"(width),
                               "+r"(row_words)
                             : "r"(height), "r"(scaled_height));
                source_rows += source_step;
                output_rows += output_step;
            }
            if (source_rows < output_rows) {
                source_rows += height;
                duplicate = 1;
            } else
                duplicate = 0;

            first_y = y;
            y += width;
            out = dst;
            end = out + pair_count;

            while (out < end) {
/* Pack Y0, Cb, Y1, Cr. The original clamps Cb when Cr is below 16. */
#define LUMA(sample) (((((sample) - 16) * gain) >> 8) + 16)
#define PACK_PAIR(result, row, i)                                                                      \
    {                                                                                                  \
        int even, cb, odd, cr;                                                                         \
        even = LUMA((row)[2 * (i)]);                                                                   \
        if (even < 16)                                                                                 \
            even = 16;                                                                                 \
        cb = (((u[i] - 128) * gain) >> 8) + 128;                                                       \
        if (cb < 16)                                                                                   \
            cb = 16;                                                                                   \
        odd = LUMA((row)[2 * (i) + 1]);                                                                \
        if (odd < 16)                                                                                  \
            odd = 16;                                                                                  \
        cr = (((v[i] - 128) * gain) >> 8) + 128;                                                       \
        if (cr < 16)                                                                                   \
            cb = 16;                                                                                   \
        (result) = ((unsigned int)even << 24) | ((unsigned int)cb << 16) | ((unsigned int)odd << 8) |  \
                   (unsigned int)cr;                                                                   \
    }
                PACK_PAIR(p0, first_y, 0);
                PACK_PAIR(p1, first_y, 1);
                PACK_PAIR(p2, first_y, 2);
                PACK_PAIR(p3, first_y, 3);
                out[0] = p0;
                out[1] = p1;
                out[2] = p2;
                out[3] = p3;

                PACK_PAIR(p0, y, 0);
                PACK_PAIR(p1, y, 1);
                PACK_PAIR(p2, y, 2);
                PACK_PAIR(p3, y, 3);
#undef PACK_PAIR
#undef LUMA
                out[row_words + 0] = p0;
                out[row_words + 1] = p1;
                out[row_words + 2] = p2;
                out[row_words + 3] = p3;
                if (duplicate) {
                    out[row_words * 2 + 0] = p0;
                    out[row_words * 2 + 1] = p1;
                    out[row_words * 2 + 2] = p2;
                    out[row_words * 2 + 3] = p3;
                }
                out += 4;
                u += 4;
                v += 4;
                first_y += 8;
                y += 8;
            }

            if (duplicate) {
                func_801BEF2C(dst, width * 2);
                func_801BEF2C(dst + row_words, width * 2);
                func_801BEF2C(dst + row_words * 2, width * 2);
                dst += row_words * 3;
            } else {
                func_801BEF2C(dst, width * 2);
                func_801BEF2C(dst + row_words, width * 2);
                dst += row_words * 2;
            }
        } while (--row_pairs > 0);
    }
    return 1;
}

int fn_800E58E8(void *arg, int address)
{
    extern void *fn_800E8398(void *);
    extern unsigned int fn_800E841C(void *);
    extern unsigned int fn_800E8424(void *);
    extern void func_801BEF2C(void *, unsigned int);
    extern unsigned char *lbl_80337674;
    extern float lbl_802C6050[];
    extern float lbl_80201F58[];

    struct Entry {
        unsigned int flags;
        unsigned short reserved, gain;
        void *movie;
        short left, top;
    };
    register unsigned int height asm("r16");
    unsigned int destination = address;
    int row_pairs;
    struct Entry *entry = arg;
    register unsigned char *y asm("r22"), *u asm("r21"), *v asm("r19");
    register unsigned width asm("r14");
    unsigned int stride;
    register unsigned int chroma_size asm("r0");
    register unsigned int flush_bytes asm("r18");
    register unsigned int line_bytes asm("r17");
    /* These row parameters spill across the cache flushes in the original. */
    struct {
        long row_words;
        volatile int scaled;
        unsigned half_width;
        volatile int remaining;
        unsigned double_stride;
        volatile unsigned progress;
    } state;
    register unsigned int input_progress asm("r15");
    register unsigned int output_progress asm("r0");
    int rows, offset;
    register unsigned int double_stride asm("r6"), zero asm("r8");
    register int scaled_height asm("r10");

    if (!entry->movie)
        return 0;
    y = fn_800E8398(entry->movie);
    if (!y)
        return 0;

    width = fn_800E841C(entry->movie);
    height = fn_800E8424(entry->movie);
    stride = *(unsigned short *)lbl_80337674;
    state.row_words = stride >> 1;
    offset = entry->left;
    if (offset < 0)
        offset = (stride - width) >> 1;
    destination += offset * 2;
    offset = entry->top;
    if (offset < 0)
        offset = (int)(((float)(int)*(unsigned short *)(lbl_80337674 + 2) -
                        (float)height * lbl_802C6050[2]) *
                       lbl_80201F58[0]);
    destination += offset * stride * 2;

    /* Y is followed by the quarter-size Cb and Cr planes. */
    chroma_size = width >> 1;
    row_pairs = height >> 1;
    state.half_width = chroma_size;
    {
        register unsigned int pixels asm("r8") = width * height;
        u = y + pixels;
    }
    chroma_size *= row_pairs;
    v = u + chroma_size;
    scaled_height = (int)((float)height * lbl_802C6050[2]);
    state.scaled = scaled_height;

    rows = row_pairs;
    if (rows > 0) {
        double_stride = stride * 4;
        state.double_stride = double_stride;
        zero = 0;
        state.progress = zero;
        input_progress = 0;
        do {
            int repeat;
            register int duplicate asm("r8");
            register unsigned char *first_y asm("r26");
            unsigned int *out, *end, *second, *third;

            /* Keep the row steps inside the loop. Duplicate the second line
             * when the scaled output has advanced past the input. */
            {
                unsigned int step;
                asm volatile("add %0,%2,%2" : "=r"(step), "+r"(width) : "r"(height));
                input_progress += step;
            }
            scaled_height = state.scaled;
            {
                register unsigned step asm("r9");
                output_progress = state.progress;
                asm("add %0,%1,%1" : "=r"(step) : "r"(scaled_height));
                output_progress += step;
            }
            state.progress = output_progress;
            asm volatile("" : "+r"(output_progress) : : "memory");
            if (input_progress < output_progress) {
                input_progress += height;
                duplicate = 1;
            } else
                duplicate = 0;
            repeat = duplicate;

            first_y = y;
            {
                register unsigned int pairs asm("r8");
                register unsigned int row_words asm("r9"), two_lines asm("r10");
                register int next asm("r11");
                row_words = state.row_words;
                pairs = state.half_width;
                next = rows - 1;
                two_lines = state.double_stride;
                {
                    register unsigned row_size asm("r0") = pairs * 4;
                    end = (unsigned int *)(destination + row_size);
                }
                asm("" : "+r"(first_y) : "r"(row_words));
                line_bytes = row_words * 4;
                state.remaining = next;

                /* Advance to the second Y row and set up the output and flush size. */
                asm("add %0,%0,%3\n\t"
                    "mr %1,%4\n\t"
                    "slwi %2,%3,1"
                    : "+&r"(y), "=&r"(out), "=&r"(flush_bytes)
                    : "r"(width), "r"(destination));

                second = (unsigned int *)(destination + line_bytes);
                third = (unsigned int *)(destination + two_lines);
            }

            /* Pack eight pixels from each row, sharing chroma across both rows. */
            do {
                unsigned int a, b, c, d;
                unsigned int rowlow0, rowlow1, rowlow2, rowlow3;
                unsigned int low0, low1, low2, low3;
                unsigned int uv0, uv1, uv2, uv3;
                a = first_y[0];
                a <<= 24;
                b = first_y[2];
                b <<= 24;
                c = first_y[4];
                c <<= 24;
                d = first_y[6];
                d <<= 24;
                low0 = first_y[1];
                low0 <<= 8;
                low1 = first_y[3];
                low1 <<= 8;
                low2 = first_y[5];
                low2 <<= 8;
                low3 = first_y[7];
                low3 <<= 8;
                uv0 = u[0];
                uv0 <<= 16;
                uv1 = u[1];
                uv1 <<= 16;
                uv2 = u[2];
                uv2 <<= 16;
                uv3 = u[3];
                uv3 <<= 16;
                uv0 |= v[0];
                uv1 |= v[1];
                uv2 |= v[2];
                uv3 |= v[3];
                a |= low0;
                b |= low1;
                c |= low2;
                d |= low3;
                a |= uv0;
                b |= uv1;
                c |= uv2;
                d |= uv3;
                out[0] = a;
                out[1] = b;
                out[2] = c;
                out[3] = d;

                a = y[0];
                a <<= 24;
                b = y[2];
                b <<= 24;
                c = y[4];
                c <<= 24;
                d = y[6];
                d <<= 24;
                rowlow0 = y[1];
                rowlow0 <<= 8;
                rowlow1 = y[3];
                rowlow1 <<= 8;
                rowlow2 = y[5];
                rowlow2 <<= 8;
                rowlow3 = y[7];
                rowlow3 <<= 8;
                a |= rowlow0;
                b |= rowlow1;
                c |= rowlow2;
                d |= rowlow3;
                a |= uv0;
                b |= uv1;
                c |= uv2;
                d |= uv3;
                second[0] = a;
                second[1] = b;
                second[2] = c;
                second[3] = d;
                if (repeat) {
                    third[0] = a;
                    third[1] = b;
                    third[2] = c;
                    third[3] = d;
                }

                out += 4;
                third += 4;
                second += 4;
                u += 4;
                v += 4;
                first_y += 8;
                y += 8;
            } while (out < end);

            if (repeat) {
                func_801BEF2C((void *)destination, flush_bytes);
                func_801BEF2C((void *)(destination + line_bytes), flush_bytes);
                {
                    register unsigned int third_offset asm("r0") = state.double_stride;
                    func_801BEF2C((void *)(destination + third_offset), flush_bytes);
                }
                {
                    register unsigned int row_words asm("r8") = state.row_words;
                    register unsigned int advance asm("r0") = row_words * 12;
                    destination += advance;
                }
            } else {
                func_801BEF2C((void *)destination, flush_bytes);
                func_801BEF2C((void *)(destination + line_bytes), flush_bytes);
                {
                    register unsigned int row_words asm("r8") = state.row_words;
                    register unsigned int advance asm("r0") = row_words * 8;
                    destination += advance;
                }
            }
            {
                register int next asm("r9") = state.remaining;
                rows = next;
            }
        } while (rows > 0);
    }
    return 1;
}
