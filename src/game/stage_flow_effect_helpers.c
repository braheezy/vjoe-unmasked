#include "include_asm.h"

INCLUDE_ASM(fn_80190A04)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80190A04.s"
}

INCLUDE_ASM(fn_80190B90)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80190B90.s"
}

INCLUDE_ASM(fn_80190FA4)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80190FA4.s"
}

INCLUDE_ASM(fn_801911D0)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_801911D0.s"
}

INCLUDE_ASM(fn_801915AC)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_801915AC.s"
}

extern unsigned char *lbl_803381B0;

extern void fn_8018A744(void *, int);

extern void fn_8018A344(int, int);

extern void fn_8019CAC0(void *);

extern int fn_80114120(void);

extern void fn_8019CF9C(void *);

int fn_80191928(unsigned char *actor, int next_a, int next_b) {
    switch (actor[0x92]) {
    case 0:
        fn_8018A744(actor, 0);
        fn_8018A344(3, 3);
        fn_8019CAC0(*(void **)(actor + 0x158));
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xF8040;
        actor[0x92]++;
        /* Fall through. */
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0xA74) & 0x04000000)
            break;
        actor[0x92]++;
        /* Fall through. */
    case 2:
        if (fn_80114120()) {
            lbl_803381B0[0xC97] = 1;
            lbl_803381B0[0x158] = next_a;
            lbl_803381B0[0x159] = next_b;
            fn_8019CF9C(actor);
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM(fn_80191A18)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80191A18.s"
}

extern unsigned char *lbl_803381B0;
extern void *fn_800C513C(int, int, void *);
extern int fn_80129D10(int, int);
extern void fn_8019BF80(int);

void fn_80191B0C(float *countdown, void *position, float reset) {
    *countdown -= *(float *)(lbl_803381B0 + 0x52478);
    if (*countdown <= 0.0f) {
        *countdown = reset;
        fn_800C513C(0x141, 0x33, position);
        fn_80129D10(0, 0x71);
        fn_8019BF80(12);
    }
}

INCLUDE_ASM(fn_80191B7C)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80191B7C.s"
}

INCLUDE_ASM(fn_80191DDC)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80191DDC.s"
}

extern unsigned char *lbl_803381B0;

void fn_801920D0(int count, void *table, unsigned int options) {
    unsigned char *context = lbl_803381B0;

    *(int *)(context + 0x524fc) = count;
    *(void **)(context + 0x52500) = table;
    *(int *)(context + 0x524f8) = 0;
    *(int *)(context + 0x524f4) = 0;
    *(unsigned int *)(context + 0x524f0) = options;
}

typedef struct StageFlowEntry {
    int frame;
    int value;
    int effect_id;
} StageFlowEntry;

extern void fn_8018B2E8(int effect_id, int value);

typedef struct StageFlowContext {
    unsigned char pad0[0xa70];
    unsigned int flags;
    unsigned char pad1[0x524f0 - 0xa74];
    unsigned int options;
    int index;
    int frame;
    int count;
    StageFlowEntry *table;
} StageFlowContext;

void fn_801920F4(void) {
    int adjustment = 0;
    unsigned int options = ((StageFlowContext *)lbl_803381B0)->options;
    if (options & 1)
        adjustment = 10;
    if (options & 2)
        adjustment = -10;
    if ((((StageFlowContext *)lbl_803381B0)->flags & 0x08000000) &&
        ((StageFlowContext *)lbl_803381B0)->table &&
        ((StageFlowContext *)lbl_803381B0)->index < ((StageFlowContext *)lbl_803381B0)->count) {
        StageFlowEntry *entry = ((StageFlowContext *)lbl_803381B0)->table +
                                ((StageFlowContext *)lbl_803381B0)->index;
        if (((StageFlowContext *)lbl_803381B0)->frame == entry->frame + adjustment) {
            fn_8018B2E8(entry->effect_id, entry->value);
            ++((StageFlowContext *)lbl_803381B0)->index;
        }
        ++((StageFlowContext *)lbl_803381B0)->frame;
    } else {
        ((StageFlowContext *)lbl_803381B0)->count = 0;
        ((StageFlowContext *)lbl_803381B0)->table = 0;
        ((StageFlowContext *)lbl_803381B0)->frame = 0;
        ((StageFlowContext *)lbl_803381B0)->index = 0;
    }
}

extern unsigned char *lbl_803381B0;

void fn_801921D0(void) {
    unsigned char *context = lbl_803381B0;

    *(int *)(context + 0x524FC) = 0;
    *(void **)(context + 0x52500) = 0;
    *(int *)(context + 0x524F8) = 0;
    *(int *)(context + 0x524F4) = 0;
}

INCLUDE_ASM(fn_801921F0)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_801921F0.s"
}

INCLUDE_ASM(fn_80192408)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192408.s"
}

void fn_80192638(void* first, void* second) {
}

void fn_8019263C(void) {
}

INCLUDE_ASM(fn_80192640)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192640.s"
}

extern unsigned char lbl_802C6280[];

extern float fn_800E90A4(float *, float *);

extern float func_801B5900(float);

extern void *fn_80192930(void);

extern void fn_8012A710(int *, int, int, int, int);

extern void fn_8012A78C(int *);

extern void *fn_800C5588(int);

void fn_8019284C(unsigned char *actor, float *position) {
    unsigned char *player = lbl_802C6280;
    void *effect;
    if (func_801B5900(fn_800E90A4((float *)(player + 0x184), position)) < 300.0f &&
        *(int *)(lbl_803381B0 + 0xF4) >= 0) {
        if (*(void **)(actor + 0x158) == 0)
            *(void **)(actor + 0x158) = fn_80192930();
        fn_8012A710((int *)(actor + 0x1C0), 0, 0x7D, 0, 0);
        fn_8012A710((int *)(actor + 0x1C4), 0, 0x7E, 0, 0);
    } else {
        if (*(void **)(actor + 0x158) != 0)
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x8000;
        fn_8012A78C((int *)(actor + 0x1C0));
        fn_8012A78C((int *)(actor + 0x1C4));
    }
    effect = fn_800C5588(0x12F);
    if (effect == 0)
        *(void **)(actor + 0x158) = effect;
}

INCLUDE_ASM(fn_80192930)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192930.s"
}

extern unsigned char *lbl_803381B0;

int fn_80192A6C(void) {
    int mode = (signed char)lbl_803381B0[0x160];
    int result = mode == 6;
    if (mode == 7)
        result = 2;
    if (mode == 8)
        result = 3;
    return result;
}

INCLUDE_ASM(fn_80192AA0)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192AA0.s"
}

int fn_80192B94(void) {
    unsigned int stage = *(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000;
    if (stage == 0x06000000)
        return 0xc2;
    if (stage == 0x06030000)
        return 0xc2;
    if (stage == 0x02010000)
        return 0xc3;
    if (stage == 0x03000000)
        return 10;
    if (stage == 0x03010000)
        return 10;
    if (stage == 0x03030000)
        return 10;
    if (stage == 0x03040000)
        return 10;
    return 0;
}

typedef struct { int values[4]; } StageFlowTable;
extern const StageFlowTable lbl_8020D258;
extern int fn_80192A6C(void);

int fn_80192C20(int alternate) {
    StageFlowTable normal = lbl_8020D258;
    StageFlowTable other = lbl_8020D258;
    StageFlowTable special = lbl_8020D258;
    if (alternate == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000) == 0x06040000)
            return special.values[fn_80192A6C()];
        else
            return normal.values[fn_80192A6C()];
    } else {
        return other.values[fn_80192A6C()];
    }
}

extern unsigned char lbl_802C6280[];

extern unsigned char *lbl_803381B0;

void fn_80192CE4(int value) {
    unsigned char *state = lbl_802C6280;
    *(short *)(state + 0x111a) = value;
    *(unsigned int *)(state + 0x7a8) |= 0x10000000;
    if (*(short *)(lbl_803381B0 + 0xe0) <= 0) {
        *(short *)(state + 0x111c) = 0;
        *(unsigned int *)(state + 0x8c) =
            (*(unsigned int *)(state + 0x8c) | 0x10) & ~0x700;
    } else {
        *(short *)(state + 0x111c) = 190;
    }
    *(unsigned int *)(state + 0x7a8) |= 0x10;
}

extern unsigned char lbl_802C6280[];

extern int fn_80192A6C(void);

void fn_80192D40(void) {
    unsigned char *player = lbl_802C6280;

    if (fn_80192A6C() == 1) {
        if (*(unsigned int *)(player + 0x17C) & 0x00C00000) {
            *(unsigned int *)(player + 0x17C) |= 0x01000000;
            *(unsigned int *)(player + 0x17C) &= ~0x00C00000;
        }
        if (*(unsigned int *)(player + 0x17C) & 0x00180000) {
            *(unsigned int *)(player + 0x17C) |= 0x00200000;
            *(unsigned int *)(player + 0x17C) &= ~0x00180000;
        }
    }
}

INCLUDE_ASM(fn_80192DA8)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192DA8.s"
}

INCLUDE_ASM(fn_80192EDC)
{
#include "asm/nonmatchings/game/stage_flow_effect_helpers/fn_80192EDC.s"
}

typedef struct StageFlowTriggerVector { float x, y, z; } StageFlowTriggerVector;
typedef struct StageFlowTriggerContext {
    unsigned char padding[0xA90];
    unsigned int trigger_bits[4];
} StageFlowTriggerContext;

void fn_80193028(StageFlowTriggerVector *position, StageFlowTriggerVector *center,
                 StageFlowTriggerVector *extent, int bit) {
    if (position->y < center->y + extent->y &&
        position->y > center->y - extent->y &&
        position->z < center->z + extent->z &&
        position->z > center->z - extent->z) {
        ((StageFlowTriggerContext *)lbl_803381B0)->trigger_bits[bit >> 5] |=
            0x80000000U >> (bit & 31);
    }
}
