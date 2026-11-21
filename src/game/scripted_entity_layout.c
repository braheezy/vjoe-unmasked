#include "include_asm.h"

void fn_801AF590(void)
{
}

extern void *memset(void *, int, unsigned int) __attribute__((alias("memset_like")));

extern int fn_80129D10(int, int);

extern void *fn_800C5228(int, int, float *, int);

extern void func_801B02C4(void *);

extern void func_801B02AC(void *, float, float, float);

typedef struct ResourceTable { int v[7]; } ResourceTable;

typedef struct ParameterTable { float v[8]; } ParameterTable;

extern const ResourceTable lbl_8020DFD8[], lbl_8020DFF4[], lbl_8020E010[];

extern const ParameterTable lbl_8020E02C[], lbl_8020E04C[], lbl_8020E06C[];

extern const ParameterTable lbl_8020E08C[], lbl_8020E0AC[], lbl_8020E0CC[];

void fn_801AF594(int selector)
{
    float origin[3] = {0};
    float position[3] = {0};
    unsigned char *actor = 0;
    ResourceTable first = lbl_8020DFD8[0];
    ResourceTable second = lbl_8020DFF4[0];
    ResourceTable third = lbl_8020E010[0];
    ParameterTable a = lbl_8020E02C[0];
    ParameterTable b = lbl_8020E04C[0];
    ParameterTable c = lbl_8020E06C[0];
    ParameterTable d = lbl_8020E08C[0];
    ParameterTable e = lbl_8020E0AC[0];
    ParameterTable f = lbl_8020E0CC[0];

    if (selector != 1) fn_80129D10(0, 0x8E);

    if (first.v[selector] >= 0) {
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 64.0f;
        position[1] += 15.0f;
        func_801B02C4(fn_800C5228(first.v[selector], 0x21, position, 3));
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 64.0f;
        position[1] += 15.0f;
        actor = fn_800C5228(0xAF, 0x21, position, 3);
        func_801B02C4(actor);
        func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);
    }
    if (second.v[selector] >= 0) {
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 396.0f;
        position[1] += 46.0f;
        actor = fn_800C5228(second.v[selector], 0x21, position, 3);
        func_801B02C4(actor);
    }
    if (third.v[selector] >= 0) {
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 256.0f;
        position[1] += 386.0f;
        actor = fn_800C5228(third.v[selector], 0x21, position, 3);
        func_801B02C4(actor);
    }
    if (first.v[selector] >= 0) {
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 316.0f;
        position[1] += 36.0f;
        actor = fn_800C5228(0xB0, 0x21, position, 3);
        func_801B02C4(actor);
        func_801B02AC(actor, d.v[selector], e.v[selector], f.v[selector]);
        __builtin_memcpy(position, origin, sizeof(position));
        position[0] += 316.0f;
        position[1] += 36.0f;
        actor = fn_800C5228(0x98, 0x21, position, 3);
    }
    func_801B02C4(actor);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 128.0f;
    position[1] += 434.0f;
    actor = fn_800C5228(0x9E, 0x21, position, 3);
    func_801B02C4(actor);
    if (actor) actor[0xCA] = selector + 1;

    __builtin_memcpy(position, origin, sizeof(position));

    position[0] += 48.0f;

    position[1] += 356.0f;
    actor = fn_800C5228(0xB1, 0x21, position, 3);
    func_801B02C4(actor);
    func_801B02AC(actor, d.v[selector], e.v[selector], f.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 280.0f;
    position[1] += 356.0f;
    actor = fn_800C5228(0xB1, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 4;
    func_801B02C4(actor);
    func_801B02AC(actor, d.v[selector], e.v[selector], f.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 48.0f;
    position[1] += 396.0f;
    actor = fn_800C5228(0xB1, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 2;
    func_801B02C4(actor);
    func_801B02AC(actor, d.v[selector], e.v[selector], f.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 280.0f;
    position[1] += 396.0f;
    actor = fn_800C5228(0xB1, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 6;
    func_801B02C4(actor);
    func_801B02AC(actor, d.v[selector], e.v[selector], f.v[selector]);

    __builtin_memcpy(position, origin, sizeof(position));

    position[0] += 48.0f;

    position[1] += 356.0f;
    func_801B02C4(fn_800C5228(0x97, 0x21, position, 3));
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 280.0f;
    position[1] += 356.0f;
    actor = fn_800C5228(0x97, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 4;
    func_801B02C4(actor);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 48.0f;
    position[1] += 396.0f;
    actor = fn_800C5228(0x97, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 2;
    func_801B02C4(actor);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 280.0f;
    position[1] += 396.0f;
    actor = fn_800C5228(0x97, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 6;
    func_801B02C4(actor);

    __builtin_memcpy(position, origin, sizeof(position));

    position[0] += 128.0f;

    position[1] += 15.0f;
    actor = fn_800C5228(0x8F, 0x21, position, 3);
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 384.0f;
    position[1] += 15.0f;
    actor = fn_800C5228(0x8F, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 4;
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 128.0f;
    position[1] += 335.0f;
    actor = fn_800C5228(0x8F, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 2;
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 384.0f;
    position[1] += 335.0f;
    actor = fn_800C5228(0x8F, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 6;
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);

    __builtin_memcpy(position, origin, sizeof(position));

    position[0] += 11.0f;

    position[1] += 175.0f;
    actor = fn_800C5228(0x90, 0x21, position, 3);
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);
    __builtin_memcpy(position, origin, sizeof(position));
    position[0] += 501.0f;
    position[1] += 175.0f;
    actor = fn_800C5228(0x90, 0x21, position, 3);
    if (actor) *(unsigned int *)(actor + 0xD0) |= 4;
    func_801B02C4(actor);
    func_801B02AC(actor, a.v[selector], b.v[selector], c.v[selector]);

    __builtin_memcpy(position, origin, sizeof(position));

    position[0] += 128.0f;

    position[1] += 399.0f;
    func_801B02C4(fn_800C5228(0x91, 0x21, position, 3));
    position[0] += 256.0f;
    func_801B02C4(fn_800C5228(0x91, 0x21, position, 3));
}
