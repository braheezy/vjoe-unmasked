#include "include_asm.h"

int fn_80190A04(void *object, int next_a, int next_b, int target, int flags)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_8018AE80(void *, int, int);
    extern void fn_8018A344(int, int);
    extern void fn_800D75D4(int);
    extern int fn_80190B90(void *, int, int);
    extern int fn_80190FA4(void *, int, int);
    extern int fn_801911D0(void *, int);
    extern int fn_801915AC(void *, int);
    extern void fn_8018996C(void *, int);
    extern int fn_8018AF60(void *, int);
    extern int fn_80191928(unsigned char *, int, int);
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;

    fn_8018AE80(actor, 0, 1);
    switch (actor[0x91]) {
    case 0:
        fn_8018A344(3, 3);
        fn_800D75D4(11);
        actor[0x92] = 0;
        actor[0x91]++;
        break;
    case 1:
        if (fn_80190B90(actor, target, 0)) {
            actor[0x92] = 0;
            actor[0x91]++;
        }
        break;
    case 2:
        if (fn_80190FA4(actor, target, 0)) {
            actor[0x92] = 0;
            actor[0x91]++;
        }
        break;
    case 3:
        if (fn_801911D0(actor, 0)) {
            actor[0x92] = 0;
            actor[0x91]++;
        }
        break;
    case 4:
        fn_8018996C(player, 13);
        if (fn_801915AC(actor, 0)) {
            actor[0x91] = 100;
            actor[0x92] = 0;
        }
        break;
    case 100:
        if (fn_8018AF60(actor, 4))
            break;
        actor[0x92] = 0;
        actor[0x91]++;
        /* Fall through. */
    case 101:
        if (!(flags & 4))
            return fn_80191928(actor, next_a, next_b);
        return 1;
    }
    return 0;
}

int fn_80190B90(void *object, int target, int flags)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        short node, unused;
        int music, sound;
        unsigned int duration;
        int count;
        void *events;
        unsigned int animation, animation_arg;
        unsigned char alternate;
        unsigned char pad[7];
        Vector camera;
        float zoom;
    } Entry;
    typedef struct {
        unsigned char pad0[0xA80];
        unsigned int flags_a80;
        unsigned char pad1[0xA98-0xA84];
        unsigned int flags_a98;
    } Context;
    typedef struct { unsigned int flags; float position[3]; } Screen;
    typedef struct { unsigned char pad[0x8C]; unsigned int flags; } Player;
    extern unsigned char *lbl_803381B0, *lbl_80338248;
    extern unsigned char lbl_8024A2E4[];
    extern const float lbl_8020D120[];
    extern void *fn_8009F844(int);
    extern void *fn_8019D610(void *, int);
    extern void fn_8009FEC0(int, int, unsigned int);
    extern void fn_8018A634(void *, int);
    extern int fn_801208B0(int);
    extern void fn_801894D8(int);
    extern void fn_800050EC(int, int, int);
    extern void fn_80004FF8(float, float, float, float, float, float);
    extern int fn_800A42C4(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8012A1C0(int);
    extern void fn_8012A478(void);
    extern int fn_8012A4B0(void);
    extern int fn_8012A200(int);
    extern int fn_80192A6C(void);
    extern void fn_8012A0E4(int, int);
    extern void fn_8012A368(int);
    extern void fn_801920D0(int, void *, unsigned int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);
    extern void fn_801921D0(void);
    extern void fn_800FE8D8(void *, int, int, int, int);
    unsigned char *actor = object;
    unsigned char *player = fn_8009F844(target);
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);
    Entry *entry = (Entry *)lbl_8024A2E4 + (signed char)lbl_803381B0[0xC8C];
    Vector position __attribute__((aligned(8)));
    Vector copy __attribute__((aligned(8)));
    int music;

    if (target == 255 || player == 0)
        return 1;
    position = *(Vector *)((unsigned char *)fn_8019D610(*(void **)(player + 0x84), entry->node) + 0xA0);
    switch (actor[0x92]) {
    case 0:
        fn_8009FEC0((short)target, 3, 6);
        fn_8018A634(player, 1);
        ((Player *)player)->flags |= 4;
        ((Player *)player)->flags &= ~0x40000U;
        *(unsigned int *)(player + 0x7A8) |= 0x20;
        fn_801208B0(*(int *)(player + 0x7FC));
        *(int *)(player + 0x7FC) = 0;
        *(float *)(player + 0x194) = lbl_8020D120[0];
        *(float *)(player + 0x70) = lbl_8020D120[0];
        *(float *)(camera + 0x18) = entry->zoom;
        fn_801894D8(0);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(position.x, position.y, position.z,
                    entry->camera.x, entry->camera.y, entry->camera.z);
        if (entry->alternate)
            fn_800A42C4(player, entry->animation, entry->animation_arg, 0x80, 0);
        else
            fn_800E348C(player, entry->animation, entry->animation_arg, 0x80, 0);
        ((Context *)lbl_803381B0)->flags_a80 |= 0x020C8040;
        ((Screen *)lbl_80338248)->flags |= 1;
        copy = position;
        fn_8019D768((float *)&copy, (float *)(lbl_80338248 + 4));
        ((Context *)lbl_803381B0)->flags_a98 |= 0x100;
        ((Context *)lbl_803381B0)->flags_a98 |= 0x20100000;
        fn_8012A1C0(0);
        fn_8012A478();
        *(short *)(actor + 0x9C) = 0;
        actor[0x92]++;
        break;
    case 1:
        if (++*(short *)(actor + 0x9C) == 5)
            ((Context *)lbl_803381B0)->flags_a80 |= 0x00C00000;
        if (*(short *)(actor + 0x9C) <= 20) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(position.x, position.y, position.z,
                        entry->camera.x, entry->camera.y, entry->camera.z);
        }
        ((Screen *)lbl_80338248)->flags |= 1;
        copy = position;
        fn_8019D768((float *)&copy, (float *)(lbl_80338248 + 4));
        if (!fn_8012A4B0())
            return 0;
        if (fn_8012A200(0)) {
            if (entry->music) {
                music = entry->music;
                if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000U) == 0x04020000) {
                    if (fn_80192A6C() == 1) music = 12;
                    if (fn_80192A6C() == 2) music = 13;
                    if (fn_80192A6C() == 3) music = 14;
                }
                fn_8012A0E4(0, music);
            }
            if (entry->sound) {
                fn_8012A368(entry->sound);
                fn_801920D0(entry->count, entry->events, 0);
            }
            *(short *)(actor + 0x9C) = 0;
            actor[0x92]++;
        }
        break;
    case 2:
        if (!(flags & 8) && *(short *)(actor + 0x9C) == entry->duration - 60)
            *(int *)(actor + 0x198) = fn_800E28FC(0x44000000, 0, -1, 64, 0);
        if ((unsigned int)(*(short *)(actor + 0x9C))++ >= entry->duration) {
            ((Player *)player)->flags |= 0x40000;
            ((Context *)lbl_803381B0)->flags_a80 &= ~0x020C8040U;
            ((Context *)lbl_803381B0)->flags_a98 &= ~0x100U;
            ((Context *)lbl_803381B0)->flags_a98 &= ~0x20000000U;
            ((Context *)lbl_803381B0)->flags_a98 |= 0x100000;
            fn_801921D0();
            ((Player *)player)->flags &= ~4U;
            fn_800FE8D8(player, 3, 0, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}

extern unsigned char *lbl_803381B0;

extern unsigned char lbl_8024A1C8[];

extern void fn_8018A744(void *, int);

extern void fn_8018A344(int, int);

extern void fn_800A0094(int, unsigned int);

extern void fn_8009FEC0(int, int, unsigned int);

extern void fn_8012A1C0(int);

extern void fn_8012A478(void);

extern int fn_8012A4B0(void);

extern int fn_8012A200(int);

extern void fn_8012A0E4(int, int);

int fn_80190FA4(void *object, int target, int flags)
{
    unsigned char *actor = object;
    unsigned char *entry = lbl_8024A1C8 + (signed char)lbl_803381B0[0xC8C] * 20;

    switch (actor[0x92]) {
    case 0:
        if (target != 0xFF)
            fn_8018A744(actor, 4);
        fn_8018A344(2, 3);
        fn_800A0094(0x141, 6);
        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x05050000) {
            fn_8009FEC0(0x6D, 4, 6);
            fn_8009FEC0(0x6E, 4, 6);
            fn_8009FEC0(0x6F, 4, 6);
            fn_8009FEC0(0x70, 4, 6);
            fn_8009FEC0(0x71, 4, 6);
            fn_8009FEC0(0x72, 4, 6);
            fn_8009FEC0(0x78, 4, 6);
            fn_8009FEC0(0x79, 4, 6);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x03040000) {
            fn_8009FEC0(0x79, 3, 6);
            fn_8009FEC0(0x6B, 4, 6);
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x06010000) {
            fn_8009FEC0(0xCF, 3, 2);
            fn_8009FEC0(0xF9, 3, 2);
            fn_8009FEC0(0x7C, 4, 6);
        }
        *(unsigned int *)(lbl_803381B0 + 0xA70) |= 0x88;
        if (!(flags & 1))
            fn_8012A1C0(0);
        if (!(flags & 2))
            fn_8012A478();
        actor[0x92]++;
        break;
    case 1:
        if (!(flags & 2) && !fn_8012A4B0())
            break;
        if (!(flags & 1) && !fn_8012A200(0))
            break;
        if (*(int *)(entry + 0x10))
            fn_8012A0E4(0, *(int *)(entry + 0x10));
        return 1;
    }
    return 0;
}

extern unsigned char lbl_802C6280[];

typedef struct StageFlowIntroVector { float x, y, z; } StageFlowIntroVector;

extern void fn_8018996C(void *, int);

extern void fn_800FE8D8(void *, int, int, int, int);

extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);

extern void fn_800EA618(void *, void *, int);

extern void fn_8009FC80(void);

extern void fn_8009F65C(int);

extern void fn_800E2A5C(int);

extern void fn_800050EC(int, int, int);

extern void fn_80003480(void);

extern void fn_80191A18(float *, float);

extern float fn_800EA2D4(float);

extern const float lbl_8020D124[], lbl_8020D128[], lbl_8020D12C[], lbl_8020D130[];

extern const float lbl_8020D134[], lbl_8020D138[], lbl_8020D13C[], lbl_8020D140[], lbl_8020D144[];

typedef struct StageFlowIntroContext {
    unsigned char *other;
    unsigned char pad0[0x18-4];
    unsigned char *camera;
    unsigned char pad1[0xA70-0x1C];
    unsigned int flags_a70;
    unsigned char pad2[0xA80-0xA74];
    unsigned int flags_a80;
    unsigned char pad3[0xA8C-0xA84];
    unsigned int flags_a8c;
    unsigned char pad4[0xA98-0xA90];
    unsigned int flags_a98;
    unsigned char pad5[0xC8C-0xA9C];
    unsigned int stage;
    unsigned char pad6[0x1AF4-0xC90];
    StageFlowIntroVector position, target;
    float heading, progress;
    unsigned char pad7[0x1B24-0x1B14];
    float zoom;
    unsigned char pad8[0x1BFC-0x1B28];
    float value1, value2;
    unsigned char pad9[0xDFF6-0x1C04];
    unsigned char active;
    unsigned char pad10[0x52478-0xDFF7];
    float speed;
} StageFlowIntroContext;

int fn_801911D0(void *object, int flags)
{
    unsigned char *actor = object;
    unsigned char *player = lbl_802C6280;
    unsigned char *camera = *(unsigned char **)(lbl_803381B0 + 0x18);

    fn_8018996C(player, 0);
    switch (actor[0x92]) {
    case 0:
        {
            unsigned char *context = lbl_803381B0;
            *(float *)(context + 0x52478) = lbl_8020D124[0];
            *(unsigned int *)(context + 0xA8C) |= 0x08000000;
            *(short *)(player + 0x2C8) = 5;
            *(short *)(*(unsigned char **)context + 0x2C8) = 5;
            *(unsigned int *)(player + 0x2C4) |= 0x40000;
            *(unsigned int *)(*(unsigned char **)context + 0x2C4) |= 0x40000;
            *(unsigned int *)(context + 0xA8C) |= 0x02010000;
            *(float *)(camera + 0x18) = lbl_8020D128[0];
            if (context[0xC8C] != 3) {
                fn_800FE8D8(player, 1, 0, 0, 0);
                *(float *)(player + 0x260) = *(float *)(player + 0x2D4);
                *(float *)(player + 0x1B8) = *(float *)(player + 0x2D4);
                *(float *)(player + 0x64) = *(float *)(player + 0x2D4);
                *(float *)(player + 0x188) = *(float *)(player + 0x2D4);
            }
        }
        *(void **)(actor + 0xD8) = fn_800F47C8(-1, 7, 2, 0, lbl_8020D128[0], 255,
             lbl_8020D128[0], lbl_8020D128[0], lbl_8020D128[0], 0x202, player[0x794]);
        if (*(unsigned char **)(actor + 0xD8))
            fn_800EA618(*(unsigned char **)(actor + 0xD8) + 0x250, player, 4);
        *(short *)(actor + 0x9C) = 0;
        actor[0x92]++;
        break;
    case 1:
        if (++*(short *)(actor + 0x9C) > 9) {
            unsigned int stage;
            ((StageFlowIntroContext *)lbl_803381B0)->flags_a80 |= 0x28400;
            stage = ((StageFlowIntroContext *)lbl_803381B0)->stage & 0xFFFF0000;
            if (stage == 0x05050000 || stage == 0x03040000 || stage == 0x06010000) {
                fn_8009FC80();
                fn_8009FEC0(5, 3, 6);
            }
            fn_8009F65C(1);
            fn_800E2A5C(*(int *)(actor + 0x198));
            if (lbl_803381B0[0xC8C] != 3)
                fn_800050EC(0, 0, 0);
            else
                fn_800050EC(0, 0, 1);
            fn_80003480();
            ((StageFlowIntroContext *)lbl_803381B0)->value1 = lbl_8020D12C[0];
            ((StageFlowIntroContext *)lbl_803381B0)->value2 = lbl_8020D130[0];
            *(short *)(actor + 0x9C) = 0;
            actor[0x92]++;
        }
        break;
    case 2: {
        ((StageFlowIntroContext *)lbl_803381B0)->flags_a98 |= 0x40;
        ((StageFlowIntroContext *)lbl_803381B0)->active = 1;
        ((StageFlowIntroContext *)lbl_803381B0)->flags_a70 |= 0x800;
        *(short *)(actor + 0x9C) = 0;
        *(float *)(actor + 0xA4) = lbl_8020D128[0];
        actor[0x92]++;
        break;
    }
    case 3: {
        fn_80191A18((float *)(actor + 0xA4), lbl_8020D134[0]);
        fn_800050EC(0, 0, 1);
        ((StageFlowIntroContext *)lbl_803381B0)->progress += lbl_8020D138[0];
        ((StageFlowIntroContext *)lbl_803381B0)->progress = fn_800EA2D4(((StageFlowIntroContext *)lbl_803381B0)->progress);
        if (((StageFlowIntroContext *)lbl_803381B0)->zoom > lbl_8020D128[0])
            ((StageFlowIntroContext *)lbl_803381B0)->zoom -= lbl_8020D13C[0];
        if ((*(short *)(actor + 0x9C))++ > 350) {
            ((StageFlowIntroContext *)lbl_803381B0)->flags_a80 |= 0x02000000;
            ((StageFlowIntroContext *)lbl_803381B0)->flags_a98 &= ~0x40U;
            ((StageFlowIntroContext *)lbl_803381B0)->speed = lbl_8020D13C[0];
            return 1;
        }
        break;
    }
    }
    if (actor[0x92] > 1) {
        *(float *)(player + 0x18C) = *(float *)(player + 0x1BC);
        *(float *)(player + 0x184) = *(float *)(player + 0x1B4);
        ((StageFlowIntroContext *)lbl_803381B0)->position = *(StageFlowIntroVector *)(player + 0x19C);
        ((StageFlowIntroContext *)lbl_803381B0)->position.y += lbl_8020D140[0];
        ((StageFlowIntroContext *)lbl_803381B0)->target = *(StageFlowIntroVector *)(player + 0x19C);
        ((StageFlowIntroContext *)lbl_803381B0)->target.y += lbl_8020D144[0];
    }
    return 0;
}

extern unsigned char lbl_802C6280[];

typedef struct StageFlowSequencePosition { float x, y, z; } StageFlowSequencePosition;

extern const StageFlowSequencePosition lbl_8020D148;

typedef struct StageFlowSequenceTiming { int normal, alternate, sound; } StageFlowSequenceTiming;

typedef struct StageFlowSequenceEffect { int normal, alternate; } StageFlowSequenceEffect;

typedef struct StageFlowSequenceEvent { int frame, value, effect; } StageFlowSequenceEvent;

typedef struct StageFlowSequenceEvents { int count; StageFlowSequenceEvent *entries; } StageFlowSequenceEvents;

typedef struct StageFlowSequenceTable {
    short count, unused;
    StageFlowSequenceTiming *timings;
    StageFlowSequenceEffect *effects;
    StageFlowSequenceEvents *events;
    int other;
} StageFlowSequenceTable;

extern int fn_80192A6C(void);

extern void *fn_800C5228(int, int, float *, int);

extern void fn_800E2A5C(int);

extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

extern void fn_8012A368(int);

extern void fn_8018B2E8(int, int);

extern int fn_800E2A20(unsigned int);

extern void fn_8019CAC0(void *);

typedef struct StageFlowSequenceActor {
    unsigned char pad0[0x92];
    unsigned char state, substate;
    unsigned char pad1[8];
    short index, event_index;
    short unused, timer;
    unsigned char pad2[0x158-0xA4];
    void *effect;
    unsigned char pad3[0x198-0x15C];
    int fade;
} StageFlowSequenceActor;

typedef struct StageFlowSequencePlayer {
    unsigned char pad[0x2C4];
    unsigned int flags;
    short state;
} StageFlowSequencePlayer;

int fn_801915AC(void *object, int flags)
{
    StageFlowSequencePosition position __attribute__((aligned(8))) = lbl_8020D148;
    StageFlowSequenceActor *actor = object;
    StageFlowSequencePlayer *player = (StageFlowSequencePlayer *)lbl_802C6280;
    StageFlowSequenceTable *table = (StageFlowSequenceTable *)lbl_8024A1C8 +
        (signed char)lbl_803381B0[0xC8C];
    StageFlowSequenceTiming *timing;
    StageFlowSequenceEvents *events;
    StageFlowSequenceEvent *event;
    int effect, delay, duration;

    switch (actor->state) {
    case 0:
        actor->index = 0;
        actor->state++;
        actor->substate = 0;
        break;
    case 1:
        switch (actor->substate) {
        case 0:
            *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0x40;
            if (fn_80192A6C() == 0)
                effect = table->effects[actor->index].normal;
            else
                effect = table->effects[actor->index].alternate;
            if (effect)
                actor->effect = fn_800C5228(effect, 2, &position.x, 0x415);
            fn_800E2A5C(actor->fade);
            fn_800E28FC(0x14000000, 255, 0, 64, 0);
            if (!(flags & 2))
                fn_8012A478();
            actor->timer = 0;
            actor->substate++;
            break;
        case 1:
            if (!(flags & 2) && !fn_8012A4B0())
                break;
            delay = 0;
            if (actor->index == 0)
                delay = 60;
            if (actor->timer++ > delay) {
                timing = table->timings + actor->index;
                if (timing->sound)
                    fn_8012A368(timing->sound);
                actor->event_index = 0;
                actor->timer = 0;
                actor->substate++;
            }
            break;
        case 2:
            events = table->events + actor->index;
            if (actor->event_index < events->count) {
                event = events->entries + actor->event_index;
                if (actor->timer == event->frame + 10) {
                    fn_8018B2E8(event->effect, event->value);
                    actor->event_index++;
                }
            }
            actor->timer++;
            timing = table->timings + actor->index;
            if (fn_80192A6C() == 0)
                duration = timing->normal;
            else
                duration = timing->alternate;
            if (actor->timer >= duration - 64) {
                player->state = 5;
                (*(StageFlowSequencePlayer **)lbl_803381B0)->state = 5;
                player->flags &= ~0x40000U;
                (*(StageFlowSequencePlayer **)lbl_803381B0)->flags &= ~0x40000U;
                actor->fade = fn_800E28FC(0x04000000, 0, 255, 64, 0);
                if (fn_80192A6C() == 0 && actor->index < table->count - 1) {
                    actor->index++;
                    actor->substate++;
                } else {
                    actor->state++;
                }
            }
            break;
        case 3:
            if (fn_800E2A20(actor->fade)) {
                fn_8019CAC0(actor->effect);
                *(unsigned int *)(lbl_803381B0 + 0xA80) |= 0xC0040;
                actor->substate = 0;
            }
            break;
        }
        break;
    case 2:
        if (fn_800E2A20(actor->fade))
            return 1;
        break;
    }
    return 0;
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

extern unsigned char lbl_802C6280[];

extern void fn_801C85D8(float *, char, float);

extern void fn_801C8A50(float *, float *, float *);

extern void fn_801C8C60(float *, float *, float *);

extern void *fn_800C513C(int, int, void *);

extern int fn_80129D10(int, int);

extern void fn_8019BF80(int);

void fn_80191A18(float *countdown, float reset) {
    float matrix[12];
    float position[3];
    unsigned char *player = lbl_802C6280;
    unsigned char *effect;
    *countdown -= *(float *)(lbl_803381B0 + 0x52478);
    if (*countdown <= 0.0f) {
        *countdown = reset;
        fn_801C85D8(matrix, 'y', *(float *)(player + 0x214));
        position[0] = 0.0f;
        position[1] = 100.0f;
        position[2] = -150.0f;
        fn_801C8A50(matrix, position, position);
        fn_801C8C60(position, (float *)(player + 0x19C), position);
        effect = fn_800C513C(0x141, 0x33, position);
        if (effect) {
            *(unsigned int *)(effect + 0x22C) |= 0x40000;
            *(short *)(effect + 0x226) = 5;
        }
        fn_80129D10(0, 0x71);
        fn_8019BF80(12);
    }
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

typedef struct StageFlowSavedVector { float x, y, z; } StageFlowSavedVector;

extern float fn_800EA2D4(float);

extern float fn_800EAC80(float, float, float, float);

void fn_80191B7C(unsigned char *actor, float x, float y, float z, float heading)
{
    unsigned char *player = lbl_802C6280;
    if (actor[0x92] == 2) {
        *(StageFlowSavedVector *)(actor + 0xB4) = *(StageFlowSavedVector *)(player + 0x19C);
        *(StageFlowSavedVector *)(actor + 0xC0) = *(StageFlowSavedVector *)(player + 0x1A8);
        *(unsigned int *)(player + 0x8C) &= 0xFFFB4FFF;
        *(float *)(player + 0x214) += 6.2831855f;
        *(float *)(player + 0x214) = fn_800EA2D4(*(float *)(player + 0x214));
    }
    if (actor[0x92] == 3) {
        *(unsigned int *)(player + 0x7A8) = (*(unsigned int *)(player + 0x7A8) & ~1U) | 0x20;
        *(float *)(player + 0x60) = fn_800EAC80(*(float *)(actor + 0xB4), x, *(short *)(actor + 0x9C), 350.0f);
        *(float *)(player + 0x64) = fn_800EAC80(*(float *)(actor + 0xB8), y, *(short *)(actor + 0x9C), 350.0f);
        *(float *)(player + 0x68) = fn_800EAC80(*(float *)(actor + 0xBC), z, *(short *)(actor + 0x9C), 350.0f);
        *(float *)(player + 0x70) = fn_800EAC80(*(float *)(actor + 0xC4), heading, *(short *)(actor + 0x9C), 350.0f);
        *(float *)(player + 0x25C) = *(float *)(player + 0x60);
        *(float *)(player + 0x260) = *(float *)(player + 0x64);
        *(float *)(player + 0x1A0) = *(float *)(player + 0x64);
        *(float *)(player + 0x264) = *(float *)(player + 0x68);
        *(float *)(player + 0x19C) = *(float *)(player + 0x60);
        *(float *)(player + 0x1D0) = *(float *)(player + 0x70);
        *(float *)(player + 0x1A4) = *(float *)(player + 0x68);
        *(float *)(player + 0x1AC) = *(float *)(player + 0x70);
        *(float *)(player + 0x2D4) = *(float *)(player + 0x64);
        *(float *)(player + 0x214) -= 0.017453292f;
        if (*(float *)(player + 0x214) <= 0.0f) {
            *(float *)(player + 0x214) = 0.0f;
            *(unsigned int *)(lbl_803381B0 + 0xA78) |= 0x02000000;
        }
        {
            unsigned char *context = lbl_803381B0;
            *(float *)(context + 0x1BFC) = 0.5f;
            *(float *)(context + 0x1C00) = 0.5f;
            *(unsigned int *)(context + 0xA78) |= 0x08000000;
        }
    }
}

int fn_80191DDC(unsigned char *actor, float x, float y, float z,
               float heading, float zoom, float step, float limit)
{
    extern void fn_800E2A5C(int);
    extern int fn_800E28FC(int, unsigned int, unsigned int, unsigned int, unsigned int);

    typedef struct {
        unsigned char pad0[0xA78];
        unsigned int flags;
        unsigned int unused;
        unsigned int completion_flags;
        unsigned char pad1[0xC8C - 0xA84];
        unsigned int stage;
        unsigned char pad2[0x1AF4 - 0xC90];
        float x, y, z;
        unsigned char pad3[0x1B0C - 0x1B00];
        float heading, progress;
        unsigned char pad4[0x1B24 - 0x1B14];
        float zoom;
    } TransitionContext;

    switch (actor[0x91]) {
    case 0:
        ((TransitionContext *)lbl_803381B0)->flags |= 0x02000000;
        ((TransitionContext *)lbl_803381B0)->x =
            fn_800EAC80(((TransitionContext *)lbl_803381B0)->x, x,
                        *(short *)(actor + 0x9C), 60.0f);
        ((TransitionContext *)lbl_803381B0)->y =
            fn_800EAC80(((TransitionContext *)lbl_803381B0)->y, y,
                        *(short *)(actor + 0x9C), 60.0f);
        ((TransitionContext *)lbl_803381B0)->z =
            fn_800EAC80(((TransitionContext *)lbl_803381B0)->z, z,
                        *(short *)(actor + 0x9C), 60.0f);
        ((TransitionContext *)lbl_803381B0)->heading =
            fn_800EAC80(((TransitionContext *)lbl_803381B0)->heading, heading,
                        *(short *)(actor + 0x9C), 60.0f);
        ((TransitionContext *)lbl_803381B0)->zoom =
            fn_800EAC80(((TransitionContext *)lbl_803381B0)->zoom, zoom,
                        *(short *)(actor + 0x9C), 60.0f);
        ((TransitionContext *)lbl_803381B0)->progress += step;
        if (((TransitionContext *)lbl_803381B0)->progress >= limit)
            ((TransitionContext *)lbl_803381B0)->progress = limit;
        if ((*(short *)(actor + 0x9C))++ > 60) {
            *(short *)(actor + 0x9C) = 0;
            actor[0x91]++;
        }
        break;
    case 1:
        ((TransitionContext *)lbl_803381B0)->progress += step;
        if (((TransitionContext *)lbl_803381B0)->progress >= limit) {
            ((TransitionContext *)lbl_803381B0)->progress = limit;
            fn_800E2A5C(*(int *)(actor + 0x198));
            fn_800E28FC(0x14000000, 255, 0, 64, 0);
            if ((((TransitionContext *)lbl_803381B0)->stage & 0xFFFF0000) == 0x05050000) {
                fn_8009FEC0(0x6D, 4, 6);
                fn_8009FEC0(0x6E, 4, 6);
                fn_8009FEC0(0x6F, 4, 6);
                fn_8009FEC0(0x70, 4, 6);
                fn_8009FEC0(0x71, 4, 6);
                fn_8009FEC0(0x72, 4, 6);
                fn_8009FEC0(0x78, 4, 6);
                fn_8009FEC0(0x79, 4, 6);
            }
            ((TransitionContext *)lbl_803381B0)->completion_flags &= ~0x38000U;
            ((TransitionContext *)lbl_803381B0)->completion_flags &= ~0x400U;
            return 1;
        }
        break;
    }
    return 0;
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

typedef struct StageFlowEffectPosition { float x, y, z; } StageFlowEffectPosition;

extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);

extern int fn_8019D630(void);

extern float fn_8019D6A4(void);

extern float fn_8019D704(void);

void fn_801921F0(unsigned char *actor, int mode, StageFlowEffectPosition *position,
                 int *effect_ids, int count)
{
    StageFlowEffectPosition local_position;
    unsigned char *effect;
    short i;

    for (i = 0; i < count; i++) {
        local_position = *position;
        effect = fn_800C513C(effect_ids[i], 0, &local_position);
        if (effect) {
            fn_800C52FC(effect, 0, 0xFE, 0x10, 0.98f, 0, 1.5f, 0.0f, 60.0f);
            *(unsigned int *)(effect + 0x248) |= 0x40000;
            effect[0x24C] = actor[0x794];
            *(float *)(effect + 0x88) =
                ((unsigned char)((unsigned int)fn_8019D630() % 6) - 3) *
                360.0f * 0.000244140625f;
            *(float *)(effect + 0x84) =
                ((unsigned char)((unsigned int)fn_8019D630() % 4) - 2) *
                360.0f * 0.000244140625f;
            switch (mode) {
            case 0:
                *(float *)(effect + 0x5C) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = fn_8019D704() * 10.0f;
                *(float *)(effect + 0x70) = -1.0f;
                break;
            case 1:
                *(float *)(effect + 0x5C) = (fn_8019D6A4() + 1.0f) * 10.0f;
                *(float *)(effect + 0x60) = fn_8019D704() * 10.0f;
                *(float *)(effect + 0x70) = -10.0f;
                break;
            }
        }
    }
}

extern const float lbl_8020D1E4[];

void fn_80192408(unsigned char *actor, int mode, StageFlowEffectPosition *position,
                 int *effect_ids, int count, float scale)
{
    StageFlowEffectPosition local_position;
    unsigned char *effect;
    short i;

    for (i = 0; i < count; i++) {
        local_position = *position;
        effect = fn_800C513C(effect_ids[i], 0, &local_position);
        if (effect) {
            fn_800C52FC(effect, 0, 0xFE, 0x10, 0.98f, 0, scale * 1.5f, 0.0f, 60.0f);
            *(unsigned int *)(effect + 0x248) |= 0x40000;
            effect[0x24C] = actor[0x794];
            *(float *)(effect + 0x88) =
                ((unsigned char)((unsigned int)fn_8019D630() % 6) - 3) *
                360.0f * 0.000244140625f;
            *(float *)(effect + 0x84) =
                ((unsigned char)((unsigned int)fn_8019D630() % 4) - 2) *
                360.0f * 0.000244140625f;
            switch (mode) {
            case 0:
                *(float *)(effect + 0x5C) = (fn_8019D6A4() + 1.0f) * lbl_8020D1E4[0];
                *(float *)(effect + 0x60) = fn_8019D704() * lbl_8020D1E4[0];
                *(float *)(effect + 0x70) = -1.0f;
                break;
            case 1:
                *(float *)(effect + 0x5C) = (fn_8019D6A4() + 1.0f) * lbl_8020D1E4[0];
                *(float *)(effect + 0x60) = fn_8019D704() * lbl_8020D1E4[0];
                *(float *)(effect + 0x70) = -10.0f;
                break;
            }
        }
    }
}

void fn_80192638(void* first, void* second) {
}

void fn_8019263C(void) {
}

extern void fn_800C52FC(void *, unsigned int, unsigned int, int, float, int, float, float, float);

void fn_80192640(float *position, float scale)
{
    float offset[3];
    void *effect;
    float x = scale * 30.0f;
    float y = scale * 14.0f;

    offset[0] = position[0] + x;
    offset[1] = position[1] + y;
    offset[2] = position[2];
    effect = fn_800C513C(0x128, 0, offset);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.94f, 1, scale, 0.06f, 0.0f);

    offset[0] = position[0] - x;
    offset[1] = position[1] + y;
    offset[2] = position[2];
    effect = fn_800C513C(0x128, 0, offset);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.94f, 1, scale, 0.06f, 0.0f);

    offset[0] = position[0];
    offset[1] = position[1] + y;
    offset[2] = position[2] + x;
    effect = fn_800C513C(0x128, 0, offset);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.94f, 1, scale, 0.06f, 0.0f);

    offset[0] = position[0];
    offset[1] = position[1] + y;
    offset[2] = position[2] - x;
    effect = fn_800C513C(0x128, 0, offset);
    if (effect)
        fn_800C52FC(effect, 0x8000, 0xf0, 0x10, 0.94f, 1, scale, 0.06f, 0.0f);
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

extern void *fn_800C503C(int, int, void *, int);

void *fn_80192930(void) {
    unsigned char *player = lbl_802C6280;
    unsigned char *effect;
    *(unsigned int *)(lbl_803381B0 + 0xa8c) &= ~0x8000;
    effect = fn_800C503C(0x12f, 0x30, *(void **)(player + 0x84), 6);
    if (effect) {
        *(float *)(effect + 0x40) = -19.0f;
        *(float *)(effect + 0x48) = -4.0f;
        *(float *)(effect + 0x44) = 3.0f;
        *(float *)(effect + 0x88) = 0.01f;
        effect[0xca] = 0;
        *(float *)(effect + 0x98) = 0.5f;
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        *(short *)(effect + 0xd4) = -1;
        *(float *)(effect + 0xb4) = 10.0f;
    }
    effect = fn_800C503C(0x12f, 0x30, *(void **)(player + 0x84), 6);
    if (effect) {
        *(float *)(effect + 0x40) = -19.0f;
        *(float *)(effect + 0x48) = -4.0f;
        *(float *)(effect + 0x44) = 3.0f;
        *(float *)(effect + 0x88) = -0.03f;
        effect[0xca] = 1;
        *(float *)(effect + 0x98) = 0.5f;
        *(unsigned int *)(effect + 0x10c) = 0x1040100;
        *(short *)(effect + 0xd4) = -1;
        *(float *)(effect + 0xb4) = 10.0f;
    }
    return effect;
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

typedef struct { int values[4]; } StageFlowSelectionTable;

extern const StageFlowSelectionTable lbl_8020D228;

extern const StageFlowSelectionTable lbl_8020D238;

extern const StageFlowSelectionTable lbl_8020D248;

extern int fn_80192A6C(void);

int fn_80192AA0(int alternate) {
    StageFlowSelectionTable normal = lbl_8020D228;
    StageFlowSelectionTable other = lbl_8020D238;
    StageFlowSelectionTable special = lbl_8020D248;
    if (alternate == 0) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xc8c) & 0xffff0000) == 0x06040000)
            return special.values[fn_80192A6C()];
        else
            return normal.values[fn_80192A6C()];
    } else {
        return other.values[fn_80192A6C()];
    }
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

extern void *fn_8019D610(void *, int);

extern void fn_8010F614(void *, int, int, int);

extern void fn_800EA618(void *, void *, int);

extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

void fn_80192DA8(unsigned char *actor, int mode)
{
    unsigned char *player = lbl_802C6280;
    unsigned char *node = fn_8019D610(*(void **)(player + 0x84), 1);
    typedef struct { unsigned char pad[0x17c]; unsigned int flags[2]; } PlayerFlags;
    short i;
    if (mode == 0) {
        *(unsigned int *)(actor + 0x17c) &= ~0x78000000;
        fn_8010F614(player, 0, 0, 0);
        *(unsigned int *)(lbl_803381B0 + 0xa74) &= ~0x20000000;
        fn_800EA618(actor + 0x250, 0, -2);
        *(unsigned int *)(actor + 0x178) &= ~0x80000;
        *(unsigned int *)(player + 0x7a8) &= ~0x20;
        *(float *)(actor + 0x60) = *(float *)(player + 0x60);
        *(float *)(actor + 0x64) = *(float *)(node + 0xa4);
        *(float *)(actor + 0x68) = *(float *)(player + 0x68);
    } else {
        for (i = 0; i <= 1; i++)
            ((PlayerFlags *)player)->flags[i] = 0;
        *(unsigned int *)(lbl_803381B0 + 0xa74) |= 0x20000000;
        fn_800EA618(actor + 0x250, player, 1);
        fn_800E348C(player, 0x5b, 0, 0, 0);
        *(unsigned int *)(actor + 0x178) |= 0x80000;
        *(unsigned int *)(player + 0x7a8) |= 0x20;
    }
}

typedef struct StageFlowTimerPosition { float x, y, z; } StageFlowTimerPosition;

typedef struct StageFlowTimerBits {
    unsigned char pad[0xA90];
    unsigned int bits[4];
} StageFlowTimerBits;

extern void fn_8018E1F4(void *, int);

extern void fn_8018EDEC(int, int, void *);

extern int fn_801208B0(int);

void fn_80192EDC(unsigned char *actor, int interval, unsigned int bit)
{
    float delta = *(float *)(lbl_803381B0 + 0x52478);
    StageFlowTimerPosition position = *(StageFlowTimerPosition *)(actor + 0x19C);

    if (((StageFlowTimerBits *)lbl_803381B0)->bits[bit >> 5] & (0x80000000U >> (bit & 31))) {
        *(float *)(actor + 0x9A0) += delta;
        if (*(float *)(actor + 0x9A0) >= (float)interval) {
            *(float *)(actor + 0x9A0) = 0.0f;
            fn_8018E1F4(actor, 3);
        }
        *(float *)(actor + 0x99C) -= delta;
        if (*(float *)(actor + 0x99C) <= 0.0f) {
            *(float *)(actor + 0x99C) = 2.0f;
            fn_8018EDEC(0x8239, 0x823A, &position);
        }
        ((StageFlowTimerBits *)lbl_803381B0)->bits[bit >> 5] &= ~(0x80000000U >> (bit & 31));
    } else {
        *(float *)(actor + 0x99C) = 0.0f;
        *(float *)(actor + 0x9A0) = 0.0f;
        if (*(int *)(actor + 0xB70)) {
            fn_801208B0(*(int *)(actor + 0xB70));
            *(int *)(actor + 0xB70) = 0;
        }
    }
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
