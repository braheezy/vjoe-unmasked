#include "include_asm.h"

void fn_80180030(void *event)
{
    typedef struct StageFlowTriggerVector { float x, y, z; } StageFlowTriggerVector;
    struct Player { unsigned char pad[0x184]; StageFlowTriggerVector position; };
    extern const StageFlowTriggerVector lbl_8020C56C[], lbl_8020C578[];
    extern const float lbl_8020C584[], lbl_8020C588[], lbl_8020C58C[], lbl_8020C590[], lbl_8020C594[], lbl_8020C598[], lbl_8020C59C[], lbl_8020C5A0[], lbl_8020C5A4[], lbl_8020C5A8[];
    extern unsigned char *lbl_803381B0;
    extern unsigned char lbl_802C6280[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_80180668(void *, int);
    extern void fn_8018B180(unsigned int, int);
    extern void fn_80193028(StageFlowTriggerVector *, StageFlowTriggerVector *, StageFlowTriggerVector *, int);
    extern void fn_80192EDC(unsigned char *, int, unsigned int);
    StageFlowTriggerVector center = lbl_8020C56C[0];
    StageFlowTriggerVector extent = lbl_8020C578[0];
    StageFlowTriggerVector position, center_copy, extent_copy, extent_copy_alt;
    unsigned char *bytes = event;

    switch (bytes[0x91]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x20000000u) {
            if (!*(void **)(bytes + 0xD8))
                *(void **)(bytes + 0xD8) = fn_800F47C8(-1, 0x40007, 0xB3, 2, lbl_8020C584[0], 255,
                    lbl_8020C584[0], lbl_8020C588[0], lbl_8020C58C[0], 0x202, 0);
            if (!*(void **)(bytes + 0xDC))
                *(void **)(bytes + 0xDC) = fn_800F47C8(-1, 0x40007, 0xB3, 2, lbl_8020C584[0], 255,
                    lbl_8020C584[0], lbl_8020C590[0], lbl_8020C58C[0], 0x202, 0);
            if (!*(void **)(bytes + 0xE0))
                *(void **)(bytes + 0xE0) = fn_800F47C8(-1, 0x40007, 0xB3, 2, lbl_8020C584[0], 255,
                    lbl_8020C584[0], lbl_8020C594[0], lbl_8020C58C[0], 0x202, 0);
            if (!*(void **)(bytes + 0xE4))
                *(void **)(bytes + 0xE4) = fn_800F47C8(-1, 0x40007, 0xB3, 2, lbl_8020C584[0], 255,
                    lbl_8020C584[0], lbl_8020C598[0], lbl_8020C58C[0], 0x202, 0);
            if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x00200000u) {
                *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                *(short *)(bytes + 0x1A0) = 3;
                bytes[0x91] = 7;
            } else if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x00800000u) {
                *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                *(short *)(bytes + 0x1A0) = 3;
                bytes[0x91] = 7;
            } else if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x02000000u) {
                *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                *(short *)(bytes + 0x1A0) = 2;
                bytes[0x91] = 5;
            } else if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x08000000u) {
                *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
                *(short *)(bytes + 0x1A0) = 1;
                bytes[0x91] = 3;
            } else if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00100000u) {
                ++bytes[0x91];
                *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
            }
        }
        break;
    case 1:
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x08000000u) {
            fn_80180668(event, 2);
            fn_8018B180(0x200, 1);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xC60) & 0x10000000u) {
            center.y = lbl_8020C59C[0];
            position = ((struct Player *)lbl_802C6280)->position;
            center_copy = center;
            extent_copy = extent;
            fn_80193028(&position, &center_copy, &extent_copy, 0);
        }
        break;
    case 2:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00080000u) {
            fn_80180668(event, 1);
            if (bytes[0x91] == 3)
                ++*(short *)(bytes + 0x1A0);
        }
        break;
    case 3:
        fn_8018B180(0x200, 1);
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x02000000u) {
            fn_80180668(event, 2);
            fn_8018B180(0x400, 1);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xC60) & 0x04000000u) {
            center.y = lbl_8020C5A0[0];
            position = ((struct Player *)lbl_802C6280)->position;
            center_copy = center;
            extent_copy_alt = extent;
            fn_80193028(&position, &center_copy, &extent_copy_alt, 0);
        }
        break;
    case 4:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00040000u) {
            fn_80180668(event, 1);
            if (bytes[0x91] == 5)
                ++*(short *)(bytes + 0x1A0);
        }
        break;
    case 5:
        fn_8018B180(0x400, 1);
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x00800000u) {
            fn_80180668(event, 2);
            fn_8018B180(0x800, 1);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xC60) & 0x01000000u) {
            center.y = lbl_8020C5A4[0];
            position = ((struct Player *)lbl_802C6280)->position;
            center_copy = center;
            extent_copy = extent;
            fn_80193028(&position, &center_copy, &extent_copy, 0);
        }
        break;
    case 6:
        if (*(unsigned int *)(lbl_803381B0 + 0xAB0) & 0x00020000u) {
            fn_80180668(event, 1);
            if (bytes[0x91] == 7)
                ++*(short *)(bytes + 0x1A0);
        }
        break;
    case 7:
        fn_8018B180(0x800, 1);
        if (*(unsigned int *)(lbl_803381B0 + 0x144) & 0x00200000u) {
            fn_80180668(event, 2);
            fn_8018B180(0x1000, 1);
        } else if (*(unsigned int *)(lbl_803381B0 + 0xC60) & 0x00400000u) {
            center.y = lbl_8020C5A8[0];
            position = ((struct Player *)lbl_802C6280)->position;
            center_copy = center;
            extent_copy = extent;
            fn_80193028(&position, &center_copy, &extent_copy, 0);
        }
        break;
    }
    fn_80192EDC(lbl_802C6280, 60, 0);
}

void fn_80180668(void *event, int mode)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8018A344(int mode, int flag);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_800050EC(int, int, int);
    extern void fn_800E2A5C(int index);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void fn_800F5528(void *, int, float);
    extern void fn_8018A744(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern const float lbl_8020C5AC[], lbl_8020C5B0[], lbl_8020C5B4[], lbl_8020C5B8[], lbl_8020C5BC[], lbl_8020C5C0[], lbl_8020C5C4[], lbl_8020C5C8[], lbl_8020C5CC[], lbl_8020C5D0[], lbl_8020C5D4[], lbl_8020C5D8[];
    struct Event {
        unsigned char pad00[0xD8];
        unsigned char *actors[48];
        int handle;
        int pad19C;
        short index;
    };
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = ((struct Event *)event)->actors[((struct Event *)event)->index];
    float delta = *(float *)(context + 0x52484);

    if (*(unsigned int *)(context + 0xA70) & 0x8000)
        return;
    switch (bytes[0x92]) {
    case 0:
        if (mode == 2) {
            *(float *)(bytes + 0xA4) += delta;
            if (*(float *)(bytes + 0xA4) > lbl_8020C5AC[0]) {
                ++bytes[0x92];
                *(float *)(bytes + 0xA4) = lbl_8020C5B0[0];
            }
            break;
        }
        ++bytes[0x92];
    case 1:
        fn_8018A344(3, 1);
        fn_8009FEC0(0xB3, 4, 6);
        fn_8009FEC0(0xF1, 4, 6);
        fn_8009FEC0(0xF2, 4, 6);
        *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0000;
        fn_800050EC(0, 0, 0);
        if (mode == 2) {
            fn_800E2A5C(*(int *)(bytes + 0x198));
            fn_800E28FC(0x14000000, 0x44355260, 0, 80, 0);
        }
        if (mode == 1) {
            fn_80004FF8(*(float *)(actor + 0x60),
                        *(float *)(actor + 0x64) + lbl_8020C5B4[0],
                        *(float *)(actor + 0x68) + lbl_8020C5B8[0],
                        lbl_8020C5BC[0], lbl_8020C5C0[0], lbl_8020C5C4[0]);
        }
        if (mode == 2) {
            fn_80004FF8(*(float *)(actor + 0x60),
                        *(float *)(actor + 0x64), *(float *)(actor + 0x68),
                        lbl_8020C5C8[0], lbl_8020C5CC[0], lbl_8020C5D0[0]);
        }
        ++bytes[0x92];
        break;
    case 2:
        if (mode == 1)
            fn_800F5528(actor, 1, lbl_8020C5D4[0]);
        if (mode == 2)
            fn_800F5528(actor, 2, lbl_8020C5D8[0]);
        *(short *)(bytes + 0x9C) = 0;
        ++bytes[0x92];
        break;
    case 3:
        if (*(short *)(actor + 0x7C4) == mode)
            ++bytes[0x92];
        break;
    case 4:
        if (mode == 1)
            *(int *)(bytes + 0x198) = fn_800E28FC(0x84000000, 0, 0x44355260, 120, 0);
        fn_8018A744(event, 0);
        fn_800FE8C0(event, bytes[0x90], ++bytes[0x91]);
        break;
    }
}

void fn_80180900(void *event)
{
    extern unsigned char *lbl_803381B0;
    extern void fn_8019CF9C(void *);
    extern void fn_8018A344(int, int);
    extern void fn_8018A744(void *, int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern const float lbl_8020C5DC[], lbl_8020C5E0[], lbl_8020C5E4[], lbl_8020C5E8[], lbl_8020C5EC[], lbl_8020C5F0[], lbl_8020C5F4[];
    unsigned char *bytes = event;

    switch (bytes[0x90]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0x13C) & 0x4000u) {
            fn_8019CF9C(event);
            break;
        }
        fn_8018A344(3, 1);
        *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x02000000u;
        ++bytes[0x90];
        break;
    case 1:
        switch (bytes[0x91]) {
        case 0: {
            unsigned char *context;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(lbl_8020C5DC[0], lbl_8020C5E0[0], lbl_8020C5E4[0],
                        lbl_8020C5E8[0], lbl_8020C5EC[0], lbl_8020C5F0[0]);
            context = lbl_803381B0;
            *(float *)(context + 0x1BFC) = lbl_8020C5F4[0];
            *(float *)(context + 0x1C00) = lbl_8020C5F4[0];
            *(unsigned int *)(context + 0xA78) |= 0x08000000u;
            ++bytes[0x91];
            break;
        }
        case 1:
            if (++*(short *)(bytes + 0xA0) > 60) {
                ++bytes[0x91];
                *(short *)(bytes + 0xA0) = 0;
            }
            break;
        case 2:
            if (++*(short *)(bytes + 0xA0) > 120)
                ++bytes[0x90];
            break;
        }
        break;
    case 2:
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80180AA0(void *event) {
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80248EF0[];
    extern unsigned char lbl_80248E10[];

    fn_8018D1FC(event, 28, lbl_80248EF0, lbl_80248E10, 0);
}

void fn_80180AD8(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80249048[];
    extern unsigned char lbl_80249040[];
    fn_8018D1FC(event, 1, lbl_80249048, lbl_80249040, 1);
}

void fn_80180B10(void* event)
{
}

void fn_80180B14(void *event)
{
    struct StageCueActor;
    struct EntityLookupRecord;
    struct Position { float v[3]; };
    struct Event {
        unsigned char pad00[0x90];
        unsigned char state;
        unsigned char pad91[0xB];
        short timer9C, timer9E;
        unsigned char padA0[4];
        float timerA4, timerA8;
        unsigned char padAC[0xD8 - 0xAC];
        unsigned char *actor1, *actorDC, *actor2, *actor3;
        unsigned char padE8[0x158 - 0xE8];
        unsigned char *effect0, *effect1, *effect2, *effect3;
        unsigned char pad168[0x198 - 0x168];
        int handle;
    };
    struct PoolActor {
        unsigned char pad00[0x8C];
        unsigned int flags;
        unsigned char pad90[0xFA8 - 0x90];
    };
    struct ActorPoolContext {
        struct PoolActor *actors;
        unsigned char pad04[0x30];
        unsigned int count;
    };
    struct CompletionContext {
        unsigned char pad00[0xF1];
        unsigned char mode;
        unsigned char padF2[0x74E - 0xF2];
        unsigned char complete[7];
    };
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_802C6280[];
    extern unsigned int lbl_8026E958[];
    extern const struct Position lbl_8020C5F8[];
    extern int fn_8018ADAC(void *, int);
    extern void fn_80181C7C(void *);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void fn_8000365C(void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern struct EntityLookupRecord *findActiveEntityById(int);
    extern void fn_801836C0(void *, int);
    extern int fn_80005378(int, int, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_800C56C0(void);
    extern void fn_80184040(void);
    extern void fn_8018A744(void *, int);
    extern void fn_8018A344(int, int);
    extern void fn_800E2A5C(int);
    extern void fn_800E4CEC(int);
    extern void fn_8018B500(int, int, int);
    extern void fn_8019CF9C(void *);
    extern const float lbl_8020C604[], lbl_8020C608[], lbl_8020C60C[], lbl_8020C610[], lbl_8020C614[], lbl_8020C620[], lbl_8020C624[], lbl_8020C628[], lbl_8020C638[], lbl_8020C63C[], lbl_8020C640[], lbl_8020C644[], lbl_8020C648[], lbl_8020C64C[], lbl_8020C650[], lbl_8020C654[], lbl_8020C660[], lbl_8020C678[], lbl_8020C688[], lbl_8020C68C[], lbl_8020C690[], lbl_8020C694[], lbl_8020C698[], lbl_8020C69C[], lbl_8020C6A0[], lbl_8020C6A4[], lbl_8020C6A8[], lbl_8020C6AC[], lbl_8020C6B0[], lbl_8020C6B4[], lbl_8020C6B8[], lbl_8020C6BC[], lbl_8020C6C0[], lbl_8020C6C4[], lbl_8020C6C8[], lbl_8020C6CC[], lbl_8020C6D8[], lbl_8020C6DC[], lbl_8020C6E0[], lbl_8020C6E4[], lbl_8020C6E8[], lbl_8020C6EC[];
    extern const double lbl_8020C618[], lbl_8020C630[], lbl_8020C658[], lbl_8020C668[], lbl_8020C670[], lbl_8020C680[], lbl_8020C6D0[];
    extern unsigned char lbl_802490A4[], lbl_802490B0[], lbl_8024911C[], lbl_80249128[], lbl_80249134[], lbl_80249170[], lbl_8024917C[], lbl_80249188[], lbl_80249194[], lbl_802491AC[], lbl_802491C4[], lbl_802491DC[], lbl_80249200[], lbl_80249218[], lbl_80249254[], lbl_8024926C[], lbl_80249278[], lbl_80249284[], lbl_80249290[], lbl_802492C0[], lbl_802492CC[], lbl_802492E4[];
    struct Event *ev = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = *(unsigned char * *)(lbl_803381B0 + 0x18);
    unsigned char *actor1, *actor2, *actor3;
    unsigned char *lookup = 0;

    ev->timerA4 += lbl_8020C604[0];
    ev->timerA8 += lbl_8020C604[0];
    actor1 = ev->actor1;
    actor2 = ev->actor2;
    actor3 = ev->actor3;
    fn_8018ADAC(event, 0);
    fn_80181C7C(event);
    switch (ev->state) {
    case 0:
        ++ev->state;
    case 1:
        if (ev->timerA8 > lbl_8020C608[0]) {
            fn_801920D0(1, lbl_802490A4, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x8));
            fn_8000365C(fn_8011825C(0x42));
            fn_800F93A4(actor1, 0xCD, 0, 1, 0);
            ++ev->state;
        }
        break;
    case 2:
        if (ev->timerA8 > lbl_8020C60C[0]) {
            fn_801920D0(9, lbl_802490B0, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0xA));
            fn_8000365C(fn_8011825C(0x44));
            ++ev->state;
        }
        break;
    case 3:
        if (ev->timerA8 > lbl_8020C610[0]) {
            fn_801920D0(1, lbl_8024911C, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0xE));
            ++ev->state;
        }
        break;
    case 4:
        if (ev->timerA8 > lbl_8020C614[0]) {
            fn_801920D0(1, lbl_80249128, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x10));
            ++ev->state;
        }
        break;
    case 5:
        if (ev->timerA8 > lbl_8020C618[0]) {
            do {
            fn_801920D0(5, lbl_80249134, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x14));
            fn_8000365C(fn_8011825C(0x48));
            fn_800F93A4(actor1, 0xD2, 0, 1, 0);
            fn_800E348C(actor2, 0xB, 0, 1, 0);
            } while (0);
            ++ev->state;
        }
        break;
    case 6:
        if (ev->timerA8 > lbl_8020C620[0]) {
            fn_801920D0(1, lbl_80249170, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x16));
            do {
            fn_800F93A4(actor1, 0xD3, 0, 0, 10);
            } while (0);
            fn_800E348C(actor2, 0xD, 0, 0, 10);
            ++ev->state;
        }
        break;
    case 7:
        if (ev->timerA8 > lbl_8020C624[0]) {
            fn_801920D0(1, lbl_8024917C, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0xC));
            fn_8000365C(fn_8011825C(0x50));
            do {
            fn_800F93A4(player, 0xE0, 0, 0, 0);
            } while (0);
            {
                float angle = lbl_8020C628[0];
                register unsigned char *argument asm("r3") = actor1;
                asm("" : "+r"(argument) : "m"(*(float *)(player + 0x70)));
                asm("" : "+f"(angle) : "r"(argument));
                asm("" : "+f"(angle) : "m"(*(float *)(player + 0x70)));
                *(float *)(player + 0x70) = angle;
                fn_800F93A4(argument, 0xE5, 0, 0, 10);
            }
            fn_800E348C(actor2, 0xE, 0, 0, 10);
            lookup = (unsigned char *)findActiveEntityById(0x30);
            if (lookup)
                *(unsigned int *)(lookup + 0x8C) &= ~4u;
            fn_801836C0(event, 0);
            ++ev->state;
        }
        break;
    case 8:
        if (ev->timerA8 > lbl_8020C630[0]) {
            fn_801920D0(1, lbl_80249188, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x12));
            fn_8000365C(fn_8011825C(0x54));
            fn_800F93A4(player, 0xE1, 0, 0, 0);
            *(float *)(player + 0x60) = lbl_8020C638[0];
            *(float *)(player + 0x64) = lbl_8020C63C[0];
            *(float *)(player + 0x68) = lbl_8020C640[0];
            *(float *)(player + 0x70) = lbl_8020C644[0];
            *(float *)(actor1 + 0x60) = lbl_8020C648[0];
            *(float *)(actor1 + 0x64) = lbl_8020C63C[0];
            *(float *)(actor1 + 0x68) = lbl_8020C64C[0];
            *(float *)(actor1 + 0x70) = lbl_8020C650[0];
            *(unsigned int *)(actor2 + 0x8C) &= ~6u;
            ++ev->state;
        }
        break;
    case 9:
        if (ev->timerA8 > lbl_8020C654[0]) {
            fn_801920D0(2, lbl_80249194, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x1C));
            ++ev->state;
        }
        break;
    case 10:
        if (ev->timerA8 == lbl_8020C658[0])
            fn_800F93A4(actor1, 0xE6, 0, 0, 0);
        if (ev->timerA8 > lbl_8020C660[0]) {
            fn_801920D0(2, lbl_802491AC, 0);
            ++ev->state;
        }
        break;
    case 11:
        if (ev->timerA8 > lbl_8020C668[0]) {
            fn_801920D0(2, lbl_802491C4, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x18));
            fn_800F93A4(player, 0xE2, 0, 0, 0);
            *(float *)(player + 0x60) = lbl_8020C63C[0];
            *(float *)(player + 0x64) = lbl_8020C63C[0];
            *(float *)(player + 0x68) = lbl_8020C63C[0];
            *(float *)(player + 0x70) = lbl_8020C63C[0];
            *(unsigned int *)(actor2 + 0x8C) &= ~6u;
            ++ev->state;
        }
        break;
    case 12:
        if (ev->timerA8 > lbl_8020C670[0]) {
            fn_801920D0(3, lbl_802491DC, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x22));
            fn_8000365C(fn_8011825C(0x5C));
            *(float *)(camera + 0x18) = lbl_8020C678[0];
            fn_800F93A4(player, 0xCA, 0, 1, 0);
            *(float *)(player + 0x60) = lbl_8020C638[0];
            *(float *)(player + 0x64) = lbl_8020C63C[0];
            *(float *)(player + 0x68) = lbl_8020C640[0];
            *(float *)(player + 0x70) = lbl_8020C644[0];
            fn_800F93A4(actor1, 0xE8, 0, 1, 0);
            do {
            *(float *)(player + 0x70) = lbl_8020C604[0];
            } while (0);
            ++ev->state;
        }
        break;
    case 13:
        if (ev->timerA8 > lbl_8020C680[0]) {
            fn_801920D0(2, lbl_80249200, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x1E));
            fn_800F93A4(actor1, 0xE7, 0, 1, 10);
            ++ev->state;
        }
        break;
    case 14:
        if (ev->timerA8 > lbl_8020C688[0]) {
            *(unsigned int *)(actor2 + 0x8C) |= 6;
            fn_801920D0(5, lbl_80249218, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x28));
            fn_8000365C(fn_8011825C(0x60));
            do {
            fn_800F93A4(player, 0xCA, 0, 1, 0);
            } while (0);
            fn_800F93A4(actor1, 0x101, 0, 0, 0);
            ++ev->state;
        }
        break;
    case 15:
        if (ev->timerA8 > lbl_8020C68C[0]) {
            fn_801920D0(2, lbl_80249254, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x24));
            fn_800F93A4(player, 0xED, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x66));
            fn_800F93A4(actor1, 0xE7, 0, 1, 0);
            *(float *)(player + 0x70) = lbl_8020C63C[0];
            *(float *)(camera + 0x18) = lbl_8020C690[0];
            ++ev->state;
        }
        break;
    case 16:
        if (ev->timerA8 > lbl_8020C694[0]) {
            fn_801920D0(1, lbl_8024926C, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x1A));
            fn_800E348C(actor2, 0x10, 0, 0x80, 0);
            *(float *)(actor2 + 0x60) = lbl_8020C698[0];
            *(float *)(actor2 + 0x64) = lbl_8020C63C[0];
            *(float *)(actor2 + 0x68) = lbl_8020C69C[0];
            *(float *)(actor2 + 0x70) = lbl_8020C6A0[0];
            ++ev->state;
        }
        break;
    case 17:
        if (ev->timerA8 > lbl_8020C6A4[0]) {
            fn_801920D0(1, lbl_80249278, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x20));
            ++ev->state;
        }
        break;
    case 18:
        if (ev->timerA8 > lbl_8020C6A8[0]) {
            do {
            fn_801920D0(1, lbl_80249284, 0);
            } while (0);
            fn_800F93A4(actor1, 0xFA, 0, 1, 0);
            fn_800F93A4(player, 0xEE, 0, 1, 0);
            {
            unsigned char *context = lbl_803381B0;
            unsigned char *screen = lbl_80338248;
            *(unsigned int *)(context + 0xA98) &= ~0x100u;
            *(unsigned int *)(screen + 0) &= ~1u;
            ++ev->state;
            }
        }
        break;
    case 19:
        if (ev->timerA8 > lbl_8020C6AC[0]) {
            fn_801920D0(4, lbl_80249290, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x26));
            ++ev->state;
            *(float *)(camera + 0x18) = lbl_8020C6B0[0];
            fn_8000365C(fn_8011825C(0x6A));
            fn_800E348C(actor2, 0x11, 0, 0, 0);
            fn_800F93A4(player, 0xCA, 0, 1, 0);
        }
        break;
    case 20:
        if (ev->timerA8 > lbl_8020C6B4[0]) {
            fn_801920D0(1, lbl_802492C0, 0);
            fn_800D8464((struct StageCueActor *)actor1, fn_8011825C(0x34));
            fn_800F93A4(actor1, 0xF5, 0, 0, 10);
            ++ev->state;
        }
        break;
    case 21:
        if (ev->timerA8 > lbl_8020C6B8[0]) {
            fn_801920D0(2, lbl_802492CC, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x30));
            *(unsigned int *)(actor2 + 0x8C) &= ~6u;
            fn_8000365C(fn_8011825C(0x74));
            do {
            fn_800F93A4(player, 0xEF, 0, 0, 0);
            } while (0);
            fn_800F93A4(actor1, 0x103, 0, 0, 0);
            *(float *)(actor1 + 0x60) = lbl_8020C63C[0];
            *(float *)(actor1 + 0x64) = lbl_8020C63C[0];
            *(float *)(actor1 + 0x68) = lbl_8020C64C[0];
            *(float *)(player + 0x70) = lbl_8020C628[0];
            *(unsigned int *)(actor2 + 0x8C) &= ~6u;
            *(float *)(camera + 0x18) = lbl_8020C6BC[0];
            fn_80005378(3, 0x23, lbl_8020C6C0[0]);
            ++ev->state;
        }
        break;
    case 22:
        if (ev->timerA8 == lbl_8020C6C4[0]) {
            *(unsigned int *)(actor2 + 0x8C) &= ~6u;
            *(unsigned int *)(actor3 + 0x8C) |= 6;
            fn_800E348C(actor3, 0x15, 0, 0, 0);
            *(float *)(actor3 + 0x60) = lbl_8020C63C[0];
            *(float *)(actor3 + 0x64) = lbl_8020C63C[0];
            *(float *)(actor3 + 0x68) = lbl_8020C640[0];
            *(float *)(actor3 + 0x70) = lbl_8020C6C8[0];
        }
        if (ev->timerA8 > lbl_8020C6CC[0]) {
            fn_801920D0(3, lbl_802492E4, 0);
            fn_800D8464((struct StageCueActor *)actor3, fn_8011825C(0x2C));
            {
            unsigned char *context = lbl_803381B0;
            unsigned char *screen = lbl_80338248;
            *(unsigned int *)(context + 0xA98) |= 0x100100;
            *(unsigned int *)(screen + 0) |= 1;
            *(float *)(screen + 4) = *(unsigned int *)(context + 0xAC) / 2;
            *(float *)(screen + 8) = *(unsigned int *)(context + 0xB0) / 2;
            ++ev->state;
            }
        }
        break;
    case 23:
        if (ev->timerA8 > lbl_8020C6D8[0]) {
            unsigned char *context = lbl_803381B0;
            unsigned char *screen = lbl_80338248;
            *(unsigned int *)(context + 0xA98) &= ~0x100u;
            *(unsigned int *)(screen + 0) &= ~1u;
        }
        if (ev->timerA8 > lbl_8020C6DC[0]) {
            fn_8000365C(fn_8011825C(0x76));
            fn_800F93A4(player, 0xF0, 0, 0, 0);
            fn_800D8464((struct StageCueActor *)player, fn_8011825C(0x36));
            *(unsigned int *)(actor3 + 0x8C) &= ~6u;
            *(float *)(actor1 + 0x70) = lbl_8020C650[0];
            *(float *)(player + 0x70) = lbl_8020C6E0[0];
            ++ev->state;
        }
        break;
    case 24:
        if (ev->timerA8 > lbl_8020C6E4[0]) {
            struct Position position = lbl_8020C5F8[0];
            *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x100u;
            ev->effect0 = fn_800C5228(0x4C1, 0, position.v, 6);
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(context + 0xA70) |= 0x20;
                *(unsigned int *)(context + 0xA98) |= 0x100000;
            }
            ++ev->state;
        }
        break;
    case 25:
        if (ev->timerA8 > lbl_8020C6E8[0]) {
            unsigned char *context = lbl_803381B0;
            unsigned char *screen = lbl_80338248;
            *(unsigned int *)(context + 0xA70) &= ~0x20u;
            *(unsigned int *)(context + 0xA98) &= ~0x100000u;
            ev->timer9C = 0;
            ev->state = 100;
        }
        break;
    case 100:
        if (fn_8018AF60(event, 12))
            break;
        if (ev->effect0)
            fn_8019CAC0(ev->effect0);
        if (ev->effect1)
            fn_8019CAC0(ev->effect1);
        if (ev->effect2) {
            fn_8019CAC0(ev->effect2);
            ev->effect2 = 0;
        }
        if (ev->effect3) {
            fn_8019CAC0(ev->effect3);
            ev->effect3 = 0;
        }
        {
            struct ActorPoolContext *context = (struct ActorPoolContext *)lbl_803381B0;
            unsigned int i;
            for (i = 0; i < context->count; i++) {
                struct PoolActor *actor = (struct PoolActor *)((unsigned char *)context->actors + i * sizeof(struct PoolActor));
                if (actor->flags & 1)
                    actor->flags &= ~2u;
                context = (struct ActorPoolContext *)lbl_803381B0;
            }
        }
        fn_800C56C0();
        fn_80184040();
        fn_8018A744(event, 4);
        fn_8018A344(3, 3);
        ++ev->state;
        break;
    case 101:
        fn_800E2A5C(ev->handle);
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 4)
            fn_800E4CEC(4);
        else
            fn_800E4CEC(5);
        ++ev->state;
        break;
    case 102:
        if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x800000) {
            ev->state = 106;
            break;
        } else {
            struct Position position = lbl_8020C5F8[0];
            int count = 0, kind;
            unsigned int i;
            ev->effect0 = fn_800C5228(0x3EC, 0, position.v, 0x12);
            for (i = 0; i < 7; i++)
                if (((struct CompletionContext *)lbl_803381B0)->complete[i] == 0)
                    count++;
            if (count == 7 && ((struct CompletionContext *)lbl_803381B0)->mode == 3)
                ev->effect1 = fn_800C5228(0x3EE, 0, position.v, 0x11);
            else
                ev->effect1 = fn_800C5228(0x3ED, 0, position.v, 0x11);
            *(unsigned int *)(ev->effect1 + 0x10C) = 0x01040500;
            ++ev->state;
        }
        break;
    case 103:
        if (lbl_8026E958[0] & 0x10) {
            unsigned char *effect = ev->effect1;
            if (*(unsigned int *)(effect + 0xD0) & 0x1000)
                *(unsigned int *)(effect + 0xD0) &= ~0x1000u;
            else
                *(unsigned int *)(effect + 0xD0) |= 0x1000;
        }
        if (lbl_8026E958[0] & 0x100) {
            *(float *)(ev->effect1 + 0xC4) = lbl_8020C6EC[0];
            ev->timer9E = 0;
            ++ev->state;
        }
        break;
    case 104:
        if (++ev->timer9E > 59) {
            ev->effect1 = 0;
            ++ev->state;
        }
        break;
    case 105:
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 4)
            fn_800E4CEC(7);
        else
            fn_800E4CEC(8);
        ++ev->state;
        break;
    case 106:
        if (ev->effect0) {
            fn_8019CAC0(ev->effect0);
            ev->effect0 = 0;
        }
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 4)
            fn_800E4CEC(2);
        else
            fn_800E4CEC(3);
        ++ev->state;
        break;
    case 107: {
        unsigned char *context = lbl_803381B0;
        signed char stage = context[0x160];
        *(unsigned int *)(context + 0xD4) |= 4;
        if (stage == 0)
            *(unsigned int *)(context + 0xD4) |= 0x10000;
        else if (stage == 6)
            *(unsigned int *)(context + 0xD4) |= 0x20000;
        else if (stage == 7)
            *(unsigned int *)(context + 0xD4) |= 0x80000;
        else if (stage == 8)
            *(unsigned int *)(context + 0xD4) |= 0x40000;
        ev->state = 110;
        lbl_803381B0[0x784] = 0;
        lbl_803381B0[0x785] = 0;
        lbl_803381B0[0x786] = 0;
        lbl_803381B0[0x787] = 0;
        fn_8018B500(0x106, 3, 1);
        }
    case 110:
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80181C7C(void *event)
{
    struct Position { float v[3]; };
    struct StageCueActor;
    struct EntityLookupRecord;
    extern const struct Position lbl_8020C5F8[];
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern void fn_8018A344(int, int);
    extern struct EntityLookupRecord *findActiveEntityById(int);
    extern void fn_80182FD4(void);
    extern void fn_80183054(void *), fn_801830F4(void *), fn_801831A4(void *), fn_801832C0(void *);
    extern void *fn_8011825C(unsigned int);
    extern void fn_8000365C(void *);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8012A368(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8019CAC0(void *);
    extern void fn_801836C0(void *, int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    extern void *fn_80183794(float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_80183830(void *);
    extern int fn_80005378(int, int, float);
    extern void fn_80182E2C(void *);
    extern const float lbl_8020C6F0[], lbl_8020C6F4[], lbl_8020C6F8[], lbl_8020C6FC[], lbl_8020C700[], lbl_8020C704[], lbl_8020C708[], lbl_8020C70C[], lbl_8020C720[], lbl_8020C724[], lbl_8020C728[], lbl_8020C738[], lbl_8020C748[], lbl_8020C74C[], lbl_8020C750[], lbl_8020C754[], lbl_8020C758[], lbl_8020C768[], lbl_8020C76C[], lbl_8020C770[], lbl_8020C774[], lbl_8020C778[], lbl_8020C77C[], lbl_8020C780[], lbl_8020C784[], lbl_8020C788[], lbl_8020C78C[], lbl_8020C790[], lbl_8020C794[], lbl_8020C7A0[], lbl_8020C7A4[], lbl_8020C7A8[], lbl_8020C7AC[], lbl_8020C7B0[], lbl_8020C7B4[], lbl_8020C7B8[], lbl_8020C7BC[], lbl_8020C7C0[], lbl_8020C7C4[], lbl_8020C7C8[], lbl_8020C7CC[], lbl_8020C7D0[], lbl_8020C7D4[];
    extern const double lbl_8020C710[], lbl_8020C718[], lbl_8020C730[], lbl_8020C740[], lbl_8020C760[], lbl_8020C798[];
    struct Position position = lbl_8020C5F8[0];
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    unsigned char *actor = (*(unsigned char * *)(bytes + 0xD8));
    unsigned char *actor2 = (*(unsigned char * *)(bytes + 0xE0));
    unsigned char *actor3 = (*(unsigned char * *)(bytes + 0xE4));
    unsigned char *temp = 0;
    unsigned char *camera = (*(unsigned char * *)(lbl_803381B0 + 0x18));

    if (bytes[0x90] > 99)
        return;
    switch (bytes[0x91]) {
    case 0:
        fn_8018A344(1, 0);
        (*(unsigned int *)(lbl_803381B0 + 0xA70)) |= 0x2000;
        temp = (unsigned char *)findActiveEntityById(12);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(13);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(14);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(15);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(16);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(17);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(32);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(33);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(34);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(35);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(36);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(37);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(38);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        temp = (unsigned char *)findActiveEntityById(39);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        fn_80182FD4();
        fn_80183054(event);
        fn_801830F4(event);
        fn_801831A4(event);
        fn_801832C0(event);
        (*(unsigned int *)(lbl_803381B0 + 0xA8C)) |= 0x02000000;
        temp = (unsigned char *)findActiveEntityById(48);
        if (temp) (*(unsigned int *)(temp + 0x8C)) &= ~4u;
        ++bytes[0x91];
        break;
    case 1:
do {
        fn_8000365C(fn_8011825C(0x3e));
        fn_800F93A4(player, 0xca, 0, 1, 0);
} while (0);
        fn_800F93A4(actor, 0xcc, 0, 1, 0);
        fn_800E348C(actor2, 8, 0, 1, 0);
        fn_8012A368(3);
        (*(unsigned int *)(player + 0x178)) |= 0x02000000;
        (*(unsigned int *)(actor3 + 0x178)) |= 0x02000000;
        (*(unsigned int *)(actor + 0x178)) |= 0x04000000;
        (*(float *)(bytes + 0xA4)) = 0.0f;
        (*(float *)(bytes + 0xA8)) = 0.0f;
        (*(short *)(bytes + 0x9C)) = 0;
        ++bytes[0x91];
        break;
    case 2:
        if ((*(short *)(bytes + 0x9C)) == 10) {
            (*(unsigned int *)(lbl_803381B0 + 0xA80)) |= 2;
            (*(unsigned char * *)((*(unsigned char * *)(bytes + 0xD8)) + 0xB28))[0x90] = 6;
        }
        if ((*(short *)(bytes + 0x9C))++ > 240) {
            fn_8000365C(fn_8011825C(0x40));
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 3:
        if ((*(float *)(bytes + 0xA4)) > 1020.0f) {
            (*(int *)(bytes + 0x198)) = fn_800E28FC(0x04000000, 0, -1, 128, 0);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        } else if ((*(float *)(bytes + 0xA4)) == 810.0f) {
            fn_800050EC(0, 0, 1);
            {
            unsigned char *context = lbl_803381B0;

            (*(float *)(bytes + 0xB4)) = (*(float *)(context + 0x1AF4));
            (*(float *)(bytes + 0xB8)) = (*(float *)(context + 0x1AF8));
            (*(float *)(bytes + 0xBC)) = (*(float *)(context + 0x1AFC));
            (*(float *)(bytes + 0xC0)) = (*(float *)(context + 0x1B00));
            (*(float *)(bytes + 0xC4)) = (*(float *)(context + 0x1B04));
            (*(float *)(bytes + 0xC8)) = (*(float *)(context + 0x1B08));
            fn_80005078((*(float *)(context + 0x1AF4)), 500.45001220703125f, (*(float *)(context + 0x1AFC)),
                        (*(float *)(context + 0x1B00)), (*(float *)(context + 0x1B04)), (*(float *)(context + 0x1B08)));
            }

            {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x1B28)) = 40.0f;
            (*(float *)(context + 0x1BFC)) = 10.0f;
            (*(float *)(context + 0x1C00)) = 10.0f;
            }
        }
        break;
    case 4:
        if (fn_800E2A20((*(int *)(bytes + 0x198)))) {
            fn_80005078((*(float *)(bytes + 0xB4)), (*(float *)(bytes + 0xB8)), (*(float *)(bytes + 0xBC)), (*(float *)(bytes + 0xC0)), (*(float *)(bytes + 0xC4)), (*(float *)(bytes + 0xC8)));

            {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x1BFC)) = 0.0f;
            (*(float *)(context + 0x1C00)) = 0.0f;
            }
            (*(unsigned char * *)(bytes + 0x158)) = fn_800C5228(0x4b7, 0, position.v, 6);
            (*(unsigned char * *)(bytes + 0x15C)) = fn_800C5228(0x4bd, 0, position.v, 7);
            fn_800E2A5C((*(int *)(bytes + 0x198)));
            {
            int result = fn_800E28FC(0x14000000, -1, 0, 128, 0);
            unsigned char *context = lbl_803381B0;
            (*(int *)(bytes + 0x198)) = result;
            (*(unsigned int *)(context + 0xA70)) |= 0x20;
            (*(unsigned int *)(context + 0xA98)) |= 0x80000;
            }
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 5:
        if ((*(short *)(bytes + 0x9C))++ > 500) {
            (*(unsigned char * *)(bytes + 0x158)) = 0;
            (*(unsigned char * *)(bytes + 0x158)) = fn_800C5228(0x4b8, 0, position.v, 8);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        } else if ((*(short *)(bytes + 0x9C)) > 240) {
            (*(float *)((*(unsigned char * *)(bytes + 0x158)) + 0xB4)) -= 1.0f;
            (*(unsigned int *)((*(unsigned char * *)(bytes + 0x158)) + 0x10C)) = 0x01040500;
        }
        break;
    case 6:
        if ((*(short *)(bytes + 0x9C))++ > 450) {
            (*(unsigned char * *)(bytes + 0x15C)) = 0;
            (*(unsigned char * *)(bytes + 0x15C)) = fn_800C5228(0x4b9, 0, position.v, 9);
            ++bytes[0x91];
            (*(short *)(bytes + 0xA2)) = 0;
            (*(short *)(bytes + 0x9C)) = 0;
        } else if ((*(short *)(bytes + 0x9C)) > 190) {
            (*(float *)((*(unsigned char * *)(bytes + 0x15C)) + 0xB4)) -= 1.0f;
            (*(unsigned int *)((*(unsigned char * *)(bytes + 0x15C)) + 0x10C)) = 0x01040500;
        }
        break;
    case 7:
        if ((*(short *)(bytes + 0x9C))++ > 796) {
            (*(unsigned char * *)(bytes + 0x158)) = 0;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        } else if ((*(short *)(bytes + 0x9C)) > 536) {
            (*(float *)((*(unsigned char * *)(bytes + 0x158)) + 0xB4)) -= 1.0f;
            (*(unsigned int *)((*(unsigned char * *)(bytes + 0x158)) + 0x10C)) = 0x01040500;
        }
        break;
    case 8:
        if ((*(float *)(bytes + 0xA4)) > 3582.0f) {
            (*(int *)(bytes + 0x198)) = fn_800E28FC(0x04000000, 0, -1, 64, 0);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 9:
        if (fn_800E2A20((*(int *)(bytes + 0x198)))) {
            fn_8019CAC0((*(unsigned char * *)(bytes + 0x15C)));

            {
            unsigned char *context = lbl_803381B0;
            (*(unsigned char * *)(bytes + 0x15C)) = 0;
            (*(unsigned int *)(context + 0xA70)) &= ~0x20u;
            (*(unsigned int *)(context + 0xA98)) &= ~0x80000u;
            }
            fn_800E2A5C((*(int *)(bytes + 0x198)));
            fn_8000365C(fn_8011825C(0x46));
            (*(int *)(bytes + 0x198)) = fn_800E28FC(0x04000000, -1, 0, 64, 0);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 10:
        if (fn_800E2A20((*(int *)(bytes + 0x198)))) {
do {
            fn_800E2A5C((*(int *)(bytes + 0x198)));
            fn_800F93A4(player, 0xca, 0, 1, 10);
} while (0);
            fn_800F93A4(actor, 0xcc, 0, 1, 10);
            fn_800E348C(actor2, 9, 0, 0, 10);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 11:
        if ((*(unsigned int *)(actor2 + 0x174)) & 0x10000) {
            do { fn_800F93A4(actor, 0xd0, 0, 1, 10); } while (0);
            fn_800E348C(actor2, 10, 0, 1, 10);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 12:
        if ((*(unsigned int *)(actor + 0x174)) & 0x10000) {
            fn_800F93A4(actor, 0xd1, 0, 1, 10);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 13:
        if ((*(float *)(bytes + 0xA4)) > 4569.799999999999) {
            fn_8000365C(fn_8011825C(0x4a));
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 14:
        if ((*(float *)(bytes + 0xA4)) > 5087.799999999999) {
            fn_8000365C(fn_8011825C(0x4c));
            fn_800E348C(actor2, 12, 0, 0, 0);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 15:
        if ((*(float *)(bytes + 0xA4)) > 5219.2001953125f && ((*(unsigned int *)(actor + 0x174)) & 0x10000)) {
            fn_8000365C(fn_8011825C(0x4e));
            temp = (unsigned char *)findActiveEntityById(48);
            if (temp) (*(unsigned int *)(temp + 0x8C)) |= 4;
            fn_801836C0(event, 1);
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 16:
        if ((*(short *)(bytes + 0x9C))++ > 119) {
            fn_800F93A4(player, 0xcb, 0, 0, 0);
            (*(float *)(player + 0x70)) = -0.1745329350233078f;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 17:
        if ((*(float *)(bytes + 0xA4)) > 5662.0f) {
            if ((*(unsigned int *)(actor + 0x174)) & 0x10000) fn_800F93A4(actor, 0xd2, 0, 1, 10);
            if ((*(unsigned int *)(actor2 + 0x174)) & 0x10000) fn_800E348C(actor2, 10, 0, 1, 10);
            if ((*(float *)(bytes + 0xA4)) > 5931.0) {
                fn_8000365C(fn_8011825C(0x52));
                fn_800D8464((struct StageCueActor *)actor, fn_8011825C(0x3a));
                fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x32));
                (*(float *)(camera + 0x18)) = -0.4699999988079071f;
                (*(short *)(bytes + 0x9C)) = 0;
                ++bytes[0x91];
            }
        }
        break;
    case 18:
        if ((*(float *)(bytes + 0xA4)) >= 7381.2) {
            fn_8000365C(fn_8011825C(0x5a));
            (*(unsigned char * *)(bytes + 0x160)) = fn_80183794(-575.9299926757812f, 249.3800048828125f, 2.240000009536743f, 1.5707963705062866f);
            (*(unsigned int *)(actor2 + 0x8C)) &= ~6u;
            (*(float *)(camera + 0x18)) = 0.8600000143051147f;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 19:
        if ((*(float *)(bytes + 0xA4)) >= 8352.0) {
            (*(unsigned int *)(actor2 + 0x8C)) |= 6;
            fn_8000365C(fn_8011825C(0x5e));
            fn_800F93A4(actor, 0xe9, 0, 0, 0);
            (*(float *)(camera + 0x18)) = 0.1599999964237213f;
            ++bytes[0x91];
        }
        break;
    case 20:
        if ((*(float *)(bytes + 0xA4)) > 9697.0f) {
            (*(unsigned int *)(actor2 + 0x8C)) &= ~6u;
            fn_8000365C(fn_8011825C(0x62));
            fn_800F93A4(player, 0xe4, 0, 1, 0);
            (*(float *)(camera + 0x18)) = 0.9800000190734863f;
            ++bytes[0x91];
        }
        break;
    case 21:
        if ((*(float *)(bytes + 0xA4)) > 10069.0f) {
            fn_8000365C(fn_8011825C(0x64));
            fn_800F93A4(actor, 0xf2, 0, 0, 0);
            (*(float *)(camera + 0x18)) = 0.1599999964237213f;
            ++bytes[0x91];
        }
        break;
    case 22:
        if ((*(float *)(bytes + 0xA4)) > 10640.0f) {
            fn_800F93A4(actor, 0xf3, 0, 0, 0);
            ++bytes[0x91];
        }
        break;
    case 23:
        if ((*(float *)(bytes + 0xA4)) == 10720.0f) {
            (*(unsigned int *)(actor2 + 0x8C)) |= 6;
            fn_8000365C(fn_8011825C(0x68));
            {
            struct ActorTransform { unsigned char pad[0x60]; float x, y, z, pitch, yaw, roll; };
            ((struct ActorTransform *)actor)->x = 30.0f;
            ((struct ActorTransform *)actor)->y = 0.0f;
            ((struct ActorTransform *)actor)->z = 20.0f;
            ((struct ActorTransform *)actor)->yaw = -1.0471975803375244f;
            ((struct ActorTransform *)player)->x = -90.0f;
            ((struct ActorTransform *)player)->y = 0.0f;
            ((struct ActorTransform *)player)->z = -60.0f;
            ((struct ActorTransform *)player)->yaw = 1.8325958251953125f;
            }

            {
            unsigned char *context = lbl_803381B0;
            unsigned char *overlay = lbl_80338248;
            (*(unsigned int *)(context + 0xA98)) |= 0x100;
            (*(unsigned int *)(overlay + 0)) |= 1;
            (*(float *)(overlay + 4)) = (float)((*(unsigned int *)(context + 0xAC)) >> 1);
            (*(float *)(overlay + 8)) = (float)((*(unsigned int *)(context + 0xB0)) >> 1);
            }
            if ((*(unsigned char * *)(bytes + 0x160))) {
                fn_8019CAC0((*(unsigned char * *)(bytes + 0x160)));
                (*(unsigned char * *)(bytes + 0x160)) = 0;
            }
            if ((*(unsigned char * *)(bytes + 0x164))) {
                fn_8019CAC0((*(unsigned char * *)(bytes + 0x164)));
                (*(unsigned char * *)(bytes + 0x164)) = 0;
            }
        }
        if ((*(float *)(bytes + 0xA4)) > 10724.0f) {
            (*(unsigned short *)(actor2 + 0xD8)) &= ~0x80;
            ++bytes[0x91];
        }
        break;
    case 24:
        if ((*(float *)(bytes + 0xA4)) > 11346.599609375f) {
            fn_800E348C(actor2, 18, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x6c));
            (*(float *)(camera + 0x18)) = 0.4699999988079071f;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 25:
        if ((*(float *)(bytes + 0xA4)) > 11726.599609375f) {
            (*(float *)(actor + 0x60)) = 30.0f;
            (*(float *)(actor + 0x64)) = 0.0f;
            (*(float *)(actor + 0x68)) = 20.0f;
            (*(float *)(actor + 0x70)) = -1.0471975803375244f;
            fn_800E348C(actor2, 19, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x6e));
            (*(float *)(camera + 0x18)) = 2.180000066757202f;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 26: {
        unsigned char *spawned;
        if ((*(float *)(bytes + 0xA4)) > 12373.0f) {
            (*(float *)(camera + 0x18)) = 0.0f;
            fn_8000365C(fn_8011825C(0x70));
            fn_800E348C(actor2, 20, 0, 0, 0);
            fn_800D8464((struct StageCueActor *)actor2, fn_8011825C(0x3c));
            spawned = fn_800F47C8(-1, 0x40307, 0x8d, 1, 0.0f, 255,
                                (*(float *)(actor2 + 0x184)), 550.0f, (*(float *)(actor2 + 0x18C)), 0x202, 0);
            if (spawned) {
                fn_800EA618(spawned + 0x250, actor2, 6);
                (*(unsigned char * *)(bytes + 0x15C)) = fn_800C503C(0x12f, 0x2b, (*(unsigned char * *)(spawned + 0x84)), 0);
                if ((*(unsigned char * *)(bytes + 0x15C))) {
                    unsigned char *effect = (*(unsigned char * *)(bytes + 0x15C));
                    unsigned char *data = effect + 0x114;
                    effect[0xCA] = 1;
                    (*(float *)(effect + 0x88)) = 0.009999999776482582f;
                    (*(float *)(effect + 0x98)) = 0.20000000298023224f;
                    (*(short *)(data + 0x34)) = 200;
                    (*(short *)(data + 0x36)) = 3;
                    (*(short *)(data + 0x38)) = 6;
                    (*(unsigned char * *)(data + 0x3C)) = spawned;
                    (*(unsigned int *)(data + 0x40)) = 0;
                    (*(unsigned int *)(effect + 0x10C)) = 0x01040100;
                }
            }
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    }
    case 27: {
 register unsigned char *local_player asm("r25") = player;
        fn_80183830(event);
        if ((*(float *)(bytes + 0xA8)) > 12570.599609375f) {
            fn_8000365C(fn_8011825C(0x72));
            fn_800E348C(actor2, 15, 0, 0, 0);
            {
                register unsigned char *argument asm("r3") = local_player;
                asm("" : "+r"(argument));
                fn_800F93A4(argument, 0xca, 0, 1, 0);
            }
            {
                register unsigned char *argument asm("r3") = actor;
                asm("" : "+r"(argument));
                fn_800F93A4(argument, 0xe7, 0, 1, 0);
            }
            (*(unsigned int *)(lbl_803381B0 + 0xA8C)) |= 0x8000;
            (*(unsigned char * *)(bytes + 0x15C)) = 0;
            fn_80005378(3, 90, 30.0f);
            (*(unsigned int *)(lbl_803381B0 + 0xA98)) |= 0x400;
            ++bytes[0x91];
        }
        break;
}
    case 28:
        if ((*(float *)(bytes + 0xA8)) == 12695.0f) (*(unsigned int *)(lbl_803381B0 + 0xA98)) &= ~0x400u;
        if ((*(float *)(bytes + 0xA8)) > 14050.0f) {
            (*(float *)(camera + 0x18)) = 3.890000104904175f;
            (*(unsigned int *)(actor3 + 0x8C)) |= 6;
            (*(float *)(player + 0x70)) = 1.0471975803375244f;
            fn_8000365C(fn_8011825C(0x56));
            (*(float *)(player + 0x60)) = 0.0f;
            (*(float *)(player + 0x64)) = 0.0f;
            (*(float *)(player + 0x68)) = 0.0f;
            (*(float *)(actor + 0x60)) = 0.0f;
            (*(float *)(actor + 0x64)) = 0.0f;
            (*(float *)(actor + 0x68)) = 0.0f;
            (*(float *)(actor3 + 0x60)) = 0.0f;
            (*(float *)(actor3 + 0x64)) = 0.0f;
            (*(float *)(actor3 + 0x68)) = 0.0f;
            (*(float *)(player + 0x6C)) = 0.0f;
            (*(float *)(player + 0x70)) = 0.0f;
            (*(float *)(player + 0x74)) = 0.0f;
            (*(float *)(actor + 0x6C)) = 0.0f;
            (*(float *)(actor + 0x70)) = 0.0f;
            (*(float *)(actor + 0x74)) = 0.0f;
            (*(float *)(actor3 + 0x6C)) = 0.0f;
            (*(float *)(actor3 + 0x70)) = 0.0f;
            (*(float *)(actor3 + 0x74)) = 0.0f;
            {
                register unsigned char *argument asm("r3") = player;
                asm("" : "+r"(argument));
                fn_800F93A4(argument, 0xf1, 0, 0, 0);
            }
            {
                register unsigned char *argument asm("r3") = actor;
                asm("" : "+r"(argument));
                fn_800F93A4(argument, 0xf6, 0, 0, 0);
            }
            fn_800E348C(actor3, 22, 0, 0, 0);

            {
            unsigned char *context = lbl_803381B0;
            unsigned char *overlay = lbl_80338248;
            (*(unsigned int *)(player + 0x17C)) &= ~0x00800000u;
            (*(unsigned int *)(player + 0x17C)) |= 0x00400000u;
            (*(unsigned int *)(player + 0x17C)) &= ~0x00100000u;
            (*(unsigned int *)(player + 0x17C)) |= 0x00080000u;
            (*(unsigned int *)(context + 0xA98)) |= 0x100;
            (*(unsigned int *)(overlay + 0)) |= 1;
            (*(float *)(overlay + 4)) = (float)((*(unsigned int *)(context + 0xAC)) >> 1);
            (*(float *)(overlay + 8)) = (float)((*(unsigned int *)(context + 0xB0)) >> 1);
            }
            (*(unsigned int *)(actor3 + 0x8C)) |= 4;
            (*(unsigned int *)(actor2 + 0x8C)) &= ~4u;
            (*(short *)(bytes + 0x9C)) = 0;
            ++bytes[0x91];
        }
        break;
    case 29:
    default:
        break;
    }
    fn_80182E2C(event);
}

void fn_80182E2C(void *event)
{
    struct StageCueActor;
    extern unsigned char lbl_802C6280[], lbl_80249308[];
    extern const float lbl_8020C7D8[], lbl_8020C7DC[], lbl_8020C7E0[], lbl_8020C7E4[];
    extern const float lbl_8020C7E8[], lbl_8020C7EC[], lbl_8020C7F0[], lbl_8020C7F4[];
    extern const float lbl_8020C7F8[], lbl_8020C7FC[], lbl_8020C800[], lbl_8020C804[];
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void *fn_8011825C(unsigned int);
    extern void fn_8000365C(void *);
    extern void *fn_80183794(float, float, float, float);
    extern void fn_801920D0(int, void *, unsigned int);
    extern void fn_800D8464(struct StageCueActor *, int *);
    unsigned char *bytes = event;
    unsigned char *actor1 = *(unsigned char **)(bytes + 0xD8);
    unsigned char *actor2 = *(unsigned char **)(bytes + 0xE0);
    struct StageCueActor *actor3 = *(struct StageCueActor **)(bytes + 0xE4);
    unsigned char *player = lbl_802C6280;

    if (*(float *)(bytes + 0xA8) == lbl_8020C7D8[0]) {
        do {
            fn_800F93A4(player, 0xCA, 0, 1, 0);
        } while (0);
        fn_800F93A4(actor1, 0xE7, 0, 1, 0);
        *(unsigned int *)(actor2 + 0x8C) |= 6;
        *(float *)(actor2 + 0x60) = lbl_8020C7DC[0];
        *(float *)(actor2 + 0x64) = lbl_8020C7E0[0];
        *(float *)(actor2 + 0x68) = lbl_8020C7E4[0];
        *(float *)(actor2 + 0x70) = lbl_8020C7E8[0];
        fn_800E348C(actor2, 0xF, 0, 1, 0);
        fn_8000365C(fn_8011825C(0x58));
    }
    if (*(float *)(bytes + 0xA8) == lbl_8020C7EC[0])
        *(void **)(bytes + 0x164) = fn_80183794(
            lbl_8020C7F0[0], lbl_8020C7F4[0], lbl_8020C7F8[0], lbl_8020C7E8[0]);
    if (*(float *)(bytes + 0xA8) == lbl_8020C7FC[0])
        fn_800F93A4(player, 0xE3, 0, 0, 0);
    if (*(float *)(bytes + 0xA8) == lbl_8020C800[0]) {
        fn_801920D0(4, lbl_80249308, 0);
        fn_800D8464(actor3, fn_8011825C(0x38));
    }
    if (*(float *)(bytes + 0xA8) == lbl_8020C804[0]) {
        *(unsigned int *)(player + 0x17C) &= ~0x00800000u;
        *(unsigned int *)(player + 0x17C) |= 0x00400000u;
    }
}

void fn_80182FD4(void)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020C808[], lbl_8020C80C[], lbl_8020C810[], lbl_8020C814[], lbl_8020C818[];
    extern void fn_8018A6A0(void *actor, int mode, float x, float y, float z, float angle, float scale);
    unsigned char *player = lbl_802C6280;
    unsigned int *flags = (unsigned int *)(player + 0x17C);

    fn_8018A6A0(player, 1, lbl_8020C808[0], lbl_8020C80C[0], lbl_8020C810[0], lbl_8020C814[0], lbl_8020C818[0]);
    *flags &= ~0x01000000u;
    *flags |= 0x00800000u;
    *flags &= ~0x00600000u;
    *flags |= 0x00100000u;
    *flags &= ~0x00080000u;
    *flags &= ~0x0001F800u;
}

void fn_80183054(void *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A6A0(void *actor, int mode, float x, float y, float z, float angle, float scale);
    unsigned char *actor;
    unsigned int *flags;

    actor = fn_8009F3C4(-1, 0x707, 6, 0, 0.0f, 255,
                          0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)((unsigned char *)event + 0xD8) = actor;
    fn_8018A6A0(actor, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    flags = (unsigned int *)(actor + 0x17C);
    *flags &= ~0x01000000u;
    *flags |= 0x00800000u;
    *flags &= ~0x00400000u;
    *flags |= 0x00200000u;
}

void fn_801830F4(void *event)
{
    extern int fn_80192AA0(int alternate);
    extern int fn_80192C20(int alternate);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A6A0(void *actor, int mode, float x, float y, float z, float angle, float scale);
    int model, variant;
    unsigned char *actor;
    unsigned int *flags;

    model = fn_80192AA0(0);
    variant = fn_80192C20(0);
    actor = fn_8009F3C4(-1, 0x707, model, variant, 0.0f, 255,
                          0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)((unsigned char *)event + 0xE0) = actor;
    fn_8018A6A0(actor, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    flags = (unsigned int *)(actor + 0x17C);
    *flags &= ~0x04000000u;
    *flags |= 0x09000000u;
    *flags &= ~0x00800000u;
}

void fn_801831A4(void *event)
{
    extern int fn_80192C20(int alternate);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A6A0(void *actor, int mode, float x, float y, float z, float angle, float scale);
    extern void *fn_800E6EAC(int, int, int, int, float, int, float, float, float, void *);
    int variant, model, movie;
    unsigned char *actor;
    unsigned int *flags;

    variant = fn_80192C20(1);
    if (variant == 0) {
        model = 0xE8;
        movie = 6;
    } else if (variant == 1) {
        model = 0xE6;
        movie = 6;
    } else {
        model = 0xE7;
        movie = 8;
    }
    variant = fn_80192C20(1);
    actor = fn_8009F3C4(-1, 0x707, model, variant, 0.0f, 255,
                       0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    *(void **)((unsigned char *)event + 0xE4) = actor;
    fn_8018A6A0(actor, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    flags = (unsigned int *)(actor + 0x17C);
    *flags &= ~0x00C00000u;
    *flags |= 0x01200000u;
    *flags &= ~0x001FF800u;
    if (actor) {
        fn_800E6EAC(-1, 7, movie, 0, 0.0f, 0,
                    0.0f, 0.0f, 0.0f, actor);
    }
    *(unsigned int *)(actor + 0x8C) &= ~4u;
}

void fn_801832C0(void *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern unsigned char lbl_80249054[];
    struct MenuActor {
        unsigned char pad00[0x78];
        float scale[3];
        unsigned char pad84[8];
        unsigned int flags;
        unsigned char pad90[0xe4 - 0x90];
        void *data_e4;
    };
    struct MenuEvent {
        unsigned char pad00[0xe8];
        struct MenuActor *actors[7];
    };
    extern const float lbl_8020C860[], lbl_8020C864[];
    register unsigned int x_high asm("r24");
    register unsigned int y_high asm("r23");
    void *pose_actor;
    struct MenuEvent *menu = event;
    register struct MenuActor *actor asm("r30");

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[0] = actor;
    pose_actor = actor;
    fn_8018A6A0(pose_actor, 1, -400.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    /* The last two actors share the X and Y position literals (-450, 10). */
    asm("lis %0,%1@ha" : "=b"(x_high) : "i"(lbl_8020C860));
    fn_800F93A4((unsigned char *)actor, 0xEA, 0, 0x1, 0);
    asm("lis %0,%1@ha" : "=b"(y_high) : "i"(lbl_8020C864));
    actor->flags &= ~4u;

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[1] = actor;
    pose_actor = actor;
    fn_8018A6A0(pose_actor, 1, -400.0f, 0.0f, -110.0f, 0.0f, 1.0f);
    fn_800F93A4((unsigned char *)actor, 0xEB, 0, 0x1, 0);
    actor->flags &= ~4u;

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[2] = actor;
    pose_actor = actor;
    fn_8018A6A0(pose_actor, 1, -400.0f, 0.0f, 120.0f, 0.0f, 1.0f);
    fn_800F93A4((unsigned char *)actor, 0xEC, 4, 0x1, 0);
    actor->flags &= ~4u;

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[3] = actor;
    pose_actor = actor;
    fn_8018A6A0(pose_actor, 1, -367.0f, 25.0f, -60.0f, 0.0f, 1.0f);
    fn_800F93A4((unsigned char *)actor, 0xEC, 0, 0x101, 0);
    actor->data_e4 = lbl_80249054;
    actor->scale[0] = 0.7f;
    actor->scale[1] = 0.7f;
    actor->scale[2] = 0.7f;
    actor->flags &= ~4u;

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[4] = actor;
    pose_actor = actor;
    fn_8018A6A0(pose_actor, 1, -377.0f, 25.0f, 86.0f, 0.0f, 1.0f);
    fn_800F93A4((unsigned char *)actor, 0xEA, 14, 0x101, 0);
    actor->data_e4 = lbl_80249054;
    actor->scale[0] = 0.7f;
    actor->scale[1] = 0.7f;
    actor->scale[2] = 0.7f;
    actor->flags &= ~4u;

    {
        extern const float lbl_8020C868[];
        register float pos_z asm("fr3");
        unsigned int z_high;
        struct MenuActor *returned = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        /* Keep the constructor result in r3 for the pose call while saving the actor. */
        asm("mr %0,%3\n\t"
            "lis %1,%4@ha\n\t"
            "lfs %2,%4@l(%1)"
            : "=r"(actor), "=&b"(z_high), "=f"(pos_z)
            : "r"(returned), "i"(lbl_8020C868));

        menu->actors[5] = actor;
        pose_actor = returned;
        {
            register int mode asm("r4");
            register float px asm("fr1");
            register float py asm("fr2");
            register float pz asm("fr3") = pos_z;
            register float angle asm("fr4") = 0.0f;
            register float scale asm("fr5") = 1.0f;
            asm("li %2,1\n\t"
                "lfs %0,%3@l(%5)\n\t"
                "lfs %1,%4@l(%6)"
                : "=f"(px), "=f"(py), "=&r"(mode)
                : "i"(lbl_8020C860), "i"(lbl_8020C864),
                  "b"(x_high), "b"(y_high), "f"(pz), "f"(scale));
            asm("" : "+f"(angle) : "r"(mode), "f"(pz));
            fn_8018A6A0(pose_actor, mode, px, py, pz, angle, scale);
        }
    }
    fn_800F93A4((unsigned char *)actor, 0xEC, 30, 0x101, 0);
    actor->flags &= ~4u;

    actor = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 255,
                         0.0f, 0.0f, 0.0f, 0x202, 255, 0);
    menu->actors[6] = actor;
    pose_actor = actor;
    {
        register int mode asm("r4");
        register float px asm("fr1");
        register float py asm("fr2");
        register float pz asm("fr3") = -52.0f;
        register float angle asm("fr4") = 0.0f;
        register float scale asm("fr5") = 1.0f;
        asm("lfs %0,%3@l(%5)\n\t"
            "lfs %1,%4@l(%6)\n\t"
            "li %2,1"
            : "=f"(px), "=f"(py), "=&r"(mode)
            : "i"(lbl_8020C860), "i"(lbl_8020C864),
              "b"(x_high), "b"(y_high));
        asm("" : "+f"(angle) : "r"(mode), "f"(pz));
        fn_8018A6A0(pose_actor, mode, px, py, pz, angle, scale);
    }
    fn_800F93A4((unsigned char *)actor, 0xEA, 20, 0x101, 0);
    actor->flags &= ~4u;
    actor->data_e4 = lbl_80249054;
}

void fn_801836C0(void *event, int enabled)
{
    unsigned char *bytes = event;
    unsigned char *actor0 = *(unsigned char **)(bytes + 0xE8);
    unsigned char *actor1 = *(unsigned char **)(bytes + 0xEC);
    unsigned char *actor2 = *(unsigned char **)(bytes + 0xF0);
    unsigned char *actor3 = *(unsigned char **)(bytes + 0xF4);
    unsigned char *actor4 = *(unsigned char **)(bytes + 0xF8);
    unsigned char *actor5 = *(unsigned char **)(bytes + 0xFC);
    unsigned char *actor6 = *(unsigned char **)(bytes + 0x100);

    if (enabled == 1) {
        *(unsigned int *)(actor0 + 0x8C) |= 4;
        *(unsigned int *)(actor1 + 0x8C) |= 4;
        *(unsigned int *)(actor2 + 0x8C) |= 4;
        *(unsigned int *)(actor3 + 0x8C) |= 4;
        *(unsigned int *)(actor4 + 0x8C) |= 4;
        *(unsigned int *)(actor5 + 0x8C) |= 4;
        *(unsigned int *)(actor6 + 0x8C) |= 4;
    } else {
        *(unsigned int *)(actor0 + 0x8C) &= ~4u;
        *(unsigned int *)(actor1 + 0x8C) &= ~4u;
        *(unsigned int *)(actor2 + 0x8C) &= ~4u;
        *(unsigned int *)(actor3 + 0x8C) &= ~4u;
        *(unsigned int *)(actor4 + 0x8C) &= ~4u;
        *(unsigned int *)(actor5 + 0x8C) &= ~4u;
        *(unsigned int *)(actor6 + 0x8C) &= ~4u;
    }
}

void *fn_80183794(float x, float y, float z, float value)
{
    extern void *fn_800C513C(int, int, void *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    float position[3];
    struct Effect {
        unsigned char pad00[0x78];
        float value;
        unsigned char pad7C[0x4E];
        unsigned char state;
        unsigned char padCB[5];
        unsigned int flags;
    } *effect;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    effect = fn_800C513C(0x3EA, 0x22, position);
    effect->state = 0;
    effect->flags |= 0x80;
    effect->value = value;
    fn_800C52FC(effect, 0, 0xFE, 8, 1.0f, 0, 2.0f, 0.0f, 0.0f);
    return effect;
}

void fn_80183830(void *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void fn_800E9668(void *, float *);
    unsigned char *bytes = event;
    unsigned char *actor;

    switch (bytes[0x92]) {
    case 0:
        *(short *)(bytes + 0xA0) = 0;
        ++bytes[0x92];
    case 1:
        if (++*(short *)(bytes + 0xA0) > 119) {
            actor = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 255,
                                0.0f, 0.0f, 0.0f, 0x202, 255, 0);
            *(void **)(bytes + 0x118) = actor;
            fn_8018A6A0(actor, 1, 194.45f, 927.22f, -1174.69f, 0.8f, 1.0f);
            *(float *)(actor + 0x74) = 0.0f;
            *(float *)(actor + 0x6C) = 0.6f;
            *(float *)(actor + 0x70) = 1.3f;
            *(float *)(actor + 0x270) = 20.0f;

            actor = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 255,
                                0.0f, 0.0f, 0.0f, 0x202, 255, 0);
            *(void **)(bytes + 0x11C) = actor;
            fn_8018A6A0(actor, 1, 132.64f, 617.22f, -1207.55f, 0.5f, 1.0f);
            *(float *)(actor + 0x74) = 0.0f;
            *(float *)(actor + 0x6C) = 0.6f;
            *(float *)(actor + 0x70) = 1.3f;
            *(float *)(actor + 0x270) = 30.0f;

            actor = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 255,
                                0.0f, 0.0f, 0.0f, 0x202, 255, 0);
            *(void **)(bytes + 0x120) = actor;
            fn_8018A6A0(actor, 1, 185.62f, 347.22f, -1179.38f, 0.7f, 1.0f);
            *(float *)(actor + 0x74) = 0.0f;
            *(float *)(actor + 0x6C) = 0.6f;
            *(float *)(actor + 0x70) = 1.3f;
            *(float *)(actor + 0x270) = 40.0f;
            *(short *)(bytes + 0xA0) = 0;
            ++bytes[0x92];
        }
        break;
    case 2:
        actor = *(unsigned char **)(bytes + 0x118);
        fn_800E9668(actor, (float *)(actor + 0x268));
        actor = *(unsigned char **)(bytes + 0x11C);
        fn_800E9668(actor, (float *)(actor + 0x268));
        actor = *(unsigned char **)(bytes + 0x120);
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

extern unsigned char *lbl_803381B0;
extern int fn_80183AD4(void* event, int destination, int subdestination);

void fn_80183AA4(void* event)
{
    fn_80183AD4(*(void **)(lbl_803381B0 + 0x20), 0, 4);
}

int fn_80183AD4(void *event, int destination, int subdestination)
{
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_800E2A5C(int);
    extern void fn_8018A344(int, int);
    extern void fn_800FC5E0(int);
    extern void fn_8019CAC0(void *);
    extern void fn_8012A1C0(int);
    extern int fn_8012A200(int);
    extern int fn_80113124(void *);
    extern void fn_8011B8BC(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8012A0E4(int, int);
    extern void *memset_like();
    extern void fn_8019CF9C(void *);
    extern unsigned int lbl_8026E958[];
    extern const float lbl_8020C8C8[];
    struct Position { float v[3]; };
    extern const struct Position lbl_8020C5F8[];
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *camera = *(unsigned char **)(context + 0x18);
    struct Position position = lbl_8020C5F8[0];

    switch (bytes[0x92]) {
    case 0: {
        int handle = fn_800E28FC(0x04000000, 0, 255, 1, 0);
        unsigned char *current = lbl_803381B0;
        *(int *)(bytes + 0x198) = handle;
        *(unsigned int *)(current + 0xA8C) |= 0x08000000u;
        *(float *)(camera + 0x18) = lbl_8020C8C8[0];
        ++bytes[0x92];
        break;
    }
    case 1:
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02CF8040u;
            ++bytes[0x92];
        }
        break;
    case 2: {
        unsigned char *current;
        fn_800E2A5C(*(int *)(bytes + 0x198));
        fn_8018A344(3, 3);
        current = lbl_803381B0;
        *(unsigned int *)(current + 0xA70) &= ~0x80u;
        *(unsigned int *)(current + 0xA70) &= ~8u;
        fn_800FC5E0(0);
        fn_8019CAC0(*(void **)(bytes + 0x158));
        fn_8012A1C0(0);
        ++bytes[0x92];
        break;
    }
    case 3:
        if (fn_8012A200(0))
            ++bytes[0x92];
        break;
    case 4:
        if (fn_80113124(event)) {
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 64, 0);
            ++bytes[0x92];
        }
        break;
    case 5:
        if (!fn_8012A200(0)) return 0;
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            fn_8011B8BC(0);
            fn_8011B8BC(34);
            ++bytes[0x92];
        }
        break;
    case 6:
        *(unsigned short *)(bytes + 0xA2) = 0;
        switch ((signed char)context[0xF1]) {
        case 0:
            bytes[0x92] = 10;
            break;
        case 1:
            if (!(*(unsigned int *)(context + 0xD4) & 1)) {
                *(unsigned short *)(bytes + 0xA2) = 1;
                *(unsigned int *)(context + 0xD4) |= 1;
            }
            {
                unsigned char *current = lbl_803381B0;
                if (!(*(unsigned int *)(current + 0xD4) & 0x100)) {
                    *(unsigned short *)(bytes + 0xA2) |= 0x10;
                    *(unsigned int *)(current + 0xD4) |= 0x100;
                }
            }
            break;
        case 2:
            if (!(*(unsigned int *)(context + 0xD4) & 2)) {
                *(unsigned short *)(bytes + 0xA2) = 2;
                *(unsigned int *)(context + 0xD4) |= 2;
            }
            {
                unsigned char *current = lbl_803381B0;
                if (!(*(unsigned int *)(current + 0xD4) & 0x200)) {
                    *(unsigned short *)(bytes + 0xA2) |= 0x20;
                    *(unsigned int *)(current + 0xD4) |= 0x200;
                }
            }
            break;
        case 3: {
            unsigned char *current = lbl_803381B0;
            if (!(*(unsigned int *)(current + 0xD4) & 0x400)) {
                *(unsigned short *)(bytes + 0xA2) = 0x40;
                *(unsigned int *)(current + 0xD4) |= 0x400;
            }
            break;
        }
        }
        if (*(unsigned short *)(bytes + 0xA2) & 0xF)
            bytes[0x92] = 7;
        else if (*(unsigned short *)(bytes + 0xA2) & 0xF0)
            bytes[0x92] = 11;
        else
            bytes[0x92] = 14;
        break;
    case 7:
        *(void **)(bytes + 0x158) = fn_800C5228(0x334, 0, position.v, 7);
        if (*(unsigned short *)(bytes + 0xA2) & 1)
            *(void **)(bytes + 0x15C) = fn_800C5228(0x3A4, 0, position.v, 6);
        else if (*(unsigned short *)(bytes + 0xA2) & 2)
            *(void **)(bytes + 0x15C) = fn_800C5228(0x3A5, 0, position.v, 6);
        fn_8012A0E4(0, 12);
        ++bytes[0x92];
        break;
    case 8:
        fn_800E2A5C(*(int *)(bytes + 0x198));
        ++bytes[0x92];
        break;
    case 9:
        if (lbl_8026E958[0] & 0x100) {
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 64, 0);
            ++bytes[0x92];
        }
        break;
    case 10:
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            fn_8019CAC0(*(void **)(bytes + 0x158));
            fn_8019CAC0(*(void **)(bytes + 0x15C));
            *(void **)(bytes + 0x158) = 0;
            *(void **)(bytes + 0x15C) = 0;
            ++bytes[0x92];
        }
        break;
    case 11:
        if (*(unsigned short *)(bytes + 0xA2) & 0x40)
            *(void **)(bytes + 0x158) = fn_800C5228(0x4C0, 0, position.v, 6);
        else if (*(unsigned short *)(bytes + 0xA2) & 0x20)
            *(void **)(bytes + 0x158) = fn_800C5228(0x4BF, 0, position.v, 6);
        else if (*(unsigned short *)(bytes + 0xA2) & 0x10)
            *(void **)(bytes + 0x158) = fn_800C5228(0x4BE, 0, position.v, 6);
        if ((*(unsigned short *)(bytes + 0xA2) & 0xF0) &&
            !(*(unsigned short *)(bytes + 0xA2) & 0xF))
            fn_8012A0E4(0, 12);
        ++bytes[0x92];
        break;
    case 12:
        fn_800E2A5C(*(int *)(bytes + 0x198));
        ++bytes[0x92];
        break;
    case 13:
        if (lbl_8026E958[0] & 0x100) {
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, 255, 64, 0);
            ++bytes[0x92];
        }
        break;
    case 14:
        if (fn_800E2A20(*(int *)(bytes + 0x198))) {
            fn_8019CAC0(*(void **)(bytes + 0x158));
            *(void **)(bytes + 0x158) = 0;
            ++bytes[0x92];
        }
        break;
    case 15:
        context[0xC97] = 1;
        lbl_803381B0[0x158] = destination;
        lbl_803381B0[0x159] = subdestination;
        memset_like(lbl_803381B0 + 0x104, 0, 0x40);
        fn_8019CF9C(event);
        return 1;
    }
    return 0;
}

void fn_80184040(void)
{
    extern void fn_8019C444(void *);
    extern void fn_8019C5C0(void *);
    extern void fn_8019C7CC(void *);
    extern void fn_8019C964(void *);
    extern void fn_8019CAC0(void *);
    unsigned char *entry;

    for (entry = *(unsigned char **)(lbl_803381B0 + 0x0);
         entry < *(unsigned char **)(lbl_803381B0 + 0x0) +
                 *(unsigned int *)(lbl_803381B0 + 0x34) * 0xFA8;
         entry += 0xFA8) {
        fn_8019C444(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x4);
         entry < *(unsigned char **)(lbl_803381B0 + 0x4) +
                 *(unsigned int *)(lbl_803381B0 + 0x38) * 0x1270;
         entry += 0x1270) {
        fn_8019C5C0(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x8);
         entry < *(unsigned char **)(lbl_803381B0 + 0x8) +
                 *(unsigned int *)(lbl_803381B0 + 0x3C) * 0xA88;
         entry += 0xA88) {
        fn_8019C7CC(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0xC);
         entry < *(unsigned char **)(lbl_803381B0 + 0xC) +
                 *(unsigned int *)(lbl_803381B0 + 0x40) * 0x7C8;
         entry += 0x7C8) {
        fn_8019C964(entry);
    }
    for (entry = *(unsigned char **)(lbl_803381B0 + 0x10);
         entry < *(unsigned char **)(lbl_803381B0 + 0x10) +
                 *(unsigned int *)(lbl_803381B0 + 0x44) * 0x388;
         entry += 0x388) {
        fn_8019CAC0(entry);
    }
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02080000u;
}

void fn_801841C8(void* event)
{
    unsigned char* bytes = event;
    if (bytes[0x90] == 0) {
        bytes[0x90]++;
    }
}

void fn_801841E0(void *event)
{
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    extern unsigned char lbl_80249340[];
    extern unsigned char lbl_80249338[];

    fn_8018D1FC(event, 1, lbl_80249340, lbl_80249338, 0);
}

void fn_80184218(void *event)
{
    extern unsigned char lbl_80249354[];
    extern unsigned char lbl_8024934C[];
    extern void fn_8018D1FC(void *actor, int count, void *conditions, void *events, int flag);
    fn_8018D1FC(event, 1, lbl_80249354, lbl_8024934C, 1);
}

void fn_80184250(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned char *lbl_80338248;
    extern int fn_8018ADAC(void *, int);
    extern void fn_8012A1C0(int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern int fn_80192AA0(int);
    extern int fn_80192C20(int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_8012A0E4(int, int);
    extern void fn_8018A344(int, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A6A0(void *, int, float, float, float, float, float);
    extern void fn_800050EC(int, int, int);
    extern void fn_80005078(float, float, float, float, float, float);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_80005378(int, int, float);
    extern void fn_80192640(float *, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern float fn_800EAC80(float, float, float, float);
    extern void fn_8018B3E4(int, int, int, int);
    extern int fn_8018AF60(void *, int);
    extern int fn_8012A200(int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    struct Position { float x, y, z; };
    unsigned char *bytes = event;
    unsigned char *context = lbl_803381B0;
    unsigned char *actor = *(unsigned char **)(bytes + 0xD8);
    unsigned char *camera = *(unsigned char **)(context + 0x18);
    unsigned char *player = lbl_802C6280;
    unsigned char *other = *(unsigned char **)(bytes + 0xE4);
    unsigned char *spawn, *child, *effect;
    unsigned char *joint1, *joint2, *screen1, *screen2, *screen3;
    float value;
    unsigned char *current1, *current2, *current3, *current4, *current5, *current6, *current7, *current8, *current9, *current10, *current11, *current12, *current13, *current14;
    int kind, mode;
    struct Position position;

    if (fn_8018ADAC(event, 0)) fn_8012A1C0(0);
    switch (bytes[0x90]) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 0xDA, 3, 3.1415927f, 255, 0.0f, 0.0f, 3.2e+03f, 0x300201, 255, 0);
        *(unsigned char **)(bytes + 0xD8) = actor;
        other = fn_8009F3C4(-1, 0x707, 0x85, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        *(unsigned char **)(bytes + 0xE4) = other;
        kind = fn_80192AA0(0);
        mode = fn_80192C20(0);
        spawn = fn_8009F3C4(-1, 0x707, kind, mode, 0.0f, 255, 5.5e+02f, 5e+02f, 0.0f, 0x202, 255, 0);
        *(unsigned char **)(bytes + 0xE0) = spawn;
        child = fn_800F47C8(-1, 7, 0xEC, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, 0);
        *(unsigned char **)(bytes + 0xEC) = child;
        fn_800EA618(child + 0x250, spawn, -1);
        *(unsigned int *)(child + 0x8C) |= 0x40;
        fn_800E348C(spawn, 4, 0, 1, 0);
        current1 = lbl_803381B0;
        *(unsigned int *)(current1 + 0xA80) |= 2;
        if (*(unsigned int *)(current1 + 0x13C) & 0x2000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            fn_8012A0E4(0, 15);
            bytes[0x90] = 100;
            break;
        }
        *(unsigned int *)(current1 + 0x13C) |= 0x2000;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x85, 3, 6);
        current2 = lbl_803381B0;
        *(unsigned int *)(current2 + 0xA70) &= ~0x80u;
        *(unsigned int *)(current2 + 0xA70) &= ~8u;
        *(unsigned int *)(current2 + 0xA70) |= 0x2000;
        fn_8018A6A0(player, 1, 0.0f, 2e+03f, -1e+02f, 0.61f, 1.0f);
        *(unsigned int *)(player + 0x17C) &= ~0x01000000u;
        *(unsigned int *)(player + 0x17C) |= 0x00800000u;
        *(unsigned int *)(player + 0x17C) &= ~0x00600000u;
        *(unsigned int *)(player + 0x17C) |= 0x00100000u;
        *(unsigned int *)(player + 0x17C) &= ~0x00080000u;
        *(unsigned int *)(player + 0x8C) &= ~4u;
        fn_8018A6A0(actor, 1, 0.0f, 2e+02f, 1e+02f, -1.92f, 1.0f);
        *(unsigned int *)(actor + 0x8C) &= ~4u;
        *(short *)(actor + 0x9D2) = 1;
        fn_8018A6A0(other, 1, -5e+03f, 2e+03f, -1e+02f, 0.0f, 1e+01f);
        *(float *)(other + 0x6C) = 1.5707964f;
        *(float *)(other + 0x70) = 1.5707964f;
        fn_800050EC(0, 0, 0);
        fn_80005078(0.0f, 2e+03f, -1e+02f, -9.53f, 7e+01f, 2.5e+02f);
        *(float *)(camera + 0x18) = 0.0f;
        fn_8012A0E4(0, 14);
        *(short *)(bytes + 0x9C) = 0;
        bytes[0x90] = 10;
        break;
    case 10:
        *(float *)(other + 0x60) += 5e+01f;
        fn_800050EC(0, 0, 1);
        joint1 = *(unsigned char **)(player + 0x84);
        fn_80005078(*(float *)(joint1 + 0xA0), *(float *)(joint1 + 0xA4), *(float *)(joint1 + 0xA8), -9.53f, 7e+01f, 2.5e+02f);
        if (*(float *)(other + 0x60) > -1e+03f) {
            position = *(struct Position *)(player + 0x60);
            effect = fn_800C513C(0x22C, 0, (float *)&position);
            if (effect) {
                fn_800C52FC(effect, 0x8000, 240, 16, 0.96f, 0, 1e+01f, 0.0f, 0.0f);
                *(short *)(effect + 0x226) = 6;
                *(unsigned int *)(effect + 0x22C) = 0x40000;
            }
            *(float *)(player + 0x60) = 0.0f;
            *(float *)(player + 0x64) = 2e+03f;
            *(float *)(player + 0x68) = -1e+02f;
            *(float *)(player + 0x70) = 0.61f;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 11:
        *(float *)(other + 0x60) += 5e+01f;
        if ((*(short *)(bytes + 0x9C))++ > 30) {
            *(unsigned int *)(player + 0x8C) |= 4;
            fn_800F93A4(player, 6, 0, 0, 6);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 12:
        *(float *)(other + 0x60) += 5e+01f;
        if (*(float *)(other + 0x60) > 5e+03f) *(unsigned int *)(other + 0x8C) &= ~4u;
        *(float *)(player + 0x64) -= 2e+01f;
        if ((*(short *)(bytes + 0x9C))++ > 20) {
            fn_800050EC(0, 0, 1);
            joint2 = *(unsigned char **)(player + 0x84);
            fn_80005078(*(float *)(joint2 + 0xA0), *(float *)(joint2 + 0xA4), *(float *)(joint2 + 0xA8), -9.53f, 7e+01f, 2.5e+02f);
            current3 = lbl_803381B0;
            *(float *)(current3 + 0x1BFC) = 0.3f;
            *(float *)(current3 + 0x1C00) = 0.3f;
        }
        {
            /* Empty constraints preserve ProDG argument scheduling. */
            register float ground asm("fr13") = 0.0f;
            if (*(float *)(player + 0x64) <= ground) {
                register int animation_flags asm("r6") = 0;
                register int animation_speed asm("r7") = 5;
                asm("" : : "r"(animation_flags), "r"(animation_speed), "f"(ground));
                *(float *)(player + 0x64) = ground;
                {
                    register int animation_frame asm("r5") = 0;
                    register unsigned char *argument asm("r3") = player;
                    asm("" : : "r"(animation_frame), "r"(argument), "m"(*(float *)(player + 0x64)));
                    fn_800F93A4(argument, 1, 0, 0, 5);
                }
                fn_80005378(2, 10, 1e+01f);
                fn_80192640((float *)(player + 0x60), 1.0f);
                fn_800050EC(0, 0, 0);
                fn_80004FF8(-0.48f, 4e+01f, 32.56f, 0.24f, 5.76f, 12e+01f);
                *(float *)(camera + 0x18) = -0.63f;
                *(short *)(bytes + 0x9C) = 0;
                ++bytes[0x90];
            }
            break;
        }
    case 13:
        if ((*(short *)(bytes + 0x9C))++ > 60) {
            {
                register unsigned char *argument asm("r3") = player;
                asm("" : : "r"(argument));
                fn_800F93A4(argument, 0, 0, 1, 60);
            }
            *(unsigned int *)(actor + 0x8C) |= 4;
            fn_800F93A4(actor, 6, 0, 192, 0);
            *(float *)(actor + 0x60) = 0.0f;
            *(float *)(actor + 0x64) = 1e+02f;
            *(float *)(actor + 0x68) = 6e+01f;
            *(float *)(actor + 0x70) = 0.61f;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 14:
        *(float *)(actor + 0x64) -= 2e+01f;
        if (*(float *)(actor + 0x64) <= 0.0f) {
            *(float *)(actor + 0x64) = 0.0f;
            fn_80005378(2, 10, 1e+01f);
            fn_80192640((float *)(actor + 0x60), 1.0f);
            fn_800F93A4(actor, 1, 0, 0, 5);
            *(short *)(bytes + 0x9C) = 0;
            bytes[0x90] = 20;
        }
        break;
    case 20:
        if ((*(short *)(bytes + 0x9C))++ > 40) {
            {
                register unsigned char *argument asm("r3") = actor;
                asm("" : : "r"(argument));
                fn_800F93A4(argument, 1, 0, 0x80000000, 0);
            }
            fn_800A42C4(actor, 0x80000002, 0, 3, 60);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2e+01f, 2e+01f, 95.0f, 0.11f, -2.54f, 14e+01f);
            *(unsigned int *)(player + 0x8C) &= ~4u;
            *(float *)(actor + 0x60) = 0.0f;
            *(float *)(actor + 0x64) = 0.0f;
            *(float *)(actor + 0x68) = 6e+01f;
            *(float *)(actor + 0x70) = 1.0f;
            *(float *)(camera + 0x18) = 3.14f;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 21:
        *(float *)(actor + 0x70) += -0.029000001f;
        if (*(float *)(actor + 0x70) <= -2.48) *(float *)(actor + 0x70) = -2.48f;
        fn_800050EC(0, 0, 1);
        value = fn_800EAC80(2e+01f, 1e+02f, *(short *)(bytes + 0x9C), 12e+01f);
        current4 = lbl_803381B0;
        *(float *)(current4 + 0x1B04) = *(float *)(current4 + 0x1AF8) = value;
        if ((*(short *)(bytes + 0x9C))++ > 120) {
            screen1 = lbl_80338248;
            *(unsigned int *)(screen1 + 0) |= 1;
            *(float *)(screen1 + 4) = *(unsigned int *)(current4 + 0xAC) / 2;
            *(float *)(screen1 + 8) = *(unsigned int *)(current4 + 0xB0) / 2;
            *(unsigned int *)(current4 + 0xA98) |= 0x100;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 22:
        if ((*(short *)(bytes + 0x9C))++ > 120) {
            current5 = lbl_803381B0;
            *(unsigned int *)(current5 + 0xA98) &= ~0x100u;
            fn_800A42C4(actor, 0x80000005, 0, 0, 5);
            *(unsigned int *)(actor + 0x17C) &= ~0x01000000u;
            *(unsigned int *)(actor + 0x17C) |= 0x00800000u;
            *(unsigned int *)(actor + 0x17C) &= ~0x00400000u;
            *(unsigned int *)(actor + 0x17C) |= 0x00200000u;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 23:
        *(float *)(actor + 0x70) += -0.028571429f;
        if (*(float *)(actor + 0x70) <= -3.48) *(float *)(actor + 0x70) = -3.48f;
        if ((*(short *)(bytes + 0x9C))++ > 35) {
            screen2 = lbl_80338248;
            current6 = lbl_803381B0;
            *(unsigned int *)(screen2 + 0) |= 1;
            *(float *)(screen2 + 4) = *(unsigned int *)(current6 + 0xAC) / 2;
            *(float *)(screen2 + 8) = *(unsigned int *)(current6 + 0xB0) / 2;
            *(unsigned int *)(current6 + 0xA98) |= 0x500;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2e+01f, 8e+01f, 95.0f, 0.11f, -2.54f, 18e+01f);
            current7 = lbl_803381B0;
            *(float *)(current7 + 0x1BFC) = 0.1f;
            *(float *)(current7 + 0x1C00) = 0.1f;
            *(float *)(actor + 0x70) = -3.48f;
            fn_8018B3E4(0x488, 120, 0, 0);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 24:
        if ((*(short *)(bytes + 0x9C))++ > 120) {
            current8 = lbl_803381B0;
            *(unsigned int *)(current8 + 0xA98) &= ~0x100u;
            *(unsigned int *)(current8 + 0xA98) &= ~0x400u;
            *(unsigned int *)(actor + 0x8C) &= ~4u;
            *(unsigned int *)(player + 0x8C) |= 4;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 7e+01f, -95.0f, 0.11f, -0.6f, 14e+01f);
            *(float *)(camera + 0x18) = -0.28f;
            *(float *)(player + 0x70) = 0.0f;
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 25:
        if ((*(short *)(bytes + 0x9C))++ > 30) {
            fn_800F93A4(player, 46, 0, 0, 10);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 26:
        if ((*(short *)(bytes + 0x9C))++ > 60) {
            screen3 = lbl_80338248;
            current9 = lbl_803381B0;
            *(unsigned int *)(screen3 + 0) |= 1;
            *(float *)(screen3 + 4) = *(unsigned int *)(current9 + 0xAC) / 2;
            *(float *)(screen3 + 8) = *(unsigned int *)(current9 + 0xB0) / 2;
            *(unsigned int *)(current9 + 0xA98) |= 0x500;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(0.0f, 7e+01f, -95.0f, 0.11f, -0.6f, 18e+01f);
            current10 = lbl_803381B0;
            *(float *)(current10 + 0x1BFC) = 0.1f;
            *(float *)(current10 + 0x1C00) = 0.1f;
            *(float *)(player + 0x70) = -0.8f;
            fn_8018B3E4(0x489, 120, 0, 0);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 27:
        if ((*(short *)(bytes + 0x9C))++ > 120) {
            current11 = lbl_803381B0;
            *(unsigned int *)(current11 + 0xA98) &= ~0x100u;
            *(unsigned int *)(current11 + 0xA98) &= ~0x400u;
            *(short *)(bytes + 0x9C) = 0;
            bytes[0x90] = 100;
        }
        break;
    case 100:
        ++bytes[0x90];
        break;
    case 101:
        if (fn_8018AF60(event, 0)) break;
        current12 = lbl_803381B0;
        if (*(unsigned int *)(current12 + 0xA70) & 4) {
            if (!fn_8012A200(0)) break;
            fn_8012A0E4(0, 15);
        }
        bytes[0x90] = 110;
    case 110:
        fn_8018AB50(player, 1, 0.0f, 2.9e+03f, 0.0f);
        current13 = lbl_803381B0;
        if (!(*(unsigned int *)(current13 + 0xA70) & 0x8000))
            fn_8018AB50(actor, 1, 0.0f, 31e+02f, 3.1415927f);
        *(short *)(actor + 0x9D2) = 0;
        *(unsigned int *)(actor + 0x17C) &= ~0x00800000u;
        *(unsigned int *)(actor + 0x17C) |= 0x01400000u;
        *(unsigned int *)(actor + 0x17C) &= ~0x00200000u;
        *(unsigned int *)(other + 0x7A8) |= 0x80000000u;
        fn_8012A0E4(0, 8);
        current14 = lbl_803381B0;
        *(unsigned int *)(current14 + 0xC5C) |= 0x80000000u;
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80185120(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_8018ADAC(void *, int);
    extern int fn_80188E78(void *, int);
    extern int fn_8018AF60(void *, int);
    extern void fn_8019C7CC(void *);
    extern void fn_801894D8(int);
    extern void fn_8018AB50(void *, int, float, float, float);
    extern void fn_8018A744(void *, int);
    extern void fn_8019CF9C(void *);
    unsigned char *bytes = event;
    unsigned char *actor = lbl_802C6280;

    fn_8018ADAC(event, 0);
    switch (bytes[0x90]) {
    case 0:
        ++bytes[0x90];
    case 1:
        if (fn_80188E78(event, 6))
            bytes[0x90] = 100;
        break;
    case 100:
        ++bytes[0x90];
        break;
    case 101:
        if (fn_8018AF60(event, 4))
            break;
        bytes[0x90] = 110;
    case 110:
        fn_8019C7CC(*(void **)(bytes + 0xD8));
        fn_8019C7CC(*(void **)(bytes + 0xDC));
        fn_801894D8(1);
        fn_8018AB50(actor, 1, 0.0f, 3000.0f, 0.0f);
        fn_8018A744(event, 0);
        fn_8019CF9C(event);
        break;
    }
}

void fn_80185230(void *event)
{
    extern int fn_8009F7C4(int kind);
    extern void fn_8018A344(int mode, int flag);
    extern void fn_8009FEC0(int kind, int state, unsigned int mask);
    extern void fn_8012A1C0(int channel);
    extern int fn_80129D10(int channel, int sound);
    extern const float lbl_8020C9C8[];
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern int fn_800E2A20(unsigned int index);
    extern void fn_800D75D4(int group);
    extern void fn_800E2A5C(int index);
    extern int fn_8012A200(int channel);
    extern int fn_8018AF60(void *event, int flags);
    extern int fn_80191928(unsigned char *actor, int next_a, int next_b);
    unsigned char *bytes = event;

    switch (bytes[0x90]) {
    case 0:
        if (fn_8009F7C4(6)) {
            fn_8018A344(3, 3);
            fn_8009FEC0(6, 3, 6);
            fn_8012A1C0(0);
            fn_80129D10(1, 12);
            *(float *)(lbl_803381B0 + 0x52478) = lbl_8020C9C8[0];
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, 0, -1, 60, 0);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 1:
        *(float *)(lbl_803381B0 + 0x52478) = lbl_8020C9C8[0];
        if (fn_800E2A20(*(unsigned int *)(bytes + 0x198))) {
            fn_800D75D4(11);
            fn_800E2A5C(*(int *)(bytes + 0x198));
            *(int *)(bytes + 0x198) = fn_800E28FC(0x04000000, -1, 255, 20, 0);
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x400) &&
            fn_800E2A20(*(unsigned int *)(bytes + 0x198))) {
            *(short *)(bytes + 0x9C) = 0;
            ++bytes[0x90];
        }
        break;
    case 3:
        if ((*(short *)(bytes + 0x9C))++ > 29) {
            *(short *)(bytes + 0x9C) = 0;
            bytes[0x90] = 100;
        }
        break;
    case 100:
        ++bytes[0x90];
        break;
    case 101:
        if (fn_8012A200(0) && !fn_8018AF60(event, 4)) {
            ++bytes[0x90];
        }
        break;
    case 102:
        fn_80191928(bytes, 6, 4);
        break;
    }
}

extern unsigned char *lbl_803381B0;

void fn_80185440(void)
{
    *(unsigned int *)(lbl_803381B0 + 0xA90) &= 0x07FFFFFFu;
}

int fn_80185454(void)
{
    return (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0xF8000000u) != 0;
}

void fn_80185470(void *event)
{
    struct Table4 { float v[4]; };
    struct Table2 { float v[2]; };
    extern const struct Table4 lbl_8020C9CC[];
    extern const struct Table2 lbl_8020C9DC[], lbl_8020C9E4[];
    extern const float lbl_8020C9EC[];
    extern void *fn_8009F844(int kind);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_80185440(void);
    struct Table4 positions = lbl_8020C9CC[0];
    struct Table2 first = lbl_8020C9DC[0];
    struct Table2 second = lbl_8020C9E4[0];
    unsigned char *bytes = event;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *actor = fn_8009F844(6);

    if (bytes[0x90] == 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x80000000u)
            bytes[0x90] = 1;
        if (bytes[0x90] == 0) {
            if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x40000000u)
                bytes[0x90] = 2;
            if (bytes[0x90] == 0) {
                if (*(unsigned int *)(lbl_803381B0 + 0xA90) & 0x20000000u)
                    bytes[0x90] = 3;
            }
        }
    }
    switch (bytes[0x90]) {
    case 0:
        *(float *)(bytes + 0xA4) = lbl_8020C9EC[0];
        if (actor && (*(unsigned int *)(actor + 0xA14) & 0x400)) {
            fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255,
                        0.0f, 0.0f, *(float *)(actor + 0x18C), 0x202, 0);
            *(unsigned int *)(actor + 0xA14) &= ~0x400u;
        }
        break;
    case 1:
        *(float *)(bytes + 0xA4) -= delta;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255,
                        0.0f, 0.0f, positions.v[bytes[0x91]], 0x202, 0);
            *(float *)(bytes + 0xA4) = lbl_8020C9EC[0];
            if (++bytes[0x91] > 3) {
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x90] = 0;
                bytes[0x91] = 0;
                fn_80185440();
            }
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) -= delta;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255,
                        0.0f, 0.0f, positions.v[3 - bytes[0x91]], 0x202, 0);
            *(float *)(bytes + 0xA4) = lbl_8020C9EC[0];
            if (++bytes[0x91] > 3) {
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x90] = 0;
                bytes[0x91] = 0;
                fn_80185440();
            }
        }
        break;
    case 3:
        *(float *)(bytes + 0xA4) -= delta;
        if (*(float *)(bytes + 0xA4) < 0.0f) {
            fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255,
                        0.0f, 0.0f, first.v[bytes[0x91]], 0x202, 0);
            fn_800F47C8(-1, 0x40007, 150, 0, 0.0f, 255,
                        0.0f, 0.0f, second.v[bytes[0x91]], 0x202, 0);
            *(float *)(bytes + 0xA4) = lbl_8020C9EC[0];
            if (++bytes[0x91] > 1) {
                *(float *)(bytes + 0xA4) = 0.0f;
                bytes[0x90] = 0;
                bytes[0x91] = 0;
                fn_80185440();
            }
        }
        break;
    }
}

extern void (*lbl_80249360[5])(void* event);

void fn_801857CC(void* event)
{
    lbl_80249360[((unsigned char*)event)[0x90]](event);
}

void fn_80185804(void *event)
{
    extern unsigned char lbl_8030BAE0[];
    extern unsigned int lbl_803381B4;
    extern void *memset_like();
    unsigned char *context = lbl_803381B0;
    unsigned int *flags;

    *(unsigned int *)(context + 0xA98) &= ~0x00008000u;
    *(unsigned int *)(context + 0xA80) |= 0x036D8000u;
    memset_like(lbl_8030BAE0, 0, 0x294);
    {
        unsigned char *current = lbl_803381B0;

        *(unsigned int *)(current + 0xA70) |= 0x08000000u;
        flags = &lbl_803381B4;
        *flags &= ~0x00080000u;
        {
            int state;

            if (*(unsigned short *)(current + 0x15A) == 4) {
                state = 3;
            } else if (current[0x15B] == 0 ||
                       *(unsigned short *)(current + 0x15A) == 0x501) {
                *flags |= 0x00080000u;
                ((unsigned char *)event)[0x90] = 1;
                return;
            } else {
                state = (*flags & 0x00100000u) ? 2 : 4;
            }
            ((unsigned char *)event)[0x90] = state;
        }
    }
}

void fn_801858D0(void *event)
{
    struct MenuWidgetColorNode;
    struct MenuWidgetPositionNode;
    struct MenuWidgetScaleNode;
    struct MenuPosition {
        float x, y, z;
    };
    struct MenuWork {
        unsigned char pad[0x3C];
        void *background[15];
        void *options[3][15];
        void *selection[15];
    };
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_80187638(void);
    extern void fn_8018804C(void);
    extern void fn_8011A15C(void);
    extern void fn_80119B30(void);
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);
    extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern void fn_8019CF9C(void *);
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E958[];
    extern unsigned char lbl_8030BAE0[];
    extern void *lbl_8030BB58[], *lbl_8030BB94[], *lbl_8030BC0C[];
    extern signed char lbl_8020C9F8[], lbl_8020CA00[], lbl_8020CA1C[], lbl_8020CA28[];
    extern const int lbl_80249374[];
    extern const struct MenuPosition lbl_8020CA10[];
    unsigned char *bytes = event;
    unsigned char *left = *(unsigned char **)(bytes + 0xD8);
    unsigned char *right = *(unsigned char **)(bytes + 0xDC);
    float selection_position[3];
    struct MenuPosition position;
    unsigned char *effect;

    switch (bytes[0x91]) {
    case 0: {
        int background;
        struct MenuWork *work;
        unsigned int *flags;
        fn_800050EC(0, 0, 0);
        flags = &lbl_803381B4;
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        position.x = 256.0f;
        position.y = 224.0f;
        position.z = 0.0f;
        background = lbl_80249374[(signed char)lbl_803381B0[0x15A]];
        if (!(*flags & 0x00100000u)) {
            effect = fn_800C5228(background, 0, &position.x, 20);
            work = (struct MenuWork *)(void *)lbl_8030BAE0;
            work->background[0] = effect;
            fn_80187638();
        }
        if (*flags & 0x00100000u) {
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 0.0f, 255, 0.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            *(void **)(bytes + 0xDC) = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 3.1415927f, 255, 1.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x2C4) &= ~0x00040000u;
            *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x2C4) &= ~0x00040000u;
            bytes[0x91] = 10;
            goto setup_second_menu;
        }
        fn_8011A15C();
        selection_position[0] = 340.0f;
        selection_position[1] = 280.0f;
        selection_position[2] = 0.0f;
        fn_8011B688(lbl_8020C9F8, 90, 300, 16, 0.4f, work->options[0]);
        fn_8011B688(lbl_8020CA00, 220, 300, 16, 0.4f, work->options[1]);
        effect = fn_800C5228(0x33B, 0, selection_position, 19);
        work->selection[0] = effect;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        fn_8011B53C((struct MenuWidgetColorNode **)work->selection, 255.0f, 255.0f, 255.0f, 1.0f);
        *(float *)(bytes + 0xAC) = 1.0f;
        ++bytes[0x91];
        /* Fall through. */
    }
    case 1:
        if (lbl_8026E958[0] & 0x00020002) {
            if (++bytes[0x92] > 1) bytes[0x92] = 1;
            else fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00010001) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 1);
            bytes[0x92] = 1;
        } else if (lbl_8026E958[0] & 0x100) {
            if (bytes[0x92] == 0) fn_80129D10(1, 11);
            else fn_80129D10(1, 13);
            ++bytes[0x91];
        }
        if (bytes[0x92] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 300.0f, 1);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 300.0f, 0);
            *(float *)(bytes + 0xAC) += 4.0f;
            if (*(float *)(bytes + 0xAC) > 253.0f) *(float *)(bytes + 0xAC) = 1.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 254.0f - *(float *)(bytes + 0xAC));
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BC0C, *(float *)(bytes + 0xAC) / 511.0f + 1.0f, 0);
        }
        break;
    case 2:
        if (bytes[0x92] == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(event);
        } else {
            fn_8019CAC0(lbl_8030BC0C[0]);
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 0.0f, 255, 0.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            *(void **)(bytes + 0xDC) = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 3.1415927f, 255, 1.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            ++bytes[0x91];
            bytes[0x92] = 0;
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x80000000u;
        }
        break;
    case 3:
        if (left[0x91] == 2 && right[0x91] == 2) {
            struct MenuWork *work;
            unsigned int *flags;
            *(unsigned int *)(left + 0x2C4) &= ~0x00040000u;
            *(unsigned int *)(right + 0x2C4) &= ~0x00040000u;
            fn_8011B2FC(lbl_8030BB58);
            fn_8011B2FC(lbl_8030BB94);
            work = (struct MenuWork *)(void *)lbl_8030BAE0;
            fn_8019CAC0(work->background[0]);
            fn_8019CAC0(work->background[1]);
            fn_8019CAC0(work->background[2]);
            fn_8019CAC0(work->background[3]);
            fn_8019CAC0(work->background[4]);
            fn_8019CAC0(work->background[5]);
            fn_8019CAC0(work->background[6]);
            fn_8019CAC0(work->background[7]);
            fn_8019CAC0(work->background[8]);
            fn_8019CAC0(work->selection[0]);
            flags = &lbl_803381B4;
            *flags |= 0x00100000u;
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x04000000u;
            *(float *)(bytes + 0xA8) = 60.0f;
            ++bytes[0x91];
        }
        break;
    case 4:
        *(float *)(bytes + 0xA8) -= 1.0f;
        if (*(float *)(bytes + 0xA8) <= 0.0f) ++bytes[0x91];
        break;
    case 5:
        fn_800E28FC(0, 0, 255, 60, 0);
        ++bytes[0x91];
        /* Fall through. */
    case 6:
        if (fn_800E2A20(0)) {
            *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x04000000u;
            *(float *)(bytes + 0xA8) = 120.0f;
            ++bytes[0x91];
        }
        break;
    case 7:
        *(float *)(bytes + 0xA8) -= 1.0f;
        if (*(float *)(bytes + 0xA8) <= 0.0f || (lbl_8026E958[0] & 0x110)) {
            fn_800E28FC(0, 255, 0, 30, 0);
            ++bytes[0x91];
        }
        break;
    case 8:
        if (fn_800E2A20(0)) ++bytes[0x91];
        break;
    case 9:
        ++bytes[0x91];
        break;
    case 10: {
        struct MenuWork *work;
setup_second_menu:
        fn_8018804C();
        position = lbl_8020CA10[0];
        effect = fn_800C5228(0x33B, 0, &position.x, 19);
        work = (struct MenuWork *)(void *)lbl_8030BAE0;
        work->selection[0] = effect;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        fn_8011B53C((struct MenuWidgetColorNode **)work->selection, 255.0f, 255.0f, 255.0f, 1.0f);
        fn_8011B688(lbl_8020CA1C, 70, 300, 16, 0.4f, work->options[0]);
        fn_8011B688(lbl_8020CA28, 320, 300, 16, 0.4f, work->options[1]);
        *(float *)(bytes + 0xA8) = 5.0f;
        *(float *)(bytes + 0xAC) = 1.0f;
        ++bytes[0x91];
        /* Fall through. */
    }
    case 11:
        fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, *(float *)(bytes + 0xAC));
        fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, *(float *)(bytes + 0xAC));
        fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BB58, *(float *)(bytes + 0xA8), 0);
        fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BB94, *(float *)(bytes + 0xA8), 0);
        *(float *)(bytes + 0xA8) -= 0.15f;
        if (*(float *)(bytes + 0xA8) < 0.4f) *(float *)(bytes + 0xA8) = 0.4f;
        *(float *)(bytes + 0xAC) += 4.0f;
        if (*(float *)(bytes + 0xAC) > 200.0f) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            *(float *)(bytes + 0xAC) = 1.0f;
            ++bytes[0x91];
        }
        /* Fall through. */
    case 12:
        if (lbl_8026E958[0] & 0x00020002) {
            if (++bytes[0x92] > 1) bytes[0x92] = 1;
            else fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00010001) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 1);
            bytes[0x92] = 1;
        } else if (bytes[0x91] == 12 && (lbl_8026E958[0] & 0x100)) {
            if (bytes[0x92] == 1) {
                fn_80129D10(1, 15);
                if (lbl_803381B0[0x15A] & 1) fn_80129D10(1, 19);
                else fn_80129D10(1, 17);
            } else fn_80129D10(1, 11);
            ++bytes[0x91];
        }
        *(float *)(bytes + 0xA8) -= 0.15f;
        if (*(float *)(bytes + 0xA8) < 0.4f) *(float *)(bytes + 0xA8) = 0.4f;
        if (bytes[0x92] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 300.0f, 1);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 300.0f, 0);
            *(float *)(bytes + 0xAC) += 4.0f;
            if (*(float *)(bytes + 0xAC) > 253.0f) *(float *)(bytes + 0xAC) = 1.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 254.0f - *(float *)(bytes + 0xAC));
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BC0C, *(float *)(bytes + 0xAC) / 511.0f + 0.7f, 0);
        }
        break;
    case 13:
        fn_800E28FC(0, 0, 255, 75, 0);
        if (bytes[0x92] == 1) {
            left[0x91] = 1;
            right[0x91] = 1;
        }
        ++bytes[0x91];
        break;
    case 14:
        if (fn_800E2A20(0)) {
            fn_8011B2FC(lbl_8030BB58);
            fn_8011B2FC(lbl_8030BB94);
            fn_8019CAC0(lbl_8030BC0C[0]);
            ++bytes[0x91];
        }
        break;
    case 15:
        if (bytes[0x92] == 0) {
            ++bytes[0x91];
            bytes[0x92] = 0;
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
        } else {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x00100000u;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        }
        fn_8019CF9C(event);
        break;
    }
}

void fn_8018657C(void *event)
{
    struct MenuWidgetColorNode;
    struct MenuWidgetPositionNode;
    struct MenuWidgetScaleNode;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80187638(void);
    extern void fn_8018804C(void);
    extern void fn_8011A244(void);
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);
    extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern void fn_8019CF9C(void *);
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E958[];
    struct MenuWork {
        unsigned char pad[0x12C];
        void *selection[15];
    };
    extern unsigned char lbl_8030BAE0[];
    extern void *lbl_8030BB1C[];
    extern void *lbl_8030BB58[], *lbl_8030BB94[], *lbl_8030BC0C[];
    extern signed char lbl_8020CA1C[], lbl_8020CA98[], lbl_8020CAA8[];
    unsigned char *bytes = event;
    float position[3];
    unsigned char *effect;

    switch (bytes[0x91]) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        position[0] = 256.0f;
        position[1] = 224.0f;
        position[2] = 0.0f;
        lbl_8030BB1C[0] = fn_800C5228(0x33C, 0, position, 20);
        fn_80187638();
        fn_8018804C();
        ++bytes[0x91];
        /* Fall through. */
    case 1:
        fn_8011A244();
        position[0] = 350.0f;
        position[1] = 340.0f;
        position[2] = 0.0f;
        fn_8011B688(lbl_8020CA1C, 50, 300, 16, 0.4f, lbl_8030BB58);
        if (lbl_803381B0[0x160] == 0)
            fn_8011B688(lbl_8020CA98, 180, 360, 16, 0.4f, lbl_8030BB94);
        else
            fn_8011B688(lbl_8020CAA8, 180, 360, 16, 0.4f, lbl_8030BB94);
        effect = fn_800C5228(0x33B, 0, position, 19);
        ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = effect;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        fn_8011B53C((struct MenuWidgetColorNode **)((struct MenuWork *)(void *)lbl_8030BAE0)->selection, 255.0f, 255.0f, 255.0f, 1.0f);
        *(float *)(bytes + 0xAC) = 1.0f;
        ++bytes[0x91];
        /* Fall through. */
    case 2:
        if (lbl_8026E958[0] & 0x00060006) {
            if (++bytes[0x92] > 1)
                bytes[0x92] = 1;
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00090009) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 1);
            bytes[0x92] = 1;
        } else if (lbl_8026E958[0] & 0x100) {
            *(float *)(bytes + 0xA4) = 255.0f;
            *(float *)(bytes + 0xA8) = 0.0f;
            if (bytes[0x92] == 1) {
                fn_80129D10(1, 15);
                fn_80129D10(1, 21);
            } else {
                fn_80129D10(1, 11);
            }
            fn_800E28FC(0, 0, 255, 30, 0);
            ++bytes[0x91];
        }
        if (bytes[0x92] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 360.0f, 1);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 360.0f, 0);
            *(float *)(bytes + 0xAC) += 4.0f;
            if (*(float *)(bytes + 0xAC) > 253.0f)
                *(float *)(bytes + 0xAC) = 1.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 254.0f - *(float *)(bytes + 0xAC));
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BC0C, *(float *)(bytes + 0xAC) / 511.0f + 1.0f, 0);
        }
        break;
    case 3:
        if (fn_800E2A20(0)) {
            fn_8011B2FC(lbl_8030BB58);
            fn_8011B2FC(lbl_8030BB94);
            fn_8019CAC0(lbl_8030BC0C[0]);
            ++bytes[0x91];
        }
        break;
    case 4:
        if (bytes[0x92] == 0) {
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
            break;
        } else if (bytes[0x92] == 1) {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x00100000u;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        }
        fn_8019CF9C(event);
        break;
    }
}

void fn_80186AE0(void *event)
{
    struct MenuWidgetColorNode;
    struct MenuWidgetPositionNode;
    struct MenuWidgetScaleNode;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void fn_80187638(void);
    extern void *fn_801877B0(int, float, float, float);
    extern void fn_80119B30(void);
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);
    extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern void fn_8019CF9C(void *);
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E958[];
    extern unsigned char lbl_8030BAE0[];
    extern void *lbl_8030BB58[], *lbl_8030BB94[], *lbl_8030BC0C[];
    extern signed char lbl_8020C9F8[], lbl_8020CA98[], lbl_8020CAA8[];
    extern signed char lbl_8020CB08[], lbl_8020CB1C[], lbl_8020CB24[];
    struct MenuWork {
        unsigned char pad[0x3C];
        void *effects[9];
        unsigned char gap[0x12C - 0x60];
        void *selection[15];
    };
    unsigned char *bytes = event;
    unsigned char *actor0 = *(unsigned char **)(bytes + 0xD8);
    unsigned char *actor1 = *(unsigned char **)(bytes + 0xDC);
    float position[3];
    unsigned char *effect;
    signed char previous;

    switch (bytes[0x91]) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        if (lbl_803381B4 & 0x00100000u) {
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 0.0f, 255, 0.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            *(void **)(bytes + 0xDC) = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 3.1415927f, 255, 1.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            {
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(*(unsigned char **)(bytes + 0xD8) + 0x2C4) &= ~0x00040000u;
                *(unsigned int *)(*(unsigned char **)(bytes + 0xDC) + 0x2C4) &= ~0x00040000u;
                if (context[0xF1] == 0)
                    bytes[0x91] = 7;
                else
                    bytes[0x91] = 4;
            }
            goto setup_options;
        }
        position[0] = 256.0f;
        position[1] = 224.0f;
        position[2] = 0.0f;
        ((struct MenuWork *)(void *)lbl_8030BAE0)->effects[0] = fn_800C5228(0x33C, 0, position, 20);
        fn_80187638();
        position[0] = 350.0f;
        position[1] = 340.0f;
        position[2] = 0.0f;
        fn_8011B688(lbl_8020C9F8, 50, 300, 16, 0.4f, (void **)(lbl_8030BAE0 + 0x78));
        if (lbl_803381B0[0x160] == 0)
            fn_8011B688(lbl_8020CA98, 180, 360, 16, 0.4f, (void **)(lbl_8030BAE0 + 0xB4));
        else
            fn_8011B688(lbl_8020CAA8, 180, 360, 16, 0.4f, (void **)(lbl_8030BAE0 + 0xB4));
        effect = fn_800C5228(0x33B, 0, position, 19);
        ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = effect;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        fn_8011B53C((struct MenuWidgetColorNode **)((struct MenuWork *)(void *)lbl_8030BAE0)->selection, 255.0f, 255.0f, 255.0f, 1.0f);
        *(float *)(bytes + 0xAC) = 1.0f;
        ++bytes[0x91];
        break;
    case 1:
        if (lbl_8026E958[0] & 0x00020002) {
            if (++bytes[0x92] > 1)
                bytes[0x92] = 1;
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00010001) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E958[0] & 0x200) {
            fn_80129D10(1, 1);
            bytes[0x92] = 1;
        } else if (lbl_8026E958[0] & 0x100) {
            if (bytes[0x92] == 0)
                fn_80129D10(1, 11);
            else
                fn_80129D10(1, 13);
            ++bytes[0x91];
        }
        if (bytes[0x92] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 360.0f, 1);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 300.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 360.0f, 0);
            *(float *)(bytes + 0xAC) += 4.0f;
            if (*(float *)(bytes + 0xAC) > 253.0f)
                *(float *)(bytes + 0xAC) = 1.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 254.0f - *(float *)(bytes + 0xAC));
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BC0C, *(float *)(bytes + 0xAC) / 511.0f + 1.0f, 0);
        }
        break;
    case 2:
        if (bytes[0x92] == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(event);
        } else {
            fn_8019CAC0(lbl_8030BC0C[0]);
            *(void **)(bytes + 0xD8) = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 0.0f, 255, 0.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            effect = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 3.1415927f, 255, 1.0f, 0.0f, 30000.0f, 0x202, 255, 0);
            bytes[0x92] = 0;
            *(void **)(bytes + 0xDC) = effect;
            ++bytes[0x91];
        }
        break;
    case 3:
        if (actor0[0x91] == 2 && actor1[0x91] == 2) {
            *(unsigned int *)(actor0 + 0x2C4) &= ~0x00040000u;
            *(unsigned int *)(actor1 + 0x2C4) &= ~0x00040000u;
            fn_8011B2FC(lbl_8030BB58);
            fn_8011B2FC(lbl_8030BB94);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[0]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[1]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[2]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[3]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[4]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[5]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[6]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[7]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->effects[8]);
            fn_8019CAC0(((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0]);
            if (lbl_803381B0[0xF1] == 0)
                bytes[0x91] = 7;
            else
                ++bytes[0x91];
        }
        break;
    case 4:
    setup_options:
        fn_8011B688(lbl_8020CB08, 110, 80, 16, 0.3f, 0);
        ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = fn_801877B0(1, 244.0f, 144.0f, 0.35f);
        fn_8011B688(lbl_8020CB1C, 170, 224, 16, 0.4f, (void **)(lbl_8030BAE0 + 0x78));
        if (*(unsigned int *)(lbl_803381B0 + 0xD4) & 2) {
            *(short *)(bytes + 0xA0) = 2;
            fn_8011B688(lbl_8020CB24, 170, 296, 16, 0.4f, (void **)(lbl_8030BAE0 + 0xB4));
        } else
            *(short *)(bytes + 0xA0) = 1;
        ++bytes[0x91];
        break;
    case 5:
        previous = bytes[0x92];
        if (lbl_8026E958[0] & 0x00040004) {
            if (++bytes[0x92] > *(short *)(bytes + 0xA0))
                bytes[0x92] = *(short *)(bytes + 0xA0);
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00080008) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E958[0] & 0x100) {
            fn_80129D10(1, 15);
            lbl_803381B0[0xF1] = bytes[0x92] + 1;
            ++bytes[0x91];
        }
        *(float *)(bytes + 0xA8) -= 0.15f;
        if (*(float *)(bytes + 0xA8) < 0.4f)
            *(float *)(bytes + 0xA8) = 0.4f;
        switch (bytes[0x92]) {
        case 0:
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 224.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 296.0f, 1);
            break;
        case 1:
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 224.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 296.0f, 1);
            break;
        case 2:
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 224.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 296.0f, 0);
            break;
        }
        if (bytes[0x92] != previous && (bytes[0x92] == 0 || previous == 0)) {
            fn_8011B2FC(lbl_8030BC0C);
            if (bytes[0x92] == 0)
                ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = fn_801877B0(1, 244.0f, 144.0f, 0.35f);
            else
                ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = fn_801877B0(0, 244.0f, 144.0f, 0.35f);
        }
        if (*(unsigned int *)((unsigned char *)((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] + 0xD0) & 1)
            ((struct MenuWork *)(void *)lbl_8030BAE0)->selection[0] = fn_801877B0(2, 244.0f, 144.0f, 0.35f);
        break;
    case 6:
        ++bytes[0x91];
        /* Fall through. */
    case 7:
        fn_800E28FC(0, 0, 255, 75, 0);
        fn_8011B2FC(lbl_8030BB58);
        fn_8011B2FC(lbl_8030BB94);
        fn_8019CAC0(lbl_8030BC0C[0]);
        actor0[0x91] = 1;
        actor1[0x91] = 1;
        ++bytes[0x91];
        break;
    case 8:
        if (fn_800E2A20(0))
            ++bytes[0x91];
        break;
    case 9:
        {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x00100000u;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(event);
        }
        break;
    }
}

void fn_80187638(void)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    struct Player {
        unsigned char pad[0xFBC];
        void *top[3];
        unsigned int gap;
        void *bottom[3];
        unsigned char padFD8[0x28A8-0xFD8];
        float value;
        short timer;
    };
    float position[3];
    unsigned int i;
    unsigned char *effect;
    float next_x;
    unsigned int *flags = (unsigned int *)(lbl_803381B0 + 0xA8C);

    ((struct Player *)(void *)lbl_802C6280)->value = -4.0f;
    ((struct Player *)(void *)lbl_802C6280)->timer = 40;
    *flags &= ~0x02000000u;
    *flags &= ~0x00010000u;
    position[2] = 0.0f;
    position[0] = 0.0f;
    position[1] = -20.0f;
    for (i = 0; i < 3; i++) {
        effect = fn_800C5228(0, 9, position, 18);
        if (effect) {
            fn_8010EC3C(effect, 0x80);
            *(float *)(effect + 0xA8) = 255.0f;
            *(float *)(effect + 0xAC) = 255.0f;
            *(float *)(effect + 0xB0) = 255.0f;
        }
        next_x = position[0] + 256.0f;
        ((struct Player *)(void *)lbl_802C6280)->top[i] = effect;
        position[0] = next_x;
    }
    position[0] = 0.0f;
    position[1] = 468.0f;
    for (i = 0; i < 3; i++) {
        effect = fn_800C5228(0, 9, position, 18);
        position[0] += 256.0f;
        if (effect) {
            fn_8010EC3C(effect, 0x81);
            *(float *)(effect + 0xA8) = 255.0f;
            *(float *)(effect + 0xAC) = 255.0f;
            *(float *)(effect + 0xB0) = 255.0f;
        }
        ((struct Player *)(void *)lbl_802C6280)->bottom[i] = effect;
    }
}

void *fn_801877B0(int mode, float x, float y, float scale)
{
    extern int lbl_8033823C;
    extern void *fn_800C5228(int code, int priority, float *position, int layer);
    extern int fn_800C4AE4(void *effect, int code, int variant);
    struct Effect {
        unsigned char pad00[0x98];
        float scale;
        unsigned char pad9C[0x34];
        unsigned int flags;
        unsigned char padD4[0x37];
        unsigned char variant;
        unsigned char pad10C[0x116];
        unsigned short resource;
        unsigned char pad224[0x29];
        unsigned char mode;
    };
    float position[3];
    struct Effect *effect;
    int variant;

    position[0] = x;
    position[1] = y;
    position[2] = 0.0f;
    if (mode == 0) {
        lbl_8033823C = 0x330;
        effect = fn_800C5228(0x330, 0, position, 15);
        variant = 0;
    } else if (mode == 1) {
        lbl_8033823C = 0x32F;
        effect = fn_800C5228(0x32F, 0, position, 14);
        variant = 4;
    } else {
        variant = 4;
        if (lbl_8033823C == 0x331) {
            lbl_8033823C = 0x32F;
        } else {
            ++lbl_8033823C;
        }
        effect = fn_800C5228(lbl_8033823C, 0, position, 14);
    }
    effect->flags |= 0x8000;
    effect->scale = scale;
    effect->variant = variant;
    if (mode == 0) {
        effect->mode = 3;
    }
    fn_800C4AE4(effect, effect->resource, 0);
    return effect;
}

void fn_801878B8(void *event)
{
    struct MenuWidgetColorNode;
    struct MenuWidgetPositionNode;
    struct MenuWidgetScaleNode;
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_80187638(void);
    extern void fn_8018804C(void);
    extern void fn_8011A15C(void);
    extern void fn_80119B30(void);
    extern void *memset_like();
    extern void fn_8011B688(signed char *, int, int, int, float, void **);
    extern void fn_8011B53C(struct MenuWidgetColorNode **, float, float, float, float);
    extern void fn_8011B394(struct MenuWidgetPositionNode **, float, int);
    extern void fn_8011B354(struct MenuWidgetScaleNode **, float, int);
    extern void fn_8011B2FC(void **);
    extern int fn_80129D10(int, int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern int fn_800E2A20(unsigned int);
    extern void fn_8019CAC0(void *);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern void fn_8019CF9C(void *);
    extern unsigned int lbl_803381B4;
    extern unsigned int lbl_8026E958[];
    struct MenuWork {
        unsigned char pad[0x3C];
        void *background;
        unsigned char pad40[0x38];
        void *options[3][15];
        void *selection[15];
    };
    extern unsigned char lbl_8030BAE0[];
    extern void *lbl_8030BB58[], *lbl_8030BB94[], *lbl_8030BBD0[], *lbl_8030BC0C[];
    extern signed char lbl_8020C9F8[], lbl_8020CA1C[], lbl_8020CA98[], lbl_8020CAA8[];
    unsigned char *bytes = event;
    float position[3];
    unsigned char *effect;

    switch (bytes[0x91]) {
    case 0: {
        struct MenuWork *work = (struct MenuWork *)(void *)lbl_8030BAE0;
        memset_like(work, 0, 0x294);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        position[0] = 256.0f;
        position[1] = 224.0f;
        position[2] = 0.0f;
        work->background = fn_800C5228(0x33C, 0, position, 20);
        fn_80187638();
        fn_8011A15C();
        position[0] = 240.0f;
        position[1] = 340.0f;
        position[2] = 0.0f;
        effect = fn_800C5228(0x33B, 0, position, 19);
        work->selection[0] = effect;
        *(unsigned int *)(effect + 0x10C) = 0x01040100;
        fn_8011B53C((struct MenuWidgetColorNode **)work->selection, 255.0f, 255.0f, 255.0f, 1.0f);
        fn_8011B688(lbl_8020C9F8, 100, 260, 16, 0.4f, work->options[0]);
        fn_8011B688(lbl_8020CA1C, 100, 310, 16, 0.4f, work->options[1]);
        if (lbl_803381B0[0x160] == 0)
            fn_8011B688(lbl_8020CA98, 100, 360, 16, 0.4f, work->options[2]);
        else
            fn_8011B688(lbl_8020CAA8, 100, 360, 16, 0.4f, work->options[2]);
        fn_8018804C();
        *(float *)(bytes + 0xAC) = 1.0f;
        ++bytes[0x91];
        /* Fall through. */
    }
    case 1:
        if (lbl_8026E958[0] & 0x100) {
            if (bytes[0x92] == 0) {
                fn_80129D10(1, 11);
            } else if (bytes[0x92] == 1) {
                fn_80129D10(1, 11);
            } else {
                fn_80129D10(1, 15);
                fn_80129D10(1, 21);
            }
            *(float *)(bytes + 0xA4) = 255.0f;
            *(float *)(bytes + 0xA8) = 0.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
            ++bytes[0x91];
            fn_800E28FC(0, 0, 255, 30, 0);
        }
        if (lbl_8026E958[0] & 0x00040004) {
            if (++bytes[0x92] > 2)
                bytes[0x92] = 2;
            else
                fn_80129D10(1, 0);
        } else if (lbl_8026E958[0] & 0x00080008) {
            if (bytes[0x92] != 0) {
                --bytes[0x92];
                fn_80129D10(1, 0);
            }
        }
        if (bytes[0x92] == 0) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BBD0, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 260.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 310.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BBD0, 360.0f, 1);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
        } else if (bytes[0x92] == 1) {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BBD0, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 260.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 310.0f, 0);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BBD0, 360.0f, 1);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 1.0f);
        } else {
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BBD0, 255.0f, 30.0f, 255.0f, 255.0f);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB58, 260.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BB94, 310.0f, 1);
            fn_8011B394((struct MenuWidgetPositionNode **)lbl_8030BBD0, 360.0f, 0);
            *(float *)(bytes + 0xAC) += 4.0f;
            if (*(float *)(bytes + 0xAC) > 253.0f)
                *(float *)(bytes + 0xAC) = 1.0f;
            fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BC0C, 255.0f, 255.0f, 255.0f, 254.0f - *(float *)(bytes + 0xAC));
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BC0C, *(float *)(bytes + 0xAC) / 511.0f + 1.0f, 0);
        }
        break;
    case 2:
        *(float *)(bytes + 0xA4) -= 8.0f;
        *(float *)(bytes + 0xA8) += 1.0f;
        if (*(float *)(bytes + 0xA4) <= 0.0f) {
            ++bytes[0x91];
            break;
        }
        fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB58, 255.0f, 255.0f, 255.0f, *(float *)(bytes + 0xA4));
        fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BB94, 255.0f, 255.0f, 255.0f, *(float *)(bytes + 0xA4));
        fn_8011B53C((struct MenuWidgetColorNode **)lbl_8030BBD0, 255.0f, 255.0f, 255.0f, *(float *)(bytes + 0xA4));
        if (bytes[0x92] == 0)
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BB58, *(float *)(bytes + 0xA8), 0);
        else if (bytes[0x92] == 1)
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BB94, *(float *)(bytes + 0xA8), 0);
        else
            fn_8011B354((struct MenuWidgetScaleNode **)lbl_8030BBD0, *(float *)(bytes + 0xA8), 0);
        break;
    case 3:
        if (fn_800E2A20(0)) {
            fn_8011B2FC(lbl_8030BB58);
            fn_8011B2FC(lbl_8030BB94);
            fn_8011B2FC(lbl_8030BBD0);
            fn_8019CAC0(lbl_8030BC0C[0]);
            ++bytes[0x91];
        }
        break;
    case 4:
        if (bytes[0x92] == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
        } else if (bytes[0x92] == 1) {
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
        } else {
            unsigned int *flags = &lbl_803381B4;
            *flags &= ~0x00100000u;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        }
        fn_8019CF9C(event);
        break;
    }
}

void fn_8018804C(void)
{
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8011F584(void *);
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CC10[], lbl_8020CC14[], lbl_8020CC18[], lbl_8020CC1C[], lbl_8020CC20[];
    float position[3];
    unsigned char *effect;

    position[0] = lbl_8020CC10[0];
    position[1] = lbl_8020CC14[0];
    fn_800C5228(15, 0, position, 17);
    position[0] = lbl_8020CC18[0];
    position[1] = lbl_8020CC1C[0];
    effect = fn_800C5228(194, 0, position, 16);
    if (effect) {
        *(float *)(effect + 0x98) = lbl_8020CC20[0];
    }
    fn_8011F584(lbl_802C6280);
}

void fn_801880E0(void* event)
{
    extern void (*lbl_8024939C[])(void* event);
    lbl_8024939C[((unsigned char*)event)[0x90]](event);
}

void fn_80188118(void* event)
{
    *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x02000000u;
    ((unsigned char *)event)[0x90] = 1;
}

void fn_80188134(void* event) {
}

void fn_80188138(void* event)
{
    extern void (*lbl_802493A4[])(void*);
    lbl_802493A4[((unsigned char*)event)[0x90]](event);
}

void fn_80188170(void *event)
{
    unsigned char *context = lbl_803381B0;
    *(unsigned int *)(context + 0xA98) &= ~0x00008000u;
    *(unsigned int *)(context + 0xA80) |= 0x036D8000u;
    *(unsigned int *)(context + 0xA70) |= 0x08000000u;
    ((unsigned char *)event)[0x90] = 1;
}

void fn_801881A8(void *event)
{
    extern void fn_80119B30(void);
    extern void fn_8011A328(void);
    extern int fn_8011828C(void);
    extern void fn_8018A220(int, int, int, float, float, float);
    extern unsigned int lbl_803381B4;
    unsigned char *bytes = event;

    switch (bytes[0x91]) {
    case 0:
        fn_80119B30();
        if (lbl_803381B4 & 0x00200000u) {
            fn_8011A328();
            *(unsigned short *)(lbl_803381B0 + 0xE0) =
                *(unsigned short *)(lbl_803381B0 + 0xE2);
        }
        ++bytes[0x91];
        break;
    case 1:
        if (fn_8011828C() == 1) {
            unsigned int *flags = &lbl_803381B4;
            if (*flags & 0x00200000u) {
                *flags = (*flags & ~0x00200000u) | 0x08000000u;
            } else {
                fn_8018A220(8, 0, 0, 0.0f, 0.0f, 0.0f);
            }
        }
        break;
    }
}

void fn_80188264(void* event) {
    unsigned char* state = (unsigned char*)event + 0x90;
    if (*state == 0) {
        ++*state;
    }
}

void fn_8018827C(void* event)
{
    unsigned char* bytes = event;
    switch (bytes[0x90]) {
    case 0:
        ++bytes[0x90];
        break;
    case 1:
        ++bytes[0x90];
        break;
    }
}

void fn_801882A4(void *event)
{
    extern unsigned char lbl_802C6280[], lbl_8026E9F8[];
    extern unsigned char lbl_8026EA10[];
    extern void *fn_8019D610(void *, int);
    extern void fn_8018A344(int, int);
    extern int fn_800F93A4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern const float lbl_8020CC34[], lbl_8020CC38[], lbl_8020CC3C[], lbl_8020CC40[], lbl_8020CC44[], lbl_8020CC48[], lbl_8020CC4C[], lbl_8020CC50[], lbl_8020CC54[], lbl_8020CC58[], lbl_8020CC5C[], lbl_8020CC60[], lbl_8020CC64[], lbl_8020CC68[];
    struct Position { float x, y, z; };
    extern const struct Position lbl_8020CC28;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;
    struct Position target __attribute__((aligned(8))) = lbl_8020CC28;
    unsigned char *input = lbl_8026E9F8;
    unsigned char *motion = player + 0xCC;

    switch (bytes[0x91]) {
    case 0: {
        /* Keep this binding local to preserve the original register allocation. */
        register unsigned char *input_copy asm("r29") = input;
        if (input_copy[5] > 80 && (*(unsigned int *)(input_copy + 0x1C) & 0x10)) {
            do {
                *(unsigned int *)(player + 0x7A8) |= 0x20;
                *(float *)(player + 0x188) = lbl_8020CC34[0];
                *(unsigned char **)(player + 0x2CC) = (unsigned char *)fn_8019D610(*(void **)(player + 0x84), 4) + 0xA0;
                fn_8018A344(1, 0);
                fn_800F93A4(player, 0x86, 0, 0x80000000, 0);
                *(unsigned int *)(player + 0x17C) &= ~0x00200000u;
                *(unsigned int *)(player + 0x17C) |= 0x00080000u;
                *(unsigned int *)(player + 0x17C) &= ~0x01000000u;
                *(unsigned int *)(player + 0x17C) |= 0x00800000u;
                fn_800050EC(0, 0, 1);
            } while (0);
            fn_80004FF8(lbl_8020CC38[0], lbl_8020CC3C[0], lbl_8020CC40[0], lbl_8020CC44[0], lbl_8020CC48[0], lbl_8020CC4C[0]);
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC000;
            *(float *)(camera + 4) = lbl_8020CC50[0];
            *(float *)(camera + 8) = lbl_8020CC34[0];
            *(float *)(camera + 0xC) = lbl_8020CC54[0];
            *(float *)(camera + 0x18) = lbl_8020CC58[0];
            *(float *)(bytes + 0xA4) = lbl_8020CC5C[0];
            *(float *)(bytes + 0xB4) = (target.x - *(float *)(camera + 4)) / lbl_8020CC60[0];
            *(float *)(bytes + 0xB8) = (target.y - *(float *)(camera + 8)) / lbl_8020CC60[0];
            *(float *)(bytes + 0xBC) = (target.z - *(float *)(camera + 0xC)) / lbl_8020CC60[0];
            ++bytes[0x91];
        }
        break;
    }
    case 1:
        fn_800F93A4(player, 0x86, 0, 0x80000000, 0);
        if (input[5] > 80 && (*(unsigned int *)(input + 0x1C) & 0x10)) {
            *(unsigned int *)(lbl_803381B0 + 0xA8C) |= 0x00240000;
            ++bytes[0x91];
        }
        break;
    case 2:
        if (*(float *)(motion + 0x28) > lbl_8020CC64[0]) {
            *(float *)(camera + 4) += *(float *)(bytes + 0xB4);
            *(float *)(camera + 8) += *(float *)(bytes + 0xB8);
            *(float *)(camera + 0xC) += *(float *)(bytes + 0xBC);
            *(float *)(camera + 0x18) += *(float *)(bytes + 0xA4);
        }
        if (*(unsigned int *)(player + 0x174) & 0x10000)
            bytes[0x91] = 0;
        break;
    }
    if (*(unsigned int *)lbl_8026EA10 & 0x200)
        *(unsigned int *)(lbl_803381B0 + 0xA80) ^= 0x2000C000;
    if (*(void **)(bytes + 0xD8) == 0) {
        unsigned char *effect = fn_800F47C8(-1, 7, 1, 1, 0.0f, 255,
                                             0.0f, 0.0f, 0.0f, 0x202, player[0x794]);
        *(void **)(bytes + 0xD8) = effect;
        if (effect)
            fn_800EA618(effect + 0x250, player, 4);
    }
}

void fn_801885D0(void* event)
{
    unsigned char* state = (unsigned char*)event + 0x90;
    if (*state == 0) {
        ++*state;
    }
}

void fn_801885E8(void *event)
{
    extern void *fn_8009F3C4(int, int, int, int, float, int, float, float, float, unsigned int, int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8018A634(void *, int);
    extern void *memset_like();
    extern const float lbl_8020CC70[], lbl_8020CC74[], lbl_8020CC78[], lbl_8020CC7C[];
    extern const float lbl_8020CC80[], lbl_8020CC84[], lbl_8020CC88[], lbl_8020CC8C[], lbl_8020CC90[], lbl_8020CC94[];
    unsigned char *bytes = event;
    unsigned char *object;
    unsigned char *child;
    unsigned char *spawn;
    unsigned char *activated;

    if (bytes[0x90] == 0) {
        object = fn_8009F3C4(-1, 0x6B707, 0xE1, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC70[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xD8) = object;
        if (object) {
            memset_like(object + 0x17C, 0, 8);
            *(unsigned int *)(object + 0x17C) |= 0xFFC90000u;
            child = fn_800F47C8(-1, 7, 0x49, 0, 0.0f, 255,
                               0.0f, 0.0f, 0.0f, 0x202, 0);
            if (child) fn_800EA618(child + 0x250, object, 2);
            child = fn_800F47C8(-1, 7, 0x4A, 0, 0.0f, 255,
                               0.0f, 0.0f, 0.0f, 0x202, 0);
            if (child) fn_800EA618(child + 0x250, object, 1);
        }
        object = fn_8009F3C4(-1, 0x6B707, 0xE2, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC74[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xDC) = object;
        child = fn_800F47C8(-1, 7, 0xB7, 0, 0.0f, 255,
                           0.0f, 0.0f, 0.0f, 0x202, 0);
        if (child) fn_800EA618(child + 0x250, object, 4);
        child = fn_800F47C8(-1, 7, 0xBB, 0, 0.0f, 255,
                           0.0f, 0.0f, 0.0f, 0x202, 0);
        if (child) {
            fn_800EA618(child + 0x250, object, 4);
            *(unsigned int *)(child + 0x8C) |= 0x10;
            child[0x277] = 0x80;
        }
        object = fn_8009F3C4(-1, 0x6B707, 0xE3, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC78[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xE0) = object;
        spawn = fn_8009F3C4(-1, 7, 0xFD, 0, 0.0f, 255,
                           0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        if (spawn) fn_800EA618(spawn + 0x250, object, 4);
        object = fn_8009F3C4(-1, 0x6B707, 0xE4, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC7C[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xE4) = object;
        spawn = fn_8009F3C4(-1, 7, 0xFD, 0, 0.0f, 255,
                           0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        if (spawn) fn_800EA618(spawn + 0x250, object, 4);
        spawn = fn_8009F3C4(-1, 7, 0xFE, 0, 0.0f, 255,
                           0.0f, 0.0f, 0.0f, 0x202, 255, 0);
        if (spawn) fn_800EA618(spawn + 0x250, object, 4);
        activated = fn_8009F3C4(-1, 0x6B707, 6, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC80[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xE8) = activated;
        fn_8018A634(activated, 1);
        *(void **)(bytes + 0xEC) = fn_8009F3C4(-1, 0x6B707, 0xE6, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC84[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xF0) = fn_8009F3C4(-1, 0x6B707, 0xE7, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC88[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xF4) = fn_8009F3C4(-1, 0x6B707, 0xE8, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC8C[0], 0x100201, 255, 0);
        activated = fn_8009F3C4(-1, 0x6B707, 12, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC90[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xF8) = activated;
        fn_8018A634(activated, 1);
        activated = fn_8009F3C4(-1, 0x6B707, 12, 0, 0.0f, 255,
                            0.0f, 0.0f, lbl_8020CC94[0], 0x100201, 255, 0);
        *(void **)(bytes + 0xFC) = activated;
        fn_8018A634(activated, 1);
        lbl_803381B0[0x15D] = 3;
        ++bytes[0x90];
    }
}

void fn_80188B5C(void *event)
{
    extern void fn_8019CF9C(void *event);
    extern void (*lbl_80249598[])(void *event);

    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x8000u) {
        fn_8019CF9C(event);
    } else {
        lbl_80249598[((unsigned char *)event)[0x90]](event);
    }
}

void fn_80188BAC(void *event)
{
    extern void fn_8019CF9C(void *event);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    extern void fn_8018A344(int mode, int flag);

    if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000u) == 0x03000000u &&
        !(*(unsigned int *)(lbl_803381B0 + 0x124) & 0x10u)) {
        fn_8019CF9C(event);
    } else {
        *(int *)((unsigned char *)event + 0x198) = fn_800E28FC(0x04000000, 0, 255, 1, 0);
        fn_8018A344(1, 0);
        ((unsigned char *)event)[0x90] = 1;
    }
}

void fn_80188C30(void *event)
{
    extern void fn_8018A744(void *event, int flag);
    extern void fn_8019CF9C(void *event);

    fn_8018A744(event, 1);
    fn_8019CF9C(event);
}

void fn_80188C68(void *event)
{
    extern unsigned char lbl_802C6280[];
    extern const float lbl_8020CC98[], lbl_8020CC9C[];
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800E2A5C(int index);
    extern int fn_800E28FC(int flags, unsigned int start, unsigned int end, unsigned int duration, unsigned int depth);
    unsigned char *bytes = event;
    unsigned char *player = lbl_802C6280;

    switch (bytes[0x91]) {
    case 0:
        fn_800E348C(player, 2, 0, 1, 5);
        *(short *)(bytes + 0x9C) = 80;
        ++bytes[0x91];
    case 1:
        --*(short *)(bytes + 0x9C);
        if (*(float *)(player + 0x194) < lbl_8020CC98[0]) {
            *(float *)(player + 0x18C) += lbl_8020CC9C[0];
        } else {
            *(float *)(player + 0x18C) -= lbl_8020CC9C[0];
        }
        if (*(short *)(bytes + 0x9C) == 70) {
            fn_800E2A5C(*(int *)(bytes + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 60, 0);
        }
        if (*(short *)(bytes + 0x9C) < 0) {
            ++bytes[0x90];
        }
        break;
    }
}
