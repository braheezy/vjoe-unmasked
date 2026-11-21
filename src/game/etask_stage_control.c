#include "include_asm.h"

extern unsigned char* lbl_803381B0;
extern void (*lbl_8022122C[])(void*);

void fn_800D35EC(void* task)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x4000) == 0) {
        lbl_8022122C[*((unsigned char*)task + 0x90)](task);
    }
}

extern unsigned char* fn_800D6204(int);

extern signed char fn_800D61AC(void);

extern int fn_800D6264(int);

extern void fn_800E2A5C(int);

extern void fn_8019CD98(void*);

extern void fn_8019C7CC(void*);

extern const float lbl_802012B0[];

typedef struct ActiveBits3634 { unsigned char pad[0xC58]; unsigned int bits[2048]; } ActiveBits3634;

typedef struct BlockedBits3634 { unsigned char pad[0x144]; unsigned int bits[2048]; } BlockedBits3634;

typedef struct TriggerBits3634 { unsigned char pad[0xAC0]; unsigned int bits[2048]; } TriggerBits3634;

typedef struct PendingBits3634 { unsigned char pad[0xC60]; unsigned int bits[2048]; } PendingBits3634;

typedef struct CopyDestination3634 { unsigned char pad[0x148]; unsigned int bits[1]; } CopyDestination3634;

typedef struct CopySource3634 { unsigned char pad[0xAF0]; unsigned int bits[1]; } CopySource3634;

void fn_800D3634(void* task)
{
    unsigned char* work = task;
    unsigned char* special = lbl_803381B0 + 0xB00;
    unsigned char* a = fn_800D6204(0x11);
    unsigned char* b = fn_800D6204(0x12);
    unsigned char* c = fn_800D6204(0x13);
    unsigned char* first = *(unsigned char**)(lbl_803381B0 + 8) + *(int*)(lbl_803381B0 + 0xAF8) * 0xA88;
    unsigned char* second = *(unsigned char**)(lbl_803381B0 + 8) + *(int*)(lbl_803381B0 + 0xAFC) * 0xA88;
    short i;

    if ((*(unsigned int*)(special + 0x8C) & 3) == 3) {
        ((ActiveBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] &=
            ~(0x80000000U >> (*(unsigned short*)(work + 0x98) & 31));
        if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 2) == 0) {
            ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
        }
        *(unsigned int*)(work + 0xBC) |= 2;
        *(unsigned int*)(work + 0x8C) &= ~3U;
    } else {
        if (work[0x91] <= 5) fn_800E2A5C(*(int*)(work + 0xB8));
        {
            int id = *(unsigned short*)(work + 0xE2);
            if ((unsigned short)id != 0x21) {
                ((TriggerBits3634*)lbl_803381B0)->bits[(unsigned short)id >> 5] |= 0x80000000U >> (id & 31);
            }
        }
        ((ActiveBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] &=
            ~(0x80000000U >> (*(unsigned short*)(work + 0x98) & 31));
        fn_800D6264(work[0xB7]);
        *(unsigned int*)(work + 0xBC) |= 2;
        *(unsigned int*)(work + 0x8C) &= ~3U;
        if (work[0x94] != 0x13) {
            if (fn_800D61AC() == 0 || ((a || b || c) && fn_800D61AC() == 1)) {
                ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                    0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
                for (i = 0; i < 32; i++) {
                    if (((PendingBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] &
                        (0x80000000U >> (*(unsigned short*)(work + 0x98) & 31))) {
                        ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                            0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
                    }
                }
                *(unsigned int*)(special + 0x8C) |= 3;
            } else {
                ((PendingBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                    0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
            }
        }
    }
    lbl_803381B0[0x57C] = work[0x99];
    for (i = 0; i < 1; i++) {
        ((CopyDestination3634*)lbl_803381B0)->bits[i] = ((CopySource3634*)lbl_803381B0)->bits[i];
    }
    if (*(float*)(work + 0x114) != lbl_802012B0[0] && first[0x94] == 0x5A) {
        fn_8019CD98(*(void**)(first + 0x780));
        fn_8019C7CC(first);
    }
    if (*(float*)(work + 0x100) != lbl_802012B0[0] && second[0x94] == 0x5A) {
        fn_8019CD98(*(void**)(second + 0x780));
        fn_8019C7CC(second);
    }
    if (work[0x95] != 1) {
        unsigned char* context = lbl_803381B0;
        --*(short*)(context + 0xAF6);
        if (*(short*)(context + 0xAF6) < 0) {
            *(short*)(context + 0xAF6) = 0;
        }
    }
}

typedef struct StageTemplate395C {
    unsigned int words[14];
} StageTemplate395C;

typedef struct StageCounters395C {
    unsigned char pad[0xE8];
    short first[4];
    short second[4];
} StageCounters395C;

typedef struct StageBitset395C {
    unsigned char pad[0xC58];
    unsigned int bits[2048];
} StageBitset395C;

extern const StageTemplate395C lbl_802012B4;

extern const float lbl_802012EC[];

extern const float lbl_802012F0[];

extern const float lbl_802012FC[];

extern void* fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);

extern void* fn_800DD9A0(void*, void*);

extern void* fn_8000583C(unsigned int, float, float, float, float, float);

extern int fn_800D62E0(short, short);

void fn_800D395C(void* task)
{
    StageTemplate395C template = lbl_802012B4;
    unsigned char* work = task;
    unsigned char* object;

    if (*(float*)(work + 0x114) != lbl_802012EC[0]) {
        object = fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_802012EC[0], 255,
            *(float*)(work + 0x10C), *(float*)(work + 0x110) + lbl_802012F0[0],
            *(float*)(work + 0x114), 0x202, 0);
        if (object) {
            void* camera;
            unsigned char* context;
            unsigned short id;

            fn_800DD9A0(object, &template);
            *(unsigned int*)(object + 0x8C) |= 0x18040;
            camera = fn_8000583C(0x40000000,
                *(float*)(work + 0x114) - 200.0f, 1000.0f, 1000.0f,
                *(float*)(work + 0x110) + *(float*)(work + 0x118),
                *(float*)(work + 0x110) + *(float*)(work + 0x11C));
            context = lbl_803381B0;
            id = *(unsigned short*)(object + 0x98);
            *(void**)(object + 0x780) = camera;
            *(int*)(context + 0xAF8) = id;
        }
    }
    if (*(float*)(work + 0x100) != lbl_802012EC[0]) {
        object = fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_802012FC[0], 255,
            *(float*)(work + 0xF8), *(float*)(work + 0xFC) + lbl_802012F0[0],
            *(float*)(work + 0x100), 0x202, 0);
        if (object) {
            void* camera;
            unsigned char* context;
            unsigned short id;

            fn_800DD9A0(object, &template);
            *(unsigned int*)(object + 0x8C) |= 0x18040;
            camera = fn_8000583C(0x80000000,
                *(float*)(work + 0x100) + 200.0f, 1000.0f, 1000.0f,
                *(float*)(work + 0xFC) + *(float*)(work + 0x104),
                *(float*)(work + 0xFC) + *(float*)(work + 0x108));
            context = lbl_803381B0;
            id = *(unsigned short*)(object + 0x98);
            *(void**)(object + 0x780) = camera;
            *(int*)(context + 0xAFC) = id;
        }
    }
    if (*(short*)(work + 0xB6) == 0) {
        fn_800D62E0(((StageCounters395C*)work)->first[*(signed char*)(lbl_803381B0 + 0xF1)],
                    ((StageCounters395C*)work)->second[*(signed char*)(lbl_803381B0 + 0xF1)]);
    }
    ((StageBitset395C*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
        0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
    work[0x90] = 1;
}

void fn_800D3BBC(void* task)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800D430C(void*);
    extern void fn_800D40CC(void*);
    extern void fn_800D3E98(void*);
    extern void fn_800D75D4(int);
    extern const float lbl_80201300[], lbl_80201304[], lbl_80201308[];
    extern const float lbl_8020130C[], lbl_80201310[];
    typedef struct StageBits3BBC { unsigned char pad[0xAB0]; unsigned int bits[2048]; } StageBits3BBC;
    unsigned char* work = task;
    unsigned char* context = lbl_803381B0;
    unsigned char* special = context + 0xB00;
    unsigned char* actor = lbl_802C6280;

    if (*(unsigned int*)(context + 0xA70) & 0x8000) return;
    switch (work[0x91]) {
    case 0:
        if (work[0x95] == 0) {
            if (*(short*)(work + 0xB6) == 0)
                *(int*)(work + 0xB8) = fn_800E28FC(0x24000000, 0, 0x80, 5, 0);
            else
                *(int*)(work + 0xB8) = fn_800E28FC(0x24000000, 0, 0x40, 5, 0);
            *(float*)(work + 0xA4) = lbl_80201300[0];
            work[0x91]++;
        } else {
            work[0x91] = 2;
        }
        break;
    case 1:
        *(float*)(work + 0xA4) -= lbl_80201304[0];
        if (*(float*)(work + 0xA4) < lbl_80201308[0]) {
            if (*(int*)(actor + 0xFA8) != 0 && work[0x94] == 11) {
                *(unsigned int*)(work + 0xBC) |= 4;
                work[0x91] = 4;
            } else {
                work[0x91] = 2;
            }
        }
        break;
    case 2:
        fn_800D430C(work);
        break;
    case 3:
        if (work[0x95] == 0) {
            work[0x91]++;
            *(float*)(work + 0xA4) = lbl_8020130C[0];
        } else {
            *(unsigned int*)(work + 0xBC) |= 1;
            work[0x91] = 6;
        }
        break;
    case 4:
        *(unsigned int*)(work + 0xBC) |= 1;
        *(float*)(work + 0xA4) -= lbl_80201304[0];
        if (*(float*)(work + 0xA4) < lbl_80201308[0]) {
            *(float*)(work + 0xA4) = lbl_80201310[0];
            fn_800D40CC(work);
            work[0x91]++;
        }
        if ((*(unsigned int*)(work + 0xBC) & 4) == 0) fn_800D3E98(work);
        break;
    case 5:
        *(float*)(work + 0xA4) -= lbl_80201304[0];
        if (*(float*)(work + 0xA4) < lbl_80201308[0]) {
            fn_800E2A5C(*(int*)(work + 0xB8));
            if (*(short*)(work + 0xB6) == 0)
                fn_800E28FC(0x14000000, 0x80, 0, 20, 0);
            else
                fn_800E28FC(0x14000000, 0x40, 0, 20, 0);
            work[0x91]++;
        }
        if ((*(unsigned int*)(work + 0xBC) & 4) == 0) fn_800D3E98(work);
        break;
    case 6:
        if ((*(unsigned int*)(work + 0xBC) & 4) == 0) fn_800D3E98(work);
        if ((*(unsigned int*)(special + 0x8C) & 3) == 3) work[0x90] = 2;
        break;
    }
    if ((*(unsigned int*)(work + 0xBC) & 1) && *(unsigned short*)(work + 0xDE) == 14) {
        unsigned short id = *(unsigned short*)(work + 0xE2);
        if (((StageBits3BBC*)lbl_803381B0)->bits[id >> 5] & (0x80000000U >> (id & 31)))
            fn_800D75D4(14);
    }
}

void fn_800D3E98(void* task)
{
    typedef struct DigitEffect3E98 { unsigned int words[0x388 / 4]; } DigitEffect3E98;
    extern void* fn_800C5228(int, int, float*, int);
    unsigned char* work = task;
    DigitEffect3E98* previous;
    unsigned char* effect;
    unsigned char* state;

    if (*(short*)(work + 0x9E) != (short)(*(short*)(work + 0xB4) % 10)) {
        previous = *(DigitEffect3E98**)(work + 0xC4);
        *(short*)(work + 0x9E) = *(short*)(work + 0xB4) % 10;
        effect = fn_800C5228(*(short*)(work + 0x9E) + 0x69, 0x1D, (float*)((unsigned char*)previous + 0x40), 6);
        if (effect) {
            state = effect + 0x114;
            *(DigitEffect3E98*)effect = *previous;
            *(short*)(effect + 0x222) = *(short*)(work + 0x9E) + 0x69;
            *(short*)(effect + 0x224) = *(short*)(work + 0x9E) + 0x69;
            effect[0xA7] = 0;
            *(short*)(state + 0x26) = *(short*)(work + 0x9E);
            *(unsigned char**)(work + 0xC4) = effect;
        }
    }
    *(short*)(work + 0x9E) = *(short*)(work + 0xB4) % 10;
    if (*(short*)(work + 0x9C) != (short)(*(short*)(work + 0xB4) / 10)) {
        previous = *(DigitEffect3E98**)(work + 0xC0);
        *(short*)(work + 0x9C) = *(short*)(work + 0xB4) / 10;
        effect = fn_800C5228(*(short*)(work + 0x9C) + 0x69, 0x1C, (float*)((unsigned char*)previous + 0x40), 7);
        if (effect) {
            state = effect + 0x114;
            *(DigitEffect3E98*)effect = *previous;
            *(short*)(effect + 0x222) = *(short*)(work + 0x9C) + 0x69;
            *(short*)(effect + 0x224) = *(short*)(work + 0x9C) + 0x69;
            effect[0xA7] = 0;
            *(short*)(state + 0x26) = *(short*)(work + 0x9C);
            *(unsigned char**)(work + 0xC0) = effect;
        }
    }
    *(short*)(work + 0x9C) = *(short*)(work + 0xB4) / 10;
}

extern void* fn_800C5228(int, int, float*, int);

typedef struct StagePosition40CC { float values[3]; } StagePosition40CC;

typedef struct StageCodes40CC { int values[14]; } StageCodes40CC;

extern const StagePosition40CC lbl_80201314;

extern const StageCodes40CC lbl_80201320;

void fn_800D40CC(void* task)
{
    StagePosition40CC position = lbl_80201314;
    StageCodes40CC codes = lbl_80201320;
    int i;
    unsigned char* effect;
    unsigned char* state;

    for (i = 0; i < 14; i++) {
        if (codes.values[i] != -1) {
            if (i == 7) {
                position.values[1] += 96.0f;
                position.values[0] -= 224.0f;
            }
            effect = fn_800C5228(codes.values[i], 0x2A, position.values, 0xF);
            if (effect) {
                state = effect + 0x114;
                *(float*)(effect + 0x98) = 1.4f;
                *(float*)(effect + 0x230) += 160.0f - i * 3.2f;
                *(float*)(effect + 0x234) += 160.0f - i * 3.2f;
                *(short*)(state + 0x3A) = i * 2;
                *(float*)(state + 0x18) = i * 3.64f + 11.0f;
                *(short*)(state + 0x34) = 12;
                *(short*)(state + 0x36) = 28 - i;
                *(float*)(state + 0x1C) = 13.52f;
                *(float*)(effect + 0x7C) = 4096.0f;
                if (i == 0) effect[0xA7] = 1;
                *(float*)(effect + 0xB0) = 0.0f;
            }
        }
    }
}

void fn_800D430C(void* task)
{
    typedef struct DigitPosition430C { float values[3]; } DigitPosition430C;
    typedef struct DigitState430C { unsigned int words[14]; } DigitState430C;
    typedef struct StageLimits430C { unsigned char pad[0xD6]; short limits[4]; } StageLimits430C;
    extern const DigitPosition430C lbl_8020138C, lbl_80201398, lbl_802013A4;
    extern void fn_800D4948(void*);
    extern void fn_8019CAC0(void*);
    DigitPosition430C tensPosition = lbl_8020138C;
    DigitPosition430C unitsPosition = lbl_80201398;
    DigitPosition430C velocity = lbl_802013A4;
    unsigned char* work = task;
    unsigned char* previous = 0;
    unsigned char* effect = 0;
    DigitPosition430C* destinationTens;
    DigitPosition430C* destinationUnits;
    unsigned char* stateTens;
    unsigned char* stateUnits;
    /* Preserve the original copy-loop address allocation. */
    register unsigned char* newState asm("r6");
    unsigned char* oldState;
    int changed = 0;

    switch (work[0x92]) {
    case 0:
        fn_800D4948(work);
        *(short*)(work + 0x9C) = 0;
        *(short*)(work + 0x9E) = 0;
        *(short*)(work + 0xA0) = 0;
        *(short*)(work + 0xB4) = 0;
        previous = fn_800C5228(0x69, 0x1C, tensPosition.values, 7);
        if (previous) {
            destinationTens = (DigitPosition430C*)(previous + 0x12C);
            stateTens = previous + 0x114;
            *(short*)(stateTens + 0x2C) = *(short*)(work + 0x98);
            *(float*)(previous + 0x98) = 2.0f;
            previous[0xA5] = 3;
            *(short*)(stateTens + 0x26) = *(short*)(work + 0x9C);
            *(short*)(stateTens + 0x2A) = 5;
            *(float*)(previous + 0x58) = 15.0f;
            *(unsigned char**)(work + 0xC0) = previous;
            *(float*)(stateTens + 0x34) = 312.0f;
            *destinationTens = velocity;
            *(float*)(stateTens + 0x18) += 56.0f;
        }
        previous = fn_800C5228(*(short*)(work + 0x9E) + 0x69, 0x1C, unitsPosition.values, 6);
        if (previous) {
            destinationUnits = (DigitPosition430C*)(previous + 0x12C);
            stateUnits = previous + 0x114;
            *(short*)(stateUnits + 0x2C) = *(short*)(work + 0x98);
            *(short*)(stateUnits + 0x26) = *(short*)(work + 0x9E);
            *(float*)(previous + 0x98) = 2.0f;
            previous[0xA5] = 3;
            *(short*)(stateUnits + 0x2A) = 0;
            *(float*)(previous + 0x58) = 15.0f;
            *(unsigned char**)(work + 0xC4) = previous;
            *(float*)(stateUnits + 0x34) = 360.0f;
            *destinationUnits = velocity;
            *(float*)(stateUnits + 0x18) += 80.0f;
        }
        work[0x92]++;
        break;
    case 1:
        previous = *(unsigned char**)(work + 0xC4);
        oldState = previous + 0x114;
        if (previous[0xA6] > 2) {
            ++*(short*)(work + 0xA0);
            if ((*(short*)(work + 0xA0) & 1) == 0) {
                ++*(short*)(work + 0xB4);
                *(short*)(work + 0x9E) = *(short*)(work + 0xB4) % 10;
                if (*(short*)(work + 0x9C) != (short)(*(short*)(work + 0xB4) / 10)) {
                    *(short*)(work + 0x9C) = *(short*)(work + 0xB4) / 10;
                    changed = 1;
                }
                effect = fn_800C5228(*(short*)(work + 0x9E) + 0x69, 0x1D, (float*)(previous + 0x40), 6);
                if (effect) {
                    newState = effect + 0x114;
                    *(DigitState430C*)newState = *(DigitState430C*)oldState;
                    *(short*)(newState + 0x26) = *(short*)(work + 0x9E);
                    *(float*)(effect + 0x98) = 2.0f;
                    *(float*)(effect + 0x58) = *(float*)(previous + 0x58);
                    effect[0xA5] = 3;
                    *(unsigned char**)(work + 0xC4) = effect;
                    *(DigitPosition430C*)(effect + 0x40) = *(DigitPosition430C*)(previous + 0x40);
                    effect[0xA6] = previous[0xA6];
                    fn_8019CAC0(previous);
                }
            }
        }
        if (changed) {
            previous = *(unsigned char**)(work + 0xC0);
            oldState = previous + 0x114;
            effect = fn_800C5228(*(short*)(work + 0x9C) + 0x69, 0x1C, (float*)(previous + 0x40), 7);
            if (effect) {
                newState = effect + 0x114;
                *(DigitState430C*)newState = *(DigitState430C*)oldState;
                *(short*)(newState + 0x26) = *(short*)(work + 0x9C);
                *(float*)(effect + 0x98) = 2.0f;
                *(float*)(effect + 0x58) = *(float*)(previous + 0x58);
                effect[0xA5] = 3;
                *(unsigned char**)(work + 0xC0) = effect;
                *(DigitPosition430C*)(effect + 0x40) = *(DigitPosition430C*)(previous + 0x40);
                effect[0xA6] = previous[0xA6];
                fn_8019CAC0(previous);
            }
        }
        if (*(short*)(work + 0xB4) >= ((StageLimits430C*)work)->limits[*(signed char*)(lbl_803381B0 + 0xF1)]) {
            work[0x92]++;
            *(short*)(work + 0xB4) = ((StageLimits430C*)work)->limits[*(signed char*)(lbl_803381B0 + 0xF1)];
        }
        break;
    case 2: {
        unsigned char* context = lbl_803381B0;
        *(unsigned int*)(work + 0xBC) |= 1;
        *(short*)(work + 0xB4) = ((StageLimits430C*)work)->limits[*(signed char*)(context + 0xF1)];
        *(short*)(work + 0x9C) = ((StageLimits430C*)work)->limits[*(signed char*)(context + 0xF1)] / 10;
        *(short*)(work + 0x9E) = ((StageLimits430C*)work)->limits[*(signed char*)(context + 0xF1)] % 10;
        work[0x91]++;
        break;
    }
    }
}

int fn_800D4840(unsigned int id)
{
    int result = 0;

    switch (id) {
    case 1: result = 0x62; break;
    case 3: result = 0x64; break;
    case 30: result = 0x65; break;
    case 31: result = 0x66; break;
    case 5: result = 0x67; break;
    case 11: result = 2; break;
    case 13: result = 2; break;
    case 14: result = 2; break;
    case 15: result = 3; break;
    case 12: result = 1; break;
    case 16: result = 0x207; break;
    case 2: result = 0x63; break;
    case 17: result = 0x63; break;
    case 18: result = 0x63; break;
    case 19: result = 0x63; break;
    }
    return result;
}

void fn_800D4948(void* task)
{
    typedef struct EffectVector4948 { float values[3]; } EffectVector4948;
    extern const EffectVector4948 lbl_802013C8;
    extern const EffectVector4948 lbl_802013D4;
    extern const EffectVector4948 lbl_802013A4;
    extern const float lbl_802013E0[], lbl_802013E4[], lbl_802013E8[];
    extern const float lbl_802013EC[], lbl_802013F0[];
    extern int fn_800D4840(unsigned int);
    EffectVector4948 firstPosition = lbl_802013C8;
    EffectVector4948 secondPosition = lbl_802013D4;
    EffectVector4948 velocity = lbl_802013A4;
    unsigned char* work = task;
    unsigned char* effect;
    /* Preserve the original effect-state address register. */
    register unsigned char* state asm("r10");

    effect = fn_800C5228((unsigned short)fn_800D4840(work[0x94]), 0x1B, firstPosition.values, 11);
    if (effect) {
        state = effect + 0x114;
        *(unsigned short*)(state + 0x2C) = *(unsigned short*)(work + 0x98);
        *(float*)(effect + 0x98) = lbl_802013E0[0];
        effect[0xA5] = 3;
        *(short*)(state + 0x2A) = 15;
        *(float*)(effect + 0x58) = lbl_802013E4[0];
        *(float*)(state + 0x34) = lbl_802013E8[0];
        *(EffectVector4948*)(state + 0x18) = velocity;
    }
    effect = fn_800C5228(0x68, 0x1B, secondPosition.values, 10);
    if (effect) {
        state = effect + 0x114;
        *(unsigned short*)(state + 0x2C) = *(unsigned short*)(work + 0x98);
        *(float*)(effect + 0x98) = lbl_802013E0[0];
        effect[0xA5] = 3;
        *(short*)(state + 0x2A) = 10;
        *(float*)(effect + 0x58) = lbl_802013E4[0];
        *(float*)(state + 0x34) = lbl_802013EC[0];
        *(EffectVector4948*)(state + 0x18) = velocity;
        *(float*)(state + 0x18) += lbl_802013F0[0];
    }
}

extern unsigned char* lbl_803381B0;
extern void (*lbl_80221238[])(void*);

void fn_800D4AE8(void* task)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x4000) == 0) {
        lbl_80221238[*((unsigned char*)task + 0x90)](task);
    }
}

void fn_800D4B30(void* task)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800D3634(void*);
    typedef struct StageSpecial4B30 {
        unsigned char pad0[0x8C];
        unsigned int flags;
        unsigned char state[4];
    } StageSpecial4B30;
    unsigned char* actor = lbl_802C6280;
    unsigned char* work = task;
    unsigned char* special = lbl_803381B0 + 0xB00;

    if ((*(unsigned int*)(special + 0x8C) & 3) == 3) {
        ((ActiveBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] &=
            ~(0x80000000U >> (*(unsigned short*)(work + 0x98) & 31));
        ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
            0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
        *(unsigned int*)(work + 0xBC) |= 2;
        *(unsigned int*)(work + 0x8C) &= ~3U;
    } else {
        fn_800D3634(work);
        switch (work[0x94]) {
        case 0x11:
            ((StageSpecial4B30*)special)->state[3] = 1;
            ((StageSpecial4B30*)special)->flags |= 3;
            ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
            break;
        case 0x12: {
            unsigned char* context = lbl_803381B0;
            *(unsigned int*)(context + 0xA70) |= 2;
            *(unsigned int*)(context + 0xA80) |= 0x20;
            *(unsigned int*)(actor + 0x7A8) |= 0x10;
            ((StageSpecial4B30*)special)->state[3] = 2;
            ((StageSpecial4B30*)special)->flags |= 3;
            ((BlockedBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] &=
                ~(0x80000000U >> (*(unsigned short*)(work + 0x98) & 31));
            break;
        }
        case 0x13:
            ((StageSpecial4B30*)special)->flags &= ~3U;
            ((PendingBits3634*)lbl_803381B0)->bits[*(unsigned short*)(work + 0x98) >> 5] |=
                0x80000000U >> (*(unsigned short*)(work + 0x98) & 31);
            break;
        }
    }
}

void fn_800D4CCC(void* task)
{
    typedef struct StageTimers4CCC {
        unsigned char pad[0xD6];
        short timers[4];
    } StageTimers4CCC;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800D4F44(void*);
    extern void fn_800D40CC(void*);
    extern void fn_800D53EC(void*);
    extern void fn_800D75D4(int);
    extern int fn_80129D10(int, int);
    extern const float lbl_802013F8[];
    extern const float lbl_802013FC[];
    extern const float lbl_80201400[];
    extern const float lbl_80201404[];
    extern const float lbl_80201408[];
    extern const float lbl_80201418[];
    unsigned char* work = task;
    unsigned char* context = lbl_803381B0;
    unsigned char* special = context + 0xB00;

    if (*(unsigned int*)(context + 0xA70) & 0x8000) {
        return;
    }
    switch (work[0x91]) {
    case 0:
        if (work[0x95] != 1) {
            *(int*)(work + 0xB8) = fn_800E28FC(0x04000000, 0, 0xA0, 5, 0);
            *(float*)(work + 0xA4) = lbl_802013F8[0];
            work[0x91]++;
        } else {
            work[0x91] = 2;
        }
        break;
    case 1:
        *(float*)(work + 0xA4) -= lbl_802013FC[0];
        if (*(float*)(work + 0xA4) < lbl_80201400[0]) {
            work[0x91] = 2;
        }
        break;
    case 2:
        fn_800D4F44(work);
        break;
    case 3:
        if (work[0x95] != 1) {
            work[0x91]++;
            *(float*)(work + 0xA4) = lbl_80201404[0];
        } else {
            work[0x91] = 6;
        }
        break;
    case 4:
        *(float*)(work + 0xA4) -= lbl_802013FC[0];
        if (*(float*)(work + 0xA4) < lbl_80201400[0]) {
            *(float*)(work + 0xA4) = lbl_80201408[0];
            fn_800D40CC(work);
            work[0x91]++;
        }
        break;
    case 5:
        *(float*)(work + 0xA4) -= lbl_802013FC[0];
        if (*(float*)(work + 0xA4) < lbl_80201400[0]) {
            fn_800E2A5C(*(int*)(work + 0xB8));
            fn_800E28FC(0x14000000, 0xA0, 0, 20, 0);
            work[0x91]++;
        }
        break;
    case 6:
        *(float*)(context + 0xC54) = ((StageTimers4CCC*)work)->timers[*(signed char*)(context + 0xF1)] * 60;
        work[0x91]++;
        break;
    case 7:
        if (*(short*)(work + 0xB4) > (short)(*(float*)(context + 0xC54) / lbl_80201418[0])) {
            fn_800D75D4(work[0x94]);
            if (*(short*)(work + 0xB4) <= 10) {
                fn_80129D10(0, 0xAC);
            }
        }
        fn_800D53EC(work);
        if ((*(unsigned int*)(special + 0x8C) & 3) == 3) {
            work[0x90] = 2;
        }
        break;
    }
}

void fn_800D4F44(void* task)
{
    typedef struct DigitPosition4F44 { float values[3]; } DigitPosition4F44;
    typedef struct StageTimers4F44 { unsigned char pad[0xD6]; short timers[4]; } StageTimers4F44;
    extern const DigitPosition4F44 lbl_8020141C;
    extern const DigitPosition4F44 lbl_80201428;
    extern const DigitPosition4F44 lbl_80201434;
    extern const DigitPosition4F44 lbl_80201440;
    extern const float lbl_8020144C[], lbl_80201450[], lbl_80201454[], lbl_80201458[];
    extern const float lbl_8020145C[], lbl_80201460[], lbl_80201464[], lbl_80201468[];
    extern void fn_800D4948(void*);
    DigitPosition4F44 hundredsPosition = lbl_8020141C;
    DigitPosition4F44 tensPosition = lbl_80201428;
    DigitPosition4F44 unitsPosition = lbl_80201434;
    DigitPosition4F44 velocity = lbl_80201440;
    unsigned char* work = task;
    unsigned char* effect;
    unsigned char* stateHundreds;
    unsigned char* stateTens;
    unsigned char* stateUnits;

    switch (work[0x92]) {
    case 0: {
        unsigned char* context;
        fn_800D4948(work);
        context = lbl_803381B0;
        *(short*)(work + 0x9C) = (short)(((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 1000) / 100;
        *(short*)(work + 0x9E) = (short)(((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 100) / 10;
        *(short*)(work + 0xA0) = ((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 10;
        *(short*)(work + 0xB4) = ((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)];
        effect = fn_800C5228(*(short*)(work + 0x9C) + 0x69, 0x31, hundredsPosition.values, 8);
        if (effect) {
            stateHundreds = effect + 0x114;
            *(unsigned short*)(stateHundreds + 0x2C) = *(unsigned short*)(work + 0x98);
            *(float*)(effect + 0x98) = lbl_8020144C[0];
            effect[0xA5] = 3;
            *(short*)(stateHundreds + 0x26) = *(short*)(work + 0x9C);
            *(short*)(stateHundreds + 0x2A) = 6;
            *(float*)(effect + 0x58) = lbl_80201450[0];
            *(unsigned char**)(work + 0xC0) = effect;
            *(float*)(stateHundreds + 0x34) = lbl_80201454[0];
            *(DigitPosition4F44*)(stateHundreds + 0x18) = velocity;
            *(float*)(stateHundreds + 0x18) += lbl_80201458[0];
            *(unsigned char**)(work + 0xC0) = effect;
        }
        effect = fn_800C5228(*(short*)(work + 0x9E) + 0x69, 0x1C, tensPosition.values, 7);
        if (effect) {
            stateTens = effect + 0x114;
            *(unsigned short*)(stateTens + 0x2C) = *(unsigned short*)(work + 0x98);
            *(float*)(effect + 0x98) = lbl_8020144C[0];
            effect[0xA5] = 3;
            *(short*)(stateTens + 0x26) = *(short*)(work + 0x9E);
            *(short*)(stateTens + 0x2A) = 3;
            *(float*)(effect + 0x58) = lbl_80201450[0];
            *(unsigned char**)(work + 0xC0) = effect;
            *(float*)(stateTens + 0x34) = lbl_8020145C[0];
            *(DigitPosition4F44*)(stateTens + 0x18) = velocity;
            *(float*)(stateTens + 0x18) += lbl_80201460[0];
            *(unsigned char**)(work + 0xC4) = effect;
        }
        effect = fn_800C5228(*(short*)(work + 0xA0) + 0x69, 0x1D, unitsPosition.values, 6);
        if (effect) {
            stateUnits = effect + 0x114;
            *(unsigned short*)(stateUnits + 0x2C) = *(unsigned short*)(work + 0x98);
            *(short*)(stateUnits + 0x26) = *(short*)(work + 0xA0);
            *(float*)(effect + 0x98) = lbl_8020144C[0];
            effect[0xA5] = 3;
            *(short*)(stateUnits + 0x2A) = 0;
            *(float*)(effect + 0x58) = lbl_80201450[0];
            *(unsigned char**)(work + 0xC4) = effect;
            *(float*)(stateUnits + 0x34) = lbl_80201464[0];
            *(DigitPosition4F44*)(stateUnits + 0x18) = velocity;
            *(float*)(stateUnits + 0x18) += lbl_80201468[0];
            *(unsigned char**)(work + 0xC8) = effect;
        }
        work[0x92]++;
        *(unsigned int*)(work + 0xBC) |= 1;
        break;
    }
    case 1: {
        unsigned char* context = lbl_803381B0;
        *(short*)(work + 0xB4) = ((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)];
        *(short*)(work + 0x9C) = (short)(((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 1000) / 100;
        *(short*)(work + 0x9E) = (short)(((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 100) / 10;
        *(short*)(work + 0xA0) = ((StageTimers4F44*)work)->timers[*(signed char*)(context + 0xF1)] % 10;
        work[0x92]++;
        work[0x91]++;
        break;
    }
    }
}

typedef struct DigitPosition53EC { float values[3]; } DigitPosition53EC;

extern const DigitPosition53EC lbl_8020146C;

extern const float lbl_80201478[];

void fn_800D53EC(void* task)
{
    DigitPosition53EC position = lbl_8020146C;
    unsigned char* work = task;
    unsigned char* effect;
    unsigned char* stateHundreds;
    unsigned char* stateTens;
    unsigned char* stateUnits;
    DigitPosition53EC* destinationHundreds;
    DigitPosition53EC* destinationTens;
    DigitPosition53EC* destinationUnits;
    short hundreds, tens, units;

    hundreds = (short)(*(short*)(work + 0xB4) % 1000) / 100;
    if (*(short*)(work + 0x9C) != hundreds) {
        *(short*)(work + 0x9C) = hundreds;
        effect = fn_800C5228(hundreds + 0x69, 0x31, position.values, 8);
        if (effect) {
            destinationHundreds = (DigitPosition53EC*)(effect + 0x12C);
            stateHundreds = effect + 0x114;
            *(unsigned short*)(stateHundreds + 0x2C) = *(unsigned short*)(work + 0x98);
            effect[0xA7] = 0;
            effect[0xA5] = 5;
            *(short*)(stateHundreds + 0x26) = *(short*)(work + 0x9C);
            *destinationHundreds = position;
            *(unsigned char**)(work + 0xC0) = effect;
        }
    }
    position.values[0] += lbl_80201478[0];
    tens = (short)(*(short*)(work + 0xB4) % 100) / 10;
    if (*(short*)(work + 0x9E) != tens) {
        *(short*)(work + 0x9E) = tens;
        effect = fn_800C5228(tens + 0x69, 0x1C, position.values, 7);
        if (effect) {
            destinationTens = (DigitPosition53EC*)(effect + 0x12C);
            stateTens = effect + 0x114;
            *(unsigned short*)(stateTens + 0x2C) = *(unsigned short*)(work + 0x98);
            effect[0xA7] = 0;
            effect[0xA5] = 5;
            *(short*)(stateTens + 0x26) = *(short*)(work + 0x9E);
            *destinationTens = position;
            *(unsigned char**)(work + 0xC4) = effect;
        }
    }
    position.values[0] += lbl_80201478[0];
    units = *(short*)(work + 0xB4) % 10;
    if (*(short*)(work + 0xA0) != units) {
        *(short*)(work + 0xA0) = units;
        effect = fn_800C5228(units + 0x69, 0x1D, position.values, 6);
        if (effect) {
            destinationUnits = (DigitPosition53EC*)(effect + 0x12C);
            stateUnits = effect + 0x114;
            *(unsigned short*)(stateUnits + 0x2C) = *(unsigned short*)(work + 0x98);
            effect[0xA7] = 0;
            effect[0xA5] = 5;
            *(short*)(stateUnits + 0x26) = *(short*)(work + 0xA0);
            *destinationUnits = position;
            *(unsigned char**)(work + 0xC8) = effect;
        }
    }
}

extern void (*lbl_80221244[])(void*);

void fn_800D5664(void* task)
{
    lbl_80221244[*((unsigned char*)task + 0x90)](task);
}

extern void fn_800D640C(void);

void fn_800D569C(void* task)
{
    unsigned char* work = task;

    fn_800D640C();
    *(unsigned short*)(lbl_803381B0 + 0xAF6) = 0;
    switch (work[0x93]) {
    case 0:
        work[0x90] = 1;
        break;
    case 1:
        work[0x90] = 2;
        break;
    case 2:
        work[0x90] = 3;
        break;
    }
}

extern unsigned char lbl_802C6280[];

extern signed char fn_800D61AC(void);

extern void fn_800D5A94(void);

extern int fn_800D67D8(void*);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_800E2A5C(int);

extern void* memset_like();

void fn_800D5714(void* task)
{
    unsigned char* work = task;
    unsigned char* state = lbl_803381B0 + 0xC20;
    unsigned char* actor = lbl_802C6280;

    if (work[0x91] != 0 && fn_800D61AC() > 0 && work[0x91] != 6) {
        work[0x91] = 5;
    }
    switch (work[0x91]) {
    case 0:
        *(unsigned int*)(actor + 0x7A8) |= 0x10000010;
        *(short*)(actor + 0x111A) = 60;
        fn_800D5A94();
        work[0x91]++;
        break;
    case 1:
        *(int*)(work + 0xB8) = fn_800E28FC(0x04000000, 0, 0x80, 5, 0);
        *(short*)(work + 0xA2) = 10;
        work[0x91]++;
        break;
    case 2:
        if (--*(short*)(work + 0xA2) >= 0) break;
        *(short*)(work + 0xA2) = 60;
        work[0x91]++;
    case 3:
        if (--*(short*)(work + 0xA2) < 0) {
            work[0x92] = 0;
            work[0x91]++;
        }
        break;
    case 4:
        if (fn_800D67D8(work)) work[0x91]++;
        break;
    case 5:
        {
            unsigned char* context = lbl_803381B0;
            *(int*)(context + 0xF8) += *(short*)(state + 0x1A) + *(short*)(state + 0x1C);
            *(unsigned int*)(context + 0xA8C) |= 0x04000000;
            *(unsigned int*)(context + 0xA70) |= 0x400;
            *(unsigned int*)(context + 0xA74) &= ~0x04000000;
        }
        fn_800E2A5C(*(int*)(work + 0xB8));
        fn_800E28FC(0x14000000, 0x80, 0, 10, 0);
        work[0x91]++;
        break;
    case 6:
        memset_like(work, 0, 0x120);
        break;
    }
}

void fn_800D58F0(void* task)
{
    unsigned char* work = task;
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800D5D38(void);
    extern void* memset_like();

    switch (work[0x91]) {
    case 0:
        *(int*)(work + 0xB8) = fn_800E28FC(0x04000000, 0, 0x80, 5, 0);
        fn_800D5D38();
        work[0x91] = 1;
        *(short*)(work + 0x9C) = 60;
        break;
    case 1:
        if (--*(short*)(work + 0x9C) < 0) {
            fn_800E2A5C(*(int*)(work + 0xB8));
            fn_800E28FC(0x14000000, 0x80, 0, 10, 0);
            work[0x91] = 2;
        }
        break;
    case 2:
        memset_like(work, 0, 0x120);
        break;
    }
}

void fn_800D59C8(void* task)
{
    unsigned char* work = task;
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800D5D38(void);
    extern void* memset_like();

    switch (work[0x91]) {
    case 0:
        fn_80129D10(0, 0xBE);
        *(int*)(work + 0xB8) = fn_800E28FC(0x04000000, 0, -1, 100, 0);
        fn_800D5D38();
        work[0x91] = 1;
        break;
    case 1:
        if (fn_800E2A20(*(unsigned int*)(work + 0xB8))) {
            work[0x91] = 2;
        }
        break;
    case 2:
        *(unsigned int*)(lbl_803381B0 + 0xA70) |= 0x4000;
        work[0x91] = 2;
        memset_like(work, 0, 0x120);
        break;
    }
}

typedef struct StagePosition5D38 { float values[3]; } StagePosition5D38;

typedef struct EffectCodes5A94 { int values[9]; } EffectCodes5A94;

extern const StagePosition5D38 lbl_80201480;

extern const StagePosition5D38 lbl_8020148C;

extern const EffectCodes5A94 lbl_80201498;

extern const float lbl_802014BC[];

extern const float lbl_802014C0[];

extern const float lbl_802014C4[];

extern const float lbl_802014C8[];

extern const float lbl_802014CC[];

extern const float lbl_802014D0[];

extern const float lbl_802014D4[];

extern const float lbl_802014D8[];

extern const float lbl_802014DC[];

void fn_800D5A94(void)
{
    StagePosition5D38 position = lbl_80201480;
    StagePosition5D38 second = lbl_8020148C;
    EffectCodes5A94 codes = lbl_80201498;
    int row, i;
    unsigned char* effect;
    unsigned char* state;

    for (row = 0; row <= 0; row++) {
        for (i = 0; i <= 8; i++) {
            if (row == 0) {
                position.values[0] += lbl_802014BC[0];
                if (codes.values[i] == 0xB6) position.values[0] -= lbl_802014C0[0];
                if (i != 0 && codes.values[i - 1] == 0xB6) position.values[0] -= lbl_802014C0[0];
                effect = fn_800C5228(codes.values[i], 0x2A, position.values, (unsigned short)(21 - i));
            } else {
                second.values[0] += lbl_802014C4[0];
                effect = fn_800C5228(codes.values[i], 0x2A, second.values, (unsigned short)(21 - i));
            }
            if (effect) {
                state = effect + 0x114;
                *(float*)(effect + 0x98) = lbl_802014C8[0];
                *(float*)(state + 0x14) = lbl_802014CC[0];
                *(short*)(state + 0x34) = 10;
                *(short*)(state + 0x36) = 20 + i * 2;
                *(float*)(state + 0x18) = lbl_802014D0[0];
                *(float*)(state + 0x1C) = lbl_802014D4[0];
                *(short*)(state + 0x3A) = 0;
                *(float*)(state + 0x20) = lbl_802014D8[0];
                effect[0xA5] = 3;
                *(unsigned int*)(effect + 0xD0) |= 0x4000;
                if (row == 0 && i == 0) effect[0xCA] = 1;
                *(float*)(effect + 0xB4) = lbl_802014DC[0];
                *(float*)(effect + 0xB0) = lbl_802014DC[0];
                *(float*)(effect + 0xA8) = lbl_802014DC[0];
            }
        }
    }
}


typedef struct StageCodes5D38 { int values[9]; } StageCodes5D38;

extern const StagePosition5D38 lbl_80201480;

extern const StageCodes5D38 lbl_802014E0;

extern const StagePosition5D38 lbl_80201504;

extern float fn_8019D6A4(void);

void fn_800D5D38(void)
{
    StagePosition5D38 position = lbl_80201480;
    StageCodes5D38 codes = lbl_802014E0;
    StagePosition5D38 velocity = lbl_80201504;
    int i;
    unsigned char* effect;
    unsigned char* state;

    for (i = 0; i < 8; i++) {
        position.values[0] += 56.0f;
        if (codes.values[i] == 0xB6) position.values[0] -= 12.0f;
        if (i != 0 && codes.values[i - 1] == 0xB6) position.values[0] -= 12.0f;
        if (i == 4) position.values[0] += 35.0f;
        if (i == 5) position.values[0] += 20.0f;
        if (i == 6) position.values[0] -= 20.0f;
        effect = fn_800C5228(codes.values[i], 0x2A, position.values, (unsigned short)(21 - i));
        if (effect) {
            state = effect + 0x114;
            *(float*)(effect + 0x98) = 6.0f;
            *(float*)(state + 0x14) = 2.0f;
            *(float*)(effect + 0xAC) = *(float*)(effect + 0xB0) = *(float*)(effect + 0xB4) = 1.0f;
            *(float*)(effect + 0x230) = velocity.values[0];
            *(float*)(effect + 0x234) = velocity.values[1];
            *(float*)(effect + 0x7C) = 0.0f;
            *(short*)(state + 0x34) = 10;
            *(short*)(state + 0x36) = fn_8019D6A4() * 50.0f + 20.0f;
            *(short*)(state + 0x3A) = fn_8019D6A4() * 20.0f;
            effect[0xA5] = 4;
            *(unsigned int*)(effect + 0xD0) |= 0x4000;
        }
    }
}

extern void (*lbl_80221254[])(void*);

extern void fn_800D5664(void*);

typedef struct StageBlocked5FC4 {
    unsigned char pad0[0x144];
    unsigned int bits[1024];
} StageBlocked5FC4;

typedef struct StageTriggers5FC4 {
    unsigned char pad0[0xAB0];
    unsigned int bits[2048];
} StageTriggers5FC4;

typedef struct StagePending5FC4 {
    unsigned char pad0[0xC5C];
    unsigned int bits[1024];
} StagePending5FC4;

void fn_800D5FC4(void)
{
    unsigned char* task;
    unsigned char* special = lbl_803381B0 + 0xB00;
    int activate;
    short i;
    signed char result;

    i = 0;
    activate = 0;
    result = -1;

    if (*(unsigned int*)(lbl_803381B0 + 0xA70) & 0x8000) return;
    for (task = *(unsigned char**)(lbl_803381B0 + 0x30);
         task < *(unsigned char**)(lbl_803381B0 + 0x30) + *(unsigned int*)(lbl_803381B0 + 0x64) * 0x120;
         task += 0x120, i++) {
        if (*(unsigned int*)(task + 0xBC) & 2) continue;
        if ((*(unsigned int*)(task + 0x8C) & 3) == 3) {
            lbl_80221254[task[0x94]](task);
            result = *(signed char*)(task + 0x99);
        } else if (task[0x94] != 0 &&
                   !(((StageBlocked5FC4*)lbl_803381B0)->bits[i >> 5] & (0x80000000U >> (i & 31)))) {
            int bit = *(unsigned short*)(task + 0xE0);
            if ((unsigned short)bit != 0xFFFF &&
                (((StageTriggers5FC4*)lbl_803381B0)->bits[(unsigned short)bit >> 5] & (0x80000000U >> (bit & 31)))) {
                activate = 1;
            }
            if (((StagePending5FC4*)lbl_803381B0)->bits[i >> 5] & (0x80000000U >> (i & 31))) {
                activate = 1;
            }
            if (activate) {
                unsigned char* context = lbl_803381B0;
                *(unsigned int*)(context + 0xA70) &= ~0x400;
                *(unsigned int*)(context + 0xA74) |= 0x04000000;
                *(unsigned int*)(task + 0x8C) |= 3;
                if (task[0x95] != 1) {
                    *(unsigned short*)(task + 0xB6) = *(unsigned short*)(context + 0xAF6);
                    ++*(unsigned short*)(context + 0xAF6);
                }
                activate = 0;
            }
        }
    }
    /* Keep the original comparison even though both arms store the result. */
    if (result != -1) {
        lbl_803381B0[0xAF4] = result;
    } else {
        lbl_803381B0[0xAF4] = result;
    }
    if ((*(unsigned int*)(special + 0x8C) & 3) == 3) {
        fn_800D5664(special);
    }
}

signed char fn_800D61AC(void)
{
    signed char count = 0;
    short i;
    short limit = *(short*)(lbl_803381B0 + 0x66);

    for (i = 0; i < limit; i++) {
        unsigned char* task = i * 0x120 + *(unsigned char**)(lbl_803381B0 + 0x30);
        if ((*(unsigned int*)(task + 0x8C) & 3) == 3) {
            count++;
        }
    }
    return count;
}

unsigned char* fn_800D6204(int id)
{
    short i;
    short limit = *(short*)(lbl_803381B0 + 0x66);

    for (i = 0; i < limit; i++) {
        unsigned char* task = i * 0x120 + *(unsigned char**)(lbl_803381B0 + 0x30);
        if ((*(unsigned int*)(task + 0x8C) & 3) == 3) {
            if (task[0x94] == id) {
                return task;
            }
        }
    }
    return 0;
}

typedef struct StageTask6264 {
    unsigned char pad0[0x8C];
    unsigned int flags;
    unsigned char pad90[0x26];
    short counter;
    unsigned char padb8[0x68];
} StageTask6264;

typedef struct StageContext6264 {
    unsigned char pad0[0x30];
    StageTask6264* tasks;
    unsigned char pad34[0x32];
    short count;
} StageContext6264;

int fn_800D6264(int threshold)
{
    short i;
    short limit = ((StageContext6264*)lbl_803381B0)->count;

    for (i = 0; i < limit; i++) {
        StageTask6264* task = &((StageContext6264*)lbl_803381B0)->tasks[i];
        if ((task->flags & 3) == 3) {
            if (task->counter > threshold) {
                --task->counter;
                if (task->counter < 0) {
                    task->counter = 0;
                }
            }
        }
    }
    return 0;
}

int fn_800D62E0(short first, short second)
{
    unsigned char* state = lbl_803381B0 + 0xC20;
    extern void* memset_like();
    extern int fn_80192A6C(void);

    memset_like(state, 0, 0x30);
    *(short*)(state + 0x1E) = first;
    *(short*)(state + 0x20) = second;
    if (lbl_803381B0[0xF1] == 3) {
        *(short*)(state + 0x20) *= 1.5f;
    }
    if (fn_80192A6C() == 1) {
        *(short*)(state + 0x20) *= 1.5f;
    }
    {
        unsigned char* context = lbl_803381B0;
        *(int*)(state + 0x2C) = 0;
        *(int*)(state + 0x24) = *(int*)(context + 0xF8);
        state[0x15] = context[0xAF4];
        *(int*)(state + 8) = 0;
    }
    return 0;
}

extern void fn_800D7464(void);

extern const float lbl_80201550[], lbl_80201554[], lbl_80201558[], lbl_8020155C[];

extern const float lbl_80201560[], lbl_80201564[], lbl_80201568[], lbl_80201578[];

extern const double lbl_80201570[];

union StageBonusPair640C {
    unsigned short word;
    struct { unsigned char first, second; } halves;
};

union StageRewardUnion640C {
    unsigned int word;
    struct { unsigned short first, second; } halves;
};

extern union StageRewardUnion640C lbl_802212A4[][5];

extern union StageRewardUnion640C lbl_8022136C[];

typedef struct StageBonus640C {
    unsigned char pad[0x804];
    union StageBonusPair640C bonus[14][16];
} StageBonus640C;

typedef struct StageHistory640C {
    unsigned char pad[0x56];
    unsigned char grades[34];
} StageHistory640C;

typedef struct StageBits640C {
    unsigned char pad[0x78];
    unsigned int bits[4];
} StageBits640C;

void fn_800D640C(void)
{
    unsigned char* context = lbl_803381B0;
    unsigned char* state = context + 0xC20;
    unsigned char* record = context + 0x780;
    float percentage;
    float total;
    float average;
    short difference;
    int rounded;

    fn_800D7464();
    *(int*)(state + 0) = *(int*)(lbl_803381B0 + 0xF8) - *(int*)(state + 0x24);
    percentage = (float)(*(int*)(state + 0) * 100 / *(short*)(state + 0x1E));
    if (percentage >= lbl_80201550[0]) state[0x10] = 0;
    else if (percentage >= lbl_80201554[0]) state[0x10] = 1;
    else if (percentage >= lbl_80201558[0]) state[0x10] = 2;
    else if (percentage >= lbl_8020155C[0]) state[0x10] = 3;
    else state[0x10] = 4;

    if (*(int*)(state + 8) <= 0) state[0x12] = 0;
    else if (*(int*)(state + 8) <= 2) state[0x12] = 1;
    else if (*(int*)(state + 8) <= 5) state[0x12] = 2;
    else if (*(int*)(state + 8) <= 10) state[0x12] = 3;
    else state[0x12] = 4;
    state[0x12] += ((StageBonus640C*)lbl_803381B0)->bonus
        [*(signed char*)(lbl_803381B0 + 0xC8D)]
        [*(signed char*)(lbl_803381B0 + 0xAF4)].halves.second;
    if (state[0x12] >= 4) state[0x12] = 4;

    *(unsigned int*)(state + 4) = *(unsigned int*)(state + 0x2C) / 60;
    difference = *(short*)(state + 6) - *(short*)(state + 0x20);
    if (difference < 0) difference = 0;
    percentage = (float)(difference * 100 / *(short*)(state + 0x20));
    if (percentage <= lbl_80201560[0]) state[0x11] = 0;
    else if (percentage <= lbl_80201564[0]) state[0x11] = 1;
    else if (percentage <= lbl_8020155C[0]) state[0x11] = 2;
    else if (percentage <= lbl_80201558[0]) state[0x11] = 3;
    else state[0x11] = 4;

    total = (float)(state[0x10] + state[0x11] + state[0x12]);
    average = total / lbl_80201568[0];
    rounded = (int)average;
    if (average - (float)rounded >= lbl_80201570[0]) rounded++;
    state[0x13] = rounded;
    if (total <= lbl_80201578[0]) {
        ((StageBits640C*)record)->bits[*(signed char*)(record + 0x7C) >> 5] |=
            0x80000000U >> (record[0x7C] & 31);
        state[0x14] = 1;
    } else state[0x14] = 0;
    {
        unsigned char* current = lbl_803381B0;
        *(short*)(state + 0x1A) = lbl_802212A4
            [*(signed char*)(current + 0xC8C)][state[0x13]].halves.second;
        if (state[0x12] == 0 && state[0x16] == 0) {
            *(short*)(state + 0x1C) = lbl_8022136C
                [*(signed char*)(current + 0xC8C)].halves.second;
        } else {
            *(short*)(state + 0x1C) = 0;
        }
    }
    ((StageHistory640C*)record)->grades[*(signed char*)(record + 0x7C)] = state[0x13];
    record[0x7C]++;
}

extern void* fn_800D6CE4(int, int, int, int, float);

extern void fn_800D6DDC(int, int, int, int, float, int);

extern int lbl_80221394[], lbl_802213A0[], lbl_802213B4[], lbl_802213C8[], lbl_802213DC[];

extern unsigned int lbl_8026E954[];

int fn_800D67D8(void* task)
{
    unsigned char* work = task;
    unsigned char* context = lbl_803381B0;
    unsigned char* state = context + 0xC20;
    short i;
    short y;
    unsigned char* effect;
    int code;
    switch (work[0x92]) {
    case 0:
        *(unsigned int*)(context + 0xA8C) &= ~0x04000000U;
        for (i = 0; i < 3; i++) {
            fn_800D6CE4(-232, (short)(i * 32.0f + 128.0f), 1, lbl_80221394[i], 1.5f);
            if (i == 2) fn_800D6CE4(-83, 118, 1, lbl_802213A0[state[0x10]], 0.8f);
            if (i == 1) fn_800D6CE4(-83, 150, 1, lbl_802213A0[state[0x12]], 0.8f);
            if (i == 0) fn_800D6CE4(-83, 182, 1, lbl_802213A0[state[0x11]], 0.8f);
        }
        effect = fn_800D6CE4(-232, (short)(i * 32.0f + 128.0f), 1, 172, 1.5f);
        if (effect) *(float*)(effect + 0x90) = 1.5f;
        y = i * 32.0f + 128.0f + 10.5f;
        fn_800D6CE4(-232, y, 1, 170, 1.5f);
        fn_800D6CE4(-73, y, 1, 194, 0.5f);
        fn_800D6CE4(-50, y, 1, 171, 1.5f);
        {
            /* Keep the original scale/value load order under ProDG. */
            register float scale asm("fr1") = 1.5f;
            fn_800D6DDC(-29, y, 1, *(short*)(state + 0x1A), 1.5f, 0);
        }
        i++;
        if (*(short*)(state + 0x1C) != 0) {
            y = i * 32.0f + 128.0f + 10.5f;
            fn_800D6CE4(-232, y, 1, 123, 1.5f);
            fn_800D6CE4(-73, y, 1, 194, 0.5f);
            fn_800D6CE4(-50, y, 1, 171, 1.5f);
            {
                /* Keep the original scale/value load order under ProDG. */
                register float scale asm("fr1") = 1.5f;
                fn_800D6DDC(-29, y, 1, *(short*)(state + 0x1C), 1.5f, 0);
            }
        }
        *(short*)(work + 0xA2) = 0;
        work[0x92]++;
        break;
    case 1:
        if (++*(short*)(work + 0xA2) > 30) {
            if (state[0x14]) code = 366;
            else code = lbl_802213A0[state[0x13]];
            fn_800D6CE4(280, 100, 0, 126, 1.8f);
            fn_800D6CE4(348, 100, 0, 174, 1.8f);
            fn_800D6CE4(280, 136, 2, code, 1.5f);
            fn_800D6CE4((short)(lbl_802213C8[state[0x13]] + 349.0f),
                (short)(lbl_802213DC[state[0x13]] + 187.0f),
                0, lbl_802213B4[state[0x13]], 1.5f);
            work[0x92]++;
        }
        break;
    case 2:
        if (lbl_8026E954[0] & 0xC10) return 1;
        ++*(short*)(work + 0xA2);
        if (*(unsigned int*)(context + 0xA70) & 0x08000000) {
            if (*(short*)(work + 0xA2) > 120) return 1;
        } else {
            if (*(short*)(work + 0xA2) > 240) return 1;
        }
        break;
    }
    return 0;
}

void *fn_800D6CE4(int x, int y, int group, int code, float scale)
{
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    unsigned char *effect;

    position[0] = x;
    position[1] = y;
    position[2] = 0.0f;
    effect = fn_800C5228(code, 0x22, position, 3);
    if (effect) {
        *(unsigned int *)(effect + 0x22C) |= 0x40000;
        *(unsigned int *)(effect + 0xD0) |= 0x20;
        effect[0xCA] = group;
        fn_800C52FC(effect, 0, 0xFE, 0x10, 1.0f, 0, scale, 0.0f, 0.0f);
    }
    return effect;
}

void fn_800D6DDC(int x, int y, int group, int value, float scale, int flags)
{
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    unsigned char ten_thousands, thousands, hundreds, tens, units;
    short i;
    short column;
    int negative;
    unsigned char *effect;

    if (value < 0) {
        value = -value;
        negative = 1;
    } else negative = 0;
    if (value > 99999) value = 99999;
    ten_thousands = value / 10000;
    value %= 10000;
    thousands = value / 1000;
    value %= 1000;
    hundreds = value / 100;
    value %= 100;
    tens = value / 10;
    units = value % 10;
    value = hundreds;
    column = -1;
    if (negative) {
        position[0] = x + column * 24.0f;
        position[1] = y;
        position[2] = 0.0f;
        effect = fn_800C5228(0x76, 0x22, position, 3);
        if (effect) {
            *(unsigned int *)(effect + 0x22C) |= 0x40000;
            *(unsigned int *)(effect + 0xD0) |= 0x20;
            effect[0xCA] = group;
            fn_800C52FC(effect, 0, 0xFE, 0x10, 1.0f, 0, scale * 0.5f, 0.0f, 0.0f);
        }
    }
    column = 0;
    for (i = 0; i < 5; i++) {
        position[0] = x + column * 24.0f;
        position[1] = y;
        position[2] = 0.0f;
        switch (i) {
        case 0:
            value = ten_thousands;
            if (value == 0) {
                if (flags == 0x80) column++;
                continue;
            }
            column++;
            break;
        case 1:
            value = thousands;
            if (ten_thousands == 0 && thousands == 0) continue;
            column++;
            break;
        case 2:
            value = hundreds;
            if (ten_thousands == 0 && thousands == 0 && hundreds == 0) continue;
            column++;
            break;
        case 3:
            value = tens;
            if (ten_thousands == 0 && thousands == 0 && hundreds == 0 && value == 0) continue;
            column++;
            break;
        case 4:
            value = units;
            column++;
            break;
        }
        if (value < 0) value = 0;
        if (value > 9) value = 9;
        effect = fn_800C5228(value + 0x7F, 0x22, position, 3);
        if (effect) {
            *(unsigned int *)(effect + 0x22C) |= 0x40000;
            *(unsigned int *)(effect + 0xD0) |= 0x20;
            effect[0xCA] = group;
            fn_800C52FC(effect, 0, 0xFE, 0x10, 1.0f, 0, scale * 0.5f, 0.0f, 0.0f);
        }
    }
}

void fn_800D71D0(int x, int y, int group, int value, int skip_zero, float scale)
{
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    unsigned char tens = value / 10;
    unsigned char units = value % 10;
    short i;
    short column = 0;
    for (i = 0; i < 2; i++) {
        unsigned char *effect;
        position[0] = x + column * 24.0f;
        position[1] = y;
        position[2] = 0.0f;
        switch (i) {
        case 0:
            value = tens;
            column++;
            if (skip_zero && tens == 0) continue;
            break;
        case 1:
            value = units;
            column++;
            break;
        }
        if (value < 0) value = 0;
        if (value > 9) value = 9;
        effect = fn_800C5228(value + 0x7f, 0x22, position, 3);
        if (effect) {
            *(unsigned int *)(effect + 0xd0) |= 0x20;
            effect[0xca] = group;
            fn_800C52FC(effect, 0, 0xfe, 0x10, 1.0f, 0, scale * 0.5f, 0.0f, 0.0f);
        }
    }
}

void fn_800D73B8(int event)
{
    unsigned char* state = lbl_803381B0 + 0xC20;
    if (event == 0) {
        state[0x16] = 1;
        ++*(int*)(state + 8);
    }
    if (event == 7) {
        --*(int*)(state + 8);
    }
    if (*(int*)(state + 8) < 0) {
        *(int*)(state + 8) = 0;
    }
    if (*(int*)(state + 8) > 30000) {
        *(int*)(state + 8) = 30000;
    }
}

extern unsigned char* lbl_803381B0;

typedef struct StageCounterContext {
    unsigned char pad0[0x804];
    unsigned short counters[14][16];
    unsigned short count;
    unsigned char pad9c6[0xAF4 - 0x9C6];
    signed char column;
    unsigned char padaf5[0xC8D - 0xAF5];
    signed char row;
} StageCounterContext;

void fn_800D741C(void)
{
    StageCounterContext* context = (StageCounterContext*)lbl_803381B0;
    int column;

    ++context->count;
    column = context->column;
    if (column != -1) {
        ++context->counters[context->row][column];
    }
}

extern unsigned char lbl_802C6280[];
extern void fn_800FA4D4(void *actor, int arg1);
extern void fn_800FA4B4(void *actor);

void fn_800D7464(void) {
    unsigned char *actor = lbl_802C6280;

    *(unsigned short *)(actor + 0x28F6) = 1;
    fn_800FA4D4(actor, 0);
    fn_800FA4B4(actor);
}

extern unsigned char* lbl_803381B0;

void fn_800D74AC(void)
{
    short column;
    short row;
    unsigned char* table = lbl_803381B0 + 0x730;

    for (column = 0; column < 10; column++) {
        for (row = 0; row < 4; row++) {
            int offset = column;
            offset += row * 10;
            table[offset] = 5;
        }
    }
}

extern unsigned char* lbl_803381B0;
extern void fn_800D5FC4(void);

void fn_800D74F0(void)
{
    if ((*(unsigned int*)(lbl_803381B0 + 0xA80) & 0x10) == 0) {
        fn_800D5FC4();
    }
}

typedef struct StageEntryList7520 {
    signed char count;
    unsigned char* entries;
} StageEntryList7520;

extern StageEntryList7520* lbl_80222D38[][7];
extern void* memset_like(void*, int, unsigned int);
extern void* fn_8019CFE4(void*);

void fn_800D7520(void)
{
    StageEntryList7520* list = lbl_80222D38[*(signed char*)(lbl_803381B0 + 0xC8C)][*(signed char*)(lbl_803381B0 + 0xC8D)];
    signed char count = 0;
    signed char i;
    unsigned char* entry;

    memset_like(*(void**)(lbl_803381B0 + 0x30), 0, *(unsigned int*)(lbl_803381B0 + 0x64) * 0x120);
    *(int*)(lbl_803381B0 + 0xC5C) = count;
    if (list != 0) {
        count = list->count;
        entry = list->entries;
        for (i = 0; i < count; i++, entry += 0x4C) {
            fn_8019CFE4(entry);
        }
    }
}

extern unsigned char* lbl_803381B0;
typedef struct StageTask75D4 {
    unsigned char pad0[0xD6];
    short counters[4];
    unsigned char padDE[0x42];
} StageTask75D4;

void fn_800D75D4(int id)
{
    unsigned char* task = *(unsigned char**)(lbl_803381B0 + 0x30);

    for (; task < *(unsigned char**)(lbl_803381B0 + 0x30) + *(unsigned int*)(lbl_803381B0 + 0x64) * 0x120; task += 0x120) {
        if ((*(unsigned int*)(task + 0x8C) & 3) == 3 && task[0x94] == id) {
            if (*(unsigned int*)(task + 0xBC) & 1) {
                --*(short*)(task + 0xB4);
                if (*(short*)(task + 0xB4) <= 0) {
                    *(short*)(task + 0xB4) = 0;
                    task[0x90] = 2;
                }
            } else {
                --((StageTask75D4*)task)->counters[*(signed char*)(lbl_803381B0 + 0xF1)];
            }
        }
    }
}

int fn_800D7698(int id)
{
    unsigned char* task = *(unsigned char**)(lbl_803381B0 + 0x30);

    for (; task < *(unsigned char**)(lbl_803381B0 + 0x30) + *(unsigned int*)(lbl_803381B0 + 0x64) * 0x120; task += 0x120) {
        if ((*(unsigned int*)(task + 0x8C) & 3) == 3 &&
            task[0x94] == id &&
            (*(unsigned int*)(task + 0xBC) & 1)) {
            return *(short*)(task + 0xB4);
        }
    }
    return -1;
}

typedef struct StageBoundaryTemplate7704 {
    unsigned int prefix[3];
    float extent;
    unsigned int suffix[10];
} StageBoundaryTemplate7704;

extern const StageBoundaryTemplate7704 lbl_802015F0;

extern const float lbl_80201628[];

extern const float lbl_8020162C[];

extern const float lbl_80201630[];

extern const float lbl_80201634[];

void fn_800D7704(void* first, void* second, int firstFlags, int secondFlags)
{
    StageBoundaryTemplate7704 template = lbl_802015F0;
    float* a = first;
    float* b = second;
    unsigned char* object;
    unsigned char* child;

    if (b[2] != lbl_80201628[0]) {
        if (secondFlags & 2) {
            object = fn_800F47C8(-1, 0x40003, 0xFE, 0, lbl_8020162C[0], 255,
                b[0], b[1], b[2], 0x202, 0);
        } else {
            object = fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_80201628[0], 255,
                b[0], b[1] + lbl_80201630[0], b[2], 0x202, 0);
        }
        if (object) {
            if (secondFlags & 2) template.extent = lbl_80201634[0];
            fn_800DD9A0(object, &template);
            *(unsigned int*)(object + 0x8C) |= 0x18040;
            if (secondFlags) {
                *(void**)(object + 0x780) = fn_8000583C(0x40000000,
                    b[2] - 200.0f, 1000.0f, 1000.0f,
                    b[1] + 30000.0f, b[1] + -30000.0f);
            }
            *(int*)(lbl_803381B0 + 0xC6C) = *(unsigned short*)(object + 0x98);
            child = *(unsigned char**)(object + 0x304);
            if (child) child[5] = 1;
        }
    }
    if (a[2] != lbl_80201628[0]) {
        if (firstFlags & 2) {
            object = fn_800F47C8(-1, 0x40003, 0xFE, 0, lbl_80201628[0], 255,
                a[0], a[1], a[2], 0x202, 0);
        } else {
            object = fn_800F47C8(-1, 0x40003, 0x5A, 0, lbl_8020162C[0], 255,
                a[0], a[1] + lbl_80201630[0], a[2], 0x202, 0);
        }
        if (object) {
            if (firstFlags & 2) template.extent = lbl_80201634[0];
            fn_800DD9A0(object, &template);
            *(unsigned int*)(object + 0x8C) |= 0x18040;
            if (firstFlags) {
                *(void**)(object + 0x780) = fn_8000583C(0x80000000,
                    a[2] + 200.0f, 1000.0f, 1000.0f,
                    a[1] + 30000.0f, a[1] + -30000.0f);
            }
            *(int*)(lbl_803381B0 + 0xC70) = *(unsigned short*)(object + 0x98);
            child = *(unsigned char**)(object + 0x304);
            if (child) child[5] = 1;
        }
    }
}

extern void fn_8019CD98(void* entry);

extern void fn_8019C7CC(void* object);

void fn_800D79D8(void)
{
    unsigned char* first = *(unsigned char**)(lbl_803381B0 + 8) + *(int*)(lbl_803381B0 + 0xC6C) * 0xA88;
    unsigned char* second = *(unsigned char**)(lbl_803381B0 + 8) + *(int*)(lbl_803381B0 + 0xC70) * 0xA88;

    if (first[0x94] == 0x5A) {
        fn_8019CD98(*(void**)(first + 0x780));
        fn_8019C7CC(first);
    }
    if (second[0x94] == 0x5A) {
        fn_8019CD98(*(void**)(second + 0x780));
        fn_8019C7CC(second);
    }
}

typedef union StageScale7A54 { unsigned char* pointer; float value; } StageScale7A54;

typedef struct StagePosition7A54 { float values[3]; } StagePosition7A54;

typedef struct StageSounds7A54 { int values[7]; } StageSounds7A54;

extern const StagePosition7A54 lbl_80201648;

extern const StageSounds7A54 lbl_80201654;

extern const float lbl_80201670[], lbl_80201674[], lbl_80201678[], lbl_80201688[];

extern void fn_8012A1C0(int);

extern int fn_8012A200(int);

extern void fn_8012A0E4(int, int);

extern int fn_80129D10(int, int);

extern void fn_8019CAC0(void*);

int fn_800D7A54(void* task)
{
    StagePosition7A54 position __attribute__((aligned(8))) = lbl_80201648;
    unsigned char* work = task;
    unsigned char* context = lbl_803381B0;
    unsigned char* special = context + 0xDF20;
    unsigned char* effect = *(unsigned char**)(context + 0x52488);
    StageSounds7A54 sounds __attribute__((aligned(8))) = lbl_80201654;

    switch (work[0x93]) {
    case 0:
        *(unsigned int*)(context + 0xA80) |= 0xF8000;
        fn_8012A1C0(0);
        work[0x93]++;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, sounds.values[*(signed char*)(lbl_803381B0 + 0xC8C)]);
            effect = fn_800C5228(*(signed char*)(lbl_803381B0 + 0xC8C) + 0x4A3, 0, position.values, 0x1B);
            if (effect) {
                *(unsigned int*)(effect + 0x22C) |= 0x20000;
                *(unsigned int*)(effect + 0xD0) |= 0x1000;
                {
                    register unsigned char* state asm("r9");
                    ((StageScale7A54*)(effect + 0x98))->value = lbl_80201670[0];
                    state = lbl_803381B0;
                    *(unsigned int*)special |= 1;
                    *(StagePosition7A54*)(special + 4) = position;
                    *(unsigned char**)(state + 0x52488) = effect;
                    *(short*)(work + 0x9C) = 530;
                    work[0x93]++;
                }
            }
        }
        break;
    case 2:
        if (*(short*)(work + 0x9C) <= 439) {
            if (*(float*)(effect + 0x98) <= lbl_80201674[0]) {
                *(unsigned int*)(context + 0xA98) |= 0x100;
                *(unsigned int*)(effect + 0xD0) &= ~0x1000U;
                *(float*)(work + 0xBC) += lbl_80201678[0];
                *(float*)(effect + 0x98) += *(float*)(work + 0xBC);
            } else {
                *(float*)(effect + 0x98) = lbl_80201674[0];
                *(unsigned int*)(context + 0xA80) &= ~0x8000U;
                *(unsigned int*)(context + 0xA98) &= ~0x100U;
                *(unsigned int*)special &= ~1U;
                work[0x93]++;
            }
        }
        if (lbl_803381B0[0xDFF0] == 0) lbl_803381B0[0xDFF0] = 4;
        else lbl_803381B0[0xDFF0] = 0;
    case 3:
        --*(short*)(work + 0x9C);
        if (*(short*)(work + 0x9C) < 0) {
            *(short*)(work + 0x9C) = 20;
            fn_80129D10(0, 0x8C);
            *(unsigned int*)(effect + 0x10C) = 0x1040100;
            *(float*)(work + 0xA8) = *(float*)(effect + 0xB4) / (float)(*(short*)(work + 0x9C) / 2);
            work[0x93]++;
        }
        break;
    case 4:
        if (context[0xDFF6] == 0) {
            context[0xDFF6] = 4;
            *(unsigned int*)(lbl_803381B0 + 0xA98) |= 0x800000;
        } else {
            context[0xDFF6] = 0;
        }
        if (*(short*)(work + 0x9C) <= 9) {
            *(float*)(effect + 0xB4) -= *(float*)(work + 0xA8);
        }
        --*(short*)(work + 0x9C);
        if (*(short*)(work + 0x9C) < 0) {
            fn_8019CAC0(effect);
            {
                unsigned char* context = lbl_803381B0;
                *(unsigned char**)(context + 0x52488) = 0;
                *(unsigned int*)(context + 0xA98) &= ~0x800000U;
                *(unsigned int*)(context + 0xA80) &= ~0xF0000U;
                *(float*)(work + 0xA8) = lbl_80201688[0];
                *(short*)(work + 0x9C) = 0;
                *(void**)(work + 0x158) = 0;
                work[0x93]++;
                return 1;
            }
        }
        break;
    case 5:
        return 1;
    }
    return 0;
}
