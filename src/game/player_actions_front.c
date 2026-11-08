#include "include_asm.h"

extern unsigned char *lbl_803381B0;
extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);

int fn_800F93A4(unsigned char *entity, unsigned int index, unsigned int frame, int flags, unsigned int speed)
{
    if (index >= 0x70) {
        unsigned int *base;
        index -= 0x70;
        base = *(unsigned int **)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0x24);
        if (base != 0)
            *(unsigned int **)(entity + 0x168) = base;
    } else {
        *(unsigned int **)(entity + 0x168) = *(unsigned int **)(*(unsigned char **)(lbl_803381B0 + 0x5AC) + 0xC);
    }
    return fn_800E348C(entity, index, frame, flags, speed);
}

int fn_800F93F8(int amount)
{
    extern unsigned char lbl_802C6280[];
    typedef struct {
        unsigned char pad0[0xD7];
        unsigned char state0;
        unsigned char pad1[0x33];
        unsigned char state1;
        unsigned char pad2[0x141];
        unsigned char state2;
    } Entry;
    typedef struct { unsigned char pad[0xFB8]; Entry *entries[64]; } Player;
    Player *player = (Player *)lbl_802C6280;
    if (amount <= 0)
        return amount;
    if (*(short *)(lbl_803381B0 + 0xE4) < 0)
        return 0;
process_next:
    {
        Entry *entry;
        if (*(short *)(lbl_803381B0 + 0xE4) >= *(short *)(lbl_803381B0 + 0xE6))
            return amount;
        entry = player->entries[*(short *)(lbl_803381B0 + 0xE4) + 16];
        if (entry != 0) {
            entry->state0 = 0;
            entry->state1 = 0;
            entry->state2 = 0;
            amount--;
            *(short *)(lbl_803381B0 + 0xE4) += 1;
        }
    }
    if (amount > 0)
        goto process_next;
    return amount;
}

void fn_800F947C(int mode, float *position, unsigned char action)
{
    extern unsigned char lbl_802C6280[];
    extern unsigned short lbl_80202D80[];
    extern unsigned char fn_800FEA9C(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void *fn_800E2D54(float, float, float, int, int, int);
    extern void fn_800A0DB0(void *, int, int, float);
    extern void *fn_800C513C(int, int, float *);
    unsigned char *player = lbl_802C6280;
    unsigned char *effect;
    unsigned int mask;
    if (action > 0x56) return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) return;
    action = fn_800FEA9C(&action);
    if ((unsigned char)(action - 8) <= 2) {
        if (mode != 0 || action != 3) fn_80129D10(0, 0x60);
        fn_800E2D54(position[0], position[1], position[2], 0, action - 8, 2);
        return;
    }
    if ((unsigned char)(action - 11) <= 2) {
        if (mode != 0 || action != 3) fn_80129D10(0, 0x60);
        if (action == 11) fn_800A0DB0(position, 100, 1, 0.0f);
        else if (action == 12) fn_800A0DB0(position, 500, 1, 0.0f);
        else if (action == 13) fn_800A0DB0(position, 1000, 1, 0.0f);
        return;
    }
    if (action == 0x55) {
        effect = fn_800C513C(0x74, 0x16, position);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x114) = action;
            *(float *)(effect + 0x98) = 1.2f;
            *(unsigned int *)(effect + 0x248) |= 0x40000;
            effect[0x24C] = player[0x794];
            if (mode != 0 || action != 3) fn_80129D10(0, 0x60);
        }
        return;
    }
    if (action == 0x56) {
        effect = fn_800C513C(0x3B, 0x16, position);
        if (effect != 0) {
            *(unsigned int *)(effect + 0x114) = action;
            *(float *)(effect + 0x98) = 1.2f;
            *(unsigned int *)(effect + 0x248) |= 0x40000;
            effect[0x24C] = player[0x794];
            if (mode != 0 || action != 3) fn_80129D10(0, 0x60);
        }
        return;
    }
    mask = 0;
    switch (action) {
    case 7: mask = 1; break;
    case 14: mask = 2; break;
    case 15: mask = 4; break;
    case 16: mask = 8; break;
    case 17: mask = 16; break;
    case 18: mask = 32; break;
    case 19: mask = 64; break;
    case 20: mask = 128; break;
    }
    if (mask != 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xA64) & mask) action = 1;
        else {
            action = 7;
            *(unsigned int *)(lbl_803381B0 + 0xA64) |= mask;
        }
    }
    effect = fn_800C513C(lbl_80202D80[action], 0x16, position);
    if (effect != 0) {
        *(unsigned int *)(effect + 0x114) = action;
        if (action == 4 || action == 5) *(float *)(effect + 0x98) = 1.9f;
        else if (action != 3) {
            if (action == 7) *(float *)(effect + 0x98) = 1.6f;
            else *(float *)(effect + 0x98) = 1.2f;
        }
        *(unsigned int *)(effect + 0x248) |= 0x40000;
        effect[0x24C] = player[0x794];
        if (mode != 0 || action != 3) fn_80129D10(0, 0x60);
    }
}

void fn_800F97A4(void *actor)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    unsigned int value, i, digits, digit;
    typedef struct {
        unsigned char pad0[0x98];
        float scale, speed;
        unsigned char padA0[4];
        unsigned char state;
        unsigned char padA5[0x1F];
        float fade;
        unsigned char padC8[8];
        unsigned int flags;
        unsigned short timer;
        unsigned char padD6[0x36];
        unsigned int mode;
        unsigned char pad110[0x116];
        unsigned short layer;
    } DigitEffect;
    unsigned char *effect;
    typedef struct {
        unsigned char pad[0x28E8];
        int pending;
        unsigned char pad28EC[0x18];
        int previous;
        unsigned char pad2908[0x14];
        unsigned char *slots[6];
    } DigitActor;
    DigitActor *entity = actor;
    float position[3];
    if (entity->pending > 0) {
        int pending = entity->pending - 10;
        if (pending < 0) {
            entity->pending = 0;
            *(int *)(lbl_803381B0 + 0xF8) += 10 + pending;
        } else {
            entity->pending = pending;
            *(int *)(lbl_803381B0 + 0xF8) += 10;
        }
    }
    if (*(int *)(lbl_803381B0 + 0xF8) == entity->previous)
        return;
    value = *(int *)(lbl_803381B0 + 0xF8);
    digits = 1;
    if (value > 999999)
        value = 999999;
    for (i = 0; i < 6; i++) {
        if (value % 10 != 0)
            digits = i + 1;
        value /= 10;
    }
    value = *(int *)(lbl_803381B0 + 0xF8);
    if (value > 999999)
        value = 999999;
    position[1] = 112.0f;
    position[2] = 0.0f;
    for (i = 0; i < digits; i++) {
        digit = value % 10;
        digit += 127;
        effect = entity->slots[i];
        if (effect != 0) {
            if (fn_800C3358(effect, (unsigned short)digit))
                goto next;
            ((DigitEffect *)effect)->mode = 0x01040100;
            ((DigitEffect *)effect)->flags &= ~0x2000;
            ((DigitEffect *)effect)->fade = 0.85f;
            ((DigitEffect *)effect)->timer = 0;
            ((DigitEffect *)effect)->speed = 0.03f;
            ((DigitEffect *)effect)->state = 2;
            ((DigitEffect *)effect)->layer -= 1;
        }
        position[0] = (unsigned int)(489 - i * 14);
        effect = fn_800C5228(digit, 7, position, 15);
        if (effect != 0) {
            fn_8010EC3C(effect, 0);
            ((DigitEffect *)effect)->scale = 0.5f;
        }
        entity->slots[i] = effect;
next:
        value /= 10;
    }
    entity->previous = *(int *)(lbl_803381B0 + 0xF8);
}

void fn_800F99F0(void *actor)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    unsigned int value, i, digits = 1, digit;
    typedef struct {
        unsigned char pad0[0x98];
        float scale, speed;
        unsigned char padA0[4];
        unsigned char state;
        unsigned char padA5[0x1F];
        float fade;
        unsigned char padC8[8];
        unsigned int flags;
        unsigned short timer;
        unsigned char padD6[0x36];
        unsigned int mode;
        unsigned char pad110[0x116];
        unsigned short layer;
    } DigitEffect;
    unsigned char *effect;
    typedef struct { unsigned char pad[0x2908]; unsigned char *slots[5]; } DigitActor;
    DigitActor *entity = actor;
    float position[3];
    value = *(int *)(lbl_803381B0 + 0x9D0);
    if (value > 99999) value = 99999;
    for (i = 0; i < 5; i++) {
        if (value % 10 != 0) digits = i + 1;
        value /= 10;
    }
    value = *(int *)(lbl_803381B0 + 0x9D0) % 50;
    if (value > 99999) value = 99999;
    position[2] = 0.0f;
    position[1] = 62.0f;
    for (i = 0; i < digits; i++) {
        digit = value % 10;
        effect = entity->slots[i];
        if (effect != 0) {
            if (fn_800C3358(effect, (unsigned short)(digit + 127))) goto next;
            ((DigitEffect *)effect)->mode = 0x01040100;
            ((DigitEffect *)effect)->flags &= ~0x2000;
            ((DigitEffect *)effect)->fade = 0.85f;
            ((DigitEffect *)effect)->timer = 0;
            ((DigitEffect *)effect)->speed = 0.03f;
            ((DigitEffect *)effect)->state = 2;
            ((DigitEffect *)effect)->layer -= 1;
        }
        entity->slots[i] = 0;
        position[0] = (unsigned int)(466 - i * 12);
        if (digit != 0 || i == 0) {
            effect = fn_800C5228(digit + 127, 7, position, (unsigned short)(14 - i));
            if (effect != 0) {
                fn_8010EC3C(effect, 0);
                ((DigitEffect *)effect)->scale = 0.5f;
            }
            entity->slots[i] = effect;
        } else {
            entity->slots[i] = 0;
        }
next:
        value /= 10;
    }
}

void fn_800F9C20(void *actor, int mode)
{
    extern void fn_800F99F0(void *);
    extern int fn_80129D10(int, int);
    unsigned char *bytes = actor;
    typedef struct Context {
        unsigned char pad0[0xE0];
        short current;
        short maximum;
        unsigned char padE4[0x9D0 - 0xE4];
        int previous;
        int count;
    } Context;
    int old;
    if (*(int *)(lbl_803381B0 + 0x9D4) > 249)
        return;
    if (mode != 0) {
        fn_800F99F0(actor);
        return;
    }
    if (*(int *)(lbl_803381B0 + 0x9D0) == *(int *)(lbl_803381B0 + 0x9D4))
        return;
    fn_800F99F0(actor);
    old = ((Context *)lbl_803381B0)->count;
    ((Context *)lbl_803381B0)->count = old + 1;
    if ((unsigned int)old < 250 && ((Context *)lbl_803381B0)->count % 50 == 0) {
        fn_80129D10(0, 0x93);
        fn_80129D10(0, 0xF);
    }
    ((Context *)lbl_803381B0)->maximum = 500 + (((Context *)lbl_803381B0)->count / 50) * 200;
    if (((Context *)lbl_803381B0)->maximum > 1500)
        ((Context *)lbl_803381B0)->maximum = 1500;
    if (*(short *)(lbl_803381B0 + 0xE0) + *(short *)(bytes + 0x112A) >= 1500)
        *(short *)(bytes + 0x112A) = 1500 - *(short *)(lbl_803381B0 + 0xE0);
    if (*(short *)(bytes + 0x112A) < 0)
        *(short *)(bytes + 0x112A) = 0;
}

void fn_800F9D48(unsigned char *actor)
{
    *(unsigned short *)(actor + 0x10D6) = 0;
    *(unsigned short *)(actor + 0x10DC) = 0;
    actor[0x295E] = 0;
    if (actor[0x7E7] != 0) {
        if (*(unsigned short *)(actor + 0x10D4) > lbl_803381B0[0xED] + 4)
            *(unsigned short *)(actor + 0x10D4) = 0;
        if (*(unsigned short *)(actor + 0x10D2) > lbl_803381B0[0xEC] + 4)
            *(unsigned short *)(actor + 0x10D2) = 0;
    } else {
        if (*(unsigned short *)(actor + 0x10D4) > lbl_803381B0[0xED])
            *(unsigned short *)(actor + 0x10D4) = 0;
        if (*(unsigned short *)(actor + 0x10D2) > lbl_803381B0[0xEC])
            *(unsigned short *)(actor + 0x10D2) = 0;
    }
}

void fn_800F9DD4(int amount)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_800C5228(int, int, float *, int);
    typedef struct {
        unsigned char pad[0xFB8];
        unsigned char *entries[64];
    } Player;
    Player *table = (Player *)lbl_802C6280;
    unsigned char *player = (unsigned char *)table;
    unsigned char *game = lbl_803381B0;
    float scale = *(float *)(game + 0x52484);
    unsigned int i, count;
    if ((*(unsigned int *)(player + 0x7A8) & 0x10000000) &&
        *(short *)(player + 0x111A) > 0)
        return;
    if (amount < 20) {
        if (player[0x90] == 1) {
            scale *= 10.0f;
            *(short *)(player + 0x289C) += amount * (short)scale;
            player[0x2902] = 100;
            *(short *)(player + 0x289E) = 600;
        }
    } else {
        *(short *)(player + 0x289C) = 0;
        player[0x2902] = 10;
        if (*(unsigned int *)(game + 0xA70) & 0x100)
            return;
        if (player[0x10E4] == 0) amount *= 2;
        if (*(signed char *)(game + 0xF1) == 2) amount *= 2;
        if (*(signed char *)(game + 0xF1) == 3) amount *= 4;
        if (game[0x160] == 6) amount *= 2;
        count = amount / 100;
        for (i = 0; i < count; i++) {
            /* Preserve the original load and call-setup register lifetimes. */
            register unsigned char *actor asm("r3");
            register unsigned char *effect asm("r9");
            short index = --*(short *)(lbl_803381B0 + 0xE4);
            if (index < 0) return;
            actor = table->entries[index + 16];
            if (actor != 0) {
                effect = actor;
                effect[0x10B] = 4;
                effect = fn_800C5228(0xE1, 1, (float *)(effect + 0x40), 8);
                if (effect != 0) *(float *)(effect + 0x9C) = 0.08f;
                fn_800C5228(0xE1, 0x27, (float *)(effect + 0x40), 8);
            }
        }
    }
}

void fn_800F9F8C(int mode)
{
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    unsigned int *bits = (unsigned int *)(lbl_803381B0 + 0x4C2E0);
    int i;
    unsigned char *effect;
    if (mode != 0) {
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if (fn_800C3358(effect, 0x89)) {
                    effect[0xC9] = 1;
                    effect[0xA4] = 1;
                }
            }
        }
    } else {
        for (i = 0; i < *(unsigned int *)(lbl_803381B0 + 0x44); i++) {
            if ((bits[i >> 5] >> (i & 31)) & 1) {
                effect = *(unsigned char **)(lbl_803381B0 + 0x10) + i * 0x388;
                if (fn_800C3358(effect, 0x89))
                    fn_8019CAC0(effect);
            }
        }
    }
}

void fn_800FA0AC(void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void *fn_8019D610(void *, int);
    extern void fn_800FA434(void);
    extern int fn_80129D10(int, int);
    extern void fn_8019D768(float *, float *);
    extern void fn_8019CAC0(void *);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char pad[0x14]; float x, y, z; } Work;
    int digit;
    unsigned char *player = lbl_802C6280;
    unsigned char *node = fn_8019D610(*(void **)((unsigned char *)actor + 0x84), 0);
    unsigned char *effect;
    unsigned int x;
    Vector position, copy;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
        fn_800FA434();
        return;
    }
    lbl_803381B0[0x5245A] = 1;
    switch (player[0x28FF]) {
    case 0: fn_80129D10(0, 0x61); break;
    case 1: fn_80129D10(0, 0x62); break;
    case 2: fn_80129D10(0, 0x63); break;
    case 3: fn_80129D10(0, 0x66); break;
    default: fn_80129D10(0, 0x67); break;
    }
    player[0x28FF]++;
    if (player[0x28FF] > 99) {
        player[0x28FF] = 99;
        return;
    }
    if (player[0x28FF] <= 1) return;
    position = *(Vector *)(node + 0xA0);
    position.y += 40.0f;
    copy = position;
    fn_8019D768((float *)&copy, (float *)&position);
    effect = *(unsigned char **)(player + 0x104C);
    if (effect != 0) fn_8019CAC0(effect);
    effect = fn_800C5228(0x52, 0x2F, (float *)&position, 10);
    if (effect != 0) {
        Work *work = (Work *)(effect + 0x114);
        fn_8010EC3C(effect, 0);
        work->x = 315.0f;
        work->y = 110.0f;
        work->z = 0.0f;
    }
    *(unsigned char **)(player + 0x104C) = effect;
    x = 10;
    position.x += (float)x;
    position.y += 4.0f;
    if (player[0x28FF] > 9) {
        digit = (unsigned char)(player[0x28FF] / 10) + 0xF2;
        effect = *(unsigned char **)(player + 0x1060);
        if (effect != 0) fn_8019CAC0(effect);
        effect = fn_800C5228(digit, 0x2F, (float *)&position, 9);
        if (effect != 0) {
            Work *work = (Work *)(effect + 0x114);
            fn_8010EC3C(effect, 0);
            *(float *)(effect + 0x98) = 1.3f;
            work->x = (float)(unsigned int)(315 + x);
            work->y = 114.0f;
            work->z = 0.0f;
        }
        *(unsigned char **)(player + 0x1060) = effect;
        position.x += 28.0f;
        x = 38;
    }
    digit = (unsigned char)(player[0x28FF] % 10) + 0xF2;
    effect = *(unsigned char **)(player + 0x105C);
    if (effect != 0) fn_8019CAC0(effect);
    effect = fn_800C5228(digit, 0x2F, (float *)&position, 9);
    if (effect != 0) {
        Work *work = (Work *)(effect + 0x114);
        fn_8010EC3C(effect, 0);
        *(float *)(effect + 0x98) = 1.3f;
        work->x = (float)(unsigned int)(315 + x);
        work->y = 114.0f;
        work->z = 0.0f;
    }
    *(unsigned char **)(player + 0x105C) = effect;
}

extern unsigned char *lbl_803381B0;
extern unsigned char lbl_802C8B7F[];

void fn_800FA434(void) {
    lbl_803381B0[0x5245A] = 0;
    lbl_802C8B7F[0] = 0;
}

void fn_800FA450(void *actor, int amount)
{
    extern void fn_800D75D4(int group);
    unsigned char *bytes = actor;

    if (amount != 0 && !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)) {
        *(unsigned short *)(bytes + 0x28EC) += amount;
        *(unsigned short *)(bytes + 0x28F6) = 0x708;
        if (*(unsigned short *)(bytes + 0x28F4) == 0)
            *(unsigned short *)(bytes + 0x28F4) = 1;
        fn_800D75D4(3);
    }
}

void fn_800FA4B4(void *actor)
{
    *(unsigned int *)(lbl_803381B0 + 0xF8) += *(unsigned int *)((unsigned char *)actor + 0x28E8);
    *(unsigned int *)((unsigned char *)actor + 0x28E8) = 0;
}

void fn_800FA4D4(void *actor, int mode)
{
    extern void fn_800FA434(void);
    extern void fn_800F9F8C(int);
    extern void *fn_800C5228(int, int, float *, int);
    extern int fn_80129D10(int, int);
    typedef struct {
        unsigned char pad[0xFB8];
        unsigned char *slots[64];
    } ScoreActor;
    unsigned char *bytes = actor;
    ScoreActor *player = actor;
    unsigned int combo = bytes[0x28FF];
    unsigned int score, value, i, digits = 0;
    int y;
    unsigned char *effect;
    float position[3];

    int count = *(unsigned short *)(bytes + 0x28EE);
    if (combo != 0) {
        unsigned int factor = combo * 10;
        score = (count + *(unsigned short *)(bytes + 0x28EC)) * factor;
    } else {
        score = (count + *(unsigned short *)(bytes + 0x28EC)) * 10;
    }
    *(unsigned int *)(bytes + 0x28E8) += score;
    fn_800FA434();
    *(unsigned short *)(bytes + 0x28EC) = 0;
    *(unsigned short *)(bytes + 0x28EE) = 0;
    *(unsigned short *)(bytes + 0x28F0) = 0;
    *(unsigned short *)(bytes + 0x28F2) = 0;
    *(unsigned short *)(bytes + 0x28F4) = 0;
    *(unsigned short *)(bytes + 0x28F6) = 0;
    for (i = 36; i < 43; i++) {
        effect = player->slots[i];
        if (effect != 0) {
            effect[0xC9] = 1;
            effect[0xA4] = 1;
        }
        player->slots[i] = 0;
    }
    fn_800F9F8C(mode);
    if (score == 0) return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) return;
    position[2] = 0.0f;
    if (combo > 1) {
        position[0] = 276.0f;
        position[1] = 78.0f;
        effect = fn_800C5228(0x57, 0, position, 7);
        if (effect != 0) {
            *(float *)(effect + 0x228) = 90.0f;
            effect[0x114] = 3;
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x98) = 1.3f;
        }
        fn_80129D10(0, 0x68);
        y = 25;
        if (score <= 200) fn_80129D10(0, 0xA4);
        else if (score <= 500) fn_80129D10(0, 0xA6);
        else if (score <= 1000) fn_80129D10(0, 0xA8);
        else if (score <= 3000) fn_80129D10(0, 0xAA);
        else fn_80129D10(0, 0xC6);
    } else {
        y = -5;
    }
    if (score > 999) position[0] = 236.0f;
    else if (score > 99) position[0] = 248.0f;
    else position[0] = 264.0f;
    position[1] = y + 92;
    effect = fn_800C5228(0x56, 0, position, 8);
    if (effect != 0) {
        effect[0x114] = 3;
        *(float *)(effect + 0x228) = 90.0f;
        *(unsigned int *)(effect + 0xD0) |= 0x2000;
        if (combo > 1) *(float *)(effect + 0x98) = 0.85f;
        else if (score > 999) *(float *)(effect + 0x98) = 0.85f;
        else if (score > 99) *(float *)(effect + 0x98) = 0.7f;
        else *(float *)(effect + 0x98) = 0.6f;
    }
    value = score;
    if (value > 9999) value = 9999;
    for (i = 0; i < 4; i++) {
        if (value % 10 != 0) digits = i + 1;
        value /= 10;
    }
    value = score;
    if (value > 9999) value = 9999;
    for (i = 0; i < digits; i++) {
        position[0] = (unsigned int)(280 - i * 30);
        position[1] = y + 98;
        effect = fn_800C5228(value % 10 + 127, 0, position, 7);
        if (effect != 0) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0x228) = 90.0f;
            effect[0x114] = 3;
        }
        value /= 10;
    }
    position[0] = 384.0f;
    position[1] = y + 112;
    effect = fn_800C5228(0x75, 0, position, 7);
    if (effect != 0) {
        *(unsigned int *)(effect + 0xD0) |= 0x2000;
        *(float *)(effect + 0x228) = 90.0f;
        effect[0x114] = 3;
    }
}

void fn_800FA948(void *actor)
{
    extern void fn_800FA4D4(void *, int);
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    extern void *fn_800C5228(int, int, float *, int);
    unsigned char *bytes = actor;
    unsigned int i;
    unsigned short digit;
    unsigned char *effect;
    typedef struct {
        unsigned char pad[2];
        unsigned char tens, ones;
        float vx, vy, vz;
        float x, y, z;
    } ScoreMotion;
    ScoreMotion *data;
    float position[4];
    float target;
    float step = *(float *)(lbl_803381B0 + 0x52484) * 10.0f;

    if (*(short *)(bytes + 0x28F6) > 0) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000))
            *(short *)(bytes + 0x28F6) -= (unsigned int)step;
        if (*(short *)(bytes + 0x28F6) <= 1) {
            fn_800FA4D4(actor, 1);
            return;
        }
    }
    if (*(unsigned short *)(bytes + 0x28F4) != 0) {
        if (--*(unsigned short *)(bytes + 0x28F4) == 0) {
            for (i = 0; i < *(unsigned short *)(bytes + 0x28EC); i++) {
                digit = (unsigned char)((unsigned int)fn_8019D630() % 3);
                switch ((unsigned int)digit) {
                case 0: fn_80129D10(0, 0x72); break;
                case 1: fn_80129D10(0, 0x73); break;
                case 2: fn_80129D10(0, 0x74); break;
                }
                position[0] = *(float *)(bytes + 0x10C4);
                position[1] = *(float *)(bytes + 0x10C8) + 50.0f;
                position[2] = 0.0f;
                effect = fn_800C5228(0x89, 0x14, position, (unsigned short)(21 - i));
                if (effect != 0) {
                    data = (ScoreMotion *)(effect + 0x114);
                    *(float *)(effect + 0x98) = 2.0f;
                    *(unsigned int *)(effect + 0x10C) = 0x01040100;
                    *(float *)(effect + 0xA8) = 243.0f;
                    *(float *)(effect + 0xAC) = 136.0f;
                    *(float *)(effect + 0xB0) = 244.0f;
                    *(float *)(effect + 0xB4) = 190.0f;
                    *(float *)(effect + 0x9C) = -0.1f;
                    *(float *)(effect + 0xA0) = 1.0f;
                    digit = *(unsigned short *)(bytes + 0x28EE) % 10U;
                    data->tens = *(unsigned short *)(bytes + 0x28EE) / 10U;
                    data->ones = digit;
                    target = digit * 20U + 40.0f;
                    data->vx = (target - *(float *)(effect + 0x40)) / 20.0f;
                    data->vy = (100.0f - *(float *)(effect + 0x44)) / 20.0f;
                    data->vz = 0.0f;
                    data->x = target;
                    data->y = 110.0f;
                    data->z = 0.0f;
                    *(unsigned int *)(lbl_803381B0 + 0x9C8) += 1;
                    *(unsigned short *)(bytes + 0x28EE) += 1;
                }
            }
            *(unsigned short *)(bytes + 0x28EC) = 0;
        }
    }
}

int fn_800FAC90(void *actor, int mode, float distance_limit)
{
    extern unsigned char lbl_802C6280[];
    extern int fn_800E95A8(void *, void *);
    extern float fn_800E90A4(float *, float *);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    if (fn_800E95A8(actor, player)) {
        if (fn_800E90A4((float *)(bytes + 0x60), (float *)(player + 0x60)) <= distance_limit) {
            if (mode & 1) {
                unsigned int state = *(unsigned int *)(player + 0x90) & 0xFFFF0000;
                if (state == 0x01050000 || state == 0x01090000 || state == 0x010A0000)
                    return 1;
            } else {
                if ((*(unsigned int *)(player + 0x90) & 0xFFFF0000) == 0x01060000)
                    return 2;
            }
            return -1;
        }
    }
    return 0;
}

void fn_800FAD58(int mode, void *actor)
{
    extern unsigned char lbl_802C6280[];
    extern void fn_800FA450(void *, int);
    extern void fn_800F947C(int, void *, unsigned char);
    extern int fn_80129D10(int, int);
    unsigned char *bytes = actor;
    unsigned char *player = lbl_802C6280;
    if (bytes[0x1266] != 0) {
        bytes[0x1266]--;
        fn_800FA450(player, 1);
    }
    if (bytes[0x1267] != 0) {
        bytes[0x1267]--;
        fn_800F947C(0, bytes + 0x60, 3);
    }
    if (mode == 1) {
        fn_80129D10(0, 0x26);
        fn_80129D10(0, 0x4F);
    }
    if (mode == 2) {
        fn_80129D10(0, 0x27);
        fn_80129D10(0, 0x4E);
    }
    player[0x10E5] = 1;
}

void fn_800FAE18(unsigned char *actor)
{
    extern unsigned char *lbl_802C6184[56];
    extern unsigned char *lbl_802C60A4[];
    extern void fn_800A1240(void *);
    extern void *fn_800FE970(void *, void *, int, float *, float, int, int);
    extern void *fn_800C513C(int, int, float *);
    typedef struct {
        float x, y, z;
    } Vec;
    typedef struct {
        unsigned char pad0[0x40];
        Vec source;
        unsigned char pad4C[0x4C];
        float scale;
        unsigned char pad9C[0x34];
        unsigned int flags;
        unsigned char padD4[0x37];
        unsigned char state;
        unsigned char pad10C[8];
        Vec a, b;
        unsigned char pad12C[0x11C];
        unsigned int flags248;
        unsigned char color;
    } Effect;
    typedef struct {
        unsigned char pad[0x40];
        unsigned char *entries[48];
        short index;
    } Links;
    unsigned char *previous, *current, *chain, *effect;
    unsigned int i;
    int delay;
    unsigned char *sub = actor + 0x5E8;
    if (*(unsigned short *)(actor + 0x10DC) <= 1)
        return;
    actor[0x295E] = 0;
    chain = *(unsigned char **)(((Links *)sub)->entries[((Links *)sub)->index - 1] + 0x28);
    for (i = 0; i < 56; i++)
        lbl_802C6184[i] = 0;
    *(unsigned short *)(actor + 0x10DE) = 7;
    if (*(unsigned short *)(actor + 0x10DC) > *(unsigned short *)(actor + 0x10DE))
        *(unsigned short *)(actor + 0x10DC) = 7;
    previous = actor;
    for (i = 0; i < *(unsigned short *)(actor + 0x10DC) - 1; i++) {
        lbl_802C6184[i] = chain;
        fn_800A1240(chain);
        current = lbl_802C60A4[0];
        if (current != 0) {
            delay = 10 - i * 2;
            if (delay < 10)
                delay = 10;
            chain = current;
            fn_800FE970(actor, current, 0, 0, 20.0f, 0xA200, (signed char)delay);
            if (*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x800)
                effect = fn_800C513C(i + 0x15C, 0x26, (float *)(previous + 0x60));
            else
                effect = fn_800C513C(i + 0x158, 0x26, (float *)(previous + 0x60));
            if (effect != 0) {
                float *v = (float *)(effect + 0x114);
                ((Effect *)effect)->flags248 |= 0x40000;
                ((Effect *)effect)->color = actor[0x794];
                ((Effect *)effect)->source.y += 80.0f;
                ((Effect *)effect)->state = 0;
                ((Effect *)effect)->scale = 1.35f;
                *(Vec *)(v + 3) = ((Effect *)effect)->source;
                *(Vec *)v = *(Vec *)(current + 0x60);
                v[1] += 80.0f;
                if (v[5] > v[2]) {
                    ((Effect *)effect)->flags |= 4;
                    v[2] += 50.0f;
                } else {
                    v[2] -= 50.0f;
                }
            }
            previous = current;
        }
    }
}

void fn_800FB054(void *object)
{
    extern int fn_800FE1AC(void *, int);
    extern void fn_800FA450(void *, int);
    extern int fn_80129D10(int, int);
    extern void fn_800FBCA4(void *);
    extern void fn_800FAE18(unsigned char *);
    extern int fn_800A29A8(void *, int);
    extern void fn_800A11F8(void *);
    extern void fn_800F947C(int, float *, unsigned char);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE8EC(void *, float *);
    extern void fn_8018D940(void *, int, int);
    extern void fn_800F9DD4(int);
    extern const float lbl_80202EB0[], lbl_80202EB4[], lbl_80202EB8[], lbl_80202EBC[];
    extern const float lbl_80202EC0[], lbl_80202EC4[], lbl_80202EC8[], lbl_80202ECC[];
    unsigned char *actor = object;
    typedef struct {
        unsigned char *hit[16], *other[16], *attack[16], *defend[16];
        short count, count2;
    } Contacts;
    Contacts *part;
    unsigned char *hit, *other, *target, *effect, *node;
    unsigned int i;
    unsigned int flags = 0;
    int changed = 0;
    int rejected, active, extra, amount;
    unsigned int mask;
    unsigned char *previous;
    int result, kind;
    float scale;
    float position[3];

    if ((*(unsigned short *)(lbl_803381B0 + 0x52430))) (*(unsigned short *)(lbl_803381B0 + 0x52430))--;
    fn_800FE1AC(actor,1);
    part = (Contacts *)(actor + 0x5E8);
    if (part->count) {
        (*(float *)(actor + 0x10D8)) = lbl_80202EB0[0];
        rejected = 0;
        active = 0;
        mask = 0;
        extra = 0;
        amount = 0;
        for (i = 0; i < part->count; i++) {
            hit = part->hit[i];
            other = part->other[i];
            if (!((*(unsigned int *)(hit + 0x38)) & 0x100000)) {
                if ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x40000000) {
                    amount = ((*(unsigned int *)(hit + 0x38)) & 0x400) ? 2 : 1;
                }
                if ((*(unsigned int *)(hit + 0x38)) & 0x10) mask |= 0x10;
                if ((*(unsigned int *)(hit + 0x38)) & 0x20) mask |= 0x20;
                if ((*(unsigned int *)(hit + 0x38)) & 0x400) {
                    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x8000000) extra = 1;
                    mask |= 0x400;
                }
                if ((*(unsigned int *)(hit + 0x38)) & 0x100) mask |= 0x100;
                if ((*(unsigned int *)(hit + 0x5C)) & 0x2000) flags |= 0x2000;
                if ((*(unsigned int *)(hit + 0x5C)) & 0x4000) flags |= 0x4000;
                active = 1;
            } else if (!((*(unsigned int *)(hit + 0x38)) & 0x80000) || ((*(unsigned int *)(other + 0x38)) & 0x40000)) {
                node = (*(unsigned char * *)(hit + 0x28));
                if (node) {
                    node[0x2C0] = 1;
                    if (!((*(unsigned int *)(hit + 0x38)) & 0x4000)) node[0x15B] = 1;
                    if (!((*(unsigned int *)(other + 0x38)) & 0x40000000)) node[0x2C0] = 2;
                }
            }
            if ((*(unsigned int *)(other + 0x38)) & 0x40000000) {
                extra = 0;
                amount = 0;
            }
        }
        if (active) {
            {
                /* A typed scalar subobject preserves the original update schedule. */
                struct Counter { unsigned short value; } *counter =
                    (struct Counter *)(actor + 0x10D6);
                actor[0x15B] = 1;
                actor[0x796] = 1;
                ++counter->value;
            }
            if ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x8000000) {
                actor[0x295E]++;
                if (lbl_803381B0[0xF0] == 2) goto increment_count;
                if (lbl_803381B0[0xF0] == 1) {
                    if (actor[0x295E] <= 1) goto count_done;
                } else if (actor[0x295E] <= 3) goto count_done;
            increment_count:
                (*(unsigned short *)(actor + 0x10DC))++;
            count_done:;
            }
            fn_800FA450(actor,amount + extra);
            if ((flags & 0x6000) == 0x6000) fn_800FA450(actor,2);
            if (((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x8000000) && actor[0x10E4] &&
                !((*(unsigned int *)(actor + 0x174)) & 0x80) && actor[0x95] != 2) {
                actor[0x10E6]++;
                if ((*(int *)(actor + 0x110C)) > 0) {
                    if (actor[0x10E6] > 3) {
                        actor[0x10E6] = 0;
                        (*(int *)(actor + 0x110C)) += 200;
                    }
                } else if (actor[0x10E6] > 9) {
                    actor[0x10E6] = 0;
                    (*(int *)(actor + 0x110C)) = 4800;
                    fn_80129D10(0,0x42);
                    if (!(*(int *)(actor + 0x7FC))) {
                        (*(int *)(actor + 0x7FC)) = fn_80129D10(0,0x47);
                        fn_800FBCA4(actor);
                    }
                }
            } else actor[0x10E6] = 0;
            if ((*(unsigned short *)(actor + 0x10DC)) && ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x8000000) && (mask & 0x30)) {
                if (lbl_803381B0[0xF0] == 2) fn_800FAE18(actor);
                else if (lbl_803381B0[0xF0] == 1) {
                    if (actor[0x295E] > 1) fn_800FAE18(actor);
                } else if (actor[0x295E] > 3) fn_800FAE18(actor);
            }
            if (mask & 0x20) {
                if (lbl_803381B0[0x1EFB] == 0x80) changed = 1;
                lbl_803381B0[0x1EFB] = 0xFF;
            } else if (mask & 0x10) {
                if (lbl_803381B0[0x1EFB] == 0xFF) changed = 1;
                lbl_803381B0[0x1EFB] = 0x80;
            }
        }
        previous = 0;
        for (i = 0; i < part->count; i++) {
            hit = part->hit[i];
            other = part->other[i];
            target = (*(unsigned char * *)(other + 0x28));
            if (!target || target[0x97] != 3) continue;
            if (!((*(unsigned int *)(hit + 0x38)) & 0x20000000)) (*(unsigned int *)(target + 0x82C)) |= 0x80000000;
            if (previous == target) continue;
            result = fn_800A29A8(target,0);
            previous = target;
            if (!result) {
                rejected = 1;
                if (((*(unsigned int *)(hit + 0x38)) & 0x100000) && (*(unsigned char * *)(hit + 0x28))) (*(unsigned char * *)(hit + 0x28))[0x2C0] = 3;
            } else if (changed && !((*(unsigned int *)(lbl_803381B0 + 0xA70)) & 0x8000000) &&
                       !((*(unsigned int *)(other + 0x38)) & 0x40000000) && !((*(unsigned int *)(target + 0x8C)) & 0x100000)) {
                if ((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x49000000) {
                    lbl_803381B0[0x1EFA]++;
                    if (*(signed char *)(lbl_803381B0+0x1EFA) > 20) lbl_803381B0[0x1EFA] = 0;
                    if (*(signed char *)(lbl_803381B0+0x1EFA) == 10) fn_800F947C(0,(float *)(target+0x60),4);
                    else if (*(signed char *)(lbl_803381B0+0x1EFA) == 20) fn_800F947C(0,(float *)(target+0x60),6);
                    else fn_800F947C(0,(float *)(target+0x60),3);
                } else fn_800A11F8(target);
            }
            if (lbl_803381B0[0x5244E]) { kind = 0x109; scale = lbl_80202EB0[0]; }
            else { kind = 0x107; scale = lbl_80202EB4[0]; }
            if ((unsigned int)((*(int *)(hit + 0x30)) + 2) > 1) {
                if ((unsigned int)(hit[0x3E]-30) <= 1) effect = fn_800C513C(kind,1,(float *)(hit+0x40));
                else effect = fn_800C503C(kind,1,(*(unsigned char * *)(actor + 0x84)),(*(int *)(hit + 0x30)));
            } else if (hit[0x3E] == 0xFF) effect = fn_800C513C(kind,1,(float *)(hit+0x40));
            else if ((unsigned int)((*(int *)(other + 0x30)) + 2) > 1) {
                effect = fn_800C503C(kind,1,(*(unsigned char * *)((*(unsigned char * *)(other + 0x28)) + 0x84)),(*(int *)(other + 0x30)));
                if (effect) (*(float *)(effect + 0x44)) = lbl_80202EB8[0];
            } else {
                position[0] = lbl_80202EBC[0];
                position[1] = lbl_80202EB8[0];
                position[2] = lbl_80202EBC[0];
                fn_800067D0(*(signed char *)(actor+0x794),(*(unsigned int *)(target + 0x8C))&0x80000,
                            (*(unsigned char * *)(other + 0x28))+0x60,(*(unsigned char * *)(other + 0x28))+0x6C,position,position,0,0);
                effect = fn_800C513C(kind,1,position);
            }
            if (effect) {
                (*(float *)(effect + 0x98)) = scale;
                (*(unsigned int *)(effect + 0xD0)) |= 0x2008;
                (*(float *)(effect + 0x238)) = lbl_80202EC0[0];
                fn_800EA618(effect+0x258,(*(unsigned char * *)(other + 0x28)),0);
                if ((*(float *)(target + 0x70)) >= lbl_80202EC4[0]) (*(unsigned int *)(effect + 0xD0)) |= 4;
            }
            if (!((*(unsigned int *)(hit + 0x38)) & 0x4000)) {
                target[0x15B] = result ? 2 : 1;
                (*(unsigned short *)(lbl_803381B0 + 0x52430)) = 4;
            } else target[0x15B] = 0;
        }
        if (active && actor[0x95] != 2 && !(mask & 0x400) &&
            !((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x40000000) && rejected)
            fn_800FE8C0(actor,1,11);
    }
    if (((*(unsigned int *)(lbl_803381B0 + 0xA70)) & 0x8000010) == 0x8000000) return;
    if (actor[0x830] == 0xFF) return;
    if (actor[0x830] != 0) return;
    if (((*(unsigned int *)(actor + 0x7A8)) & 0x10000000) && (*(short *)(actor + 0x111A)) > 0) return;
    if (!part->count2) return;
    {
        unsigned int reaction_flags = 0;
        for (i = 0; i < part->count2; i++) {
            effect = part->defend[i];
            if ((*(unsigned int *)(effect + 0x5C)) & 4) reaction_flags |= 4;
            if ((*(unsigned int *)(effect + 0x5C)) & 0x10) reaction_flags |= 0x10;
            if ((*(unsigned int *)(effect + 0x5C)) & 0x20) reaction_flags |= 0x20;
            if ((*(unsigned int *)(effect + 0x5C)) & 0x40) reaction_flags |= 0x40;
            {
                node = (*(unsigned char * *)(effect + 0x28));
                if (node) {
                    node[0x796] = 1;
                    node[0x15B] = 1;
                }
            }
        }
        effect = part->defend[0];
        (*(unsigned char * *)(actor + 0xFB0)) = 0;
        if ((*(unsigned int *)(effect + 0x38)) & 0xC00000) {
            node = (*(unsigned char * *)(effect + 0x28));
            if (node) (*(unsigned char * *)(actor + 0xFB0)) = node;
        }
        fn_800FE8EC(effect,(float *)(actor+0x820));
        if (((*(unsigned int *)(lbl_803381B0 + 0xAA4)) & 0x40000000) && !(reaction_flags & 4)) {
            effect = part->defend[0];
            if (actor[0x95] != 2) {
                if ((*(unsigned int *)(effect + 0x38)) & 0x8000000) fn_800FE8D8(actor,1,21,0,1);
                else fn_800FE8C0(actor,1,21);
            } else fn_800FE8C0(actor,1,27);
            fn_800FA450(actor,2);
            (*(unsigned char * *)(actor + 0xFB0)) = 0;
            for (i = 0; i < part->count2; i++) {
                effect = part->defend[i];
                {
                    node = (*(unsigned char * *)(effect + 0x28));
                    if (node) {
                        node[0x797] = 1;
                        node[0x15B] = 0;
                    }
                }
            }
            return;
        }
        effect = part->defend[0];
        if ((*(unsigned int *)(effect + 0x38)) & 0x1000000) return;
        if ((*(unsigned int *)(effect + 0x38)) & 0x2000000) fn_8018D940(actor,0,0);
        else if ((*(unsigned int *)(effect + 0x5C)) & 0x80) fn_8018D940(actor,0,1);
        else (*(unsigned int *)(actor + 0x7A8)) &= ~0x200;
        if ((*(unsigned int *)(effect + 0x38)) & 0x200000) fn_80129D10(0,0x50);
        else if ((*(int *)(effect + 0x38)) < 0) fn_80129D10(0,0x6E);
        else if ((*(unsigned int *)(effect + 0x38)) & 0x800) fn_80129D10(0,0x36);
        else fn_80129D10(0,0x35);
        actor[0x28F9] = 0;
        if (!((*(unsigned int *)(effect + 0x38)) & 0x400000)) fn_800F9DD4(*(signed char *)(effect+0x3F)*10);
        (*(unsigned short *)(lbl_803381B0 + 0x52430)) = 8;
        actor[0x830] = 0x80;
        actor[0x15B] = 2;
        {
            unsigned char *nodepart = (*(unsigned char * *)(effect + 0x28))+0x5E8;
            if ((*(unsigned int *)(effect + 0x38)) & 0x800000) fn_800FE8C0(actor,2,5);
            else if (((*(unsigned int *)(effect + 0x38)) & 0x400000) && !(*(short *)(nodepart + 0x102))) fn_800FE8C0(actor,2,3);
            else if (reaction_flags & 0x40) fn_800FE8C0(actor,2,2);
            else if (reaction_flags & 0x30) {
                if (((*(unsigned int *)(actor + 0x90))&0xFFFF0000) == 0x02060000) fn_800FE8C0(actor,2,7);
                else fn_800FE8C0(actor,2,6);
            } else if ((*(unsigned int *)(effect + 0x38)) & 0x800) fn_800FE8C0(actor,2,2);
            else if ((*(unsigned int *)(effect + 0x5C)) & 0x100) {
                if (actor[0x7E7]) fn_800FE8C0(actor,2,1);
                else fn_800FE8C0(actor,2,0);
            } else fn_800FE8C0(actor,2,2);
        }
        if ((*(unsigned int *)(effect + 0x38)) & 0x4000) {
            (*(unsigned short *)(lbl_803381B0 + 0x52430)) = 0;
            actor[0x830] = 0;
            actor[0x15B] = 0;
        }
        effect = part->attack[0];
        if (effect[0x3E] == 6) i = 19;
        else if (effect[0x3E] == 7) i = 16;
        else if (effect[0x3E] == 4) i = 4;
        else i = 1;
        if (lbl_803381B0[0x5244E] > 1) effect = fn_800C503C(0x106,1,(*(unsigned char * *)(actor + 0x84)),i);
        else effect = fn_800C503C(0x101,1,(*(unsigned char * *)(actor + 0x84)),i);
        if (effect) {
            (*(unsigned int *)(effect + 0xD0)) |= 8;
            (*(unsigned int *)(effect + 0x10C)) = 0x1040100;
            (*(float *)(effect + 0x9C)) = lbl_80202EC8[0];
            if ((*(float *)(actor + 0x2EC)) == lbl_80202ECC[0]) (*(unsigned int *)(effect + 0xD0)) |= 4;
        }
        if (actor[0x95] == 2) fn_800FE8C0(actor,2,4);
        if ((*(short *)(lbl_803381B0 + 0xE4)) <= 0) fn_800FE8C0(actor,3,0);
    }
}

void fn_800FBCA4(void *actor)
{
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    typedef struct Effect {
        unsigned char pad0[0x40];
        float x, y, z;
        unsigned char pad4C[0x4C];
        float value98;
    } Effect;
    typedef struct ActorSlots { unsigned char pad[0x834]; Effect *slots[20]; } ActorSlots;
    ActorSlots *entity = actor;
    unsigned char *bytes = actor;
    unsigned int i;
    Effect *effect;
    for (i = 0; i < 20; ++i) {
        if (entity->slots[i] != 0)
            fn_8019CAC0(entity->slots[i]);
        effect = fn_800C503C(0x11C, 4, *(void **)(bytes + 0x84), i);
        entity->slots[i] = effect;
        if (effect != 0) {
            if (i == 4) {
                effect->x = 0.0f;
                effect->y = 20.0f;
                effect->z = 0.0f;
                effect->value98 = 2.5f;
            } else if (i == 1) {
                effect->value98 = 2.4f;
            } else {
                effect->value98 = 1.3f;
            }
        }
    }
}

void fn_800FBD98(void *actor)
{
    extern void fn_8019CAC0(void *);
    extern void *fn_800C503C(int, int, void *, int);
    typedef struct Effect {
        unsigned char pad[0x98];
        float value98;
        float value9C;
        unsigned char padA0[0x14];
        float valueB4;
        unsigned char padB8[0xC];
        float valueC4;
    } Effect;
    typedef struct ActorSlots { unsigned char pad[0x834]; void *slots[20]; } ActorSlots;
    ActorSlots *entity = actor;
    unsigned char *bytes = actor;
    unsigned int i;
    Effect *effect;
    for (i = 0; i < 20; ++i) {
        if (entity->slots[i] != 0) {
            fn_8019CAC0(entity->slots[i]);
            entity->slots[i] = 0;
        }
    }
    effect = fn_800C503C(0x11C, 4, *(void **)(bytes + 0x84), 1);
    if (effect != 0) {
        effect->valueB4 = 255.0f;
        effect->valueC4 = 0.92f;
        effect->value98 = 15.0f;
        effect->value9C -= 0.28f;
    }
}

void fn_800FBE44(void)
{
    typedef struct SearchEntry {
        unsigned char pad[0x8C];
        unsigned int flags;
        unsigned char rest[0x11E0];
    } SearchEntry;
    unsigned int i;
    for (i = 0; i < 56; i++) {
        lbl_803381B0[0x52451]++;
        if (lbl_803381B0[0x52451] > 55)
            lbl_803381B0[0x52451] = 0;
        {
            unsigned int index = lbl_803381B0[0x52451];
            SearchEntry *entry = *(SearchEntry **)(lbl_803381B0 + 4) + index;
            if ((entry->flags & 3) == 3)
                return;
        }
    }
}

void fn_800FBEAC(void *actor)
{
    extern void fn_800FBE44(void);
    extern int fn_8019D630(void);
    extern float fn_8019D704(void);
    extern int fn_80129D10(int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void fn_800FA948(void *);
    extern void fn_800F9C20(void *, int);
    extern void fn_800F97A4(void *);
    extern int fn_801208B0(int);
    extern void fn_800FBD98(void *);
    extern void fn_800F9DD4(int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FB054(void *);
    extern signed char lbl_80202EF4[][2];
    extern unsigned int lbl_8026E958[];
    typedef struct {
        unsigned char pad0[0x84];
        void *owner;
        unsigned char pad88[4];
        unsigned int flags;
        union { unsigned int word; unsigned char bytes[4]; } state;
        unsigned char pad94;
        unsigned char mode;
        unsigned char pad96[0x6A];
        float speed;
        unsigned char pad104[0x173];
        unsigned char alpha;
        unsigned char pad278[0x530];
        unsigned int status;
        unsigned char pad7AC[0x50];
        int sound_handle;
        unsigned char pad800[0x8E4];
        unsigned char active;
        unsigned char pad10E5[0x1B];
        float factor;
        unsigned char pad1104[8];
        int time;
        unsigned char pad1110[0xA];
        short countdown;
        union { short value; unsigned char bytes[2]; } pulse;
        unsigned char pad111E[6];
        float duration;
        unsigned short ticks;
        unsigned char pad112A[0x1772];
        short damage;
        short damage_time;
        float stun_factor;
        short stun_time;
        unsigned char stun_level;
        unsigned char presses;
        unsigned char pad28A8[0x3E];
        unsigned short flags28E6;
        unsigned char pad28E8[0x14];
        signed char shake0[2];
        signed char shake_timer0;
        unsigned char pad28FF;
        signed char shake1[2];
        signed char shake_timer1;
    } Player;
    typedef struct {
        unsigned char pad0[0x88];
        float angle;
        unsigned char pad8C[0xC];
        float size;
        float rate;
        unsigned char padA0[0x24];
        float fade;
        unsigned char padC8[8];
        unsigned int flags;
        short timer;
        unsigned char padD6[0x35];
        unsigned char state;
    } Effect;
    Player *p = actor;
    Effect *e;
    float dt = *(float *)(lbl_803381B0 + 0x52484);

    fn_800FBE44();
    p->flags28E6 &= 3;
    if (p->active) {
        lbl_803381B0[0xEC] = 255;
        lbl_803381B0[0xED] = 255;
    } else {
        lbl_803381B0[0xEC] = 3;
        lbl_803381B0[0xED] = 3;
    }
    if (p->status & 0x10000000) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)) {
            p->alpha = p->pulse.bytes[1] + 50;
            p->pulse.value += 8;
            if (p->pulse.value > 190) p->pulse.value = 0;
            if (p->countdown > 0 && --p->countdown <= 0) goto clear_status;
        } else {
clear_status:
            p->countdown = 0;
            p->flags |= 0x700;
            p->flags &= ~16;
            p->status &= ~16;
            p->status &= ~0x10000000;
            p->alpha = 255;
        }
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x02000000) {
        p->status |= 2;
        p->factor = 0.7f;
    } else {
        p->status &= ~2;
        p->factor = 1.0f;
    }
    if (p->shake_timer1 >= 0) {
        if (p->shake_timer1 > 99) {
            p->shake1[0] = (fn_8019D630() & 3) - 3;
            p->shake1[1] = (fn_8019D630() & 3) - 3;
            p->shake_timer1 = 0;
        } else {
            int x = lbl_80202EF4[p->shake_timer1][0];
            int y = lbl_80202EF4[p->shake_timer1][1];
            p->shake1[0] = x;
            p->shake1[1] = y;
            p->shake_timer1--;
        }
    }
    if (p->shake_timer0 >= 0) {
        if (p->shake_timer0 > 99) {
            p->shake0[0] = (fn_8019D630() & 3) - 3;
            p->shake0[1] = (fn_8019D630() & 3) - 3;
            p->shake_timer0 = 0;
        } else {
            int x = lbl_80202EF4[p->shake_timer0][0];
            int y = lbl_80202EF4[p->shake_timer0][1];
            p->shake0[0] = x;
            p->shake0[1] = y;
            p->shake_timer0--;
        }
    }
    if (p->duration > 0.0f) {
        p->duration -= dt;
        p->ticks += (int)(dt * 10.0f);
        if (p->duration <= 0.0f) {
            *(unsigned int *)(lbl_803381B0 + 0xF4) &= ~0x80000000;
            p->duration = 0.0f;
            fn_80129D10(0, 124);
            e = fn_800C503C(0x1E4, 1, p->owner, 7);
            if (e) {
                e->flags |= 0x2000;
                e->size = 0.1f;
                e->state = 4;
                e->fade = 0.9f;
                e->angle = 263.671875f;
                e->timer = -1;
                e->rate += 0.3f;
            }
        } else {
            if (p->duration <= 60.0f || p->duration <= 120.0f) {
                if ((short)p->ticks > 299) goto emit;
            } else if (p->duration <= 180.0f) {
                if ((short)p->ticks > 199) goto emit;
            } else if (p->duration <= 240.0f) {
                if ((short)p->ticks > 199) goto emit;
            } else if (p->duration <= 300.0f) {
                if ((short)p->ticks > 199) goto emit;
            } else if ((short)p->ticks > 99) {
emit:
                p->ticks = 0;
                e = fn_800C503C(0x1E4, 1, p->owner, 7);
                if (e) {
                    e->flags |= 0x2000;
                    e->size = fn_8019D704() * 0.08f + 0.1f;
                    e->state = 4;
                    e->fade = 0.9f;
                    e->angle = 43.9453125f;
                    e->timer = -1;
                    e->rate += 0.08f;
                    fn_80129D10(0, 123);
                }
            }
        }
    }
    if (p->mode != 3) {
        fn_800FA948(p);
        fn_800F9C20(p, 0);
        fn_800F97A4(p);
    }
    p->speed = *(float *)(lbl_803381B0 + 0x52478);
    if (p->time > 0) {
        p->time -= (unsigned int)(dt * 10.0f);
        if (p->time <= 0 || !p->active) {
            p->time = 0;
            fn_80129D10(0, 72);
            fn_801208B0(p->sound_handle);
            p->sound_handle = 0;
            fn_800FBD98(p);
        }
    }
    if (p->damage > 2399) {
        p->damage = 0;
        p->damage_time = 0;
        goto expired;
    } else {
        /* Keep the scale and product in the original conversion registers. */
        register float scale asm("fr12") = 10.0f;
        register float step asm("fr0") = dt * scale;
        p->damage_time -= (int)step;
        if (p->damage_time <= 0) {
            p->damage = 0;
            p->damage_time = 0;
        }
    }
    if (p->stun_time > 0) {
        p->stun_factor = 1.0f - p->stun_level * 0.4f;
        if (p->stun_factor < 0.0f) p->stun_factor = 0.0f;
        if (lbl_8026E958[0] & 0x0F0F000F) p->presses++;
        if (p->presses < 12 && p->stun_level != 0) {
            if (--p->stun_time <= 0) {
                p->stun_factor = 1.0f;
                p->presses = p->stun_level = p->stun_time = 0;
expired:
                fn_80129D10(0, 110);
                fn_800F9DD4(100);
                fn_800FE8C0(p, 2, 2);
                if ((p->state.word & 0xFFFF0000) == 0x02020000 && *(short *)(lbl_803381B0 + 0xE4) <= 0)
                    fn_800FE8C0(p, 3, 0);
                return;
            }
        } else {
            p->stun_factor = 1.0f;
            p->presses = p->stun_level = p->stun_time = 0;
        }
    } else p->stun_factor = 1.0f;
    if (p->state.bytes[0]) fn_800FB054(p);
}

void fn_800FC564(int amount)
{
    extern unsigned char lbl_802C6280[];
    typedef struct { unsigned char pad[0x112A]; short value; } Player;
    Player *player = (Player *)lbl_802C6280;
    unsigned char *context;
    int deficit = 0;

    if (lbl_803381B0[0xF1] == 0)
        amount /= 2;
    if (amount < 0)
        amount = 0;
    player->value -= amount;
    if (player->value < 0) {
        deficit = player->value;
        player->value = 0;
    }
    context = lbl_803381B0;
    *(short *)(context + 0xE0) += deficit;
    if (*(short *)(context + 0xE0) < 0)
        *(short *)(context + 0xE0) = 0;
}

void fn_800FC5E0(int mode)
{
    extern unsigned char lbl_802C6280[];
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char pad[0x40]; Vector position; } Entry;
    typedef struct {
        unsigned char pad[0xFB8];
        Entry *entries[6];
        unsigned char padFD0[0x18DE];
        unsigned char state;
    } Player;
    Player *player = (Player *)lbl_802C6280;
    Entry **entries = player->entries;
    Vector position;
    int i;
    position.x = 0.0f;
    position.y = -20.0f;
    position.z = 0.0f;
    for (i = 0; i < 3; i++) {
        if (entries[i] != 0) {
            entries[i]->position = position;
            position.x += 256.0f;
        }
    }
    position.x = 0.0f;
    position.y = 468.0f;
    for (i = 3; i < 6; i++) {
        if (entries[i] != 0) {
            entries[i]->position = position;
            position.x += 256.0f;
        }
    }
    if (mode != 0)
        player->state = 1;
    else
        player->state = 2;
}

void fn_800FC6E8(void *data)
{
    extern int fn_80129D10(int, int);
    extern void fn_800FC564(int);
    extern void fn_800FC5E0(int);
    extern void fn_800FA434(void);
    extern void fn_800FA4D4(void *, int);
    extern float fn_800E9F74(float, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern int fn_80192A6C(void);
    extern int fn_8019D630(void);
    extern unsigned int lbl_8026E940[];
    extern unsigned char lbl_802230B8[];
    typedef struct { unsigned char axes[20]; unsigned int held, pressed; } Input;
    unsigned char *actor = data;
    unsigned char old = lbl_803381B0[0x5244E];
    unsigned char *slow_start, *slow_clear, *slow_reset, *fast_start, *fast_reset, *zoom_start;
    float fraction;
    float value0, value1, value2;
    unsigned char *zoom_state, *zoom_commit;
    unsigned int zero;
    unsigned int random;
    typedef struct { unsigned char pad[0x16]; unsigned char rows[4][0x38]; } Table16;
    typedef struct { unsigned char rows[4][0x38]; } Table00;
    if (!actor[0x90]) return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA80) & 0x100) return;
    switch (actor[0x28AE]) {
    case 1:
        (*(short *)(actor + 0x28AC)) += 4;
        if (*(short *)(actor + 0x28AC) > 40) {
            actor[0x28AE] = 0;
            (*(short *)(actor + 0x28AC)) = 40;
        }
        break;
    case 2:
        (*(short *)(actor + 0x28AC)) -= 4;
        if (*(short *)(actor + 0x28AC) < 0) {
            (*(short *)(actor + 0x28AC)) = 0;
            actor[0x28AE] = 0;
        }
        break;
    case 0:
    default: break;
    }
    {
        unsigned char *context = lbl_803381B0;
        if (*(unsigned int *)(context + 0xAA4) & 0x00200000) return;
        (*(unsigned int *)(context + 0xAA4)) &= ~0x30000000;
        if (!(*(unsigned int *)(context + 0xA70) & 0x08000000) && (int)(*(unsigned int *)(context + 0xF4)) >= 0 &&
            (*(unsigned int *)(context + 0xAA4) & 0x40000000) && !(*(unsigned int *)(context + 0x574) & 0x20000000) && (*(unsigned short *)(actor + 0x1110))) {
            fn_800FC564(2);
            (*(short *)(actor + 0x1110)) = 0;
        }
    }
    if ((lbl_803381B0[0x160] != 8 || actor[0x95] == 2 || actor[0x10E4]) &&
        (*(short *)(lbl_803381B0 + 0xE0) > 0 || (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x01150000 ||
        (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011B0000 || (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011E0000) &&
        (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x02050000) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) && (*(unsigned int *)(lbl_803381B0 + 0xF4) & 2) && actor[0x10E4]) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x00040000)) goto slow_off;
            if (((Input *)lbl_8026E940)->axes[4] > 80 || (((Input *)lbl_8026E940)->held & 0x40)) {
                if (actor[0x28AE] == 0) {
                    if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000)) (*(short *)(lbl_803381B0 + 0x52458)) = 180;
                    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
                        (*(float *)(actor + 0x28A8)) = -4.0f;
                        fn_80129D10(0, 0x86);
                        fn_80129D10(0, 0x87);
                        fn_80129D10(0, 0x8A);
                        fn_80129D10(0, 0x8B);
                        slow_start = lbl_803381B0;
                        (*(unsigned int *)(slow_start + 0xAA4)) |= 0x60000000;
                        (*(unsigned int *)(slow_start + 0xA98)) |= 0x00400000;
                        if (slow_start[0x52453]) (*(float *)(slow_start + 0x52478)) = 0.25f;
                        else (*(float *)(slow_start + 0x52478)) = 0.5f;
                        fn_800FC5E0(1);
                        if (lbl_803381B0[0x5244E] <= 1) lbl_803381B0[0x5244E] = 1;
                        lbl_803381B0[0x5244D] = 10;
                        lbl_803381B0[0x5244C] = old;
                        fn_800FA434();
                    }
                    lbl_803381B0[0xDFFC] = 2;
                }
                goto slow_done;
            }
            if (actor[0x28AE]) goto slow_done;
            goto slow_off;
        }
        goto slow_done;
    }
slow_off:
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
        fn_80129D10(0, 0x88);
        fn_80129D10(0, 0x89);
        fn_80129D10(0, 0xB1);
        fn_80129D10(0, 0xBA);
        fn_80129D10(0, 0xBB);
        slow_clear = lbl_803381B0;
        (*(unsigned int *)(slow_clear + 0xA80)) &= ~0x2000;
        if (slow_clear[0x5244E] <= 1) slow_clear[0x5244E] = 0;
        lbl_803381B0[0x5244D] = 10;
        lbl_803381B0[0x5244C] = old;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) && !lbl_803381B0[0x5244E]) fn_800FC5E0(0);
        slow_reset = lbl_803381B0;
        (*(float *)(slow_reset + 0x52478)) = 1.0f;
        (*(unsigned int *)(slow_reset + 0xAA4)) |= 0x10000000;
        (*(unsigned int *)(slow_reset + 0xA98)) &= ~0x00400000;
        (*(short *)(actor + 0x28F6)) = 1;
        (*(short *)(slow_reset + 0x52458)) = 0;
        if (actor[0x28FF] > 1) fn_800FA4D4(actor, 0);
        else fn_800FA434();
    }
    (*(unsigned int *)(lbl_803381B0 + 0xAA4)) &= ~0x40000000;
slow_done:
    {
        unsigned char *context = lbl_803381B0;
        /* Keep the normalization temporaries in the original volatile FPRs. */
        register float current asm("fr0") = (*(float *)(context + 0x5247C));
        register float previous asm("fr13");
        if (current > 1000.0f && (previous = (*(float *)(context + 0x52480))) > 1000.0f) {
            previous -= 1000.0f;
            current -= 1000.0f;
            (*(float *)(context + 0x52480)) = previous;
            (*(float *)(context + 0x5247C)) = current;
        }
    }
    {
        unsigned char *context = lbl_803381B0;
        (*(float *)(context + 0x52480)) = (*(float *)(context + 0x5247C));
        value0 = fn_800E9F74(*(float *)(context + 0x52480), 3);
    }
    {
        unsigned char *context = lbl_803381B0;
        (*(float *)(context + 0x52480)) = value0;
        (*(float *)(context + 0x5247C)) += (*(float *)(context + 0x52478));
        value1 = fn_800E9F74(*(float *)(context + 0x5247C), 3);
    }
    {
        unsigned char *context = lbl_803381B0;
        (*(float *)(context + 0x5247C)) = value1;
        fraction = fn_800E9F74(*(float *)(context + 0x5247C) - (unsigned int)(*(float *)(context + 0x5247C)), 3);
    }
    if (fraction > 0.0f && (*(float *)(lbl_803381B0 + 0x52478)) >= 1.0f) {
        {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x52484)) = 1.0f - fraction;
            value2 = fn_800E9F74(*(float *)(context + 0x52484), 3);
        }
        {
            unsigned char *context = lbl_803381B0;
            (*(float *)(context + 0x52484)) = value2;
            (*(float *)(lbl_803381B0 + 0x5247C)) = fn_800E9F74(*(float *)(context + 0x52480) + (*(float *)(context + 0x52484)), 3);
        }
    } else {
        unsigned char *context = lbl_803381B0;
        (*(float *)(context + 0x52484)) = (*(float *)(context + 0x5247C)) - (*(float *)(context + 0x52480));
        (*(float *)(lbl_803381B0 + 0x52484)) = fn_800E9F74(*(float *)(context + 0x52484), 3);
    }
    {
        unsigned char *context = lbl_803381B0;
        (*(unsigned int *)(context + 0xAA4)) &= ~0x06000000;
        if (!(*(unsigned int *)(context + 0xA70) & 0x08000000) && (int)(*(unsigned int *)(context + 0xF4)) >= 0 &&
            (*(unsigned int *)(context + 0xAA4) & 0x08000000) && !(*(unsigned int *)(context + 0x574) & 0x20000000) && (*(unsigned short *)(actor + 0x1110))) {
            if (context[0x160] == 8 && actor[0x95] != 2) fn_800FC564(2);
            else fn_800FC564(5);
            (*(short *)(actor + 0x1110)) = 0;
        }
    }
    if ((lbl_803381B0[0x160] != 8 || actor[0x95] == 2 || actor[0x10E4]) && (*(short *)(lbl_803381B0 + 0xE0)) > 0 &&
        (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x02050000) {
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) && (*(unsigned int *)(lbl_803381B0 + 0xF4) & 1) && actor[0x10E4]) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x00080000)) goto fast_off;
            if (((Input *)lbl_8026E940)->axes[5] > 80 || (((Input *)lbl_8026E940)->held & 0x20)) {
                if (actor[0x28AE] == 0) {
                    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000)) {
                        (*(float *)(actor + 0x28A8)) = 4.0f;
                        fn_80129D10(0, 0x8C);
                        fn_80129D10(0, 0x8D);
                        fn_80129D10(0, 0x8F);
                        fn_80129D10(0, 0x90);
                        fast_start = lbl_803381B0;
                        (*(float *)(fast_start + 0x52478)) = 1.0f;
                        (*(unsigned int *)(fast_start + 0xAA4)) |= 0x0C000000;
                        (*(unsigned int *)(fast_start + 0xA98)) |= 0x00800000;
                        fn_800FC5E0(1);
                    }
                    lbl_803381B0[0xDFF6] = 2;
                }
                goto fast_done;
            }
            if (actor[0x28AE]) goto fast_done;
            goto fast_off;
        }
        goto fast_done;
    }
fast_off:
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) {
        fn_80129D10(0, 0x8E);
        fn_80129D10(0, 0x8F);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) && !lbl_803381B0[0x5244E]) fn_800FC5E0(0);
        fast_reset = lbl_803381B0;
        (*(float *)(fast_reset + 0x52478)) = 1.0f;
        (*(unsigned int *)(fast_reset + 0xAA4)) |= 0x02000000;
        (*(unsigned int *)(fast_reset + 0xA98)) &= ~0x00800000;
    }
    (*(unsigned int *)(lbl_803381B0 + 0xAA4)) &= ~0x08000000;
fast_done:
    {
        unsigned char *context = lbl_803381B0;
        (*(unsigned int *)(context + 0xAA4)) &= ~0x00C00000;
        if (!(*(unsigned int *)(context + 0xA70) & 0x08000000) && (int)(*(unsigned int *)(context + 0xF4)) >= 0 &&
            (*(unsigned int *)(context + 0xAA4) & 0x01000000) && !(*(unsigned int *)(context + 0x574) & 0x20000000) && (*(unsigned short *)(actor + 0x1110))) {
            fn_800FC564(2);
            (*(short *)(actor + 0x1110)) = 0;
        }
    }
    {
        unsigned char *context = lbl_803381B0;
        if (context[0x160] == 8 && actor[0x95] != 2 && (zero = actor[0x10E4]) == 0) {
            zoom_state = context + 0x50000;
            if (zoom_state[0x244E] > 1 && (*(unsigned int *)(context + 0xAA4) & 0x01000000)) goto zoom_zero;
        }
    }
    {
        unsigned char *context = lbl_803381B0;
        if (*(short *)(context + 0xE0) <= 0) {
            (*(short *)(context + 0xE0)) = 0;
            if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x01150000 && (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) != 0x011B0000) {
                if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011E0000) goto zoom_done;
                if (context[0x5244E] <= 1) goto zoom_done;
                context[0x5244E] = 0;
                goto zoom_changed;
            }
        } else if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x02050000) {
            if (context[0x5244E] <= 1) goto zoom_done;
            context[0x5244E] = 0;
            goto zoom_changed;
        }
    }
    if (actor[0x10E4] && (*(unsigned int *)(lbl_803381B0 + 0xF4) & 4)) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && !(*(unsigned int *)(lbl_803381B0 + 0xA8C) & 0x00020000)) goto zoom_done;
        if (((((Input *)lbl_8026E940)->held & 0x00800000) || (((Input *)lbl_8026E940)->pressed & 0x200)) && lbl_803381B0[0x5244E] < lbl_803381B0[0xE8]) {
            if (!(*(unsigned int *)(actor + 0x94) & 0xFFFF0000)) {
                unsigned char *child = fn_800F47C8(-1, 7, 1, 0, 0.0f, 255, 0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
                if (child) fn_800EA618(child + 0x250, actor, 4);
            }
            fn_80129D10(0, 0x82);
            fn_80129D10(0, 0x83);
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table00 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            random = (unsigned char)((unsigned int)fn_8019D630() % 10);
            zoom_start = lbl_803381B0;
            (*(unsigned int *)(zoom_start + 0x524B0)) |= 2;
            (*(unsigned int *)(zoom_start + 0x524AC)) = random + 5;
            zoom_start[0x5244E] = zoom_start[0xE8];
            zoom_commit = lbl_803381B0;
            (*(short *)(zoom_commit + 0x52456)) = 0;
            (*(unsigned int *)(zoom_commit + 0xAA4)) |= 0x00800000;
            goto zoom_changed;
        }
        if (((((Input *)lbl_8026E940)->held & 0x00400000) || (((Input *)lbl_8026E940)->pressed & 0x200)) && lbl_803381B0[0x5244E] > 1) {
            fn_80129D10(0, 0x84);
            fn_80129D10(0, 0x85);
            (*(unsigned int *)(lbl_803381B0 + 0xAA4)) |= 0x00400000;
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            {
                unsigned char *context = lbl_803381B0;
                (*(unsigned int *)(context + 0x524AC)) = 0;
                if (*(unsigned int *)(context + 0xAA4) & 0x40000000) context[0x5244E] = 1;
                else context[0x5244E] = 0;
            }
            goto zoom_changed;
        }
    } else if (lbl_803381B0[0x5244E] > 1) {
        fn_80129D10(0, 0x84);
        fn_80129D10(0, 0x85);
        {
            unsigned char *context = lbl_803381B0;
            zero = 0;
            (*(unsigned int *)(context + 0xAA4)) |= 0x00400000;
            zoom_state = context + 0x50000;
        }
zoom_zero:
        zoom_state[0x244E] = zero;
        goto zoom_changed;
    }
    goto zoom_done;
zoom_changed:
    lbl_803381B0[0x5244D] = 10;
    lbl_803381B0[0x5244C] = old;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x48000000)) {
        if (lbl_803381B0[0x5244E] == 0) fn_800FC5E0(0);
        else fn_800FC5E0(1);
    }
zoom_done:
    {
        unsigned char *context = lbl_803381B0;
        (*(unsigned int *)(context + 0xA78)) &= ~0x20000000;
        if (context[0x5244D]) {
            (*(unsigned int *)(context + 0xA78)) |= 0x20000000;
            context[0x5244D]--;
            if (!lbl_803381B0[0x5244D]) {
                if (lbl_803381B0[0x5244E] > 1) goto zoom_active;
                (*(unsigned int *)(lbl_803381B0 + 0xA98)) &= ~0x01000000;
            }
        }
    }
    if (lbl_803381B0[0x5244E] > 1) {
zoom_active:
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000)) (*(float *)(actor + 0x28A8)) = -4.0f;
        {
            unsigned char *context = lbl_803381B0;
            (*(unsigned int *)(context + 0xA98)) |= 0x01000000;
            context[0xDFF0] = 1;
        }
        (*(unsigned int *)(lbl_803381B0 + 0xAA4)) |= 0x01000000;
    } else (*(unsigned int *)(lbl_803381B0 + 0xAA4)) &= ~0x01000000;
    if (*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) return;
    if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011E0000) return;
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x49000000) {
        unsigned char *context = lbl_803381B0;
        (*(unsigned short *)(actor + 0x1110))++;
        (*(short *)(context + 0x5246A)) = 0;
    } else {
        lbl_803381B0[0xDFF0] = 0;
        lbl_803381B0[0xDFF6] = 0;
        lbl_803381B0[0xDFFC] = 0;
        (*(short *)(actor + 0x1110)) = 0;
        if (!actor[0x10E4]) {
            unsigned char *context = lbl_803381B0;
            (*(short *)(context + 0x5246A))++;
            if (*(short *)(context + 0x5246A) > 1) return;
            if (*(short *)(context + 0xE0) < (*(short *)(context + 0xE2))) {
                if (*(unsigned int *)(context + 0xF4) & 0x1000) (*(short *)(context + 0xE0)) += 2;
                {
                    unsigned char *recovery = lbl_803381B0;
                    (*(short *)(recovery + 0xE0)) += 2;
                    if (*(short *)(recovery + 0xE0) > (*(short *)(recovery + 0xE2))) {
                        (*(short *)(actor + 0x112A)) += (*(short *)(recovery + 0xE0)) - (*(unsigned short *)(recovery + 0xE2));
                        (*(short *)(recovery + 0xE0)) = (*(short *)(recovery + 0xE2));
                    }
                }
                if (*(short *)(lbl_803381B0 + 0xE0) + (*(short *)(actor + 0x112A)) >= 1500) (*(short *)(actor + 0x112A)) = 1500 - (*(short *)(lbl_803381B0 + 0xE0));
                if (*(short *)(actor + 0x112A) < 0) (*(short *)(actor + 0x112A)) = 0;
            }
            (*(short *)(lbl_803381B0 + 0x5246A)) = 0;
        } else if (*(short *)(lbl_803381B0 + 0xE0) > 0) {
            if (lbl_803381B0[0x160] == 8 && actor[0x95] != 2) {
                if ((int)(*(unsigned int *)(lbl_803381B0 + 0xF4)) >= 0 && !(*(unsigned int *)(lbl_803381B0 + 0x574) & 0x20000000)) fn_800FC564(2);
            } else if (*(short *)(lbl_803381B0 + 0xE0) < (*(short *)(lbl_803381B0 + 0xE2))) {
                if (*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x1000) (*(short *)(lbl_803381B0 + 0xE0)) += 2;
                {
                    unsigned char *recovery = lbl_803381B0;
                    (*(short *)(recovery + 0xE0)) += 2;
                    if (*(short *)(recovery + 0xE0) > (*(short *)(recovery + 0xE2))) {
                        (*(short *)(actor + 0x112A)) += (*(short *)(recovery + 0xE0)) - (*(unsigned short *)(recovery + 0xE2));
                        (*(short *)(recovery + 0xE0)) = (*(short *)(recovery + 0xE2));
                    }
                }
                if (*(short *)(lbl_803381B0 + 0xE0) + (*(short *)(actor + 0x112A)) >= 1500) (*(short *)(actor + 0x112A)) = 1500 - (*(short *)(lbl_803381B0 + 0xE0));
                if (*(short *)(actor + 0x112A) < 0) (*(short *)(actor + 0x112A)) = 0;
            }
        }
    }
}

void fn_800FD5D8(void *actor)
{
    typedef struct AnimSnapshot {
        unsigned int words[16];
    } AnimSnapshot;
    typedef struct HistoryRecord {
        AnimSnapshot anim;
        float x, y, z;
        unsigned int unknown4C;
        float facing;
        unsigned char tail[0x10];
    } HistoryRecord;
    typedef struct PlayerHistory {
        unsigned char pad0[0x60];
        float x, y, z;
        unsigned int unknown6C;
        float facing;
        unsigned char pad74[0xCC - 0x74];
        AnimSnapshot anim;
        unsigned char pad10C[0x112C - 0x10C];
        HistoryRecord history[60];
    } PlayerHistory;
    PlayerHistory *player = actor;
    int i;

    player->history[0].anim = player->anim;
    player->history[0].x = player->x;
    player->history[0].y = player->y;
    player->history[0].z = player->z;
    player->history[0].facing = player->facing;
    for (i = 1; i < 60; i++)
        i[player->history] = player->history[0];
}

void fn_800FD6DC(unsigned char *actor)
{
    typedef struct { unsigned int data[1500]; } History;
    typedef struct { unsigned int data[1475]; } Shift;
    typedef struct { unsigned int data[16]; } Matrix;
    unsigned char *bytes = actor;
    *(History *)0x805C8000 = *(History *)(bytes + 0x112C);
    *(Shift *)(bytes + 0x1190) = *(Shift *)0x805C8000;
    *(Matrix *)(bytes + 0x112C) = *(Matrix *)(bytes + 0xCC);
    *(float *)(bytes + 0x116C) = *(float *)(bytes + 0x60);
    *(float *)(bytes + 0x1170) = *(float *)(bytes + 0x64);
    *(float *)(bytes + 0x1174) = *(float *)(bytes + 0x68);
    *(float *)(bytes + 0x117C) = *(float *)(bytes + 0x70);
}

extern void fn_8019CAC0(void *);

void fn_800FD838(void *actor)
{
    void **slot = (void **)((unsigned char *)actor + 0x8B4);
    unsigned int i;
    for (i = 0; i < 20; ++i, ++slot) {
        if (*slot != 0) {
            fn_8019CAC0(*slot);
            *slot = 0;
        }
    }
}

void fn_800FD890(void *actor)
{
    typedef struct ActorSlots {
        unsigned char pad[0x834];
        void *first[32];
        void *second[32];
    } ActorSlots;
    ActorSlots *entity = actor;
    unsigned int i;
    for (i = 0; i < 32; ++i) {
        if (entity->first[i] != 0) {
            fn_8019CAC0(entity->first[i]);
            entity->first[i] = 0;
        }
        if (entity->second[i] != 0) {
            fn_8019CAC0(entity->second[i]);
            entity->second[i] = 0;
        }
    }
}

extern unsigned char lbl_802C6280[];

typedef struct PrimitiveVector { float x, y, z; } PrimitiveVector;

struct PrimitiveRecord;

extern struct PrimitiveRecord *fn_80009BF4(struct PrimitiveRecord *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, const PrimitiveVector *, unsigned int, unsigned int, unsigned int, unsigned int, int, int);

void fn_800FD90C(struct PrimitiveRecord *p, int layer, int x, int y,
                 int width, int height, unsigned int color, unsigned int mode)
{
    PrimitiveVector v[4];
    unsigned int colors[4];
    int ox = (signed char)lbl_802C6280[0x2900];
    int oy = (signed char)lbl_802C6280[0x2901];
    v[0].x = x + ox;
    v[0].y = y + oy;
    v[0].z = 0.0f;
    v[1].x = x + ox + width;
    v[1].y = y + oy;
    v[1].z = 0.0f;
    v[2].x = x + ox;
    v[2].y = y + oy + height;
    v[2].z = 0.0f;
    v[3].x = x + width + ox;
    v[3].y = y + height + oy;
    v[3].z = 0.0f;
    switch (mode) {
    case 0:
        colors[0] = 0;
        colors[2] = 0;
        colors[3] = color;
        goto finish_color;
    case 1:
        colors[0] = color;
        colors[1] = color & 0x3F3F3FFF;
        colors[2] = color;
        colors[3] = color & 0x3F3F3FFF;
        break;
    case 2:
        colors[0] = color;
        colors[3] = color;
        colors[2] = color;
finish_color:
        colors[1] = color;
        break;
    }
    fn_80009BF4(p, &v[0], &v[1], &v[2], &v[3], colors[0], colors[1], colors[2], colors[3], layer + 6, 0x10001);
}

void fn_800FDAE8(unsigned char *actor)
{
    extern void fn_800FD90C(struct PrimitiveRecord *, int, int, int,
                          int, int, unsigned int, unsigned int);
    extern void fn_800FE184(void);
    unsigned char *context = lbl_803381B0;
    unsigned char *pulseContext, *stateContext;
    register unsigned int color;
    short width;
    int start;
    if (*(unsigned int *)(context + 0xA70) & 0x08000000) {
        *(unsigned int *)(*(unsigned char **)(context + 0x4E10C) + 0x10) &= ~4;
        *(unsigned int *)(*(unsigned char **)(context + 0x4E110) + 0x10) &= ~4;
        *(unsigned int *)(*(unsigned char **)(context + 0x4E118) + 0x10) &= ~4;
        *(unsigned int *)(*(unsigned char **)(context + 0x4E114) + 0x10) &= ~4;
        *(unsigned int *)(*(unsigned char **)(context + 0x4E11C) + 0x10) &= ~4;
        return;
    }
    if (actor[0x95] == 3) return;
    *(short *)(actor + 0x2938) += 10;

    if (*(short *)(context + 0xE0) + 450 <= *(short *)(actor + 0x2938)) {
        *(short *)(actor + 0x2938) = 0;
        *(short *)(actor + 0x293A) = 0;
    }

    /* Low-meter pulse; each update keeps its original signed-short wrap. */
    if (actor[0x10E4] && *(short *)((pulseContext = lbl_803381B0) + 0xE0) <= 200) {
        if (--*(short *)(actor + 0x1122) > 0) {
            {
                short *channel = (short *)(pulseContext + 0x52464);
                if ((*channel += 16) > 140) *channel = 140;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52466);
                if ((*channel += 16) > 140) *channel = 140;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52468);
                if ((*channel += 16) > 20) *channel = 20;
            }
        } else {
            {
                short *channel = (short *)(pulseContext + 0x52464);
                if ((*channel -= 16) < 32) *channel = 32;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52466);
                if ((*channel -= 16) < 32) *channel = 32;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52468);
                if ((*channel -= 16) < 32) *channel = 32;
            }
            if (*(short *)(actor + 0x1122) < -20) *(short *)(actor + 0x1122) = 20;
        }
        color = (*(short *)(lbl_803381B0 + 0x52464) << 24) | (*(short *)(lbl_803381B0 + 0x52466) << 16) | (*(short *)(lbl_803381B0 + 0x52468) << 8) | 255;
    } else {
        *(short *)(actor + 0x1122) = 20;
        color = 0x202020FF;
    }
    fn_800FD90C(*(struct PrimitiveRecord **)(lbl_803381B0 + 0x4E10C), 9, 94, 48, (short)(*(short *)(lbl_803381B0 + 0xE2) / 5), 32, color, 2);
    if (*(short *)(actor + 0x111E) > 0) {
        if (*(short *)(actor + 0x111E) < 60) color = *(short *)(actor + 0x111E) * 3;
        else color = 255;
        width = *(short *)(actor + 0x293C) / 5;
        start = (short)(*(short *)(actor + 0x293E) / 5);
        fn_800FD90C(*(struct PrimitiveRecord **)(lbl_803381B0 + 0x4E110), 8, start + 94, 48, width - start, 32, 0xA0101000 + color, 2);
        if (--*(short *)(actor + 0x111E) <= 0) *(short *)(actor + 0x111E) = 0;
    } else {
        *(unsigned int *)(*(unsigned char **)(lbl_803381B0 + 0x4E110) + 0x10) &= ~4;
    }

    stateContext = lbl_803381B0;
    if (*(int *)(stateContext + 0xF4) >= 0) {
        color = 0x07F8FAA0;
        fn_800FE184();
        *(short *)(actor + 0x1120) = 60;
    } else {
        if (--*(short *)(actor + 0x1120) > 0) {
            {
                short *channel = (short *)(stateContext + 0x5245E);
                if ((*channel += 16) > 255) *channel = 255;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52460);
                if ((*channel += 16) > 255) *channel = 255;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52462);
                if ((*channel += 16) > 255) *channel = 255;
            }
        } else {
            {
                short *channel = (short *)(stateContext + 0x5245E);
                if ((*channel -= 16) < 250) *channel = 250;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52460);
                if ((*channel -= 16) < 138) *channel = 138;
            }
            {
                short *channel = (short *)(lbl_803381B0 + 0x52462);
                if ((*channel -= 16) < 251) *channel = 251;
            }
            if (*(short *)(actor + 0x1120) < -60) *(short *)(actor + 0x1120) = 60;
        }
        color = (*(short *)(lbl_803381B0 + 0x5245E) << 24) | (*(short *)(lbl_803381B0 + 0x52460) << 16) | (*(short *)(lbl_803381B0 + 0x52462) << 8) | 255;
    }
    if (*(short *)(lbl_803381B0 + 0xE0) < 0) width = 0;
    else if (*(short *)(lbl_803381B0 + 0xE0) > *(short *)(lbl_803381B0 + 0xE2)) width = *(short *)(lbl_803381B0 + 0xE2) / 5;
    else width = *(short *)(lbl_803381B0 + 0xE0) / 5;
    fn_800FD90C(*(struct PrimitiveRecord **)(lbl_803381B0 + 0x4E118), 8, 94, 48, width, 32, color, 2);
    start = (short)(*(short *)(actor + 0x112A) / 5);
    if (*(short *)(actor + 0x112A) > 0) {
        fn_800FD90C(*(struct PrimitiveRecord **)(lbl_803381B0 + 0x4E11C), 8, width + 94, 48, start, 32, 0x62F73FE0, 2);
    } else {
        *(unsigned int *)(*(unsigned char **)(lbl_803381B0 + 0x4E11C) + 0x10) &= ~4;
    }

    /* The final rectangle is the moving, translucent meter overlay. */
    if (*(int *)(lbl_803381B0 + 0xF4) >= 0) color = 0x07F8FAE0;
    else color = (*(short *)(lbl_803381B0 + 0x5245E) << 24) | (*(short *)(lbl_803381B0 + 0x52460) << 16) | (*(short *)(lbl_803381B0 + 0x52462) << 8) | 224;
    if (*(short *)(actor + 0x2938) > *(short *)(lbl_803381B0 + 0xE0)) width = *(short *)(lbl_803381B0 + 0xE0) / 5;
    else width = *(short *)(actor + 0x2938) / 5;
    start = (*(short *)(actor + 0x2938) - 450) / 5;
    if (start < 0) start = 0;
    fn_800FD90C(*(struct PrimitiveRecord **)(lbl_803381B0 + 0x4E114), 8, start + 94, 48, width - start, 32, color, 0);
    *(int *)(*(unsigned char **)(lbl_803381B0 + 0x4E114) + 0x6C) = 1;
}

void fn_800FE184(void)
{
    unsigned char *context = lbl_803381B0;
    *(unsigned short *)(context + 0x5245E) = 7;
    *(unsigned short *)(context + 0x52460) = 248;
    *(unsigned short *)(context + 0x52462) = 250;
}

void fn_800FE1A8(void *actor) {
}

int fn_800FE1AC(void *object, int feedback)
{
    extern unsigned int lbl_8026E958[];
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    unsigned char *actor = object;
    unsigned char *effect;
    unsigned char *child;
    if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011E0000)
        return 0;
    if (lbl_803381B0[0x160] == 8 && actor[0x95] != 2 &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000000) && feedback) {
        if (*(short *)(lbl_803381B0 + 0xE0) > 499) {
            if (!actor[0x10E4]) {
                if (lbl_8026E958[0] & 0x10) goto enter;
                return 0;
            }
        } else if (!actor[0x10E4]) goto automatic;
        if (lbl_8026E958[0] & 0x10) goto leave;
    }
automatic:
    if (*(short *)(lbl_803381B0 + 0xE0) > 499 && !actor[0x10E4]) {
enter:
        actor[0x10E4] = 1;
        if (actor[0x95] != 2 && actor[0x94] != 4) {
            fn_8010F614(actor, 0, 0, 0);
            if (feedback) {
                if (fn_8019D630() & 1) fn_80129D10(0, 0x29);
                else fn_80129D10(0, 0x2A);
                effect = fn_800C503C(0x12F, 1, *(void **)(actor + 0x84), 2);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x98) = 0.2f;
                    effect[0x10B] = 2;
                    *(float *)(effect + 0x238) = 40.0f;
                    *(float *)(effect + 0x88) = 87.890625f;
                    *(float *)(effect + 0x9C) = 0.06f;
                    *(short *)(effect + 0xD4) = -1;
                    *(unsigned int *)(effect + 0x114) |= 2;
                }
                effect = fn_800C503C(0x12F, 1, *(void **)(actor + 0x84), 2);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x98) = 0.2f;
                    effect[0x10B] = 2;
                    *(float *)(effect + 0x238) = 40.0f;
                    *(float *)(effect + 0x88) = -87.890625f;
                    *(float *)(effect + 0x9C) = 0.06f;
                    *(short *)(effect + 0xD4) = -1;
                    *(unsigned int *)(effect + 0x114) |= 2;
                }
                fn_80129D10(0, 0x58);
            }
        } else if (feedback) {
            fn_80129D10(0, 0x58);
            fn_80129D10(1, 0x1C);
        }
        *(unsigned int *)(lbl_803381B0 + 0xA98) &= ~0x18000;
        actor[0x10E9] = 1;
        return 1;
    }
    if (*(short *)(lbl_803381B0 + 0xE0) <= 0 && actor[0x10E4]) {
leave:
        if ((*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x01150000 ||
            (*(unsigned int *)(actor + 0x90) & 0xFFFF0000) == 0x011B0000)
            return 0;
        actor[0x10E4] = 0;
        if ((*(unsigned int *)(actor + 0x94) & 0xFFFF0000) == 0x06000000) {
            child = fn_800F47C8(-1, 7, 0xEA, 3, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (child) {
                fn_800EA618(child + 0x250, actor, 4);
                *(unsigned int *)(child + 0x178) |= 0x80000;
            }
            child = fn_800F47C8(-1, 7, 0xEB, 3, 0.0f, 255,
                0.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (child) {
                fn_800EA618(child + 0x250, actor, 4);
                *(unsigned int *)(child + 0x178) |= 0x80000;
                child[0x277] = 0x80;
                *(unsigned int *)(child + 0x8C) |= 0x10;
            }
        }
        if (actor[0x95] != 2 && actor[0x94] != 4) {
            fn_8010F614(actor, 0, 0, 0);
            if (feedback) {
                if (fn_8019D630() & 1) fn_80129D10(0, 0x2B);
                else fn_80129D10(0, 0x2C);
                effect = fn_800C503C(0x120, 1, *(void **)(actor + 0x84), 2);
                if (effect) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x238) = 40.0f;
                    *(float *)(effect + 0x9C) = 0.3f;
                    *(short *)(effect + 0xD4) = -1;
                }
                fn_80129D10(0, 0x59);
            }
        } else if (feedback) {
            fn_80129D10(0, 0x59);
            fn_80129D10(1, 0x1B);
        }
        if (lbl_803381B0[0x160] != 8)
            *(unsigned int *)(lbl_803381B0 + 0xA98) |= 0x8000;
        actor[0x10E9] = 0;
        return 1;
    }
    return 0;
}

void fn_800FE634(void *actor, int mode) {
    unsigned char *bytes = actor;
    if (mode == 0) {
        *(unsigned short *)(bytes + 0x10D6) = 0;
        bytes[0x295E] = 0;
        *(unsigned short *)(bytes + 0x10DC) = 0;
        bytes[0x10EA] = 0;
    }
    lbl_803381B0[0x1EFB] = 0;
    bytes[0x10E6] = 0;
}

void fn_800FE664(void *actor, unsigned char *row)
{
    extern int fn_80129E1C(void *, int, int);
    unsigned int cue;

    /* Keep the byte comparison conversions distinct from the call arguments.
     * These empty constraints emit no instructions. */
    cue = row[5];
    __asm__("" : "+r" (cue));
    if ((unsigned char)cue != 255)
        fn_80129E1C(actor, cue, 0);
    cue = row[7];
    __asm__("" : "+r" (cue));
    if ((unsigned char)cue != 255)
        fn_80129E1C(actor, cue, 0);
    fn_800E348C(actor, row[2], 0, 16, row[3]);
}

int fn_800FE6DC(void *actor, unsigned char *range, int mode)
{
    unsigned int frame = (unsigned int)*(float *)((unsigned char *)actor + 0xF4);
    if (mode == 0 && range[0] <= frame && frame <= range[1])
        return 1;
    return 0;
}

int fn_800FE750(void *actor, unsigned int first, unsigned int last)
{
    unsigned char *bytes = actor;
    unsigned char *animation = bytes + 0xCC;
    if (bytes[0x796] == 0 &&
        first <= (unsigned int)*(float *)(animation + 0x28) &&
        (unsigned int)*(float *)(animation + 0x28) <= last)
        return 1;
    return 0;
}

void fn_800FE808(void *actor, float speed, float angle)
{
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    typedef struct { float x, y, z; } Vector;
    Vector movement;
    Vector rotation;
    float matrix[12];
    Vector rotationCopy;
    unsigned char *bytes = actor;
    movement.x = 0.0f;
    movement.y = 0.0f;
    movement.z = speed;
    rotation.x = 0.0f;
    rotation.y = angle;
    rotation.z = 0.0f;
    rotationCopy = rotation;
    fn_800F89C4(matrix, &rotationCopy);
    fn_801C8A50(matrix, (float *)&movement, (float *)&rotation);
    *(float *)(bytes + 0x60) += rotation.x;
    *(float *)(bytes + 0x64) += rotation.y;
    *(float *)(bytes + 0x68) += rotation.z;
}

void fn_800FE8C0(void *actor, int state, int action) {
    unsigned char *bytes = actor;
    bytes[0x90] = state;
    bytes[0x92] = 0;
    bytes[0x91] = action;
    bytes[0x93] = 0;
}

void fn_800FE8D8(void *actor, int state0, int state1, int state2, int state3) {
    unsigned char *bytes = actor;
    bytes[0x90] = state0;
    bytes[0x91] = state1;
    bytes[0x92] = state2;
    bytes[0x93] = state3;
}

void fn_800FE8EC(void *actor, float *out)
{
    unsigned char *bytes = actor;
    unsigned char *node = *(unsigned char **)(bytes + 0x28);

    if (*(unsigned int *)(bytes + 0x38) & 0x10000) {
        unsigned char *special = *(unsigned char **)(node + 0x7A4);
        if (special != 0) {
            node = special;
            out[0] = *(float *)(node + 0x25C);
            out[1] = *(float *)(node + 0x260);
            out[2] = *(float *)(node + 0x264);
            return;
        }
    }
    out[0] = *(float *)(bytes + 0x4C);
    out[1] = *(float *)(bytes + 0x50);
    out[2] = *(float *)(bytes + 0x54);
    while (node != 0) {
        out[0] = *(float *)(node + 0x25C);
        out[1] = *(float *)(node + 0x260);
        out[2] = *(float *)(node + 0x264);
        node = *(unsigned char **)(node + 0x250);
    }
}

void *fn_800FE970(void *unused, void *actor, int index, float *offset, float value, int flags, int count)
{
    typedef struct { float x, y, z; } Vector;
    typedef struct {
        unsigned int kind;
        Vector position;
        float unknown10, unknown14, unknown18, value;
        unsigned int unknown20, unknown24, flags, unknown2C;
        signed char count;
        unsigned char tail[7];
    } Parameters;
    extern Parameters lbl_80202FFC;
    extern void *fn_8019D610(void *, int);
    extern void fn_801C8A50(float *, float *, float *);
    extern void *fn_800DD9A0(void *, void *);
    float savedValue = value;
    Parameters parameters = lbl_80202FFC;
    Vector position;
    unsigned char *node = fn_8019D610(*(void **)((unsigned char *)actor + 0x84), index);
    parameters.value = savedValue;
    parameters.flags |= flags;
    parameters.count = count;
    if (offset != 0) {
        position.x = *(float *)(node + 0x60) + offset[0];
        position.y = *(float *)(node + 0x64) + offset[1];
        position.z = *(float *)(node + 0x68) + offset[2];
        fn_801C8A50((float *)node, (float *)&position, (float *)&parameters.position);
    } else {
        fn_801C8A50((float *)node, (float *)(node + 0x60), (float *)&parameters.position);
    }
    return fn_800DD9A0(actor, &parameters);
}

unsigned char fn_800FEA9C(unsigned char *action)
{
    unsigned int value = *action;
    if ((unsigned char)(value - 0x15) <= 0x33) {
        if (value - 0x15 >= 0x20) {
            unsigned int mask = 1U << (value - 0x35);
            if (*(unsigned int *)(lbl_803381B0 + 0xA6C) & mask) {
                value = 4;
                if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000)
                    value = 1;
            } else {
                value = 8;
                if ((*(unsigned int *)(lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000)
                    value = 9;
                *(unsigned int *)(lbl_803381B0 + 0xA6C) |= mask;
            }
        } else {
            unsigned int mask = 1U << (value - 0x15);
            value = 4;
            if (!(*(unsigned int *)(lbl_803381B0 + 0xA68) & mask)) {
                *(unsigned int *)(lbl_803381B0 + 0xA68) |= mask;
                value = 8;
            }
        }
    } else if (value - 0x49 <= 7) {
        unsigned int mask = 1U << (value - 0x35);
        value = 0;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA6C) & mask)) {
            *(unsigned int *)(lbl_803381B0 + 0xA6C) |= mask;
            value = 9;
        }
    } else if (value - 0x51 <= 3) {
        unsigned int mask = 1U << (value - 0x35);
        value = 1;
        if (!(*(unsigned int *)(lbl_803381B0 + 0xA6C) & mask)) {
            *(unsigned int *)(lbl_803381B0 + 0xA6C) |= mask;
            value = 10;
        }
    }
    return value;
}

void fn_800FEBC0(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;

    if (lbl_8026E954[0] & 0x10001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x20002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f && bytes[0x7E7] == 0) {
        fn_800FE8C0(actor, 1, 15);
        return;
    }
    if (*(int *)(lbl_803381B0 + 0xA88) < 0) {
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (bytes[0x7E7] == 0) {
        if (lbl_8026E954[0] & 0x0C040004) {
            fn_800FE8C0(actor, 1, 5);
        } else if (lbl_8026E954[0] & 0x03080008) {
            fn_80101DDC(actor);
            return;
        }
    }
    if (lbl_8026E954[0] & 0x30003)
        fn_800FE8C0(actor, 1, 1);
}

void fn_800FEE08(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void fn_8010F614(void *, int, int, int);
    extern int fn_800E36CC(unsigned char *);
    typedef struct {
        unsigned char pad[0x92];
        unsigned char state;
        unsigned char pad93[0x796 - 0x93];
        unsigned char reset;
        unsigned char pad797[0x10FC - 0x797];
        short timer0, timer1;
    } ResetFields;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100) * 0.41887903213500977f;
    *(unsigned int *)(actor + 0x8C) |= 0x800;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step);
    while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
        *(float *)(actor + 0x70) -= 6.2831854820251465f;
    while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
        *(float *)(actor + 0x70) += 6.2831854820251465f;
    switch (((ResetFields *)actor)->state) {
    case 0:
        if (actor[0x10E4] == 0) {
            fn_8010F614(actor, 0, 1, 0);
            fn_800E348C(actor, 0x37, 0, 1, 3);
            ((ResetFields *)actor)->state = 2;
        } else if (lbl_803381B0[0x5244E] > 1) {
            fn_8010F614(actor, 0, 0, 0);
            if (lbl_803381B0[0x160] == 7)
                fn_800E348C(actor, 0x51, 0, 0, 3);
            else
                fn_800E348C(actor, 0x51, 0, 1, 3);
            ((ResetFields *)actor)->state = 3;
        } else {
            fn_8010F614(actor, 0, 0, 0);
            fn_800E348C(actor, 0, 0, 1, 3);
            ((ResetFields *)actor)->state = 1;
        }
        ((ResetFields *)actor)->reset = ((ResetFields *)actor)->timer1 = ((ResetFields *)actor)->timer0 = 0;
        fn_800E36CC(actor);
        break;
    case 1:
        fn_800E36CC(actor);
        if (actor[0x10E4] == 0)
            ((ResetFields *)actor)->state = 0;
        if (lbl_803381B0[0x5244E] > 1)
            ((ResetFields *)actor)->state = 0;
        break;
    case 2:
        fn_800E36CC(actor);
        if (actor[0x10E4] != 0)
            ((ResetFields *)actor)->state = 0;
        if (lbl_803381B0[0x5244E] > 1)
            ((ResetFields *)actor)->state = 0;
        break;
    case 3:
        fn_800E36CC(actor);
        if (lbl_803381B0[0x5244E] <= 1)
            ((ResetFields *)actor)->state = 0;
        break;
    }
}

void fn_800FF0A0(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;

    if (lbl_8026E954[0] & 0x10001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x20002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f && bytes[0x7E7] == 0) {
        fn_800FE8C0(actor, 1, 15);
        return;
    }
    if (*(int *)(lbl_803381B0 + 0xA88) < 0) {
        fn_800FE8C0(actor, 1, 5);
        return;
    }
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (!(((lbl_8026E954[0] & 0x05010001) && *(float *)(bytes + 0x70) > 1.5707964f) ||
          ((lbl_8026E954[0] & 0x0A020002) && *(float *)(bytes + 0x70) < 1.5707964f))) {
        fn_800FE8C0(actor, 1, 0);
        return;
    }
    if (bytes[0x7E7] == 0) {
        if (lbl_8026E954[0] & 0x0C040004) {
            fn_800FE8C0(actor, 1, 5);
        } else if (lbl_8026E954[0] & 0x00080008) {
            fn_80101DDC(actor);
        }
    }
}

void fn_800FF310(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void fn_8010F614(void *, int, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern unsigned int lbl_8026E940[];
    typedef struct {
        unsigned char pad[0x92];
        unsigned char state;
        unsigned char pad93[0x796 - 0x93];
        unsigned char reset;
        unsigned char pad797[0x10FC - 0x797];
        short timer0, timer1;
    } ResetFields;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100) * *(float *)(actor + 0x28A0);
    unsigned int i;
    *(unsigned int *)(actor + 0x8C) |= 0x800;
    if (*(float *)(actor + 0x1100) < 1.0f) step *= 0.9f;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    if (((ResetFields *)actor)->state == 0) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000)
            fn_800E348C(actor, 3, 0, 1, 2);
        else fn_800E348C(actor, 2, 0, 1, 4);
        fn_8010F614(actor, 0, 0, 0);
        ((ResetFields *)actor)->reset = ((ResetFields *)actor)->timer1 = ((ResetFields *)actor)->timer0 = 0;
        ((ResetFields *)actor)->state = 1;
    }
    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x04000000)
        fn_800E348C(actor, 3, 0, 1, 2);
    else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x02000000)
        fn_800E348C(actor, 2, 0, 1, 2);
    fn_800E36CC(actor);
    if (actor[0x94] == 4) {
        unsigned char *animation = actor + 0xCC;
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) ||
            (*(float *)(animation + 0x28) >= 0.0f && *(float *)(animation + 0x28) <= 19.0f) ||
            (*(float *)(animation + 0x28) >= 30.0f && *(float *)(animation + 0x28) <= 50.0f))
            fn_800FE808(actor, step * 3.5f, *(float *)(actor + 0x70));
    } else fn_800FE808(actor, step * 4.5f, *(float *)(actor + 0x70));
    if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) &&
        (*(unsigned int *)(lbl_803381B0 + 0xF4) & 1)) {
        typedef struct { unsigned char pad[5]; unsigned char value; unsigned char pad6[14]; unsigned int flags; } Input;
        Input *input = (Input *)lbl_8026E940;
        if (input->value > 0x50 || (input->flags & 0x20)) {
            for (i = 0; i < 3; i++) fn_800E36CC(actor);
            fn_800FE808(actor, step * 4.5f * 3.0f, *(float *)(actor + 0x70));
        }
    } else if (actor[0x94] == 6) {
        fn_800E36CC(actor);
        fn_800FE808(actor, step * 4.5f, *(float *)(actor + 0x70));
    }
}

void fn_800FF638(void *actor, int mode)
{
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E954[];
    unsigned char *bytes = actor;
    unsigned int flags = *(unsigned int *)(bytes + 0x7E8);
    if (lbl_803381B0[0x5244E] > 2 &&
        (*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x20) &&
        (!(flags & 0x200) || lbl_803381B0[0x160] != 7)) {
        *(unsigned int *)(bytes + 0x7E8) = flags | 0x300;
        fn_800F9D48(bytes);
        fn_800FE8C0(actor, 1, 13);
        return;
    }
    {
        float base_speed = 17.0f;
        *(short *)(bytes + 0x10D2) = 0;
        *(short *)(bytes + 0x10D4) = 0;
        *(float *)(bytes + 0x7EC) = base_speed + (float)*(short *)(bytes + 0x10FE) * 1.2f;
        if (*(unsigned int *)(bytes + 0x7A8) & 2)
            *(float *)(bytes + 0x7EC) *= 1.2f;
    }
    if (lbl_803381B0[0x160] == 7 && bytes[0x10E4] != 0)
        *(float *)(bytes + 0x7EC) *= 1.35f;
    if (bytes[0x7E7] != 2)
        bytes[0x7E7] = 1;
    if (*(short *)(bytes + 0x10FE) != 0)
        *(float *)(bytes + 0x7F0) = (float)*(short *)(bytes + 0x10FE) * 1.5f + 6.6f;
    *(unsigned int *)(bytes + 0x7E8) = 0x80000100;
    if (flags & 0x200)
        *(unsigned int *)(bytes + 0x7E8) = 0x80000300;
    if (lbl_8026E954[0] & 0x03030003)
        *(unsigned int *)(bytes + 0x7E8) |= 1;
    if (*(float *)(bytes + 0x2EC) <= 0.00000011920929f)
        *(unsigned int *)(bytes + 0x7E8) |= 0x02000000;
    else
        *(unsigned int *)(bytes + 0x7E8) |= 0x01000000;
    if (mode != 0) {
        *(float *)(bytes + 0x7EC) *= 0.98f;
        *(unsigned int *)(bytes + 0x7E8) |= 0x200;
    }
    if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] == 7) {
        *(float *)(bytes + 0x7EC) = 0.0f;
        *(float *)(bytes + 0x7F0) = 0.0f;
        fn_800FE8C0(actor, 1, 32);
    } else {
        fn_800FE8C0(actor, 1, 2);
    }
}

void fn_800FF894(void *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned int lbl_8026E958[];
    extern void fn_800FF638(void *, int);
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    unsigned char *bytes = actor;
    float scale = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(bytes + 0x1100);
    if (*(short *)(bytes + 0x10FE) == 0) {
        unsigned int flags;
        if (lbl_8026E954[0] & 0x01010001) {
            *(float *)(bytes + 0x2EC) = 3.1415927f;
            *(float *)(bytes + 0x7F0) = scale * 0.8f;
            flags = *(unsigned int *)(bytes + 0x7E8);
            if (!(flags & 0x01000000))
                goto after_adjust;
            goto check_low;
        } else if (lbl_8026E954[0] & 0x02020002) {
            *(float *)(bytes + 0x2EC) = 0.0f;
            *(float *)(bytes + 0x7F0) = scale * 0.8f;
            flags = *(unsigned int *)(bytes + 0x7E8);
            if (!(flags & 0x02000000))
                goto after_adjust;
check_low:
            if (flags & 1)
                *(float *)(bytes + 0x7F0) = scale * 5.5f;
        }
    } else {
        if (lbl_8026E954[0] & 0x01010001) {
            if (*(unsigned int *)(bytes + 0x7E8) & 0x02000000)
                *(float *)(bytes + 0x7F0) -= 0.2f;
        } else if (lbl_8026E954[0] & 0x02020002) {
            if (*(unsigned int *)(bytes + 0x7E8) & 0x01000000)
                *(float *)(bytes + 0x7F0) -= scale * 0.2f;
        }
        if (*(float *)(bytes + 0x7F0) < 0.0f)
            *(float *)(bytes + 0x7F0) = 0.0f;
    }
after_adjust:
    if ((lbl_8026E958[0] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            fn_800FF638(actor, 0);
            return;
        } else if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                   (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
            fn_800FF638(actor, 1);
            return;
        }
    }
    if (fn_800FFF8C(actor) || fn_80100D68(actor) || fn_80105D04(actor))
        return;
    fn_8010AF28(bytes);
}

void fn_800FFAAC(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80104FE0(void *);
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E954[];
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    float position[3];
    unsigned char *effect;
    unsigned int held, flags;
    if (!(*(unsigned int *)(actor + 0x7E8) & 0x200)) {
        *(float *)(actor + 0x70) += fn_800E93E8(
            *(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
        while (*(float *)(actor + 0x70) >= 3.1415927f)
            *(float *)(actor + 0x70) -= 6.2831855f;
        while (*(float *)(actor + 0x70) <= -3.1415927f)
            *(float *)(actor + 0x70) += 6.2831855f;
    }
    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(actor + 0x7E8) & 0x200) {
            if (*(short *)(actor + 0x10FE) != 0) {
                fn_80129D10(0, 0x16);
                fn_80129D10(0, 0x46);
            } else {
                fn_80129D10(0, 0x15);
                fn_80129D10(0, 0x45);
            }
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
            fn_800E348C(actor, 6, 0, 0, 2);
            actor[0x92] = 2;
        } else {
            if (*(short *)(actor + 0x10FE) != 0) {
                fn_80129D10(0, 0x16);
                fn_80129D10(0, 0x46);
            } else {
                fn_80129D10(0, 0x14);
                fn_80129D10(0, 0x44);
            }
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
            fn_800E348C(actor, 4, 0, 0, 2);
            actor[0x92] = 1;
        }
        fn_8010F614(actor, 0, 0, 0);
        if (actor[0x94] == 8 && (*(unsigned int *)(actor + 0x7E8) & 0x200)) {
            position[0] = 0.0f;
            position[1] = 10.0f;
            position[2] = 0.0f;
            fn_800067D0(*(signed char *)(actor + 0x794),
                *(unsigned int *)(actor + 0x8C) & 0x80000,
                actor + 0x60, actor + 0x6C, position, position, 0, 0);
            effect = fn_800C513C(0x16C, 1, position);
            if (effect != 0) {
                *(unsigned int *)(effect + 0xD0) |= 0x80;
                *(float *)(effect + 0x74) = 1.5707964f;
                effect[0x10B] = 4;
                *(float *)(effect + 0x9C) = 0.1f;
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                *(float *)(effect + 0xC4) = 0.9f;
                *(float *)(effect + 0x98) = 2.0f;
            }
        } else {
            position[0] = 0.0f;
            position[1] = 80.0f;
            position[2] = 0.0f;
            fn_800067D0(*(signed char *)(actor + 0x794),
                *(unsigned int *)(actor + 0x8C) & 0x80000,
                actor + 0x60, actor + 0x6C, position, position, 0, 0);
            effect = fn_800C513C(0x12E, 1, position);
            if (effect != 0) {
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                *(float *)(effect + 0xC4) = 0.9f;
                *(float *)(effect + 0x98) = 2.0f;
            }
        }
        actor[0x796] = 0;
        /* Fall through to the first update. */
    case 1:
        if (*(float *)(actor + 0x7EC) <= step * 5.0f) {
            fn_800E348C(actor, 5, 0, 0, 6);
            actor[0x92] = 2;
        }
        /* Both update states use the movement and landing checks. */
    case 2:
        fn_800E36CC(actor);
        if (*(short *)(actor + 0x10FE) == 0) {
            held = lbl_8026E954[0];
            if (held & 0x03030003) {
                flags = *(unsigned int *)(actor + 0x7E8);
                if (flags & 1) {
                    if (held & 0x01010001) {
                        if (!(flags & 0x02000000))
                            goto move;
                    } else if (held & 0x02020002) {
                        if (!(flags & 0x01000000))
                            goto move;
                    } else {
                        goto move;
                    }
                }
                *(float *)(actor + 0x7F0) += step * 2.65f;
move:
                fn_800FE808(actor, *(float *)(actor + 0x7F0), *(float *)(actor + 0x2EC));
            }
        } else {
            fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x2EC));
        }
        if (fn_80104FE0(actor))
            return;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= 0.0f) {
            fn_800F9D48(actor);
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 1);
            return;
        }
        if ((lbl_8026E954[0] & 0x100) && *(float *)(actor + 0x7EC) > 0.0f)
            *(float *)(actor + 0x7EC) += step * 1.4f;
        else
            *(float *)(actor + 0x7EC) += step * 0.7f;
        break;
    }
}

int fn_800FFF8C(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern void fn_800FE8C0(void *, int, int);
    unsigned char *bytes = actor;
    if ((lbl_8026E940[6] & 0x800) ||
        ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
         (lbl_8026E940[5] & 0x800))) {
        if ((lbl_8026E940[5] & 0x0C040004) && bytes[0x7E7] == 0) {
            if ((*(unsigned int *)(bytes + 0x90) & 0xFFFF0000) == 0x01090000)
                return 0;
            if (!(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
                bytes[0x10EB] = 0;
                *(float *)(bytes + 0x10EC) = 0.0f;
                fn_800FE8C0(actor, 1, 9);
                return 1;
            }
        }
        if (lbl_803381B0[0x5244E] <= 1) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) != 0x08000000 &&
                *(float *)(bytes + 0x10D8) <= 0.0f)
                *(unsigned short *)(bytes + 0x10D2) = 0;
            if (!((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) && bytes[0x10E4] != 0) &&
                bytes[0x7E7] != 0)
                *(unsigned short *)(bytes + 0x10D2) = 0;
            if (lbl_803381B0[0xEC] != 0xFF) {
                if (bytes[0x7E7] != 0) {
                    if (*(unsigned short *)(bytes + 0x10D2) > lbl_803381B0[0xEC] + 4)
                        return 0;
                } else {
                    if (*(unsigned short *)(bytes + 0x10D2) > lbl_803381B0[0xEC])
                        return 0;
                }
            }
            if ((((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) && bytes[0x10E4] != 0) ||
                 bytes[0x7E7] == 0) && lbl_803381B0[0xEC] != 0 && bytes[0x796] != 0) {
                fn_800FE8C0(actor, 1, 3);
                return 1;
            }
            if (bytes[0x91] != 3 &&
                (!(lbl_8026E940[5] & 0x400) || (lbl_8026E940[6] & 0x800))) {
                fn_800FE8C0(actor, 1, 3);
                return 1;
            }
        } else {
            fn_800FE8C0(actor, 1, 19);
            return 1;
        }
    }
    if ((lbl_8026E940[5] & 0x800) ||
        ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
         (lbl_8026E954[0] & 0x800))) {
        if (lbl_803381B0[0x5244E] > 1) {
            if ((lbl_8026E954[0] & 0x0C040004) && bytes[0x7E7] == 0 &&
                !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
                bytes[0x10EB] = 0;
                *(float *)(bytes + 0x10EC) = 0.0f;
                fn_800FE8C0(actor, 1, 9);
                return 1;
            }
            fn_800FE8C0(actor, 1, 19);
            return 1;
        }
    }
    return 0;
}

void fn_80100254(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E954[0] & 0x0C040004) && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 5);
        } else if ((lbl_8026E954[0] & 0x03080008) && bytes[0x796] != 0) {
            fn_80101DDC(actor);
        }
    }
}

void fn_801003F0(unsigned char *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80227220[];
    extern unsigned char lbl_80226C20[], lbl_80226C58[], lbl_80226C90[], lbl_80226CC8[];
    extern unsigned char lbl_80226F30[];
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8010F9EC(unsigned char *, unsigned int);
    extern void fn_8010FB48(unsigned char *, unsigned int);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    typedef struct {
        unsigned int head[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail[3];
    } Parameters;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    unsigned char *effect;
    int result;
    *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
    switch (actor[0x92]) {
    case 0:
        if (lbl_8026E954[0] & 0x10001) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        }
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7] != 0) {
            if (*(unsigned short *)(actor + 0x10D2) > lbl_803381B0[0xEC] + 4)
                *(unsigned short *)(actor + 0x10D2) = 0;
            {
                unsigned char *game = lbl_803381B0;
                *(unsigned short *)(actor + 0x10D2) &= 3;
                if (!(*(unsigned int *)(game + 0xF4) & 0x200) || actor[0x10E4] == 0)
                    *(unsigned short *)(actor + 0x10D2) = 0;
            }
            *(unsigned short *)(actor + 0x10D2) += 4;
        } else {
            if (*(unsigned short *)(actor + 0x10D2) > (unsigned int)lbl_803381B0[0xEC])
                *(unsigned short *)(actor + 0x10D2) = 0;
            *(unsigned short *)(actor + 0x10D2) &= 3;
        }
        fn_8010F614(actor, 0, 0, 0);
        fn_8010F9EC(actor, *(unsigned short *)(actor + 0x10D2));
        switch (*(unsigned short *)(actor + 0x10D2)) {
        case 0: fn_800E348C(actor, 0x0C, 0, 0x10, 2); break;
        case 1: fn_800E348C(actor, 0x0D, 0, 0x10, 3); break;
        case 2: fn_800E348C(actor, 0x0E, 0, 0x10, 3); break;
        case 3: fn_800E348C(actor, 0x0F, 0, 0x10, 1); break;
        case 4: fn_800E348C(actor, 0x14, 0, 0x10, 3); break;
        case 5: fn_800E348C(actor, 0x15, 0, 0x10, 3); break;
        case 6: fn_800E348C(actor, 0x16, 0, 0x10, 3); break;
        case 7: fn_800E348C(actor, 0x17, 0, 0x10, 3); break;
        }
        fn_80129D10(0, *(unsigned short *)(actor + 0x10D2) & 3);
        fn_80129D10(0, (*(unsigned short *)(actor + 0x10D2) & 3) + 0x31);
        if (lbl_803381B0[0x160] == 8 && actor[0x10E4] == 0 &&
            (*(unsigned short *)(actor + 0x10D2) & 3) == 3) {
            unsigned char *child = fn_800F47C8(-1, 7, 0xF8, 1, 0.0f, 255, -60.0f, 0.0f, 0.0f, 0x202, actor[0x794]);
            if (child) fn_800EA618(child + 0x250, actor, 6);
        }
        actor[0x796] = *(unsigned short *)(actor + 0x10FE) = *(unsigned short *)(actor + 0x10FC) = 0;
        *(unsigned short *)(actor + 0x10D0) = *(unsigned short *)(actor + 0x10D2) & 3;
        if (actor[0x7E7])
            *(unsigned short *)(actor + 0x10D0) += 4;
        *(unsigned short *)(actor + 0x10D2) += 1;
        *(float *)(actor + 0x10D8) = 1.0f;
        *(float *)(actor + 0x10F0) = 0.0f;
        actor[0x92] = 1;
        /* Fall through to the first update. */
    case 1:
        if (fn_800FE750(actor,
                lbl_80227220[*(unsigned short *)(actor + 0x10D0) * 2],
                (lbl_80227220 + 1)[*(unsigned short *)(actor + 0x10D0) * 2])) {
            Parameters parameters;
            switch (*(unsigned short *)(actor + 0x10D0)) {
            case 0: parameters = *(Parameters *)lbl_80226C20; break;
            case 1: parameters = *(Parameters *)lbl_80226C58; break;
            case 2: parameters = *(Parameters *)lbl_80226C90; break;
            case 3: parameters = *(Parameters *)lbl_80226CC8; break;
            case 4: parameters = *(Parameters *)lbl_80226C20; break;
            case 5: parameters = *(Parameters *)lbl_80226C58; break;
            case 6: parameters = *(Parameters *)lbl_80226C58; break;
            case 7: parameters = *(Parameters *)lbl_80226CC8; break;
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                parameters.x *= 2.8f;
                parameters.y *= 2.8f;
                parameters.z *= 2.8f;
            } else {
                parameters.x *= 1.8f;
                parameters.y *= 1.8f;
                parameters.z *= 1.8f;
            }
            if (actor[0x10E4] && (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
                (*(unsigned short *)(actor + 0x10D0) & 3) == 3)
                parameters.flags |= 0x400;
            fn_800DD9A0(actor, &parameters);
            parameters = *(Parameters *)lbl_80226F30;
            if (actor[0x10E4] && (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
                (*(unsigned short *)(actor + 0x10D0) & 3) == 3)
                parameters.flags |= 0x400;
            fn_800DD9A0(actor, &parameters);
        }
        {
            unsigned char *frames = lbl_80227220;
            frames++;
            result = fn_800FE750(actor, 0, frames[*(unsigned short *)(actor + 0x10D0) * 2]);
        }
        if (result) {
            fn_8010FB48(actor, *(unsigned short *)(actor + 0x10D0));
        } else {
            effect = *(unsigned char **)(actor + 0x106C);
            if (effect) {
                if (fn_800C3358(effect, 0x163))
                    fn_8019CAC0(effect);
                *(int *)(actor + 0x106C) = result;
            }
        }
        if ((lbl_8026E954[0] & 0x100) && *(float *)(actor + 0x7EC) > 0.0f)
            *(float *)(actor + 0x7EC) += step * 1.4f;
        else
            *(float *)(actor + 0x7EC) = step * 0.9f;
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) != 0x08000000) {
                if (actor[0x796] == 0) {
                    if (*(unsigned short *)(actor + 0x10D2) != 0)
                        *(unsigned short *)(actor + 0x10D4) = 0;
                    *(unsigned short *)(actor + 0x10D2) = 0;
                } else {
                    fn_800F9D48(actor);
                }
            }
            actor[0x796] = 0;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else if (actor[0x7E7]) {
                fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

int fn_80100D68(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern void fn_800FE8C0(void *, int, int);
    extern int fn_80105064(void *);
    unsigned char *bytes = actor;
    if ((lbl_8026E940[6] & 0x400) ||
        ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
         (lbl_8026E940[5] & 0x400))) {
        if (lbl_8026E940[5] & 0x0C040004) {
            if (bytes[0x7E7] == 0 &&
                !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
                if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x10) && bytes[0x10E4] != 0)
                    fn_800FE8C0(actor, 1, 10);
                else
                    fn_800FE8C0(actor, 1, 7);
                return 1;
            } else {
                if (fn_80105064(actor))
                    return 1;
            }
        }
        if (lbl_803381B0[0x5244E] > 1) {
            fn_800FE8C0(actor, 1, 24);
            return 1;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) != 0x08000000 &&
            *(float *)(bytes + 0x10D8) <= 0.0f)
            *(unsigned short *)(bytes + 0x10D4) = 0;
        if ((!(*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) || bytes[0x10E4] == 0) &&
            bytes[0x7E7] != 0)
            *(unsigned short *)(bytes + 0x10D4) = 0;
        if (lbl_803381B0[0xED] != 255) {
            if (bytes[0x7E7] != 0) {
                if (*(unsigned short *)(bytes + 0x10D4) > lbl_803381B0[0xED] + 4)
                    return 0;
            } else {
                if (*(unsigned short *)(bytes + 0x10D4) > lbl_803381B0[0xED])
                    return 0;
            }
        }
        if ((((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) && bytes[0x10E4] != 0) ||
             bytes[0x7E7] == 0) && lbl_803381B0[0xED] != 0 && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 4);
            return 1;
        }
        if (bytes[0x91] != 4 &&
            (!(lbl_8026E940[5] & 0x800) || (lbl_8026E940[6] & 0x400))) {
            fn_800FE8C0(actor, 1, 4);
            return 1;
        }
    }
    return 0;
}

void fn_80100FAC(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E954[0] & 0x0C040004) && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 5);
        } else if ((lbl_8026E954[0] & 0x03080008) && bytes[0x796] != 0) {
            fn_80101DDC(actor);
        }
    }
}

void fn_80101148(unsigned char *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80227420[];
    extern unsigned char lbl_80226D38[], lbl_80226D70[], lbl_80226DA8[], lbl_80226DE0[];
    extern unsigned char lbl_80226F68[], lbl_80226FA0[];
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8010FE0C(unsigned char *, int);
    extern void fn_8010FF68(unsigned char *, int);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_800E9668(void *, float *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800F9D48(unsigned char *);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    typedef struct {
        unsigned int head[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail[3];
    } Parameters;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    unsigned char *effect;
    int result;
    *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
    switch (actor[0x92]) {
    case 0:
        if (lbl_8026E954[0] & 0x10001) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        }
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7] != 0) {
            if (*(unsigned short *)(actor + 0x10D4) > lbl_803381B0[0xED] + 4)
                *(unsigned short *)(actor + 0x10D4) = 0;
            {
                unsigned char *game = lbl_803381B0;
                *(unsigned short *)(actor + 0x10D4) &= 3;
                if (!(*(unsigned int *)(game + 0xF4) & 0x200) || actor[0x10E4] == 0)
                    *(unsigned short *)(actor + 0x10D4) = 0;
            }
            *(unsigned short *)(actor + 0x10D4) += 4;
        } else {
            if (*(unsigned short *)(actor + 0x10D4) > (unsigned int)lbl_803381B0[0xED])
                *(unsigned short *)(actor + 0x10D4) = 0;
            *(unsigned short *)(actor + 0x10D4) &= 3;
        }
        fn_8010F614(actor, 0, 0, 0);
        fn_8010FE0C(actor, *(unsigned short *)(actor + 0x10D4));
        switch (*(unsigned short *)(actor + 0x10D4)) {
        case 0: fn_800E348C(actor, 0x18, 0, 0x10, 3); break;
        case 1: fn_800E348C(actor, 0x19, 0, 0x10, 3); break;
        case 2: fn_800E348C(actor, 0x1A, 0, 0x10, 3); break;
        case 3: fn_800E348C(actor, 0x1B, 0, 0x10, 3); break;
        case 4: fn_800E348C(actor, 0x24, 0, 0x10, 3); break;
        case 5: fn_800E348C(actor, 0x25, 0, 0x10, 3); break;
        case 6: fn_800E348C(actor, 0x26, 0, 0x10, 3); break;
        case 7: fn_800E348C(actor, 0x2B, 0, 0x10, 3); break;
        }
        fn_80129D10(0, (*(unsigned short *)(actor + 0x10D4) & 3) | 4);
        fn_80129D10(0, (*(unsigned short *)(actor + 0x10D4) & 3) + 0x31);
        actor[0x796] = *(unsigned short *)(actor + 0x10FE) = *(unsigned short *)(actor + 0x10FC) = 0;
        *(unsigned short *)(actor + 0x10D0) = *(unsigned short *)(actor + 0x10D4) & 3;
        if (actor[0x7E7])
            *(unsigned short *)(actor + 0x10D0) += 4;
        *(unsigned short *)(actor + 0x10D4) += 1;
        *(float *)(actor + 0x10D8) = 1.0f;
        *(float *)(actor + 0x10F0) = 0.0f;
        actor[0x92] = 1;
        /* Fall through to the first update. */
    case 1:
        if (fn_800FE750(actor,
                lbl_80227420[*(unsigned short *)(actor + 0x10D0) * 2],
                (lbl_80227420 + 1)[*(unsigned short *)(actor + 0x10D0) * 2])) {
            Parameters parameters;
            switch (*(unsigned short *)(actor + 0x10D0)) {
            case 0: parameters = *(Parameters *)lbl_80226D38; break;
            case 1: parameters = *(Parameters *)lbl_80226D70; break;
            case 2: parameters = *(Parameters *)lbl_80226DA8; break;
            case 3: parameters = *(Parameters *)lbl_80226DE0; break;
            case 4: parameters = *(Parameters *)lbl_80226D38; break;
            case 5: parameters = *(Parameters *)lbl_80226D70; break;
            case 6: parameters = *(Parameters *)lbl_80226DA8; break;
            case 7: parameters = *(Parameters *)lbl_80226DE0; break;
            }
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                parameters.x *= 2.8f;
                parameters.y *= 2.8f;
                parameters.z *= 2.8f;
            } else {
                parameters.x *= 1.8f;
                parameters.y *= 1.8f;
                parameters.z *= 1.8f;
            }
            if (actor[0x10E4] && (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
                (*(unsigned short *)(actor + 0x10D0) & 3) == 3)
                parameters.flags |= 0x400;
            fn_800DD9A0(actor, &parameters);
            fn_800DD9A0(actor, lbl_80226F68);
            if (*(unsigned short *)(actor + 0x10D0) == 2)
                fn_800DD9A0(actor, lbl_80226FA0);
        }
        {
            unsigned char *frames = lbl_80227420;
            frames++;
            result = fn_800FE750(actor, 0, frames[*(unsigned short *)(actor + 0x10D0) * 2]);
        }
        if (result) {
            fn_8010FF68(actor, *(unsigned short *)(actor + 0x10D0));
        } else {
            effect = *(unsigned char **)(actor + 0x1070);
            if (effect) {
                if (fn_800C3358(effect, 0x163))
                    fn_8019CAC0(effect);
                *(int *)(actor + 0x1070) = result;
            }
        }
        if ((lbl_8026E954[0] & 0x100) && *(float *)(actor + 0x7EC) > 0.0f)
            *(float *)(actor + 0x7EC) += step * 1.4f;
        else
            *(float *)(actor + 0x7EC) = step * 0.9f;
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800E36CC(actor)) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) != 0x08000000) {
                if (actor[0x796] == 0) {
                    if (*(unsigned short *)(actor + 0x10D4) == 0)
                        *(unsigned short *)(actor + 0x10D2) = 0;
                    *(unsigned short *)(actor + 0x10D4) = 0;
                } else {
                    fn_800F9D48(actor);
                }
            }
            actor[0x796] = 0;
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else if (actor[0x7E7]) {
                fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_80101988(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E958[];
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    if (*(int *)(lbl_803381B0 + 0xA88) < 0) {
        if (lbl_8026E940[5] & 0x10001)
            *(float *)(bytes + 0x2EC) = 3.1415927f;
        else if (lbl_8026E940[5] & 0x20002)
            *(float *)(bytes + 0x2EC) = 0.0f;
    }
    if (lbl_8026E940[5] & 0x04000000)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E940[5] & 0x08000000)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f && bytes[0x7E7] == 0) {
        fn_800FE8C0(actor, 1, 15);
    } else if ((lbl_8026E958[0] & 0x800) && bytes[0x7E7] == 0 &&
        !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
        bytes[0x10EB] = 0;
        *(float *)(bytes + 0x10EC) = 0.0f;
        fn_800FE8C0(actor, 1, 9);
    } else if ((lbl_8026E958[0] & 0x400) && bytes[0x7E7] == 0 &&
        !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
        if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x10) && bytes[0x10E4] != 0)
            fn_800FE8C0(actor, 1, 10);
        else
            fn_800FE8C0(actor, 1, 7);
    } else {
        if (*(int *)(lbl_803381B0 + 0xA88) < 0)
            return;
        if ((lbl_8026E940[6] & 0x100) &&
            !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
            if (bytes[0x7E7] == 0) {
                if ((lbl_8026E940[5] & 0x0C040004) &&
                    (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                    *(float *)(bytes + 0x2D4) = 0.0f;
                    fn_800FE8C0(actor, 1, 12);
                } else {
                    fn_800FF638(actor, 0);
                }
                return;
            } else {
                if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                    (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                    fn_800FF638(actor, 1);
                    return;
                }
            }
        }
        if (!(lbl_8026E940[5] & 0x0C040004))
            fn_800FE8C0(actor, 1, 0);
    }
}

void fn_80101C30(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void fn_800F9D48(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100) * 0.41887903213500977f;
    *(unsigned int *)(actor + 0x8C) |= 0x800;
    *(float *)(actor + 0x70) += fn_800E93E8(
        *(float *)(actor + 0x70), *(float *)(actor + 0x2EC),
        step);
    while (*(float *)(actor + 0x70) >= 3.1415927410125732f)
        *(float *)(actor + 0x70) -= 6.2831854820251465f;
    while (*(float *)(actor + 0x70) <= -3.1415927410125732f)
        *(float *)(actor + 0x70) += 6.2831854820251465f;
    if (actor[0x92] == 0) {
        if (actor[0x94] == 6) {
            unsigned int state = *(unsigned int *)(actor + 0xB30) & 0xFFFF0000;
            if (state == 0x01090000 || state == 0x01070000 || state == 0x010A0000)
                fn_800E348C(actor, 0x49, 0x24, 0, 5);
            else
                fn_800E348C(actor, 0x49, 0, 4, 2);
            actor[0xB30] = 0;
            actor[0xB31] = 0;
            actor[0xB32] = 0;
            actor[0xB33] = 0;
        } else {
            fn_800E348C(actor, 1, 0, 1, 4);
        }
        *(unsigned short *)(actor + 0x10FC) = 0;
        *(unsigned short *)(actor + 0x10FE) = 0;
        fn_800F9D48(actor);
        actor[0x796] = 0;
        actor[0x92] = 1;
    }
    fn_800E36CC(actor);
}

extern void fn_800FE8C0(void *actor, int state, int action);

void fn_80101DDC(void *actor)
{
    unsigned char *bytes = actor;
    *(unsigned int *)(bytes + 0x7E8) = 0x10000100;
    if (*(float *)(bytes + 0x2EC) <= 1.1920928955078125e-7f)
        *(unsigned int *)(bytes + 0x7E8) = 0x12000100;
    else
        *(unsigned int *)(bytes + 0x7E8) = 0x11000100;
    bytes[0x7E7] = 1;
    *(float *)(bytes + 0x7EC) = 10.0f;
    fn_800FE8C0(actor, 1, 6);
}

void fn_80101E54(void *actor)
{
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    extern unsigned int lbl_8026E958[];
    unsigned char *bytes = actor;

    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(actor))
        return;
    if (!(lbl_8026E958[0] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        fn_800FF638(actor, 0);
    } else {
        if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
            return;
        if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
            return;
        fn_800FF638(actor, 1);
    }
}

void fn_80101F30(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern void fn_8010F614(void *, int, int, int);
    extern int fn_80129D10(int, int);
    extern int fn_80192A6C(void);
    extern int fn_8019D630(void);
    extern void fn_800F9D48(unsigned char *);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern unsigned char lbl_802230B8[];
    extern unsigned int lbl_8026E954[];
    typedef struct { unsigned char pad[0x16]; unsigned char rows[4][0x38]; } Table16;
    typedef struct { unsigned char pad[0x18]; unsigned char rows[4][0x38]; } Table18;
    typedef struct { unsigned char pad[0x1A]; unsigned char rows[4][0x38]; } Table1A;
    float speed = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    unsigned int random, finish_random;
    unsigned char *global, *finish_global;
    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), speed * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
        fn_80129D10(0, 0x18);
        fn_8010F614(actor, 0, 2, 2);
        actor[0x2BF] = 1;
        actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
        actor[0x2B4] = ((Table1A *)lbl_802230B8)->rows[fn_80192A6C()][0];
        random = (unsigned char)((unsigned int)fn_8019D630() % 10);
        global = lbl_803381B0;
        *(unsigned int *)(global + 0x524B0) |= 2;
        *(int *)(global + 0x524AC) = random + 5;
        fn_800E348C(actor, 7, 0, 4, 1);
        *(short *)(actor + 0x10FC) = 0;
        *(short *)(actor + 0x10FE) = 0;
        fn_800F9D48(actor);
        actor[0x796] = 0;
        actor[0x92] = 1;
        /* Fall through to the first update. */
    case 1:
        *(float *)(actor + 0x7EC) += speed * (*(float *)(actor + 0x7EC) > 0.0f ? 1.6f : 0.8f);
        if (fn_800E36CC(actor)) {
            *(float *)(actor + 0x7EC) = 0.0f;
            actor[0x92]++;
        }
        break;
    case 2:
        fn_800E348C(actor, 8, 0, 0, 2);
        actor[0x92]++;
        /* Fall through. */
    case 3:
        *(float *)(actor + 0x7EC) = speed * 1.8f;
        if (fn_800E36CC(actor) || !(lbl_8026E954[0] & 0x03080008))
            actor[0x92]++;
        break;
    case 4:
        fn_800E348C(actor, 9, 0, 4, 2);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)) {
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            *(int *)(lbl_803381B0 + 0x524AC) = 0;
        } else {
            actor[0x2BF] = 1;
            actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            actor[0x2B4] = ((Table18 *)lbl_802230B8)->rows[fn_80192A6C()][0];
            finish_random = (unsigned char)((unsigned int)fn_8019D630() % 10);
            finish_global = lbl_803381B0;
            *(unsigned int *)(finish_global + 0x524B0) |= 2;
            *(int *)(finish_global + 0x524AC) = finish_random + 5;
        }
        actor[0x92]++;
        /* Fall through. */
    case 5:
        *(float *)(actor + 0x7EC) += speed * 0.8f;
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 50.0f)
                fn_800FE8D8(actor, 1, 15, 0, 1);
            else
                fn_800FE8C0(actor, 1, 0);
        }
        break;
    }
}

void fn_80102330(void *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned int lbl_8026E940[];
    extern int fn_800FFF8C(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_80101DDC(void *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    if (fn_800FFF8C(actor) || fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if (bytes[0x796] == 0)
        return;
    if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f) {
        if (bytes[0x7E7] == 0) {
            fn_800FE8C0(actor, 1, 15);
            return;
        }
    } else {
        if (bytes[0x7E7] == 0 && (lbl_8026E954[0] & 0x03080008)) {
            fn_80101DDC(actor);
            return;
        }
    }
    if (*(int *)(lbl_803381B0 + 0xA88) < 0)
        return;
    if ((lbl_8026E940[6] & 0x800) && (lbl_8026E940[5] & 0x0C040004) &&
        bytes[0x7E7] == 0 &&
        !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
        bytes[0x10EB] = 0;
        *(float *)(bytes + 0x10EC) = 0.0f;
        fn_800FE8C0(actor, 1, 9);
        return;
    }
    if (!(lbl_8026E940[6] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E940[5] & 0x0C040004) &&
            (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
            *(float *)(bytes + 0x2D4) = 0.0f;
            fn_800FE8C0(actor, 1, 12);
        } else {
            fn_800FF638(actor, 0);
        }
    } else {
        if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
            return;
        if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
            return;
        fn_800FF638(actor, 1);
    }
}

void fn_80102548(unsigned char *actor)
{
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8010FE0C(unsigned char *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8019D93C(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8010FF68(unsigned char *, int);
    extern int fn_800C3358(void *, unsigned short);
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80227420[];
    extern unsigned char lbl_80226F68[], lbl_80226DA8[], lbl_80226FA0[];
    unsigned char *effect;
    int result;

    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x52, 0, 0x10, 2);
        fn_80129D10(0, 5);
        fn_80129D10(0, 0x4F);
        fn_8010F614(actor, 0, 1, 1);
        if (lbl_8026E954[0] & 0x04010000) {
            *(float *)(actor + 0x2EC) = 3.1415927f;
            *(float *)(actor + 0x70) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x08020000) {
            *(float *)(actor + 0x2EC) = 0.0f;
            *(float *)(actor + 0x70) = 0.0f;
        } else {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        }
        fn_8010FE0C(actor, 2);
        actor[0x796] = *(short *)(actor + 0x10D4) = 0;
        *(float *)(actor + 0x10F0) = 0.0f;
        actor[0x92]++;
        /* Fall through to the first update. */
    case 1:
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (fn_800E36CC(actor)) {
            fn_8010F614(actor, 0, 0, 0);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0) {
                fn_800FE8C0(actor, 1, 15);
            } else {
                fn_8019D93C(actor);
                fn_800FE8C0(actor, 1, 5);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800FE750(actor, lbl_80227420[4], lbl_80227420[5])) {
            fn_800DD9A0(actor, lbl_80226F68);
            fn_800DD9A0(actor, lbl_80226DA8);
            fn_800DD9A0(actor, lbl_80226FA0);
        }
        result = fn_800FE750(actor, 0, lbl_80227420[5]);
        if (result) {
            fn_8010FF68(actor, 2);
        } else {
            effect = *(unsigned char **)(actor + 0x1070);
            if (effect) {
                if (fn_800C3358(effect, 0x163))
                    fn_8019CAC0(effect);
                *(int *)(actor + 0x1070) = result;
            }
        }
        break;
    }
}

void fn_80102794(void *actor)
{
    extern unsigned int lbl_8026E958[];
    extern void fn_800FE634(void *actor, int mode);
    extern void fn_800FF638(void *actor, int mode);
    extern int fn_800FFF8C(void *actor);
    extern int fn_80100D68(void *actor);
    if ((lbl_8026E958[0] & 0x100) &&
        !(*(unsigned int *)((unsigned char *)actor + 0x7E8) & 0x200) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        fn_800FE634(actor, 0);
        fn_800FF638(actor, 1);
    } else {
        if (!fn_800FFF8C(actor) && (lbl_8026E958[0] & 0x400))
            fn_80100D68(actor);
    }
}

void fn_80102828(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800067D0(int, unsigned int, void *, void *, void *, void *, void *, void *);
    extern void *fn_800C513C(int, int, float *);
    extern void fn_8019BF80(int);
    extern void fn_800FE634(void *, int);
    extern void fn_80005108(int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    float position[3];
    unsigned char *effect;

    switch (actor[0x92]) {
    case 0:
        fn_80129D10(0, 0x12);
        fn_800E348C(actor, 4, 0, 0, 0);
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        position[0] = -50.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        fn_800067D0(*(signed char *)(actor + 0x794),
            *(unsigned int *)(actor + 0x8C) & 0x80000,
            actor + 0x60, actor + 0x6C, position, position, 0, 0);
        effect = fn_800C513C(0x12E, 1, position);
        if (effect != 0) {
            *(float *)(effect + 0x234) = 100.0f;
            *(float *)(effect + 0xC4) = 0.9f;
            *(float *)(effect + 0x98) = 2.0f;
        }
        actor[0x7E7] = 2;
        fn_8019BF80(15);
        actor[0x796] = 0;
        actor[0x92] = 1;
    case 1:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= 0.0f) {
            fn_800FE634(actor, 0);
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 1);
            fn_80005108(1, 0);
        } else {
            *(float *)(actor + 0x7EC) += step * (*(float *)(actor + 0x7EC) > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}

void fn_801029F8(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_80100D68(void *);
    extern int fn_800FFF8C(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    unsigned char flags;

    if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) && fn_80100D68(actor))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7))
                fn_800FF638(actor, 1);
        }
    }
    if (bytes[0x796] == 0 || fn_80100D68(actor))
        return;
    if ((lbl_8026E954[0] & 0x800) &&
        *(float *)(bytes + 0x10EC) > 0.0f &&
        (lbl_8026E954[0] & 0x0C040004) &&
        bytes[0x7E7] == 0 &&
        !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f) &&
        !(bytes[0x10EB] & 0x80)) {
        if (lbl_8026E954[0] & 0x04010000)
            *(float *)(bytes + 0x70) = 3.1415927f;
        else if (lbl_8026E954[0] & 0x08020000)
            *(float *)(bytes + 0x70) = 0.0f;
        if (*(float *)(bytes + 0x70) < 1.5707964f) {
            flags = bytes[0x10EB];
            if (flags & 2) {
                bytes[0x10EB] = flags | 0x80;
                fn_800FE8C0(actor, 1, 9);
                return;
            }
        } else {
            flags = bytes[0x10EB];
            if (flags & 1) {
                bytes[0x10EB] = flags | 0x80;
                fn_800FE8C0(actor, 1, 9);
                return;
            }
        }
    }
    if (fn_800FFF8C(actor) || fn_80105D04(actor))
        return;
    fn_8010AF28(bytes);
}

void fn_80102C18(unsigned char *actor)
{
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_8010F9EC(unsigned char *, unsigned int);
    extern void fn_8010FB48(unsigned char *, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_8019D630(void);
    extern void fn_8019D93C(unsigned char *);
    extern void fn_800E9668(void *, float *);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019CAC0(void *);
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80227220[], lbl_80226D00[];
    typedef struct {
        unsigned char pad0[0x92];
        unsigned char state, phase;
        unsigned char pad94[0x702];
        unsigned char ready;
        unsigned char pad797[0x93B];
        unsigned short timer;
        unsigned char pad10D4[0x16];
        unsigned char flag;
        unsigned char pad10EB[5];
        float value;
    } Action;
    Action *p = (Action *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    unsigned char *effect;
    int result;

    switch (p->state) {
    case 0:
        fn_800E348C(actor, 0x13, 0, 0x10, 2);
        fn_80129D10(0, 2);
        fn_80129D10(0, 0x33);
        fn_8010F614(actor, 0, 0, 0);
        if (lbl_8026E954[0] & 0x04010000) {
            *(float *)(actor + 0x2EC) = 3.1415927f;
            *(float *)(actor + 0x70) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x08020000) {
            *(float *)(actor + 0x2EC) = 0.0f;
            *(float *)(actor + 0x70) = 0.0f;
        } else {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        }
        if (*(float *)(actor + 0x70) < 1.5707964f)
            actor[0x10EB] |= 1;
        else
            actor[0x10EB] |= 2;
        fn_8010F9EC(actor, 8);
        p->timer = 0;
        p->value = 0.0f;
        p->ready = 0;
        p->flag = 0;
        p->state++;
        p->phase = 0;
        /* Fall through to the active state. */
    case 1:
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (p->ready != 0 && p->phase == 0) {
            if (fn_8019D630() & 0x80) {
                if (fn_8019D630() & 1)
                    fn_80129D10(0, 0x24);
                else
                    fn_80129D10(0, 0x25);
            }
            *(float *)(actor + 0x10EC) = 120.0f;
            p->phase++;
        }
        if (fn_800E36CC(actor)) {
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                if (actor[0x7E7] != 0)
                    fn_800FE8D8(actor, 1, 15, 0, 1);
                else {
                    fn_8019D93C(actor);
                    fn_800FE8C0(actor, 1, 5);
                }
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        if (fn_800FE750(actor, lbl_80227220[0x10], lbl_80227220[0x11]))
            fn_800DD9A0(actor, lbl_80226D00);
        result = fn_800FE750(actor, 0, lbl_80227220[0x11]);
        if (result) {
            fn_8010FB48(actor, 8);
        } else {
            effect = *(unsigned char **)(actor + 0x106C);
            if (effect) {
                if (fn_800C3358(effect, 0x163))
                    fn_8019CAC0(effect);
                *(int *)(actor + 0x106C) = result;
            }
        }
        if (*(float *)(actor + 0x10EC) > 0.0f)
            *(float *)(actor + 0x10EC) -= step;
        break;
    }
}

void fn_80102F20(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_800FFF8C(void *);
    extern void fn_800FF638(void *, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;
    if (lbl_8026E954[0] & 0x04010001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x08020002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (fn_800FFF8C(actor))
        return;
    if (bytes[0x92] > 1) {
        if (lbl_8026E954[0] & 0x400)
            bytes[0x10E8] = 1;
        else
            bytes[0x10E8] = 0;
    }
    if (bytes[0x92] == 5) {
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f && bytes[0x7E7] == 0) {
            fn_800FE8C0(actor, 1, 15);
            return;
        }
        if (bytes[0x796] == 0 && (lbl_8026E940[6] & 0x400) &&
            (lbl_8026E940[5] & 0x0C040004) && bytes[0x7E7] == 0 &&
            !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
            if ((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x10) && bytes[0x10E4] != 0)
                fn_800FE8C0(actor, 1, 10);
            else
                fn_800FE8C0(actor, 1, 7);
            return;
        } else if (bytes[0x7E7] == 0 && (lbl_8026E954[0] & 0x03080008) && bytes[0x796] != 0) {
            fn_80101DDC(actor);
            return;
        }
    }
    if (*(int *)(lbl_803381B0 + 0xA88) >= 0) {
        if ((lbl_8026E940[6] & 0x800) && (lbl_8026E940[5] & 0x0C040004) && bytes[0x7E7] == 0 &&
            !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f)) {
            bytes[0x10EB] = 0;
            *(float *)(bytes + 0x10EC) = 0.0f;
            fn_800FE8C0(actor, 1, 9);
            return;
        }
        if ((lbl_8026E940[6] & 0x100) && !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
            if (bytes[0x7E7] == 0) {
                if ((lbl_8026E940[5] & 0x0C040004) &&
                    (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                    *(float *)(bytes + 0x2D4) = 0.0f;
                    fn_800FE8C0(actor, 1, 12);
                } else {
                    fn_800FF638(actor, 0);
                }
                return;
            } else {
                if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                    (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7))
                    fn_800FF638(actor, 1);
            }
        }
    }
    if (bytes[0x796] != 0 && ((lbl_8026E940[6] & 0x400) ||
        ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) && (lbl_8026E940[5] & 0x400)))) {
        if ((lbl_8026E940[5] & 0x0C040004) && bytes[0x7E7] == 0 &&
            !(*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f))
            return;
        if (lbl_803381B0[0x5244E] > 1) {
            fn_800FE8C0(actor, 1, 24);
            return;
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xA70) & 0x08000010) != 0x08000000 &&
            *(float *)(bytes + 0x10D8) <= 0.0f)
            *(unsigned short *)(bytes + 0x10D4) = 0;
        if ((!(*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) || bytes[0x10E4] == 0) && bytes[0x7E7] != 0)
            *(unsigned short *)(bytes + 0x10D4) = 0;
        if (lbl_803381B0[0xED] != 255) {
            if (bytes[0x7E7] != 0) {
                if (*(unsigned short *)(bytes + 0x10D4) > lbl_803381B0[0xED] + 4)
                    return;
            } else {
                if (*(unsigned short *)(bytes + 0x10D4) > lbl_803381B0[0xED])
                    return;
            }
        }
        if ((((*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x200) && bytes[0x10E4] != 0) || bytes[0x7E7] == 0) &&
            lbl_803381B0[0xED] != 0 && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 4);
            return;
        }
        if (bytes[0x91] != 4 && (!(lbl_8026E940[5] & 0x800) || (lbl_8026E940[6] & 0x400)))
            fn_800FE8C0(actor, 1, 4);
    }
}

void fn_80103408(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8010FE0C(unsigned char *, int);
    extern void fn_8010FF68(unsigned char *, int);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800C3358(void *, unsigned short);
    extern void fn_8019D93C(unsigned char *);
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80226E18[];
    typedef struct {
        unsigned char pad0[0x92];
        unsigned char state;
        unsigned char pad93[0x796 - 0x93];
        unsigned char ready;
        unsigned char pad797[0x10D4 - 0x797];
        short timer;
    } ResetFields;
    ResetFields *p = (ResetFields *)actor;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    float step = delta * *(float *)(actor + 0x1100);

    *(unsigned int *)(actor + 0x8C) |= 0x800;

    switch (p->state) {
    case 0:
        if (lbl_8026E954[0] & 0x04010001)
            *(float *)(actor + 0x2EC) = 3.1415927f;
        else if (lbl_8026E954[0] & 0x08020002)
            *(float *)(actor + 0x2EC) = 0.0f;
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        fn_80129D10(0, 0x4D);
        fn_800E348C(actor, 0x21, 0, 0x10, 0);
        *(float *)(actor + 0x64) = *(float *)(actor + 0x2D4) + 5.0f;
        p->ready = p->timer = 0;
        p->state++;
        /* Fall through. */
    case 1:
        *(float *)(actor + 0x7EC) = step * 1.8f;
        if (fn_800E36CC(actor)) {
            fn_80129D10(0, 0x28);
            p->state++;
        }
        break;
    case 2:
        fn_8010FE0C(actor, 8);
        fn_800E348C(actor, 0x22, 0, 0x10, 1);
        *(float *)(actor + 0x10F0) = 0.0f;
        *(float *)(actor + 0xA8) = 0.0f;
        p->state++;
        /* Fall through. */
    case 3: {
        unsigned char *spawned3;
        fn_8010FF68(actor, 8);
        *(float *)(actor + 0xA8) += delta;
        if (*(float *)(actor + 0xA8) >= 3.0f) {
            if (!(*(unsigned int *)(actor + 0x174) & 0x80)) {
                spawned3 = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 0x13);
                if (spawned3) {
                    *(unsigned int *)(spawned3 + 0xD0) |= 0x2000;
                    if (*(float *)(actor + 0x2EC) == 3.1415927f)
                        *(unsigned int *)(spawned3 + 0xD0) |= 4;
                    *(float *)(spawned3 + 0x98) = 0.6f;
                    *(float *)(spawned3 + 0x5C) = 1.5f;
                    *(float *)(spawned3 + 0x9C) = 0.04f;
                }
            }
            *(float *)(actor + 0xA8) = 0.0f;
        }
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80226E18);
        else
            p->state = 4;
        fn_800FE808(actor, step * 20.0f, *(float *)(actor + 0x70));
        *(float *)(actor + 0x7EC) = step * 1.8f;
        if (fn_800E36CC(actor)) {
            if (actor[0x10E8] == 1) {
                p->state = 6;
                *(float *)(actor + 0xA4) = 0.0f;
            } else
                p->state = 4;
        }
        break;
    }
    case 4: {
        unsigned char *effect;
        fn_800E348C(actor, 0x23, 0, 0x10, 2);
        effect = *(unsigned char **)(actor + 0x1070);
        if (effect) {
            if (fn_800C3358(effect, 0x163))
                fn_8019CAC0(effect);
            *(void **)(actor + 0x1070) = 0;
        }
        p->state++;
        /* Fall through. */
    }
    case 5:
        *(float *)(actor + 0x7EC) += step * 0.7f;
        if (fn_800E36CC(actor)) {
            fn_8019D93C(actor);
            fn_800FE8C0(actor, 1, 5);
        }
        break;
    case 6: {
        unsigned char *spawned6;
        fn_8010FF68(actor, 8);
        fn_800E36CC(actor);
        *(float *)(actor + 0xA8) += delta;
        if (*(float *)(actor + 0xA8) >= 3.0f) {
            if (!(*(unsigned int *)(actor + 0x174) & 0x80)) {
                spawned6 = fn_800C503C(0x128, 1, *(void **)(actor + 0x84), 0x13);
                if (spawned6) {
                    *(unsigned int *)(spawned6 + 0xD0) |= 0x2000;
                    if (*(float *)(actor + 0x2EC) == 3.1415927f)
                        *(unsigned int *)(spawned6 + 0xD0) |= 4;
                    *(float *)(spawned6 + 0x98) = 0.6f;
                    *(float *)(spawned6 + 0x5C) = 1.5f;
                    *(float *)(spawned6 + 0x9C) = 0.04f;
                }
            }
            *(float *)(actor + 0xA8) = 0.0f;
        }
        if (actor[0x796] == 0)
            fn_800DD9A0(actor, lbl_80226E18);
        else
            p->state = 4;
        *(float *)(actor + 0xA4) += delta;
        if (*(float *)(actor + 0xA4) >= 6.0f)
            p->state = 4;
        if (actor[0x10E8] == 0)
            p->state = 4;
        fn_800FE808(actor, step * 20.0f, *(float *)(actor + 0x70));
        *(float *)(actor + 0x7EC) = step * 1.8f;
        break;
    }
    }
}

void fn_801038C4(void *actor) {
}

void fn_801038C8(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern void fn_800FE634(void *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800E9668(void *, float *);
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[0x2A];
        unsigned char state;
        unsigned char pad93[0x241];
        float floor;
        unsigned char pad2D8[0x4BE];
        unsigned char ready;
        unsigned char pad797[0x11];
        unsigned int flags7a8;
        unsigned char pad7AC[0x3B];
        unsigned char air;
        unsigned int flags7e8;
        float velocity;
        float value7f0;
        unsigned char pad7F4[0x3C];
        unsigned char value830;
        unsigned char pad831[0x8A1];
        short value10d2;
        short value10d4;
        unsigned char pad10D6[0x2];
        float value10d8;
        unsigned char pad10DC[0x20];
        short value10fc;
        short value10fe;
        unsigned char pad1100[0x17A0];
        float value28a0;
        short value28a4;
        unsigned char value28a6;
        unsigned char value28a7;
        unsigned char pad28A8[0x4E];
        short value28f6;
    } Action;
    Action *p = (Action *)actor;
    unsigned char *context;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    switch (p->state) {
    case 0:
        fn_800E348C(actor, 0x47, 0, 0x10, 2);
        fn_80129D10(0, 0x17);
        fn_800FE634(actor, 0);
        p->flags7e8 = 0;
        p->air = 0;
        p->value7f0 = 0.0f;
        p->value10fc = 0;
        p->velocity = 0.0f;
        p->value830 = 0;
        p->value28f6 = 1;
        p->value10fe = 0;
        p->value10d2 = 0;
        p->value28a6 = 0;
        p->value10d4 = 0;
        p->value28a7 = 0;
        p->value10d8 = 0.0f;
        p->value28a4 = 0;
        p->value28a0 = 1.0f;
        context = lbl_803381B0;
        *(unsigned int *)(context + 0xA78) &= ~0x40000000U;
        *(unsigned int *)(context + 0xA80) &= ~0x10000000U;
        p->flags7a8 &= ~0x10U;
        p->state++;
        p->ready = 0;
        p->value830 = 0;
        p->velocity = 0.0f;
        /* Fall through to the active state. */
    case 1:
        if (p->height > p->floor + 20.0f && p->air == 0)
            p->air |= 1;
        if (fn_800E36CC(actor)) {
            if (p->height > p->floor + 20.0f) {
                if (p->air == 0)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                if (p->air != 0)
                    fn_800FE8D8(actor, 1, 15, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        p->velocity += step * (p->velocity > 0.0f ? 1.4f : 0.7f);
        break;
    }
}

void fn_80103AD0(void *actor)
{
    extern unsigned int lbl_8026E958[];
    extern int fn_800FFF8C(void *actor);
    extern int fn_80100D68(void *actor);
    extern int fn_80105D04(void *actor);
    extern int fn_8010AF28(unsigned char *actor);
    extern void fn_800FF638(void *actor, int mode);
    unsigned char *bytes = actor;

    if (fn_800FFF8C(actor))
        return;
    if (fn_80100D68(actor))
        return;
    if (fn_80105D04(actor))
        return;
    if (fn_8010AF28(bytes))
        return;
    if (!(lbl_8026E958[0] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        fn_800FF638(actor, 0);
    } else {
        if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
            (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7))
            fn_800FF638(actor, 1);
    }
}

void fn_80103BAC(unsigned char *actor)
{
    extern unsigned int lbl_8026E954[];
    extern void fn_800F9D48(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void fn_800DD14C(void *, float *, float *, unsigned int *, int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80104FE0(void *);
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[8];
        float heading;
        unsigned char pad74[0x18];
        unsigned int flags8c;
        unsigned char pad90[2];
        unsigned char state;
        unsigned char pad93[0x241];
        float floor;
        unsigned char pad2d8[0x14];
        float angle;
        unsigned char pad2f0[0x4a6];
        unsigned char ready;
        unsigned char pad797[0x11];
        unsigned int flags;
        unsigned char pad7ac[4];
        float initialHeight;
        unsigned char pad7b4[0x33];
        unsigned char air;
        unsigned int airFlags;
        float velocity;
        float speed;
        unsigned char pad7f4[0x908];
        short value10fc;
        short value10fe;
        float scale;
    } Action;
    Action *p = (Action *)actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * p->scale;
    float vector[3];
    unsigned int hitFlags;
    p->heading = p->angle;
    switch (p->state) {
    case 0:
        fn_800E348C(actor, 5, 0, 0, 4);
        p->speed = 0.0f;
        p->value10fc = 0;
        p->value10fe = 0;
        p->initialHeight = p->height;
        p->flags |= 0x40;
        p->airFlags = 0x80000000;
        p->velocity = -1.8f;
        p->air = 1;
        fn_800F9D48(actor);
        p->ready = 0;
        fn_80129D10(0, 0x13);
        fn_80129D10(0, 0x5B);
        vector[0] = 0.0f;
        vector[1] = -70.0f;
        vector[2] = 0.0f;
        fn_800DD14C(actor, vector, &p->floor, &hitFlags, 0);
        p->state++;
    case 1:
        fn_800E36CC(actor);
        if (lbl_8026E954[0] & 0x10001)
            p->angle = 3.1415927f;
        else if (lbl_8026E954[0] & 0x20002)
            p->angle = 0.0f;
        if (lbl_8026E954[0] & 0x30003)
            p->speed += step * 0.42f;
        if (p->speed > 4.5f)
            p->speed = 4.5f;
        fn_800FE808(actor, p->speed * step, p->angle);
        if (p->flags & 0x40) {
            vector[0] = 0.0f;
            vector[1] = -70.0f;
            vector[2] = 0.0f;
            fn_800DD14C(actor, vector, &p->floor, &hitFlags, 0);
        }
        if (p->initialHeight - 70.0f >= p->height && !(p->flags8c & 0x400000))
            p->flags &= ~0x40;
        if (fn_80104FE0(actor))
            break;
        if (p->height <= p->floor && p->air == 0 && p->velocity <= 0.0f) {
            if (!(p->flags & 0x40)) {
                fn_80129D10(0, 0x5A);
                fn_800FE8C0(actor, 1, 5);
            }
        } else {
            float acceleration = p->velocity > 0.0f ? 1.4f : 0.7f;
            acceleration = step * acceleration + p->velocity;
            p->velocity = acceleration;
        }
        break;
    }
}

void fn_80103E8C(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E954[];
    extern unsigned int lbl_8026E958[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(bytes + 0x1100);
    if (bytes[0x92] <= 1)
        return;
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if (lbl_8026E954[0] & 0x10001) {
        *(float *)(bytes + 0x2EC) = 3.1415927f;
        *(float *)(bytes + 0x7F0) = step * 0.8f;
        if ((*(int *)(bytes + 0x7E8) & 0x1000000) &&
            (*(unsigned int *)(bytes + 0x7E8) & 1))
            *(float *)(bytes + 0x7F0) = step * 5.0f;
    } else if (lbl_8026E954[0] & 0x20002) {
        *(float *)(bytes + 0x2EC) = 0.0f;
        *(float *)(bytes + 0x7F0) = step * 0.8f;
        if ((*(int *)(bytes + 0x7E8) & 0x2000000) &&
            (*(unsigned int *)(bytes + 0x7E8) & 1))
            *(float *)(bytes + 0x7F0) = step * 5.0f;
    }
    if (!(lbl_8026E958[0] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        fn_800FF638(actor, 0);
    } else {
        if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
            (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7))
            fn_800FF638(actor, 1);
    }
}

void fn_80104020(unsigned char *actor)
{
    extern unsigned int lbl_8026E940[];
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800FE808(void *, float, float);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern int fn_80104FE0(void *);
    extern const float lbl_8020328C[], lbl_80203294[];
    extern const float lbl_80203298[], lbl_8020329C[], lbl_802032A0[];
    extern const float lbl_802032A4[], lbl_802032A8[], lbl_802032AC[];
    extern const float lbl_802032B0[], lbl_802032B4[], lbl_802032B8[];
    extern const float lbl_802032BC[], lbl_802032C0[];
    typedef struct { unsigned int words[14]; } Parameters;
    extern const Parameters lbl_80226EC0;
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[0x8];
        float angle;
        unsigned char pad74[0x1E];
        unsigned char state;
        unsigned char mode;
        unsigned char pad94[0x8];
        short count;
        unsigned char pad9E[0x6];
        float timer;
        float interval;
        unsigned char padAC[0x228];
        float floor;
        unsigned char pad2D8[0x14];
        float direction;
        unsigned char pad2F0[0x4A4];
        unsigned char owner;
        unsigned char pad795[0x1];
        unsigned char flag796;
        unsigned char pad797[0x50];
        unsigned char air;
        unsigned int flags;
        float velocity;
        float speed;
        unsigned char pad7F4[0x8DE];
        short countD2;
        short countD4;
        unsigned char pad10D6[0xE];
        unsigned char flagE4;
        unsigned char pad10E5[0x17];
        short countFC;
        short countFE;
        float scale;
    } Action;
    Action *p = (Action *)actor;
    float time = *(float *)(lbl_803381B0 + 0x52484);
    float step = time * p->scale;
    int id;
    unsigned char *effect;
    if (p->state <= 4)
        p->angle = p->direction;
    switch (p->state) {
    case 0:
        if (lbl_8026E940[5] & 0x30003) {
            fn_800E348C(actor, 0x32, 0, 0, 3);
            {
                float value = (lbl_8026E940[5] & 0x10001) ? lbl_8020328C[0] : 0.0f;
                /* Keep the direction stores together before setting the mode. */
                do {
                    p->angle = p->direction = value;
                } while (0);
                p->mode = 1;
            }
        } else {
            fn_800E348C(actor, 0x2F, 0, 0, 3);
            p->mode = 0;
        }
        fn_80129D10(0, 2);
        p->flag796 = p->countD4 = p->countD2 = p->countFE = p->countFC = 0;
        if (*(signed char *)(lbl_803381B0 + 0x160) == 6) id = 0xF9;
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 7) id = 7;
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 8) id = 3;
        else id = 9;
        effect = fn_800F47C8(-1, 7, id, 0, 0.0f, 255,
                            0.0f, lbl_80203294[0], 0.0f, 0x202, p->owner);
        if (effect) fn_800EA618(effect + 0x250, actor, 1);
        p->state++;
        /* Fall through. */
    case 1:
        if (fn_800E36CC(actor)) p->state++;
        break;
    case 2:
        fn_80129D10(0, 0x3A);
        if (p->mode) {
            fn_800E348C(actor, 0x33, 0, 5, 2);
            p->flags |= 1;
        } else {
            fn_800E348C(actor, 0x30, 0, 5, 2);
            p->flags &= ~1;
        }
        p->velocity = lbl_80203298[0];
        p->velocity += lbl_8020329C[0];
        p->air = 1;
        p->timer = lbl_802032A0[0];
        p->interval = 0.0f;
        p->count = 0;
        p->state++;
        /* Fall through. */
    case 3:
        if (fn_800E36CC(actor)) fn_80129D10(0, 0x3A);
        if (p->velocity <= 0.0f) p->state++;
        {
            if (p->timer > 0.0f && p->velocity > 0.0f)
                p->velocity += step * lbl_802032A4[0];
            else
                p->velocity += step * lbl_802032A8[0];
        }
        if (p->flags & 1)
            fn_800FE808(actor, p->velocity * step, p->direction);
        if (p->timer >= 0.0f)
            p->timer = fn_800E9F74(p->timer - time, 2);
        p->interval += time;
        if (p->interval >= lbl_802032AC[0] && p->count <= 11) {
            Parameters parameters = lbl_80226EC0;
            if (p->count > 10) parameters.words[10] |= 0x800;
            fn_800DD9A0(actor, &parameters);
            p->interval = 0.0f;
            p->count += 1;
        }
        if (p->flagE4 == 0) {
            if (p->height > p->floor + lbl_802032B0[0]) {
                if (p->air == 0) fn_800FE8C0(actor, 1, 15);
                else fn_800FE8D8(actor, 1, 15, 0, 1);
            } else if (p->air) fn_800FE8D8(actor, 1, 15, 0, 1);
            else fn_800FE8C0(actor, 1, 0);
        }
        break;
    case 4:
        if (p->mode) fn_800E348C(actor, 0x34, 0, 0, 3);
        else fn_800E348C(actor, 0x31, 0, 0, 3);
        p->speed = 0.0f;
        p->state++;
        /* Fall through. */
    case 5:
    case 6:
    case 7:
        if (p->state == 6) {
            fn_800E348C(actor, 5, 0, 0, 4);
            p->state = 7;
        } else if (fn_800E36CC(actor) && p->state == 5) p->state = 6;
        p->angle += fn_800E93E8(p->angle, p->direction, step * lbl_802032B4[0]);
        while (p->angle >= lbl_8020328C[0]) p->angle -= lbl_802032B8[0];
        while (p->angle <= lbl_802032BC[0]) p->angle += lbl_802032B8[0];
        fn_800FE808(actor, p->speed * step, p->direction);
        if (fn_80104FE0(actor)) break;
        if (p->height <= p->floor && p->air == 0 && p->velocity <= 0.0f) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 1);
            break;
        }
        if (p->state == 5) p->velocity = step * lbl_802032C0[0];
        else p->velocity += step * lbl_802032A4[0];
        break;
    }
}

void fn_801046BC(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;

    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if (!(lbl_8026E940[6] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E940[5] & 0x0C040004) &&
            (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
            *(float *)(bytes + 0x2D4) = 0.0f;
            fn_800FE8C0(actor, 1, 12);
        } else {
            fn_800FF638(actor, 0);
        }
    } else {
        if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
            return;
        if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
            return;
        fn_800FF638(actor, 1);
    }
}

void fn_801047E4(void *actor)
{
    extern int fn_800E36CC(unsigned char *);
    extern int fn_80129D10(int, int);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern int fn_80005378(int, int, float);
    extern float fn_800E9F74(float, int);
    extern unsigned char lbl_80226EF8[];
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        float depth;
        unsigned char pad6C[0x4];
        float angle;
        unsigned char pad74[0x1E];
        unsigned char state;
        unsigned char timer;
        unsigned char pad94[0x10];
        float frame;
        float duration;
        unsigned char padAC[0x228];
        float floor;
        unsigned char pad2D8[0x14];
        float direction;
        unsigned char pad2F0[0x4A4];
        unsigned char owner;
        unsigned char pad795[0x1];
        unsigned char flag796;
        unsigned char pad797[0x50];
        unsigned char air;
        unsigned char pad7E8[0x4];
        float velocity;
        unsigned char pad7F0[0x8E2];
        short countD2;
        short countD4;
        unsigned char pad10D6[0xE];
        unsigned char flagE4;
        unsigned char pad10E5[0x13];
        float initialHeight;
        short countFC;
        short countFE;
    } Action;
    Action *p = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484);
    int id;
    unsigned char *effect;
    p->angle = p->direction;
    switch (p->state) {
    case 0:
        fn_800E348C(actor, 0x35, 0, 0, 0);
        fn_80129D10(0, 0x2D);
        fn_80129D10(0, 0x4A);
        p->countFC = 0;
        p->countFE = 0;
        p->initialHeight = p->height;
        p->countD2 = 0;
        p->countD4 = 0;
        p->frame = 10.0f;
        p->flag796 = 0;
        p->duration = 30.0f;
        p->state++;
        p->timer = 0;
        /* Fall through. */
    case 1:
        fn_800E36CC(actor);
        if (p->timer == 2) {
            if (*(signed char *)(lbl_803381B0 + 0x160) == 6) id = 0xFA;
            else if (*(signed char *)(lbl_803381B0 + 0x160) == 7) id = 0xE;
            else if (*(signed char *)(lbl_803381B0 + 0x160) == 8) id = 4;
            else id = 0xB;
            effect = fn_800F47C8(-1, 7, id, 0, 0.0f, 255,
                                0.0f, -100.0f, 0.0f, 0x202, p->owner);
            if (effect) fn_800EA618(effect + 0x250, p, 1);
        }
        p->timer++;
        if (p->timer > 2) p->timer = 3;
        p->frame += step;
        if (p->frame >= 2.0f) {
            fn_800DD9A0(p, lbl_80226EF8);
            p->frame = 0.0f;
        }
        if (p->height <= p->floor && p->air == 0 && p->velocity <= 0.0f)
            p->state++;
        else
            p->velocity = -80.0f;
        if (p->height > p->floor + 20.0f && p->air == 0)
            p->air |= 1;
        if (p->flagE4 == 0) {
            if (p->height > p->floor + 20.0f) {
                if (p->air == 0) fn_800FE8C0(p, 1, 15);
                else fn_800FE8D8(p, 1, 15, 0, 1);
            } else if (p->air) fn_800FE8D8(p, 1, 15, 0, 1);
            else fn_800FE8C0(p, 1, 0);
        }
        break;
    case 2:
        fn_800E348C(actor, 0x36, 0, 0, 2);
        fn_80129D10(0, 0x96);
        fn_80129D10(0, 0x97);
        p->frame = 0.0f;
        if (*(signed char *)(lbl_803381B0 + 0x160) == 6) id = 0xFB;
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 7) id = 0xF;
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 8) id = 5;
        else id = 0xA;
        fn_800F47C8(-1, 0x40007, id, 0, 0.0f, 255,
                    0.0f, p->height, p->depth, 0x202, 0);
        p->state++;
        /* Fall through. */
    case 3:
        fn_800E36CC(actor);
        if (p->frame == 3.0f)
            fn_80005378(2, (short)p->duration, 20.0f);
        p->frame = fn_800E9F74(p->frame + step, 2);
        if (p->frame >= 30.0f) fn_800FE8C0(p, 1, 0);
        break;
    }
}

void fn_80104C00(void *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned int lbl_8026E940[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(bytes + 0x1100);

    if (lbl_8026E954[0] & 0x10001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x20002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (lbl_8026E940[5] & 0x30003)
        *(float *)(bytes + 0x7F0) += step * 0.42f;
    if (*(float *)(bytes + 0x7F0) > 4.5f)
        *(float *)(bytes + 0x7F0) = 4.5f;
    if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
        fn_80105D04(actor) || fn_8010AF28(bytes))
        return;
    if (!(lbl_8026E940[6] & 0x100))
        return;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
        return;
    if (bytes[0x7E7] == 0) {
        fn_800FF638(actor, 0);
    } else {
        if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
            return;
        if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
            return;
        fn_800FF638(actor, 1);
    }
}

void fn_80104D78(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE808(void *, float, float);
    extern int fn_80104FE0(void *);
    extern int fn_80129D10(int, int);
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    *(float *)(actor + 0x70) += fn_800E93E8(
        *(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 5, 0, 0, 4);
        if (actor[0x93] != 0) {
            *(float *)(actor + 0x7EC) = step * 0.9f;
            *(float *)(actor + 0x7F0) = 0.0f;
        } else {
            *(float *)(actor + 0x7EC) = step * 0.9f;
            *(float *)(actor + 0x7EC) += (float)*(short *)(actor + 0x10FE) * 1.2f * step;
            *(float *)(actor + 0x7F0) = step;
            if (*(short *)(actor + 0x10FE) != 0)
                *(float *)(actor + 0x7F0) = (float)*(short *)(actor + 0x10FE) * 2.0f * step + step;
            actor[0x7E7] = 1;
            *(unsigned int *)(actor + 0x7E8) = 0x80000000;
        }
        actor[0x796] = 0;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x2EC));
        if (fn_80104FE0(actor))
            break;
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= 0.0f) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 1);
        } else {
            *(float *)(actor + 0x7EC) += step * (*(float *)(actor + 0x7EC) > 0.0f ? 1.4f : 0.7f);
        }
        break;
    }
}

int fn_80104FE0(void *actor)
{
    extern void fn_800F9D48(void *actor);
    unsigned char *context = lbl_803381B0;
    float scale = *(float *)(context + 0x52484);
    if ((*(unsigned int *)(context + 0xAA4) & 0x00800000) &&
        *(float *)((unsigned char *)actor + 0x7EC) < scale * 5.0f &&
        (*(unsigned int *)(context + 0xF4) & 0x40)) {
        fn_800F9D48(actor);
        fn_800FE8C0(actor, 1, 14);
        return 1;
    }
    return 0;
}

int fn_80105064(void *actor)
{
    unsigned char *bytes = actor;
    if (!(*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x80) ||
        (*(unsigned int *)(bytes + 0x7E8) & 0x800) ||
        bytes[0x10E4] == 0)
        return 0;
    if ((*(unsigned int *)(bytes + 0x90) & 0xFFFF0000) == 0x01100000 &&
        bytes[0x92] != 3)
        return 0;
    fn_800FE8C0(actor, 1, 16);
    if (*(unsigned int *)(bytes + 0x7E8) & 0x200)
        bytes[0x93] = 1;
    return 1;
}

void fn_80105108(void *actor)
{
    extern unsigned int lbl_8026E954[];
    extern unsigned int lbl_8026E958[];
    extern unsigned int lbl_8026E940[];
    extern int fn_800FFF8C(void *);
    extern int fn_80100D68(void *);
    extern int fn_80105D04(void *);
    extern int fn_8010AF28(unsigned char *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;

    if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x00800000) {
        fn_800FE8C0(actor, 1, 20);
        return;
    }
    if (bytes[0x92] == 3 || bytes[0x92] == 1) {
        if (fn_800FFF8C(actor) || fn_80100D68(actor))
            return;
        if (!(lbl_8026E958[0] & 0x100))
            return;
        if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
            return;
        if (bytes[0x7E7] == 0) {
            fn_800FF638(actor, 0);
        } else {
            if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
                return;
            if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
                return;
            fn_800FF638(actor, 1);
        }
    } else if (bytes[0x92] > 5) {
        if (lbl_8026E954[0] & 0x10001)
            *(float *)(bytes + 0x2EC) = 3.1415927f;
        else if (lbl_8026E954[0] & 0x20002)
            *(float *)(bytes + 0x2EC) = 0.0f;
        if (*(float *)(bytes + 0x64) > *(float *)(bytes + 0x2D4) + 20.0f && bytes[0x7E7] == 0) {
            fn_800FE8C0(actor, 1, 15);
            return;
        }
        if (*(int *)(lbl_803381B0 + 0xA88) < 0) {
            fn_800FE8C0(actor, 1, 5);
            return;
        }
        if (fn_800FFF8C(actor) || fn_80100D68(actor) ||
            fn_80105D04(actor) || fn_8010AF28(bytes))
            return;
        if (lbl_8026E940[5] & 0x30003) {
            fn_800FE8C0(actor, 1, 1);
            return;
        }
        if (!(lbl_8026E940[6] & 0x100))
            return;
        if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
            return;
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
        } else {
            if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
                return;
            if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
                return;
            fn_800FF638(actor, 1);
        }
    }
}

void fn_801053C0(unsigned char *actor)
{
    extern int fn_80129D10(int, int);
    extern int fn_800E36CC(unsigned char *);
    extern int fn_800C3358(void *, unsigned short);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern void fn_8010FF68(unsigned char *, int);
    extern void fn_800FE808(void *, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern float fn_800E9F74(float, int);
    extern float fn_800E93E8(float, float, float);
    extern unsigned int lbl_8026E954[];
    extern unsigned char lbl_80226E50[];
    extern const float lbl_80203334[], lbl_80203338[], lbl_8020333C[];
    extern const float lbl_80203340[], lbl_80203344[], lbl_80203348[];
    extern const float lbl_8020334C[], lbl_80203350[], lbl_80203354[];
    extern const float lbl_80203358[], lbl_8020335C[], lbl_80203360[];
    extern const float lbl_80203364[], lbl_80203368[], lbl_8020336C[];
    extern const float lbl_80203370[], lbl_80203374[], lbl_80203378[];
    extern const float lbl_8020337C[], lbl_80203380[], lbl_80203384[];
    extern const float lbl_80203388[], lbl_8020338C[], lbl_80203390[];
    extern const float lbl_80203394[], lbl_80203398[];
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[8];
        float angle;
        unsigned char pad74[0x10];
        void *position;
        unsigned char pad88[8];
        unsigned char action0, action1, state, substate;
        unsigned char pad94[0x10];
        float timer;
        unsigned char padA8[4];
        float frame;
        unsigned char padB0[0xC4];
        unsigned int flags174;
        unsigned char pad178[0x15C];
        float floor;
        unsigned char pad2D8[0x14];
        float direction;
        unsigned char pad2F0[0x4A6];
        unsigned char contact;
        unsigned char pad797[0x19];
        float heading;
        unsigned char pad7B4[0x33];
        unsigned char air;
        unsigned int flags;
        float velocity, speed;
        unsigned char pad7F4[0x850];
        unsigned char *effect1044;
        unsigned char pad1048[0x28];
        unsigned char *effect1070;
        unsigned char pad1074[0x5E];
        short countD2, countD4;
        unsigned char pad10D6[0xE];
        unsigned char flagE4;
        unsigned char pad10E5[0xB];
        float valueF0;
        unsigned char pad10F4[8];
        short countFC, countFE;
        float scale;
        unsigned char pad1104[8];
        int value110C;
    } Action53;
    typedef struct { int mode; unsigned char action0, action1, state, substate; } Link53;
    Action53 *p = (Action53 *)actor;
    unsigned char *effect;
    float time = *(float *)(lbl_803381B0 + 0x52484);
    float step = time * p->scale;
    switch (p->state) {
    case 0:
        fn_80129D10(0, 0x10);
        fn_80129D10(0, 0x41);
        fn_800E348C(actor, 0x27, 0, 0, 1);
        p->countFC = 0;
        p->contact = 0;
        p->countFE = 0;
        p->countD2 = 0;
        p->countD4 = 0;
        if (lbl_8026E954[0] & 0x04000000) p->direction = lbl_80203334[0];
        else if (lbl_8026E954[0] & 0x08000000) p->direction = lbl_80203338[0];
        p->angle = p->direction;
        p->frame = lbl_80203338[0];
        p->timer = lbl_8020333C[0];
        if (p->flags & 0x400) p->flags |= 0x800;
        p->flags |= 0x400;
        if (p->flags & 0x800) p->flags |= 0x200;
        p->speed = lbl_8020333C[0];
        effect = fn_800C503C(0x124, 1, p->position, 1);
        if (effect) {
            *(unsigned int *)(effect + 0xD0) |= 0x2000;
            *(float *)(effect + 0xC4) = lbl_80203340[0];
            if (p->direction == lbl_80203334[0]) *(unsigned int *)(effect + 0xD0) |= 4;
            *(float *)(effect + 0x74) = lbl_80203344[0];
            *(float *)(effect + 0x98) = lbl_80203348[0];
        }
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) ||
            (p->flagE4 && (p->countD2 & 3) == 3)) {
            effect = p->effect1070;
            if (effect && fn_800C3358(effect, 0x163)) fn_8019CAC0(effect);
            effect = fn_800C503C(0x163, 0x2D, p->position, 0x13);
            if (effect) {
                Link53 *link;
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                *(float *)(effect + 0x98) = lbl_8020334C[0];
                *(float *)(effect + 0x9C) = lbl_80203350[0];
                *(float *)(effect + 0x238) = lbl_80203354[0];
                *(short *)(effect + 0xD4) = -1;
                link = (Link53 *)(effect + 0x114);
                link->mode = 1;
                link->action0 = p->action0;
                link->action1 = p->action1;
                link->state = p->state;
                link->substate = p->substate;
            }
            p->effect1070 = effect;
        }
        if (p->value110C) {
            effect = p->effect1044;
            if (effect) fn_8019CAC0(effect);
            if (lbl_803381B0[0x52452] > 1) effect = fn_800C503C(0x112, 0x2D, p->position, 0x13);
            else effect = fn_800C503C(0x10F, 0x2D, p->position, 0x13);
            if (effect) {
                Link53 *link;
                unsigned char *context = lbl_803381B0;
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                link = (Link53 *)(effect + 0x114);
                if (context[0x52452] > 1) *(float *)(effect + 0x98) = lbl_80203358[0];
                else *(float *)(effect + 0x98) = lbl_8020335C[0];
                *(float *)(effect + 0x9C) = lbl_80203350[0];
                if (p->direction == lbl_80203334[0]) {
                    *(float *)(effect + 0x7C) = lbl_80203360[0];
                    *(float *)(effect + 0x230) = lbl_80203364[0];
                    *(unsigned int *)(effect + 0xD0) |= 4;
                } else {
                    *(float *)(effect + 0x7C) = lbl_80203368[0];
                    *(float *)(effect + 0x230) = lbl_8020336C[0];
                }
                *(float *)(effect + 0x234) = lbl_80203364[0];
                *(float *)(effect + 0x238) = lbl_80203354[0];
                *(short *)(effect + 0xD4) = -1;
                link->mode = 1;
                link->action0 = p->action0;
                link->action1 = p->action1;
                link->state = p->state;
                link->substate = p->substate;
            }
            p->effect1044 = effect;
        }
        p->valueF0 = lbl_80203338[0];
        p->state++;
        /* Fall through. */
    case 1:
        p->speed += p->speed;
        p->angle = p->direction;
        if (p->speed > lbl_80203370[0]) p->speed = lbl_80203370[0];
        if (p->flags174 & 0x20) p->speed = lbl_8020333C[0];
        fn_800FE808(actor, p->speed * step, p->angle);
        if (p->flags174 & 0x20) p->velocity = lbl_80203374[0];
        else p->velocity = lbl_80203378[0];
        fn_800E36CC(actor);
        fn_8010FF68(actor, 8);
        if (!(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)) {
            effect = p->effect1070;
            if (effect) {
                if (fn_800C3358(effect, 0x163)) fn_8019CAC0(effect);
                p->effect1070 = 0;
            }
        }
        if (p->frame >= lbl_8020337C[0] && p->contact == 0) fn_800DD9A0(actor, lbl_80226E50);
        p->frame = fn_800E9F74(p->frame + time, 2);
        if (!p->flagE4) {
            if (p->height > p->floor + lbl_80203364[0]) {
                if (p->air == 0) fn_800FE8C0(actor, 1, 15);
                else fn_800FE8D8(actor, 1, 15, 0, 1);
            } else if (p->air) fn_800FE8D8(actor, 1, 15, 0, 1);
            else fn_800FE8C0(actor, 1, 0);
        } else if (p->contact) {
            if (!(p->flags & 0x200) || p->substate) {
                p->speed = lbl_80203380[0];
                p->state++;
            } else {
                p->speed = lbl_80203384[0];
                p->state = 4;
                if (p->direction >= lbl_80203344[0]) p->direction = lbl_80203338[0];
                else p->direction = lbl_80203334[0];
                p->angle = p->direction;
            }
            p->heading = p->direction;
            effect = p->effect1070;
            if (effect) {
                if (fn_800C3358(effect, 0x163)) fn_8019CAC0(effect);
                p->effect1070 = 0;
            }
            p->air = 1;
            p->flags |= 0x80000500;
            p->velocity = lbl_80203388[0];
        } else if (p->height <= p->floor) p->state = 6;
        break;
    case 2:
        fn_800E348C(actor, 5, 0, 0, 6);
        p->state++;
        break;
    case 4:
        fn_800E348C(actor, 6, 0, 0, 6);
        p->state++;
        /* Fall through. */
    case 3:
    case 5:
        fn_800E36CC(actor);
        p->angle += fn_800E93E8(p->angle, p->direction, step * lbl_8020338C[0]);
        while (p->angle >= lbl_80203334[0]) p->angle -= lbl_80203390[0];
        while (p->angle <= lbl_80203394[0]) p->angle += lbl_80203390[0];
        fn_800FE808(actor, p->speed * step, p->heading);
        if (p->height <= p->floor && p->velocity <= lbl_80203338[0]) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 1);
        } else {
            float velocity = p->velocity; p->velocity = step * (velocity > lbl_80203338[0] ? lbl_8020335C[0] : lbl_80203398[0]) + velocity;
        }
        break;
    case 6:
        fn_800E348C(actor, 0x28, 0, 0, 2);
        effect = p->effect1070;
        if (effect) {
            if (fn_800C3358(effect, 0x163)) fn_8019CAC0(effect);
            p->effect1070 = 0;
        }
        p->timer = lbl_80203338[0];
        p->state++;
        /* Fall through. */
    case 7:
        fn_800E36CC(actor);
        p->timer += step;
        if (p->timer > lbl_8020337C[0]) p->state++;
        break;
    case 8:
        fn_800E348C(actor, 1, 0, 1, 6);
        fn_80129D10(0, 0x5A);
        p->timer = lbl_80203338[0];
        p->state++;
        /* Fall through. */
    case 9:
        fn_800E36CC(actor);
        p->timer = fn_800E9F74(p->timer + time, 2);
        if (p->timer > lbl_8020337C[0]) fn_800FE8C0(actor, 1, 5);
        break;
    }
}

int fn_80105D04(void *actor)
{
    extern unsigned int lbl_8026E954[];
    unsigned char *bytes = actor;
    unsigned char *context = lbl_803381B0;
    float scale = *(float *)(context + 0x52484);
    if (*(unsigned int *)(context + 0xAA4) & 0x08000000)
        return 0;
    if ((*(unsigned int *)(context + 0xF4) & 8) &&
        !(*(unsigned int *)(context + 0xA70) & 0x08000000) &&
        bytes[0x10E4] != 0 &&
        *(short *)(context + 0xFC) > 0 &&
        (lbl_8026E954[0] & 0x800) &&
        bytes[0x91] != 0x11 && bytes[0x91] != 0x13) {
        *(float *)(bytes + 0x1104) += scale;
        if (*(float *)(bytes + 0x1104) > 30.0f) {
            fn_800FE8C0(actor, 1, 0x11);
            return 1;
        } else {
            return 0;
        }
    } else {
        *(float *)(bytes + 0x1104) = 0.0f;
    }
    return 0;
}

extern unsigned int lbl_8026E954[];

void fn_80105DDC(void *actor)
{
    unsigned char *bytes = actor;
    if (bytes[0x92] == 3) {
        if (lbl_8026E954[0] & 0x00010001)
            *(float *)(bytes + 0x2EC) = 3.1415927f;
        else if (lbl_8026E954[0] & 0x00020002)
            *(float *)(bytes + 0x2EC) = 0.0f;
        if (!(lbl_8026E954[0] & 0x800))
            bytes[0x92] = 4;
    }
}

void fn_80105E44(void *object)
{
    typedef struct {
        unsigned char pad0[0x64];
        float height;
        unsigned char pad68[0x8];
        float angle;
        unsigned char pad74[0x1E];
        unsigned char state;
        unsigned char pad93[0x1];
        unsigned char variant;
        unsigned char pad95[0xE7];
        unsigned int flags;
        unsigned char pad180[0x154];
        float floor;
        unsigned char pad2D8[0x14];
        float direction;
        unsigned char pad2F0[0x4A4];
        unsigned char owner;
        unsigned char pad795[0x1];
        unsigned char flag796;
        unsigned char pad797[0x50];
        unsigned char air;
        unsigned char pad7E8[0x4];
        float velocity;
        unsigned char pad7F0[0x884];
        unsigned char *childA;
        unsigned char *childB;
        unsigned char *childC;
        unsigned char pad1080[0x52];
        short countD2;
        short countD4;
        unsigned char pad10D6[0x11];
        unsigned char flagE7;
        unsigned char pad10E8[0x14];
        short countFC;
        short countFE;
        float speed;
        float timer;
    } Action;
    Action *actor = object;
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800F47C8(int, int, int, int, float, int, float, float, float, int, int);
    extern void fn_800EA618(void *, void *, int);
    extern float fn_800E93E8(float, float, float);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800C5228(int, int, float *, int);
    extern void fn_8010EC3C(unsigned char *, unsigned int);
    float speed = *(float *)(lbl_803381B0 + 0x52484) * actor->speed;
    unsigned char *effect;
    unsigned int count;
    float position[3];
    actor->velocity = speed * 0.9f;
    switch (actor->state) {
    case 0: {
        unsigned char *child;
        fn_800E348C((unsigned char *)actor, 0x10, 0, 1, 3);
        fn_80129D10(0, 0xB);
        if (lbl_8026E954[0] & 0x10001) {
            actor->angle = actor->direction = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            actor->angle = actor->direction = 0.0f;
        }
        actor->flag796 = actor->countD4 = actor->countD2 = actor->countFE = actor->countFC = 0;
        fn_8010F614(actor, 0, 2, 2);
        actor->flags &= ~0x10000000;
        if (actor->variant == 4)
            child = fn_800F47C8(-1, 7, 0xF7, 0, 0.0f, 255,
                                0.0f, 18.5f, 28.0f, 0x202, actor->owner);
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 6)
            child = fn_800F47C8(-1, 7, 0xF4, 0, 0.0f, 255,
                                0.0f, 18.5f, 28.0f, 0x202, actor->owner);
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 7)
            child = fn_800F47C8(-1, 7, 0xF3, 0, 0.0f, 255,
                                0.0f, 18.5f, 28.0f, 0x202, actor->owner);
        else if (*(signed char *)(lbl_803381B0 + 0x160) == 8)
            child = fn_800F47C8(-1, 7, 0xF8, 0, 0.0f, 255,
                                0.0f, 18.5f, 28.0f, 0x202, actor->owner);
        else
            child = fn_800F47C8(-1, 7, 2, 0, 0.0f, 255,
                                0.0f, 18.5f, 28.0f, 0x202, actor->owner);
        if (child != 0)
            fn_800EA618(child + 0x250, actor, 4);
        actor->timer = 0.0f;
        actor->state++;
        actor->flagE7 = 0;
    }
        /* fall through */
    case 1:
        if (fn_800E36CC((unsigned char *)actor))
            actor->state++;
        break;
    case 2:
        fn_800E348C((unsigned char *)actor, 0x11, 0, 1, 3);
        actor->state++;
        /* fall through */
    case 3:
        actor->angle += fn_800E93E8(actor->angle, actor->direction, speed * 0.41887903f);
        while (actor->angle >= 3.1415927f)
            actor->angle -= 6.2831855f;
        while (actor->angle <= -3.1415927f)
            actor->angle += 6.2831855f;
        if (fn_800E36CC((unsigned char *)actor))
            actor->flagE7 |= 1;
        break;
    case 4: {
        short remaining;
        fn_800E348C((unsigned char *)actor, 0x12, 0, 1, 3);
        actor->angle = actor->direction;
        remaining = --*(short *)(lbl_803381B0 + 0xFC);
        if (remaining <= 0) {
            effect = actor->childA;
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                *(unsigned short *)(effect + 0x226) -= 1;
            }
            actor->childA = 0;
            effect = actor->childB;
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                *(unsigned short *)(effect + 0x226) -= 1;
            }
            actor->childB = 0;
            effect = actor->childC;
            if (effect) {
                effect[0xC9] = 1;
                effect[0xA4] = 1;
                *(unsigned short *)(effect + 0x226) -= 1;
            }
            actor->childC = 0;
            *(short *)(lbl_803381B0 + 0xFC) = 0;
        } else {
            if (remaining > 99)
                count = 99;
            else
                count = remaining;
            effect = actor->childB;
            if (effect && *(unsigned short *)(effect + 0x222) != count / 10 + 127) {
                effect[0xC9] = 1;
                *(unsigned short *)(effect + 0x226) -= 1;
                effect[0xA4] = 1;
                position[0] = 92.0f;
                position[1] = 426.0f;
                position[2] = 0.0f;
                effect = fn_800C5228(count / 10 + 127, 8, position, 14);
                if (effect) {
                    fn_8010EC3C(effect, 1);
                    *(float *)(effect + 0x98) = 0.5f;
                }
                actor->childB = effect;
            }
            effect = actor->childC;
            if (effect && *(unsigned short *)(effect + 0x222) != count % 10 + 127) {
                effect[0xC9] = 1;
                *(unsigned short *)(effect + 0x226) -= 1;
                effect[0xA4] = 1;
                position[0] = 108.0f;
                position[1] = 426.0f;
                position[2] = 0.0f;
                effect = fn_800C5228(count % 10 + 127, 8, position, 14);
                if (effect) {
                    fn_8010EC3C(effect, 1);
                    *(float *)(effect + 0x98) = 0.5f;
                }
                actor->childC = effect;
            }
        }
        actor->flagE7 |= 2;
        actor->state++;
    }
        /* fall through */
    case 5:
        if (actor->height > actor->floor + 20.0f && actor->air == 0)
            actor->air |= 1;
        if (fn_800E36CC((unsigned char *)actor)) {
            fn_8010F614(actor, 0, 0, 0);
            actor->flags |= 0x10000000;
            if (actor->height > actor->floor + 20.0f) {
                if (actor->air == 0)
                    fn_800FE8C0(actor, 1, 15);
                else
                    fn_800FE8D8(actor, 1, 15, 0, 1);
            } else if (actor->air) {
                fn_800FE8D8(actor, 1, 15, 0, 1);
            } else {
                fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_801064D4(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_800FFF8C(void *);
    extern void fn_800FF638(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;
    if (lbl_8026E954[0] & 0x10001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x20002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (bytes[0x92] > 2 || fn_800FFF8C(actor))
        return;
    if (!(lbl_8026E940[5] & 0x400) ||
        !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)) {
        bytes[0x92] = 3;
        return;
    }
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E954[0] & 0x0C040004) && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 5);
        } else if ((lbl_8026E954[0] & 0x03080008) && bytes[0x796] != 0) {
            fn_80101DDC(actor);
        }
    }
}

void fn_801066B0(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E954[];
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80226D38[];
    extern unsigned char lbl_80227420[];
    typedef struct {
        unsigned int head[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail[3];
    } Parameters;
    unsigned char *animation = actor + 0xCC;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);

    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    *(float *)(actor + 0x7EC) = step * 0.9f;
    switch (actor[0x92]) {
    case 0:
        fn_80129D10(0, 4);
        fn_80129D10(0, 0x31);
        fn_800E348C(actor, 0x18, 0, 0, 3);
        if (lbl_8026E954[0] & 0x10001) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        }
        actor[0x1114] = actor[0x796] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 1:
    case 3:
        fn_800FE808(actor, step * 0.5f, *(float *)(actor + 0x70));
        if (actor[0x1114] != 0) {
            if (fn_800FE750(actor, 3, 8)) {
                Parameters parameters = *(Parameters *)lbl_80226D38;
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    parameters.x *= 2.8f;
                    parameters.y *= 2.8f;
                    parameters.z *= 2.8f;
                } else {
                    parameters.x *= 1.8f;
                    parameters.y *= 1.8f;
                    parameters.z *= 1.8f;
                }
                if (actor[0x10E4] && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000))
                    parameters.flags |= 0x400;
                fn_800DD9A0(actor, &parameters);
            }
        } else {
            if (fn_800FE750(actor, lbl_80227420[0], lbl_80227420[1])) {
                Parameters parameters = *(Parameters *)lbl_80226D38;
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    parameters.x *= 2.8f;
                    parameters.y *= 2.8f;
                    parameters.z *= 2.8f;
                } else {
                    parameters.x *= 1.8f;
                    parameters.y *= 1.8f;
                    parameters.z *= 1.8f;
                }
                if (actor[0x10E4] && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000))
                    parameters.flags |= 0x400;
                fn_800DD9A0(actor, &parameters);
            }
        }
        if (actor[0x92] == 3) {
            if (fn_800E36CC(actor)) {
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                    if (actor[0x7E7] == 0)
                        fn_800FE8C0(actor, 1, 15);
                    else
                        fn_800FE8D8(actor, 1, 15, 0, 1);
                } else if (actor[0x7E7])
                    fn_800FE8D8(actor, 1, 15, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        } else {
            fn_800E36CC(actor);
            if ((unsigned int)*(float *)(animation + 0x28) > 6) {
                actor[0x1114]++;
                if (actor[0x1114] > 3)
                    actor[0x1114] = 1;
                actor[0x92]++;
            }
        }
        break;
    case 2:
        fn_80129D10(0, 4);
        fn_80129D10(0, 0x31);
        fn_800E348C(actor, actor[0x1114] + 0x1B, 0, 0x80000000, 1);
        actor[0x796] = 0;
        actor[0x92] = 1;
        break;
    }
}

void fn_80106BD0(void *actor)
{
    extern unsigned char *lbl_803381B0;
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E954[];
    extern int fn_80100D68(void *);
    extern void fn_800FF638(void *, int);
    extern void fn_800FE8C0(void *, int, int);
    extern void fn_80101DDC(void *);
    unsigned char *bytes = actor;
    if (lbl_8026E954[0] & 0x10001)
        *(float *)(bytes + 0x2EC) = 3.1415927f;
    else if (lbl_8026E954[0] & 0x20002)
        *(float *)(bytes + 0x2EC) = 0.0f;
    if (bytes[0x92] > 2)
        return;
    if (!(lbl_8026E940[5] & 0x800) ||
        !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)) {
        bytes[0x92] = 3;
        return;
    }
    if (fn_80100D68(actor))
        return;
    if ((lbl_8026E940[6] & 0x100) &&
        !(*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)) {
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
            } else {
                fn_800FF638(actor, 0);
            }
            return;
        } else {
            if ((bytes[0x10E4] != 0 || lbl_803381B0[0x160] == 8) &&
                (!(*(unsigned int *)(bytes + 0x7E8) & 0x200) || lbl_803381B0[0x160] == 7)) {
                fn_800FF638(actor, 1);
                return;
            }
        }
    }
    if (bytes[0x7E7] == 0) {
        if ((lbl_8026E954[0] & 0x0C040004) && bytes[0x796] != 0) {
            fn_800FE8C0(actor, 1, 5);
        } else if ((lbl_8026E954[0] & 0x03080008) && bytes[0x796] != 0) {
            fn_80101DDC(actor);
        }
    }
}

void fn_80106DB4(unsigned char *actor)
{
    extern unsigned char *lbl_803381B0;
    extern int fn_800E348C(unsigned char *, unsigned int, unsigned int, int, unsigned int);
    extern void fn_800FE8C0(void *, int, int);
    extern unsigned int lbl_8026E954[];
    extern float fn_800E93E8(float, float, float);
    extern int fn_80129D10(int, int);
    extern void fn_800FE808(void *, float, float);
    extern int fn_800FE750(void *, unsigned int, unsigned int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void *fn_800DD9A0(void *, void *);
    extern unsigned char lbl_80226C20[], lbl_80226C58[];
    extern void fn_8010F73C(unsigned char *, int, int);
    typedef struct {
        unsigned int head[7];
        float x, y, z;
        unsigned int flags;
        unsigned int tail;
        signed char count;
        unsigned char rest[7];
    } Parameters;
    unsigned char *animation = actor + 0xCC;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);

    *(float *)(actor + 0x70) += fn_800E93E8(*(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    *(float *)(actor + 0x7EC) = step * 0.9f;
    switch (actor[0x92]) {
    case 0:
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000) {
            fn_80129D10(0, 0x1C);
            fn_80129D10(0, 0x1D);
        } else {
            fn_80129D10(0, 0);
            fn_80129D10(0, 0x31);
        }
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7])
            fn_800E348C(actor, 0x40, 0, 0, 3);
        else
            fn_800E348C(actor, 0x3C, 0, 0, 3);
        if (lbl_8026E954[0] & 0x10001) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC) = 0.0f;
        }
        actor[0x1114] = actor[0x796] = 0;
        actor[0x92]++;
        /* Fall through. */
    case 1:
    case 3:
        fn_800FE808(actor, step * 0.5f, *(float *)(actor + 0x70));
        if (actor[0x1114] != 0) {
            if (fn_800FE750(actor, 2, 5)) {
                Parameters parameters;
                switch (actor[0x1114]) {
                case 1:
                    parameters = *(Parameters *)lbl_80226C58;
                    fn_8010F73C(actor, 0xA, 9);
                    break;
                case 2:
                    parameters = *(Parameters *)lbl_80226C20;
                    fn_8010F73C(actor, 0xA, 7);
                    break;
                case 3:
                    parameters = *(Parameters *)lbl_80226C58;
                    fn_8010F73C(actor, 0xA, 8);
                    break;
                }
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    parameters.x *= 2.8f;
                    parameters.y *= 2.8f;
                    parameters.z *= 2.8f;
                } else {
                    parameters.x *= 1.8f;
                    parameters.y *= 1.8f;
                    parameters.z *= 1.8f;
                }
                if (actor[0x10E4] && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000))
                    parameters.flags |= 0x400;
                parameters.count *= 1.5f;
                fn_800DD9A0(actor, &parameters);
            }
        } else {
            if (fn_800FE750(actor, 4, 7)) {
                Parameters parameters = *(Parameters *)lbl_80226C20;
                fn_8010F73C(actor, 0xA, 7);
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
                    parameters.x *= 2.8f;
                    parameters.y *= 2.8f;
                    parameters.z *= 2.8f;
                } else {
                    parameters.x *= 1.8f;
                    parameters.y *= 1.8f;
                    parameters.z *= 1.8f;
                }
                if (actor[0x10E4] && !(*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000))
                    parameters.flags |= 0x400;
                parameters.count *= 1.5f;
                fn_800DD9A0(actor, &parameters);
            }
        }
        if (actor[0x92] == 3) {
            if (fn_800E36CC(actor)) {
                fn_8010F73C(actor, 0xA, 7);
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                    if (actor[0x7E7] == 0)
                        fn_800FE8C0(actor, 1, 15);
                    else
                        fn_800FE8D8(actor, 1, 15, 0, 1);
                } else if (actor[0x7E7])
                    fn_800FE8D8(actor, 1, 15, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        } else {
            fn_800E36CC(actor);
            if ((unsigned int)*(float *)(animation + 0x28) > 6) {
                actor[0x1114]++;
                if (actor[0x1114] > 3)
                    actor[0x1114] = 0;
                actor[0x92]++;
            }
        }
        break;
    case 2:
        if ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x09000000) == 0x09000000) {
            if (actor[0x1114] == 3)
                fn_80129D10(0, 0x1C);
            if (!(actor[0x1114] & 1))
                fn_80129D10(0, 0x1D);
        } else {
            fn_80129D10(0, 0);
            fn_80129D10(0, 0x31);
        }
        if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f && actor[0x7E7] == 0)
            actor[0x7E7] |= 1;
        if (actor[0x7E7])
            fn_800E348C(actor, actor[0x1114] + 0x40, 0, 0x80000000, 1);
        else
            fn_800E348C(actor, actor[0x1114] + 0x3C, 0, 0x80000000, 1);
        actor[0x796] = 0;
        actor[0x92] = 1;
        break;
    }
}

void fn_801075C8(void* actor)
{
}

void fn_801075CC(unsigned char *actor)
{
    extern float fn_800E93E8(float, float, float);
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern void *fn_800DD9A0(void *, void *);
    extern int fn_80129D10(int, int);
    extern void fn_800FE808(void *, float, float);
    extern unsigned char lbl_80226E88[];
    typedef struct {
        unsigned char pad0[0x796];
        unsigned char reset;
        unsigned char pad797[0x10D2 - 0x797];
        short timer0, timer1;
    } ResetFields;
    unsigned char *effect;
    float step = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    *(float *)(actor + 0x70) += fn_800E93E8(
        *(float *)(actor + 0x70), *(float *)(actor + 0x2EC), step * 0.41887903f);
    while (*(float *)(actor + 0x70) >= 3.1415927f)
        *(float *)(actor + 0x70) -= 6.2831855f;
    while (*(float *)(actor + 0x70) <= -3.1415927f)
        *(float *)(actor + 0x70) += 6.2831855f;
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x29, 0, 1, 3);
        if (lbl_8026E954[0] & 0x04000000)
            *(float *)(actor + 0x2EC) = 3.1415927f;
        else if (lbl_8026E954[0] & 0x08000000)
            *(float *)(actor + 0x2EC) = 0.0f;
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        *(float *)(actor + 0x7F0) = 1.0f;
        ((ResetFields *)actor)->reset = 0;
        ((ResetFields *)actor)->timer0 = 0;
        ((ResetFields *)actor)->timer1 = 0;
        if (!(*(unsigned int *)(actor + 0x174) & 0x80)) {
            effect = fn_800C503C(0x112, 1, *(void **)(actor + 0x84), 0x13);
            if (effect != 0) {
                *(unsigned int *)(effect + 0x10C) = 0x01040100;
                *(float *)(effect + 0x98) = 4.0f;
                *(float *)(effect + 0x9C) = 0.02f;
                if (*(float *)(actor + 0x2EC) == 3.1415927f) {
                    *(float *)(effect + 0x7C) = 0.7853982f;
                    *(float *)(effect + 0x230) = 20.0f;
                    *(unsigned int *)(effect + 0xD0) |= 4;
                } else {
                    *(float *)(effect + 0x7C) = -0.7853982f;
                    *(float *)(effect + 0x230) = -20.0f;
                }
                *(float *)(effect + 0x234) = 20.0f;
                *(float *)(effect + 0x238) = 10.0f;
                *(short *)(effect + 0xD4) = -1;
            }
        }
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor))
            actor[0x92]++;
        break;
    case 2:
        fn_800E348C(actor, 0x2A, 0, 5, 2);
        *(float *)(actor + 0xA4) = 0.0f;
        actor[0x92]++;
    case 3:
    case 4:
        fn_800E36CC(actor);
        if (*(float *)(actor + 0x64) <= *(float *)(actor + 0x2D4) &&
            actor[0x7E7] == 0 && *(float *)(actor + 0x7EC) <= 0.0f) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(actor, 1, 5);
            return;
        }
        if (actor[0x92] == 3) {
            if (actor[0x796] == 0) {
                effect = fn_800DD9A0(actor, lbl_80226E88);
                if (effect != 0 && !(*(unsigned int *)(actor + 0x174) & 0x80))
                    *(unsigned int *)(effect + 0x38) |= 0x02000000;
                *(float *)(actor + 0xA4) = 0.0f;
            } else {
                *(float *)(actor + 0xA4) += step;
                if (*(float *)(actor + 0xA4) >= 10.0f)
                    actor[0x796] = 0;
            }
        }
        break;
    }
    *(float *)(actor + 0x7F0) *= 2.0f;
    if (*(float *)(actor + 0x7F0) > 12.0f)
        *(float *)(actor + 0x7F0) = 12.0f;
    if (*(unsigned int *)(actor + 0x174) & 0x20)
        *(float *)(actor + 0x7F0) = 1.0f;
    if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x0C000000)
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * 0.5f * step, *(float *)(actor + 0x70));
    else
        fn_800FE808(actor, *(float *)(actor + 0x7F0) * step, *(float *)(actor + 0x70));
    if (*(unsigned int *)(actor + 0x174) & 0x20)
        *(float *)(actor + 0x7EC) = -14.4f;
    else
        *(float *)(actor + 0x7EC) = -9.0f;
}

void fn_801079E4(void *actor)
{
    if (*(unsigned int *)(lbl_803381B0 + 0xF4) & 0x400) {
        if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000)
                *((unsigned char *)actor + 0x28FA) = 1;
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x00400000)
                *((unsigned char *)actor + 0x28FA) = 0;
        }
    }
}

void fn_80107A2C(unsigned char *actor)
{
    extern float fn_800E91BC(void *, void *);
    extern int fn_80192A6C(void);
    extern int fn_8019D630(void);
    extern int fn_80129D10(int, int);
    extern void fn_8010F614(void *, int, int, int);
    extern void fn_800D73B8(int);
    extern void fn_800FC564(int);
    extern int fn_800E36CC(unsigned char *);
    extern void fn_800FE8D8(void *, int, int, int, int);
    extern void fn_800E9668(void *, float *);
    extern unsigned char lbl_802230B8[];
    float speed = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    float angle;
    unsigned char random;
    unsigned char *global, *counter_global, *finish_global;
    typedef struct { unsigned char pad[0x16]; unsigned char rows[4][0x38]; } Table16;
    typedef struct { unsigned char pad[0x1A]; unsigned char rows[4][0x38]; } Table1A;
    switch (actor[0x92]) {
    case 0:
        if (actor[0x93] != 0) {
            fn_800E348C(actor, 0x4D, 0, 0x10, 1);
        } else {
            angle = fn_800E91BC(actor + 0x60, actor + 0x820) - *(float *)(actor + 0x70);
            while (angle >= 3.1415927f)
                angle -= 6.2831855f;
            while (angle <= -3.1415927f)
                angle += 6.2831855f;
            if (angle < -1.5707964f || angle > 1.5707964f)
                fn_800E348C(actor, 0x4C, 0, 0x10, 1);
            else
                fn_800E348C(actor, 0x44, 0, 0x10, 1);
        }
        actor[0x2BF] = 1;
        actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
        actor[0x2B4] = ((Table1A *)lbl_802230B8)->rows[fn_80192A6C()][0];
        random = (unsigned char)((unsigned int)fn_8019D630() % 10);
        global = lbl_803381B0;
        *(unsigned int *)(global + 0x524B0) |= 2;
        *(int *)(global + 0x524AC) = random + 5;
        if (*(float *)(actor + 0x70) < 1.5707964f)
            *(float *)(actor + 0x2EC) = 0.0f;
        else
            *(float *)(actor + 0x2EC) = 3.1415927f;
        *(unsigned int *)(actor + 0x7A8) |= 0x10;
        *(float *)(actor + 0x70) = *(float *)(actor + 0x2EC);
        *(unsigned int *)(actor + 0x8C) &= ~0x02000000u;
        fn_80129D10(0, 0xB2);
        actor[0x796] = *(short *)(actor + 0x10FE) = *(short *)(actor + 0x10FC) = 0;
        fn_8010F614(actor, 0, 1, 1);
        fn_800D73B8(2);
        counter_global = lbl_803381B0;
        *(short *)(actor + 0x2960) = *(unsigned short *)(counter_global + 0xE0) + *(unsigned short *)(actor + 0x112A);
        if (*(int *)(counter_global + 0xF4) >= 0) {
            *(short *)(actor + 0x293C) = *(unsigned short *)(counter_global + 0xE0);
            fn_800FC564(500);
            *(short *)(actor + 0x293E) = *(unsigned short *)(lbl_803381B0 + 0xE0);
            *(short *)(actor + 0x111E) = 90;
        }
        actor[0x92] = 1;
        *(float *)(actor + 0xA4) = 0.0f;
        /* Fall through to the first update. */
    case 1:
        *(float *)(actor + 0x7EC) = speed * 0.9f;
        if (fn_800E36CC(actor)) {
            if (actor[0x28FA] != 0) {
                fn_800FE8C0(actor, 1, 30);
            } else {
                finish_global = lbl_803381B0;
                *(unsigned int *)(actor + 0x7A8) |= 0x10000000;
                *(short *)(actor + 0x111A) = 120;
                if (*(short *)(finish_global + 0xE0) <= 0) {
                    *(short *)(actor + 0x111C) = 0;
                    *(unsigned int *)(actor + 0x8C) = (*(unsigned int *)(actor + 0x8C) | 0x10) & ~0x700u;
                } else {
                    *(short *)(actor + 0x111C) = 190;
                }
                actor[0x2BF] = 1;
                actor[0x2AC] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
                actor[0x2B4] = ((Table16 *)lbl_802230B8)->rows[fn_80192A6C()][0];
                *(int *)(lbl_803381B0 + 0x524AC) = 0;
                *(unsigned int *)(actor + 0x7A8) |= 0x10;
                fn_8010F614(actor, 0, 0, 0);
                if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                    if (actor[0x7E7] == 0)
                        fn_800FE8C0(actor, 1, 15);
                    else
                        fn_800FE8D8(actor, 1, 15, 0, 1);
                } else {
                    if (actor[0x7E7] != 0)
                        fn_800FE8D8(actor, 1, 15, 0, 1);
                    else
                        fn_800FE8C0(actor, 1, 0);
                }
            }
        }
        fn_800E9668(actor, (float *)(actor + 0x268));
        break;
    }
}

void fn_80107E1C(void *actor)
{
}

void fn_80107E20(unsigned char *actor)
{
    extern int fn_800E36CC(unsigned char *);
    extern void fn_8010F73C(unsigned char *, int, int);
    extern int fn_80129D10(int, int);
    extern void fn_800FE8D8(void *, int, int, int, int);

    switch (actor[0x92]) {
    case 0:
        if (actor[0x10E4] != 0)
            fn_800E348C(actor, 0x4E, 0, 0, 2);
        else
            fn_800E348C(actor, 0x39, 0, 0, 2);
        fn_8010F73C(actor, 0xB, 8);
        fn_80129D10(0, 0x23);
        actor[0x92]++;
    case 1:
        if (fn_800E36CC(actor)) {
            actor[0x830] = 0;
            fn_8010F73C(actor, 0xA, 7);
            if (*(float *)(actor + 0x64) > *(float *)(actor + 0x2D4) + 20.0f) {
                if (actor[0x7E7] == 0)
                    fn_800FE8C0(actor, 1, 0xF);
                else
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
            } else {
                if (actor[0x7E7] != 0)
                    fn_800FE8D8(actor, 1, 0xF, 0, 1);
                else
                    fn_800FE8C0(actor, 1, 0);
            }
        }
        break;
    }
}

void fn_80107F64(unsigned char *actor)
{
    extern unsigned int lbl_8026E940[];
    extern unsigned int lbl_8026E958[];
    float speed = *(float *)(lbl_803381B0 + 0x52484) * *(float *)(actor + 0x1100);
    if (lbl_8026E940[5] & 0x01000000) {
        *(float *)(actor + 0x64) += speed * 6.0f;
        *(float *)(actor + 0x68) -= speed * 6.0f;
    } else if (lbl_8026E940[5] & 0x02000000) {
        *(float *)(actor + 0x64) += speed * 6.0f;
        *(float *)(actor + 0x68) += speed * 6.0f;
    } else if (lbl_8026E940[5] & 0x04000000) {
        *(float *)(actor + 0x64) -= speed * 6.0f;
        *(float *)(actor + 0x68) -= speed * 6.0f;
    } else if (lbl_8026E940[5] & 0x08000000) {
        *(float *)(actor + 0x64) -= speed * 6.0f;
        *(float *)(actor + 0x68) += speed * 6.0f;
    } else if (lbl_8026E940[5] & 0x00080000) {
        *(float *)(actor + 0x64) += speed * 8.0f;
        *(float *)(actor + 0x74) -= 0.04f;
        if (*(float *)(actor + 0x74) < (-0.3926991f))
            *(float *)(actor + 0x74) = (-0.3926991f);
    } else if (lbl_8026E940[5] & 0x00040000) {
        *(float *)(actor + 0x64) -= speed * 8.0f;
        *(float *)(actor + 0x74) += 0.04f;
        if (*(float *)(actor + 0x74) > 0.3926991f)
            *(float *)(actor + 0x74) = 0.3926991f;
    } else if (lbl_8026E940[5] & 0x00010000) {
        *(float *)(actor + 0x68) -= speed * 8.0f;
    } else if (lbl_8026E940[5] & 0x00020000) {
        *(float *)(actor + 0x68) += speed * 8.0f;
    } else if ((lbl_8026E940[5] & 9) == 9) {
        *(float *)(actor + 0x64) += speed * 6.0f;
        *(float *)(actor + 0x68) -= speed * 6.0f;
    } else if ((lbl_8026E940[5] & 10) == 10) {
        *(float *)(actor + 0x64) += speed * 6.0f;
        *(float *)(actor + 0x68) += speed * 6.0f;
    } else if ((lbl_8026E940[5] & 5) == 5) {
        *(float *)(actor + 0x64) -= speed * 6.0f;
        *(float *)(actor + 0x68) -= speed * 6.0f;
    } else if ((lbl_8026E940[5] & 6) == 6) {
        *(float *)(actor + 0x64) -= speed * 6.0f;
        *(float *)(actor + 0x68) += speed * 6.0f;
    } else if (lbl_8026E940[5] & 8) {
        *(float *)(actor + 0x64) += speed * 8.0f;
        *(float *)(actor + 0x74) -= 0.04f;
        if (*(float *)(actor + 0x74) < (-0.3926991f))
            *(float *)(actor + 0x74) = (-0.3926991f);
    } else if (lbl_8026E940[5] & 4) {
        *(float *)(actor + 0x64) -= speed * 8.0f;
        *(float *)(actor + 0x74) += 0.04f;
        if (*(float *)(actor + 0x74) > 0.3926991f)
            *(float *)(actor + 0x74) = 0.3926991f;
    } else if (lbl_8026E940[5] & 1) {
        *(float *)(actor + 0x68) -= speed * 8.0f;
    } else if (lbl_8026E940[5] & 2) {
        *(float *)(actor + 0x68) += speed * 8.0f;
    }
    *(float *)(actor + 0xA4) += speed;
    if (*(float *)(actor + 0xA4) > 8.0f)
        *(float *)(actor + 0xA4) = 8.0f;
    *(float *)(actor + 0xA8) += speed;
    if (*(float *)(actor + 0xA8) > 8.0f)
        *(float *)(actor + 0xA8) = 8.0f;
    if (actor[0x10E4]) {
        if ((lbl_8026E954[0] & 0x900) && *(float *)(actor + 0xA4) >= 8.0f) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000) {
                fn_800FE8C0(actor, 1, 25);
            } else {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) {
                    if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0xFFC0) != 0xFFC0)
                        (*(unsigned short *)(actor + 0xA0))++;
                } else {
                    if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0xE000) != 0xE000)
                        (*(unsigned short *)(actor + 0xA0))++;
                }
            }
        }
        if (lbl_8026E958[0] & 0x400) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x01000000) {
                fn_800FE8C0(actor, 1, 26);
            } else {
                if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) {
                    if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x3E) != 0x3E)
                        (*(unsigned short *)(actor + 0xA2))++;
                } else {
                    if ((*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x30) != 0x30)
                        (*(unsigned short *)(actor + 0xA2))++;
                }
            }
        }
    }
    if (!(lbl_8026E954[0] & 0xC000C)) {
        if (*(float *)(actor + 0x74) < 0.0f) {
            *(float *)(actor + 0x74) += 0.04f;
            if (*(float *)(actor + 0x74) > 0.0f)
                *(float *)(actor + 0x74) = 0.0f;
        } else if (*(float *)(actor + 0x74) > 0.0f) {
            *(float *)(actor + 0x74) -= 0.04f;
            if (*(float *)(actor + 0x74) < 0.0f)
                *(float *)(actor + 0x74) = 0.0f;
        }
    }
}

void fn_8010836C(unsigned char *actor)
{
    extern int fn_800E36CC(unsigned char *);
    extern void *fn_800C503C(int, int, void *, int);
    extern float fn_8019D6A4(void);
    extern int fn_8019D630(void);
    extern void fn_800F89C4(float *, void *);
    extern void fn_801C8A50(float *, float *, float *);
    extern int fn_80129D10(int, int);
    extern void *fn_800F48A4(int, unsigned int, int, int, float, int, float, float, float, int, unsigned char);
    typedef struct { float x, y, z; } Vector;
    typedef struct { unsigned char pad[0xAA8]; unsigned int bits[2]; } Context;
    float matrix[12];
    Vector position;
    Vector rotation;
    float delta = *(float *)(lbl_803381B0 + 0x52484);
    int slot = 0;
    unsigned char *effect;
    *(float *)(actor + 0x7EC) = delta * *(float *)(actor + 0x1100) * 1.8f;
    switch (actor[0x92]) {
    case 0:
        fn_800E348C(actor, 0x5B, 0, 1, 9);
        *(float *)(actor + 0x7C4) = 0.0f;
        *(float *)(actor + 0x7C8) = 0.0f;
        *(float *)(actor + 0xAC) = 0.0f;
        *(float *)(actor + 0xB0) = 0.0f;
        *(float *)(actor + 0x2EC) = 0.0f;
        *(float *)(actor + 0x70) = 0.0f;
        actor[0x92]++;
    case 1:
        fn_800E36CC(actor);
        if (*(short *)(lbl_803381B0 + 0xE4) <= 3) {
            if (!(*(unsigned int *)(actor + 0x8C) & 0x400000))
                *(float *)(actor + 0xAC) += delta;
            if (*(float *)(actor + 0xAC) >= 20.0f) {
                effect = fn_800C503C(0x129, 1, *(void **)(actor + 0x84), 1);
                if (effect != 0) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x40) = -30.0f;
                    *(float *)(effect + 0x44) = fn_8019D6A4() * 10.0f + 10.0f;
                    *(float *)(effect + 0x48) = fn_8019D6A4() * 40.0f + 50.2f;
                    *(float *)(effect + 0x5C) = (fn_8019D630() & 3) + 5;
                    *(short *)(effect + 0xD4) = -1;
                }
                *(float *)(actor + 0xAC) = 0.0f;
            }
        }
        if (*(short *)(lbl_803381B0 + 0xE4) <= 2) {
            if (!(*(unsigned int *)(actor + 0x8C) & 0x400000))
                *(float *)(actor + 0xB0) += delta;
            if (*(float *)(actor + 0xB0) >= 5.0f) {
                effect = fn_800C503C(0x129, 1, *(void **)(actor + 0x84), 1);
                if (effect != 0) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x40) = -30.0f;
                    *(float *)(effect + 0x44) = fn_8019D6A4() * 5.0f + (-14.0f);
                    *(float *)(effect + 0x48) = fn_8019D6A4() * 10.0f + (-40.2f);
                    *(float *)(effect + 0x5C) = (fn_8019D630() & 3) + 6;
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x9C) = 0.1f;
                }
                *(float *)(actor + 0xB0) = 0.0f;
            }
        }
        if (*(short *)(lbl_803381B0 + 0xE4) <= 1) {
            if (!(*(unsigned int *)(actor + 0x8C) & 0x400000))
                *(float *)(actor + 0x7C4) += delta;
            if (*(float *)(actor + 0x7C4) >= 56.0f) {
                effect = fn_800C503C(0x12A, 1, *(void **)(actor + 0x84), 1);
                if (effect != 0) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x40) = -80.0f;
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x9C) = 0.08f;
                }
                *(float *)(actor + 0x7C4) = 0.0f;
            }
            if (!(*(unsigned int *)(actor + 0x8C) & 0x400000))
                *(float *)(actor + 0x7C8) += delta;
            if (*(float *)(actor + 0x7C8) >= 98.0f) {
                effect = fn_800C503C(0x12A, 1, *(void **)(actor + 0x84), 1);
                if (effect != 0) {
                    *(unsigned int *)(effect + 0xD0) |= 0x2000;
                    *(float *)(effect + 0x44) = 25.0f;
                    *(float *)(effect + 0x48) = 80.0f;
                    *(unsigned int *)(effect + 0xD0) |= 0x80;
                    *(float *)(effect + 0x78) = 1.1780972f;
                    *(short *)(effect + 0xD4) = -1;
                    *(float *)(effect + 0x9C) = 0.04f;
                }
                *(float *)(actor + 0x7C8) = 0.0f;
            }
        }
        if (*(short *)(actor + 0xA2) != 0) {
            position.x = 0.0f;
            position.y = 40.0f;
            position.z = 50.0f;
            rotation = *(Vector *)(actor + 0x6C);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)&position, (float *)&position);
            position.x += *(float *)(actor + 0x60);
            position.y += *(float *)(actor + 0x64);
            position.z += *(float *)(actor + 0x68);
            effect = fn_800F48A4(-1, 0x40007, 12, 0, 0.0f, 255, position.x, position.y, position.z, 0, actor[0x794]);
            if (effect != 0) {
                fn_80129D10(1, 0x25);
                if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x20)) slot = 0x3A;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x10)) slot = 0x3B;
                else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x8000000) {
                    if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 8)) slot = 0x3C;
                    else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 4)) slot = 0x3D;
                    else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 2)) slot = 0x3E;
                }
                ((Context *)lbl_803381B0)->bits[slot >> 5] |= 0x80000000u >> (slot & 31);
                *(short *)(effect + 0xA0) = slot;
                *(float *)(actor + 0xA8) = 0.0f;
                --*(short *)(actor + 0xA2);
            }
        }
        if (*(short *)(actor + 0xA0) != 0) {
            if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x40000000)
                fn_80129D10(1, 0x24);
            else
                fn_80129D10(1, 0x23);
            if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x8000)) slot = 0x30;
            else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x4000)) slot = 0x31;
            else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x2000)) slot = 0x32;
            else if (*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x8000000) {
                if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x1000)) slot = 0x33;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x800)) slot = 0x34;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x400)) slot = 0x35;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x200)) slot = 0x36;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x100)) slot = 0x37;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x80)) slot = 0x38;
                else if (!(*(unsigned int *)(lbl_803381B0 + 0xAAC) & 0x40)) slot = 0x39;
            }
            ((Context *)lbl_803381B0)->bits[slot >> 5] |= 0x80000000u >> (slot & 31);
            if (*(short *)(actor + 0x9E) & 1) position.x = -30.0f;
            else position.x = 30.0f;
            position.y = 65.0f;
            position.z = 140.0f;
            rotation = *(Vector *)(actor + 0x6C);
            fn_800F89C4(matrix, &rotation);
            fn_801C8A50(matrix, (float *)&position, (float *)&position);
            position.x += *(float *)(actor + 0x60);
            position.y += *(float *)(actor + 0x64);
            position.z += *(float *)(actor + 0x68);
            effect = fn_800F48A4(-1, 0x40007, 127, 0, 0.0f, 255, position.x, position.y, position.z, 0, actor[0x794]);
            if (effect != 0) *(short *)(effect + 0xA0) = slot;
            ++*(short *)(actor + 0x9E);
            *(float *)(actor + 0xA4) = 0.0f;
            --*(short *)(actor + 0xA0);
        }
        break;
    }
}

void fn_80108AD4(void *actor)
{
    extern unsigned int lbl_8026E940[];
    extern int fn_800FFF8C(void *);
    extern void fn_800FF638(void *, int);
    unsigned char *bytes = actor;
    if (bytes[0x92] <= 1)
        return;
    if (!fn_800FFF8C(actor)) {
        if (bytes[0x92] <= 3 && lbl_803381B0[0x5244E] > 1 &&
            ((lbl_8026E940[6] & 0x400) ||
             ((*(unsigned int *)(lbl_803381B0 + 0xAA4) & 0x08000000) &&
              (lbl_8026E940[5] & 0x400)))) {
            bytes[0x90] = 1;
            bytes[0x91] = 0x18;
            bytes[0x93] = 1;
            return;
        }
        if (!(lbl_8026E940[6] & 0x100))
            return;
        if (*(unsigned int *)(lbl_803381B0 + 0xA88) & 0x40000000)
            return;
        if (bytes[0x7E7] == 0) {
            if ((lbl_8026E940[5] & 0x0C040004) &&
                (*(unsigned int *)(bytes + 0x2FC) & 0xFF000000) == 0x7F000000) {
                *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
                *(float *)(bytes + 0x2D4) = 0.0f;
                fn_800FE8C0(actor, 1, 12);
                return;
            } else {
                fn_800FF638(actor, 0);
                *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
            }
        } else {
            if (bytes[0x10E4] == 0 && lbl_803381B0[0x160] != 8)
                return;
            if ((*(unsigned int *)(bytes + 0x7E8) & 0x200) && lbl_803381B0[0x160] != 7)
                return;
            fn_800FF638(actor, 1);
            *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
        }
    } else {
        *(unsigned int *)(bytes + 0x7A8) &= ~0x10U;
    }
}
